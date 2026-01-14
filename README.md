# WatchGuard

## General Description

The project is a personal safety emergency device (panic button) designed as a wearable or portable object.
The device detects emergency situations either through a manual button press or by detecting violent movements using an IMU sensor. When triggered, it sends an SMS alert to a predefined phone number using a GSM module. The main focus of the project is reliability, low power consumption, and real-world usefulness.

## BOM (Bill of Materials)
-	Microcontroller (ESP32)
-	GSM Module
-	GSM antenna
-	SIM card with active subscription
-	GPS Module - optional for location in SMS
-	IMU sensor (MPU6050)
-	Li-Po battery 3.7V
-	Li-Po charging and protection module
-	Physical button (panic button)
-	LED / buzzer for feedback
-	Wires, resistors, capacitors
-	Enclosure (3D-printed or simple alternative)

## Questions 
### 1. What is the system boundary?  
**Inside the system boundary:**
* Hardware: ESP32 microcontroller, GSM module with antenna, optional GPS module, IMU sensor (MPU6050), panic button, LED/buzzer, battery with charging/protection circuit;
* Software: Embedded firmware running on ESP32 (sensor processing, threat detection, GSM communication, power management);
* Core functionality: Emergency detection, alert generation, local feedback. 

**Outside the system boundary:** 
* Cellular network infrastructure (GSM/SMS delivery); 
* GPS satellites (if GPS module is used); 
* Emergency contact's phone and their response; 
* Physical environment (signal availability, interference); 
* User actions (device configuration, charging, wearing). 


### 2. Where does intelligence live? 
The intelligence of the system resides in the microcontroller. It:
* processes IMU data; 
* decides when an emergency condition is detected; 
* handles alert logic; 
* controls GSM communication and power management. 


### 3. What is the hardest technical problem? 
The hardest technical problem is power management, especially:
* handling the high current peaks of the GSM module; 
* ensuring stable operation on a Li-Po battery; 
* protecting the battery from over-discharge. 
From a software perspective, the hardest part is distinguishing between a "violent movement" (an actual emergency) and "high-intensity daily activities". 


### 4. What is the minimum demo? 
The minimum demo includes:
* detecting a button press or a violent movement; 
* sending an SMS alert to a predefined phone number; 
* providing local feedback to confirm that the alert was sent. 


### 5. Why is this not just a tutorial? 
This project is not just a tutorial because it:
* integrates multiple subsystems (sensors, GSM, power management); 
* requires architectural and design decisions; 
* focuses on a real-world use case; 
* involves hardware-software integration and energy optimization.  


### 6. Do you need an ESP32? 
An ESP32 would be essential, because it provides:
* Low-energy modes, which are critical for extending battery life in a wearable emergency device; 
* Built-in Bluetooth and Wi-Fi, allowing possible future integration with a phone; 
* Greater flexibility for additional features or updates without changing the hardware. 