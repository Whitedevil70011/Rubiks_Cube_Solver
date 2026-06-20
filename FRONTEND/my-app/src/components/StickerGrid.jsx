// src/components/StickerGrid.jsx

import styles from "./StickerGrid.module.css";
import { COLOR_HEX, getIndex } from "../Core/CubeState.js";

const FACE_LABELS = ["U", "L", "F", "R", "B", "D"];

// Size of one sticker
const CELL = 50;

// ───────────── FACE COMPONENT ─────────────
function Face({ faceIndex, cube, onStickerClick }) {
  return (
    <div className={styles.faceWrapper}>
      {/* Face label */}
      <div className={styles.label}>
        {FACE_LABELS[faceIndex]}
      </div>

      {/* 3×3 face */}
      <div className={styles.face}>
        {[0, 1, 2].flatMap((row) =>
          [0, 1, 2].map((col) => {
            const idx = getIndex(faceIndex, row, col);
            const color = cube[idx];

            return (
              <div
                key={`${faceIndex}-${row}-${col}`}
                className={`${styles.sticker} ${
                  color === "W"
                    ? styles.blackText
                    : styles.whiteText
                }`}
                style={{
                  backgroundColor: COLOR_HEX[color],
                  width: CELL,
                  height: CELL,
                }}
                onClick={() =>
                  onStickerClick?.(faceIndex, row, col)
                }
              >
                {FACE_LABELS[faceIndex]}
              </div>
            );
          })
        )}
      </div>
    </div>
  );
}

// ───────────── EMPTY SPACE ─────────────
function Gap() {
  return <div className={styles.empty}></div>;
}

// ───────────── MAIN COMPONENT ─────────────
export default function StickerGrid({
  cube,
  onStickerClick,
}) {
  return (
    <div className={styles.container}>

      {/* Row 1 */}
      <Gap />

      <Face
        faceIndex={0}
        cube={cube}
        onStickerClick={onStickerClick}
      />

      <Gap />
      <Gap />

      {/* Row 2 */}
      <Face
        faceIndex={1}
        cube={cube}
        onStickerClick={onStickerClick}
      />

      <Face
        faceIndex={2}
        cube={cube}
        onStickerClick={onStickerClick}
      />

      <Face
        faceIndex={3}
        cube={cube}
        onStickerClick={onStickerClick}
      />

      <Face
        faceIndex={4}
        cube={cube}
        onStickerClick={onStickerClick}
      />

      {/* Row 3 */}
      <Gap />

      <Face
        faceIndex={5}
        cube={cube}
        onStickerClick={onStickerClick}
      />

      <Gap />
      <Gap />

    </div>
  );
}