import styles from "./Cube3D.module.css";
import { COLOR_HEX, getIndex } from "../Core/CubeState.js";

export default function Cube3D({ cube }) {
  const SIZE = 90;
  const half = SIZE / 2;

  function renderFace(faceIndex) {
    return (
      <div
        className={styles.face}
        style={{
          width: SIZE,
          height: SIZE,
        }}
      >
        {[0, 1, 2].map(row =>
          [0, 1, 2].map(col => (
            <div
              key={`${row}-${col}`}
              className={styles.cell}
              style={{
                backgroundColor:
                  COLOR_HEX[cube[getIndex(faceIndex, row, col)]],
              }}
            />
          ))
        )}
      </div>
    );
  }

  const faceStyles = {
    front: { transform: `translateZ(${half}px)` },
    back: { transform: `rotateY(180deg) translateZ(${half}px)` },
    left: { transform: `rotateY(-90deg) translateZ(${half}px)` },
    right: { transform: `rotateY(90deg) translateZ(${half}px)` },
    top: { transform: `rotateX(90deg) translateZ(${half}px)` },
    bottom: { transform: `rotateX(-90deg) translateZ(${half}px)` },
  };

  return (
    <div
      className={styles.perspective}
      style={{
        width: SIZE,
        height: SIZE,
      }}
    >
      <div
        className={styles.cube}
        style={{
          width: SIZE,
          height: SIZE,
        }}
      >
        {[
          [2, faceStyles.front],
          [4, faceStyles.back],
          [1, faceStyles.left],
          [3, faceStyles.right],
          [0, faceStyles.top],
          [5, faceStyles.bottom],
        ].map(([faceIndex, style]) => (
          <div
            key={faceIndex}
            className={styles.faceContainer}
            style={style}
          >
            {renderFace(faceIndex)}
          </div>
        ))}
      </div>
    </div>
  );
}