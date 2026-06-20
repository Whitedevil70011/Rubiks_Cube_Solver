import styles from "./SolveControls.module.css";

// PROPS: onSolve, onScramble, onReset, onValidate, status, message
export default function SolveControls({
  onSolve,
  onScramble,
  onReset,
  onValidate,
  status,
  message,
}) {
  const solving = status === "solving";

  return (
    <div>
      <div className={styles.container}>
        <button onClick={onSolve} disabled={solving}>
          {solving ? "Solving..." : "⚡ Solve"}
        </button>

        <button onClick={onScramble} disabled={solving}>
          🔀 Scramble
        </button>

        <button onClick={onValidate} disabled={solving}>
          ✓ Validate
        </button>

        <button onClick={onReset}>
          ↺ Reset
        </button>
      </div>

      {message && (
        <div
          className={`${styles.message} ${
            message.startsWith("✅") ? styles.success : styles.error
          }`}
        >
          {message}
        </div>
      )}
    </div>
  );
}