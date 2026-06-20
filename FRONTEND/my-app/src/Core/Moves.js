// Moves.js — all 18 Rubik's cube moves
// Matches the C++ RubiksCube3dArray move logic exactly

// ─── HELPER 1: ROTATE A FACE CLOCKWISE ──────────────────
// Takes cube array + face number
// Returns NEW array with that face's 9 stickers rotated clockwise
// 
// Face sticker positions:
//   0 1 2
//   3 4 5    clockwise rotation:  6→0, 3→1, 0→2
//   6 7 8                         7→3, 4→4, 1→5
//                                 8→6, 5→7, 2→8
function rotateFaceClockwise(cube, faceIndex) {
  const newCube = [...cube];          // copy — never mutate original
  const b = faceIndex * 9;           // base index for this face

  newCube[b + 0] = cube[b + 6];
  newCube[b + 1] = cube[b + 3];
  newCube[b + 2] = cube[b + 0];
  newCube[b + 3] = cube[b + 7];
  newCube[b + 4] = cube[b + 4];      // center never moves
  newCube[b + 5] = cube[b + 1];
  newCube[b + 6] = cube[b + 8];
  newCube[b + 7] = cube[b + 5];
  newCube[b + 8] = cube[b + 2];

  return newCube;
}

// ─── HELPER 2: CYCLE 4 GROUPS OF 3 INDICES ──────────────
// a, b, c, d are each arrays of exactly 3 indices
// Does this cycle: saved=d, d←c, c←b, b←a, a←saved
// This is exactly what your C++ temp_arr swap does
function cycleEdges(cube, a, b, c, d) {
  const newCube = [...cube];

  // save d values
  const t0 = cube[d[0]];
  const t1 = cube[d[1]];
  const t2 = cube[d[2]];

  // d ← c
  newCube[d[0]] = cube[c[0]];
  newCube[d[1]] = cube[c[1]];
  newCube[d[2]] = cube[c[2]];

  // c ← b
  newCube[c[0]] = cube[b[0]];
  newCube[c[1]] = cube[b[1]];
  newCube[c[2]] = cube[b[2]];

  // b ← a
  newCube[b[0]] = cube[a[0]];
  newCube[b[1]] = cube[a[1]];
  newCube[b[2]] = cube[a[2]];

  // a ← saved d
  newCube[a[0]] = t0;
  newCube[a[1]] = t1;
  newCube[a[2]] = t2;

  return newCube;
}

// ─── U MOVE ─────────────────────────────────────────────
// Rotates UP face (index 0) clockwise
// Cycles top row of LEFT(1), FRONT(2), RIGHT(3), BACK(4)
// Matches your C++ RubiksCube1dArray::u() exactly
function moveU(cube) {
  let c = rotateFaceClockwise(cube, 0);
  return cycleEdges(c,
    [38, 37, 36],   // BACK  row0 reversed  (face4*9+0,1,2 = 36,37,38 reversed)
    [11, 10,  9],   // LEFT  row0 reversed  (face1*9+0,1,2 = 9,10,11 reversed)
    [20, 19, 18],   // FRONT row0 reversed  (face2*9+0,1,2 = 18,19,20 reversed)
    [29, 28, 27],   // RIGHT row0 reversed  (face3*9+0,1,2 = 27,28,29 reversed)
  );
}

// ─── L MOVE ─────────────────────────────────────────────
// Rotates LEFT face (index 1) clockwise
// Cycles left column of UP(0), FRONT(2), DOWN(5), BACK(4)
function moveL(cube) {
  let c = rotateFaceClockwise(cube, 1);
  return cycleEdges(c,
    [ 0,  3,  6],   // UP    col0  (face0: row0col0, row1col0, row2col0)
    [18, 21, 24],   // FRONT col0  (face2: row0col0, row1col0, row2col0)
    [45, 48, 51],   // DOWN  col0  (face5: row0col0, row1col0, row2col0)
    [44, 41, 38],   // BACK  col2 reversed (face4: row2col2, row1col2, row0col2)
  );
}

// ─── F MOVE ─────────────────────────────────────────────
// Rotates FRONT face (index 2) clockwise
// Cycles bottom row of UP(0), right col of RIGHT(3),
//         top row reversed of DOWN(5), right col reversed of LEFT(1)
function moveF(cube) {
  let c = rotateFaceClockwise(cube, 2);
  return cycleEdges(c,
    [ 6,  7,  8],   // UP    row2        (face0: row2col0,col1,col2)
    [27, 30, 33],   // RIGHT col0        (face3: row0col0,row1col0,row2col0)
    [47, 46, 45],   // DOWN  row0 reversed (face5: row0col2,col1,col0)
    [17, 14, 11],   // LEFT  col2 reversed (face1: row2col2,row1col2,row0col2)
  );
}

