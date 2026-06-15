#include <bits/stdc++.h>
#include "../Model/RubiksCube.h"

#ifndef RUBIKS_CUBE_SOLVER_DFSSOLVER_H
#define RUBIKS_CUBE_SOLVER_DFSSOLVER_H

// Typename T: RubiksCube Representation used (3d, 1d, Bitboard)
// Typename H: Corresponding Hash function

template <typename T, typename H>

/// we remove the visited set and we will use the max search depth 
// to limit the search space, this is because we are not interested in
//  finding the optimal solution but rather a solution that is good enough 
//  and can be found in a reasonable time frame, also we will use the invert
 
//  function to undo the moves instead of keeping track of the visited states, 
//  this will save us a lot of memory and also it will allow us to explore more
//   states in the same amount of time, however this approach may lead to cycles
//    and it may not find a solution if the max search depth is too low, but we 
//    can always increase the max search depth if we want to find a solution.
/// tehre is acevate if we use visited array  it marks and slowest time cant find the solution so rempve

class DFSSolver
{
private:
    vector<RubiksCube::Move> moves;

    int max_search_depth;
    bool dfs(int d)
    {
        if (rubikcube.isSolved())
            return true;
        if (d > max_search_depth)
            return false;
        for (int i = 0; i < 18; i++)
        {
            rubikcube.move(static_cast<RubiksCube::Move>(i));
            moves.push_back(static_cast<RubiksCube::Move>(i));
            if (dfs(d + 1))
            {
                // Moves.push_back(static_cast<RubiksCube::Move>(i));
                return true;
            }
            moves.pop_back();
            rubikcube.invert(static_cast<RubiksCube::Move>(i));
        }
        return false;
    }

    
    public:
        T rubikcube;
        DFSSolver(T cube, int max_depth) : rubikcube(cube), max_search_depth(max_depth) {}

        vector<RubiksCube::Move> solve()
        {
            if (dfs(0))
                return moves;
            else
                return {};
        }
};

#endif // RUBIKS_CUBE_SOLVER_DFSSOLVER_H