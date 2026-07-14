/*
This program sends instructions over serial connection
to be reconstructed into gamepad inputs

It has three buttons: A, B and C
A and B map to the Micro:bit's A and B buttons
C is pressed when both A and B are pressed, instead of A or B

It emulates a joystick from the pitch and roll of the device
There is a deadzone around the neutral position to enable a consistent neutral hold
The real rotation is scaled to be more sensitive at the beginning of the rotation range
*/

/*
How it works:

When any button is pressed, start a timer
When timer expires, check which buttons are pressed now
And send commands for A, B or C
This way we can get just a C command without an initial A or B command

Real rotation is capped at MAX_ROTATION
And then scaled to a value -100 to 100
The scaling function is:
scaled_value ={ 0                           [|real_value| < DEADZONE]
                100*tanh((x-DEADZONE)/50)   [real_value >= DEADZONE]
                100*tanh((x+DEADZONE)/50)   [real_value <= -DEADZONE]
ie. most sensitive when close to the neutral position
*/

#include "MicroBit.h"
#include <cmath>

MicroBit uBit;

const int BUTTON_WAIT = 327; //random number for event ID
const int BUTTON_DOWN_ANY = 0; //event type

//constants for tracking real rotation
//so that they remain adjustable through testing
const double MAX_ROTATION_X = 70; //rotation is capped at this value so user doesn't have to tilt an excessive amount
const double MAX_ROTATION_Y = 45;
const double DEADZONE_X = 0; //parameter for rounding values lower than this to 0
const double DEADZONE_Y = 0;

//time to wait before registering a press
//to check for AB rather than just one
const int TIME_FOR_AB = 30;

bool isPolling = false; //don't retrigger timer for button presses
bool holdingOne = false; //only press C if both buttons pressed at the same time, not after the other



/**
 * Called on timer event
 * If we move from no buttons -> both buttons, then C
 * Otherwise A or B
 */
void buttonPoll(MicroBitEvent e){
    if (!holdingOne && uBit.buttonAB.isPressed()){
        //not holdingOne ie. no button -> both buttons in one go, not separately
        uBit.serial.printf("bC 1\r\n"); //send command
        isPolling=false;
        return;
    }
    if (uBit.buttonA.isPressed()){
        uBit.serial.printf("bA 1\r\n");
        holdingOne = true;
    }
    if (uBit.buttonB.isPressed()){
        uBit.serial.printf("bB 1\r\n");
        holdingOne = true;
    }
    isPolling=false; //allow timer again
}

//on any button down, start a wait before polling
//this is to not register extra A and B clicks when clicking AB
void buttonDown(MicroBitEvent e){
    if (!isPolling){
        isPolling=true;
        system_timer_event_after(TIME_FOR_AB, BUTTON_WAIT, BUTTON_DOWN_ANY);
    }
}

void buttonAUp(MicroBitEvent e){
    uBit.serial.printf("bA 0\r\n");
    if (!uBit.buttonB.isPressed()){
        //neither button is pressed now
        holdingOne = false;
    }
}
void buttonBUp(MicroBitEvent e){
    uBit.serial.printf("bB 0\r\n");
    if (!uBit.buttonA.isPressed()){
        //neither button is pressed now
        holdingOne = false;
    }
}
void buttonABUp(MicroBitEvent e){
    uBit.serial.printf("bC 0\r\n");
}


/**
 * Sets up listeners and handlers
 * Then loops forever
 * Sending accelerometer data over serial
 */
int main()
{
    uBit.init();
    uBit.display.setDisplayMode(DISPLAY_MODE_GREYSCALE);

    uBit.messageBus.listen(MICROBIT_ID_BUTTON_A, MICROBIT_BUTTON_EVT_DOWN, buttonDown);
    uBit.messageBus.listen(MICROBIT_ID_BUTTON_B, MICROBIT_BUTTON_EVT_DOWN, buttonDown);
    uBit.messageBus.listen(MICROBIT_ID_BUTTON_A, MICROBIT_BUTTON_EVT_UP, buttonAUp);
    uBit.messageBus.listen(MICROBIT_ID_BUTTON_B, MICROBIT_BUTTON_EVT_UP, buttonBUp);
    uBit.messageBus.listen(MICROBIT_ID_BUTTON_AB, MICROBIT_BUTTON_EVT_UP, buttonABUp);
    uBit.messageBus.listen(BUTTON_WAIT, BUTTON_DOWN_ANY, buttonPoll);

    uBit.accelerometer.getX(); //init accelerometer

    uBit.serial.printf("DEBUG starting\r\n");

    while (true)
    {        
        // send accel data:
        uBit.sleep(1);

        double x = uBit.accelerometer.getRoll();
        double y = uBit.accelerometer.getPitch();

        //cut off overrotation
        if (x>MAX_ROTATION_X){x=MAX_ROTATION_X;}
        if (x<-MAX_ROTATION_X){x=-MAX_ROTATION_X;}
        if (y>MAX_ROTATION_Y){y=MAX_ROTATION_Y;}
        if (y<-MAX_ROTATION_Y){y=-MAX_ROTATION_Y;}

        // [X < DEADZONE]
        if (x<DEADZONE_X && x>-DEADZONE_X){x=0;}
        if (y<DEADZONE_Y && y>-DEADZONE_Y){y=0;}

        // scaling rotation:
        double deadzoneAddition = DEADZONE_X;
        if (x!=0){
            if (x>0){deadzoneAddition = -deadzoneAddition;}
            x = 100*tanh((x+deadzoneAddition)/(MAX_ROTATION_X/2));
        }

        deadzoneAddition = DEADZONE_Y;
        if (y!=0){
            if (y>0){deadzoneAddition = -deadzoneAddition;}
            y = 100*tanh((y+deadzoneAddition)/(MAX_ROTATION_Y/2));
        }

        //send 'joystick' values in degrees
        uBit.serial.printf("jX %d\r\n",(int)x);
        uBit.serial.printf("jY %d\r\n",(int)y);
    }

    release_fiber();
}