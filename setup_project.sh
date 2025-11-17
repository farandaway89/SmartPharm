#!/bin/bash

echo "🏗️  SCADA 프로젝트 디렉토리 구조 설정 중..."

# 색상 정의
GREEN='\033[0;32m'
BLUE='\033[0;34m'
YELLOW='\033[1;33m'
NC='\033[0m'

# 프로젝트 루트 디렉토리
PROJECT_ROOT="$(pwd)"

echo -e "${BLUE}📁 디렉토리 구조 생성 중...${NC}"

# 필요한 디렉토리들 생성
mkdir -p src
mkdir -p include
mkdir -p resources
mkdir -p docs
mkdir -p config

echo -e "${BLUE}📋 기본 소스 파일들 생성 중...${NC}"

# main.cpp 파일 생성
cat > src/main.cpp << 'EOF'
#include "mainwindow.h"
#include <QApplication>
#include <QTextCodec>
#include <QLocale>
#include <QDebug>
#include <QDir>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    // 한글 지원을 위한 설정
    QLocale::setDefault(QLocale::Korean);
    
    // 애플리케이션 정보 설정
    app.setApplicationName("스마트팜 SCADA 시스템");
    app.setApplicationVersion("v1.1");
    app.setOrganizationName("Smart Farm Solutions");
    
    qDebug() << "Starting Smart Farm SCADA System v1.1";
    qDebug() << "Current directory:" << QDir::currentPath();
    qDebug() << "Locale:" << QLocale::system().name();
    
    try {
        // 메인 윈도우 생성 및 표시
        MainWindow window;
        window.setWindowTitle("🌾 스마트팜 SCADA 시스템 v1.1");
        window.setMinimumSize(1200, 800);
        window.resize(1400, 900);
        window.show();
        
        qDebug() << "Main window displayed successfully";
        
        return app.exec();
    } catch (const std::exception& e) {
        qCritical() << "Application error:" << e.what();
        return -1;
    }
}
EOF

# 기본 mainwindow.cpp 생성 (간단한 버전)
cat > src/mainwindow.cpp << 'EOF'
#include "mainwindow.h"
#include "sensorwidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QTextEdit>
#include <QTimer>
#include <QDebug>
#include <QDateTime>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_sensorGridLayout(nullptr)
    , m_refreshButton(nullptr)
    , m_equipmentStatusText(nullptr)
    , m_temperatureWidget(nullptr)
    , m_humidityWidget(nullptr)
    , m_soilMoistureWidget(nullptr)
    , m_phWidget(nullptr)
    , m_co2Widget(nullptr)
    , m_lightWidget(nullptr)
    , m_sensorUpdateTimer(nullptr)
    , m_equipmentUpdateTimer(nullptr)
{
    setupUI();
    initializeSensors();
    setupTimers();
    
    qDebug() << "MainWindow 초기화 완료";
}

void MainWindow::setupUI()
{
    QWidget *centralWidget = new QWidget();
    setCentralWidget(centralWidget);
    
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    
    // 헤더
    QWidget *headerWidget = new QWidget();
    headerWidget->setStyleSheet(
        "background: white; border-radius: 10px; padding: 15px;"
    );
    
    QHBoxLayout *headerLayout = new QHBoxLayout(headerWidget);
    
    QLabel *titleLabel = new QLabel("📊 실시간 대시보드");
    titleLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #2c3e50;");
    
    m_refreshButton = new QPushButton("🔄 새로고침");
    m_refreshButton->setStyleSheet(
        "QPushButton { background: #27ae60; color: white; border: none; "
        "padding: 8px 16px; border-radius: 5px; font-weight: bold; }"
        "QPushButton:hover { background: #2ecc71; }"
    );
    
    connect(m_refreshButton, &QPushButton::clicked, this, &MainWindow::refreshData);
    
    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();
    headerLayout->addWidget(m_refreshButton);
    
    // 센서 그리드
    QWidget *sensorContainer = new QWidget();
    m_sensorGridLayout = new QGridLayout(sensorContainer);
    m_sensorGridLayout->setSpacing(15);
    
    // 장비 상태
    QWidget *equipmentWidget = new QWidget();
    equipmentWidget->setStyleSheet(
        "background: white; border-radius: 10px; padding: 20px;"
    );
    
    QVBoxLayout *equipmentLayout = new QVBoxLayout(equipmentWidget);
    
    QLabel *equipmentTitle = new QLabel("⚡ 장비 상태");
    equipmentTitle->setStyleSheet("font-size: 16px; font-weight: bold; color: #2c3e50;");
    
    m_equipmentStatusText = new QTextEdit();
    m_equipmentStatusText->setMaximumHeight(150);
    m_equipmentStatusText->setStyleSheet(
        "background: #f8f9fa; border: 1px solid #e0e0e0; "
        "border-radius: 8px; padding: 10px; font-family: monospace;"
    );
    m_equipmentStatusText->setReadOnly(true);
    
    equipmentLayout->addWidget(equipmentTitle);
    equipmentLayout->addWidget(m_equipmentStatusText);
    
    // 레이아웃에 추가
    mainLayout->addWidget(headerWidget);
    mainLayout->addWidget(sensorContainer);
    mainLayout->addWidget(equipmentWidget);
    mainLayout->addStretch();
}

