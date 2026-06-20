import './App.css';
import { useCube }   from './hooks/useCube.js';
import { useSolver } from './hooks/useSolver.js';
import ColorPicker    from './components/ColorPicker.jsx';
import StickerGrid    from './components/StickerGrid.jsx';
import Cube3D         from './components/Cube3D.jsx';
import MoveControls   from './components/MoveControls.jsx';
import SolveControls  from './components/SolveControls.jsx';
import SolutionPanel  from './components/SolutionPanel.jsx';

// Color hex for count badges
const BADGE_COLORS = [
  { letter: 'U', color: 'W', hex: '#ffffff' },
  { letter: 'R', color: 'R', hex: '#cc0000' },
  { letter: 'F', color: 'G', hex: '#009900' },
  { letter: 'D', color: 'Y', hex: '#cccc00' },
  { letter: 'L', color: 'O', hex: '#ff6600' },
  { letter: 'B', color: 'B', hex: '#0000cc' },
];

export default function App() {
  const cubeHook   = useCube();
  const solverHook = useSolver();

  // Solve button: calls backend, then loads solution into solver
  async function handleSolveClick() {
    const solution = await cubeHook.handleSolve();
    if (solution) {
      solverHook.loadSolution(cubeHook.cube, solution);
    }
  }

  // Next/Prev/Play need both hooks — wired here
  const handleNext  = () => solverHook.nextStep(cubeHook.cube, cubeHook.setCube);
  const handlePrev  = () => solverHook.prevStep(cubeHook.setCube);
  const handlePlay  = () => solverHook.startAutoPlay(cubeHook.cube, cubeHook.setCube);
  const handlePause = () => solverHook.stopAutoPlay();

  // Count colors for badges
  function getColorCount(colorLetter) {
    return cubeHook.cube.filter(c => c === colorLetter).length;
  }

  // Status text for header
  const statusText = cubeHook.status === 'solving' ? 'Solving…'
    : cubeHook.status === 'error' ? 'Error'
    : 'Ready';

  return (
    <div className="app">

      {/* ─── HEADER ──────────────────────────────────── */}
      <header className="header">
        <div className="header-left">
          <div className="subtitle">3×3 Cube Solver</div>
          <h1 className="title">Rubik's Cube Studio</h1>
        </div>
        <div className={`header-status ${cubeHook.status}`}>
          <span className="dot" />
          {statusText}
        </div>
      </header>

      {/* ─── MAIN 3-COLUMN GRID ──────────────────────── */}
      <div className="main-grid">

        {/* ─── LEFT: LIVE PREVIEW ──────────────────── */}
        <div className="card preview-card">
          <div className="card-label">Live Preview</div>
          <div className="card-title">Interactive cube</div>
          <div className="preview-body">
            <Cube3D cube={cubeHook.cube} />
          </div>
          <div className="preview-footer">
            <span>
              {cubeHook.cube.every((c, i) => c === cubeHook.cube[Math.floor(i / 9) * 9 + 4])
                ? '✅ Solved state' : '🔀 Scrambled'}
            </span>
            <span>{solverHook.solutionMoves.length} moves</span>
          </div>
        </div>

        {/* ─── MIDDLE: STICKER EDITOR ──────────────── */}
        <div className="card sticker-card">
          <div className="card-label">Sticker Editor</div>
          <div className="card-title">Paint the cube</div>

          <ColorPicker
            selectedColor={cubeHook.selectedColor}
            onColorSelect={cubeHook.setSelectedColor}
          />

          <StickerGrid
            cube={cubeHook.cube}
            onStickerClick={cubeHook.handleStickerClick}
          />

          {/* Color counts */}
          <div className="color-counts">
            {BADGE_COLORS.map(({ letter, color, hex }) => (
              <div key={color} className="color-count-badge">
                <div
                  className="color-count-dot"
                  style={{ backgroundColor: hex }}
                />
                {letter} {getColorCount(color)}
              </div>
            ))}
          </div>
        </div>

        {/* ─── RIGHT: CONTROLS ─────────────────────── */}
        <div className="card controls-card">
          <div>
            <div className="card-label">Solve Flow</div>
            <div className="card-title">Controls</div>
          </div>

          <SolveControls
            onSolve={handleSolveClick}
            onScramble={cubeHook.handleScramble}
            onReset={cubeHook.handleReset}
            onValidate={cubeHook.handleValidate}
            status={cubeHook.status}
            message={cubeHook.message}
          />

          <MoveControls onMove={cubeHook.handleMove} />

          <SolutionPanel
            solutionMoves={solverHook.solutionMoves}
            currentStep={solverHook.currentStep}
            isPlaying={solverHook.isPlaying}
            onNext={handleNext}
            onPrev={handlePrev}
            onPlay={handlePlay}
            onPause={handlePause}
          />
        </div>

      </div>
    </div>
  );
}