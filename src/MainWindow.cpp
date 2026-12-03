#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QFileDialog>
#include <QDir>
#include <QFileInfo>
#include <QCollator>
#include <QMessageBox>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      m_currentIndex(-1)
{
    setupUI();
    setWindowTitle("Mini CT Viewer - SurgeonsLab Assessment");
    resize(1240, 820);
}

void MainWindow::setupUI() {
    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QHBoxLayout *mainLayout = new QHBoxLayout(central);
    mainLayout->setContentsMargins(12, 12, 12, 12);
    mainLayout->setSpacing(12);

    // Left: Graphics Viewport + Bottom Slice Navigation Bar
    QVBoxLayout *viewerLayout = new QVBoxLayout();
    viewerLayout->setSpacing(10);

    m_viewer = new CTGraphicsView(this);
    viewerLayout->addWidget(m_viewer, 1);

    QHBoxLayout *navLayout = new QHBoxLayout();
    navLayout->setSpacing(10);

    m_prevBtn = new QPushButton("◀ Prev", this);
    m_nextBtn = new QPushButton("Next ▶", this);
    m_sliceSlider = new QSlider(Qt::Horizontal, this);
    m_sliceLabel = new QLabel("Slice: 0 / 0", this);
    m_sliceLabel->setMinimumWidth(115);
    m_sliceLabel->setAlignment(Qt::AlignCenter);

    m_prevBtn->setEnabled(false);
    m_nextBtn->setEnabled(false);
    m_sliceSlider->setEnabled(false);

    navLayout->addWidget(m_prevBtn);
    navLayout->addWidget(m_sliceSlider, 1);
    navLayout->addWidget(m_nextBtn);
    navLayout->addWidget(m_sliceLabel);
    viewerLayout->addLayout(navLayout);

    mainLayout->addLayout(viewerLayout, 1);

    // Right: Surgical Workstation Sidebar
    QVBoxLayout *sidebarLayout = new QVBoxLayout();
    sidebarLayout->setSpacing(14);

    // 1. Dataset Group
    QGroupBox *fileGroup = new QGroupBox("1. Dataset", this);
    QVBoxLayout *fileLayout = new QVBoxLayout(fileGroup);
    fileLayout->setSpacing(8);

    QPushButton *openBtn = new QPushButton("Open CT Folder...", this);
    openBtn->setObjectName("primaryBtn");
    openBtn->setMinimumHeight(36);
    fileLayout->addWidget(openBtn);

    m_datasetInfoLabel = new QLabel("No volume loaded.\nSupports DICOM (.dcm) & PNG/JPG.", this);
    m_datasetInfoLabel->setObjectName("metaLabel");
    m_datasetInfoLabel->setWordWrap(true);
    fileLayout->addWidget(m_datasetInfoLabel);
    sidebarLayout->addWidget(fileGroup);

    // 2. Windowing & Clinical Presets Group
    QGroupBox *windowGroup = new QGroupBox("2. Windowing && Presets", this);
    QVBoxLayout *windowLayout = new QVBoxLayout(windowGroup);
    windowLayout->setSpacing(10);

    QGridLayout *presetGrid = new QGridLayout();
    presetGrid->setSpacing(6);
    QPushButton *defaultPresetBtn = new QPushButton("Default", this);
    QPushButton *softPresetBtn = new QPushButton("Soft Tissue", this);
    QPushButton *bonePresetBtn = new QPushButton("Bone", this);
    QPushButton *lungPresetBtn = new QPushButton("Lung", this);

    QButtonGroup *presetGroup = new QButtonGroup(this);
    presetGroup->setExclusive(false);
    for (QPushButton *btn : {defaultPresetBtn, softPresetBtn, bonePresetBtn, lungPresetBtn}) {
        btn->setCheckable(true);
        presetGroup->addButton(btn);
        connect(btn, &QPushButton::clicked, [presetGroup, btn]() {
            for (QAbstractButton *other : presetGroup->buttons()) {
                other->setChecked(other == btn);
            }
        });
    }
    defaultPresetBtn->setChecked(true);

    presetGrid->addWidget(defaultPresetBtn, 0, 0);
    presetGrid->addWidget(softPresetBtn, 0, 1);
    presetGrid->addWidget(bonePresetBtn, 1, 0);
    presetGrid->addWidget(lungPresetBtn, 1, 1);
    windowLayout->addLayout(presetGrid);

    QHBoxLayout *bHeader = new QHBoxLayout();
    bHeader->addWidget(new QLabel("Brightness (Level):", this));
    m_brightnessValueLabel = new QLabel("0", this);
    m_brightnessValueLabel->setAlignment(Qt::AlignRight);
    bHeader->addWidget(m_brightnessValueLabel);
    windowLayout->addLayout(bHeader);

    m_brightnessSlider = new QSlider(Qt::Horizontal, this);
    m_brightnessSlider->setRange(-150, 150);
    m_brightnessSlider->setValue(0);
    windowLayout->addWidget(m_brightnessSlider);

    QHBoxLayout *cHeader = new QHBoxLayout();
    cHeader->addWidget(new QLabel("Contrast (Width):", this));
    m_contrastValueLabel = new QLabel("1.00x", this);
    m_contrastValueLabel->setAlignment(Qt::AlignRight);
    cHeader->addWidget(m_contrastValueLabel);
    windowLayout->addLayout(cHeader);

    m_contrastSlider = new QSlider(Qt::Horizontal, this);
    m_contrastSlider->setRange(20, 300);
    m_contrastSlider->setValue(100);
    windowLayout->addWidget(m_contrastSlider);

    auto clearPresetHighlight = [presetGroup]() {
        for (QAbstractButton *btn : presetGroup->buttons()) {
            btn->setChecked(false);
        }
    };
    connect(m_brightnessSlider, &QSlider::sliderMoved, clearPresetHighlight);
    connect(m_contrastSlider, &QSlider::sliderMoved, clearPresetHighlight);
    sidebarLayout->addWidget(windowGroup);

    // 3. View & Annotation Tools Group
    QGroupBox *toolGroup = new QGroupBox("3. View && Annotation Tools", this);
    QVBoxLayout *toolLayout = new QVBoxLayout(toolGroup);
    toolLayout->setSpacing(8);

    m_panBtn = new QPushButton("Pan && Zoom (Drag / Wheel)", this);
    m_lineBtn = new QPushButton("Measure Line (mm / px)", this);
    m_rectBtn = new QPushButton("Measure ROI Box (mm / px)", this);

    m_panBtn->setCheckable(true);
    m_lineBtn->setCheckable(true);
    m_rectBtn->setCheckable(true);
    m_panBtn->setChecked(true);

    QButtonGroup *modeGroup = new QButtonGroup(this);
    modeGroup->addButton(m_panBtn);
    modeGroup->addButton(m_lineBtn);
    modeGroup->addButton(m_rectBtn);

    toolLayout->addWidget(m_panBtn);
    toolLayout->addWidget(m_lineBtn);
    toolLayout->addWidget(m_rectBtn);

    QHBoxLayout *annoActionLayout = new QHBoxLayout();
    QPushButton *undoBtn = new QPushButton("Undo Last", this);
    QPushButton *clearAnnoBtn = new QPushButton("Clear All", this);
    annoActionLayout->addWidget(undoBtn);
    annoActionLayout->addWidget(clearAnnoBtn);
    toolLayout->addLayout(annoActionLayout);

    QHBoxLayout *viewActionLayout = new QHBoxLayout();
    QPushButton *resetViewBtn = new QPushButton("Fit View (R)", this);
    m_hudBtn = new QPushButton("HUD Overlay", this);
    m_hudBtn->setCheckable(true);
    m_hudBtn->setChecked(true);
    viewActionLayout->addWidget(resetViewBtn);
    viewActionLayout->addWidget(m_hudBtn);
    toolLayout->addLayout(viewActionLayout);

    sidebarLayout->addWidget(toolGroup);

    // Shortcut Hint Card
    QLabel *shortcutHint = new QLabel(
        "Shortcuts:\n"
        "• Wheel: Zoom at cursor\n"
        "• Shift + Wheel / ↑↓: Scrub slices\n"
        "• R: Fit image  |  Ctrl+Z: Undo", this);
    shortcutHint->setObjectName("hintLabel");
    sidebarLayout->addWidget(shortcutHint);

    sidebarLayout->addStretch();

    QWidget *sidebarWidget = new QWidget(this);
    sidebarWidget->setLayout(sidebarLayout);
    sidebarWidget->setFixedWidth(290);
    mainLayout->addWidget(sidebarWidget);

    // Signal / Slot Connections
    connect(openBtn, &QPushButton::clicked, this, &MainWindow::openFolder);
    connect(m_sliceSlider, &QSlider::valueChanged, this, &MainWindow::onSliceChanged);
    connect(m_prevBtn, &QPushButton::clicked, [this]() { stepSlice(-1); });
    connect(m_nextBtn, &QPushButton::clicked, [this]() { stepSlice(1); });
    connect(m_viewer, &CTGraphicsView::sliceScrollRequested, this, &MainWindow::stepSlice);

    connect(defaultPresetBtn, &QPushButton::clicked, [this]() { applyPreset(0, 100); });
    connect(softPresetBtn, &QPushButton::clicked, [this]() { applyPreset(15, 135); });
    connect(bonePresetBtn, &QPushButton::clicked, [this]() { applyPreset(-35, 210); });
    connect(lungPresetBtn, &QPushButton::clicked, [this]() { applyPreset(45, 165); });

    connect(m_brightnessSlider, &QSlider::valueChanged, this, &MainWindow::updateWindowing);
    connect(m_contrastSlider, &QSlider::valueChanged, this, &MainWindow::updateWindowing);

    connect(m_panBtn, &QPushButton::clicked, [this]() {
        m_viewer->setInteractionMode(InteractionMode::PanZoom);
    });
    connect(m_lineBtn, &QPushButton::clicked, [this]() {
        m_viewer->setInteractionMode(InteractionMode::DrawLine);
    });
    connect(m_rectBtn, &QPushButton::clicked, [this]() {
        m_viewer->setInteractionMode(InteractionMode::DrawRect);
    });
    connect(undoBtn, &QPushButton::clicked, m_viewer, &CTGraphicsView::undoLastAnnotation);
    connect(clearAnnoBtn, &QPushButton::clicked, m_viewer, &CTGraphicsView::clearAnnotations);
    connect(resetViewBtn, &QPushButton::clicked, m_viewer, &CTGraphicsView::resetView);
    connect(m_hudBtn, &QPushButton::toggled, m_viewer, &CTGraphicsView::setHudVisible);
}

