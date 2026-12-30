#include "imagethreshold.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPixmap>
#include <QColor>

ImageThreshold::ImageThreshold(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle(QStringLiteral("影像閥值處理"));

    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    QVBoxLayout *leftLayout = new QVBoxLayout();

    previewWin = new QLabel();
    previewWin->setFixedSize(100, 100);
    previewWin->setScaledContents(true);

    lcdNumber = new QLCDNumber(3);
    lcdNumber->setFixedSize(100, 35);
    lcdNumber->setSegmentStyle(QLCDNumber::Flat);
    lcdNumber->display(100);

    dial = new QDial();
    dial->setRange(0, 255);
    dial->setValue(100);
    dial->setNotchesVisible(true);
    dial->setFixedSize(100, 100);

    leftLayout->addWidget(previewWin);
    leftLayout->addWidget(lcdNumber);
    leftLayout->addWidget(dial);
    leftLayout->addStretch();

    dstWin = new QLabel();
    dstWin->setMinimumSize(400, 300);
    dstWin->setScaledContents(true);

    mainLayout->addLayout(leftLayout);
    mainLayout->addWidget(dstWin);

    connect(dial, SIGNAL(valueChanged(int)), lcdNumber, SLOT(display(int)));
    connect(dial, SIGNAL(valueChanged(int)), this, SLOT(applyThreshold(int)));
}

void ImageThreshold::setSourceImage(const QImage &img)
{
    srcImg = img;
    previewWin->setPixmap(QPixmap::fromImage(srcImg));
    applyThreshold(dial->value());
}

void ImageThreshold::applyThreshold(int th)
{
    if (srcImg.isNull())
        return;

    dstImg = QImage(srcImg.size(), QImage::Format_Mono);
    dstImg.setColorCount(2);
    dstImg.setColor(0, qRgb(0, 0, 0));
    dstImg.setColor(1, qRgb(255, 255, 255));

    for (int j = 0; j < srcImg.height(); j++)
    {
        for (int i = 0; i < srcImg.width(); i++)
        {
            int tmpPix = (qGray(srcImg.pixel(i, j)) > th) ? 1 : 0;
            dstImg.setPixel(i, j, tmpPix);
        }
    }
    dstWin->setPixmap(QPixmap::fromImage(dstImg));
}