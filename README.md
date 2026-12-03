# Mini CT Viewer (Qt 6 + C++17)

A desktop medical CT DICOM & image stack visualization workstation built in **C++17** and **Qt 6** with native **DCMTK** integration, developed for the **SurgeonsLab** engineering assessment.

![Mini CT Viewer Workstation](screenshots/demo_1.png)

### Additional Views

| Windowing & Presets | Calibrated Measurements | HUD & Navigation |
| :---: | :---: | :---: |
| ![View 2](screenshots/demo_2.png) | ![View 3](screenshots/demo_3.png) | ![View 4](screenshots/demo_4.png) |

---

## Key Features

- **Native DICOM & Multi-Format Stack Loading:** Loads sorted `.dcm` series via **DCMTK** (extracting `Modality`, `PatientID`, `StudyDescription`, and physical `PixelSpacing`) with fallback to `.png`, `.jpg`, `.tif`, and `.bmp` image stacks using natural numeric sorting (`QCollator`).
- **Hardware-Accelerated Viewport (`CTGraphicsView`):** Built on Qt `QGraphicsView` for lag-free cursor-centered zooming (`Mouse Wheel`) and smooth click-and-drag panning.
- **Multi-Modal Slice Navigation:** Scrub smoothly through CT slices using the slider, `Prev / Next` buttons, `Up / Down` arrow keys, or `Shift + Mouse Wheel`.
- **Real-Time Windowing & Clinical Presets:** Sub-millisecond 256-entry Look-Up Table (LUT) brightness/contrast adjustment plus one-click presets (**Default**, **Soft Tissue**, **Bone**, **Lung**).
- **Calibrated Surgical Measurement Tools:** Interactive **Line** and **ROI Bounding Box** tools displaying real-world physical measurements in **millimeters (`mm`)** (from DICOM tag `(0028,0030)`) alongside pixels (`px`), with **Undo Last** (`Cmd+Z` / `Ctrl+Z`) and **Clear All**.
- **Toggleable Clinical HUD Overlay:** Real-time corner overlays showing modality, patient ID, slice index, pixel spacing, zoom %, windowing values, and cursor `(X, Y)` intensity.

---

## Project Architecture

- `CMakeLists.txt` — CMake build configuration (Qt6 + optional DCMTK detection)
- `include/DicomLoader.h` & `src/DicomLoader.cpp` — DICOM tag parser & LUT windowing engine
- `include/CTGraphicsView.h` & `src/CTGraphicsView.cpp` — Custom `QGraphicsView` viewport, HUD & calibrated annotations
- `include/MainWindow.h` & `src/MainWindow.cpp` — Main workstation UI & keyboard/slot orchestration
- `src/main.cpp` — Entry point & Surgical Dark Slate QSS stylesheet

---

## Build & Run (macOS / Linux)

```bash
brew install cmake qt dcmtk
mkdir build && cd build
cmake ..
make -j$(sysctl -n hw.ncpu)
./MiniCTViewer
```

---

## Shortcuts

| Input | Action |
| :--- | :--- |
| **Mouse Wheel** | Zoom in / out at cursor |
| **Click + Drag** *(Pan Mode)* | Pan across slice |
| **Shift + Wheel** / **↑ ↓** | Scrub CT slices |
| **R** | Fit image to viewport |
| **Cmd+Z / Ctrl+Z** | Undo last annotation |
