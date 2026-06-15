#ifndef RUBIKS_CUBE_SOLVER_NIBBLEARRAY_H
#define RUBIKS_CUBE_SOLVER_NIBBLEARRAY_H

#include <bits/stdc++.h>

using namespace std;

class NibbleArray
{
    size_t size;
    vector<uint8_t> data;

public:
    NibbleArray(size_t size, const uint8_t val = 0xFF);

    uint8_t get(size_t index) const;
    void set(size_t index, uint8_t value);
    unsigned char *getData();

    const unsigned char *getData() const;
    size_t storageSize() const;
    void inflate(vector<uint8_t> &dest) const;

    void reset(const uint8_t val = 0xFF);
};
#endif // RUBIKS_CUBE_SOLVER_NIBBLEARRAY_H