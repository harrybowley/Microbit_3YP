#include "BigScreenCommons.h"

/**
 * Constructs the addressing datagram for the message
 * Fills a uint8_t array with its data
 * And sends this with the fragmenter
 */
void BigScreenCommons::sendAppPacket(uint8_t target, uint8_t sender, uint8_t appType, GenericDatagram* app, MicroBit* uBit){
    AddressingDatagram addr(target, sender, appType, app);

    std::vector<uint8_t> data(addr.getSize());
    addr.fillData(data, 0);

    Fragmenter::fragmentAndSend(uBit, data, MICROBIT_RADIO_MAX_PACKET_SIZE);
}