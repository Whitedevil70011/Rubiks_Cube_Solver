
#include "NibbleArray.h"

using namespace std;


NibbleArray::NibbleArray(const size_t size, const uint8_t val) :
        size(size), data(size / 2 + 1, val) {
}


uint8_t NibbleArray::get(const size_t index) const {

    size_t i= index / 2;
    uint8_t val = this->data.at(i);
    if (index % 2) {
        //odd pos first 4 bits from the right
        return val & 0x0F;
    } else {
        // even pos first  4 bits from the left
        return (val >> 4) & 0x0F;
    }


}

void NibbleArray::set(const size_t index, const uint8_t value) {
    size_t i= index / 2;
    uint8_t val = this->data.at(i);
    if (index % 2) {
        //odd pos first 4 bits from the right
        val = (val & 0xF0) | (value & 0x0F);
    } else {
        // even pos first  4 bits from the left
        val = (val & 0x0F) | ((value << 4) & 0xF0);
    }
    this->data.at(i) = val;
}

unsigned char *NibbleArray::getData() {
    return this->data.data();
}

size_t NibbleArray::storageSize() const {
    return this->data.size();
}

const unsigned char *NibbleArray::getData() const {
    return this->data.data();
}


// Reset the array
void NibbleArray::reset(const uint8_t val) {
    fill(this->data.begin(), this->data.end(), val);
}