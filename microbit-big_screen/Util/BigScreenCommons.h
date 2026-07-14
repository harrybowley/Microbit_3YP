#ifndef BIG_SCREEN_COMMONS_H
#define BIG_SCREEN_COMMONS_H

#include "BigScreenConstants.h"

//include all packet types:
#include "GenericDatagram.h"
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

#include "Fragmenter.h"

#include "BitArray2D.h"
#include <vector>

/**
 * Class for some common functions in the Big Screen
 */
class BigScreenCommons{
    public:

    static void sendAppPacket(uint8_t target, uint8_t sender, uint8_t appType, GenericDatagram* app, MicroBit* uBit);

};


#endif