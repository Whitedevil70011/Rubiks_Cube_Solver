#include <bits/stdc++.h>
#include "Model/RubiksCube3dArray.cpp"
#include "Solver/IDAstarSolver.h"
#include "Scanner/CubeScanner.h"

using namespace std;

int main()
{
    string fileName = "Databases/cornerDepth5V1.txt";
    ifstream dbCheck(fileName, ios::binary);
    if (!dbCheck.good())
    {
        fileName = "cornerDB.bin";
        dbCheck.close();
        dbCheck.open(fileName, ios::binary);
        if (!dbCheck.good())
        {
            cerr << "Error: corner pattern database not found.\n";
            cerr << "Expected Databases/cornerDepth5V1.txt or cornerDB.bin\n";
            return 1;
        }
    }
    dbCheck.close();

    CubeScanner scanner(0);
    RubiksCube3dArray cube;
    scanner.scan(cube);
    cube.print();

    IDAstarSolver<RubiksCube3dArray, Hash3d> idAstarSolver(cube, fileName);
    auto solve_moves = idAstarSolver.solve();

    for (auto move : solve_moves)
        cout << RubiksCube::getMove(move) << " ";
    cout << "\n";
    idAstarSolver.rubiksCube.print();

    if (idAstarSolver.rubiksCube.isSolved())
    {
        cout << "\nCube solved successfully!\n";
    }
    else
    {
        cout << "\nWarning: cube is not fully solved.\n";
    }

    return 0;
}