// src/components/MoveControls.jsx

import styles from "./MoveControls.module.css";

const MOVE_GROUPS = [
  { label: "U", moves: ["U", "U'", "U2"] },
  { label: "D", moves: ["D", "D'", "D2"] },
  { label: "L", moves: ["L", "L'", "L2"] },
  { label: "R", moves: ["R", "R'", "R2"] },
  { label: "F", moves: ["F", "F'", "F2"] },
  { label: "B", moves: ["B", "B'", "B2"] },
];

export default function MoveControls({ onMove }) {
  return (
    <div className={styles.container}>
      <div className={styles.heading}>Manual Moves</div>
      <div className={styles.grid}>
        {MOVE_GROUPS.map(({ label, moves }) => (
          <div key={label} className={styles.group}>
            {moves.map((m) => (
              <button
                key={m}
                className={styles.moveBtn}
                onClick={() => onMove(m)}
                title={m}
              >
                {m}
              </button>
            ))}
          </div>
        ))}
      </div>
    </div>
  );
}
