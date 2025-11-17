#include "mainwindow.h"
#include "../database/database.h"
#include "sensorwidget.h"

#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QTextEdit>
#include <QTimer>
#include <QLabel>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    m_sensorGridLayout(nullptr),
    m_refreshButton(nullptr),
    m_equipmentStatusText(nullptr),
    m_temperatureWidget(nullptr),
    m_humidityWidget(nullptr),
    m_soilMoistureWidget(nullptr),
    m_phWidget(nullptr),
    m_co2Widget(nullptr),
    m_lightWidget(nullptr),
    m_sensorUpdateTimer(nullptr),
    m_equipmentUpdateTimer(nullptr),
    m_database(nullptr)
{
    setupUI();

    // Database 싱글톤 인스턴스 참조로 할당
    m_database = &Database::instance();

    if (!m_database->connect()) {
        QMessageBox::critical(this, "DB 연결 실패", "데이터베이스 연결에 실패했습니다.");
        // 필요 시 종료 또는 다른 처리
    }

    initializeSensors();
    setupTimers();

    loadSensorDataFromDB();
    loadEquipmentStatusFromDB();
}