// ─── R MOVE ─────────────────────────────────────────────
// Rotates RIGHT face (index 3) clockwise
// Cycles right col of UP(0), left col of BACK(4),
//         right col reversed of DOWN(5), right col of FRONT(2)
function moveR(cube) {
  let c = rotateFaceClockwise(cube, 3);
  return cycleEdges(c,
    [ 2,  5,  8],   // UP    col2        (face0: row0col2,row1col2,row2col2)
    [36, 39, 42],   // BACK  col0        (face4: row0col0,row1col0,row2col0)
    [53, 50, 47],   // DOWN  col2 reversed (face5: row2col2,row1col2,row0col2)
    [20, 23, 26],   // FRONT col2        (face2: row0col2,row1col2,row2col2)
  );
}

// ─── D MOVE ─────────────────────────────────────────────
// Rotates DOWN face (index 5) clockwise
// Cycles bottom row of FRONT(2), RIGHT(3), BACK(4), LEFT(1)
function moveD(cube) {
  let c = rotateFaceClockwise(cube, 5);
  return cycleEdges(c,
    [24, 25, 26],   // FRONT row2  (face2: row2col0,col1,col2)
    [33, 34, 35],   // RIGHT row2  (face3: row2col0,col1,col2)
    [42, 43, 44],   // BACK  row2  (face4: row2col0,col1,col2)
    [15, 16, 17],   // LEFT  row2  (face1: row2col0,col1,col2)
  );
}

// ─── B MOVE ─────────────────────────────────────────────
// Rotates BACK face (index 4) clockwise
// Cycles top row reversed of UP(0), left col of LEFT(1),
//         bottom row of DOWN(5), right col reversed of RIGHT(3)
function moveB(cube) {
  let c = rotateFaceClockwise(cube, 4);
  return cycleEdges(c,
    [ 2,  1,  0],   // UP    row0 reversed (face0: row0col2,col1,col0)
    [ 9, 12, 15],   // LEFT  col0         (face1: row0col0,row1col0,row2col0)
    [51, 52, 53],   // DOWN  row2         (face5: row2col0,col1,col2)
    [35, 32, 29],   // RIGHT col2 reversed (face3: row2col2,row1col2,row0col2)
  );
}

// ─── PRIME MOVES (anticlockwise = clockwise × 3) ────────
const moveUprime = cube => moveU(moveU(moveU(cube)));
const moveLprime = cube => moveL(moveL(moveL(cube)));
const moveFprime = cube => moveF(moveF(moveF(cube)));
const moveRprime = cube => moveR(moveR(moveR(cube)));
const moveDprime = cube => moveD(moveD(moveD(cube)));
const moveBprime = cube => moveB(moveB(moveB(cube)));

// ─── DOUBLE MOVES (180 degrees = clockwise × 2) ─────────
const moveU2 = cube => moveU(moveU(cube));
const moveL2 = cube => moveL(moveL(cube));
const moveF2 = cube => moveF(moveF(cube));
const moveR2 = cube => moveR(moveR(cube));
const moveD2 = cube => moveD(moveD(cube));
const moveB2 = cube => moveB(moveB(cube));

// ─── MAIN EXPORT: applyMove ──────────────────────────────
// This is the ONLY function components and hooks call
// Takes current cube array + move name string
// Returns NEW cube array — never modifies input
export function applyMove(cube, moveName) {
  switch (moveName) {
    case 'U':  return moveU(cube);
    case "U'": return moveUprime(cube);
    case 'U2': return moveU2(cube);
    case 'L':  return moveL(cube);
    case "L'": return moveLprime(cube);
    case 'L2': return moveL2(cube);
    case 'F':  return moveF(cube);
    case "F'": return moveFprime(cube);
    case 'F2': return moveF2(cube);
    case 'R':  return moveR(cube);
    case "R'": return moveRprime(cube);
    case 'R2': return moveR2(cube);
    case 'D':  return moveD(cube);
    case "D'": return moveDprime(cube);
    case 'D2': return moveD2(cube);
    case 'B':  return moveB(cube);
    case "B'": return moveBprime(cube);
    case 'B2': return moveB2(cube);
    default:   return cube;
  }
}
