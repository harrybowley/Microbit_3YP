#include "UserRequestDatagram.h"

UserRequestDatagram::UserRequestDatagram()
    : GenericDatagram(nullptr, LAYER_NONE, 0) {}

UserRequestDatagram::UserRequestDatagram(std::vector<uint8_t>& b, int startIndex){
    fillPayload(b, startIndex, 0);
}

void UserRequestDatagram::fillData(std::vector<uint8_t>& b, int startIndex){
    GenericDatagram::fillData(b,startIndex);
}
