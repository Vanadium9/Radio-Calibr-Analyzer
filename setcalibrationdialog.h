#ifndef SETCALIBRATIONDIALOG_H
#define SETCALIBRATIONDIALOG_H

#include <QDialog>

QT_BEGIN_NAMESPACE
namespace Ui { class SetCalibrationDialog; }
QT_END_NAMESPACE

class SetCalibrationDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SetCalibrationDialog(int initialIndex, QWidget *parent = nullptr);
    ~SetCalibrationDialog();

    int getElementIndex() const;
    float getK1() const;
    float getK2() const;

private:
    Ui::SetCalibrationDialog *ui;
};

#endif // SETCALIBRATIONDIALOG_H
