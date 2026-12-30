#include "widget.h"
#include <QDebug>
#include <cstring>

Widget::Widget(QWidget *parent)
    : QMainWindow(parent)
{
    QPixmap initPixmap(300, 200);
    initPixmap.fill(QColor(255, 255, 255));

    dstWin = new QLabel();
    dstWin->resize(300, 200);
    dstWin->setScaledContents(true);
    dstWin->setPixmap(initPixmap);

    gWin = new ImageTransform();
    tWin = new ImageThreshold();
    setWindowTitle(tr("PhotoEditer"));
    resize(900, 650);

    imageLabel = new QLabel(tr("請點擊 File -> Open Image 或工具列圖示開啟圖片"));
    imageLabel->setAlignment(Qt::AlignCenter);

    scrollArea = new QScrollArea(this);
    scrollArea->setWidget(imageLabel);
    scrollArea->setAlignment(Qt::AlignCenter);
    scrollArea->setWidgetResizable(true);
    setCentralWidget(scrollArea);

    statusLabel = new QLabel(this);
    statusLabel->setText(QStringLiteral("指標位置:"));
    statusLabel->setFixedWidth(90);

    MousePosLabel = new QLabel(this);
    MousePosLabel->setText(QStringLiteral(" "));
    MousePosLabel->setFixedWidth(150);

    statusBar()->addPermanentWidget(statusLabel);
    statusBar()->addPermanentWidget(MousePosLabel);

    setMouseTracking(true);
    scrollArea->setMouseTracking(true);
    scrollArea->viewport()->setMouseTracking(true);
    imageLabel->setMouseTracking(true);

    createActions();
    createMenus();
    createToolBars();

    statusBar()->showMessage(tr("就緒"));
}

Widget::~Widget()
{
    delete dstWin;
    delete gWin;
    delete tWin;
    statusLabel = new QLabel(this);
    statusLabel->setText(QStringLiteral("指標位置:"));
    statusLabel->setFixedWidth(90);

    MousePosLabel = new QLabel(this);
    MousePosLabel->setText(QStringLiteral(" "));
    MousePosLabel->setFixedWidth(240);

    statusBar()->addPermanentWidget(statusLabel);
    statusBar()->addPermanentWidget(MousePosLabel);

    setMouseTracking(true);
    scrollArea->setMouseTracking(true);
    scrollArea->viewport()->setMouseTracking(true);
    imageLabel->setMouseTracking(true);
    scrollArea->viewport()->installEventFilter(this);
}

void Widget::createActions()
{
    openAction = new QAction(style()->standardIcon(QStyle::SP_DialogOpenButton),
                             tr("Open Image"), this);
    openAction->setShortcut(QKeySequence(tr("Ctrl+O")));
    openAction->setStatusTip(tr("開啟本機影像檔案"));
    connect(openAction, &QAction::triggered, this, &Widget::openImage);

    saveAction = new QAction(style()->standardIcon(QStyle::SP_DialogSaveButton),
                             tr("Save"), this);
    saveAction->setShortcut(QKeySequence(tr("Ctrl+S")));
    saveAction->setStatusTip(tr("儲存目前編輯的影像"));
    connect(saveAction, &QAction::triggered, this, &Widget::saveImage);

    exitAction = new QAction(style()->standardIcon(QStyle::SP_DialogCloseButton),
                             tr("Exit"), this);
    exitAction->setShortcut(QKeySequence(tr("Ctrl+Q")));
    exitAction->setStatusTip(tr("結束應用程式"));
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    resetAction = new QAction(style()->standardIcon(QStyle::SP_BrowserReload),
                              tr("Reset Image"), this);
    resetAction->setShortcut(QKeySequence(tr("Ctrl+Z")));
    resetAction->setStatusTip(tr("還原為原始圖片"));
    connect(resetAction, &QAction::triggered, this, &Widget::resetImage);

    rotateAction = new QAction(style()->standardIcon(QStyle::SP_ArrowRight),
                               tr("Rotate 90°"), this);
    rotateAction->setShortcut(QKeySequence(tr("Ctrl+R")));
    rotateAction->setStatusTip(tr("順時針旋轉 90 度"));
    connect(rotateAction, &QAction::triggered, this, &Widget::rotateImage);

    grayscaleAction = new QAction(style()->standardIcon(QStyle::SP_FileDialogDetailedView),
                                  tr("Grayscale"), this);
    grayscaleAction->setShortcut(QKeySequence(tr("Ctrl+G")));
    grayscaleAction->setStatusTip(tr("轉換為灰階影像"));
    connect(grayscaleAction, &QAction::triggered, this, &Widget::grayscaleImage);

    connect(exitAction, SIGNAL(triggered()), dstWin, SLOT(close()));
    connect(exitAction, SIGNAL(triggered()), tWin, SLOT(close()));

    geometryAction = new QAction(QStringLiteral("幾何轉換"), this);
    geometryAction->setShortcut(tr("Ctrl+Shift+G"));
    geometryAction->setStatusTip(QStringLiteral("影像幾何轉換"));
    connect(geometryAction, SIGNAL(triggered()), this, SLOT(showGeometryTransform()));

    histogramAction = new QAction(QStringLiteral("直方圖"), this);
    histogramAction->setShortcut(tr("Ctrl+H"));
    histogramAction->setStatusTip(QStringLiteral("影像直方圖"));
    histogramAction->setEnabled(false);
    connect(histogramAction, SIGNAL(triggered()), this, SLOT(showHistogram()));

    thresholdAction = new QAction(QStringLiteral("二值化"), this);
    thresholdAction->setShortcut(tr("Ctrl+T"));
    thresholdAction->setStatusTip(QStringLiteral("影像二值化"));
    connect(thresholdAction, SIGNAL(triggered()), this, SLOT(showThreshold()));

    thresholdToolAction = new QAction(QStringLiteral("閥值化"), this);
    thresholdToolAction->setStatusTip(QStringLiteral("互動式影像二元閥值處理"));
    connect(thresholdToolAction, SIGNAL(triggered()), this, SLOT(showThresholdTool()));
}

