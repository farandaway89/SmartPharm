#include "database.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QCryptographicHash>
#include <QDateTime>
#include <QTimer>

Database* Database::m_instance = nullptr;

Database& Database::instance()
{
    if (!m_instance) {
        m_instance = new Database();
    }
    return *m_instance;
}

Database::Database(QObject *parent)
    : QObject(parent)
{
    // 연결 상태 체크 타이머
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &Database::connectionCheck);
    timer->start(30000); // 30초마다 체크
}

Database::~Database()
{
    cleanup();
}

bool Database::initialize()
{
    QMutexLocker locker(&m_mutex);
    
    // MySQL 데이터베이스 연결
    m_db = QSqlDatabase::addDatabase("QMYSQL");
    m_db.setHostName("localhost");
    m_db.setDatabaseName("scada_system");
    m_db.setUserName("root");  // 실제 환경에서는 설정 파일에서 읽기
    m_db.setPassword("1234");  // 실제 환경에서는 암호화된 비밀번호 사용
    m_db.setPort(3306);
    
    if (!m_db.open()) {
        qCritical() << "데이터베이스 연결 실패:" << m_db.lastError().text();
        return false;
    }
    
    qDebug() << "MySQL 데이터베이스 연결 성공";
    
    // 테이블 생성
    if (!createTables()) {
        qCritical() << "테이블 생성 실패";
        return false;
    }
    
    // 기본 데이터 삽입
    if (!insertDefaultData()) {
        qWarning() << "기본 데이터 삽입 실패";
    }
    
    emit connectionStatusChanged(true);
    return true;
}

bool Database::createTables()
{
    return true; // 테이블은 schema.sql로 이미 생성됨
}

bool Database::insertDefaultData()
{
    QSqlQuery query(m_db);
    
    // 기본 사용자 생성 (admin)
    QString hashedPassword = QCryptographicHash::hash("admin123", QCryptographicHash::Sha256).toHex();
    query.prepare(R"(
        INSERT IGNORE INTO users (username, password, role, email) 
        VALUES ('admin', ?, 'admin', 'admin@smartfarm.com')
    )");
    query.addBindValue(hashedPassword);
    query.exec();
    
    // 농부 사용자 생성
    hashedPassword = QCryptographicHash::hash("farmer123", QCryptographicHash::Sha256).toHex();
    query.prepare(R"(
        INSERT IGNORE INTO users (username, password, role, email) 
        VALUES ('김농부', ?, 'manager', 'farmer@smartfarm.com')
    )");
    query.addBindValue(hashedPassword);
    query.exec();
    
    // 센서 생성
    QStringList sensorQueries = {
        "INSERT IGNORE INTO sensors (sensor_type, location, min_value, max_value, unit) VALUES ('temperature', '구역 A', 0, 50, '°C')",
        "INSERT IGNORE INTO sensors (sensor_type, location, min_value, max_value, unit) VALUES ('humidity', '구역 A', 0, 100, '%')",
        "INSERT IGNORE INTO sensors (sensor_type, location, min_value, max_value, unit) VALUES ('soil_moisture', '구역 A', 0, 100, '%')",
        "INSERT IGNORE INTO sensors (sensor_type, location, min_value, max_value, unit) VALUES ('ph', '구역 A', 0, 14, '')",
        "INSERT IGNORE INTO sensors (sensor_type, location, min_value, max_value, unit) VALUES ('co2', '구역 A', 0, 2000, 'ppm')",
        "INSERT IGNORE INTO sensors (sensor_type, location, min_value, max_value, unit) VALUES ('light', '구역 A', 0, 100, 'k lux')"
    };
    
    for (const QString& sql : sensorQueries) {
        if (!query.exec(sql)) {
            qWarning() << "센서 삽입 실패:" << query.lastError().text();
        }
    }
    
    // 장비 생성
    QStringList equipmentQueries = {
        "INSERT IGNORE INTO equipment (equipment_type, equipment_name, location) VALUES ('pump', '급수 펌프 #1', '구역 A')",
        "INSERT IGNORE INTO equipment (equipment_type, equipment_name, location) VALUES ('fan', '환기팬 #1', '구역 A')",
        "INSERT IGNORE INTO equipment (equipment_type, equipment_name, location) VALUES ('heater', '가온 히터', '구역 A')",
        "INSERT IGNORE INTO equipment (equipment_type, equipment_name, location) VALUES ('led', 'LED 조명', '구역 A')"
    };
    
    for (const QString& sql : equipmentQueries) {
        if (!query.exec(sql)) {
            qWarning() << "장비 삽입 실패:" << query.lastError().text();
        }
    }
    
    // 작물 설정
    QStringList cropQueries = {
        "INSERT IGNORE INTO crop_settings (crop_name, temp_min, temp_max, humidity_min, humidity_max, soil_moisture_min, ph_min, ph_max) VALUES ('토마토', 22.0, 26.0, 60.0, 80.0, 40.0, 6.0, 6.5)",
        "INSERT IGNORE INTO crop_settings (crop_name, temp_min, temp_max, humidity_min, humidity_max, soil_moisture_min, ph_min, ph_max) VALUES ('상추', 18.0, 24.0, 65.0, 85.0, 45.0, 6.2, 7.0)",
        "INSERT IGNORE INTO crop_settings (crop_name, temp_min, temp_max, humidity_min, humidity_max, soil_moisture_min, ph_min, ph_max) VALUES ('파프리카', 24.0, 28.0, 60.0, 75.0, 50.0, 6.0, 6.8)",
        "INSERT IGNORE INTO crop_settings (crop_name, temp_min, temp_max, humidity_min, humidity_max, soil_moisture_min, ph_min, ph_max) VALUES ('오이', 20.0, 25.0, 70.0, 90.0, 55.0, 5.8, 6.5)"
    };
    
    for (const QString& sql : cropQueries) {
        if (!query.exec(sql)) {
            qWarning() << "작물 설정 삽입 실패:" << query.lastError().text();
        }
    }
    
    qDebug() << "기본 데이터 삽입 완료";
    return true;
}

