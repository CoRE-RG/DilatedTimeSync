/**
 * file: WarpDriveRealtimeScheduler.h
 * @author: Philipp Schneider
 * @version: 0.1
 * @date_of_creation(YYYY.MM.DD): 2026.01.21
 * @date_last_modified(YYYY.MM.DD): 2026.08.29
 *
 */


// This file is based on the cSocketRTScheduler.cc of OMNeT++ written by
// Andras Varga.

#include "../../../my_inet/common/scheduler/WarpDriveRealTimeScheduler.h"

#include "inet/common/packet/Packet.h"
#include "inet/common/packet/chunk/BytesChunk.h"

#if defined(_WIN32) || defined(__WIN32__) || defined(WIN32) || defined(__CYGWIN__) || defined(_WIN64)
#include <ws2tcpip.h>
#endif // if defined(_WIN32) || defined(__WIN32__) || defined(WIN32) || defined(__CYGWIN__) || defined(_WIN64)

#ifdef __linux__
#define UI_REFRESH_TIME    (int64_t)100000000L
#else
#define UI_REFRESH_TIME    (int64_t)500000
#endif

using namespace inet;
namespace warpdrivennetwork {

Register_Class(WarpDriveRealTimeScheduler);
Register_PerRunConfigOption(CFGID_REALTIMESCHEDULER_SCALING, "realtimescheduler-scaling", CFG_DOUBLE, "1", "When cRealTimeScheduler is selected as scheduler class: ratio of simulation time to real time. For example, `realtimescheduler-scaling=2` will cause simulation time to progress twice as fast as runtime.");

WarpDriveRealTimeScheduler::WarpDriveRealTimeScheduler() : RealTimeScheduler()
{
}

WarpDriveRealTimeScheduler::~WarpDriveRealTimeScheduler()
{
}

int64_t WarpDriveRealTimeScheduler::convertHostTimeToSimTime(int64_t hostTime){
    int64_t simTime;
    if (factor != 0){
        simTime = static_cast<int64_t>(factor * (hostTime - baseTime));
    }else{
        simTime = hostTime - baseTime;
    }
    return simTime;
}


int64_t WarpDriveRealTimeScheduler::convertSimTimeToHostTime(int64_t simtime){
    int64_t hostTime;
    if(factor != 0){
        hostTime = baseTime + static_cast<int64_t>(simtime / factor) ;
    }else{
        hostTime = baseTime + simtime;
    }
    return hostTime;
}

void WarpDriveRealTimeScheduler::startRun()
{
    timeDiffVect.setName("timeDiff");
    eventTimesVect.setName("eventTimes");
    fesLenTrackingVect.setName("fesLenTracking");
    onTimeCheckVect.setName("onTimeCheck");

    baseTime = opp_get_monotonic_clock_nsecs();
    factor = getEnvir()->getConfig()->getAsDouble(CFGID_REALTIMESCHEDULER_SCALING, 1);
//    if (factor != 0){
//        factor = 1 / factor;
//    }
}

void WarpDriveRealTimeScheduler::executionResumed()
{
    // can't use converter because a new base time is calculated.
    // There for only the advancement of simulation time in the domain of host time is needed.
    int64_t currentHostTime = opp_get_monotonic_clock_nsecs();
    if (factor != 0){
        baseTime = static_cast<int64_t>(currentHostTime -(sim->getSimTime().inUnit(SIMTIME_NS)/factor));
    }else{
        baseTime = baseTime - sim->getSimTime().inUnit(SIMTIME_NS);
    }
    EV_WARN << "execution Resumed called!! \n";

}

void WarpDriveRealTimeScheduler::advanceSimTime()
{
    int64_t curHostTime = opp_get_monotonic_clock_nsecs();
    int64_t newTime = convertHostTimeToSimTime(curHostTime);
    simtime_t t(newTime, SIMTIME_NS);
    if (!sim->getFES()->isEmpty())
        t = std::min(t, sim->getFES()->peekFirst()->getArrivalTime());
    sim->setSimTime(t);
    EV_WARN << "advance simtime!! "<< t <<"\n";
}


int WarpDriveRealTimeScheduler::receiveUntil(int64_t targetTime)
{
    int64_t currentTime = opp_get_monotonic_clock_nsecs();
    while (targetTime > currentTime) {
        // if there's more than UI_REFRESH_TIME to wait, wait in UI_REFRESH_TIME chunks
        // in order to keep UI responsiveness by invoking getEnvir()->idle()
        int64_t timeout = std::min(UI_REFRESH_TIME, targetTime - currentTime);
        if (receiveWithTimeout(timeout))
            return 1;
        // if we have enough time left we can refresh the UI, because we expect the refresh
        // to take less time than UI_REFRESH_TIME, we waited at most UI_REFRESH_TIME above
        if (targetTime - currentTime > 2 * UI_REFRESH_TIME) {
            if (getEnvir()->idle())
                return -1;
        }
        currentTime = opp_get_monotonic_clock_nsecs();
    }
    return 0;
}


cEvent *WarpDriveRealTimeScheduler::takeNextEvent()
{
    int64_t targetHostTime;

    // calculate target time
    cEvent *event = sim->getFES()->peekFirst();
    if (!event)
        // as far into the future as reasonable (hoping we will never overflow - it is unlikely)
        targetHostTime = INT64_MAX;
    else {
        // use time of next event
        simtime_t eventSimtime = event->getArrivalTime();
        int64_t targetSimTime = eventSimtime.inUnit(SIMTIME_NS);
        targetHostTime = convertSimTimeToHostTime(targetSimTime);
    }

    // if needed, wait until that time arrives
//    int64_t curTime = opp_get_monotonic_clock_nsecs() - baseTime;
//    if (factor != 0){
//        curTime = static_cast<int64_t>(curTime * factor);
//    }
    int64_t curHostTime = opp_get_monotonic_clock_nsecs();
    
    if(targetHostTime != INT64_MAX){
        timeDiffVect.record(curHostTime-targetHostTime);
    }

    if (targetHostTime > curHostTime) {
        //EV_WARN << "target time early: "<< (targetTime-curTime);
        switch (receiveUntil(targetHostTime)) {
            case -1: return nullptr; // interrupted by user
            case 0:  break; // nothing to do
            case 1:  event = sim->getFES()->peekFirst(); break; // received something
            default: ASSERT(false); break;
        }
    }
    else {
        // we're behind -- customized versions of this class may
        // alert if we're too much behind, whatever that means
        // NOTE: this is commented out because it generates too much noise by default
//        int64_t diffTime = curTime - targetTime;
//        EV_TRACE << "We are behind: " << diffTime * 1e-9 << " seconds\n";
        //EV_WARN << "target time behind! current: " << curTime << " target: " << targetTime << " difference: "<< (curTime-targetTime) <<"\n";
    }

    simtime_t releasedEventSimtime = event->getArrivalTime();
    int64_t curReleaseSimTime = convertHostTimeToSimTime(opp_get_monotonic_clock_nsecs());

    int64_t targetTimeReleaseSimTime = releasedEventSimtime.inUnit(SIMTIME_NS);

    if (targetTimeReleaseSimTime > curReleaseSimTime) {
        // this should never happen!
        EV_WARN << "Future event executed to early." << endl;
        //targetTimeRelease = curTimeRelease;
    }

    onTimeCheckVect.record(curReleaseSimTime-targetTimeReleaseSimTime);   //neuer vector der mit aktualisierten werten die targettime zur sim time hier aufzeichnet -> zeigt die event verzögerung

    eventTimesVect.record(convertHostTimeToSimTime(opp_get_monotonic_clock_nsecs()));
    fesLenTrackingVect.record(sim->getFES()->getLength());
    cEvent *tmp = sim->getFES()->removeFirst();
    ASSERT(tmp == event);
    return event;
}

} // namespace inet

