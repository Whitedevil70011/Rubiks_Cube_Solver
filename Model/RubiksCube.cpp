#include "RubiksCube.h"

char RubiksCube::getColorLetter(Color color)
{
    switch (color)
    {
    case Color::WHITE:
        return 'W';
    case Color::YELLOW:
        return 'Y';
    case Color::RED:
        return 'R';
    case Color::ORANGE:
        return 'O';
    case Color::BLUE:
        return 'B';
    case Color::GREEN:
        return 'G';
    default:
        throw invalid_argument("Invalid color");
    }
}

string RubiksCube::getMove(Move ind)
{
    switch (ind)
    {
    case Move::L:
        return "L";
    case Move::LPIME:
        return "L'";
    case Move::L2:
        return "L2";
    case Move::R:
        return "R";
    case Move::RPIME:
        return "R'";
    case Move::R2:
        return "R2";
    case Move::U:
        return "U";
    case Move::UPIME:
        return "U'";
    case Move::U2:
        return "U2";
    case Move::D:
        return "D";
    case Move::DPIME:
        return "D'";
    case Move::D2:
        return "D2";
    case Move::F:
        return "F";
    case Move::FPIME:
        return "F'";
    case Move::F2:
        return "F2";
    case Move::B:
        return "B";
    case Move::BPIME:
        return "B'";
    case Move::B2:
        return "B2";
    default:
        throw invalid_argument("Invalid move");
    }
}

RubiksCube &RubiksCube::move(Move move)
{
    switch (move)
    {
    case Move::L:
        return l();
    case Move::LPIME:
        return lprime();
    case Move::L2:
        return l2();
    case Move::R:
        return r();
    case Move::RPIME:
        return rprime();
    case Move::R2:
        return r2();
    case Move::U:
        return u();
    case Move::UPIME:
        return uprime();
    case Move::U2:
        return u2();
    case Move::D:
        return d();
    case Move::DPIME:
        return dprime();
    case Move::D2:
        return d2();
    case Move::F:
        return f();
    case Move::FPIME:
        return fprime();
    case Move::F2:
        return f2();
    case Move::B:
        return b();
    case Move::BPIME:
        return bprime();
    case Move::B2:
        return b2();
    default:
        throw invalid_argument("Invalid move");
    }
}

RubiksCube &RubiksCube::invert(Move move)
{
    switch (move)
    {
    case Move::L:
        return lprime();
    case Move::LPIME:
        return l();
    case Move::L2:
        return l2();
    case Move::R:
        return rprime();
    case Move::RPIME:
        return r();
    case Move::R2:
        return r2();
    case Move::U:
        return uprime();
    case Move::UPIME:
        return u();
    case Move::U2:
        return u2();
    case Move::D:
        return dprime();
    case Move::DPIME:
        return d();
    case Move::D2:
        return d2();
    case Move::F:
        return fprime();
    case Move::FPIME:
        return f();
    case Move::F2:
        return f2();
    case Move::B:
        return bprime();
    case Move::BPIME:
        return b();
    case Move::B2:
        return b2();
    default:
        throw invalid_argument("Invalid move");
    }
}

vector<RubiksCube::Move> RubiksCube::randomShuffleCube(unsigned int times)
{
    vector<Move> moves_performed;

    srand(time(0));
    for (unsigned int i = 0; i < times; i++) {
        unsigned int selectMove = (rand() % 18);
        moves_performed.push_back(static_cast<Move>(selectMove));
        this->move(static_cast<Move>(selectMove));
    }

    return moves_performed;
}







/// print 

void RubiksCube::print() const {
    cout << "Rubik's Cube:\n\n";

    for (int row = 0; row <= 2; row++) {
        for (unsigned i = 0; i < 7; i++) cout << " ";
        for (int col = 0; col <= 2; col++) {
            cout << getColorLetter(getColor(Face::UP, row, col)) << " ";
        }
        cout << "\n";
    }

    cout << "\n";

    for (int row = 0; row <= 2; row++) {

        for (int col = 0; col <= 2; col++) {
            cout << getColorLetter(getColor(Face::LEFT, row, col)) << " ";
        }
        cout << " ";

        for (int col = 0; col <= 2; col++) {
            cout << getColorLetter(getColor(Face::FRONT, row, col)) << " ";
        }
        cout << " ";

        for (int col = 0; col <= 2; col++) {
            cout << getColorLetter(getColor(Face::RIGHT, row, col)) << " ";
        }
        cout << " ";

        for (int col = 0; col <= 2; col++) {
            cout << getColorLetter(getColor(Face::BACK, row, col)) << " ";
        }
        cout << "\n";
    }

    cout << "\n";

    for (int row = 0; row <= 2; row++) {
        for (unsigned i = 0; i < 7; i++) cout << " ";
        for (int col = 0; col <= 2; col++) {
            cout << getColorLetter(getColor(Face::DOWN, row, col)) << " ";
        }
        cout << "\n";
    }
    cout << "\n";
}