// bool Database::insertSensorData(int sensorId, double value)
// {
//     QMutexLocker locker(&m_mutex);
//     
//     QSqlQuery query(m_db);
//     query.prepare(R"(
//         INSERT INTO sensor_data (sensor_id, value, status) 
//         VALUES (?, ?, ?)
//     )");
//     
//     query.addBindValue(sensorId);
//     query.addBindValue(value);
//     
//     // 상태 결정 (간단한 로직)
//     QString status = "normal";
//     if (sensorId == 1) { // 온도
//         if (value < 18 || value > 30) status = "warning";
//         if (value < 10 || value > 35) status = "critical";
//     } else if (sensorId == 3) { // 토양수분
//         if (value < 30) status = "warning";
//         if (value < 20) status = "critical";
//     }
//     
//     query.addBindValue(status);
//     
//     if (!query.exec()) {
//         qWarning() << "센서 데이터 삽입 실패:" << query.lastError().text();
//         return false;
//     }
//     
//     emit dataUpdated();
//     return true;
// }

QList<QVariantMap> Database::getLatestSensorData()
{
    QMutexLocker locker(&m_mutex);
    QList<QVariantMap> result;
    
    QSqlQuery query(m_db);
    // JOIN 쿼리: sensors와 sensor_data 조인하여 최신 데이터 가져오기
    if (!query.exec(R"(
        SELECT s.sensor_id, s.sensor_type, s.location, s.unit,
               sd.value, sd.status, sd.timestamp
        FROM sensors s
        LEFT JOIN (
            SELECT sensor_id, value, status, timestamp,
                   ROW_NUMBER() OVER (PARTITION BY sensor_id ORDER BY timestamp DESC) as rn
            FROM sensor_data
        ) sd ON s.sensor_id = sd.sensor_id AND sd.rn = 1
        WHERE s.is_active = TRUE
        ORDER BY s.sensor_id
    )")) {
        qWarning() << "최신 센서 데이터 조회 실패:" << query.lastError().text();
        return result;
    }
    
    while (query.next()) {
        QVariantMap data;
        data["sensor_id"] = query.value("sensor_id");
        data["sensor_type"] = query.value("sensor_type");
        data["location"] = query.value("location");
        data["unit"] = query.value("unit");
        data["value"] = query.value("value");
        data["status"] = query.value("status");
        data["timestamp"] = query.value("timestamp");
        result.append(data);
    }
    
    return result;
}

