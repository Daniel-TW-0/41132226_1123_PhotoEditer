#ifndef IMAGETHRESHOLD_H
#define IMAGETHRESHOLD_H

#include <QWidget>
#include <QLabel>
#include <QLCDNumber>
#include <QDial>
#include <QImage>

class ImageThreshold : public QWidget
{
    Q_OBJECT

public:
    explicit ImageThreshold(QWidget *parent = nullptr);
    void setSourceImage(const QImage &img);

private slots:
    void applyThreshold(int th);

private:
    QImage     srcImg;
    QImage     dstImg;
    QLabel     *previewWin;
    QLCDNumber *lcdNumber;
    QDial      *dial;
    QLabel     *dstWin;
};

#endif // IMAGETHRESHOLD_H