
#ifndef RUBIKS_CUBE_SOLVER_IDDFSSOLVER_H
#define RUBIKS_CUBE_SOLVER_IDDFSSOLVER_H

#include <bits/stdc++.h>
#include "../Model/RubiksCube.h"
#include "DFSSolver.cpp"

template<typename T, typename H>

class IDDFSSolver {
    private:
        std::vector<RubiksCube::Move> moves;
        int max_search_depth;
    
    public:
        T rubiksCube;
        
        IDDFSSolver(T cube, int max_depth) : rubiksCube(cube), max_search_depth(max_depth) {}

        std::vector<RubiksCube::Move> solve() {
            for(int depth = 0; depth <= max_search_depth; depth++) {
                std::vector<RubiksCube::Move> result = DFSSolver<T, H>(rubiksCube, depth).solve();
                if(result.size() > 0) {
                    return result;
                }
            }
            return std::vector<RubiksCube::Move>();
        }
};

#endif //RUBIKS_CUBE_SOLVER_IDDFSSOLVER_H

