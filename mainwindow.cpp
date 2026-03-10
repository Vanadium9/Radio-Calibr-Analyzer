#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "setcalibrationdialog.h"
#include "plotdialog.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QDataStream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->calibrationList, &QListWidget::itemClicked, this, &MainWindow::on_calibrationList_itemClicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_actionOpen_triggered()
{
    QString fileName = QFileDialog::getOpenFileName(this, tr("Open Calibration File"), "", tr("Calibration Files (*.bin)"));
    if (fileName.isEmpty())
        return;

    if (readCalibrationFile(fileName)) {
        ui->statusbar->showMessage(file.fileName());
        ui->calibrationList->clear();
        for (int i = 0; i < header.nCalibrNum; ++i) {
            ui->calibrationList->addItem(QString("Calibration %1 (VOEP: %2, Size: %3)")
                                             .arg(i + 1)
                                             .arg(header.RCP[i].nVOEP)
                                             .arg(header.RCP[i].DataSize));
        }
    } else {
        QMessageBox::critical(this, tr("Error"), tr("Failed to read calibration file."));
    }
}

bool MainWindow::readCalibrationFile(const QString &fileName)
{
    file.setFileName(fileName);
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }

    QDataStream in(&file);
    in.setByteOrder(QDataStream::LittleEndian);

    // Читаем заголовок
    in >> header.signature >> header.nCalibrNum;
    if (header.nCalibrNum < 1 || header.nCalibrNum > 30) {
        file.close();
        return false;
    }

    // Читаем массив RCP
    for (int i = 0; i < header.nCalibrNum; ++i) {
        in >> header.RCP[i].nVOEP >> header.RCP[i].DataSize >> header.RCP[i].DataPointer;
    }

    // Читаем данные калибровок
    calibrationData.resize(header.nCalibrNum);
    for (int i = 0; i < header.nCalibrNum; ++i) {
        file.seek(header.RCP[i].DataPointer);
        calibrationData[i] = file.read(header.RCP[i].DataSize);
        if (calibrationData[i].size() != header.RCP[i].DataSize) {
            file.close();
            return false;
        }
    }

    file.close();
    return true;
}

bool MainWindow::saveCalibrationFile(const QString &fileName)
{
    QFile outFile(fileName);
    if (!outFile.open(QIODevice::WriteOnly)) {
        QMessageBox::critical(this, tr("Error"), tr("Failed to open file for writing."));
        return false;
    }

    QDataStream out(&outFile);
    out.setByteOrder(QDataStream::LittleEndian);

    // Записываем заголовок
    out << header.signature << header.nCalibrNum;

    // Записываем массив RCP
    for (int i = 0; i < header.nCalibrNum; ++i) {
        out << header.RCP[i].nVOEP << header.RCP[i].DataSize << header.RCP[i].DataPointer;
    }

    // Записываем данные калибровок
    for (int i = 0; i < header.nCalibrNum; ++i) {
        outFile.seek(header.RCP[i].DataPointer);
        outFile.write(calibrationData[i]);
    }

    outFile.close();
    return true;
}

void MainWindow::on_calibrationList_itemClicked(QListWidgetItem *item)
{
    index = ui->calibrationList->row(item);
    displayCalibrationData(index);
}

void MainWindow::displayCalibrationData(int index)
{
    if (index < 0 || index >= calibrationData.size()) {
        ui->dataDisplay->clear();
        return;
    }

    const QByteArray &data = calibrationData[index];
    if (floatMode)
    {
        ui->dataDisplay->setText(binToFloat(data));
    }
    else
    {
        ui->dataDisplay->setText(binToDouble(data));
    }
}

QString MainWindow::binToFloat(QByteArray data)
{
    QString displayText;
    for (int i = 0; i <= data.size() - 4; i += 4) {
        float value;
        memcpy(&value, data.constData() + i, sizeof(float));
        displayText += QString("%1 ").arg(value);
    }
    return displayText;
}

