// src/components/ColorPicker.jsx

import styles from "./ColorPicker.module.css";

const COLOR_CONFIG = [
  { color: "W", hex: "#ffffff", label: "U" },
  { color: "R", hex: "#cc0000", label: "R" },
  { color: "G", hex: "#009900", label: "F" },
  { color: "Y", hex: "#cccc00", label: "D" },
  { color: "O", hex: "#ff6600", label: "L" },
  { color: "B", hex: "#0000cc", label: "B" },
];

export default function ColorPicker({
  selectedColor,
  onColorSelect,
}) {
  return (
    <div className={styles.container}>
      {COLOR_CONFIG.map(({ color, hex, label }) => (
        <button
          key={color}
          className={styles.colorButton}
          onClick={() => onColorSelect(color)}
        >
          <div
            className={`${styles.circle} ${
              selectedColor === color ? styles.selected : ""
            }`}
            style={{
              backgroundColor: hex,
            }}
          />

          <span
            className={`${styles.label} ${
              selectedColor === color ? styles.activeLabel : ""
            }`}
          >
            {label}
          </span>
        </button>
      ))}
    </div>
  );
}