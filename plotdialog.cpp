#include "plotdialog.h"
#include <QVBoxLayout>
#include <QMessageBox>
#include <qwt_plot.h>
#include <qwt_plot_grid.h>
#include <qwt_plot_curve.h>
#include <qwt_symbol.h>
#include <qwt_plot_magnifier.h>
#include <qwt_plot_panner.h>
#include <qwt_plot_picker.h>
#include <qwt_picker_machine.h>
#include <qwt_scale_engine.h>

PlotDialog::PlotDialog(const QString &dataText, QWidget *parent)
    : QDialog(parent)
{
    // Устанавливаем заголовок окна
    setWindowTitle(tr("Calibration Data Plot"));
    setModal(true);
    resize(800, 600);

    // Создаем Qwt график
    plot = new QwtPlot(this);
    plot->setTitle("Calibration Data Curve");
    plot->setAxisTitle(QwtPlot::xBottom, "Index");
    plot->setAxisTitle(QwtPlot::yLeft, "Value");

    // Добавляем сетку
    QwtPlotGrid *grid = new QwtPlotGrid();
    grid->enableXMin(true);
    grid->enableYMin(true);
    grid->setMajorPen(QPen(Qt::lightGray, 0, Qt::DotLine));
    grid->setMinorPen(QPen(Qt::lightGray, 0, Qt::DotLine));
    grid->attach(plot);

    // Подготавливаем данные для графика
    QVector<double> xData, yData;
    QStringList values = dataText.split(" ", Qt::SkipEmptyParts);

    // Парсим значения из dataText
    for (int i = 0; i < values.size(); ++i) {
        bool ok;
        double value = values[i].toDouble(&ok);
        if (ok) {
            xData.append(i);
            yData.append(value);
        }
    }

    // Проверяем, есть ли валидные данные для построения
    if (xData.isEmpty()) {
        QMessageBox::warning(this, tr("Warning"), tr("No data to plot."));
        reject();
        return;
    }

    // Создаем кривую
    QwtPlotCurve *curve = new QwtPlotCurve("Calibration Data");
    curve->setSamples(xData.constData(), yData.constData(), xData.size());

    // Стилизуем кривую
    curve->setPen(QPen(Qt::blue, 2));
    curve->setStyle(QwtPlotCurve::Lines);

    // Добавляем символы для точек данных
    QwtSymbol *symbol = new QwtSymbol();
    symbol->setStyle(QwtSymbol::Ellipse);
    symbol->setSize(4);
    symbol->setPen(QPen(Qt::darkBlue));
    symbol->setBrush(QBrush(Qt::blue));
    curve->setSymbol(symbol);

    curve->attach(plot);

    // Включаем масштабирование и перемещение
    (void)new QwtPlotMagnifier(plot->canvas());
    (void)new QwtPlotPanner(plot->canvas());

    // Добавляем возможность выбора точек
    QwtPlotPicker *picker = new QwtPlotPicker(plot->canvas());
    picker->setStateMachine(new QwtPickerDragPointMachine());
    picker->setRubberBand(QwtPicker::NoRubberBand);
    picker->setTrackerMode(QwtPicker::AlwaysOn);

    // Макет для окна
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(plot);
    setLayout(layout);

    // Автоматическое масштабирование осей
    plot->setAxisAutoScale(QwtPlot::xBottom);
    plot->setAxisAutoScale(QwtPlot::yLeft);
    plot->replot();
}
