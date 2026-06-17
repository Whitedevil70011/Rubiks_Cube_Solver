// #include <bits/stdc++.h>
// // #include "../DFSSolver.h"
// #include "RubiksCube.h"
// #include "RubiksCube3dArray.cpp"
// #include "RubiksCube.cpp"

// using namespace std;

// int main()
// {
//     RubiksCube3dArray cube1;
//     cube1.print();

//     // cube->f().r().u().bprime().l2().dprime();
//     // cube->print();
//     RubiksCube3dArray cube2;
//     if (cube1 == cube2)
//     {
//         cout << "cube are equal " << endl;
//     }
//     cube1.l();
//     // Copy cube data

//     if (cube1 == cube2)
//     {
//         cout << "cube are equal " << endl;
//     }
//     else
//         cout << "NOt equal" << endl;

//     cube1.lprime();

//     unordered_map<RubiksCube3dArray, bool, Hash3d> visited;
//     visited[cube1] = true;
//     if (visited[cube1])
//     {
//         cout << "cube is visited " << endl;
//     }
//     if (visited[cube2])
//     {
//         cout << "cube is visited " << endl;
//     }
//     else
//         cout << "NOt visited" << endl;
//     vector<RubiksCube::Move> moves = cube1.randomShuffleCube(5);
//     for (auto x1 : moves)
//         cout << cube1.getMove(x1) << " ";
//     cout << endl;

//     // DFSSolver<RubiksCube3dArray, Hash3d> solver1(cube1, 5);
//     // vector<RubiksCube::Move> solution = solver1.solve();
//     // for (auto x : solution)
//     // {
//     //     cout << cube1.getMove(x) << " ";
//     // }

//     return 0;
// }

#include <opencv2/opencv.hpp>
#include <iostream>


using namespace cv;
using namespace std;


int main() {
    // Open the default camera (usually index 0)
    VideoCapture cap(0);
    if (!cap.isOpened()) {
        cerr << "Error: Could not open camera.\n";
        return -1;
    }


    Mat frame;


    while (true) {
        cap >> frame; // Capture the next frame


        if (frame.empty()) break; // Exit if frame not read correctly


        imshow("Webcam Feed", frame); // Show the frame in a window


        if (waitKey(30) == 27) break; // Exit on ESC key
    }


    cap.release();           // Release the camera resource
    destroyAllWindows();     // Close any OpenCV windows


    return 0;
}
