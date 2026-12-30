#ifndef WIDGET_H
#define WIDGET_H

#include <QMainWindow>
#include <QMenuBar>
#include <QMenu>
#include <QToolBar>
#include <QAction>
#include <QLabel>
#include <QScrollArea>
#include <QStatusBar>
#include <QFileDialog>
#include <QMessageBox>
#include <QImage>
#include <QPixmap>
#include <QTransform>
#include <QStyle>
#include <QPainter>
#include <QMouseEvent>
#include <QEvent>
#include <QSize>
#include "imagetransform.h"
#include "imagethreshold.h"

const int hisSize = 256;
const int H = hisSize;
const int W = hisSize;

class Widget : public QMainWindow
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private slots:
    void openImage();
    void saveImage();
    void resetImage();
    void rotateImage();
    void grayscaleImage();

    void showGeometryTransform();
    void showHistogram();
    void showThreshold();
    void showThresholdTool();

private:
    void createActions();
    void createMenus();
    void createToolBars();
    void updateImageDisplay();

    void calcHist(QImage *srcImg, unsigned int *hisMtx);
    void drawHistogram(unsigned int *hisMtx, QImage *rsltImg);
    int getThreshold(QImage *srcImg, unsigned int *hisMtx);
    void getBinaryImage(QImage *srcImg, QImage *rsltImg, int TH);

    QPoint mapToImagePos(const QPoint &winPos, bool *isInside = nullptr, QPoint *canvasPos = nullptr) const;

    QScrollArea *scrollArea;
    QLabel      *imageLabel;
    QImage      originalImage;
    QImage      currentImage;
    QSize       displayedImageSize;

    QMenu *fileMenu;
    QMenu *editMenu;
    QMenu *imageMenu;

    QToolBar *mainToolBar;

    QAction *openAction;
    QAction *saveAction;
    QAction *exitAction;
    QAction *resetAction;
    QAction *rotateAction;
    QAction *grayscaleAction;

    ImageTransform *gWin;
    ImageThreshold *tWin;
    QLabel         *dstWin;
    QImage         dstImg;
    unsigned int   mtx[hisSize];

    QAction *geometryAction;
    QAction *histogramAction;
    QAction *thresholdAction;
    QAction *thresholdToolAction;

    QLabel *statusLabel;
    QLabel *MousePosLabel;
};

#endif // WIDGET_H