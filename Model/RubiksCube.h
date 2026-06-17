/*
 * Rubik's Cube Solver
 * 
 * NOTE: Two representations are implemented:
 * - 3D Array Representation: cube[face][row][col] - used in RubiksCube3dArray
 * - 1D Array Representation: (to be implemented)
 */

#ifndef RUBIKCUBE_H
#define RUBIKCUBE_H

#include <bits/stdc++.h>

using namespace std;

class RubiksCube
{

public:
    enum class Color
    {
        WHITE,
        GREEN,
        RED,
        BLUE,
        ORANGE,
        YELLOW
    };
    enum class Face
    {
        UP,
        LEFT,
        FRONT,
        RIGHT,
        BACK,
        DOWN
    };

    enum class Move
    {
        L,
        LPIME,
        L2,
        R,
        RPIME,
        R2,
        U,
        UPIME,
        U2,
        D,
        DPIME,
        D2,
        F,
        FPIME,
        F2,
        B,
        BPIME,
        B2
    };

    virtual Color getColor(Face face, int row, int col) const = 0;

    virtual void setColor(Face face, int row, int col, Color color) = 0;

        /*
     * Returns the first letter of the given COLOR
     * Eg: For COLOR::GREEN, it returns 'G'
     */
    static char getColorLetter(Color  color);

    /*
     * Returns true if the Rubik Cube is solved, otherwise returns false.
     */
    virtual bool isSolved() const = 0;

      

    static string getMove(Move ind);


       

        void print() const;


          /*
     * Randomly shuffle the cube with 'times' moves and returns the moves performed.
     */
    vector<Move> randomShuffleCube(unsigned int times);

    RubiksCube &move(Move move);


    
    RubiksCube  &invert(Move move);

    virtual RubiksCube &f()=0;

    virtual RubiksCube &fprime()=0;
    virtual RubiksCube &f2()=0;

    virtual RubiksCube &b()=0;
    virtual RubiksCube &bprime()=0;
    virtual RubiksCube &b2()=0;

    virtual RubiksCube &l()=0;
    virtual RubiksCube &lprime()=0;
    virtual RubiksCube &l2()=0;

    virtual RubiksCube &r()=0;
    virtual RubiksCube &rprime()=0;
    virtual RubiksCube &r2()=0;

    virtual RubiksCube &u()=0;
    virtual RubiksCube &uprime()=0;
    virtual RubiksCube &u2()=0;

    virtual RubiksCube &d()=0;
    virtual RubiksCube &dprime()=0;
    virtual RubiksCube &d2()=0;



    
    /**
     * Returns a human-readable string describing the three sticker colors
     * of the corner located at physical corner position `ind`.
     * Typical format: three-letter color initials (e.g. "WGR") or
     * a full-name variant depending on the implementation.
     * @param ind Corner position index (0..7)
     * @return String representing the corner's three sticker colors.
     */
    string getCornerColorString(uint8_t ind) const;

    /**
     * Returns which corner cubie is currently sitting at physical
     * corner position `ind` (i.e. the permutation value).
     * @param ind Corner position index (0..7)
     * @return Corner cubie index (0..7) that occupies position `ind`.
     */
    uint8_t getCornerIndex(uint8_t ind) const;

    /**
     * Returns the orientation (twist) of the corner at position `ind`.
     * Orientation is usually encoded as 0, 1 or 2 where 0 means
     * the corner is correctly oriented.
     * @param ind Corner position index (0..7)
     * @return Orientation value in {0,1,2} for the corner at `ind`.
     */
    uint8_t getCornerOrientation(uint8_t ind) const;

    virtual bool operator==(const RubiksCube &other) const = 0;

};

#endif
