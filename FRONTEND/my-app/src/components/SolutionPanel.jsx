import styles from "./SolutionPanel.module.css";

// PROPS:
// solutionMoves — ["R","U","R'","F2"...]
// currentStep   — number
// isPlaying     — boolean
// onNext, onPrev, onPlay, onPause
export default function SolutionPanel({
  solutionMoves,
  currentStep,
  isPlaying,
  onNext,
  onPrev,
  onPlay,
  onPause,
}) {
  if (solutionMoves.length === 0) {
    return (
      <div className={styles.empty}>
        No solution yet. Scramble the cube then click Solve.
      </div>
    );
  }

  return (
    <div className={styles.panel}>
      {/* Step counter */}
      <div className={styles.stepCounter}>
        Step {currentStep} / {solutionMoves.length}
      </div>

      {/* Move list */}
      <div className={styles.moveList}>
        {solutionMoves.map((move, i) => (
          <span
            key={i}
            className={`${styles.move} ${
              i === currentStep ? styles.currentMove : ""
            }`}
          >
            {move}
          </span>
        ))}
      </div>

      {/* Controls */}
      <div className={styles.controls}>
        <button onClick={onPrev} disabled={currentStep === 0}>
          ← Prev
        </button>

        {isPlaying ? (
          <button onClick={onPause}>⏸ Pause</button>
        ) : (
          <button
            onClick={onPlay}
            disabled={currentStep >= solutionMoves.length}
          >
            ▶ Play
          </button>
        )}

        <button onClick={onNext} disabled={currentStep >= solutionMoves.length}>
          Next →
        </button>
      </div>
    </div>
  );
}
