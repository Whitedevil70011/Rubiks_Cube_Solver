#include <bits/stdc++.h>
#include "../Model/RubiksCube.h"
#include "../Model/RubiksCube.cpp"
#include "../Model/math.cpp"
#include "../PatternDatabases/NibbleArray.cpp"
#include "../PatternDatabases/PatternDatabase.cpp"
#include "../PatternDatabases/CornerPatternDatabase.cpp"
#include "../PatternDatabases/CornerDBMaker.cpp"
#include "IDAstarSolver.h"

using namespace std;

int main() {
    string dbFileName = "cornerDB.bin";

    // Step 1: Generate the Corner Pattern Database (BFS)
    // This only needs to be done once — it takes a while.
    ifstream testFile(dbFileName);
    if (!testFile.good()) {
        testFile.close();
        cout << "=== Corner Pattern Database not found. Generating... ===" << endl;
        cout << "This may take several minutes and significant memory." << endl;

        CornerDBMaker dbMaker(dbFileName);
        dbMaker.bfsAndStore();

        cout << "=== Database generated and saved to " << dbFileName << " ===" << endl;
    } else {
        testFile.close();
        cout << "=== Corner Pattern Database found. Loading from file. ===" << endl;
    }

    // Step 2: Create a cube and shuffle it
    RubiksCube3dArray cube;
    cout << "\n--- Solved Cube ---" << endl;
    cube.print();

    // Shuffle with a small number of moves for testing
    int numShuffles = 4;
    cout << "\n--- Shuffling with " << numShuffles << " random moves ---" << endl;
    vector<RubiksCube::Move> shuffleMoves = cube.randomShuffleCube(numShuffles);

    cout << "Shuffle moves: ";
    for (auto m : shuffleMoves) {
        cout << RubiksCube::getMove(m) << " ";
    }
    cout << endl;

    cout << "\n--- Shuffled Cube ---" << endl;
    cube.print();

    // Step 3: Solve using IDA*
    cout << "\n=== Solving with IDA* ===" << endl;
    IDAstarSolver<RubiksCube3dArray, Hash3d> solver(cube, dbFileName);
    vector<RubiksCube::Move> solution = solver.solve();

    cout << "Solution found in " << solution.size() << " moves: ";
    for (auto m : solution) {
        cout << RubiksCube::getMove(m) << " ";
    }
    cout << endl;

    // Step 4: Verify the solution
    cout << "\n--- Solved Cube (after IDA*) ---" << endl;
    solver.rubiksCube.print();

    if (solver.rubiksCube.isSolved()) {
        cout << "\n=== SUCCESS! Cube is solved correctly! ===" << endl;
    } else {
        cout << "\n=== FAILURE! Cube is NOT solved. ===" << endl;
    }

    return 0;
}
