#include <bits/stdc++.h>
#include "../Model/RubiksCube.h"

#ifndef RUBIKS_CUBE_SOLVER_BFSSOLVER_H
#define RUBIKS_CUBE_SOLVER_BFSSOLVER_H

template <typename T, typename H>
class BFSSolver
{
private:
    std::vector<RubiksCube::Move> moves;

    std::unordered_map<T, bool, H> visited;
    std::unordered_map<T, RubiksCube::Move, H> move_done;

    // Performs BFS and returns a solved cube state
    T bfs()
    {
        std::queue<T> q;

        q.push(rubiksCube);
        visited[rubiksCube] = true;

        while (!q.empty())
        {
            T node = q.front();
            q.pop();

            if (node.isSolved())
            {
                return node;
            }

            for (int i = 0; i < 18; i++)
            {
                auto currMove = RubiksCube::Move(i);

                node.move(currMove);

                if (!visited[node])
                {
                    visited[node] = true;
                    move_done[node] = currMove;
                    q.push(node);
                }

                node.invert(currMove);
            }
        }

        return rubiksCube;
    }

public:
    T rubiksCube;

    BFSSolver(T _rubiksCube)
    {
        rubiksCube = _rubiksCube;
    }

    // Returns the sequence of moves that solves the cube
    std::vector<RubiksCube::Move> solve()
    {
        moves.clear();

        T solvedCube = bfs();

        assert(solvedCube.isSolved());

        T currCube = solvedCube;

        while (!(currCube == rubiksCube))
        {
            RubiksCube::Move currMove = move_done[currCube];

            moves.push_back(currMove);

            // Go back to parent state
            currCube.invert(currMove);
        }

        rubiksCube = solvedCube;

        std::reverse(moves.begin(), moves.end());

        return moves;
    }
};

#endif // RUBIKS_CUBE_SOLVER_BFSSOLVER_H