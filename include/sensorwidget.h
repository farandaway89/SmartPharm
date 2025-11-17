#ifndef SENSORWIDGET_H
#define SENSORWIDGET_H

#include <QFrame>
#include <QLabel>
#include <QVBoxLayout>
#include <QGraphicsDropShadowEffect>

class SensorWidget : public QFrame
{
    Q_OBJECT

public:
    explicit SensorWidget(const QString &title, const QString &value, 
                         const QString &unit, const QString &range = "", 
                         QWidget *parent = nullptr);

    // 데이터 업데이트 메서드
    void updateValue(const QString& value, const QString& status = "normal");
    double getValue() const;
    
    // 개별 설정 메서드들
    void setTitle(const QString &title);
    void setValue(const QString &value);
    void setUnit(const QString &unit);
    void setRange(const QString& range);
    void setIcon(const QString& icon);
    
    // 각 센서별 아이콘 설정 메서드
    void setTemperatureIcon();
    void setHumidityIcon();
    void setSoilMoistureIcon();
    void setPHIcon();
    void setCO2Icon();
    void setLightIcon();
    
    // 디버그용 메서드
    void debugInfo() const;

private:
    void setupUI();
    void setupStatusIndicator(QVBoxLayout *mainLayout);
    void setupIconLabel(QVBoxLayout *mainLayout);
    void setupTitleLabel(QVBoxLayout *mainLayout);
    void setupValueLabel(QVBoxLayout *mainLayout);
    void setupUnitLabel(QVBoxLayout *mainLayout);
    void setupRangeLabel(QVBoxLayout *mainLayout);
    
    void updateStatusIndicator(const QString& status);
    void setIconByTitle(const QString &title);
    QGraphicsDropShadowEffect* createDropShadow();

private:
    QLabel *m_titleLabel;
    QLabel *m_valueLabel;
    QLabel *m_unitLabel;
    QLabel *m_rangeLabel;
    QLabel *m_iconLabel;
    QLabel *m_statusIndicator;
    
    QString m_currentValue;
    QString m_currentStatus;
};

#endif // SENSORWIDGET_H