void MainWindow::openFolder() {
    QString dirPath = QFileDialog::getExistingDirectory(this, "Select Folder Containing CT Slices");
    if (dirPath.isEmpty()) return;

    QDir dir(dirPath);
    QStringList filters = {"*.dcm", "*.DCM", "*.png", "*.PNG", "*.jpg", "*.jpeg", "*.tif", "*.tiff", "*.bmp"};
    QStringList files = dir.entryList(filters, QDir::Files);

    if (files.isEmpty()) {
        QMessageBox::warning(this, "No Slices Found",
                             "The selected folder does not contain supported CT images (.dcm, .png, .jpg, .tif).");
        return;
    }

    QCollator collator;
    collator.setNumericMode(true);
    std::sort(files.begin(), files.end(), collator);

    m_sliceFiles.clear();
    for (const QString &f : files) {
        m_sliceFiles.append(dir.absoluteFilePath(f));
    }

    m_sliceSlider->setEnabled(true);
    m_prevBtn->setEnabled(true);
    m_nextBtn->setEnabled(true);
    m_sliceSlider->setRange(0, m_sliceFiles.size() - 1);
    m_sliceSlider->setValue(0);
    onSliceChanged(0);
}

void MainWindow::onSliceChanged(int index) {
    if (index < 0 || index >= m_sliceFiles.size()) return;
    m_currentIndex = index;

    m_sliceLabel->setText(QString("Slice: %1 / %2").arg(index + 1).arg(m_sliceFiles.size()));
    m_prevBtn->setEnabled(index > 0);
    m_nextBtn->setEnabled(index < m_sliceFiles.size() - 1);

    m_currentSliceData = DicomLoader::loadSlice(m_sliceFiles[index]);

    QFileInfo fi(m_sliceFiles[index]);
    QString spacingInfo = m_currentSliceData.hasPhysicalSpacing
                              ? QString("%1 x %2 mm/px")
                                    .arg(m_currentSliceData.pixelSpacingX, 0, 'f', 2)
                                    .arg(m_currentSliceData.pixelSpacingY, 0, 'f', 2)
                              : "Pixel space only";
    m_datasetInfoLabel->setText(QString("File: %1\nSeries: %2 slices (%3)\nCalibration: %4")
                                    .arg(fi.fileName())
                                    .arg(m_sliceFiles.size())
                                    .arg(m_currentSliceData.modality)
                                    .arg(spacingInfo));

    int brightness = m_brightnessSlider->value();
    double contrast = m_contrastSlider->value() / 100.0;
    QImage adjusted = DicomLoader::applyWindowing(m_currentSliceData.baseImage, brightness, contrast);
    m_viewer->setSliceData(m_currentSliceData, adjusted, m_currentIndex, m_sliceFiles.size(), brightness, contrast);
}

