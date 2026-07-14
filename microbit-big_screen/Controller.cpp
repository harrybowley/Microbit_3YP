/**
 * The main file for the Controller in a Big Screen
 * Intended for use with one User and any number of Workers
 * 
 * The Controller handles pairing of Workers to the Screen, and relays the User's commands to the Workers
 */



#include "BigScreenCommons.h"
#include <map>
#include <utility>


//store images in FLASH memory
const uint8_t ARROW_N_MAP[] __attribute__ ((aligned (4))) = { 0xff, 0xff, 5, 0, 5, 0, 0, 0, 255, 0, 0, 0, 255, 255, 255, 0, 255, 0, 255, 0, 255, 0, 0, 255, 0, 0, 0, 0, 255, 0, 0};
MicroBitImage ARROW_N((ImageData*)ARROW_N_MAP);
const uint8_t ARROW_E_MAP[] __attribute__ ((aligned (4))) = { 0xff, 0xff, 5, 0, 5, 0, 0, 0, 255, 0, 0, 0, 0, 0, 255, 0, 255, 255, 255, 255, 255, 0, 0, 0, 255, 0, 0, 0, 255, 0, 0};
MicroBitImage ARROW_E((ImageData*)ARROW_E_MAP);
const uint8_t ARROW_S_MAP[] __attribute__ ((aligned (4))) = { 0xff, 0xff, 5, 0, 5, 0, 0, 0, 255, 0, 0, 0, 0, 255, 0, 0, 255, 0, 255, 0, 255, 0, 255, 255, 255, 0, 0, 0, 255, 0, 0};
MicroBitImage ARROW_S((ImageData*)ARROW_S_MAP);
const uint8_t ARROW_W_MAP[] __attribute__ ((aligned (4))) = { 0xff, 0xff, 5, 0, 5, 0, 0, 0, 255, 0, 0, 0, 255, 0, 0, 0, 255, 255, 255, 255, 255, 0, 255, 0, 0, 0, 0, 0, 255, 0, 0};
MicroBitImage ARROW_W((ImageData*)ARROW_W_MAP);
// happy face for pairing complete:
const uint8_t HAPPY_MAP[] __attribute__ ((aligned (4))) = { 0xff, 0xff, 5, 0, 5, 0, 0, 255, 0, 255, 0, 0, 255, 0, 255, 0, 0, 0, 0, 0, 0, 255, 0, 0, 0, 255, 0, 255, 255, 255, 0};
MicroBitImage HAPPY((ImageData*)HAPPY_MAP);


MicroBit uBit;
Fragmenter fragger(&uBit);


//store of workers with their ID and offset from us
std::map<uint8_t, std::pair<int8_t,int8_t> > workers{
    {TARGET_CONTROLLER,{0,0}} //add self as a paired screen
};

//initialise properties:

uint8_t id=TARGET_CONTROLLER;

uint8_t highestID = 9; //next assigned ID should be this+1

//max/min coords of screens relative to controller:
int8_t top = 0; 
int8_t left = 0;
int8_t bottom = 0;
int8_t right = 0;

bool allowPairing = true; //may accept new pair requests

uint8_t pairingID=0; //ID of Worker currently attempting to pair
uint8_t assistingID=0; //ID of already-paired Worker assisting in pair
//directions in pairing, 10 = no direction selected
uint8_t pairingDirection=10; //direction to assisting device
uint8_t assistingDirection=10; //direction to pairing device
// 0, 1, 2, 3 is up, right, down, left

//directions face each other
bool directionsMatch(){
    return ((assistingDirection+2)%4)==pairingDirection;
}

//displays the pairing direction as an arrow on the LEDs
void displayDirection(uint8_t direction){
    switch (direction){
        case 0: //up
            uBit.display.image.paste(ARROW_N);
            break;
        case 1: //right
            uBit.display.image.paste(ARROW_E);
            break;
        case 2: //down
            uBit.display.image.paste(ARROW_S);
            break;
        case 3: //left
            uBit.display.image.paste(ARROW_W);
            break;
    }
}

//moves the given offsets in the given direction
void updateOffsets(int8_t* xOff, int8_t* yOff, uint8_t direction){
    if (direction%2 == 1){
        *xOff += -direction +2; //+1 for right, -1 for left
        return;
    }
    *yOff += direction -1; //+1 for down, -1 for up
}

//save this worker to the list
void saveWorker(uint8_t workerID, int8_t xOff, int8_t yOff){
    workers[workerID] = {xOff, yOff};
    if (yOff<top){top=yOff;}
    if (yOff>bottom){bottom=yOff;}
    if (xOff<left){left=xOff;}
    if (xOff>right){right=xOff;}
}