void Widget::createMenus()
{
    fileMenu = menuBar()->addMenu(tr("File"));
    fileMenu->addAction(openAction);
    fileMenu->addAction(saveAction);
    fileMenu->addSeparator();
    fileMenu->addAction(exitAction);

    editMenu = menuBar()->addMenu(tr("Edit"));
    editMenu->addAction(resetAction);

    imageMenu = menuBar()->addMenu(tr("Image"));
    imageMenu->addAction(rotateAction);
    imageMenu->addAction(grayscaleAction);
}

void Widget::createToolBars()
{
    mainToolBar = addToolBar(tr("Main Toolbar"));
    mainToolBar->addAction(openAction);
    mainToolBar->addAction(saveAction);
    mainToolBar->addSeparator();
    mainToolBar->addAction(rotateAction);
    mainToolBar->addAction(grayscaleAction);
    mainToolBar->addAction(resetAction);
    mainToolBar->addSeparator();
    mainToolBar->addAction(exitAction);
    mainToolBar->addAction(geometryAction);
    mainToolBar->addAction(histogramAction);
    mainToolBar->addAction(thresholdAction);
    mainToolBar->addAction(thresholdToolAction);
}

void Widget::openImage()
{
    QString fileName = QFileDialog::getOpenFileName(
        this,
        tr("Open Image"),
        "",
        tr("Image Files (*.png *.jpg *.jpeg *.bmp)")
        );

    if (fileName.isEmpty())
        return;

    QImage loadedImage;
    if (!loadedImage.load(fileName)) {
        QMessageBox::warning(this, tr("錯誤"), tr("無法載入選取的圖片檔案。"));
        return;
    }

    originalImage = loadedImage;
    currentImage = loadedImage;
    updateImageDisplay();
    histogramAction->setEnabled(!currentImage.isNull());
    statusBar()->showMessage(tr("已開啟：%1 (%2 x %3)")
                                 .arg(fileName,
                                      QString::number(currentImage.width()),
                                      QString::number(currentImage.height())));
}

void Widget::saveImage()
{
    if (currentImage.isNull()) {
        QMessageBox::information(this, tr("提示"), tr("目前沒有可儲存的圖片。"));
        return;
    }

    QString fileName = QFileDialog::getSaveFileName(
        this,
        tr("Save Image"),
        "edited_image.png",
        tr("PNG Image (*.png);;JPEG Image (*.jpg *.jpeg);;BMP Image (*.bmp)")
        );

    if (fileName.isEmpty())
        return;

    if (currentImage.save(fileName)) {
        statusBar()->showMessage(tr("已儲存至：%1").arg(fileName));
    } else {
        QMessageBox::warning(this, tr("錯誤"), tr("圖片儲存失敗。"));
    }
}

void Widget::resetImage()
{
    if (originalImage.isNull())
        return;

    currentImage = originalImage;
    updateImageDisplay();
    statusBar()->showMessage(tr("已還原為原始圖片"));
}

void Widget::rotateImage()
{
    if (currentImage.isNull())
        return;

    QTransform transform;
    transform.rotate(90);
    currentImage = currentImage.transformed(transform);
    updateImageDisplay();
    statusBar()->showMessage(tr("已順時針旋轉 90 度"));
}

