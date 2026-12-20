
#include <stdint.h>
#include <stdbool.h>

 // #define PSC (*((volatile uint32_t*)0x40000028))
 // #define ARR (*((volatile uint32_t*)0x4000002c))
#define AHB1ENR (*((volatile uint32_t*)0x40023830))
#define APB1ENR (*((volatile uint32_t*)0x40023840))
#define APB2ENR (*(volatile uint32_t*)0x40023844)
// Common ADC register for Temp Sensor setup
#define ADC_CCR (*((volatile uint32_t*)0x40012304))
#define CT ((DMA2->S0CR >> 19) & 1U)

 uint16_t adc_buffer0[1000];
 uint16_t adc_buffer1[1000];
 uint16_t nibble;
 uint16_t ascii[6000];
 uint16_t usart2_buffer[6000];
 bool volatile half_flag_set0= false; bool volatile transfer_complete_flag_set0 = false; bool volatile half_flag_set1= false;bool volatile transfer_complete_flag_set1 = false; bool volatile txe_flag_set= false;
 bool volatile tc_flag_set= false; bool volatile rxne_flag_set = false; uint16_t j=0; bool ascii_ready= false; volatile uint32_t adc_value = 0; volatile float temperature_C = 0.0f;


         typedef struct {
    	   volatile uint32_t MODER;
    	   volatile uint32_t OTYPER;
    	   volatile uint32_t OSPEEDR;
    	   volatile uint32_t PUPDR;
    	   volatile uint32_t IDR;
    	   volatile uint32_t ODR;
    	   volatile uint32_t BSRR;
    	   volatile uint32_t LCKR;
    	   volatile uint32_t AFRL;
    	   volatile uint32_t AFRH;
       }GPIO_Typedef;

         typedef struct{
        	 volatile uint32_t NVIC_ISER0;
        	 volatile uint32_t NVIC_ISER1;
        	 volatile uint32_t NVIC_ISER2;
        	 volatile uint32_t NVIC_ISER3;
        	 volatile uint32_t NVIC_ISER4;
        	 volatile uint32_t NVIC_ISER5;
        	 volatile uint32_t NVIC_ISER6;
        	 volatile uint32_t NVIC_ISER7;
        	 volatile uint32_t NVIC_ICER0;
        	 volatile uint32_t NVIC_ICER1;
        	 volatile uint32_t NVIC_ICER2;
        	 volatile uint32_t NVIC_ICER3;
        	 volatile uint32_t NVIC_ICER4;
        	 volatile uint32_t NVIC_ICER5;
        	 volatile uint32_t NVIC_ICER6;
        	 volatile uint32_t NVIC_ICER7;
        	 volatile uint32_t NVIC_ISPR0;
        	 volatile uint32_t NVIC_ISPR1;
        	 volatile uint32_t NVIC_ISPR2;
        	 volatile uint32_t NVIC_ISPR3;
        	 volatile uint32_t NVIC_ISPR4;
        	 volatile uint32_t NVIC_ISPR5;
        	 volatile uint32_t NVIC_ISPR6;
        	 volatile uint32_t NVIC_ISPR7;
        	 volatile uint32_t NVIC_ICPR0;
        	 volatile uint32_t NVIC_ICPR1;
        	 volatile uint32_t NVIC_ICPR2;
        	 volatile uint32_t NVIC_ICPR3;
        	 volatile uint32_t NVIC_ICPR4;
        	 volatile uint32_t NVIC_ICPR5;
        	 volatile uint32_t NVIC_ICPR6;
        	 volatile uint32_t NVIC_ICPR7;
        	 volatile uint32_t NVIC_IABR0;
        	 volatile uint32_t NVIC_IABR1;
        	 volatile uint32_t NVIC_IABR2;
        	 volatile uint32_t NVIC_IABR3;
        	 volatile uint32_t NVIC_IABR4;
        	 volatile uint32_t NVIC_IABR5;
        	 volatile uint32_t NVIC_IABR6;
        	 volatile uint32_t NVIC_IABR7;
        	 volatile uint32_t NVIC_IPR0;
        	 volatile uint32_t NVIC_IPR1;
        	 volatile uint32_t NVIC_IPR2;
        	 volatile uint32_t NVIC_IPR3;
        	 volatile uint32_t NVIC_IPR4;
        	 volatile uint32_t NVIC_IPR5;
        	 volatile uint32_t NVIC_IPR6;
        	 volatile uint32_t NVIC_IPR7;
        	 volatile uint32_t NVIC_IPR8;
        	 volatile uint32_t NVIC_IPR9;
        	 volatile uint32_t NVIC_IPR10;
        	 volatile uint32_t NVIC_IPR11;
        	 volatile uint32_t NVIC_IPR12;
        	 volatile uint32_t NVIC_IPR13;
        	 volatile uint32_t NVIC_IPR14;
        	 volatile uint32_t NVIC_IPR15;
        	 volatile uint32_t NVIC_IPR16;
        	 volatile uint32_t NVIC_IPR17;
        	 volatile uint32_t NVIC_IPR18;
        	 volatile uint32_t NVIC_IPR19;
        	 volatile uint32_t NVIC_IPR20;
        	 volatile uint32_t NVIC_IPR21;
        	 volatile uint32_t NVIC_IPR22;
        	 volatile uint32_t NVIC_IPR23;
        	 volatile uint32_t NVIC_IPR24;
        	 volatile uint32_t NVIC_IPR25;
        	 volatile uint32_t NVIC_IPR26;
        	 volatile uint32_t NVIC_IPR27;
        	 volatile uint32_t NVIC_IPR28;
        	 volatile uint32_t NVIC_IPR29;
        	 volatile uint32_t NVIC_IPR30;
        	 volatile uint32_t NVIC_IPR31;
        	 volatile uint32_t NVIC_IPR32;
        	 volatile uint32_t NVIC_IPR33;
        	 volatile uint32_t NVIC_IPR34;
        	 volatile uint32_t NVIC_IPR35;
        	 volatile uint32_t NVIC_IPR36;
        	 volatile uint32_t NVIC_IPR37;
        	 volatile uint32_t NVIC_IPR38;
        	 volatile uint32_t NVIC_IPR39;
        	 volatile uint32_t NVIC_IPR40;
        	 volatile uint32_t NVIC_IPR41;
        	 volatile uint32_t NVIC_IPR42;
        	 volatile uint32_t NVIC_IPR43;
        	 volatile uint32_t NVIC_IPR44;
        	 volatile uint32_t NVIC_IPR45;
        	 volatile uint32_t NVIC_IPR46;
        	 volatile uint32_t NVIC_IPR47;
        	 volatile uint32_t NVIC_IPR48;
        	 volatile uint32_t NVIC_IPR49;
        	 volatile uint32_t NVIC_IPR50;
        	 volatile uint32_t NVIC_IPR51;
        	 volatile uint32_t NVIC_IPR52;
        	 volatile uint32_t NVIC_IPR53;
        	 volatile uint32_t NVIC_IPR54;
        	 volatile uint32_t NVIC_IPR55;
        	 volatile uint32_t NVIC_IPR56;
        	 volatile uint32_t NVIC_IPR57;
        	 volatile uint32_t NVIC_IPR58;
        	 volatile uint32_t NVIC_IPR59;
         }NVIC_Typedef;

                     typedef struct{
                    	 volatile uint32_t CR1;
                    	 volatile uint32_t CR2;
                    	 volatile uint32_t SMCR;
                    	 volatile uint32_t DIER;
                    	 volatile uint32_t SR;
                    	 volatile uint32_t EGR;
                    	 volatile uint32_t CCMR1;
                    	 volatile uint32_t CCMR2;
                    	 volatile uint32_t CCER;
                    	 volatile uint32_t CNT;
                    	 volatile uint32_t PSC;
                    	 volatile uint32_t ARR;
                    	 volatile uint32_t RESERVED0;
                    	 volatile uint32_t CCR1;
                    	 volatile uint32_t CCR2;
                    	 volatile uint32_t CCR3;
                    	 volatile uint32_t CCR4;
                    	 volatile uint32_t DCR;
                    	 volatile uint32_t DMAR;
                    	 volatile uint32_t OR;
                     }TIM2_Typedef;

                  typedef struct{
                    	 volatile uint32_t SR;
                    	 volatile uint32_t CR1;
                    	 volatile uint32_t CR2;
                    	 volatile uint32_t SMPR1;
                    	 volatile uint32_t SMPR2;
                    	 volatile uint32_t JOFR1;
                    	 volatile uint32_t JOFR2;
                    	 volatile uint32_t JOFR3;
                    	 volatile uint32_t JOFR4;
                    	 volatile uint32_t HTR;
                    	 volatile uint32_t LTR;
                    	 volatile uint32_t SQR1;
                    	 volatile uint32_t SQR2;
                    	 volatile uint32_t SQR3;
                    	 volatile uint32_t JSQR;
                    	 volatile uint32_t JDR1;
                    	 volatile uint32_t JDR2;
                    	 volatile uint32_t JDR3;
                    	 volatile uint32_t JDR4;
                    	 volatile uint32_t DR;
                     }ADC_TYPEDEF;

                     typedef struct {
                    	 volatile uint32_t LISR;
                    	 volatile uint32_t HISR;
                    	 volatile uint32_t LIFCR;
                    	 volatile uint32_t HIFCR;
                    	 volatile uint32_t S0CR;
                    	 volatile uint32_t S0NDTR;
                    	 volatile uint32_t S0PAR;
                    	 volatile uint32_t S0M0AR;
                    	 volatile uint32_t S0M1AR;
                    	 volatile uint32_t S0FCR;
                    	 volatile uint32_t S1CR;
                    	 volatile uint32_t S1NDTR;
                    	 volatile uint32_t S1PAR;
                    	 volatile uint32_t S1M0AR;
                    	 volatile uint32_t S1M1AR;
                    	 volatile uint32_t S1FCR;
                    	 volatile uint32_t S2CR;
                    	 volatile uint32_t S2NDTR;
                    	 volatile uint32_t S2PAR;
                    	 volatile uint32_t S2M0AR;
                    	 volatile uint32_t S2M1AR;
                    	 volatile uint32_t S2FCR;
                    	 volatile uint32_t S3CR;
                    	 volatile uint32_t S3NDTR;
                    	 volatile uint32_t S3PAR;
                    	 volatile uint32_t S3M0AR;
                    	 volatile uint32_t S3M1AR;
                    	 volatile uint32_t S3FCR;
                    	 volatile uint32_t S4CR;
                    	 volatile uint32_t S4NDTR;
                    	 volatile uint32_t S4PAR;
                    	 volatile uint32_t S4M0AR;
                    	 volatile uint32_t S4M1AR;
                    	 volatile uint32_t S4FCR;
                    	 volatile uint32_t S5CR;
                    	volatile uint32_t S5NDTR;
                    	 volatile uint32_t S5PAR;
                    	 volatile uint32_t S5M0AR;
                    	 volatile uint32_t S5M1AR;
                    	 volatile uint32_t S5FCR;
                    	 volatile uint32_t S6CR;
                    	 volatile uint32_t S6NDTR;
                    	 volatile uint32_t S6PAR;
                    	 volatile uint32_t S6M0AR;
                    	 volatile uint32_t S6M1AR;
                    	 volatile uint32_t S6FCR;
                    	 volatile uint32_t S7CR;
                    	 volatile uint32_t S7NDTR;
                    	 volatile uint32_t S7PAR;
                    	 volatile uint32_t S7M0AR;
                    	 volatile uint32_t S7M1AR;
                    	 volatile uint32_t S7FCR;
                     }DMA2_TYPEDEF;

                     typedef struct{
                    	 volatile uint32_t SR;
                    	 volatile uint32_t DR;
                    	 volatile uint32_t BRR;
                    	 volatile uint32_t CR1;
                    	 volatile uint32_t CR2;
                    	 volatile uint32_t CR3;
                    	 volatile uint32_t GTPR;
                     }USART2_Typedef;

           	           volatile NVIC_Typedef *NVIC= (volatile NVIC_Typedef *)0xe000e100;
           	           volatile TIM2_Typedef *TIM2 = (volatile TIM2_Typedef *)0x40000000;
           	           volatile TIM2_Typedef *TIM3 = (volatile TIM2_Typedef *)0x40000400;
           	           volatile ADC_TYPEDEF *ADC = (volatile ADC_TYPEDEF *)0x40012000;
           	           volatile DMA2_TYPEDEF * DMA2 = (volatile DMA2_TYPEDEF *)0x40026400;
           	           volatile GPIO_Typedef *GPIOA = (volatile GPIO_Typedef *)0x40020000;
           	           volatile GPIO_Typedef *GPIOC = (volatile GPIO_Typedef *)0x40020800;
           	          // volatile GPIO_Typedef *GPIOB = (volatile GPIO_Typedef *)0x40020400;
           	           volatile USART2_Typedef *USART2 = (volatile USART2_Typedef *)0x40004400;


           	          // volatile uint32_t stable= (1U<<13);
           	          // volatile uint32_t count=0;

           	        // Interrupt Service Routine for TIM2 Update Event

           	         /* void TIM2_IRQHandler(void){
           	        	volatile uint32_t current= GPIOC->IDR &= (1U<<13);

           	        	  if(TIM2->SR & (1U<<0)){
           	        	      if(stable==current){
           	        	    	  count=0;
           	        	      }else{
           	        	    	  count++;
           	        	         if(count >= 5){
           	        	        	 stable=current;
           	        	        	 count=0;
           	        	         }
           	        	          GPIOA->ODR ^=(1U<<5);
           	        	      }
           	          }
           	        	  TIM2->SR |= (1U<<0);
           	          }
           	            */

           	           void ADC_SETUP(void){
           	        	   APB2ENR |= (1U<<8);// ENABLE THE ADC1 CLOCK
           	        	   ADC->CR2 |= (1U<<0);// ENABLE ADON BIT TO POWER ON ADC
           	        	   ADC->CR1 |= (0b00000<<0); // THESE SELECT THE INPUT CHANNEL TO BE GUARDED BY THE ANALOG WATCHDOG, FOR INPUT CHANNEL 0 IT IS 0
           	        	   ADC->SMPR2 |= (0b001<<0);// SAMPLING TIME OF 15 CYCLE MEANS TOTAK CONVERSION TIME IS 15 + 12 = 27 CYCLE
           	        	  // ADC_CCR |= (1U<<23); // SET THE TSVREFE BIT TO WAKE UP THE TEMPERATURE SENSOR FROM POWER DOWN MODE
           	        	  // ADC_CCR &= ~(1U<<22);// DISABLED VBATE
           	        	ADC->SQR1 &= ~(0b0000<<20);
           	        	   ADC->SQR1 |= (0b0000<<20);//THE TOTAL NO. OF REGULAR CONVERSION MUST BE WRITTEN, HERE IT IS 1
           	        	 ADC->JSQR &= ~(0b11<<20);
           	        	   ADC->JSQR |= (0b00<<20); // THE TOTAL NO. OF INJECTED CONVERSION MUST BE WRITTEN, HERE IT IS 1
           	        	ADC->SQR3 &= ~(0b11111<<0);// CLEAR BITS [4:0]
           	        	   ADC->SQR3 |= (0b00000<<0);// WRITE CHANNEL 1 IN THE SEQUENCE
           	        	 ADC->JSQR &= ~(0b00000<<15);// CLEAR BITS [19:15]
           	        	   ADC->JSQR |= (0b00000<<15);// WRITE INJECTED CHANNEL 0 IN THE SEQUENCE
           	        	ADC->CR2 &= ~(0b11<<20);
           	        	   ADC->CR2 |= (0b01<<20);//EXTERNAL TRIGGER ENABLE FOR INJECTED CHANNELS, TRIGGER DETECTION ON RISING EDGES
           	        	ADC->CR2 &= ~(0b1111<<16);
           	        	   ADC->CR2 |= (0b0100<<16);// EXTERNAL EVENT TRIGGER SELECTION FOR INJECTED CHANNELS , HERE TIM3_CH2 IS THE EXTERNAL TRIGGER EVENT
           	        	   ADC->CR2 |= (1U<<30);// ENABLE SWSTART WHICH STARTS THE ADC USING SOFTWARE CODING
                           ADC->CR2 |= (1U<<1);// ENABLE CONT BIT TO START CONTINUOUS MODE
           	        	   ADC->CR1 |= (1U<<9); // ANALOG WATCHDOG IS ENABLE ON SINGLE CHANNEL
           	        	   ADC->CR1 |= (1U<<23); // ANALOG WATCH DOG ENABLED ON REGULAR CHANNEL
           	        	 //  ADC->CR1 |= (1U<<22); // ANALOG WATCHDOG ENABLED ON INJECTED CHANNEL
           	        	  // ADC->CR1 |= (1U<<6);// ANALOG WATCHDOG INTERRUPT IS ENABLED
           	        	// Define the 12-bit digital threshold values
           	        	ADC->LTR = 0;  // Equivalent to roughly 0V
           	        	ADC->HTR = 3850;  // Equivalent to 3.1V max digital saturation

           	        	   ADC->CR2 &= ~(1U<<11);// DATA ALIGNMENT IS RIGHT SIDE
           	        	   ADC->CR1 |= (0b00<<24); // FAST CONVERSION MODE FOR 12 BIT ADC
           	        	   ADC->CR1 |= (1U<<7);// Interrupt enable for injected channels

           	        	   // USING DMA
           	        	   ADC->CR2 |= (1U<<8);// DMA MODE ENABLE FOR ADC
    	        	       ADC->CR2 |= (1U<<9);// DMA REQUESTS ARE ISSUED AS LONG AS DATA ARE CONVERTED AND DMA =1
    	             	 // ADC->CR1 |= (1U<<26);// OVERRUN INTERRUPPT IS ENABLELED

           	           }

           	           void TIM3_SETUP(void){
           	        	 TIM3->SMCR &= ~(7U<<000);// THE CLOCK SOURCE IS INTERNAL CLOCK
           	             TIM3->PSC = 15999;// Frequency Prescaler now 16MHz / (15999 + 1) = 1000Hz counter clock
           	             TIM3->ARR = 99; // Auto-Reload value (determines period) now 1000Hz / (99 + 1) = 10 Hz time period
           	             TIM3->CCR2 = (TIM3->ARR)/2; // compare event halfway through each timer period
           	             // Channel 2 output compare mode: toggle on match
           	        	 TIM3->CCMR1 &= ~(7U<<12);
           	        	 TIM3->CCMR1 |= (3U<<12);
           	        	 TIM3->CCER |= (1U<<4); // enable channel 2 compare output/event
           	             TIM3->EGR |= (1U<<0); // Load PSC and ARR
           	             TIM3->SR = 0; // Clear flags generated during setup
           	             TIM3->CR1 |= (1U<<0);// CEN IS SET SO NOW THE CNT CAN INCREMENT AND START TO COUNT AND AS CNT STARTS INCREMENT OUR TIMER STARTS OTHERWISE IT WOULD STAY CNT=0 EVEN AFTER PSC AND ARR ARE CONFIGURED
           	           }

           	        void ADC_IRQHandler(void){
           	            // Check if Overrun (OVR) flag is active
           	           if(ADC->SR & (1U << 5)){

           	                // 1. Clear the OVR flag (Bit 5) first to drop the interrupt request line
           	                ADC->SR &= ~(1U << 5);

           	                // 2. Turn off the ADC block completely to flush internal state engines
           	                ADC->CR2 &= ~(1U << 0); // ADON = 0

           	                // 3. Turn the ADC back on and re-verify DMA Continuous Mode (DDS = 1)
           	                // We write these together so configuration settles with the power-on step
           	                ADC->CR2 |= (1U << 0) | (1U << 9) | (1U << 1); // ADON=1, DDS=1, CONT=1

           	                // Small hardware macro-delay block to let internal analog circuits stabilize
           	                for(volatile uint32_t delay = 0; delay < 100; delay++);

           	                // 4. Now that the block is stable and awake, trigger the new conversion process
           	                ADC->CR2 |= (1U << 30); // SWSTART = 1
           	            }
           	                if(ADC->SR & (1U<<0)){
           	                	ADC->SR &= ~(1U<<0);

           	                // volatile uint32_t stable= (1U<<13);
           	                 // volatile uint32_t count=0;

           	                 // volatile uint32_t current= GPIOC->IDR &= (1U<<13);

           	                    /* if(TIM2->SR & (1U<<0)){
           	                         if(stable==current){
           	                           	  count=0;
           	                           	 }else{
           	                           	   count++;
           	                           	    if(count >= 5){
           	                           	        stable=current;
           	                           	         count=0;
           	                           	   } */
           	                           	     // GPIOC->ODR ^=(1U<<7);// toggling LED using PC7
           	                           	    // }
           	                           	        // }
           	                          	 // TIM2->SR |= (1U<<0);
           	                }

           	                if(ADC->SR & (1U<<2)){

           	                	adc_value= ADC->JDR1;
           	                    temperature_C = (adc_value * 330.0f) / 4095.0f ;
           	                  //  TIM2->CCR1 = (ADC->JDR1 * TIM2->ARR)/ 4095.0f;
           	                    TIM2->CCR1 = TIM2->ARR;
           	                  ADC->SR &= ~(1U<<2); // CLEAR JEOC FLAG
           	                }
           	                           	         }


           	        void DMA_SETUP_FOR_ADC1(void){
                                DMA2->S0CR &= ~(1U<<0); //EN BIT IS DISABLED HENCE FOR INITIALIZATION OF VARIOUS REGISTERS WE DISABED THIS FIRST
                                while((DMA2->S0CR & (1U << 0)) != 0){}

                                DMA2->S0PAR = 0x4001204c; // ADDRESS OF ADC1->DR
                                DMA2->S0M0AR = (uint32_t)adc_buffer0; // ADDRESS OF ARRAY IN SRAM WHERE THE DMA STORES THE DATA
                                DMA2->S0M1AR = (uint32_t)adc_buffer1;//ADDRESS OF ARRAY IN SRAM WHERE THE DMA STORES THE DATA
                                DMA2->S0NDTR = 1000; // NO OF TRANSCATION TO BE PERFORMED
                                DMA2->S0CR &= ~(7U<<25);
                                DMA2->S0CR |= (0b000<<25);//CHANNEL 0 SELECTED
                                DMA2->S0CR &= ~(1U<<5);//FLOW CONTROLLER IS THE DMA NOW
                                DMA2->S0CR &= ~(0b11<<6); // THE DATA TRANSFER DIRECTION IS NOW PERIPHERA TO MEMORY
                                DMA2->S0CR |= (0b11<<16);// THE PRIORITY OF THIS CHANNEL IS NOW VERY HIGH
                                DMA2->S0CR |= (0b01<<13);// MSIZE IS HALF WORD
                                DMA2->S0CR |= (0b01<<11);// PSIZE IS HALF WORD
                                DMA2->S0CR |= (1U<<10);//MINC IS ENABLED
                                DMA2->S0CR &= ~(1U<<9);// PINC IS DISABLED
                                DMA2->S0CR |= (1U<<18);// DBM(DOUBLE BUFFER MODE) IS ENABLED
                                DMA2->S0CR |= (1U<<8);// CIRCULAR MODE IS ENABLED BY ENBLING CIRC BIT BUT WHEN THE DBM IS SET THEN THE HARDWARE AUTOMATICALLY SETS OR ENABLES THE CIRC BIT
                                DMA2->S0CR &= ~(1U<<19);// THE CURRENT TARGET FOR THE FIRST TRANSCACTION IN DOUBLE BUFFER MODE IS M0AR OR MEMORY 0
                               // DMA2->S0CR |= (0b01<<23);//MEMORY BURST TRANSFER IS INCREMENTAL BURST OF 4 BEATS
                                DMA2->S0FCR &= ~(1U<<2);// DIRECT MODE IS ENABLED
                               // DMA2->S0FCR |= (0b01<<0);//FIFO THRESHOLD IS 1/2
                                DMA2->S0CR |= (1U<<3);// HALF TRASFER INTERRUPT ENABLED
                                DMA2->S0CR |= (1U<<4);// TRANSFER COMPLETE INTERRUPT ENBLED
                                DMA2->S0CR |= (1U<<0); //EN BIT IS ENABLED
           	        }

           	           void USART2_SETUP(void){
                                           USART2->CR1 |= (1U<<13);// UE bit enabled means USART enable
                                           USART2->CR1 &= ~(1U<<12);// M bit =8 means word length to be send is 8 bit + 1 start bit + n stop bit
                                           USART2->CR2 |= (0b00<<12);// Number of stop bits is 1
                                           USART2->BRR = 0x008B; // baud rate = 115200 with PCLK1 = 16MHz and OVER8 = 0(16 oversampling)
                                          // USART2->CR1 |= (1U<<0);// SBK bit is set to send break characters when transmition process is processing
                                           USART2->CR1 &= ~(1U<<15); //OVER8 = 0 means 16 oversampling is enabled
                                           USART2->CR3 &= ~(1U<<11); // 3 sample bit method is used
                                           USART2->CR1 |= (1U<<10);// Parity control enabled
                                           USART2->CR1 |= (1U<<9); // Parity selection, here odd parity is selected
                                           USART2->CR1 |= (1U<<8); // PE INTERRUPT ENABLE
                                         //  USART2->CR1 |= (1U<<7); // TXE interrupt enable
                                           USART2->CR1 |= (1U<<6); // TCIE transfer complete interrupt enable
                                           USART2->CR1 |= (1U<<5); // RXNE interrupt enable
                                           USART2->CR1 |= (1U<<3);// TE bit is enabled to send an idle frame as first transmission
                                           USART2->CR1 |= (1U<<2); // Reciever is enabled and begins to search for start bit
                                           USART2->CR3 |= (1U<<0); // Error Interrupt Enable
           	           }

           	           void USART2_IRQHandler(void){
           	        	     if(USART2->SR & (1U<<7)){ // TXE IS SET
           	        	    	 txe_flag_set = true;
           	        	    	 USART2->SR &= ~(1U<<7);
           	        	     }
           	        	     if(USART2->SR & (1U<<6)){// TC IS SET
           	        	    	  tc_flag_set = true;
           	        	    	  USART2->SR &= ~(1U<<6);
           	        	     }
           	        	     if(USART2->SR & (1U<<0)){ // Parity error flag set
           	        	    	 volatile uint32_t status = USART2->SR;
           	        	    	 volatile uint32_t data = USART2->DR;
           	        	    	 (void)status;
           	        	    	 (void)data;
           	        	     }
           	        	  if(USART2->SR & (1U<<1)){ // Framing error flag set
           	        	       volatile uint32_t status = USART2->SR;
           	        	       volatile uint32_t data = USART2->DR;
           	        	        (void)status;
           	        	        (void)data;
           	        	          }
           	        	 if(USART2->SR & (1U<<2)){ // Noise detected flag set
           	        	      volatile uint32_t status = USART2->SR;
           	        	      volatile uint32_t data = USART2->DR;
           	        	       (void)status;
           	        	        (void)data;
           	        	        }
           	        	if(USART2->SR & (1U<<3)){ // Overrun error flag set
           	        	    volatile uint32_t status = USART2->SR;
           	        	    volatile uint32_t data = USART2->DR;
           	        	     (void)status;
           	        	     (void)data;
           	        	  }
           	        	if(USART2->SR & (1U<<5)){ // RXNE Read data register not empty flag set
           	        		rxne_flag_set = true;
           	        		USART2->SR &= ~(1U<<5);
           	        	}
           	           }

           	        void DMA2_Stream0_IRQHandler(void){
           	        	if(DMA2->LISR & (1U<<4) && CT==0)/* ENABLES HALF TRANSFER INTERRUPT FLAG */{
     	        	          half_flag_set0 = true;
           	        	        DMA2->LIFCR |= (1U<<4);// CLEARS HALF TRANSFER INTERRUPT FLAG
           	        	}

           	        	if(DMA2->LISR & (1U<<4) && CT==1)/* ENABLES HALF TRANSFER INTERRUPT FLAG */{
           	        	     	half_flag_set1 = true;
           	        	        DMA2->LIFCR |= (1U<<4);// CLEARS HALF TRANSFER INTERRUPT FLAG
           	        	     }

           	        	          if(DMA2->LISR & (1U<<5) && CT==0)/*ENABLES TRANSFER COMPLETE INTERRUPT FLAG*/{
           	        	         transfer_complete_flag_set0 = true;
           	        	          DMA2->LIFCR |= (1U<<5); // CLEARS TRANSFER COMPLETE INTERRUPT FLAG
           	        	              }

           	        	       if(DMA2->LISR & (1U<<5) && CT==1)/*ENABLES TRANSFER COMPLETE INTERRUPT FLAG*/{
           	        	              transfer_complete_flag_set1 = true;
           	        	               DMA2->LIFCR |= (1U<<5); // CLEARS TRANSFER COMPLETE INTERRUPT FLAG
           	        	        }

           	        	}

  int main(void)
{
	       APB1ENR |= (1U<<0); // TIM2'S CLOCK IS SET BECAUSE WITHOUT TIMER CLOCK THE TIMER WILL NOT COUNT NO MATTER THE PSC,ARR,NVIC ETC
	       APB1ENR |= (1U<<1); // TIM3 clock enable
	       AHB1ENR |= (1U<<0);// GPIOA's CLOCK IS SET
	       AHB1ENR |= (1U<<2);// GPIOC's CLOCK IS SET
	      // AHB1ENR |= (1U<<1);// GPIOB's CLOCK IS SET
	       AHB1ENR |= (1U << 22); // Enable DMA2 Clock Essential for operation
	       APB1ENR |= (1U<<17); //Enable USART2 Clock

	       // Configure Pin PC7 as DIgital Output for LED
	      // GPIOB->MODER &= ~(0b11<<14);
	       //GPIOB->MODER |= (0b01<<14);

	       // Configure Pin PA7 as output
	       GPIOA->MODER &= ~(0b11<<14);
	       GPIOA->MODER |= (0b01<<14);

	       // Configure Pin PA8 as output
	       GPIOA->MODER &= ~(0b11<<16);
	       GPIOA->MODER |= (0b01<<16);

	       GPIOA->ODR |= (1U<<7);// IN1 = HIGH
	       GPIOA->ODR &= ~(1U<<8);// IN2 = LOW

	       // Configure Pin PA2 In alternate function mode
	       	       GPIOA->MODER &= ~(0b11<<4);
	       	       GPIOA->MODER |= (0b10<<4);

	       	    // Configure Pin PA3 In alternate function mode
	       	   	     GPIOA->MODER &= ~(0b11<<6);
	       	   	     GPIOA->MODER |= (0b10<<6);

	       	   	// AF7 for PA2
	       	   	GPIOA->AFRL &= ~(0b1111<<8);
	       	    GPIOA->AFRL |= (0b0111<<8);

	       	 // AF7 for PA3
	       	 	 GPIOA->AFRL &= ~(0b1111<<12);
	       	 	 GPIOA->AFRL |= (0b0111<<12);


	       // Configure Pin PA5 as Digital Output
	       GPIOA->MODER &= ~(0b11<<10);
	       GPIOA->MODER |= (0b10<<10);// Alternate Function Mode
	       GPIOA->AFRL &= ~(0b1111<<20);
	       GPIOA->AFRL |= (0b0001<<20); // selecting AF1

	       //Configure Pin PA0 as Digital Analog Input Pin
	       GPIOA->MODER &= ~(0b11<<00);
	       GPIOA->MODER |= (0b11<<00);// Analog Function Mode


	       //Configure Pin PC13 as Digital Input
	      // GPIOC->MODER &= ~(0b11<<26);
	      // GPIOC->MODER |= (0b00<<26);

	       //ENABLE PULL-UP RESISTOR FOR INPUT PIN PC13
	      // GPIOC->PUPDR &= ~(0b11<<26);
	      // GPIOC->PUPDR |= (0b01<<26);


	       TIM2->SMCR &= ~(7U<<000);// THE CLOCK SOURCE IS INTERNAL CLOCK
	       TIM2->PSC = 0;// Frequency Prescaler
	       TIM2->ARR = 799; // Auto-Reload value (determines period)
           TIM2->EGR |= (1U<<0);//UG bit is set
	       TIM2->SR  &= ~(1U << 0);    // Clear forced UIF flag
	       TIM2->CR1 |= (1U<<7);//ARPE IS SET

           TIM2->CCMR1 |= (1U<<3);//enabling the pre-load register by setting the OC1PE bit
           TIM2->CCMR1 &= ~(3U << 0);   // CC1S = 00 (enable output compare mode)

           TIM2->CCMR1 &= ~(0b111<<4);
           TIM2->CCMR1 |= (0b110<<4);  //PWM MODE 1 IS SET by writing OC1M bit to 110

       TIM2->CCER |= (1U<<0);//To enable appropriate timer channel by setting CC1E bit , here the appropriate channel is timer 2 channel 1
       //TIM2->CCER |= (1U<<1);// CC1PE is set

           TIM2->CR1 &= ~(1U<<4);// DIR IS '0' SO NOW COUNTER IS UPCOUNTING
           TIM2->CR1 |= (1U<<2);//URS IS SET SO NOW WHEN CNT OVERFLOWS(FOR UPCOUNTING) THEN THE UPDATE/EVENT WILL BE GENERATED
           TIM2->CR1 &= ~(1U<<1);// UDIS IS '0' SO NOW THE UPDATE EVENT CAN BE GENERATED

           //Configure Interrupt Controller (NVIC)
          // TIM2->DIER |= (1U<<1);// ENABLE TIM2 UPDATE INTERRUPT GENERATION
          // NVIC->NVIC_ISER0 |= (1U<<28);//Enable IRQ 28 (TIM2 global interrupt) in NVIC FOR INTERRUPT HANDLING AS TIMER IS ALSO AN INTERNAL INTERRUPT

           DMA_SETUP_FOR_ADC1();
           NVIC->NVIC_ISER1 |= (1U<<24); // ENABLE IRQ 56 (DMA2 STREAM 0 GLOBAL INTERRUPT) in NVIC for interrupt handling
           ADC_SETUP();
           NVIC->NVIC_ISER0 |= (1U<<18); // ENABLE IRQ 18 (ADC1 global interrupt) in NVIC for interrupt handling
           TIM3_SETUP();
         TIM2->CR1 |= (1U<<0);// CEN IS SET SO NOW THE CNT CAN INCREMENT AND START TO COUNT AND AS CNT STARTS INCREMENT OUR TIMER STARTS OTHERWISE IT WOULD STAY CNT=0 EVEN AFTER PSC AND ARR ARE CONFIGURED

           USART2_SETUP();
           NVIC->NVIC_ISER1 |= (1U<<6);// ENABLE IRQ 38(USART2 global interrupt) in NVIC interrupt handling


            while(1){

            	if(half_flag_set0 && CT==0){
            		half_flag_set0=false;
            	   for(int i =0; i <= 499 ; i++){
            		  uint16_t data0 = adc_buffer0[i];
            		  uint16_t buffer1= 0b111100000000;
            		  uint16_t buffer2 = 0b000011111111;
            		  uint8_t count=0,k=8;
             while(count<3){
            		  uint16_t a = data0 & buffer1;
            		     nibble = a>>k;
            		     if(nibble >=0 && nibble <= 9){
            		    	 ascii[j] = nibble + 48;
            		    	 j++;
            		     }else if(nibble >=10 && nibble<=15){
            		    	 ascii[j] = nibble+55;
            		    	 j++;
            		     }
            		      k=k-4;
            		     buffer1 = buffer1 >>4;
            		     data0 = data0 & buffer2;
            		       count++;
            		     }
            		       }
            	}

            	if(transfer_complete_flag_set0 && CT==1){
            		transfer_complete_flag_set0= false;
            		for(int i = 500; i <= 999 ; i++){
            		   uint16_t data0 = adc_buffer0[i];
            		   uint16_t buffer1= 0b111100000000;
            		   uint16_t buffer2 = 0b000011111111;
            		  uint8_t count=0,k=8;
            	while(count<3){
            		      uint16_t a = data0 & buffer1;
            		      nibble = a>>k;
            		      if(nibble >=0 && nibble <= 9){
            		           ascii[j] = nibble + 48;
            		            j++;
            		         }else if(nibble >=10 && nibble<=15){
            		              ascii[j] = nibble+55;
            		             j++;
            		         }
            		         k=k-4;
            		        buffer1 = buffer1 >>4;
            		        data0 = data0 & buffer2;
            		         count++;
            		 }
            		       }

            	}

            	if(half_flag_set1 && CT==1){
            	      half_flag_set1=false;
            	       for(int i =0; i <= 499 ; i++){
            	        uint16_t data1 = adc_buffer1[i];
            	            		  uint16_t buffer1= 0b111100000000;
            	            		  uint16_t buffer2 = 0b000011111111;
            	            		  uint8_t count=0,k=8;
            	             while(count<3){
            	            		  uint16_t a = data1 & buffer1;
            	            		     nibble = a>>k;
            	            		     if(nibble >=0 && nibble <= 9){
            	            		    	 ascii[j] = nibble + 48;
            	            		    	 j++;
            	            		     }else if(nibble >=10 && nibble<=15){
            	            		    	 ascii[j] = nibble+55;
            	            		    	 j++;
            	            		     }
            	            		      k=k-4;
            	            		     buffer1 = buffer1 >>4;
            	            		     data1 = data1 & buffer2;
            	            		      count++;
            	            		     }
            	            		       }
            	            	}

        if(transfer_complete_flag_set1 && CT==0){
            	 transfer_complete_flag_set1= false;
            	            		for(int i = 500; i <= 999 ; i++){
            	            		   uint16_t data1 = adc_buffer1[i];
            	            		   uint16_t buffer1= 0b111100000000;
            	            		   uint16_t buffer2 = 0b000011111111;
            	            		  uint8_t count=0,k=8;
            	            	while(count<3){
            	            		      uint16_t a = data1 & buffer1;
            	            		      nibble = a>>k;
            	            		      if(nibble >=0 && nibble <= 9){
            	            		           ascii[j] = nibble + 48;
            	            		            j++;
            	            		         }else if(nibble >=10 && nibble<=15){
            	            		              ascii[j] = nibble+55;
            	            		             j++;
            	            		         }
            	            		         k=k-4;
            	            		        buffer1 = buffer1 >>4;
            	            		        data1 = data1 & buffer2;
            	            		         count++;
            	            		 }
            	            		       }
            	            		j=0; ascii_ready=true;
            	            	}


        static uint16_t tx_index = 0;

        if(ascii_ready == true && tx_index >= 6000){  //should we start a new batch? — checked independently of TXE?
            tx_index = 0;
            ascii_ready = false;
        }

        if(txe_flag_set == true && ascii_ready == true){ //did a byte just finish sending? — runs every time, regardless of ascii_ready
            txe_flag_set = false;
            if(tx_index < 6000){
                USART2->DR = ascii[tx_index];
                tx_index++;
            }
        }

                if(tc_flag_set == true){
                	tc_flag_set = false;
                }

                static uint16_t rx_index = 0;
                if(rxne_flag_set == true){
                    rxne_flag_set = false;
                    if(rx_index < 6000){
                    	usart2_buffer[rx_index] = USART2->DR;
                        rx_index++;
                    }
                }

            }
}
