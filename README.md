# Mini CT Viewer (`Qt 6` + `C++17`)

A desktop medical CT DICOM and image stack visualization workstation built in **C++17** and **Qt 6** with native **DCMTK** integration, developed for the **SurgeonsLab** engineering assessment.

---

## Overview

**Mini CT Viewer** loads, navigates, windows, and measures 2D medical CT cross-sections with clinical precision. The architecture separates DICOM parsing and pixel-level windowing from the Qt GUI layer so slice navigation and contrast adjustments remain fast and modular.

---

## Key Features

### 1. DICOM & Multi-Format Image Stack Loading
- **Directory Ingestion:** Loads folders of 2D CT slices via a native OS directory picker (`QFileDialog`).
- **Native DICOM Parsing (`DCMTK`):** Extracts clinical metadata tags directly from `.dcm` files, including `Modality`, `PatientID`, `StudyDescription`, and physical `PixelSpacing`.
- **Standard Image Fallback:** Supports `.png`, `.jpg`, `.jpeg`, `.tif`, `.tiff`, and `.bmp` stacks and converts them cleanly into 8-bit grayscale.
- **Natural Numeric Ordering:** Uses `QCollator` with numeric sorting enabled so multi-slice series order properly from first slice to last (e.g., `slice_2.dcm` before `slice_10.dcm`).

### 2. Interactive Image Viewport (`CTGraphicsView`)
- **Smooth Rendering:** Built on Qt's `QGraphicsView` and `QGraphicsScene` framework with anti-aliased pixmap transforms.
- **Cursor-Centered Zooming:** Zooms smoothly in and out via the mouse wheel anchored directly at the cursor position.
- **Click-and-Drag Panning:** Navigate freely across zoomed CT slices with zero lag.
- **One-Key Reset:** Press `R` or click **Fit View** to restore the slice to the viewport boundaries.

### 3. Multi-Modal Slice Navigation
- Scrub through CT volumes using the bottom horizontal slider, **Prev / Next** buttons, **Up / Down** arrow keys, or **Shift + Mouse Wheel**.
- Displays the live `Current / Total` slice index in both the navigation bar and the viewport HUD.

### 4. Real-Time Windowing & Clinical Presets
- **256-Entry LUT Processing:** Preserves the raw grayscale slice in memory and applies non-destructive brightness and contrast adjustments through a precomputed Look-Up Table (LUT) for instant slider feedback.
- **One-Click Anatomical Presets** *(with active green/teal selection highlights)*:
  - **Default:** Balanced full-range intensity view.
  - **Soft Tissue:** Tuned for organs, brain parenchyma, and muscle contrast.
  - **Bone:** High-contrast windowing for cortical bone, skull, and spine structures.
  - **Lung:** Low-density windowing for lung parenchyma, airways, and blood vessels.

### 5. Calibrated Measurement & Annotation Tools
- **Linear Distance Tool:** Click and drag between two anatomical landmarks to measure point-to-point distance.
- **ROI Bounding Box Tool:** Drag a rectangle around a region of interest to measure width and height simultaneously.
- **Physical Calibration (`mm` + `px`):** Automatically computes real-world distances in **millimeters (`mm`)** alongside **pixels (`px`)** whenever DICOM `PixelSpacing` metadata is present.
- **Annotation Controls:** Includes **Undo Last** (`Cmd+Z` / `Ctrl+Z`) and **Clear All**.

### 6. Clinical HUD Overlay
- Renders fixed telemetry in the four corners of the viewport (toggleable via **HUD Overlay**):
  - **Top-Left:** Modality, Patient ID, and current slice number.
  - **Top-Right:** Image matrix resolution, pixel spacing (`mm`), and current zoom percentage.
  - **Bottom-Left:** Active brightness and contrast values.
  - **Bottom-Right:** Live cursor pixel coordinates `(X, Y)` and underlying pixel intensity value.

---

## Keyboard & Mouse Controls

| Input | Action |
| :--- | :--- |
| **Mouse Wheel** | Zoom in or out centered at the cursor |
| **Click + Drag** *(Pan Mode)* | Pan across the CT slice |
| **Shift + Mouse Wheel** | Scroll rapidly through CT slices |
| **Up / Down Arrow Keys** | Step backward or forward one slice |
| **R** | Reset zoom and fit slice to the viewport |
| **Cmd + Z** / **Ctrl + Z** | Undo the last measurement annotation |

---

## Project Structure

```text
MiniCTViewer/
├── CMakeLists.txt              # CMake build config (Qt 6 + automatic DCMTK detection)
├── README.md                   # Project documentation
├── screenshots/                # Application UI & feature screenshots
├── dicom_dir/                  # Sample CT DICOM slice series
├── include/
│   ├── DicomLoader.h           # CTSliceData struct, DICOM tag reader & LUT windowing API
│   ├── CTGraphicsView.h        # Custom QGraphicsView viewport, HUD & measurement tools
│   └── MainWindow.h            # Main workstation layout, presets & keyboard shortcuts
└── src/
    ├── DicomLoader.cpp         # DCMTK header extraction, pixel buffer copy & LUT math
    ├── CTGraphicsView.cpp      # Scene coordinate mapping, HUD rendering & annotations
    ├── MainWindow.cpp          # Signal/slot wiring, preset states & UI controls
    └── main.cpp                # QApplication setup & Surgical Dark Slate QSS theme