//send an ack to the pairing Worker
void pairAcknowledge(bool ack){
    PairAcknowledgeDatagram d(ack);
    BigScreenCommons::sendAppPacket(pairingID, id, TYPE_PAIR_ACKNOWLEDGE, &d, &uBit);
}

//send an ack to the assisting Worker
void assistAcknowledge(bool ack){
    if (assistingID==id){
        //sending it to ourself so just handle it
        if (ack){return;}
        uBit.display.clear(); //stop displaying arrow
        return;
    }

    PairAssistAcknowledgeDatagram d(ack);
    BigScreenCommons::sendAppPacket(assistingID, id, TYPE_PAIR_ASSIST_ACKNOWLEDGE, &d, &uBit);
}

/**
 * If directions match, save the pairing Worker
 * cancel the assist
 * and display a HAPPY face for 500ms
 */
void pairComplete(){
    if (!directionsMatch()){
        //cancel both
        pairAcknowledge(false);
        assistAcknowledge(false);
        pairingID = 0;
        assistingID = 0;
        assistingDirection = 10;
        pairingDirection = 10;
        return;
    }

    assistAcknowledge(false); //cancel assist as no longer needed

    //calulate offsets and ID:
    int8_t xOff= workers[assistingID].first;
    int8_t yOff= workers[assistingID].second;
    updateOffsets(&xOff, &yOff, assistingDirection);
    uint8_t workerID = highestID++;

    //send info to new Worker:
    PairCompleteDatagram d(workerID, xOff, yOff);
    BigScreenCommons::sendAppPacket(pairingID, id, TYPE_PAIR_COMPLETE, &d, &uBit);

    saveWorker(workerID, xOff, yOff);

    //reset pairing properties:
    assistingID=0;
    pairingID=0;
    assistingDirection = 10;
    pairingDirection = 10;

    //display pair complete:
    uBit.display.image.paste(HAPPY);
    uBit.sleep(500);
    uBit.display.clear();
}

/**
 * Broadcast the given image to the Workers
 * With the top-left offset for positioning
 */
void imageBroadcast(MicroBitImage i){
    uint8_t target = TARGET_ALL_SCREENS;
    uint8_t sender = id;

    //construct image datagram:
    uint8_t w = i.getWidth();
    uint8_t h = i.getHeight();
    uint8_t* bitmap = i.getBitmap();

    ImageBroadcastDatagram d(w, h, -left, -top, bitmap);
    //send it:
    BigScreenCommons::sendAppPacket(target, sender, TYPE_IMAGE_BROADCAST, &d, &uBit);

    //display it as well:
    uBit.display.image.paste(i,-left*-5,-top*-5);
}

/**
 * Update the user with the Screen size and shape
 */
void userUpdate(){
    int8_t width = right-left+1;
    int8_t height = bottom-top+1;

    //bool array of where Workers are within the Screen rectangle:
    BitArray2D bits(width, height);
    for (const auto& [_, value] : workers){
        bits.set(value.first-left, value.second-top, 1);
    }
    
    UserUpdateDatagram d(width, height, bits);
    BigScreenCommons::sendAppPacket(TARGET_USER, id, TYPE_USER_UPDATE, &d, &uBit);
}

/**
 * Called when a pairRequest is received
 * Begins pairing with the device and nacks previous pair
 * Or completes pairing if there is already an assist
 */
void onPairRequest(AddressingDatagram& addr){
    if (!allowPairing){
        pairingID = addr.getSender();
        pairAcknowledge(false);
        return;
    }
    if (pairingID!=addr.getSender()){
        //end previoius pairing and start this one
        pairAcknowledge(false);
        pairingID = addr.getSender();
    }

    PairRequestDatagram* rec = (PairRequestDatagram*)addr.getPayload();
    pairingDirection = rec->getDirection();

    pairAcknowledge(true);
    //if already have an assist, pair complete and cancel assist:
    if (assistingID!=0){
        pairComplete();
    }
}

/**
 * Called when a pairAssistRequest is received
 * Acks the assist and nacks previous assist
 * Or completes pairing if there is already a pairer
 */
void onPairAssist(AddressingDatagram& addr){
    if (workers.find(addr.getSender())==workers.end()){return;} //if assister isn't paired somehow

    if (assistingID!=addr.getSender()){
        //end previoius pairing before starting this one
        assistAcknowledge(false);
        assistingID = addr.getSender();
    }
    if (!allowPairing){ //if no pairing, cancel it immediately
        assistAcknowledge(false);
        return;
    }

    PairAssistDatagram* rec = (PairAssistDatagram*)addr.getPayload();
    assistingDirection = rec->getDirection();
    
    assistAcknowledge(true);
    //if already have a device pairing, pair complete and cancel assist
    if (pairingID!=0){
        pairComplete();
    }
}

/**
 * Called when an imageBroadcast is received
 * reconstructs the image and relays it with imageBroadcast()
 */
