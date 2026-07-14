#include "BigScreen.h"


BigScreen::BigScreen(MicroBit* uBit) : uBit(uBit), fragger(Fragmenter(uBit)),
        image(MicroBitImage(5,5)), widthInMicrobits(1), heightInMicrobits(1), screens(BitArray2D(1,1)) {}

/**
 * enables the radio, register handler with fragmenter, and request an initial update from the Screen
 */
void BigScreen::init(){
    uBit->radio.enable();
    fragger.listen(this, &BigScreen::onDefrag);
    //send update request to controller
    //so we can update our default values for width, height and screens
    requestUpdate();
}

/**
 * Sends the current image to the Controller, to distribute amongs the Workers
 */
void BigScreen::sendImage(){
    uint8_t target = TARGET_CONTROLLER;
    uint8_t sender = TARGET_USER;

    //construct image datagram:
    uint16_t w = image.getWidth();
    uint16_t h = image.getHeight();
    uint8_t* bitmap = image.getBitmap();

    ImageBroadcastDatagram d(w, h, 0, 0, bitmap);

    //send data:
    BigScreenCommons::sendAppPacket(target, sender, TYPE_IMAGE_BROADCAST, &d, uBit);
}

int BigScreen::getWidth(){return widthInMicrobits*5;} //in pixels
int BigScreen::getHeight(){return heightInMicrobits*5;} //in pixels

//invalid if out of bounds or no device on this spot
bool BigScreen::getPixelValid(uint8_t x, uint8_t y){
    if (x>=widthInMicrobits*5 || y>=heightInMicrobits*5){return false;}
    return screens.get(x/5,y/5);
}

//receives updates from controller on screen shape and size
void BigScreen::onDefrag(MicroBitEvent e){

    //get the raw data from the fragger:
    std::vector<uint8_t> data = fragger.getData(e.value); //must delete this data. Again bad practice
    if (data.empty()){return;}

    //contruct the addressing datagram:
    AddressingDatagram addr = AddressingDatagram(data, 0);

    //get target and ignore if not for this device:
    uint8_t target = addr.getTarget();
    if (target!=TARGET_USER){return;} //message is for someone else

    //get type and ignore if not userUpdate:
    uint8_t type = addr.getPayloadType();
    if (type!=TYPE_USER_UPDATE){return;}

    //construct UserUpdate datagram and use it:
    UserUpdateDatagram* d = (UserUpdateDatagram*)addr.getPayload();

    widthInMicrobits = d->getWidth();
    heightInMicrobits = d->getHeight();
    screens = d->getScreens();
    image = MicroBitImage(widthInMicrobits*5, heightInMicrobits*5); //resize image
}

//request an update from controller
void BigScreen::requestUpdate(){
    uint8_t target = TARGET_CONTROLLER;
    uint8_t sender = TARGET_USER;

    //make UserRequest datagram
    UserRequestDatagram d;
    BigScreenCommons::sendAppPacket(target, sender, TYPE_USER_REQUEST, &d, uBit);
}

//forbid/allow new pairing for the Screen
void BigScreen::allowPairing(bool allow){
    uint8_t target = TARGET_CONTROLLER;
    uint8_t sender = TARGET_USER;

    AllowPairingDatagram d(allow);
    BigScreenCommons::sendAppPacket(target, sender, TYPE_ALLOW_PAIRING, &d, uBit);
}