QString MainWindow::binToDouble(QByteArray data)
{
    QString displayText;
    for (int i = 0; i <= data.size() - 8; i += 8) {
        double value;
        memcpy(&value, data.constData() + i, sizeof(double));
        displayText += QString("%1 ").arg(value);
    }
    return displayText;
}

void MainWindow::on_toFloat_clicked()
{
    if (!floatMode && !ui->dataDisplay->document()->isEmpty())
    {
        const QByteArray &data = calibrationData[index];
        ui->dataDisplay->clear();
        ui->dataDisplay->setText(binToFloat(data));
    }
    floatMode = true;
    ui->toDouble->setChecked(false);
}

void MainWindow::on_toDouble_clicked()
{
    if (floatMode && !ui->dataDisplay->document()->isEmpty())
    {
        const QByteArray &data = calibrationData[index];
        ui->dataDisplay->clear();
        ui->dataDisplay->setText(binToDouble(data));
    }
    floatMode = false;
    ui->toFloat->setChecked(false);
}

void MainWindow::on_showChartButton_clicked()
{
    QString displayText = ui->dataDisplay->toPlainText();
    if (displayText.isEmpty()) {
        QMessageBox::warning(this, tr("Warning"), tr("No data to plot."));
        return;
    }

    PlotDialog *plotDialog = new PlotDialog(displayText, this);
    plotDialog->exec();
    delete plotDialog;
}

void MainWindow::updateCalibrationData(int arrayIndex, int elementIndex, float k1, float k2)
{
    if (arrayIndex < 0 || arrayIndex >= calibrationData.size()) {
        return;
    }

    QByteArray &data = calibrationData[arrayIndex];
    int totalElements = data.size() / sizeof(float);
    int halfSize = totalElements / 2;

    if (elementIndex < 0 || elementIndex >= halfSize) {
        QMessageBox::warning(this, tr("Warning"), tr("Invalid element index."));
        return;
    }

    // Всегда обновляем в формате float
    if (elementIndex * sizeof(float) < data.size()) {
        memcpy(data.data() + elementIndex * sizeof(float), &k1, sizeof(float));
    }
    if ((halfSize + elementIndex) * sizeof(float) < data.size()) {
        memcpy(data.data() + (halfSize + elementIndex) * sizeof(float), &k2, sizeof(float));
    }

    displayCalibrationData(arrayIndex);
}

void MainWindow::on_setValueButton_clicked()
{
    if (index < 0 || index >= calibrationData.size()) {
        QMessageBox::warning(this, tr("Warning"), tr("No calibration data selected."));
        return;
    }

    // Получаем выделенный текст или позицию курсора из dataDisplay
    int selectedIndex = -1;
    QTextCursor cursor = ui->dataDisplay->textCursor();
    QString selectedText = cursor.selectedText();

    if (!selectedText.isEmpty()) {
        int selectionStart = cursor.selectionStart();
        QString textBeforeSelection = ui->dataDisplay->toPlainText().left(selectionStart);
        QStringList valuesBefore = textBeforeSelection.split(" ", Qt::SkipEmptyParts);
        selectedIndex = valuesBefore.size();
        // Корректируем индекс для второй половины, если необходимо
        int totalElements = floatMode ? (calibrationData[index].size() / sizeof(float)) : (calibrationData[index].size() / sizeof(double));
        int halfSize = totalElements / 2;
        if (selectedIndex >= halfSize) {
            selectedIndex -= halfSize;
        }
    }

    SetCalibrationDialog *dialog = new SetCalibrationDialog(selectedIndex, this);
    if (dialog->exec() == QDialog::Accepted) {
        int elementIndex = dialog->getElementIndex();
        float k1 = dialog->getK1();
        float k2 = dialog->getK2();

        updateCalibrationData(index, elementIndex, k1, k2);

        if (saveCalibrationFile(file.fileName())) {
            ui->statusbar->showMessage(tr("Changes saved to file."));
        } else {
            QMessageBox::critical(this, tr("Error"), tr("Failed to save changes to file."));
        }
    }

    delete dialog;
}
