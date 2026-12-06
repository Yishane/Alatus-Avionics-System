#include <Arduino.h>
#include <RF24.h>
#include <Servo.h>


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
   
    // Set up the radio to start transmitting
    radio.openWritingPipe(address);
    radio.stopListening(); // Sets the radio to transmission mode


}


void loop(){

   const int servo_angle = 90;
   const int servo_angle2 = 0;


  for(int i = 0; i < 1000; i++){

  if(i % 2 == 0){

    if(radio.write(&servo_angle, sizeof(servo_angle)) == false){
      Serial.println(" (no ack)");
    }

    else{
      Serial.print("Sent angle = ");
      Serial.print(servo_angle);
      Serial.println(" (ack received)");
    }

  }

  else{

    if(radio.write(&servo_angle2, sizeof(servo_angle2)) == false){
      Serial.print(servo_angle2);
      Serial.println (" (no ack");
    }

    else{
      Serial.print("Sent angle = ");
      Serial.print(servo_angle2);
      Serial.println(" (ack received)");
    }
    }
    delay(1000);
  }



 }
