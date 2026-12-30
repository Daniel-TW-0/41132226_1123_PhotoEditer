#include "imagetransform.h"
#include <QPixmap>
#include <QColor>
#include <QTransform>

ImageTransform::ImageTransform(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle(QStringLiteral("ImageTransform"));

    mainLayout  = new QHBoxLayout(this);
    leftLayout  = new QVBoxLayout();
    mirrorGroup = new QGroupBox(QStringLiteral("鏡射"), this);
    groupLayout = new QVBoxLayout(mirrorGroup);

    hCheckBox    = new QCheckBox(QStringLiteral("水平"), mirrorGroup);
    vCheckBox    = new QCheckBox(QStringLiteral("垂直"), mirrorGroup);
    mirrorButton = new QPushButton(QStringLiteral("執行"), mirrorGroup);

    groupLayout->addWidget(hCheckBox);
    groupLayout->addWidget(vCheckBox);
    groupLayout->addWidget(mirrorButton);
    leftLayout->addWidget(mirrorGroup);

    rotateDial = new QDial(this);
    rotateDial->setNotchesVisible(true);
    rotateDial->setRange(0, 360);

    vSpacer = new QSpacerItem(20, 58, QSizePolicy::Minimum,
                              QSizePolicy::Expanding);
    leftLayout->addWidget(rotateDial);
    leftLayout->addItem(vSpacer);
    mainLayout->addLayout(leftLayout);

    inWin = new QLabel(this);
    inWin->setScaledContents(true);
    QPixmap initPixmap(300, 200);
    initPixmap.fill(QColor(255, 255, 255));
    inWin->setPixmap(initPixmap);
    inWin->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    mainLayout->addWidget(inWin);

    connect(mirrorButton, SIGNAL(clicked()), this, SLOT(mirroredImage()));
    connect(rotateDial, SIGNAL(valueChanged(int)), this, SLOT(rotatedImage()));
}

ImageTransform::~ImageTransform()
{
}

void ImageTransform::mirroredImage()
{
    if (srcImg.isNull())
        return;

    bool H = hCheckBox->isChecked();
    bool V = vCheckBox->isChecked();
    Qt::Orientations orient{};
    if (H)
        orient |= Qt::Horizontal;
    if (V)
        orient |= Qt::Vertical;
    dstImg = (H || V) ? srcImg.flipped(orient) : srcImg;
    inWin->setPixmap(QPixmap::fromImage(dstImg));
    srcImg = dstImg;
}

void ImageTransform::rotatedImage()
{
    if (srcImg.isNull())
        return;

    QTransform tran;
    int angle = rotateDial->value();
    tran.rotate(angle);
    dstImg = srcImg.transformed(tran);
    inWin->setPixmap(QPixmap::fromImage(dstImg));
}
