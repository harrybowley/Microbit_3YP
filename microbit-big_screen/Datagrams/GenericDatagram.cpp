#include "GenericDatagram.h"

//include all packets for construction in fillPayload:
#include "AddressingDatagram.h"
#include "AllowPairingDatagram.h"
#include "ImageBroadcastDatagram.h"
#include "PairAcknowledgeDatagram.h"
#include "PairAssistAcknowledgeDatagram.h"
#include "PairAssistDatagram.h"
#include "PairCompleteDatagram.h"
#include "PairRequestDatagram.h"
#include "UserRequestDatagram.h"
#include "UserUpdateDatagram.h"

//contructor for a GenericDatagram from properties
GenericDatagram::GenericDatagram(GenericDatagram *payload, uint8_t payloadType, int headerLen) : 
        payload(payload), payloadType(payloadType), headerLen(headerLen){
    if (payload){size = payload->getSize() + headerLen + 1;}
    else {size = headerLen+1;}
}

GenericDatagram::GenericDatagram(){}

//reconstruct the payload and payloadType from data
void GenericDatagram::fillPayload(std::vector<uint8_t>& b, int startIndex, int headerLen){
    headerLen = headerLen;
    //extract payload type:
    payloadType = b[startIndex + headerLen]; //type at end of header list, before payload

    //contruct payload datagram:
    switch (payloadType){
        case LAYER_NONE:
            break;
        case LAYER_ADDRESSING:
            payload = new AddressingDatagram(b,startIndex+headerLen+1);
            cleanUp = true; //make sure to delete payload
            break;
        case TYPE_ALLOW_PAIRING:
            payload = new AllowPairingDatagram(b,startIndex+headerLen+1);
            cleanUp = true; //make sure to delete payload
            break;
        case TYPE_IMAGE_BROADCAST:
            payload = new ImageBroadcastDatagram(b,startIndex+headerLen+1);
            cleanUp = true; //make sure to delete payload
            break;
        case TYPE_PAIR_ACKNOWLEDGE:
            payload = new PairAcknowledgeDatagram(b,startIndex+headerLen+1);
            cleanUp = true; //make sure to delete payload
            break;
        case TYPE_PAIR_ASSIST:
            payload = new PairAssistDatagram(b,startIndex+headerLen+1);
            cleanUp = true; //make sure to delete payload
            break;
        case TYPE_PAIR_ASSIST_ACKNOWLEDGE:
            payload = new PairAssistAcknowledgeDatagram(b,startIndex+headerLen+1);
            cleanUp = true; //make sure to delete payload
            break;
        case TYPE_PAIR_COMPLETE:
            payload = new PairCompleteDatagram(b,startIndex+headerLen+1);
            cleanUp = true; //make sure to delete payload
            break;
        case TYPE_PAIR_REQUEST:
            payload = new PairRequestDatagram(b,startIndex+headerLen+1);
            cleanUp = true; //make sure to delete payload
            break;
        case TYPE_USER_REQUEST:
            payload = new UserRequestDatagram(b,startIndex+headerLen+1);
            cleanUp = true; //make sure to delete payload
            break;
        case TYPE_USER_UPDATE:
            payload = new UserUpdateDatagram(b,startIndex+headerLen+1);
            cleanUp = true; //make sure to delete payload
            break;

        default:
            break;
    }

    if (payload){size = payload->getSize() + headerLen + 1;}
    else {size = headerLen+1;} //just payloadType
}

int GenericDatagram::getSize(){return size;}
int GenericDatagram::getHeaderLen(){return headerLen;}
uint8_t GenericDatagram::getPayloadType(){return payloadType;}
GenericDatagram* GenericDatagram::getPayload(){return payload;}

/**
 * fills property data into the given array from the startIndex
 * recurses into payload
 */
void GenericDatagram::fillData(std::vector<uint8_t>& b, int startIndex){
    //fill the type and payload:
    b[startIndex+headerLen] = payloadType;
    if (payload){payload->fillData(b,startIndex+headerLen+1);}
}

//if used new, make sure to delete it:
GenericDatagram::~GenericDatagram(){
    if (cleanUp){delete payload;}
}