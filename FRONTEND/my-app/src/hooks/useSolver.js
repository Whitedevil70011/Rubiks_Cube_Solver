import { useState, useRef } from 'react';
import { applyMove } from '../Core/Moves.js';

function useSolver() {
  const [solutionMoves, setSolutionMoves] = useState([]);
  const [currentStep, setCurrentStep] = useState(0);
  const [isPlaying, setIsPlaying] = useState(false);

  const scrambledRef = useRef(null);   // snapshot of cube before solution playback
  const intervalRef = useRef(null);    // auto-play interval ID
  const cubeRef = useRef(null);        // live cube during auto-play
  const stepRef = useRef(0);           // live step during auto-play

  // ── LOAD SOLUTION ───────────────────────────────────────
  // Called after solver returns. Parses move string, stores snapshot.
  function loadSolution(cube, solutionString) {
    // solutionString = "R U R' F2 L D'"
    const moves = solutionString.trim().split(/\s+/).filter(Boolean);
    setSolutionMoves(moves);
    setCurrentStep(0);
    scrambledRef.current = [...cube]; // save the scrambled state
    setIsPlaying(false);
    if (intervalRef.current) clearInterval(intervalRef.current);
  }

  // ── NEXT STEP ──────────────────────────────────────────
  function nextStep(cube, setCube) {
    if (currentStep >= solutionMoves.length) return; // already done

    const moveName = solutionMoves[currentStep];
    const newCube = applyMove(cube, moveName);
    setCube(newCube);
    setCurrentStep(prev => prev + 1);
  }

  // ── PREV STEP ──────────────────────────────────────────
  function prevStep(setCube) {
    if (currentStep <= 0) return;

    const targetStep = currentStep - 1;

    // replay from scrambled snapshot up to targetStep
    let temp = [...scrambledRef.current];
    for (let i = 0; i < targetStep; i++) {
      temp = applyMove(temp, solutionMoves[i]);
    }
    setCube(temp);
    setCurrentStep(targetStep);
  }

  // ── STOP AUTO-PLAY ─────────────────────────────────────
  function stopAutoPlay() {
    clearInterval(intervalRef.current);
    setIsPlaying(false);
  }

  // ── START AUTO-PLAY ────────────────────────────────────
  function startAutoPlay(cube, setCube) {
    cubeRef.current = cube;
    stepRef.current = currentStep;
    setIsPlaying(true);

    intervalRef.current = setInterval(() => {
      if (stepRef.current >= solutionMoves.length) {
        stopAutoPlay();
        return;
      }
      const moveName = solutionMoves[stepRef.current];
      cubeRef.current = applyMove(cubeRef.current, moveName);
      setCube([...cubeRef.current]);
      stepRef.current++;
      setCurrentStep(stepRef.current);
    }, 600);
  }

  return {
    solutionMoves,
    currentStep,
    isPlaying,
    loadSolution,
    nextStep,
    prevStep,
    startAutoPlay,
    stopAutoPlay,
  };
}

export { useSolver };