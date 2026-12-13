# ECE 528/L - Simulation of Small-Scale Road Interaction 
**CSU Northridge**

**Department of Electrical and Computer Engineering**

## Project Overview


## System Architecture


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

## Conlcusion


## Known Issues or Limitations

For this project there are no known issues, however the limitations for this project include that the code written for the ESP32's utilize a specific MAC address. To utilize you will need to find your own EPS32's MAC address.

## Author Contribution

* Michael Sanchez
* Gil Gandionco