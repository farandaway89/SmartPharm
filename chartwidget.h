#ifndef CHARTWIDGET_H
#define CHARTWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QDateTime>

class ChartWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ChartWidget(const QString &title, QWidget *parent = nullptr);
    void addDataPoint(const QString &seriesName, const QDateTime &time, double value);

private:
    QLabel *m_titleLabel;
    QVBoxLayout *m_layout;
};

#endif // CHARTWIDGET_H
