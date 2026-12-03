#include "DicomLoader.h"
#include <algorithm>
#include <cstring>

#ifdef HAS_DCMTK
#include <dcmtk/dcmimgle/dcmimage.h>
#include <dcmtk/dcmdata/dctk.h>
#endif

CTSliceData DicomLoader::loadSlice(const QString &filePath) {
    CTSliceData data;

#ifdef HAS_DCMTK
    if (filePath.endsWith(".dcm", Qt::CaseInsensitive)) {
        // 1. Extract DICOM header tags (PixelSpacing, Modality, PatientID, StudyDescription)
        DcmFileFormat fileFormat;
        if (fileFormat.loadFile(filePath.toStdString().c_str()).good()) {
            DcmDataset *dataset = fileFormat.getDataset();
            OFString val;

            if (dataset->findAndGetOFString(DCM_Modality, val).good() && !val.empty()) {
                data.modality = QString::fromStdString(val.c_str());
            }
            if (dataset->findAndGetOFString(DCM_PatientID, val).good() && !val.empty()) {
                data.patientId = QString::fromStdString(val.c_str());
            }
            if (dataset->findAndGetOFString(DCM_StudyDescription, val).good() && !val.empty()) {
                data.studyDesc = QString::fromStdString(val.c_str());
            }

            // PixelSpacing is stored as two values: rowSpacing (Y) and colSpacing (X) in mm
            Float64 spacingY = 0.0, spacingX = 0.0;
            if (dataset->findAndGetFloat64(DCM_PixelSpacing, spacingY, 0).good() &&
                dataset->findAndGetFloat64(DCM_PixelSpacing, spacingX, 1).good() &&
                spacingX > 0.0 && spacingY > 0.0) {
                data.pixelSpacingY = spacingY;
                data.pixelSpacingX = spacingX;
                data.hasPhysicalSpacing = true;
            }
        }

        // 2. Render pixel buffer via DCMTK DicomImage
        DicomImage *dcmImage = new DicomImage(filePath.toStdString().c_str());
        if (dcmImage != nullptr && dcmImage->getStatus() == EIS_Normal) {
            dcmImage->setMinMaxWindow();
            const unsigned long width = dcmImage->getWidth();
            const unsigned long height = dcmImage->getHeight();
            const Uint8 *pixelData = static_cast<const Uint8*>(dcmImage->getOutputData(8));

            if (pixelData != nullptr) {
                QImage img(static_cast<int>(width), static_cast<int>(height), QImage::Format_Grayscale8);
                for (unsigned long y = 0; y < height; ++y) {
                    std::memcpy(img.scanLine(static_cast<int>(y)), pixelData + y * width, width);
                }
                data.baseImage = img;
            }
        }
        delete dcmImage;
        if (!data.baseImage.isNull()) {
            return data;
        }
    }
#endif

    // Fallback for standard image formats (.png, .jpg, .tif, .bmp)
    QImage img(filePath);
    if (!img.isNull()) {
        data.baseImage = img.convertToFormat(QImage::Format_Grayscale8);
    }
    return data;
}

QImage DicomLoader::applyWindowing(const QImage &src, int brightness, double contrast) {
    if (src.isNull()) return QImage();

    QImage dst(src.size(), QImage::Format_Grayscale8);
    const int width = src.width();
    const int height = src.height();

    // Precompute 256-entry Look-Up Table (LUT) for real-time sub-millisecond performance
    uchar lut[256];
    for (int i = 0; i < 256; ++i) {
        int val = static_cast<int>(contrast * (i - 128) + 128 + brightness);
        lut[i] = static_cast<uchar>(std::clamp(val, 0, 255));
    }

    for (int y = 0; y < height; ++y) {
        const uchar *srcLine = src.constScanLine(y);
        uchar *dstLine = dst.scanLine(y);
        for (int x = 0; x < width; ++x) {
            dstLine[x] = lut[srcLine[x]];
        }
    }
    return dst;
}
