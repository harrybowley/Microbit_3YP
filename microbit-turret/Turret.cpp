/*
A Turret that controls a motor, slap button and slider
Rotates the turret by the slider, and 'fires' when slap button is pressed

Can be used in speed control mode, where the slider maps to the speed of rotation
Or position control, where the slider maps to the rotational position of the Turret

Targets aimed at with a light mounted to the Turret will react when fired upon
*/

#include "MicroBit.h"

MicroBit uBit;

//the pins used:
static NRF52Pin sliderPin = uBit.io.P0;
static NRF52Pin slapPin = uBit.io.P1;
static NRF52Pin servoPin = uBit.io.P2;

//pin for sound
static Pin* soundPin = &uBit.audio.virtualOutputPin;


//times for one full rotation at given speed, acquired through testing:
const int CW_ROTATION_SPEED = 1400;
const int CW_ONE_ROTATION_MS = 2100;

const int CCW_ROTATION_SPEED = 1530;
const int CCW_ONE_ROTATION_MS = 1950;

//consts and variable to track control mode:
const int CONTROL_SPEED = 0;
const int CONTROL_POSITION = 1;
int control = CONTROL_SPEED;

//estimate of current angle [0,360]
int angle = 180;


//return analog value of slider in range [0,360]
int readSlider(){
    int val = sliderPin.getAnalogValue(); //[0,1024]
    return val*((float)360/1024);
}

//true if the slapPin is pressed
bool slapPressed(){
    return slapPin.getDigitalValue();
}

//attempts to rotates the servo by the given degrees
void spin(int degrees){
    angle = (angle+degrees)%360; //update angle estimate
    if (degrees<0){
        //CCW
        servoPin.setServoPulseUs(CCW_ROTATION_SPEED);
        uBit.sleep(CCW_ONE_ROTATION_MS * -degrees/360);
        servoPin.setAnalogValue(0);
        return;
    }
    //CW
    servoPin.setServoPulseUs(CW_ROTATION_SPEED);
    uBit.sleep(CW_ONE_ROTATION_MS * degrees/360);
    servoPin.setAnalogValue(0);
}

//attempts to rotate the servo to the angle given by the slider
//using the current position estimate
void updatePosition(){
    int targetAngle = readSlider();
    if (std::abs(targetAngle-angle)<20){return;} //already aimed there
    spin(targetAngle-angle); //spin the difference
}

//sets the rotation speed to that indicated by the slider
//will never set to no speed
void updateSpeed(){
    int speed = readSlider(); //[0,360]
    //reverse the direction so slider_right results in clockwise rotation:
    speed = -speed + 360;
    //scale to range of PWM input to servo:
    speed = speed * 1600/360 + 700; //[700,2300]
    //cutout deadzone with no speed:
    if (speed<1530 && speed>=1460){speed=1530;}
    if (speed>1390 && speed<1460){speed=1390;}
    //set servo speed:
    servoPin.setServoPulseUs(speed);
}

//send packet over radio telling targets to get shot
//and make firing sound
void fire(){

    //tell targets:
    PacketBuffer b(1);
    b[0] = 255;
    uBit.radio.datagram.send(b);

    uBit.serial.printf("FIRE\r\n");

    //make sound:
    //taken from AudioTest.cpp in samples
    soundPin->setAnalogValue(128); //volume
    fiber_sleep(200); //for 200ms
    soundPin->setAnalogValue(0); //volume to 0
    fiber_sleep(5);
}

//enter speed control mode
void onButtonA(MicroBitEvent e){control = CONTROL_SPEED;}

//enter position control mode
void onButtonB(MicroBitEvent e){control = CONTROL_POSITION;
    servoPin.setDigitalValue(0); //stop spinning
    angle = readSlider(); //set angle at current position so we don't spin immediately
}

//loop forever updating servo
int main()
{
    uBit.init();
    uBit.radio.enable();

    uBit.messageBus.listen(MICROBIT_ID_BUTTON_A, MICROBIT_BUTTON_EVT_CLICK, onButtonA);
    uBit.messageBus.listen(MICROBIT_ID_BUTTON_B, MICROBIT_BUTTON_EVT_CLICK, onButtonB);

    soundPin->setAnalogPeriodUs(1000000/300); //sets frequency to 300Hz
    soundPin->setAnalogValue(0); //start silent

    while (1){
        uBit.sleep(10);
        if (control==CONTROL_POSITION){
            updatePosition();
        } else if (control==CONTROL_SPEED){
            updateSpeed();
        }
        if (slapPressed()){fire();}
    }
}