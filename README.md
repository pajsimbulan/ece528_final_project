# ECE 528/L - Final Project: PID Line Follower

**CSU Northridge**

**Department of Electrical and Computer Engineering**

Paul Simbulan, Fall 2026

[Final project report (PDF)](docs/ece528_final_project_report.pdf) · [Word copy](docs/ece528_final_project_report.docx) · [Presentation slides](docs/ECE528-PID-Line-Follower-Final-Presentation.pptx) · [Original proposal](docs/ece528_final_project_proposal.pdf)

## Project Overview

My goal was to implement and tune a PID controller on the TI-RSLK MAX line follower. I reused the MSP432P401R LaunchPad, the eight-channel QTRX reflectance array, and the motor hardware from Labs 1–3 [1]. I compared the PID controller with the Lab 3 fixed-steering controller on the same taped course.

## System Architecture

Timer A1 interrupts every 1 ms. The firmware starts a reflectance measurement on one tick and reads it on the next, so it gets a fresh sensor mask every 2 ms. The Lab 3 controller uses the mask to choose a preset steering command. The PID controller uses a weighted average of the active sensors to estimate how far the tape is from the center.

P uses the current error, I accumulates error over time, and D uses the change in error between readings [2–4]. The firmware filters D, limits the integral buildup, and clamps the total correction to ±1200 PWM counts. It adds the correction to the left PWM and subtracts it from the right PWM, using a base command of 2500 counts per wheel.

SW1 changes the mode. The RGB LED shows blue for Lab 3 and green for PID. SW2 clears the stop state and resets the steering history. The robot waits for centered tape before it starts. While running, it stops on an all-white (`0x00`) or all-black (`0xFF`) reading. I left the bumpers out of the final stop logic after getting inconsistent readings during setup.

![Final system block diagram](screenshots_videos/architecture_png.png)


## Interfaces and Peripherals Used

Timer A0 generates the motor PWM, Timer A1 schedules the sensor readings, and SysTick keeps elapsed time. GPIO controls the motor directions, enables, and LEDs. The firmware initializes eUSCI_A0 UART for diagnostics.

| Function | MSP432 connection |
| --- | --- |
| Reflectance sensor outputs 0–7 | P7.0–P7.7 |
| Even and odd IR emitter control | P5.3 and P9.2 |
| Left and right motor PWM | P2.7 / TA0.4 and P2.6 / TA0.3 |
| Left and right motor direction | P5.4 and P5.5 |
| Left and right motor enable (nSLEEP) | P3.7 and P3.6 |
| Mode and start buttons | P1.1 (SW1) and P1.4 (SW2) |
| Red stop LED and RGB mode LED | P1.0 and P2.0–P2.2 |
| USB serial diagnostics | P1.2 RX and P1.3 TX |

The firmware project can be imported into Code Composer Studio as an existing CCS project. It targets the MSP432P401R and is configured for TI ARM compiler 20.2.7.LTS.

## Verification and Testing

I used 3/4-inch black tape on four white poster boards. After checking the mode LEDs and start/stop behavior, I recorded five runs in each mode from the same marked start. I counted a run as complete when the robot reached the finish marker. The tuned gains were `Kp = 225`, `Ki = 5.0`, and `Kd = 0.30`.

| Controller | Runs | Completed |
| --- | ---: | ---: |
| Lab 3 fixed steering | 5 | 0 of 5 |
| Tuned PID | 5 | 5 of 5 |

![Side-by-side recording of one Lab 3 run and one PID run](screenshots_videos/lab3_vs_pid_run1.gif)

*Run 1 from each controller at 2× speed. The full ten-run demo is linked below.*

At `Kp = 100`, the robot turned too little and lost the line. At `Kp = 350`, it cleared the bend but swung wide. I used `Kp = 225` in the final runs. The P-only, PD, and PID clips show the steering on the bend and straight. I did not run separate gain sweeps for I or D. Wrinkles and changes in the tape width made small differences in recovery hard to judge from the videos.

[Final track](screenshots_videos/final_track.jpg) · [Overhead recording setup](screenshots_videos/setup.jpg) · [Tape close-up](screenshots_videos/tape_terrain_upclose.jpg)

## Project Demonstration (Video Links)

- [PID Line Follower Demo on YouTube](https://youtu.be/1ytT1zx-veo). Five PID runs, five Lab 3 runs, and a comparison of all ten runs in one view. The footage is silent and plays at 2× speed.
- [Download the demo MP4](screenshots_videos/ECE528-PID-Line-Follower-Demo.mp4) or browse the [original MOV recordings](screenshots_videos/original_recordings/) and [screenshots](screenshots_videos/).

## Conclusion

The tuned PID controller completed all five recorded runs, while the Lab 3 controller did not complete the course. The gain tests showed why I needed enough correction to enter the bend while keeping the robot from swinging wide. The project helped me see how changes in the sensor readings affect the steering commands on the actual robot.

## References

1. A. Nanas, ECE 528/L Labs 1–3, Motor Control, Reflectance Sensor, and Line Follower, Fall 2026.
2. B. Douglas, [Understanding PID Control, Part 1](https://www.mathworks.com/videos/understanding-pid-control-part-1-what-is-pid-control--1527089264373.html), MathWorks, 2018.
3. B. Douglas, [A PID Tuning Guide](https://www.mathworks.com/videos/understanding-pid-control-part-4-a-pid-tuning-guide-1531124725727.html), MathWorks, 2018.
4. Texas Instruments, [TI-RSLK Module 17, Control Systems](https://www.ti.com/video/5615458906001), 2017.
