#ifndef IMAGEPROCESSOR_H
#define IMAGEPROCESSOR_H

#include <QMainWindow>
#include <QAction>
#include <QMenu>
#include <QToolBar>
#include <QImage>
#include <QLabel>
#include "imagetransform.h"
#include "imagethreshold.h"

const int hisSize = 256;
const int H = hisSize;
const int W = hisSize;

class ImageProcessor : public QMainWindow
{
    Q_OBJECT

public:
    ImageProcessor(QWidget *parent = nullptr);
    ~ImageProcessor();
    void createActions();
    void createMenus();
    void createToolBars();
    void loadFile(QString filename);
    void calcHist(QImage *srcImg, unsigned int *histMtx);
    void drawHistogram(unsigned int *hisMtx, QImage *rsltImg);
    int getThreshold(unsigned int *hisMtx);
    void getBinaryImage(QImage *srcImg, QImage *rsltImg, int TH);

private slots:
    void showOpenFile();
    void showGeometryTransform();
    void showHistogram();
    void showThreshold();
    void showThresholdTool(); // 挑戰題：互動式閥值處理視窗

private:
    ImageTransform *gWin;
    ImageThreshold *tWin;
    QWidget *central;
    QMenu *fileMenu;
    QToolBar *fileTool;
    QImage img;
    QImage dstImg;
    QString filename;
    QLabel *imgWin;
    QLabel *dstWin;
    QAction *openFileAction;
    QAction *exitAction;
    QAction *geometryAction;
    QAction *histogramAction;
    QAction *thresholdAction;
    QAction *thresholdToolAction; // 挑戰題：閥值化工具列動作
    unsigned int mtx[hisSize];
};

#endif // IMAGEPROCESSOR_H