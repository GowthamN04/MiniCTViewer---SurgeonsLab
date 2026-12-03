#include "CTGraphicsView.h"
#include <QPen>
#include <QFont>
#include <QPainter>
#include <QtMath>

CTGraphicsView::CTGraphicsView(QWidget *parent)
    : QGraphicsView(parent),
      m_scene(new QGraphicsScene(this)),
      m_pixmapItem(new QGraphicsPixmapItem()),
      m_mode(InteractionMode::PanZoom),
      m_showHud(true),
      m_sliceIdx(0),
      m_totalSlices(0),
      m_brightness(0),
      m_contrast(1.0),
      m_cursorIntensity(0),
      m_cursorInsideImage(false),
      m_isDrawing(false),
      m_currentLine(nullptr),
      m_currentRect(nullptr),
      m_currentLabel(nullptr)
{
    setScene(m_scene);
    m_scene->addItem(m_pixmapItem);

    setRenderHint(QPainter::Antialiasing);
    setRenderHint(QPainter::SmoothPixmapTransform);
    setDragMode(QGraphicsView::ScrollHandDrag);
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    setMouseTracking(true);
    setBackgroundBrush(QBrush(QColor(18, 20, 24)));
}

void CTGraphicsView::setSliceData(const CTSliceData &data, const QImage &windowedImage,
                                  int sliceIdx, int totalSlices, int brightness, double contrast) {
    bool isFirstImage = m_pixmapItem->pixmap().isNull();
    m_sliceData = data;
    m_sliceIdx = sliceIdx;
    m_totalSlices = totalSlices;
    m_brightness = brightness;
    m_contrast = contrast;

    m_pixmapItem->setPixmap(QPixmap::fromImage(windowedImage));
    m_scene->setSceneRect(windowedImage.rect());

    if (isFirstImage) {
        fitInView(m_pixmapItem, Qt::KeepAspectRatio);
    }
    viewport()->update();
}

void CTGraphicsView::updateWindowedPixmap(const QImage &windowedImage, int brightness, double contrast) {
    m_brightness = brightness;
    m_contrast = contrast;
    m_pixmapItem->setPixmap(QPixmap::fromImage(windowedImage));
    viewport()->update();
}

void CTGraphicsView::setInteractionMode(InteractionMode mode) {
    m_mode = mode;
    if (m_mode == InteractionMode::PanZoom) {
        setDragMode(QGraphicsView::ScrollHandDrag);
        setCursor(Qt::OpenHandCursor);
    } else {
        setDragMode(QGraphicsView::NoDrag);
        setCursor(Qt::CrossCursor);
    }
}

void CTGraphicsView::undoLastAnnotation() {
    if (m_annotationGroups.isEmpty()) return;
    QList<QGraphicsItem*> lastGroup = m_annotationGroups.takeLast();
    for (QGraphicsItem *item : lastGroup) {
        m_scene->removeItem(item);
        delete item;
    }
}

void CTGraphicsView::clearAnnotations() {
    for (const auto &group : m_annotationGroups) {
        for (QGraphicsItem *item : group) {
            m_scene->removeItem(item);
            delete item;
        }
    }
    m_annotationGroups.clear();
}

void CTGraphicsView::resetView() {
    if (!m_pixmapItem->pixmap().isNull()) {
        fitInView(m_pixmapItem, Qt::KeepAspectRatio);
        viewport()->update();
    }
}

void CTGraphicsView::setHudVisible(bool visible) {
    m_showHud = visible;
    viewport()->update();
}

QString CTGraphicsView::formatLineMeasurement(const QPointF &p1, const QPointF &p2) const {
    double dxPx = p2.x() - p1.x();
    double dyPx = p2.y() - p1.y();
    double distPx = std::hypot(dxPx, dyPx);

    if (m_sliceData.hasPhysicalSpacing) {
        double dxMm = dxPx * m_sliceData.pixelSpacingX;
        double dyMm = dyPx * m_sliceData.pixelSpacingY;
        double distMm = std::hypot(dxMm, dyMm);
        return QString("%1 mm (%2 px)").arg(distMm, 0, 'f', 1).arg(distPx, 0, 'f', 1);
    }
    return QString("%1 px").arg(distPx, 0, 'f', 1);
}

QString CTGraphicsView::formatRectMeasurement(const QRectF &rect) const {
    if (m_sliceData.hasPhysicalSpacing) {
        double wMm = rect.width() * m_sliceData.pixelSpacingX;
        double hMm = rect.height() * m_sliceData.pixelSpacingY;
        return QString("%1 x %2 mm (%3 x %4 px)")
            .arg(wMm, 0, 'f', 1).arg(hMm, 0, 'f', 1)
            .arg(rect.width(), 0, 'f', 0).arg(rect.height(), 0, 'f', 0);
    }
    return QString("%1 x %2 px").arg(rect.width(), 0, 'f', 1).arg(rect.height(), 0, 'f', 1);
}

void CTGraphicsView::wheelEvent(QWheelEvent *event) {
    // Shift + Wheel scrolls through CT slices rapidly
    if (event->modifiers() & Qt::ShiftModifier) {
        int delta = (event->angleDelta().y() > 0) ? -1 : 1;
        emit sliceScrollRequested(delta);
        return;
    }

    const double scaleFactor = 1.15;
    if (event->angleDelta().y() > 0) {
        scale(scaleFactor, scaleFactor);
    } else if (event->angleDelta().y() < 0) {
        scale(1.0 / scaleFactor, 1.0 / scaleFactor);
    }
    viewport()->update();
}

