#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "../database/database.h"

QT_BEGIN_NAMESPACE
class QGridLayout;
class QVBoxLayout;
class QHBoxLayout;
class QPushButton;
class QTextEdit;
class QTimer;
class QLabel;
class QWidget;
QT_END_NAMESPACE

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
    void setupHeaderSection(QVBoxLayout *contentLayout);
    void setupSensorGridSection(QVBoxLayout *contentLayout);
    void setupEquipmentStatusSection(QVBoxLayout *contentLayout);
    void initializeSensors();
    void setupTimers();
    void loadSensorDataFromDB();
    void loadEquipmentStatusFromDB();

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

    Database *m_database;
};

#endif // MAINWINDOW_H
