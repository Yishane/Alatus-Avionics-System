#include <Arduino.h>
#include <RF24.h>
#include <Servo.h>


//Setting up servo pins

const int rudder_pin = 3;
const int left_aileron_pin = 4;
const int right_aileron_pin = 5;
const int elevator_pin = 6;

RF24 radio(9, 10); // Pins 9 and 10, connected to CE and CSN, respectively
const byte address[6] = "00001"; // Here we use a 6 byte bit, but we are only sending the first 5 bytes
                                 // When we use "00001", a string in C always has a hidden end marker (a null byte)
                                 // Alternatively, we could write:    const byte address[5] = {0,0,0,0,1};

//Setting up servo names

Servo left_aileron;
Servo right_aileron;
Servo elevator;
Servo rudder;



void setup(){

    Serial.begin(115200);

    // Attach the names to their corresponding Servo pins
    left_aileron.attach(left_aileron_pin);
    right_aileron.attach(right_aileron_pin);
    elevator.attach(elevator_pin);
    rudder.attach(rudder_pin);


    // Set all the Servos to 90 degrees, they need to be at 90 degrees when we install
    // them onto the plane
    // write(angle): moves the servo to that angle in degrees
    left_aileron.write(90);
    right_aileron.write(90);
    elevator.write(90);
    rudder.write(90);


    // Check if the radio "turns on", if it doesn't, print an error message
    if(radio.begin() == false){

        Serial.println("The radio could not be detected, please check your wiring and power.");
        while(true){} // Here, we stop the program from continuing, true will always
                      // be true, so we we will never go to void loop unless the wiring or
                      // power is fixed.
    }

    radio.setPALevel(RF24_PA_LOW);  // Sets the transmission power, starting with low for a bench test
    radio.setDataRate(RF24_2MBPS);  // Sets the data rate, both radios much match.
    radio.setChannel(0x2F); // This part is optional, we're setting the channel to 47 (0x2F in Hexadecimal), both radios much match

    // Set up the radio to start receiving
    radio.openReadingPipe(1, address);
    radio.startListening(); // Sets the radio to Receiver mode


}


// Waits for an angle from the transmitter, prints it, and moves the rudder to it
void loop(){
    int angle;

    // radio.available(): true if a packet is waiting to be read
    if(radio.available()){
        // radio.read(where, size): copies the packet into angle, sizeof(angle) is its size in bytes
        radio.read(&angle, sizeof(angle));
        Serial.print("Received: ");
        Serial.println(angle);

        rudder.write(angle);
    }

    delay(1000); // Check once a second
}