void Widget::grayscaleImage()
{
    if (currentImage.isNull())
        return;

    currentImage = currentImage.convertToFormat(QImage::Format_Grayscale8);
    updateImageDisplay();
    statusBar()->showMessage(tr("已套用灰階效果"));
}

void Widget::updateImageDisplay()
{
    if (currentImage.isNull())
    {
        displayedImageSize = QSize();
        imageLabel->clear();
        return;
    }

    const int scale = (currentImage.width() <= 16 && currentImage.height() <= 16) ? 40 : 1;
    const int dispW = currentImage.width() * scale;
    const int dispH = currentImage.height() * scale;
    displayedImageSize = QSize(dispW, dispH);

    scrollArea->setWidgetResizable(false);
    imageLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    imageLabel->setContentsMargins(20, 10, 60, 60);
    imageLabel->setScaledContents(false);
    imageLabel->setPixmap(QPixmap::fromImage(currentImage).scaled(
        dispW, dispH, Qt::IgnoreAspectRatio, Qt::FastTransformation));
    imageLabel->resize(dispW + 80, dispH + 70);

    qDebug() << "Loaded image size:" << currentImage.size()
             << "| displayed size:" << displayedImageSize
             << "| top-left:" << imageLabel->contentsRect().topLeft();
}

void Widget::showGeometryTransform()
{
    if (currentImage.isNull())
        return;
    delete gWin;
    gWin = new ImageTransform();
    connect(exitAction, SIGNAL(triggered()), gWin, SLOT(close()));
    gWin->srcImg = currentImage;
    gWin->inWin->setPixmap(QPixmap::fromImage(gWin->srcImg));
    gWin->show();
}

void Widget::showHistogram()
{
    if (currentImage.isNull())
        return;
    calcHist(&currentImage, mtx);
    drawHistogram(mtx, &dstImg);
    dstWin->setPixmap(QPixmap::fromImage(dstImg));
    if (dstWin->isVisible())
        dstWin->hide();
    dstWin->setWindowTitle(QStringLiteral("直方圖"));
    dstWin->show();
}

void Widget::calcHist(QImage *srcImg, unsigned int *hisMtx)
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

void Widget::drawHistogram(unsigned int *hisMtx, QImage *rsltImg)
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

void Widget::showThreshold()
{
    if (currentImage.isNull())
        return;
    calcHist(&currentImage, mtx);
    int thr = getThreshold(&currentImage, mtx);
    getBinaryImage(&currentImage, &dstImg, thr);
    dstWin->setPixmap(QPixmap::fromImage(dstImg));
    if (dstWin->isVisible())
        dstWin->hide();
    dstWin->setWindowTitle(QStringLiteral("二值化"));
    dstWin->show();
}

int Widget::getThreshold(QImage *srcImg, unsigned int *hisMtx)
{
    unsigned long long totalPixels =
        static_cast<unsigned long long>(srcImg->width()) * srcImg->height();
    if (totalPixels == 0)
        return 0;

    unsigned long long sum = 0;
    for (int i = 0; i < hisSize; i++)
        sum += static_cast<unsigned long long>(i) * hisMtx[i];

    return static_cast<int>(sum / totalPixels);
}

void Widget::getBinaryImage(QImage *srcImg, QImage *rsltImg, int TH)
{
    *rsltImg = QImage(QSize(srcImg->width(), srcImg->height()), QImage::Format_Mono);
    rsltImg->setColorCount(2);
    rsltImg->setColor(0, qRgb(0, 0, 0));
    rsltImg->setColor(1, qRgb(255, 255, 255));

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

void Widget::showThresholdTool()
{
    if (currentImage.isNull())
        return;
    tWin->setSourceImage(currentImage);
    if (tWin->isVisible())
        tWin->hide();
    tWin->show();
}


QPoint Widget::mapToImagePos(const QPoint &winPos, bool *isInside, QPoint *canvasPos) const
{
    const QPoint labelPos = imageLabel->mapFrom(this, winPos);
    if (canvasPos)
        *canvasPos = labelPos;

    const QRect imgRect(imageLabel->contentsRect().topLeft(), displayedImageSize);
    if (!currentImage.isNull() &&
        !displayedImageSize.isEmpty() &&
        imgRect.contains(labelPos))
    {
        if (isInside)
            *isInside = true;
        int ix = static_cast<int>((static_cast<long long>(labelPos.x() - imgRect.x()) * currentImage.width()) / imgRect.width());
        int iy = static_cast<int>((static_cast<long long>(labelPos.y() - imgRect.y()) * currentImage.height()) / imgRect.height());
        return QPoint(ix, iy);
    }
    if (isInside)
        *isInside = false;
    return labelPos;
}

bool Widget::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == scrollArea->viewport() && event->type() == QEvent::Leave)
    {
        MousePosLabel->setText(QStringLiteral("影像外"));
        qDebug().noquote() << "leave | 游標移出畫布，已清除像素與 RGB";
    }
    return QMainWindow::eventFilter(watched, event);
}

