#include "chartwidget.h"

ChartWidget::ChartWidget(const QString &title, QWidget *parent)
    : QWidget(parent)
{
    m_layout = new QVBoxLayout(this);
    m_titleLabel = new QLabel(title);
    m_titleLabel->setStyleSheet("font-weight: bold; font-size: 14px;");
    
    QLabel *chartArea = new QLabel("📊 실시간 차트 구현 예정 - 고급 데이터 시각화 기능");
    chartArea->setMinimumHeight(300);
    chartArea->setStyleSheet("background-color: lightgray; border: 1px solid gray;");
    chartArea->setAlignment(Qt::AlignCenter);
    
    m_layout->addWidget(m_titleLabel);
    m_layout->addWidget(chartArea);
}

void ChartWidget::addDataPoint(const QString &seriesName, const QDateTime &time, double value)
{
    // 임시 구현 - 나중에 실제 차트 기능 추가
    Q_UNUSED(seriesName)
    Q_UNUSED(time)
    Q_UNUSED(value)
}
