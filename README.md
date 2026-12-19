# ECE 528/L - Robotics and Embedded Systems with Lab
**CSU Northridge**

**Department of Electrical and Computer Engineering**

## Lab 5: Light Detection
### Thomas Anderson / Abraham Santiago
---
The Light Detection (I2C) lab interfaces with the following:

* Pololu Gearmotor with Encoder - [Product Link](https://www.pololu.com/product/3675)
* OPT3001 Ambient Light Sensor - TI BP-BASSENSORSMKII BoosterPack - [Product Link](https://www.ti.com/tool/BP-BASSENSORSMKII)
* OPT3001 ambient light sensor
* I2C and its applications
* EUSCI module to support I2C communication
* Retrieve and interpret light intensity data from OPT3001 sensor

## Prelab Questions

1. <b>What is lux? What formula is used to calculate the lux measured by the OPT3001 Ambient Light Sensor? Refer to the OPT3001 Datasheet in the Result Register section (7.6.1.1.1).</b>   

Lux is the SI unit of illuminance and measures visible light. Lux = (LSB size) x 2^E[3:0](Full scale range) x R[11:0](Mantissa). Lux = 0.01 x 2048 x 4095 = 83865.6 lux. 

2. <b>What possible I2C addresses can be used by the OPT3001 Ambient Light Sensor? In a table, list the addresses in hexadecimal format and provide each pin connection. Refer to the OPT3001 Datasheet in the Serial Bus Address section (7.3.4.1).</b>    

The OPT3001 uses a 7 bit address: GND, VDD, SDA, SCL. 
<b>Address</b> | <b>Pin Connection</b>
--- | ---
0x44 | GND
0x45 | VDD
0x46 | SDA
0x47 | SCL

3. <b>What is a struct in C? What can it be used for? Provide an example of using a struct by writing a short program that defines a struct with two int members. Initialize the members of the struct with any values of your choice and print their values.

A struct is a user defined data type that groups variables. It can be used to keep related data together, and pass or return several values from a function.

struct Point
{
    int x;
    int y;
};
int main()
{
    struct Point p={5, 12};
    printf("x = %d\n", p.x);
    printf("y = %d\n", p.y);
}

## Overview
This lab serves as an introduction to show how to integrate a OPT3001 light sensor on the car to be able to measure light intensity. We will accomplish this by using I2C communication to interface with the module and observe the transactions.

## Components
<b>Description</b> | <b>Quantity</b> | <b>Manufacture</b>
--- | --- | ---
USB-A to Micro-USB Cable | 1 | N/A
Flashlight | 1 | N/A
MSP432 LaunchPad | 1 | Texas Instruments
TI-RSLK MAX Chassis | 1 | Pololu
BP-BASSENSORSMKII BoosterPack | 1| Texas Instruments
Oscilloscope Probes | 3 | N/A

## Theory

<b>Key Concepts</b>

* I2C (inter-Integrated Circuit): Uses tow signal lines Serial Clock (SCL) and the Serial Data (SDA).
* I2C transactions: Start condition, Adress frame, ACK/NACK, Data frames, and Stop conditions.
* eUSCI (Enhanced Universal Serial Communication Interface): Handles the I2C protocol in hardware.

## Analysis and Results
For the lab we were able to have the micro controller to communicate with the OPT3001 over I2C at the 0x44 address the the EUSCI_B1 module. Using the oscilloscope shoed use the expected wave form on SDA and SCL. The sensor readings changed depending on the light intensity detected. We changed the light intensity by moving the flashlight closer or farther away from the sensor.

<b>I2C Transaction</b>
<img width="4032" height="3024" alt="ece528L_i2c_transaction" src="https://github.com/user-attachments/assets/b7dc4116-1615-4db7-955f-6e5b1b96ab4f" />

<b>OPT3001 I2C Adress</b>
<img width="4032" height="3024" alt="ece528L_opt3001_i2c_address" src="https://github.com/user-attachments/assets/61fe8673-cd8b-4295-b8ea-8a4eaec137ee" />


<b>Post-Lab Questions</b>

1. <b>What would happen to the shape of the SCL and SDA signals if the values of the pull-up resistors were significantly increased?<b>

If the values of the pull up resistors were significantly increased it would slow down the rising edges. So the shape of the SCL and SDA signals might not reach a stong 1 logic so going from 0 to 1 will take long so it will be a curve and not reach 1 on the rising edge and the falling edge will remain as a sharp drop.

2. <b>How can multiple peripheral devices use the same I2C bus? How does the main I2C controller know when to transmit or receive data from the peripheral device?<b>

Multiple peripheral devices can use the same I2C bus because each peripheral has a unique address so all the devices can share the same SDA and SCL lines. The main I2C contoller knows when to transmit or recive data by the read and write bits. Start sends and address followed by ACK, then it starts the transaction and generates the clock, and Read/Write bits after the address controlls transmit and receive.

3. <b>What are some advantages and disadvantages of using I2C? List at least three reasons for each.<b>

Advantages:
    - That it has built in addressing allowing multiple devies on one bus. 
    - It uses ACK/NACK bit to confirm that each byte was received.
    - Wireing is not complicated.
Disadvantages:
    - Slower than SPI
    - Can only send or recieve data one at a time, can't do both at the same time.
    - A struck device can jam the whole bus.


4. <b>Based on your results from the Procedure section, what was your measured SCL clock frequency? Is this value highter or lower than the expected SCL frequency? If there is a discrepancy between the measured and expected clock frequency values, explain why.<b>

The expected SCL frequency is 400 kHz and our measured frequency was 398 kHz, which was slightly lower. When SCL is released, the eUSCI waits until it sees that it fully reaches a logic 1 before counting. This is because the pull up resistor and bus capacitance are slow on the rising edge so the clock period takes a little longer. 

## Know Issues or Limitations
We gained a thorough understanding of all the concepts in the lab and successfully demonstrated the entire lab working without bugs.    
<b>This lab was a complete success.</b>

## Author Contribution
We both completed every component of the lab and worked on the report together.

## References

[MSP432P401R SimpleLink Microcontroller LaunchPad Development Kit User's Guide](https://docs.rs-online.com/3934/A700000006811369.pdf)

[MSP432P401R Datasheet](https://www.ti.com/lit/ds/slas826e/slas826e.pdf)

[Robot Systems Learning Kit (TI-RSLK) User Guide](https://www.ti.com/lit/pdf/sekp166) 


