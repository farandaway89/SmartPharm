#ifndef DATABASE_H
#define DATABASE_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QTimer>
#include <QMutex>
#include <QVariantMap>
#include <QDateTime>

class Database : public QObject
{
    Q_OBJECT

public:
    static Database& instance();
    
    bool initialize();
    void cleanup();
    
    // 센서 데이터 관련
    bool insertSensorData(int sensorId, double value);
    QList<QVariantMap> getSensorData(int sensorId, const QDateTime& from, const QDateTime& to);
    QList<QVariantMap> getLatestSensorData();
    
    // 장비 제어 관련
    bool updateEquipmentStatus(int equipmentId, const QString& status, bool autoMode = false);
    QList<QVariantMap> getEquipmentStatus();
    bool insertControlLog(int equipmentId, int userId, const QString& action);
    QList<QVariantMap> getControlLogs(int limit = 50);
    
    // 작물 설정 관련
    bool updateCropSettings(const QString& cropName, double tempMin, double tempMax, 
                           double humidityMin, double humidityMax, double soilMoistureMin);
    QVariantMap getCropSettings(const QString& cropName);
    QStringList getCropList();
    
    // 사용자 관리
    bool authenticateUser(const QString& username, const QString& password);
    QVariantMap getUserInfo(const QString& username);
    
    // 알림 관리
    bool insertNotification(int userId, const QString& type, const QString& message);
    QList<QVariantMap> getNotifications(int userId, int limit = 10);
    
    // 통계 및 분석
    QVariantMap getDailyStatistics(const QDate& date);
    QList<QVariantMap> getSensorTrends(int sensorId, const QString& period);
    
    // JOIN 쿼리 예제들
    QList<QVariantMap> getSensorDataWithInfo();  // sensors + sensor_data JOIN
    QList<QVariantMap> getControlLogsWithUserInfo();  // control_logs + users + equipment JOIN
    QList<QVariantMap> getEquipmentWithLastControl();  // equipment + control_logs JOIN

private:
    explicit Database(QObject *parent = nullptr);
    ~Database();
    
    bool createTables();
    bool insertDefaultData();
    bool testConnection();
    
    QSqlDatabase m_db;
    QMutex m_mutex;
    
    static Database* m_instance;

public slots:
    void connectionCheck();

signals:
    void dataUpdated();
    void connectionStatusChanged(bool connected);
};

#endif // DATABASE_H
