import { useState } from "react";
import { applyMove } from "../Core/Moves.js";
import { isSolved, hasValidStickers } from "../Core/Validator.js";

import {
  createSolvedCube,
  getFacelets,
  ALL_MOVES,
  getIndex,
} from "../Core/CubeState.js";

// ─── BACKEND URL ────────────────────────────────────────
const SOLVER_URL = "http://localhost:8080/solve";

// ─── solveCube: sends facelets to C++ HTTP server ───────
async function solveCube(facelets) {
  const res = await fetch(SOLVER_URL, {
    method: "POST",
    headers: { "Content-Type": "text/plain" },
    body: facelets,
  });
  if (!res.ok) {
    const errText = await res.text();
    throw new Error(errText || "Solver returned an error");
  }
  const data = await res.json();
  return data.solution; // e.g. "R U R' F2 L D'"
}

function useCube() {
  const [cube, setCube] = useState(createSolvedCube());
  const [selectedColor, setSelectedColor] = useState("G");
  const [status, setStatus] = useState("idle");
  const [message, setMessage] = useState("");

  // ── APPLY A MOVE ───────────────────────────────────────
  function handleMove(move) {
    const newCube = applyMove(cube, move);
    setCube(newCube);
    setMessage("");
  }

  // ── HANDLE STICKER CLICK ──────────────────────────────
  // Called when user clicks a sticker in paint mode
  // Sets that sticker to selectedColor
  function handleStickerClick(face, row, col) {
    const index = getIndex(face, row, col);
    const newCube = [...cube];
    newCube[index] = selectedColor;
    setCube(newCube);
    setMessage("");
  }

  // ── SCRAMBLE ──────────────────────────────────────────
  function handleScramble() {
    let cur = createSolvedCube();
    for (let i = 0; i < 20; i++) {
      const randomMove = ALL_MOVES[Math.floor(Math.random() * 18)];
      cur = applyMove(cur, randomMove);
    }
    setCube(cur);
    setMessage("🔀 Cube scrambled!");
  }

  // ── RESET ─────────────────────────────────────────────
  function handleReset() {
    setCube(createSolvedCube());
    setStatus("idle");
    setMessage("↺ Cube reset to solved state");
  }

  // ── VALIDATE ──────────────────────────────────────────
  function handleValidate() {
    if (!hasValidStickers(cube)) {
      setMessage("❌ Invalid: must have exactly 9 of each color");
      return;
    }
    if (isSolved(cube)) {
      setMessage("✅ Cube is already solved!");
      return;
    }
    setMessage("✅ Valid cube — ready to solve");
  }

  // ── SOLVE ─────────────────────────────────────────────
  async function handleSolve() {
    // Step 1: quick local check — do we have 9 of each color?
    if (!hasValidStickers(cube)) {
      setMessage("❌ Invalid cube: must have exactly 9 of each color");
      return null;
    }

    // Step 2: set loading state so button shows spinner
    setStatus("solving");
    setMessage("");

    try {
      // Step 3: convert cube to 54-char string and send to C++
      const facelets = getFacelets(cube);
      const solution = await solveCube(facelets);
      // solution = "R U R' F2 L D'"

      setStatus("idle");
      setMessage("✅ Solution found!");
      return solution; // App.jsx passes this to useSolver
    } catch (err) {
      setStatus("error");
      setMessage("❌ Could not reach solver. Is the C++ server running?");
      return null;
    }
  }

  return {
    cube,             // the 54-array — READ ONLY by components
    setCube,          // exposed so useSolver can update cube during playback
    selectedColor,
    setSelectedColor,
    status,
    message,
    handleMove,
    handleStickerClick,
    handleReset,
    handleScramble,
    handleSolve,
    handleValidate,
  };
}

export { useCube };
