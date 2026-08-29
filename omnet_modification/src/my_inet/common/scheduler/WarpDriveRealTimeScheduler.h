/**
 * file: WarpDriveRealtimeScheduler.h
 * @author: Philipp Schneider
 * @version: 1.0
 * @date_of_creation(YYYY.MM.DD): 2026.01.21
 * @date_last_modified(YYYY.MM.DD): 2026.08.29
 *
 */

#ifndef __INET_WARPDRIVEREALTIMESCHEDULER_H
#define __INET_WARPDRIVEREALTIMESCHEDULER_H

#define WANT_WINSOCK2

#include <omnetpp.h>
#include "inet/common/scheduler/RealTimeScheduler.h"

using namespace inet;
namespace warpdrivennetwork {

/**
 * This class is to extends the RealTimeScheduler of the inet-framework to accept
 * like the OMNETPP cRealTimeScheduler a factor to slow down or speed up time.
 * The RealTimeScheduler provides a real time scheduling mechanism so events are
 * executed according to the time of the underlaying OS. Time values are measured
 * in nanoseconds.
 * The WarpDriveRealTimeScheduler accepts a scaling factor, so the SimulationTime
 * can be sped up or slowed down.
 */

class INET_API WarpDriveRealTimeScheduler : public RealTimeScheduler
{

    double factor = 0; //factor to do scaling 2.0 means twice as fast, as wall clock speed, 0.5 means half the speed.

  protected:
    cOutVector timeDiffVect;
    cOutVector eventTimesVect;
    cOutVector fesLenTrackingVect;
    cOutVector onTimeCheckVect;

    /**
     * Advances the simulation time
     *
     * Time-domain: Simulation time
     */
    virtual void advanceSimTime();

    /**
     * Reads all registered file descriptors and notifies the corresponding
     * callback interfaces until target time is reached.
     * Returns:
     *  +1 means something received, must continue
     *   0 means target time reached
     *  -1 means interrupted by user
     *
     *  Time-domain: Host time
     */
    virtual int receiveUntil(int64_t targetTime); // in nanoseconds, as returned by opp_get_monotonic_clock_nsecs()


    /**
     * Returns: corresponding simulation time to given host time
     */
    virtual int64_t convertHostTimeToSimTime(int64_t hostTime);

    /**
     * Returns: corresponding host time to given simulation time
     */
    virtual int64_t convertSimTimeToHostTime(int64_t simtime);

  public:
    WarpDriveRealTimeScheduler();
    virtual ~WarpDriveRealTimeScheduler();

    /**
     * Called at the beginning of a simulation run.
     *
     * Time-domain: Host time
     */
    virtual void startRun() override;

    /**
     * Recalculates "base time" from current wall clock time.
     *
     * Time-domain: Host time
     */
    virtual void executionResumed() override;

    /**
     * Scheduler function -- it comes from the cScheduler interface.
     *
     * Time-domain: Host time
     */
    virtual cEvent *takeNextEvent() override;
};

} // namespace inet

#endif

