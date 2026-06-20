// ─── IS SOLVED ───────────────────────────────────────────
// Returns true only if all 9 stickers on each face match
// Uses center sticker (position 4 of each face) as reference
// Centers never move on a 3x3 cube
export function isSolved(cube) {
  for (let face = 0; face < 6; face++) {
    const centerIndex = face * 9 + 4;     // center of this face
    const centerColor = cube[centerIndex];
    for (let pos = 0; pos < 9; pos++) {
      if (cube[face * 9 + pos] !== centerColor) {
        return false;
      }
    }
  }
  return true;
}

// ─── HAS VALID STICKERS ──────────────────────────────────
// Returns true if exactly 9 of each color exist
// Call this BEFORE sending to backend to catch obvious errors
export function hasValidStickers(cube) {
  const counts = { W: 0, R: 0, G: 0, B: 0, O: 0, Y: 0 };
  for (let i = 0; i < 54; i++) {
    if (counts[cube[i]] === undefined) return false; // unknown color
    counts[cube[i]]++;
  }
  for (const color of Object.keys(counts)) {
    if (counts[color] !== 9) return false;
  }
  return true;
}