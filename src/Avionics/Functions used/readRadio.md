```cpp

// Reads the newest packet from the transmitter into pkt, if there is one
void readRadio(){
    radioTime = micros();                       // Note the time we checked

    // radio.available(): true if a packet is waiting to be read
    if(radio.available()){
        // radio.read(where, size): copies the packet into pkt, sizeof(pkt) is its size in bytes
        radio.read(&pkt, sizeof(pkt));          // The & means "put it here, in pkt"

        lastPacketTime = radioTime;             // Remember when we last heard from the controller
    }
}

```
