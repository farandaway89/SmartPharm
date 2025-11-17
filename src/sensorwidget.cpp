#include "sensorwidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QDebug>
#include <QPainter>
#include <QFont>
#include <QFontMetrics>

SensorWidget::SensorWidget(const QString &title, const QString &value, 
                          const QString &unit, const QString &range, QWidget *parent)
    : QFrame(parent)
    , m_currentValue(value)
    , m_currentStatus("normal")
{
    setupUI();
    
    setTitle(title);
    setValue(value);
    setUnit(unit);
    setRange(range);
    setIconByTitle(title);
    
    qDebug() << "SensorWidget created:" << title << value << unit << range;
}

void SensorWidget::setupUI()
{
    // HTML과 동일한 크기 설정 (더 작게)
    setFixedSize(280, 180);
    
    // HTML과 정확히 동일한 스타일
    setStyleSheet(
        "SensorWidget {"
        "   background: white;"
        "   border: 1px solid #e3f2fd;"
        "   border-radius: 12px;"
        "   margin: 3px;"
        "}"
        "QLabel {"
        "   border: none;"
        "   background: transparent;"
        "}"
    );
    
    // 그림자 효과
    setGraphicsEffect(createDropShadow());
    
    // 메인 레이아웃 - HTML과 동일한 패딩
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(15, 15, 15, 15);
    mainLayout->setSpacing(5);
    
    // 상태 표시기 (오른쪽 상단)
    setupStatusIndicator(mainLayout);
    
    // 아이콘
    setupIconLabel(mainLayout);
    
    // 타이틀
    setupTitleLabel(mainLayout);
    
    // 값 (가장 중요)
    setupValueLabel(mainLayout);
    
    // 단위
    setupUnitLabel(mainLayout);
    
    // 목표 범위
    setupRangeLabel(mainLayout);
    
    mainLayout->addStretch();
}

void SensorWidget::setupStatusIndicator(QVBoxLayout *mainLayout)
{
    QHBoxLayout *statusLayout = new QHBoxLayout();
    statusLayout->addStretch();
    
    m_statusIndicator = new QLabel();
    m_statusIndicator->setFixedSize(12, 12);
    m_statusIndicator->setStyleSheet(
        "background-color: #27ae60;"
        "border-radius: 6px;"
        "border: none;"
    );
    
    statusLayout->addWidget(m_statusIndicator);
    statusLayout->setContentsMargins(0, 0, 0, 5);
    mainLayout->addLayout(statusLayout);
}

void SensorWidget::setupIconLabel(QVBoxLayout *mainLayout)
{
    m_iconLabel = new QLabel();
    m_iconLabel->setAlignment(Qt::AlignCenter);
    
    // HTML과 동일한 아이콘 크기
    QFont iconFont;
    iconFont.setPointSize(28);
    iconFont.setFamily("Segoe UI Emoji, Apple Color Emoji, Noto Color Emoji");
    m_iconLabel->setFont(iconFont);
    
    m_iconLabel->setStyleSheet(
        "color: #666666;"
        "margin: 8px 0px 5px 0px;"
        "border: none;"
    );
    
    m_iconLabel->setText("📊");
    mainLayout->addWidget(m_iconLabel);
}

void SensorWidget::setupTitleLabel(QVBoxLayout *mainLayout)
{
    m_titleLabel = new QLabel();
    m_titleLabel->setAlignment(Qt::AlignCenter);
    
    // HTML과 동일한 작은 회색 텍스트
    QFont titleFont;
    titleFont.setPointSize(11);
    titleFont.setWeight(QFont::Normal);
    m_titleLabel->setFont(titleFont);
    
    m_titleLabel->setStyleSheet(
        "color: #777777;"
        "margin: 2px 0px 5px 0px;"
        "border: none;"
    );
    
    mainLayout->addWidget(m_titleLabel);
}

void SensorWidget::setupValueLabel(QVBoxLayout *mainLayout)
{
    m_valueLabel = new QLabel();
    m_valueLabel->setAlignment(Qt::AlignCenter);
    
    // HTML과 동일한 큰 파란색 값
    QFont valueFont;
    valueFont.setPointSize(32); // HTML과 비슷한 크기
    valueFont.setWeight(QFont::Bold);
    m_valueLabel->setFont(valueFont);
    
    m_valueLabel->setStyleSheet(
        "color: #2196F3;"  // HTML과 동일한 파란색
        "margin: 3px 0px 2px 0px;"
        "border: none;"
    );
    
    m_valueLabel->setText("--");
    mainLayout->addWidget(m_valueLabel);
}

