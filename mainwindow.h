#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "qlistwidget.h"
#include <QMainWindow>
#include <QFile>
#include <QVector>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

struct SRadioCalibrPointer {
    uint8_t nVOEP;
    uint32_t DataSize;
    uint64_t DataPointer;
};

struct SRadioCalibrHeader {
    uint16_t signature;
    uint8_t nCalibrNum;
    SRadioCalibrPointer RCP[30];
};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_actionOpen_triggered();
    void on_calibrationList_itemClicked(QListWidgetItem *item);
    void on_toFloat_clicked();
    void on_toDouble_clicked();
    void on_showChartButton_clicked();
    void on_setValueButton_clicked();

private:
    Ui::MainWindow *ui;
    QFile file;
    bool floatMode = true;
    int index;
    SRadioCalibrHeader header;
    QVector<QByteArray> calibrationData; // Хранилище данных калибровок
    bool readCalibrationFile(const QString &fileName);
    bool saveCalibrationFile(const QString &fileName);
    void displayCalibrationData(int index);
    QString binToFloat(QByteArray data);
    QString binToDouble(QByteArray data);
    void updateCalibrationData(int arrayIndex, int elementIndex, float k1, float k2);
};

#endif // MAINWINDOW_H