void Widget::mouseMoveEvent(QMouseEvent *event)
{
    bool inImage = false;
    QPoint canvasPt;
    QPoint pt = mapToImagePos(event->position().toPoint(), &inImage, &canvasPt);
    const bool leftHeld = event->buttons().testFlag(Qt::LeftButton);

    if (inImage)
    {
        const QRgb rgb = currentImage.pixel(pt.x(), pt.y());
        const QString rgbText = QStringLiteral("(%1,%2,%3)")
                                    .arg(QString::number(qRed(rgb)),
                                         QString::number(qGreen(rgb)),
                                         QString::number(qBlue(rgb)));
        MousePosLabel->setText(QStringLiteral("(%1, %2) RGB%3")
                                   .arg(QString::number(pt.x()),
                                        QString::number(pt.y()),
                                        rgbText));
        qDebug().noquote() << QStringLiteral("move | left=%1 | canvas=(%2,%3) | img=(%4,%5) RGB%6")
                                  .arg(leftHeld ? QStringLiteral("按住") : QStringLiteral("放開"),
                                       QString::number(canvasPt.x()),
                                       QString::number(canvasPt.y()),
                                       QString::number(pt.x()),
                                       QString::number(pt.y()),
                                       rgbText);
    }
    else
    {
        MousePosLabel->setText(QStringLiteral("影像外"));
        qDebug().noquote() << QStringLiteral("move | left=%1 | canvas=(%2,%3) | 影像外")
                                  .arg(leftHeld ? QStringLiteral("按住") : QStringLiteral("放開"),
                                       QString::number(canvasPt.x()),
                                       QString::number(canvasPt.y()));
    }
}

void Widget::mousePressEvent(QMouseEvent *event)
{
    bool inImage = false;
    QPoint canvasPt;
    QPoint pt = mapToImagePos(event->position().toPoint(), &inImage, &canvasPt);
    const bool leftHeld = event->buttons().testFlag(Qt::LeftButton);
    const QString str = QStringLiteral("(%1, %2)")
                            .arg(QString::number(pt.x()),
                                 QString::number(pt.y()));

    QString btnName = QStringLiteral("其他鍵");
    if (event->button() == Qt::LeftButton)
    {
        btnName = QStringLiteral("左鍵");
        statusBar()->showMessage(QStringLiteral("左鍵:") + str);
    }
    else if (event->button() == Qt::RightButton)
    {
        btnName = QStringLiteral("右鍵");
        statusBar()->showMessage(QStringLiteral("右鍵:") + str);
    }
    else if (event->button() == Qt::MiddleButton)
    {
        btnName = QStringLiteral("中鍵");
        statusBar()->showMessage(QStringLiteral("中鍵:") + str);
    }

    qDebug().noquote() << QStringLiteral("press | button=%1 | left=%2 | canvas=(%3,%4) | %5")
                              .arg(btnName,
                                   leftHeld ? QStringLiteral("按住") : QStringLiteral("放開"),
                                   QString::number(canvasPt.x()),
                                   QString::number(canvasPt.y()),
                                   inImage ? QStringLiteral("img=%1").arg(str) : QStringLiteral("影像外"));
}

void Widget::mouseReleaseEvent(QMouseEvent *event)
{
    bool inImage = false;
    QPoint canvasPt;
    QPoint pt = mapToImagePos(event->position().toPoint(), &inImage, &canvasPt);
    const bool leftHeld = event->buttons().testFlag(Qt::LeftButton);
    const QString str = QStringLiteral("(%1, %2)")
                            .arg(QString::number(pt.x()),
                                 QString::number(pt.y()));
    statusBar()->showMessage(QStringLiteral("釋放:") + str);

    qDebug().noquote() << QStringLiteral("release | left=%1 | canvas=(%2,%3) | %4")
                              .arg(leftHeld ? QStringLiteral("按住") : QStringLiteral("放開"),
                                   QString::number(canvasPt.x()),
                                   QString::number(canvasPt.y()),
                                   inImage ? QStringLiteral("img=%1").arg(str) : QStringLiteral("影像外"));
}

void Widget::mouseDoubleClickEvent(QMouseEvent *event)
{
    bool inImage = false;
    QPoint pt = mapToImagePos(event->position().toPoint(), &inImage);
    const QString str = QStringLiteral("(%1, %2)")
                            .arg(QString::number(pt.x()),
                                 QString::number(pt.y()));
    statusBar()->showMessage(QStringLiteral("雙擊:") + str);
}