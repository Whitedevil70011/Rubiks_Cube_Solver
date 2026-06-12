#include "RubiksCube.h"
#include<bits/stdc++.h>
using namespace std;
#include "RubiksCube1dArray.cpp"
#include "RubiksCube3dArray.cpp"
int main() {
    RubiksCube *cube = new RubiksCube3dArray();
    cube->print();

    // cube->f().r().u().bprime().l2().dprime();
    // cube->print();

    return 0;

}