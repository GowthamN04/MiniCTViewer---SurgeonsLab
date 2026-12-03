#ifndef CTGRAPHICSVIEW_H
#define CTGRAPHICSVIEW_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QGraphicsLineItem>
#include <QGraphicsRectItem>
#include <QGraphicsTextItem>
#include <QGraphicsItemGroup>
#include <QWheelEvent>
#include <QMouseEvent>
#include "DicomLoader.h"

enum class InteractionMode {
    PanZoom,
    DrawLine,
    DrawRect
};

/**
 * @brief Custom hardware-accelerated medical viewport supporting smooth zoom/pan,
 *        calibrated millimeter/pixel annotations, live cursor telemetry, and HUD overlays.
 */
class CTGraphicsView : public QGraphicsView {
    Q_OBJECT

public:
    explicit CTGraphicsView(QWidget *parent = nullptr);

    void setSliceData(const CTSliceData &data, const QImage &windowedImage,
                      int sliceIdx, int totalSlices, int brightness, double contrast);
    void updateWindowedPixmap(const QImage &windowedImage, int brightness, double contrast);
    void setInteractionMode(InteractionMode mode);
    void undoLastAnnotation();
    void clearAnnotations();
    void resetView();
    void setHudVisible(bool visible);

signals:
    void sliceScrollRequested(int delta);

protected:
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void drawForeground(QPainter *painter, const QRectF &rect) override;

private:
    QString formatLineMeasurement(const QPointF &p1, const QPointF &p2) const;
    QString formatRectMeasurement(const QRectF &rect) const;

    QGraphicsScene *m_scene;
    QGraphicsPixmapItem *m_pixmapItem;
    InteractionMode m_mode;
    bool m_showHud;

    // Current slice telemetry & calibration
    CTSliceData m_sliceData;
    int m_sliceIdx;
    int m_totalSlices;
    int m_brightness;
    double m_contrast;
    QPoint m_cursorPixelPos;
    int m_cursorIntensity;
    bool m_cursorInsideImage;

    // Annotation state
    bool m_isDrawing;
    QPointF m_startPoint;
    QGraphicsLineItem *m_currentLine;
    QGraphicsRectItem *m_currentRect;
    QGraphicsTextItem *m_currentLabel;
    QList<QList<QGraphicsItem*>> m_annotationGroups;
};

#endif // CTGRAPHICSVIEW_H