QList<QVariantMap> Database::getControlLogsWithUserInfo()
{
    QMutexLocker locker(&m_mutex);
    QList<QVariantMap> result;
    
    QSqlQuery query(m_db);
    // 3-way JOIN: control_logs + users + equipment
    if (!query.exec(R"(
        SELECT cl.log_id, cl.action, cl.previous_status, cl.reason, cl.timestamp,
               u.username, u.role,
               e.equipment_name, e.equipment_type, e.location
        FROM control_logs cl
        LEFT JOIN users u ON cl.user_id = u.user_id
        INNER JOIN equipment e ON cl.equipment_id = e.equipment_id
        ORDER BY cl.timestamp DESC
        LIMIT 50
    )")) {
        qWarning() << "제어 로그 조회 실패:" << query.lastError().text();
        return result;
    }
    
    while (query.next()) {
        QVariantMap data;
        data["log_id"] = query.value("log_id");
        data["action"] = query.value("action");
        data["previous_status"] = query.value("previous_status");
        data["reason"] = query.value("reason");
        data["timestamp"] = query.value("timestamp");
        data["username"] = query.value("username");
        data["role"] = query.value("role");
        data["equipment_name"] = query.value("equipment_name");
        data["equipment_type"] = query.value("equipment_type");
        data["location"] = query.value("location");
        result.append(data);
    }
    
    return result;
}

bool Database::updateEquipmentStatus(int equipmentId, const QString& status, bool autoMode)
{
    QMutexLocker locker(&m_mutex);
    
    // 현재 상태 조회
    QSqlQuery selectQuery(m_db);
    selectQuery.prepare("SELECT current_status FROM equipment WHERE equipment_id = ?");
    selectQuery.addBindValue(equipmentId);
    
    QString previousStatus;
    if (selectQuery.exec() && selectQuery.next()) {
        previousStatus = selectQuery.value("current_status").toString();
    }
    
    // 장비 상태 업데이트
    QSqlQuery updateQuery(m_db);
    updateQuery.prepare(R"(
        UPDATE equipment 
        SET current_status = ?, auto_mode = ? 
        WHERE equipment_id = ?
    )");
    updateQuery.addBindValue(status);
    updateQuery.addBindValue(autoMode);
    updateQuery.addBindValue(equipmentId);
    
    if (!updateQuery.exec()) {
        qWarning() << "장비 상태 업데이트 실패:" << updateQuery.lastError().text();
        return false;
    }
    
    // 제어 로그 기록
    insertControlLog(equipmentId, 1, status); // 기본 사용자 ID 1 (admin)
    
    emit dataUpdated();
    return true;
}

bool Database::insertControlLog(int equipmentId, int userId, const QString& action)
{
    QSqlQuery query(m_db);
    query.prepare(R"(
        INSERT INTO control_logs (equipment_id, user_id, action, reason) 
        VALUES (?, ?, ?, ?)
    )");
    query.addBindValue(equipmentId);
    query.addBindValue(userId);
    query.addBindValue(action);
    query.addBindValue(QString("사용자 수동 제어"));
    
    return query.exec();
}

QList<QVariantMap> Database::getEquipmentStatus()
{
    QMutexLocker locker(&m_mutex);
    QList<QVariantMap> result;
    
    QSqlQuery query(m_db);
    if (!query.exec(R"(
        SELECT equipment_id, equipment_type, equipment_name, location, 
               current_status, auto_mode, is_active
        FROM equipment
        WHERE is_active = TRUE
        ORDER BY equipment_id
    )")) {
        qWarning() << "장비 상태 조회 실패:" << query.lastError().text();
        return result;
    }
    
    while (query.next()) {
        QVariantMap data;
        data["equipment_id"] = query.value("equipment_id");
        data["equipment_type"] = query.value("equipment_type");
        data["equipment_name"] = query.value("equipment_name");
        data["location"] = query.value("location");
        data["current_status"] = query.value("current_status");
        data["auto_mode"] = query.value("auto_mode");
        data["is_active"] = query.value("is_active");
        result.append(data);
    }
    
    return result;
}

void Database::connectionCheck()
{
    bool isConnected = testConnection();
    emit connectionStatusChanged(isConnected);
}

bool Database::testConnection()
{
    QMutexLocker locker(&m_mutex);
    QSqlQuery query("SELECT 1", m_db);
    return query.exec();
}

QList<QVariantMap> Database::getSensorDataWithInfo()
{
    QMutexLocker locker(&m_mutex);
    QList<QVariantMap> result;
    
    QSqlQuery query(m_db);
    if (!query.exec(R"(
        SELECT sd.data_id, sd.timestamp, sd.calibrated_value as value, sd.status,
               s.sensor_type, s.location, s.unit, s.zone_id
        FROM sensor_data sd
        INNER JOIN sensors s ON sd.sensor_id = s.sensor_id
        WHERE sd.timestamp >= DATE_SUB(NOW(), INTERVAL 24 HOUR)
        ORDER BY sd.timestamp DESC
        LIMIT 1000
    )")) {
        qWarning() << "센서 데이터 조회 실패:" << query.lastError().text();
        return result;
    }
    
    while (query.next()) {
        QVariantMap data;
        data["data_id"] = query.value("data_id");
        data["timestamp"] = query.value("timestamp");
        data["value"] = query.value("value");
        data["status"] = query.value("status");
        data["sensor_type"] = query.value("sensor_type");
        data["location"] = query.value("location");
        data["unit"] = query.value("unit");
        data["zone_id"] = query.value("zone_id");
        result.append(data);
    }
    
    return result;
}

