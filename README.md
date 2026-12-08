# ECE 528/L - Robotics and Embedded Systems with Lab
**CSU Northridge**

**Department of Electrical and Computer Engineering**

## Lab 5: Light Detection
### Thomas Anderson / Abraham Santiago
---
<details><summary>The Light Detection (I2C) lab interfaces with the following:</summary>

* Pololu Gearmotor with Encoder - [Product Link](https://www.pololu.com/product/3675)
* OPT3001 Ambient Light Sensor - TI BP-BASSENSORSMKII BoosterPack - [Product Link](https://www.ti.com/tool/BP-BASSENSORSMKII)
* OPT3001 ambient light sensor
* I2C and its applications
* EUSCI module to support I2C communication
* Retrieve and interpret light intensity data from OPT3001 sensor
</details>

<details>
<summary><h2>Prelab Questions</h2></summary>

1. <b>What is lux? What formula is used to calculate the lux measured by the OPT3001 Ambient Light Sensor? Refer to the OPT3001 Datasheet in the Result Register section (7.6.1.1.1).</b>   

2. <b>What possible I2C addresses can be used by the OPT3001 Ambient Light Sensor? In a table, list the addresses in hexadecimal format and provide each pin connection. Refer to the OPT3001 Datasheet in the Serial Bus Address section (7.3.4.1).</b>    

3. <b>What is a struct in C? What can it be used for? Provide an example of using a struct by writing a short program that defines a struct with two int members. Initialize the members of the struct with any values of your choice and print their values.

</details>

<details>
<summary><h2>Overview</h2></summary>

This lab serves as an introduction to show how to integrate a OPT3001 light sensor on the car to be able to measure light intensity. We will accomplish this by using I2C communication to interface with the module and observe the transactions.
</details>

<details>
<summary><h2>Components</h2></summary>
  
<b>Description</b> | <b>Quantity</b> | <b>Manufacture</b>
--- | --- | ---
USB-A to Micro-USB Cable | 1 | N/A
Flashlight | 1 | N/A
MSP432 LaunchPad | 1 | Texas Instruments
TI-RSLK MAX Chassis | 1 | Pololu
BP-BASSENSORSMKII BoosterPack | 1| Texas Instruments
Oscilloscope Probes | 3 | N/A
</details>



<details>
<summary><h2>Theory</h2></summary>

<b>Key Concepts</b>
---

<details>
<summary><b>Light Detection</b></summary>

</details>

</details>

<details>
<summary><h2>Analysis and Results</h2></summary>


</details>

<details>
<summary><h2>Know Issues or Limitations</h2></summary>

We gained a thorough understanding of all the concepts in the lab and successfully demonstrated the entire lab working without bugs.    
<b>This lab was a complete success.</b>
</details>

<details>
<summary><h2>Author Contribution</h2></summary>

We both completed every component of the lab and worked on the report together.    
</details>

<details>
<summary><h2>References</h2></summary>

[MSP432P401R SimpleLink Microcontroller LaunchPad Development Kit User's Guide](https://docs.rs-online.com/3934/A700000006811369.pdf)

[MSP432P401R Datasheet](https://www.ti.com/lit/ds/slas826e/slas826e.pdf)

[Robot Systems Learning Kit (TI-RSLK) User Guide](https://www.ti.com/lit/pdf/sekp166) 


