```cpp

// Sends the throttle to the ESC, unless one of the fail safes kicks in
void throttle_control(){
    readRadio();                                // Check for a new message first

    if(failedReads >= MAX_FAILED_READS){        // Too many failed sensor reads
        throttle.write(0);                      // Motor off
    }

    else if(radioTime - lastPacketTime >= RADIO_TIMEOUT && !radio.available()){  // Or we haven't heard from the controller in 0.5 s
        throttle.write(0);              // Putting 0 here for now since I don't know the specs yet, will need to update
    }

    else{                                       // Everything is fine
        throttle.write(pkt.throttle);           // Give the motor what the pilot asked for
    }
}

```