void SensorWidget::setupUnitLabel(QVBoxLayout *mainLayout)
{
    m_unitLabel = new QLabel();
    m_unitLabel->setAlignment(Qt::AlignCenter);
    
    // HTML과 동일한 단위 표시
    QFont unitFont;
    unitFont.setPointSize(14);
    unitFont.setWeight(QFont::Normal);
    m_unitLabel->setFont(unitFont);
    
    m_unitLabel->setStyleSheet(
        "color: #777777;"
        "margin: 0px 0px 8px 0px;"
        "border: none;"
    );
    
    mainLayout->addWidget(m_unitLabel);
}

void SensorWidget::setupRangeLabel(QVBoxLayout *mainLayout)
{
    m_rangeLabel = new QLabel();
    m_rangeLabel->setAlignment(Qt::AlignCenter);
    
    // HTML과 동일한 작은 회색 배경의 목표 범위
    QFont rangeFont;
    rangeFont.setPointSize(10);
    rangeFont.setWeight(QFont::Normal);
    m_rangeLabel->setFont(rangeFont);
    
    m_rangeLabel->setStyleSheet(
        "color: #999999;"
        "background-color: #f0f0f0;"
        "border-radius: 8px;"
        "padding: 4px 8px;"
        "margin: 0px 15px;"
        "border: none;"
    );
    
    mainLayout->addWidget(m_rangeLabel);
}

QGraphicsDropShadowEffect* SensorWidget::createDropShadow()
{
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect();
    shadow->setBlurRadius(8);
    shadow->setColor(QColor(0, 0, 0, 15));
    shadow->setOffset(0, 2);
    return shadow;
}

void SensorWidget::setTitle(const QString &title)
{
    if (m_titleLabel) {
        m_titleLabel->setText(title);
    }
}

void SensorWidget::setValue(const QString &value)
{
    m_currentValue = value;
    if (m_valueLabel) {
        m_valueLabel->setText(value);
    }
}

void SensorWidget::setUnit(const QString &unit)
{
    if (m_unitLabel) {
        m_unitLabel->setText(unit);
    }
}

void SensorWidget::setRange(const QString &range)
{
    if (m_rangeLabel) {
        QString displayText = range.isEmpty() ? "" : "목표: " + range;
        m_rangeLabel->setText(displayText);
        m_rangeLabel->setVisible(!range.isEmpty());
    }
}

void SensorWidget::setIconByTitle(const QString &title)
{
    QString icon = "📊";
    
    if (title.contains("온도")) {
        icon = "🌡️";
    } else if (title.contains("습도")) {
        icon = "💧";
    } else if (title.contains("토양수분")) {
        icon = "🌱";
    } else if (title.contains("pH")) {
        icon = "⚗️";
    } else if (title.contains("CO2") || title.contains("CO₂")) {
        icon = "🍃";
    } else if (title.contains("조도")) {
        icon = "☀️";
    }
    
    setIcon(icon);
}

void SensorWidget::updateValue(const QString& value, const QString& status)
{
    setValue(value);
    m_currentStatus = status;
    updateStatusIndicator(status);
    update();
}

void SensorWidget::updateStatusIndicator(const QString& status)
{
    if (!m_statusIndicator) return;
    
    QString color = "#27ae60";  // 정상 - 녹색 (HTML과 동일)
    
    if (status == "warning") {
        color = "#f39c12";      // 경고 - 주황색
    } else if (status == "critical" || status == "danger") {
        color = "#e74c3c";      // 위험 - 빨간색
    }
    
    m_statusIndicator->setStyleSheet(
        QString("background-color: %1; border-radius: 6px; border: none;").arg(color)
    );
}

double SensorWidget::getValue() const
{
    bool ok;
    double val = m_currentValue.toDouble(&ok);
    return ok ? val : 0.0;
}

void SensorWidget::setIcon(const QString& icon)
{
    if (m_iconLabel) {
        m_iconLabel->setText(icon);
    }
}

void SensorWidget::setTemperatureIcon() { setIcon("🌡️"); }
void SensorWidget::setHumidityIcon() { setIcon("💧"); }
void SensorWidget::setSoilMoistureIcon() { setIcon("🌱"); }
void SensorWidget::setPHIcon() { setIcon("⚗️"); }
void SensorWidget::setCO2Icon() { setIcon("🍃"); }
void SensorWidget::setLightIcon() { setIcon("☀️"); }

void SensorWidget::debugInfo() const
{
    qDebug() << "=== SensorWidget Debug Info ===";
    qDebug() << "Current Value:" << m_currentValue;
    qDebug() << "Current Status:" << m_currentStatus;
    if (m_titleLabel) qDebug() << "Title:" << m_titleLabel->text();
    if (m_valueLabel) qDebug() << "Value Label:" << m_valueLabel->text();
    if (m_unitLabel) qDebug() << "Unit:" << m_unitLabel->text();
    if (m_rangeLabel) qDebug() << "Range:" << m_rangeLabel->text();
    qDebug() << "Widget size:" << size();
    qDebug() << "================================";
}
