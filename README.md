#### WarpDriveRealTimeScheduler - Time-Dilated Scheduler for OMNeT++

A custom discrete-event scheduler for \*\*OMNeT++\*\* derived from the \*\*INET Framework\*\* RealTimeScheduler. It introduces \*\*time dilation\*\*, allowing wall-clock execution speed to be scaled dynamically or statically relative to simulation time. 

Besides the scheduler, the repository contains the files required to set up virtual network components that use the scheduler for SIL (Software-in-the-Loop) simulations. The software under test can run, for example, in VirtualBox, where the WarpDrivePercentage feature can be configured to match the scheduler's time dilation. This ensures that the software-in-the-loop application and the simulated network run synchronously in time.
 

#### Overview

 

\* \*\*Base Class:\*\* inet::RealTimeScheduler

\* \*\*Core Feature:\*\* Scales the mapping between real-world (wall-clock) time and simulation time by a configurable dilation factor, the realtimescheduler-scaling.

\* \*\*Use Cases:\*\* Hardware-in-the-loop (HIL) testing on slower/faster hosts, co-simulation synchronization, and debugging high-load network scenarios without real-time deadline misses.

 

#### Prerequisites

 

\* \*\*OMNeT++:\*\* Version 6.0.2 

\* \*\*INET Framework:\*\* Version 4.5

\* \*\*Compiler / Build System:\*\* C++14 compatible compiler, opp\_makemake or CMake

 

#### Installation \& Integration


1\. Clone this repository into your OMNeT++ workspace or add it as a submodule inside your project's src/ directory: 

2\. Ensure your project references the \*\*INET\*\* project (in OMNeT++ IDE: \*Project Properties → Project References → check inet\*).

3\. Build the Project.









#### Configuration (omnetpp.ini)

 

 To activate the scheduler, set scheduler-class in your omnetpp.ini file and specify your time dilation parameters: 

 

ini



\[General]

scheduler-class = "warpdrivennetwork::WarpDriveRealTimeScheduler"



Time Dilation Configuration

Factor > 1.0: Simulation runs faster than real time (e.g., 2.0 = 2x faster)

Factor < 1.0: Simulation runs slower than real time (e.g., 0.5 = 2x slower)

Factor = 1.0: Standard real-time behavior

*\*.realtimescheduler-scaling = 0.5



#### How It Works

* \*\*Time Mapping:\*\* Overrides the event scheduling loop from RealTimeScheduler to scale target execution timestamps by the dilation factor (t\_wall = t\_sim / dilationFactor).

* \*\*Drift \& Lag Handling:\*\* \*The if the simulation has too many events for the simsec/sec setting, the simtime will fall behind but try to catch up to the target simtime once there are less events. Through this some events generated through systems interacting with the simulation can be missed.\*



#### Directory Structure

 

 ├── omnet\_modification/

 │	├── src/

 │		├── my\_inet/

 │			├── common/

 │			      ├── scheduler/

 │  							    ├── WarpDriveRealTimeScheduler.h     # Scheduler class declaration

 │ 								 └── WarpDriveRealTimeScheduler.cc    # Time-dilation scheduling logic

 ├── virtual\_network\_scripts/ 							            # Scripts to build up and tear down the virtual network

 │	├──my\_teardown.sh

 │	└── my\_Setup\_TUNTAP.md

 ├── LICENSE

 └── README.md

 

#### License

 

#### Virtual Network

 The virtual network being created contains two bridges and two TAPs. The TAPs are connected to the bringes. The TAPs are for the Simulation to read from and write to, while the bridges are for the VMs to connect to.

