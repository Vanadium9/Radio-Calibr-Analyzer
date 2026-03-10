#ifndef PLOTDIALOG_H
#define PLOTDIALOG_H

#include <QDialog>
#include <QString>

class QwtPlot;

class PlotDialog : public QDialog
{
    Q_OBJECT

public:
    explicit PlotDialog(const QString &dataText, QWidget *parent = nullptr);

private:
    QwtPlot *plot;
};

#endif // PLOTDIALOG_H
