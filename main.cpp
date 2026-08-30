#include "mainwindow.h"

#include <QApplication>
#include <QLocale>
#include <QTranslator>
#include <QFile>

#include "tcpmgr.h"
#include "filetcpmgr.h"
#include "sessionmgr.h"

int main(int argc, char *argv[])
{
    std::shared_ptr<UserInfo> user_info = std::make_shared<UserInfo>(0, "raraBura", "a", "", 0, "ni hao", "myself");
    // UserInfo user_info(0, "raraBura", "a", "", 0, "ni hao", "myself");
    SessionMgr::GetInstance()->SetUserInfo(user_info);

    QApplication a(argc, argv);
    QFile qss(":/style/stylesheet.qss");
    if (qss.open(QFile::ReadOnly))
    {
        qDebug("/style/stylesheet.qss Open Success");
        a.setStyleSheet(qss.readAll());
        qss.close();
    }
    else
    {
        qDebug("/style/stylesheet.qss Open Failed");
    }

    QString fileName = "config.ini";
    // 获取执行目录
    QString app_path = QCoreApplication::applicationDirPath();
    // QDir::seperator()生成分隔符，windows下是反斜杠，linux下是正斜杠
    QString config_path = QDir::toNativeSeparators(app_path + QDir::separator() + fileName);
    QSettings settings(config_path, QSettings::IniFormat);
    QString gate_host = settings.value("GateServer/host").toString();
    QString gate_port = settings.value("GateServer/port").toString();
    gate_url_prefix = "http://" + gate_host + ":" + gate_port;

    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages)
    {
        const QString baseName = "FS_ChatApp_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName))
        {
            a.installTranslator(&translator);
            break;
        }
    }

    // 启动tcp线程
    TcpThread tcpthread;
    // 启动资源网络线程
    FileTcpThread file_tcp_thread;
    MainWindow w;
    w.show();
    return a.exec();
}
