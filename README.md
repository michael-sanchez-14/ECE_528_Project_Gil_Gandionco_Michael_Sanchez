# ECE 528/L - Simulation of Small-Scale Road Interaction 
**CSU Northridge**

**Department of Electrical and Computer Engineering**

## Project Overview

**Project Title:** Simulation of Small-Scale Road Interaction

**Team Members:**
* Michael Sanchez
* Gil Gandionco

Project Statement:
1) Autonomous vehicles need to coordinate at intersections to prevent collisions
2) Vehciles must follow traffic signals and right-of-way rules when crossing/turning
3) Limited sensor information and one-way wireless communication make it challenging

Proposed Solution:
* Develop an automated traffic intersection using two MSP432-controlled robots and use predefined traffic-light sequences to coordinate robot movements

## System Architecture

For the architecture of our system, we decided to use ESP32s to communicate with the MSP432. In order to do this we need to incorporate the ESPNOW protocol. This protocol communicates over 2.4GHz through the use of MAC addresses. Each device has there own MAC address and to communicate we would need to know the specific addresses. To utilize ESPNOW we have 3 total ESP32s, a central one and two recievers that are connected to the two MSP432s, they were connected through pins 4.0-4.4. The central ESP32 would send two messages, one that identifies which MSP432 is card 1 and the other identifies which scenario we are going to show. These messages were both 4 bytes long.

As to how we decide these messages we used two potentiometers. The first one being the car select, if the converted value was below 2048 the ESP32 we labeled as 1 would be identified as car 1, else ESP32 #2 would be car 1. The same idea was used for the stage select, the difference being we have 4 stages meaning each stage has the range of 1024. From comparing the converted value to the specified range we get our stage which is then sent to both of the ESP32s. Doing so allowed us to only rely on one code script for the receiver ESP32s. 

Moving on to the code for the MSP432, this code is based off of what we did in the Line follower lab. The biggest changes were that we implemented a function called Updated_Robot_FSM which is where we counted the intersections the robot has passed through. We counted Intersections because of how we designed the track. We noticed that the Robot will always see 4 intersections, the first is always the stop sign and the last is always ignored. As for intersection 2 and 3 for our scenarios since we do not turn right we ignore intersection 2 and keep going foward. For intersection 3 depending on the stage we are in the robot will either turn or go straight.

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

For the overall design of the project it can be seen through this [image](528finalprojim.png). Through this image you can see the base connections we made for our project. As for the connections between the EPS32s this is not a physical one, they are connected through ESPNOW and the two ESP32s connected to the LaunchPad are connceted physically, the pinouts can be seen in the following table:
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

To test and verify our project we tested out our cases:
1) Robots going straight in different lanes
2) Robots traveling in opposite-direction traffic, one of them going straight while the other turns left
3) Robots approach the intersection perpendicularly, they continue straight
4) Robots are traveling in opposite-direction traffic and both turn left. 

Also to the ESP portion of the lab LEDs and serial print were used to help visually verify that we were getting the correct results. The LEDs would help identify which scenarios we were in, while the serial print statements also helped with this as well as telling us if we successfully connected to each of the ESP32s. As well as other information.

## Demonstration

[video](ece528L_video_task.mp4)

## Conclusion

In conclusion for this project we were able to develop an automated traffic intersection using two MSP432 controlled robots. This was done by implementing stopping and turning behaviors to simulate real world intersection scenarios. During this project we faced many different challenges one of them being that we had to figure out how to implement logic that would ingnore specific tape detections to follow the intended path.

## Known Issues or Limitations

For this project there are no known issues, however the limitations for this project include that the code written for the ESP32's utilize a specific MAC address. To utilize you will need to find your own EPS32's MAC address.

## Author Contribution

* Michael Sanchez
    * worked on the code for the ESP32s
    * contributed to the code for the MSP432
    * Created the track and edited the video
* Gil Gandionco
    * contributed to the code for the MSP432
    * 