void MainWindow::stepSlice(int delta) {
    if (m_sliceFiles.isEmpty()) return;
    int nextIdx = std::clamp(m_currentIndex + delta, 0, static_cast<int>(m_sliceFiles.size()) - 1);
    if (nextIdx != m_currentIndex) {
        m_sliceSlider->setValue(nextIdx);
    }
}

void MainWindow::updateWindowing() {
    int brightness = m_brightnessSlider->value();
    double contrast = m_contrastSlider->value() / 100.0;

    m_brightnessValueLabel->setText(QString::number(brightness));
    m_contrastValueLabel->setText(QString("%1x").arg(contrast, 0, 'f', 2));

    if (m_currentSliceData.baseImage.isNull()) return;

    QImage adjusted = DicomLoader::applyWindowing(m_currentSliceData.baseImage, brightness, contrast);
    m_viewer->updateWindowedPixmap(adjusted, brightness, contrast);
}

void MainWindow::applyPreset(int brightness, int contrastSliderVal) {
    m_brightnessSlider->setValue(brightness);
    m_contrastSlider->setValue(contrastSliderVal);
}

void MainWindow::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Up || event->key() == Qt::Key_Left) {
        stepSlice(-1);
        return;
    }
    if (event->key() == Qt::Key_Down || event->key() == Qt::Key_Right) {
        stepSlice(1);
        return;
    }
    if (event->key() == Qt::Key_R) {
        m_viewer->resetView();
        return;
    }
    if (event->key() == Qt::Key_Z && (event->modifiers() & (Qt::ControlModifier | Qt::MetaModifier))) {
        m_viewer->undoLastAnnotation();
        return;
    }
    QMainWindow::keyPressEvent(event);
}