void CTGraphicsView::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton && m_mode != InteractionMode::PanZoom && !m_pixmapItem->pixmap().isNull()) {
        m_isDrawing = true;
        m_startPoint = mapToScene(event->pos());

        QPen pen(QColor(0, 229, 180), 2);
        pen.setCosmetic(true);

        m_currentLabel = m_scene->addText("");
        m_currentLabel->setDefaultTextColor(QColor(0, 245, 195));
        m_currentLabel->setFont(QFont("Menlo", 11, QFont::Bold));
        m_currentLabel->setFlag(QGraphicsItem::ItemIgnoresTransformations);
        m_currentLabel->setPos(m_startPoint);

        QList<QGraphicsItem*> group;
        if (m_mode == InteractionMode::DrawLine) {
            m_currentLine = m_scene->addLine(QLineF(m_startPoint, m_startPoint), pen);
            group.append(m_currentLine);
        } else if (m_mode == InteractionMode::DrawRect) {
            m_currentRect = m_scene->addRect(QRectF(m_startPoint, m_startPoint), pen);
            group.append(m_currentRect);
        }
        group.append(m_currentLabel);
        m_annotationGroups.append(group);
        return;
    }
    QGraphicsView::mousePressEvent(event);
}

void CTGraphicsView::mouseMoveEvent(QMouseEvent *event) {
    QPointF scenePos = mapToScene(event->pos());

    // Update live cursor pixel coordinate and intensity readout
    if (!m_sliceData.baseImage.isNull()) {
        int px = static_cast<int>(std::floor(scenePos.x()));
        int py = static_cast<int>(std::floor(scenePos.y()));
        if (m_sliceData.baseImage.rect().contains(px, py)) {
            m_cursorInsideImage = true;
            m_cursorPixelPos = QPoint(px, py);
            m_cursorIntensity = qGray(m_sliceData.baseImage.pixel(px, py));
        } else {
            m_cursorInsideImage = false;
        }
        viewport()->update();
    }

    if (m_isDrawing) {
        if (m_mode == InteractionMode::DrawLine && m_currentLine) {
            m_currentLine->setLine(QLineF(m_startPoint, scenePos));
            m_currentLabel->setPlainText(formatLineMeasurement(m_startPoint, scenePos));
            m_currentLabel->setPos(scenePos + QPointF(8, 8));
        } else if (m_mode == InteractionMode::DrawRect && m_currentRect) {
            QRectF rect = QRectF(m_startPoint, scenePos).normalized();
            m_currentRect->setRect(rect);
            m_currentLabel->setPlainText(formatRectMeasurement(rect));
            m_currentLabel->setPos(rect.bottomRight() + QPointF(8, 8));
        }
        return;
    }
    QGraphicsView::mouseMoveEvent(event);
}

void CTGraphicsView::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton && m_isDrawing) {
        m_isDrawing = false;
        m_currentLine = nullptr;
        m_currentRect = nullptr;
        m_currentLabel = nullptr;
        return;
    }
    QGraphicsView::mouseReleaseEvent(event);
}

void CTGraphicsView::drawForeground(QPainter *painter, const QRectF &rect) {
    Q_UNUSED(rect);
    if (!m_showHud || m_sliceData.baseImage.isNull()) return;

    painter->save();
    painter->resetTransform(); // Draw in screen pixels so HUD stays fixed in corners

    QFont hudFont("Menlo", 11);
    painter->setFont(hudFont);
    painter->setPen(QColor(210, 220, 230, 215));

    const int margin = 14;
    const int w = viewport()->width();
    const int h = viewport()->height();

    // Top-Left HUD: Patient / Modality / Slice
    QString topLeft = QString("Modality: %1  |  ID: %2\nSlice: %3 / %4")
                          .arg(m_sliceData.modality)
                          .arg(m_sliceData.patientId)
                          .arg(m_sliceIdx + 1)
                          .arg(m_totalSlices);
    painter->drawText(QRect(margin, margin, 360, 50), Qt::AlignLeft | Qt::AlignTop, topLeft);

    // Top-Right HUD: Resolution / Pixel Spacing / Zoom
    double zoomPct = transform().m11() * 100.0;
    QString spacingStr = m_sliceData.hasPhysicalSpacing
                             ? QString("%1 x %2 mm").arg(m_sliceData.pixelSpacingX, 0, 'f', 2).arg(m_sliceData.pixelSpacingY, 0, 'f', 2)
                             : "Unset (px mode)";
    QString topRight = QString("Matrix: %1 x %2\nSpacing: %3\nZoom: %4%")
                           .arg(m_sliceData.baseImage.width())
                           .arg(m_sliceData.baseImage.height())
                           .arg(spacingStr)
                           .arg(zoomPct, 0, 'f', 0);
    painter->drawText(QRect(w - 320 - margin, margin, 320, 70), Qt::AlignRight | Qt::AlignTop, topRight);

    // Bottom-Left HUD: Windowing parameters
    QString bottomLeft = QString("Brightness: %1  |  Contrast: %2x")
                             .arg(m_brightness)
                             .arg(m_contrast, 0, 'f', 2);
    painter->drawText(QRect(margin, h - 36 - margin, 340, 36), Qt::AlignLeft | Qt::AlignBottom, bottomLeft);

    // Bottom-Right HUD: Live Cursor Coordinate & Pixel Intensity
    QString cursorStr = m_cursorInsideImage
                            ? QString("Pos: (%1, %2)  |  Val: %3")
                                  .arg(m_cursorPixelPos.x())
                                  .arg(m_cursorPixelPos.y())
                                  .arg(m_cursorIntensity)
                            : "Pos: (--, --)  |  Val: --";
    painter->drawText(QRect(w - 320 - margin, h - 36 - margin, 320, 36), Qt::AlignRight | Qt::AlignBottom, cursorStr);

    painter->restore();
}
