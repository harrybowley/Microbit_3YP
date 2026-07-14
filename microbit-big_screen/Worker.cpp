/**
 * The main file for a worker in a Big Screen
 * Intended for use with one Controller, one User, and any number of other Workers
 */

#include "BigScreenCommons.h"

//states for this Worker
const int STATE_UNPAIRED = 0; //initial state / after receiving pair NACK
const int STATE_WAITING_TO_PAIR = 1; //state after sending pair request
const int STATE_PAIRING = 2; //state after receiving pair ACK
const int STATE_PAIRED = 3; //state after receiving pair complete / after receiving assist NACK
const int STATE_ASSISTING = 4; //state after pressing a direction key and sending pair assist req

//store images in FLASH memory
// arrows for pairing directions:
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

//initialise state and properties
int state = STATE_UNPAIRED;
uint8_t id=250; //default value, will be overwritten
int8_t xOff=0; //offsets for displaying broadcast images
int8_t yOff=0;
uint8_t direction=0; //direction for pairing/assisting
// 0, 1, 2, 3 is up, right, down, left

//displays the pairing direction as an arrow on the LEDs
void displayDirection(){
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

/**
 * called when an imageBroadcast is received
 * displays the designated part of the image broadcast 
 * addr: the addressing datagram of the received packet
 */
void onImageBroadcast(AddressingDatagram& addr){
    if (state!=STATE_PAIRED){return;} //ignore if not paired

    //construct the image sent:
    ImageBroadcastDatagram* rec = (ImageBroadcastDatagram*)addr.getPayload();
    MicroBitImage i(rec->getWidth(), rec->getHeight(), rec->getBitmap());

    //display it at the correct position:
    uBit.display.clear();
    uBit.display.image.paste(i,(xOff+rec->getXOff())*-5,(yOff+rec->getYOff())*-5);
}

/**
 * called when a pairAcknowledge is received
 * displays the direction if confirmed
 * or exits pairing state if not
 * addr: the addressing datagram of the received packet
 */
void onPairAcknowledge(AddressingDatagram& addr){
    if ((state!=STATE_WAITING_TO_PAIR) && (state!=STATE_PAIRING)){return;} //receive if waiting or to cancel a pairing

    //display arrow and enter pairing if confirmed is true
    //exit pairing if false

    PairAcknowledgeDatagram* rec = (PairAcknowledgeDatagram*)addr.getPayload();

    if (rec->getConfirmed()){
        state = STATE_PAIRING;
        displayDirection();
    } else{
        //exit pairing
        state = STATE_UNPAIRED;
        uBit.display.clear();
    }
}

/**
 * called when a pairAssistAcknowledge is received
 * displays direction if confirmed
 * or exits pair assist state if not
 * addr: the addressing datagram of the received packet
 */
void onPairAssistAcknowledge(AddressingDatagram& addr){
    if (state!=STATE_ASSISTING){return;}
    //exit pair assist if false
    PairAssistAcknowledgeDatagram* rec = (PairAssistAcknowledgeDatagram*)addr.getPayload();

    if (rec->getConfirmed()){
        displayDirection();
    } else{
        //exit assisting
        state = STATE_PAIRED;
        uBit.display.clear();
    }
}

/**
 * called when a pairComplete is received
 * sets id and offsets, and enters paired state
 * displays a HAPPY face for 500ms
 * addr: the addressing datagram of the received packet
 */
void onPairComplete(AddressingDatagram& addr){
    //accept in WAITING just in case pair ack is received after complete
    if (state!=STATE_PAIRING && state!=STATE_WAITING_TO_PAIR){return;}

    //set id, offset, and enter paired state

    PairCompleteDatagram* rec = (PairCompleteDatagram*)addr.getPayload();

    id = rec->getID();
    xOff = rec->getXOff();
    yOff = rec->getYOff();
    state = STATE_PAIRED;

    //display pair complete
    uBit.display.image.paste(HAPPY);
    uBit.sleep(500);
    uBit.display.clear();
}

/**
 * called to request to pair with the controller in the current direction
 * changes state and sends packet, onPairAcknowledge will display direction if confirmed by controller
 */
void pairRequest(){
    PairRequestDatagram d(direction);
    BigScreenCommons::sendAppPacket(TARGET_CONTROLLER, id, TYPE_PAIR_REQUEST, &d, &uBit);

    state = STATE_WAITING_TO_PAIR;
}

/**
 * called to assist in pairing another Worker in the current direction
 * changes state and sends packet, onPairAssistAcknowledge will display direction if confirmed by controller
 */
void pairAssist(){
    PairAssistDatagram d(direction);
    BigScreenCommons::sendAppPacket(TARGET_CONTROLLER, id, TYPE_PAIR_ASSIST, &d, &uBit);

    state = STATE_ASSISTING;
}



/**
 * Set the pairing direction 
 * and call pairRequest if unpaired
 * or pairAssist if paired already 
 */
void onButtonA(MicroBitEvent e){
    direction = 3;
    if ((state==STATE_UNPAIRED) || (state==STATE_WAITING_TO_PAIR) || (state==STATE_PAIRING)){
        pairRequest();
    } else if ((state==STATE_PAIRED) || (state==STATE_ASSISTING)){
        pairAssist();
    }
}

/**
 * Set the pairing direction 
 * and call pairRequest if unpaired
 * or pairAssist if paired already 
 */
void onButtonB(MicroBitEvent e){
    direction = 1;
    if ((state==STATE_UNPAIRED) || (state==STATE_WAITING_TO_PAIR) || (state==STATE_PAIRING)){
        pairRequest();
    } else if ((state==STATE_PAIRED) || (state==STATE_ASSISTING)){
        pairAssist();
    }
}

/**
 * Set the pairing direction 
 * and call pairRequest if unpaired
 * or pairAssist if paired already 
 */
void onLogo(MicroBitEvent e){
    direction = 0;
    if ((state==STATE_UNPAIRED) || (state==STATE_WAITING_TO_PAIR) || (state==STATE_PAIRING)){
        pairRequest();
    } else if ((state==STATE_PAIRED) || (state==STATE_ASSISTING)){
        pairAssist();
    }
}

/**
 * Set the pairing direction 
 * and call pairRequest if unpaired
 * or pairAssist if paired already 
 */
void onPin2(MicroBitEvent e){
    direction = 2;
    if ((state==STATE_UNPAIRED) || (state==STATE_WAITING_TO_PAIR) || (state==STATE_PAIRING)){
        pairRequest();
    } else if ((state==STATE_PAIRED) || (state==STATE_ASSISTING)){
        pairAssist();
    }
}

/**
 * receives defragmented data from the fragmenter
 * calls the relevant onPacket handler
 */
void onDefrag(MicroBitEvent e){

    //get the raw data from the fragger:
    std::vector<uint8_t> data = fragger.getData(e.value);
    if (data.empty()){return;}

    //contruct the addressing datagram:
    AddressingDatagram addr = AddressingDatagram(data, 0);

    //get target and ignore if not for this device:
    uint8_t target = addr.getTarget();
    if (target!=id && target!=TARGET_ALL_SCREENS){return;} //message is for someone else

    //send to relevant handler:
    uint8_t type = addr.getPayloadType();
    switch (type){
        case TYPE_IMAGE_BROADCAST:
            onImageBroadcast(addr);
            break;
        case TYPE_PAIR_ACKNOWLEDGE:
            onPairAcknowledge(addr);
            break;
        case TYPE_PAIR_ASSIST_ACKNOWLEDGE:
            onPairAssistAcknowledge(addr);
            break;
        case TYPE_PAIR_COMPLETE:
            onPairComplete(addr);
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
    uBit.messageBus.listen(MICROBIT_ID_IO_P2, MICROBIT_BUTTON_EVT_CLICK, onPin2);
    uBit.messageBus.listen(MICROBIT_ID_LOGO, MICROBIT_BUTTON_EVT_CLICK, onLogo);

    uBit.io.P2.isTouched(); //configure P2 for touch

    //generate a temporary, random, high ID to use in pairing
    id = microbit_random(127)+128;

    fragger.listen(onDefrag); //send defragged messages to onDefrag

    release_fiber();
}
