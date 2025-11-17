#include "mainwindow.h"
#include <QApplication>
#include <QLocale>
#include <QDebug>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    // 애플리케이션 정보 설정
    app.setApplicationName("스마트팜 SCADA 시스템");
    app.setApplicationVersion("v1.1");
    app.setOrganizationName("Smart Farm Solutions");
    
    // 한국 로케일 설정
    QLocale::setDefault(QLocale::Korean);
    
    qDebug() << "Starting Smart Farm SCADA System v1.1";
    qDebug() << "Locale:" << QLocale::system().name();
    
    // 메인 윈도우 생성 및 표시
    MainWindow window;
    window.setWindowTitle("🌾 스마트팜 SCADA 시스템 v1.1");
    window.setMinimumSize(1200, 800);
    window.resize(1400, 900);
    window.show();
    
    qDebug() << "Main window displayed successfully";
    
    return app.exec();
}