QList<QVariantMap> Database::getEquipmentWithLastControl()
{
    QMutexLocker locker(&m_mutex);
    QList<QVariantMap> result;
    
    QSqlQuery query(m_db);
    if (!query.exec(R"(
        SELECT e.equipment_id, e.equipment_name, e.equipment_type, e.current_status,
               e.auto_mode, e.location, cl.timestamp as last_control,
               cl.action as last_action, u.username as last_user
        FROM equipment e
        LEFT JOIN (
            SELECT equipment_id, timestamp, action, user_id,
                   ROW_NUMBER() OVER (PARTITION BY equipment_id ORDER BY timestamp DESC) as rn
            FROM control_logs
        ) cl ON e.equipment_id = cl.equipment_id AND cl.rn = 1
        LEFT JOIN users u ON cl.user_id = u.user_id
        WHERE e.is_active = TRUE
        ORDER BY e.equipment_id
    )")) {
        qWarning() << "장비 정보 조회 실패:" << query.lastError().text();
        return result;
    }
    
    while (query.next()) {
        QVariantMap data;
        data["equipment_id"] = query.value("equipment_id");
        data["equipment_name"] = query.value("equipment_name");
        data["equipment_type"] = query.value("equipment_type");
        data["current_status"] = query.value("current_status");
        data["auto_mode"] = query.value("auto_mode");
        data["location"] = query.value("location");
        data["last_control"] = query.value("last_control");
        data["last_action"] = query.value("last_action");
        data["last_user"] = query.value("last_user");
        result.append(data);
    }
    
    return result;
}

bool Database::updateCropSettings(const QString& cropName, double tempMin, double tempMax, 
                                 double humidityMin, double humidityMax, double soilMoistureMin)
{
    QMutexLocker locker(&m_mutex);
    
    QSqlQuery query(m_db);
    query.prepare(R"(
        INSERT INTO crop_settings (crop_name, temp_min, temp_max, humidity_min, humidity_max, soil_moisture_min)
        VALUES (?, ?, ?, ?, ?, ?)
        ON DUPLICATE KEY UPDATE
        temp_min = VALUES(temp_min),
        temp_max = VALUES(temp_max),
        humidity_min = VALUES(humidity_min),
        humidity_max = VALUES(humidity_max),
        soil_moisture_min = VALUES(soil_moisture_min),
        updated_at = CURRENT_TIMESTAMP
    )");
    
    query.addBindValue(cropName);
    query.addBindValue(tempMin);
    query.addBindValue(tempMax);
    query.addBindValue(humidityMin);
    query.addBindValue(humidityMax);
    query.addBindValue(soilMoistureMin);
    
    if (!query.exec()) {
        qWarning() << "작물 설정 업데이트 실패:" << query.lastError().text();
        return false;
    }
    
    return true;
}

QVariantMap Database::getCropSettings(const QString& cropName)
{
    QMutexLocker locker(&m_mutex);
    QVariantMap result;
    
    QSqlQuery query(m_db);
    query.prepare("SELECT * FROM crop_settings WHERE crop_name = ?");
    query.addBindValue(cropName);
    
    if (query.exec() && query.next()) {
        result["crop_name"] = query.value("crop_name");
        result["temp_min"] = query.value("temp_min");
        result["temp_max"] = query.value("temp_max");
        result["humidity_min"] = query.value("humidity_min");
        result["humidity_max"] = query.value("humidity_max");
        result["soil_moisture_min"] = query.value("soil_moisture_min");
        result["ph_min"] = query.value("ph_min");
        result["ph_max"] = query.value("ph_max");
    }
    
    return result;
}

QStringList Database::getCropList()
{
    QMutexLocker locker(&m_mutex);
    QStringList result;
    
    QSqlQuery query("SELECT crop_name FROM crop_settings ORDER BY crop_name", m_db);
    while (query.next()) {
        result.append(query.value("crop_name").toString());
    }
    
    return result;
}

bool Database::authenticateUser(const QString& username, const QString& password)
{
    QMutexLocker locker(&m_mutex);
    
    QSqlQuery query(m_db);
    query.prepare("SELECT password FROM users WHERE username = ? AND is_active = TRUE");
    query.addBindValue(username);
    
    if (query.exec() && query.next()) {
        QString storedPassword = query.value("password").toString();
        QString hashedPassword = QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256).toHex();
        return storedPassword == hashedPassword;
    }
    
    return false;
}

