
(A) STM32 Industrial Fan Controller Project Overview 

A bare-metal embedded fan controller prototype developed using the STM32F401RE microcontroller. The project explores the integration of analog temperature sensing, DMA-based data acquisition, hardware timers, PWM motor control, interrupt-driven processing and serial communication.

Peripheral configuration is implemented directly through memory-mapped registers without relying on STM32 HAL APIs for peripheral control.

Hardware Requirements :-
 1) STM32 NUCLEO-F401RE development board 
 2) ARM Cortex-M4 microcontroller 
 3) LM35 temperature sensor 
 4) L298N motor driver 
 5) 12 V DC fan 
 6) External motor power supply 
 7) USB connection for programming and debugging 
 
 Technical Features :- 
 1) Bare-metal embedded C programming 
 2) Custom memory-mapped peripheral structures 
 3) 12-bit ADC regular and injected conversions 
 4) Hardware-triggered ADC sampling 
 5) DMA double-buffer architecture 
 6) Half-transfer and transfer-complete interrupts 
 7) Hardware-generated PWM 
 8) GPIO-based motor direction control 
 9) Interrupt-driven USART communication implementation 
 10) Hexadecimal ASCII encoding of ADC samples 
 11) ADC analog watchdog configuration 
 12) Experimental ADC overrun recovery logic 
 
 
(B) System Architecture :-
             The LM35 provides an analog voltage to ADC1. Regular ADC conversions are transferred into SRAM through DMA double buffering, while injected conversions provide temperature estimates through interrupt-driven processing.

TIM2 generates PWM signals for the L298N motor driver. TIM3 is configured to generate periodic compare events for injected ADC conversions.

The firmware also implements a USART communication path intended for transmitting encoded ADC readings to a host computer.


 (C) Peripheral Configuration :- 
     PERIPHERAL                      ||                            PURPOSE
                             
    1)  GPIOA                      -->                          Analog input, PWM, motor direction and USART
    2)  ADC1                       -->                          Analog temperature signal acquisition
    3)  DMA2 Stream 0              -->                          ADC-to-memory data transfer
    4)  TIM2 Channel 1             -->                          Motor PWM generation 
    5)  TIM3 Channel 2             -->                          Injected ADC conversion trigger
    6)  USART2                     -->                          Serial communication
    7)  NVIC                       -->                          Interrupt management 
      
      
    (D)  Pin Configuration :- 


     PIN                            ||                   FUNCTION
     
   1) PA0                         -->                   LM35 analog input
   2) PA2                         -->                   USART2 TX
   3) PA3                         -->                   USART2 RX
   4) PA5                         -->                   TIM2 PWM output
   5) PA7                         -->                   Motor driver IN1
   6) PA8                         -->                   Motor driver IN2



   (E) Timing Configuration :- 

Assuming a 16 MHz peripheral timer clock:

1) PWM frequency: 20 kHz 
2) TIM3 compare event frequency: 10 Hz 
3) USART nominal baud rate: 115200 
4) USART frame configuration: 7O1 
5) ADC resolution: 12 bits 
6) DMA buffer capacity: 2 × 1,000 samples 


(F) Hardware Validation :- 

The firmware was tested on physical hardware using the STM32 NUCLEO-F401RE development board.

1) Fan operation was successfully demonstrated. 
2) ADC readings were observed through debugger register and variable inspection. 
3) End-to-end serial telemetry was not validated because terminal configuration was incomplete.


(G) Current Development Status :- 

This repository represents a hardware-tested development prototype.

The current firmware uses a fixed PWM duty cycle for motor operation. Dynamic temperature-dependent PWM control is present as commented experimental logic and remains to be validated.

(H) Future Improvements :- 

1) Implement and validate temperature-dependent fan speed control. 
2) Verify DMA buffer synchronization. 
3) Implement robust buffer bounds protection. 
4) Improve ADC acquisition and USART throughput coordination. 
5) Complete serial telemetry validation. 
6) Optimize SRAM utilization. 
7) Implement fault detection and fail-safe motor control. 
8) Perform extended hardware reliability testing. 

 (I) Development Environment :-  STM32CubeIDE , Embedded C , ARM GCC toolchain , ST-LINK hardware debugger 
 
 
 (J) Project Objective :-
 
      To develop a fundamental understanding of microcontroller architecture, peripheral interactions, interrupt-driven firmware, hardware synchronization and embedded control systems through direct register-level implementation.