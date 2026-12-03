#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSlider>
#include <QLabel>
#include <QPushButton>
#include <QButtonGroup>
#include <QStringList>
#include <QKeyEvent>
#include "CTGraphicsView.h"
#include "DicomLoader.h"

/**
 * @brief Main application window orchestrating dataset loading, slice navigation,
 *        clinical windowing presets, and surgical annotation tools.
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

protected:
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void openFolder();
    void onSliceChanged(int index);
    void stepSlice(int delta);
    void updateWindowing();
    void applyPreset(int brightness, int contrastSliderVal);

private:
    void setupUI();

    CTGraphicsView *m_viewer;
    QStringList m_sliceFiles;
    int m_currentIndex;
    CTSliceData m_currentSliceData;

    // Dataset Metadata Labels
    QLabel *m_datasetInfoLabel;

    // Navigation Controls
    QSlider *m_sliceSlider;
    QLabel *m_sliceLabel;
    QPushButton *m_prevBtn;
    QPushButton *m_nextBtn;

    // Windowing (Brightness / Contrast) Controls
    QSlider *m_brightnessSlider;
    QLabel *m_brightnessValueLabel;
    QSlider *m_contrastSlider;
    QLabel *m_contrastValueLabel;

    // Tool Buttons
    QPushButton *m_panBtn;
    QPushButton *m_lineBtn;
    QPushButton *m_rectBtn;
    QPushButton *m_hudBtn;
};

#endif // MAINWINDOW_H