QVariantMap Database::getUserInfo(const QString& username)
{
    QMutexLocker locker(&m_mutex);
    QVariantMap result;
    
    QSqlQuery query(m_db);
    query.prepare("SELECT user_id, username, role, email, full_name FROM users WHERE username = ?");
    query.addBindValue(username);
    
    if (query.exec() && query.next()) {
        result["user_id"] = query.value("user_id");
        result["username"] = query.value("username");
        result["role"] = query.value("role");
        result["email"] = query.value("email");
        result["full_name"] = query.value("full_name");
    }
    
    return result;
}

bool Database::insertNotification(int userId, const QString& type, const QString& message)
{
    QSqlQuery query(m_db);
    query.prepare(R"(
        INSERT INTO notifications (user_id, type, category, title, message)
        VALUES (?, ?, 'system', ?, ?)
    )");
    query.addBindValue(userId);
    query.addBindValue(type);
    query.addBindValue(type + " 알림");
    query.addBindValue(message);
    
    return query.exec();
}

QList<QVariantMap> Database::getNotifications(int userId, int limit)
{
    QMutexLocker locker(&m_mutex);
    QList<QVariantMap> result;
    
    QSqlQuery query(m_db);
    query.prepare(R"(
        SELECT notification_id, type, title, message, timestamp, is_read
        FROM notifications
        WHERE user_id = ? OR user_id IS NULL
        ORDER BY timestamp DESC
        LIMIT ?
    )");
    query.addBindValue(userId);
    query.addBindValue(limit);
    
    if (query.exec()) {
        while (query.next()) {
            QVariantMap data;
            data["notification_id"] = query.value("notification_id");
            data["type"] = query.value("type");
            data["title"] = query.value("title");
            data["message"] = query.value("message");
            data["timestamp"] = query.value("timestamp");
            data["is_read"] = query.value("is_read");
            result.append(data);
        }
    }
    
    return result;
}

QVariantMap Database::getDailyStatistics(const QDate& date)
{
    QMutexLocker locker(&m_mutex);
    QVariantMap result;
    
    QSqlQuery query(m_db);
    query.prepare(R"(
        SELECT 
            COUNT(*) as total_records,
            AVG(CASE WHEN s.sensor_type = 'temperature' THEN sd.calibrated_value END) as avg_temp,
            AVG(CASE WHEN s.sensor_type = 'humidity' THEN sd.calibrated_value END) as avg_humidity,
            AVG(CASE WHEN s.sensor_type = 'soil_moisture' THEN sd.calibrated_value END) as avg_soil
        FROM sensor_data sd
        INNER JOIN sensors s ON sd.sensor_id = s.sensor_id
        WHERE DATE(sd.timestamp) = ?
    )");
    query.addBindValue(date);
    
    if (query.exec() && query.next()) {
        result["total_records"] = query.value("total_records");
        result["avg_temp"] = query.value("avg_temp");
        result["avg_humidity"] = query.value("avg_humidity");
        result["avg_soil"] = query.value("avg_soil");
    }
    
    return result;
}

QList<QVariantMap> Database::getSensorTrends(int sensorId, const QString& period)
{
    QMutexLocker locker(&m_mutex);
    QList<QVariantMap> result;
    
    QString interval;
    if (period == "hourly") interval = "1 HOUR";
    else if (period == "daily") interval = "1 DAY";
    else interval = "1 HOUR";
    
    QSqlQuery query(m_db);
    query.prepare(QString(R"(
        SELECT 
            DATE_FORMAT(timestamp, '%%Y-%%m-%%d %%H:00:00') as time_group,
            AVG(calibrated_value) as avg_value,
            MIN(calibrated_value) as min_value,
            MAX(calibrated_value) as max_value,
            COUNT(*) as data_count
        FROM sensor_data
        WHERE sensor_id = ? AND timestamp >= DATE_SUB(NOW(), INTERVAL 7 DAY)
        GROUP BY time_group
        ORDER BY time_group
    )"));
    query.addBindValue(sensorId);
    
    if (query.exec()) {
        while (query.next()) {
            QVariantMap data;
            data["time_group"] = query.value("time_group");
            data["avg_value"] = query.value("avg_value");
            data["min_value"] = query.value("min_value");
            data["max_value"] = query.value("max_value");
            data["data_count"] = query.value("data_count");
            result.append(data);
        }
    }
    
    return result;
}

void Database::cleanup()
{
    // 정리 작업 (필요시 구현)
}
