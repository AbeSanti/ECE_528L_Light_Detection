/**
 * @file main.c
 *
 * @brief Main source code for the Light_Detection (I2C) program.
 *
 * This file contains the main entry point for the Light_Detection (I2C) program.
 *
 * It establishes communication with the following peripheral using I2C to demonstrate light detection:
 *  - OPT3001 Ambient Light Sensor (TI BP-BASSENSORSMKII BoosterPack)
 *
 * The following Timer_A modules are used in this lab:
 *  - Timer_A0: Used to generate PWM signals that will be used to drive the DC motors
 *  - Timer_A1: Used to generate periodic interrupts at a specified rate (1 kHz)
 *
 * @author Abraham Santiago & Thomas Anderson
 */

#include <stdint.h>
#include "msp.h"
#include <math.h>

#include "inc/Clock.h"
#include "inc/CortexM.h"
#include "inc/GPIO.h"
#include "inc/EUSCI_A0_UART.h"
#include "inc/Motor.h"
#include "inc/Timer_A1_Interrupt.h"
#include "inc/OPT3001.h"

// Enable DEBUG_ACTIVE to view the output of the printf statements
#define DEBUG_ACTIVE    1

// Initialize lux threshold. Must be modified based on light intensity
#define LUX_THRESHOLD 5000

// Declare struct for the light sensor
OPT3001_Result Light;

// Declare global variable to store lux value
static double lux = 0;

// Declare global variable to indicate that lux has been measured by the light sensor
static uint8_t lux_done = 0;

// Set inital duty cycle of the left wheel to 25%
static uint16_t Duty_Cycle_Left = 3750;

// Set initial duty cycle of the right wheel to 25%
static uint16_t Duty_Cycle_Right = 3750;

/*
 * ADDED Function declarations
 */
#define LUX_STOP_THRESHOLD  500
#define LUX_MAX_THRESHOLD   83865.6
#define DUTY_Cycle_Min      0
#define DUTY_Cycle_Max      7000


/**
 * @brief This function samples the OPT3001 Ambient Light Sensor and calculates the lux.
 *
 * @param None
 *
 * @return None
 */
void Sample_Light_Sensor();

/**
 * @brief This function enables the motors when the measured lux is greater than the specified threshold.
 *
 * @param None
 *
 * @return None
 */
void Contoller_1();

/**
 * @brief User-defined function executed by Timer A1 using a periodic interrupt.
 *
 * @param None
 *
 * @return None
 */
void Timer_A1_Periodic_Task(void);

int main(void)
{
    // Initialize the 48 MHz Clock
    Clock_Init48MHz();

    // Ensure that interrupts are disabled during initialization
    DisableInterrupts();

    // Initialize the built-in red LED and the RGB LEDs
    LED1_Init();
    LED2_Init();

    // Initialize the chassis board LEDs
    Chassis_Board_LEDs_Init();

    // Initialize EUSCI_A0_UART to use the printf function
    EUSCI_A0_UART_Init_Printf();

    // Initialize Timer A1 with Interrupts enabled and an interrupt rate of 1 kHz
    Timer_A1_Interrupt_Init(&Timer_A1_Periodic_Task, TIMER_A1_INT_CCR0_VALUE);

    // Initialize the DC motors
    Motor_Init();

    //Initialize I2C using EUSCI_B1 module
    EUSCI_B1_I2C_Init();

    P8->OUT |= 0x01;

    // Initialize the OPT3001 Ambient Light Sensor
    OPT3001_Init();

    P8->OUT &= ~(0x01);

    // Enable the interrupts used by the timer modules and other peripherals
    EnableInterrupts();

    while(1)
    {
        Sample_Light_Sensor();

#ifdef DEBUG_ACTIVE
        printf("\nLight Sensor Exponent: %d\n", Light.Exponent);
        printf("Light Sensor Mantissa: %d\n", Light.Result);
        printf("Light Sensor Lux: %f\n\n", lux);
        Clock_Delay1ms(100);
#endif
    }
}

void Controller_1()
{
//    if (lux >= LUX_THRESHOLD)
//    {
//        Motor_Forward(Duty_Cycle_Left, Duty_Cycle_Right);
//    }
//
//    else
//    {
//        Motor_Stop();
//    }


    if (lux <= LUX_STOP_THRESHOLD)
    {
        Motor_Stop();
    }

    else
    {
        uint16_t duty_cycle;
        duty_cycle = 10000*((lux - LUX_STOP_THRESHOLD) / (LUX_MAX_THRESHOLD - LUX_STOP_THRESHOLD));

        if (lux <= 5000)
        {
            Motor_Forward(duty_cycle, duty_cycle);
        }
        else if (lux <= 25000)
        {
            Motor_Forward(duty_cycle, duty_cycle);
        }
        else if (lux <= LUX_MAX_THRESHOLD)
        {
            Motor_Forward(duty_cycle, duty_cycle);
        }
        else
        {
            Motor_Forward(DUTY_Cycle_Max,DUTY_Cycle_Max);
        }
    }
}

void Timer_A1_Periodic_Task(void)
{
    Controller_1();
}

void Sample_Light_Sensor()
{
    Light = OPT3001_Read_Light();
    lux = (0.01) * (pow(2, Light.Exponent)) * (Light.Result);

}
