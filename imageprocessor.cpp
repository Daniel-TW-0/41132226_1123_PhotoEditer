#include "imageprocessor.h"
#include <QHBoxLayout>
#include <QMenuBar>
#include <QFileDialog>
#include <QDebug>
#include <QPainter>
#include <QPixmap>
#include <QColor>
#include <cstring>
#include <cstdio>

ImageProcessor::ImageProcessor(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("影像處理"));
    central = new QWidget();
    QHBoxLayout *mainLayout = new QHBoxLayout(central);

    QPixmap initPixmap(300, 200);
    initPixmap.fill(QColor(255, 255, 255));

    imgWin = new QLabel();
    imgWin->resize(300, 200);
    imgWin->setScaledContents(true);
    imgWin->setPixmap(initPixmap);
    mainLayout->addWidget(imgWin);
    setCentralWidget(central);

    dstWin = new QLabel();
    dstWin->resize(300, 200);
    dstWin->setScaledContents(true);
    dstWin->setPixmap(initPixmap);

    gWin = new ImageTransform();
    tWin = new ImageThreshold();

    createActions();
    createMenus();
    createToolBars();
}

ImageProcessor::~ImageProcessor()
{
    delete dstWin;
    delete gWin;
    delete tWin;
}

void ImageProcessor::createActions()
{
    openFileAction = new QAction(QStringLiteral("開啟檔案&O"), this);
    openFileAction->setShortcut(tr("Ctrl+O"));
    openFileAction->setStatusTip(QStringLiteral("開啟影像檔案"));
    connect(openFileAction, SIGNAL(triggered()), this, SLOT(showOpenFile()));

    exitAction = new QAction(QStringLiteral("結束&Q"), this);
    exitAction->setShortcut(tr("Ctrl+Q"));
    exitAction->setStatusTip(QStringLiteral("退出程式"));
    connect(exitAction, SIGNAL(triggered()), this, SLOT(close()));
    connect(exitAction, SIGNAL(triggered()), dstWin, SLOT(close()));
    connect(exitAction, SIGNAL(triggered()), tWin, SLOT(close()));

    geometryAction = new QAction(QStringLiteral("幾何轉換"), this);
    geometryAction->setShortcut(tr("Ctrl+G"));
    geometryAction->setStatusTip(QStringLiteral("影像幾何轉換"));
    connect(geometryAction, SIGNAL(triggered()), this, SLOT(showGeometryTransform()));

    histogramAction = new QAction(QStringLiteral("直方圖"), this);
    histogramAction->setShortcut(tr("Ctrl+H"));
    histogramAction->setStatusTip(QStringLiteral("影像直方圖"));
    connect(histogramAction, SIGNAL(triggered()), this, SLOT(showHistogram()));

    thresholdAction = new QAction(QStringLiteral("二值化"), this);
    thresholdAction->setShortcut(tr("Ctrl+T"));
    thresholdAction->setStatusTip(QStringLiteral("影像二值化"));
    connect(thresholdAction, SIGNAL(triggered()), this, SLOT(showThreshold()));

    thresholdToolAction = new QAction(QStringLiteral("閥值化"), this);
    thresholdToolAction->setStatusTip(QStringLiteral("互動式影像二元閥值處理"));
    connect(thresholdToolAction, SIGNAL(triggered()), this, SLOT(showThresholdTool()));
}

void ImageProcessor::createMenus()
{
    fileMenu = menuBar()->addMenu(QStringLiteral("檔案&F"));
    fileMenu->addAction(openFileAction);
    fileMenu->addAction(geometryAction);
    fileMenu->addAction(exitAction);
}

void ImageProcessor::createToolBars()
{
    fileTool = addToolBar("file");
    fileTool->addAction(openFileAction);
    fileTool->addAction(geometryAction);
    fileTool->addAction(histogramAction);
    fileTool->addAction(thresholdAction);
    fileTool->addAction(thresholdToolAction);
}

void ImageProcessor::loadFile(QString filename)
{
    qDebug() << QString("file name:%1").arg(filename);
    QByteArray ba = filename.toLatin1();
    printf("FN:%s\n", (char *)ba.data());
    if (img.load(filename))
    {
        imgWin->setPixmap(QPixmap::fromImage(img));
    }
}

