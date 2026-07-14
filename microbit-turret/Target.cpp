/*
Target for a Turret
Monitors light level to detect when Turret is aimed at it
When Turret sends a datagram to indicate it has fired
This Target will light up if it is hit
*/

#include "MicroBit.h"

MicroBit uBit;

//image to indicate we are hit
MicroBitImage image_full("1,1,1,1,1\n1,1,1,1,1\n1,1,1,1,1\n1,1,1,1,1\n1,1,1,1,1\n");

bool targetted = false; //tracks if turret is aiming at us

static Pin* soundPin = &uBit.audio.virtualOutputPin;
//makes a noise for 200ms
void makeNoise(){
    //taken from AudioTest.cpp in samples
    soundPin->setAnalogValue(128); //volume
    fiber_sleep(200); //for 200ms
    soundPin->setAnalogValue(0); //volume to 0
    fiber_sleep(5);
}

//receives datagrams from turret
void onData(MicroBitEvent e){
    PacketBuffer b = uBit.radio.datagram.recv();
    if (targetted && b[0]==255){ //turret is aimed at us and has fired
        //HIT
        uBit.sleep(300); //for dramatic effect as shot travels
        uBit.serial.printf("HIT!\n");

        //show hit:
        uBit.display.image.paste(image_full);
        makeNoise();

        uBit.wait(500);
        uBit.display.clear();
    }
}

//calibrate for light and then loop forever checking light level
int main()
{
    uBit.init();
    uBit.radio.enable();

    uBit.display.setDisplayMode(DISPLAY_MODE_BLACK_AND_WHITE);

    //register listener, dropping packets if busy since queueing shots is weird
    uBit.messageBus.listen(MICROBIT_ID_RADIO, MICROBIT_RADIO_EVT_DATAGRAM, onData, MESSAGE_BUS_LISTENER_DROP_IF_BUSY);

    soundPin->setAnalogPeriodUs(1000000/800); //sets frequency to 800Hz
    soundPin->setAnalogValue(0); //start silent

    //calc average light level of room:
    int totalLight = 0;
    int captures = 0;
    uint32_t cur = uBit.timer.getTime();
    while (uBit.timer.getTime()<(cur+2000)){
        totalLight += uBit.display.readLightLevel();
        captures++;
    }
    int averageLight = totalLight/captures;
    int lightBoundary = averageLight*1.2; //light above this will trigger [targetted]

    //read light level and update [targetted]
    while(1){
        uBit.sleep(10);
        if (uBit.display.readLightLevel() > lightBoundary){
            targetted = true;
        } else{
            targetted=false;
        }
    }
}