-- SCADA 시스템 데이터베이스 스키마
-- Foreign Key와 파티셔닝 호환성 문제 해결

DROP DATABASE IF EXISTS scada_system;
CREATE DATABASE scada_system;
USE scada_system;

-- 사용자 테이블
CREATE TABLE users (
    id INT AUTO_INCREMENT PRIMARY KEY,
    username VARCHAR(50) UNIQUE NOT NULL,
    password_hash VARCHAR(255) NOT NULL,
    role ENUM('admin', 'operator', 'viewer') DEFAULT 'viewer',
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP
);

-- 센서 타입 테이블
CREATE TABLE sensor_types (
    id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    unit VARCHAR(20) NOT NULL,
    min_value DECIMAL(10,4),
    max_value DECIMAL(10,4),
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- 센서 테이블
CREATE TABLE sensors (
    id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    location VARCHAR(200),
    sensor_type_id INT,
    is_active BOOLEAN DEFAULT TRUE,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    INDEX idx_sensor_type (sensor_type_id),
    INDEX idx_active (is_active),
    INDEX idx_location (location)
);

-- 센서 데이터 테이블 (Foreign Key 제거하고 파티셔닝 없이)
CREATE TABLE sensor_data (
    id BIGINT AUTO_INCREMENT PRIMARY KEY,
    sensor_id INT NOT NULL,
    value DECIMAL(12,4) NOT NULL,
    quality ENUM('good', 'bad', 'uncertain') DEFAULT 'good',
    timestamp DATETIME NOT NULL,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    INDEX idx_sensor_timestamp (sensor_id, timestamp),
    INDEX idx_timestamp (timestamp),
    INDEX idx_quality (quality)
);

-- 알람 테이블
CREATE TABLE alarms (
    id INT AUTO_INCREMENT PRIMARY KEY,
    sensor_id INT NOT NULL,
    alarm_type ENUM('high', 'low', 'offline', 'maintenance') NOT NULL,
    threshold_value DECIMAL(12,4),
    message TEXT,
    severity ENUM('critical', 'warning', 'info') DEFAULT 'warning',
    is_active BOOLEAN DEFAULT TRUE,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    INDEX idx_sensor_active (sensor_id, is_active),
    INDEX idx_severity (severity),
    INDEX idx_type (alarm_type)
);

-- 알람 로그 테이블
CREATE TABLE alarm_logs (
    id BIGINT AUTO_INCREMENT PRIMARY KEY,
    alarm_id INT NOT NULL,
    sensor_id INT NOT NULL,
    triggered_value DECIMAL(12,4),
    message TEXT,
    severity ENUM('critical', 'warning', 'info') NOT NULL,
    acknowledged BOOLEAN DEFAULT FALSE,
    acknowledged_by INT,
    acknowledged_at TIMESTAMP NULL,
    triggered_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    INDEX idx_alarm_time (alarm_id, triggered_at),
    INDEX idx_sensor_time (sensor_id, triggered_at),
    INDEX idx_acknowledged (acknowledged),
    INDEX idx_severity_time (severity, triggered_at)
);

-- 시스템 설정 테이블
CREATE TABLE system_settings (
    id INT AUTO_INCREMENT PRIMARY KEY,
    setting_key VARCHAR(100) UNIQUE NOT NULL,
    setting_value TEXT,
    description TEXT,
    updated_by INT,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP
);

-- 데이터 로그 테이블 (시스템 이벤트)
CREATE TABLE system_logs (
    id BIGINT AUTO_INCREMENT PRIMARY KEY,
    user_id INT,
    action VARCHAR(100) NOT NULL,
    details TEXT,
    ip_address VARCHAR(45),
    timestamp TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    INDEX idx_user_time (user_id, timestamp),
    INDEX idx_action (action),
    INDEX idx_timestamp (timestamp)
);

-- 기본 데이터 삽입

-- 센서 타입 기본 데이터
INSERT INTO sensor_types (name, unit, min_value, max_value) VALUES
('Temperature', '°C', -50.0, 150.0),
('Humidity', '%', 0.0, 100.0),
('Pressure', 'bar', 0.0, 50.0),
('Flow Rate', 'L/min', 0.0, 1000.0),
('Voltage', 'V', 0.0, 500.0),
('Current', 'A', 0.0, 100.0);

-- 기본 관리자 사용자 (비밀번호: admin123)
INSERT INTO users (username, password_hash, role) VALUES
('admin', '$2b$12$LQv3c1yqBWVHxkd0LHAkCOYz6TtxMQJqhN8/LewHBmHYaXKw1P6vK', 'admin'),
('operator', '$2b$12$LQv3c1yqBWVHxkd0LHAkCOYz6TtxMQJqhN8/LewHBmHYaXKw1P6vK', 'operator'),
('viewer', '$2b$12$LQv3c1yqBWVHxkd0LHAkCOYz6TtxMQJqhN8/LewHBmHYaXKw1P6vK', 'viewer');

-- 기본 센서 데이터
INSERT INTO sensors (name, location, sensor_type_id, is_active) VALUES
('Boiler Temperature', 'Boiler Room A', 1, TRUE),
('Room Humidity', 'Control Room', 2, TRUE),
('System Pressure', 'Main Pipeline', 3, TRUE),
('Cooling Water Flow', 'Cooling System', 4, TRUE),
('Main Power Voltage', 'Electrical Panel', 5, TRUE),
('Motor Current', 'Pump Motor 1', 6, TRUE);

-- 시스템 설정 기본 값
INSERT INTO system_settings (setting_key, setting_value, description) VALUES
('data_retention_days', '365', 'Number of days to keep sensor data'),
('alarm_check_interval', '5', 'Alarm check interval in seconds'),
('max_failed_logins', '3', 'Maximum failed login attempts'),
('session_timeout', '3600', 'Session timeout in seconds'),
('default_chart_period', '24', 'Default chart display period in hours');

-- 기본 알람 설정
INSERT INTO alarms (sensor_id, alarm_type, threshold_value, message, severity) VALUES
(1, 'high', 80.0, 'Boiler temperature too high', 'critical'),
(1, 'low', 10.0, 'Boiler temperature too low', 'warning'),
(2, 'high', 90.0, 'Room humidity too high', 'warning'),
(3, 'high', 45.0, 'System pressure critical', 'critical'),
(3, 'low', 5.0, 'System pressure too low', 'warning'),
(4, 'low', 10.0, 'Cooling water flow insufficient', 'warning'),
(5, 'high', 250.0, 'Voltage too high', 'critical'),
(5, 'low', 200.0, 'Voltage too low', 'warning'),
(6, 'high', 80.0, 'Motor current too high', 'critical');

COMMIT;