void ImageProcessor::showOpenFile()
{
    filename = QFileDialog::getOpenFileName(
        this,
        QStringLiteral("開啟影像檔"),
        ".",
        "Image Files (*.png *.jpg *.jpeg *.bmp);;All Files (*.*)");
    if (!filename.isEmpty())
    {
        loadFile(filename);
    }
}

void ImageProcessor::showGeometryTransform()
{
    if (!img.isNull())
    {
        delete gWin;
        gWin = new ImageTransform();
        connect(exitAction, SIGNAL(triggered()), gWin, SLOT(close()));
        gWin->srcImg = img;
        gWin->inWin->setPixmap(QPixmap::fromImage(gWin->srcImg));
        gWin->show();
    }
}

void ImageProcessor::showHistogram()
{
    if (img.isNull())
        return;
    calcHist(&img, mtx);
    drawHistogram(mtx, &dstImg);
    dstWin->setPixmap(QPixmap::fromImage(dstImg));
    if (dstWin->isVisible())
        dstWin->hide();
    dstWin->setWindowTitle(QStringLiteral("直方圖"));
    dstWin->show();
}

void ImageProcessor::calcHist(QImage *srcImg, unsigned int *hisMtx)
{
    std::memset(hisMtx, 0, sizeof(unsigned int) * hisSize);
    for (int j = 0; j < srcImg->height(); j++)
    {
        for (int i = 0; i < srcImg->width(); i++)
        {
            int tmpPix = qGray(srcImg->pixel(i, j));
            hisMtx[tmpPix]++;
        }
    }
}

void ImageProcessor::drawHistogram(unsigned int *hisMtx, QImage *rsltImg)
{
    unsigned int max = 0;
    *rsltImg = QImage(QSize(W, H), QImage::Format_RGB32);
    rsltImg->fill(Qt::white);

    for (int i = 0; i < hisSize; i++)
    {
        if (hisMtx[i] > max)
            max = hisMtx[i];
    }
    if (max == 0)
        return;

    QPainter painter;
    painter.begin(rsltImg);
    painter.setPen(Qt::black);
    for (int i = 0; i < hisSize; i++)
    {
        int top = H - static_cast<int>((static_cast<quint64>(hisMtx[i]) * H) / max);
        if (top < H)
            painter.drawLine(i, top, i, H - 1);
    }
    painter.end();
}

void ImageProcessor::showThreshold()
{
    if (img.isNull())
        return;
    calcHist(&img, mtx);
    int thr = getThreshold(mtx);
    getBinaryImage(&img, &dstImg, thr);
    dstWin->setPixmap(QPixmap::fromImage(dstImg));
    if (dstWin->isVisible())
        dstWin->hide();
    dstWin->setWindowTitle(QStringLiteral("二值化"));
    dstWin->show();
}

int ImageProcessor::getThreshold(unsigned int *hisMtx)
{
    unsigned long long totalPixels =
        static_cast<unsigned long long>(img.width()) * img.height();
    if (totalPixels == 0)
        return 0;

    unsigned long long sum = 0;
    for (int i = 0; i < hisSize; i++)
        sum += static_cast<unsigned long long>(i) * hisMtx[i];

    return static_cast<int>(sum / totalPixels);
}

void ImageProcessor::getBinaryImage(QImage *srcImg, QImage *rsltImg, int TH)
{
    *rsltImg = QImage(QSize(srcImg->width(), srcImg->height()), QImage::Format_Mono);
    rsltImg->setColorCount(2);
    rsltImg->setColor(0, qRgb(0, 0, 0));       // 0：黑
    rsltImg->setColor(1, qRgb(255, 255, 255)); // 1：白

    qDebug() << "Threshold=" << TH;
    for (int j = 0; j < srcImg->height(); j++)
    {
        for (int i = 0; i < srcImg->width(); i++)
        {
            int tmpPix = (qGray(srcImg->pixel(i, j)) > TH) ? 1 : 0;
            rsltImg->setPixel(i, j, tmpPix);
        }
    }
}

void ImageProcessor::showThresholdTool()
{
    if (img.isNull())
        return;
    tWin->setSourceImage(img);
    if (tWin->isVisible())
        tWin->hide();
    tWin->show();
}