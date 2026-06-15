#include "PatternDatabase.h"

using namespace std;

PatternDatabase::PatternDatabase(const size_t size, size_t numEntries) :
        data(size, 0xFF), size(size), numEntries(numEntries) {
}

PatternDatabase::PatternDatabase(const size_t size, uint8_t init_val) :
        data(size, init_val), size(size), numEntries(0) {
}



bool PatternDatabase::setNumMoves(const uint32_t ind,
                                  const uint8_t numMoves)
{
    uint8_t oldMoves = this->getNumMoves(ind);

    // New item is getting added
    if(oldMoves == 0xF){
        ++this->numEntries;
    }

    if(oldMoves > numMoves){
        this->data.set(ind, numMoves);
        return true;
    }
    return false;
}

bool PatternDatabase::setNumMoves(const RubiksCube &cube, const uint8_t numMoves) {
    return this->setNumMoves(this->getDatabaseIndex(cube), numMoves);
}

uint8_t PatternDatabase::getNumMoves(const uint32_t ind) const {
    return this->data.get(ind);
}

uint8_t PatternDatabase::getNumMoves(const RubiksCube &cube) const {
    return this->getNumMoves(this->getDatabaseIndex(cube));
}

size_t PatternDatabase::getSize() const {
    return this->size;
}

size_t PatternDatabase::getNumItems() const {
    return this->numEntries;
}

bool PatternDatabase::isFull() const {
    return this->numEntries == this->size;
}

void PatternDatabase::reset() {
    if(this->numEntries != 0){
        this->data.reset(0xFF);
        this->numEntries = 0;
    }
}

vector<uint8_t> PatternDatabase::inflate() const {
    vector<uint8_t> inflated(this->size);
    for (size_t i = 0; i < this->size; ++i) {
        inflated[i] = this->data.get(i);
    }
    return inflated;
}

void PatternDatabase::toFile(const string &filePath) const {

    /// it helps to store the  data n local disk and reuse after

    ofstream writer(filePath, ios::out | ios::binary | ios::trunc);

    if(!writer.is_open())
        throw "Failed to open the file to write";

    writer.write(
            reinterpret_cast<const char*>(this->data.getData()),
            this->data.storageSize()
            );

    writer.close();
}
bool PatternDatabase::fromFile(const string &filePath) {
    ifstream reader(filePath, ios::in | ios::binary | ios::ate);
/// it use to reload the data bse from local storage 
    if(!reader.is_open())
        return false;

    size_t fileSize = reader.tellg();

    if(fileSize != this->data.storageSize()){
        reader.close();
        throw "Database corrupt! Failed to open Reader";
    }

    reader.seekg(0, ios::beg);
    reader.read(
            reinterpret_cast<char*> (this->data.getData()),
            this->data.storageSize()
            );
    reader.close();
    this->numEntries = this->size;
    return true;
}