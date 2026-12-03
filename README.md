# Mini CT Viewer (Qt 6 + C++17)

A desktop medical CT DICOM and image stack visualization workstation built in C++17 and Qt 6 with native DCMTK integration, developed for the SurgeonsLab engineering assessment.

## Overview

Mini CT Viewer is designed to load, navigate, window, and measure 2D medical CT cross-sections with clinical accuracy. The codebase separates DICOM file parsing and pixel processing from the Qt user interface so that image operations remain fast and modular.

## Key Features

### 1. DICOM and Image Stack Loading
- Loads folders containing 2D CT slices via a native directory picker.
- Parses medical DICOM (.dcm) files using DCMTK to extract Modality, Patient ID, Study Description, and physical Pixel Spacing metadata.
- Supports standard image formats (.png, .jpg, .jpeg, .tif, .tiff, .bmp) as a fallback and converts them to 8-bit grayscale.
- Uses natural numeric sorting (QCollator) so multi-slice series order properly from first slice to last.

### 2. Interactive Image Viewport
- Built on Qt's QGraphicsView and QGraphicsScene framework for smooth rendering.
- Supports mouse-wheel zooming centered at the cursor position.
- Supports click-and-drag panning across zoomed CT slices.
- Includes a one-key Fit View reset (R) to restore the slice to the viewport boundaries.

### 3. Slice Navigation
- Navigate through CT volumes using the horizontal slider, Previous and Next buttons, Up and Down arrow keys, or Shift plus Mouse Wheel.
- Displays the current slice index alongside the total slice count.

### 4. Real-Time Windowing and Clinical Presets
- Preserves the original grayscale image in memory and applies non-destructive brightness and contrast adjustments through a 256-entry Look-Up Table (LUT) for fast, lag-free slider updates.
- Provides one-click anatomical window presets with active visual highlights:
  - Default: Balanced full-range intensity view.
  - Soft Tissue: Tuned for organs, brain tissue, and muscle contrast.
  - Bone: High-contrast view for cortical bone, skull, and spine structures.
  - Lung: Low-density windowing for lung tissue, airways, and blood vessels.

### 5. Calibrated Measurement and Annotation Tools
- Linear Distance Tool: Click and drag between two points to measure anatomical distances.
- ROI Bounding Box Tool: Drag a rectangle around a region of interest to measure width and height.
- Calibrated Units: Automatically calculates real-world distances in millimeters (mm) alongside pixels (px) whenever DICOM Pixel Spacing metadata is available.
- Supports Undo Last (Cmd+Z or Ctrl+Z) and Clear All to manage annotations cleanly.

### 6. Clinical HUD Overlay
- Displays fixed telemetry in the corners of the viewport (toggleable via the HUD Overlay button):
  - Top-Left: Modality, Patient ID, and current slice number.
  - Top-Right: Image resolution, pixel spacing in millimeters, and current zoom percentage.
  - Bottom-Left: Active brightness and contrast values.
  - Bottom-Right: Live cursor pixel coordinates (X, Y) and underlying pixel intensity value.

## Project Structure

```text
MiniCTViewer/
├── CMakeLists.txt              # CMake build config (Qt 6 + automatic DCMTK detection)
├── README.md                   # Project documentation
├── screenshots/                # Application UI & feature screenshots
├── include/
│   ├── DicomLoader.h           # CTSliceData struct, DICOM tag reader & LUT windowing API
│   ├── CTGraphicsView.h        # Custom QGraphicsView viewport, HUD & measurement tools
│   └── MainWindow.h            # Main workstation layout, presets & keyboard shortcuts
└── src/
    ├── DicomLoader.cpp         # DCMTK header extraction, pixel buffer copy & LUT math
    ├── CTGraphicsView.cpp      # Scene coordinate mapping, HUD rendering & annotations
    ├── MainWindow.cpp          # Signal/slot wiring, preset states & UI controls
    └── main.cpp                # QApplication setup & Surgical Dark Slate QSS theme