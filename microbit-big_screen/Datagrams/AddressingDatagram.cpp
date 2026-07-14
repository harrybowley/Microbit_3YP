#include "AddressingDatagram.h"

//contructor for an AddressingDatagram to send
AddressingDatagram::AddressingDatagram(uint8_t target, uint8_t sender, uint8_t payloadType, GenericDatagram* payload)
    : GenericDatagram(payload, payloadType, 2), target(target), sender(sender){}


//constructor to reconstruct a received GenericDatagram 
AddressingDatagram::AddressingDatagram(std::vector<uint8_t>& b, int startIndex)
    : target(b[startIndex]), sender(b[startIndex+1]){
        fillPayload(b, startIndex, 2);
    }

//get the header properites:

uint8_t AddressingDatagram::getTarget(){return target;}
uint8_t AddressingDatagram::getSender(){return sender;}

//get the raw, reconstructable data to send:

void AddressingDatagram::fillData(std::vector<uint8_t>& b, int startIndex){
    b[startIndex] = target;
    b[startIndex+1] = sender;
    GenericDatagram::fillData(b,startIndex);
}
