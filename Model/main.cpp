#include <bits/stdc++.h>
#include "RubiksCube.h"
#include "RubiksCube3dArray.cpp"
#include "RubiksCube.cpp"

using namespace std;

int main() {
    RubiksCube *cube = new RubiksCube3dArray();
    cube->print();

    // cube->f().r().u().bprime().l2().dprime();
    // cube->print();

    return 0;
}