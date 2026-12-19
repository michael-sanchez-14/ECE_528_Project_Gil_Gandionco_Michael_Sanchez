# ECE 528/L - Simulation of Small-Scale Road Interaction 
**CSU Northridge**

**Department of Electrical and Computer Engineering**

## Project Overview

**Project Title:** Simulation of Small-Scale Road Interaction

**Team Members:**
* Michael Sanchez
* Gil Gandionco

Problem Statement:
1) Autonomous vehicles need to coordinate at intersections to prevent collisions
2) Vehciles must follow traffic signals and right-of-way rules when crossing/turning
3) Limited sensor information and one-way wireless communication make it challenging

Proposed Solution:
* Develop an automated traffic intersection using two MSP432-controlled robots and use predefined traffic-light sequences to coordinate robot movements

## System Architecture

The system architecture involves using ESP32s to communicate with the MSP432. The design involves using ESP-NOW protocol which is a fast, low power wireless communication protocol that lets the ESP32s communicate with each other using MAC addresses. The transmitter sends a wifi frame containing the data payload and the destination MAC address. The receiver ESP listens on the same WIFI channel. It checks the destination MAC address and ignores it if it does not match its own MAC address. If it matches, the receiver sends a hardware-level ACK. The ACK is a WIFI control frame whose sole purpose is to confirm that the handshake was successful. The protocol communicates over 2.4 GHz WIFI channel. 

The design uses a total of 3 ESP32s: a central controller and two receivers. The central controller uses ESP-NOW to transmit signals to both receivers. Each receiver are connected to a MSP432s. Once the signals are received, the receiving ESP32s communicates the information to their respective MSP432s through GPIO pins. The ESP32s connect to pins 4.0-4.4 of the MSP432. 

The central ESP32 would send two messages: one that identifies which MSP432 is car 1 and the other identifies which scenario to execute. The messages are both 4 bytes long.

These messages are selected from two potentiometers. The first one being the car select. If the converted value was below 2048, the ESP32 that is labeled as 1 would be identified as car 1 while the ESP32 #2 would be car 2. It is also similar to the scenario select. However, the difference is that each stage has a range of 1024. By comparing the converted value to the specified range, the central traffic control sends the message of which scenario stage to execute to both of the ESP32s. The design allows for a simplied controller logic that relies on one code script for the receiver ESP32s. 

The code for the MSP432 is taken from the Line follower lab. The biggest changes were that implementing a function called Updated_Robot_FSM which counts the number of intersections the robot has passed through. The Intersection counter is designed to ignore certain intersections on the robot track course. The robot will encounter 4 intersections. The first intersection stops the robot to simulate waiting for a stop sign while the last is always ignored. As for intersection 2 and 3, the scenarios are not set to turn right so intersection 2 is ignored, and the robot continues moving foward. The robot's response to the third intersection depends on if the scenario requires the robot to turn or go straight.

```
void Update_Robot_FSM(uint8_t sensor, int32_t Position)
{
    if (sensor == 0xFF)
    {
        if (!intersection_active)
        {
            intersection_active = 1;
            intersection_count++;
            if (intersection_count == 1)
            {
                robot_state = WAIT_AT_FIRST_INTERSECTION;
                stop_start_ms = Timer_A1_ms_elapsed;
                if ((P4->IN & 0x01) == 0)
                {
                    stop_delay_ms = 2500;
                }
                else
                {
                    stop_delay_ms = 2000;
                }
                Motor_Stop();
            }
            else if (intersection_count == 2)
            {
                robot_state = MOVE_FORWARD;
            }
            else if (intersection_count == 3)
            {
                if (Should_Turn_Left())
                {
                    robot_state = TURN_LEFT;
                    turn_left_phase = 0;
                    center_clear_count = 0;
                    turn_start_ms = Timer_A1_ms_elapsed;
                }
                else
                {
                    robot_state = MOVE_FORWARD;
                }
            }
            else
            {
                robot_state = MOVE_FORWARD;
            }
        }
    }
```

## Interfaces and Peripherals Used

For this project we uesd the following peripherals on the MSP432:
* GPIO
* TIMER_A1
* SYSTICK TIMER
* PWM
* EUSCI_A0 UART

As for the ESP32 we utilize the following peripherals:
* GPIO
* ADC
* Wi-Fi
* ESPNOW
* UART

The design of the project can be seen through this [block diagram](528finalprojim.png). The image showcases how each block interacts with each other. The communication between the EPS32s are wireless and are connected through ESPNOW. However, the two ESP32s have physical connections to the LaunchPad.

The pinouts can be seen in the following tables:

| MSP432 Pins      | Function                      |
|------------------|-------------------------------|
| P5.4, P5.5       | Motor Direction               |
| P3.6, P3.7       | Motor Driver Enable/Sleep     |
| P2.6, P2.7       | PWM                           |
| P2.0, P2.1, P2.2 | RGB LED                       |
| P7.0 - P7.7      | Reflectance Sensor            |
| P5.3, P9.2       | Reflectance Sensor Controller |
| P4.0 - P4.4      | Receives ESP-NOW Signals      |

| ESP32 Sender Pins | Function                              |
|-------------------|---------------------------------------|
| 35                | Car select Potentiometer(10kohm)      |
| 34                | Stage select Potentiometer(10kohm)    |
| 12,13,14,26,27    | LEDs                                  |

| ESP32 Reciever Pins | Function                            |
|---------------------|-------------------------------------|
| 2                   | Car select output                   |
| 4,5,18,19           | Stage select output                 |

## Verification and Testing

To test and verify the design, there were 4 different scenarios:
1) Robots going straight in different lanes
2) Robots traveling in opposite-direction traffic, one of them going straight while the other turns left
3) Robots approach the intersection perpendicularly and both continue traveling straight
4) Robots are traveling in opposite-direction traffic and both turn are turning left. 

The ESP communication process uses LEDs and serial print to verify that the results. The LEDs and serial print statements would identify which scenario is currently being executed. Additionally, the serial print statements highlight if the connection was successful between each of the ESP32s.

## Demonstration

[video](ece528L_video_task.mp4)

## Conclusion

The project performed an automated traffic intersection using two MSP432 controlled robots. The implementation of stopping and turning behaviors simulate real world intersection scenarios. The challenges for the project was implementing the logic that would ignore specific tape detections to follow the intended path.

## Known Issues or Limitations

The project had no known issues.

However, the limitations are that the design has one-way communication. The central ESP32 cannot receive real-time position or status updates from the robots. The robots also cannot detect nearby robots or obstacles. The design also uses a predefined traffic sequence rather than dynamic based traffic conditions. The robots also operate on predefined black-tape paths and cannot independently navigate in unfamiliar environments.

## Author Contribution

* Michael Sanchez
    * worked on the code for the ESP32s
    * contributed to the code for the MSP432
    * Created the track and edited the video
* Gil Gandionco
    * contributed to the code for the MSP432