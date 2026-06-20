// ─── FACE NUMBERS ───────────────────────────────────────
// These numbers match your C++ Face enum exactly
// UP=0, LEFT=1, FRONT=2, RIGHT=3, BACK=4, DOWN=5
export const FACES = {
  UP: 0,
  LEFT: 1,
  FRONT: 2,
  RIGHT: 3,
  BACK: 4,
  DOWN: 5,
};

// ─── COLOR LETTERS ──────────────────────────────────────
// These match your C++ getColorLetter() exactly
export const COLORS = ["W", "O", "G", "R", "B", "Y"];
// index 0=W(UP), 1=O(LEFT), 2=G(FRONT), 3=R(RIGHT), 4=B(BACK), 5=Y(DOWN)

// ─── COLOR → CSS HEX ────────────────────────────────────
export const COLOR_HEX = {
  W: "#ffffff", // white
  R: "#cc0000", // red
  G: "#009900", // green
  B: "#0000cc", // blue
  O: "#ff6600", // orange
  Y: "#cccc00", // yellow
};

// ─── THE ONLY FORMULA YOU EVER USE ──────────────────────
// Same as your C++: (face * 9) + (row * 3) + col
export function getIndex(face, row, col) {
  return face * 9 + row * 3 + col;
}

// ─── CREATE SOLVED CUBE ─────────────────────────────────
// Returns a new 54-element array in solved state
// face 0 (UP)    → 9 'W' chars  at index 0-8
// face 1 (LEFT)  → 9 'R' chars  at index 9-17
// face 2 (FRONT) → 9 'G' chars  at index 18-26
// face 3 (RIGHT) → 9 'B' chars  at index 27-35
// face 4 (BACK)  → 9 'O' chars  at index 36-44
// face 5 (DOWN)  → 9 'Y' chars  at index 45-53
export function createSolvedCube() {
  const cube = new Array(54);
  for (let face = 0; face < 6; face++) {
    for (let i = 0; i < 9; i++) {
      cube[face * 9 + i] = COLORS[face];
    }
  }
  return cube;
  // result: ['W','W','W','W','W','W','W','W','W',
  //          'R','R','R','R','R','R','R','R','R',
  //          'G','G','G','G','G','G','G','G','G',
  //          'B','B','B','B','B','B','B','B','B',
  //          'O','O','O','O','O','O','O','O','O',
  //          'Y','Y','Y','Y','Y','Y','Y','Y','Y']
}

// ─── CUBE → STRING (for sending to C++ backend) ─────────
export function getFacelets(cube) {
  return cube.join("");
  // "WWWWWWWWWRRRRRRRRRGGGGGGGGGHBBBBBBBBOOOOOOOOOYYYYYYYY"
}

// ─── STRING → CUBE (if backend sends state back) ────────
export function cubeFromString(str) {
  return str.split("");
}

// ─── ALL 18 MOVE NAMES ──────────────────────────────────
export const ALL_MOVES = [
  "U",
  "U'",
  "U2",
  "L",
  "L'",
  "L2",
  "F",
  "F'",
  "F2",
  "R",
  "R'",
  "R2",
  "D",
  "D'",
  "D2",
  "B",
  "B'",
  "B2",
];