void MainWindow::initializeSensors()
{
    m_temperatureWidget = new SensorWidget("온도", "24.4", "°C", "22-26°C");
    m_humidityWidget = new SensorWidget("습도", "68", "%", "60-80%");
    m_soilMoistureWidget = new SensorWidget("토양수분", "45", "%", "40-60%");
    m_phWidget = new SensorWidget("pH", "6.2", "", "6.0-6.5");
    m_co2Widget = new SensorWidget("CO₂", "386", "ppm", "300-400ppm");
    m_lightWidget = new SensorWidget("조도", "44", "k lux", "40-50k lux");
    
    // 그리드에 배치
    m_sensorGridLayout->addWidget(m_temperatureWidget, 0, 0);
    m_sensorGridLayout->addWidget(m_humidityWidget, 0, 1);
    m_sensorGridLayout->addWidget(m_soilMoistureWidget, 0, 2);
    m_sensorGridLayout->addWidget(m_phWidget, 1, 0);
    m_sensorGridLayout->addWidget(m_co2Widget, 1, 1);
    m_sensorGridLayout->addWidget(m_lightWidget, 1, 2);
    
    qDebug() << "센서 위젯 초기화 완료";
}

void MainWindow::setupTimers()
{
    m_sensorUpdateTimer = new QTimer(this);
    connect(m_sensorUpdateTimer, &QTimer::timeout, this, &MainWindow::updateSensorData);
    m_sensorUpdateTimer->start(5000);
    
    m_equipmentUpdateTimer = new QTimer(this);
    connect(m_equipmentUpdateTimer, &QTimer::timeout, this, &MainWindow::updateEquipmentStatus);
    m_equipmentUpdateTimer->start(3000);
}

void MainWindow::updateSensorData()
{
    static double temp = 24.4, humidity = 68.0, soil = 45.0;
    static double ph = 6.2, co2 = 386.0, light = 44.0;
    
    // 간단한 시뮬레이션
    temp += (qrand() % 21 - 10) * 0.1;
    humidity += (qrand() % 21 - 10) * 0.5;
    soil += (qrand() % 21 - 10) * 0.3;
    ph += (qrand() % 21 - 10) * 0.02;
    co2 += (qrand() % 21 - 10) * 1.0;
    light += (qrand() % 21 - 10) * 0.5;
    
    // 범위 제한
    temp = qBound(20.0, temp, 30.0);
    humidity = qBound(50.0, humidity, 85.0);
    soil = qBound(30.0, soil, 70.0);
    ph = qBound(5.5, ph, 7.5);
    co2 = qBound(300.0, co2, 500.0);
    light = qBound(35.0, light, 55.0);
    
    // 위젯 업데이트
    if (m_temperatureWidget) {
        m_temperatureWidget->updateValue(QString::number(temp, 'f', 1));
    }
    if (m_humidityWidget) {
        m_humidityWidget->updateValue(QString::number(humidity, 'f', 0));
    }
    if (m_soilMoistureWidget) {
        m_soilMoistureWidget->updateValue(QString::number(soil, 'f', 0));
    }
    if (m_phWidget) {
        m_phWidget->updateValue(QString::number(ph, 'f', 1));
    }
    if (m_co2Widget) {
        m_co2Widget->updateValue(QString::number(co2, 'f', 0));
    }
    if (m_lightWidget) {
        m_lightWidget->updateValue(QString::number(light, 'f', 0));
    }
}

void MainWindow::updateEquipmentStatus()
{
    if (!m_equipmentStatusText) return;
    
    QString timeStr = QDateTime::currentDateTime().toString("hh:mm:ss");
    QString status = QString("[%1] 시스템 상태 업데이트\n").arg(timeStr);
    status += "💦 급수 펌프: ✅ 정상 작동 중\n";
    status += "🌪️ 환기팬: 🔄 자동 모드\n";
    status += "🔥 히터: ⭕ 대기 중\n";
    status += "💡 LED 조명: ✅ 85% 출력\n";
    status += QString("📊 총 소비전력: %1W\n").arg(250 + qrand() % 100);
    
    m_equipmentStatusText->clear();
    m_equipmentStatusText->append(status);
}

void MainWindow::refreshData()
{
    qDebug() << "수동 새로고침 실행";
    updateSensorData();
    updateEquipmentStatus();
    
    m_refreshButton->setText("✅ 완료");
    QTimer::singleShot(1000, [this]() {
        m_refreshButton->setText("🔄 새로고침");
    });
}

MainWindow::~MainWindow()
{
    qDebug() << "MainWindow 소멸";
}
EOF

# 기본 헤더 파일들도 생성
cat > include/mainwindow.h << 'EOF'
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QGridLayout;
class QPushButton;
class QTextEdit;
class QTimer;
class SensorWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void updateSensorData();
    void updateEquipmentStatus();
    void refreshData();

private:
    void setupUI();
    void initializeSensors();
    void setupTimers();

private:
    QGridLayout *m_sensorGridLayout;
    QPushButton *m_refreshButton;
    QTextEdit *m_equipmentStatusText;
    
    SensorWidget *m_temperatureWidget;
    SensorWidget *m_humidityWidget;
    SensorWidget *m_soilMoistureWidget;
    SensorWidget *m_phWidget;
    SensorWidget *m_co2Widget;
    SensorWidget *m_lightWidget;
    
    QTimer *m_sensorUpdateTimer;
    QTimer *m_equipmentUpdateTimer;
};

#endif // MAINWINDOW_H
EOF

echo -e "${GREEN}✅ 프로젝트 구조 설정 완료${NC}"
echo -e "${YELLOW}📝 다음 단계:${NC}"
echo "1. sensorwidget.cpp와 sensorwidget.h 파일을 적절한 위치에 복사"
echo "2. ./build.sh 실행하여 빌드"
echo "3. ./build/SCADA_Application 실행"

echo -e "${BLUE}📁 생성된 디렉토리 구조:${NC}"
tree -L 2 2>/dev/null || find . -type d -not -path './.*' | head -10
