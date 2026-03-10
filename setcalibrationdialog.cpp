#include "setcalibrationdialog.h"
#include "ui_setcalibrationdialog.h"
#include <QMessageBox>
#include <QIntValidator>
#include <QDoubleValidator>
#include <QDialogButtonBox>

SetCalibrationDialog::SetCalibrationDialog(int initialIndex, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SetCalibrationDialog)
{
    ui->setupUi(this);

    // Set validators
    ui->indexEdit->setValidator(new QIntValidator(0, INT_MAX, this));
    ui->k1Edit->setValidator(new QDoubleValidator(this));
    ui->k2Edit->setValidator(new QDoubleValidator(this));

    // Set initial index if valid
    if (initialIndex >= 0) {
        ui->indexEdit->setText(QString::number(initialIndex));
    }

    // Connect buttons
    connect(ui->buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(ui->buttonBox, &QDialogButtonBox::accepted, this, [=]() {
        bool ok;
        int elementIndex = ui->indexEdit->text().toInt(&ok);
        if (!ok) {
            QMessageBox::warning(this, tr("Warning"), tr("Invalid index."));
            return;
        }

        float k1 = ui->k1Edit->text().replace(',', '.').toFloat(&ok);
        qDebug() << k1;
        if (!ok) {
            QMessageBox::warning(this, tr("Warning"), tr("Invalid K1 value."));
            return;
        }

        float k2 = ui->k2Edit->text().replace(',', '.').toFloat(&ok);
        qDebug() << k2;
        if (!ok) {
            QMessageBox::warning(this, tr("Warning"), tr("Invalid K2 value."));
            return;
        }

        accept();
    });
}

SetCalibrationDialog::~SetCalibrationDialog()
{
    delete ui;
}

int SetCalibrationDialog::getElementIndex() const
{
    return ui->indexEdit->text().toInt();
}

float SetCalibrationDialog::getK1() const
{
    return ui->k1Edit->text().replace(',', '.').toFloat();
}

float SetCalibrationDialog::getK2() const
{
    return ui->k2Edit->text().replace(',', '.').toFloat();
}
