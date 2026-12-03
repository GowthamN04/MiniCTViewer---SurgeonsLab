#ifndef DICOMLOADER_H
#define DICOMLOADER_H

#include <QString>
#include <QImage>

/**
 * @brief Holds extracted DICOM metadata and raw grayscale image data for a single CT slice.
 */
struct CTSliceData {
    QImage baseImage;               // Unmodified 8-bit grayscale image
    double pixelSpacingX = 1.0;     // Physical mm per pixel (X)
    double pixelSpacingY = 1.0;     // Physical mm per pixel (Y)
    bool hasPhysicalSpacing = false;
    QString modality = "CT";
    QString patientId = "ANONYMOUS";
    QString studyDesc = "CT Scan";
};

/**
 * @brief Handles loading DICOM (.dcm) and standard image slices, extracting metadata,
 *        and applying fast LUT-based brightness/contrast windowing.
 */
class DicomLoader {
public:
    /**
     * @brief Loads a single slice from disk (supports .dcm via DCMTK or standard formats via QImage).
     */
    static CTSliceData loadSlice(const QString &filePath);

    /**
     * @brief Applies non-destructive linear brightness & contrast windowing using a 256-entry LUT.
     * @param src        Base 8-bit grayscale slice.
     * @param brightness Brightness offset (-150 to +150).
     * @param contrast   Contrast multiplier (0.20 to 3.00).
     */
    static QImage applyWindowing(const QImage &src, int brightness, double contrast);
};

#endif // DICOMLOADER_H