void onImageBroadcast(AddressingDatagram& addr){
    if (addr.getSender()!=TARGET_USER){return;}

    ImageBroadcastDatagram* rec = (ImageBroadcastDatagram*)addr.getPayload();

    MicroBitImage i(rec->getWidth(), rec->getHeight(), rec->getBitmap()); //received image to paste onto it
    imageBroadcast(i);
}

/**
 * Called when a userRequest is received
 * sends a userUpdate
 */
void onUserRequest(){
    //no data in request datagram so don't bother making it
    userUpdate();
}

//resets pairing directions and NACKs pairers
void cancelPairing(){
    if (assistingID!=id){
        assistAcknowledge(false);
        assistingID = id;
    } else {uBit.display.clear();}
    if (pairingID!=0){
        pairAcknowledge(false);
        pairingID = 0;
    }
    assistingDirection = 10;
    pairingDirection = 10;
}

/**
 * Called when an allowPairing is received
 * sets whether we can pair new devices
 * and cancels current pairing attempts if not
 */
void onAllowPairing(AddressingDatagram& addr){
    AllowPairingDatagram* rec = (AllowPairingDatagram*)addr.getPayload();
    allowPairing = rec->getAllowed();
    if (allowPairing){return;}
    //stop all current pairing
    cancelPairing();
}



void onButtonAB(MicroBitEvent e){
    //stop all pairing
    cancelPairing();
}

/**
 * for assisting in pairing a new Worker
 * calls assistAcknowledge
 * or pairComplete if already a pairer
 */
void assistPairing(){
    if (!allowPairing){return;}
    if (assistingID!=id){
        assistAcknowledge(false);
        assistingID = id;
    }
    displayDirection(assistingDirection);
    if (pairingID!=0){
        pairComplete();
    }
}

/**
 * Set the pairing direction 
 * and call assistPairing
 */
void onButtonA(MicroBitEvent e){
    assistingDirection = 3;
    assistPairing();
}

/**
 * Set the pairing direction 
 * and call assistPairing
 */
void onButtonB(MicroBitEvent e){
    assistingDirection = 1;
    assistPairing();
}

/**
 * Set the pairing direction 
 * and call assistPairing
 */
void onLogo(MicroBitEvent e){
    assistingDirection = 0;
    assistPairing();
}

/**
 * Set the pairing direction 
 * and call assistPairing
 */
void onPin2(MicroBitEvent e){
    assistingDirection = 2;
    assistPairing();
}

/**
 * receives defragmented data from the fragmenter
 * calls the relevant onPacket handler
 */
void onDefrag(MicroBitEvent e){

    //get the raw data from the fragger:
    std::vector<uint8_t> data = fragger.getData(e.value); //must delete this data. Again bad practice
    if (data.empty()){return;}

    //contruct the addressing datagram:
    AddressingDatagram addr = AddressingDatagram(data, 0);

    //get target and ignore if not for this device:
    uint8_t target = addr.getTarget();
    if (target!=id){return;} //message is for someone else

    //send to relevant handler:
    uint8_t type = addr.getPayloadType();
    switch (type){
        case TYPE_PAIR_REQUEST:
            onPairRequest(addr);
            break;
        case TYPE_PAIR_ASSIST:
            onPairAssist(addr);
            break;
        case TYPE_IMAGE_BROADCAST:
            onImageBroadcast(addr);
            break;
        case TYPE_USER_REQUEST:
            onUserRequest();
            break;
        case TYPE_ALLOW_PAIRING:
            onAllowPairing(addr);
            break;
        default:
            break;
    }
}



/**
 * Setup, then release_fiber for events and handlers to do everything
 */
int main()
{
    uBit.init();
    uBit.seedRandom();
    uBit.radio.enable();
    uBit.display.setDisplayMode(DISPLAY_MODE_GREYSCALE);

    uBit.messageBus.listen(MICROBIT_ID_BUTTON_A, MICROBIT_BUTTON_EVT_CLICK, onButtonA);
    uBit.messageBus.listen(MICROBIT_ID_BUTTON_B, MICROBIT_BUTTON_EVT_CLICK, onButtonB);
    uBit.messageBus.listen(MICROBIT_ID_BUTTON_AB, MICROBIT_BUTTON_EVT_CLICK, onButtonAB);
    uBit.messageBus.listen(MICROBIT_ID_IO_P2, MICROBIT_BUTTON_EVT_CLICK, onPin2);
    uBit.messageBus.listen(MICROBIT_ID_LOGO, MICROBIT_BUTTON_EVT_CLICK, onLogo);

    uBit.io.P2.isTouched(); //configure P2 for touch

    fragger.listen(onDefrag); //send defragged messages to onDefrag


    release_fiber();
}
