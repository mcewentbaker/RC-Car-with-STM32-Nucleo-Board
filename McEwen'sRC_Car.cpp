#include "mbed.h"

// RC Car Project code done by McEwen Baker

// Motor Control Pins (Driver 1)

PwmOut driver_ena(D6);    // PWM pin for Motor A speed (ENA)

PwmOut driver_enb(D5);    // PWM pin for Motor B speed (ENB)

DigitalOut driver_in1(D4); // Direction pin for Motor A (IN1)

DigitalOut driver_in2(D3); // Direction pin for Motor A (IN2)

DigitalOut driver_in3(D14); // Direction pin for Motor B (IN3)

DigitalOut driver_in4(D15); // Direction pin for Motor B (IN4)

DigitalOut led(D13);         // To test BT module

// Bluetooth Serial Connection (HC-06)

BufferedSerial bluetooth(D10, D2, 9600);  // TX, RX for HC-06 (connect to Bluetooth module)

// Function to initialize the motors

void setup() {

    // Set frequency and duty cycle(set to 0 to be stopped)

    driver_ena.period_ms(20);  // 20ms period for 50Hz PWM

    driver_enb.period_ms(20);

    driver_ena = 0; 

    driver_enb = 0;

}

// Function to move forward

// 50% speed

void moveForward() {

    driver_in1 = 1;

    driver_in2 = 0;

    driver_in3 = 1;

    driver_in4 = 0;

    driver_ena = 0.5;  

    driver_enb = 0.5;

}

// Function to move backwards

// 50% speed

void moveBackward() {

    driver_in1 = 0;

    driver_in2 = 1;

    driver_in3 = 0;

    driver_in4 = 1;

    driver_ena = 0.5;  

    driver_enb = 0.5;

}

// Function to turn left

// 50% speed

void turnLeft() {

    driver_in1 = 0;

    driver_in2 = 1;

    driver_in3 = 1;

    driver_in4 = 0;

    driver_ena = 0.5;  // Left motor backward

    driver_enb = 0.5;  // Right motor forward

}

// Function to turn right

// 50% speed

void turnRight() {

    driver_in1 = 1;

    driver_in2 = 0;

    driver_in3 = 0;

    driver_in4 = 1;

    driver_ena = 0.5;  // Left motor forward

    driver_enb = 0.5;  // Right motor backward

}

// Function to stop motors(sets all to 0)

void stopMotors() {

    driver_ena = 0;

    driver_enb = 0;

    driver_in1 = 0;

    driver_in2 = 0;

    driver_in3 = 0;

    driver_in4 = 0;

}

int main() {

//Calls setup function to initialize motors

    setup();

    char command;

    while (true) {

        // Check if data is available from the Bluetooth module

        if (bluetooth.readable()) {

            bluetooth.read(&command, 1);  // Read a single character from Bluetooth

            //  Bluetooth testing section  Controls LED based on it being 1 or 0(for testing) 

            if (command == '0') {

                led = 0; // Turn off the LED

            } else if (command == '1') {

                led = 1; // Turn on the LED

            }

            // Switch statement that calls functions for car to choose car direction 

            switch (command) {

                case 'F':  // Forward

                    moveForward();

                    ThisThread::sleep_for(1s);  // Move for 1 second

                    stopMotors();               // Stop after 1 second

                    break;

                case 'B':  // Backward

                    moveBackward();

                    ThisThread::sleep_for(1s);  // Move for 1 second

                    stopMotors();               // Stop after 1 second

                    break;

                case 'L':  // Left

                    turnLeft();

                    ThisThread::sleep_for(1s);  // Turn for 1 second

                    stopMotors();               // Stop after 1 second

                    break;

                case 'R':  // Right

                    turnRight();

                    ThisThread::sleep_for(1s);  // Turn for 1 second

                    stopMotors();               // Stop after 1 second

                    break;

                default:   // Stop for any other input

                    stopMotors();

                    break;

            }

        }

    }

}