//Helper function returns string of corner
string RubiksCube::getCornerColorString(uint8_t ind) const {
    string str = "";

    switch (ind) {
//        UFR
        case 0:
            str += getColorLetter(getColor(Face::UP, 2, 2));
            str += getColorLetter(getColor(Face::FRONT, 0, 2));
            str += getColorLetter(getColor(Face::RIGHT, 0, 0));
            break;

//            UFL
        case 1:
            str += getColorLetter(getColor(Face::UP, 2, 0));
            str += getColorLetter(getColor(Face::FRONT, 0, 0));
            str += getColorLetter(getColor(Face::LEFT, 0, 2));
            break;

//            UBL
        case 2:
            str += getColorLetter(getColor(Face::UP, 0, 0));
            str += getColorLetter(getColor(Face::BACK, 0, 2));
            str += getColorLetter(getColor(Face::LEFT, 0, 0));
            break;

//            UBR
        case 3:
            str += getColorLetter(getColor(Face::UP, 0, 2));
            str += getColorLetter(getColor(Face::BACK, 0, 0));
            str += getColorLetter(getColor(Face::RIGHT, 0, 2));
            break;

//            DFR
        case 4:
            str += getColorLetter(getColor(Face::DOWN, 0, 2));
            str += getColorLetter(getColor(Face::FRONT, 2, 2));
            str += getColorLetter(getColor(Face::RIGHT, 2, 0));
            break;

//            DFL
        case 5:
            str += getColorLetter(getColor(Face::DOWN, 0, 0));
            str += getColorLetter(getColor(Face::FRONT, 2, 0));
            str += getColorLetter(getColor(Face::LEFT, 2, 2));
            break;

//            DBR
        case 6:
            str += getColorLetter(getColor(Face::DOWN, 2, 2));
            str += getColorLetter(getColor(Face::BACK, 2, 0));
            str += getColorLetter(getColor(Face::RIGHT, 2, 2));
            break;

//            DBL
        case 7:
            str += getColorLetter(getColor(Face::DOWN, 2, 0));
            str += getColorLetter(getColor(Face::BACK, 2, 2));
            str += getColorLetter(getColor(Face::LEFT, 2, 0));
            break;
    }
    return str;
}

uint8_t RubiksCube::getCornerIndex(uint8_t ind) const {
    string corner = getCornerColorString(ind);

    uint8_t ret = 0;

    // Bit 2 (4's place):
    // 0 -> White (W)
    // 1 -> Yellow (Y)
    for (auto c : corner) {
        if (c != 'W' && c != 'Y') continue;
        if (c == 'Y') {
            ret |= (1 << 2);   // Set bit 2 if color is Yellow
        }
    }

    // Bit 1 (2's place):
    // 0 -> Red (R)
    // 1 -> Orange (O)
    for (auto c : corner) {
        if (c != 'R' && c != 'O') continue;
        if (c == 'O') {
            ret |= (1 << 1);   // Set bit 1 if color is Orange
        }
    }


//     Suppose the 8 corner pieces are numbered:

// 0 = WRB
// 1 = WRG
// 2 = WOB
// 3 = WOG
// 4 = YRB
// 5 = YRG
// 6 = YOB
// 7 = YOG
// White = Up
// Yellow = Down
// Red = Left
// Orange = Right
// Blue = Front
// Green = Back
// In the solved cube:

// Position : 0 1 2 3 4 5 6 7
// Corner   : 0 1 2 3 4 5 6 7
    // Bit 0 (1's place):
    // 0 -> Blue (B)
    // 1 -> Green (G)
    for (auto c : corner) {
        if (c != 'B' && c != 'G') continue;
        if (c == 'G') {
            ret |= (1 << 0);   // Set bit 0 if color is Green
        }
    }

    return ret;
}
uint8_t RubiksCube::getCornerOrientation(uint8_t ind) const {
    string corner = getCornerColorString(ind);

    string actual_str = "";

    for (auto c: corner) {
        if (c != 'W' && c != 'Y') continue;
        actual_str.push_back(c);
    }

    if (corner[1] == actual_str[0]) {
        return 1;
    } else if (corner[2] == actual_str[0]) {
        return 2;
    } else return 0;
}