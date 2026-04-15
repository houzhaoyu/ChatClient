#ifndef HTTPMGR_H
#define HTTPMGR_H

#include <QString>
#include <QUrl>
#include <QObject>
#include <QNetworkAccessManager>
#include <QJsonObject>
#include <QJsonDocument>

#include "singleton.h"

//CRTP
class Httpmgr:public QObject,
                public Singleton<Httpmgr>,
                public std::enable_shared_from_this<Httpmgr>
{
    Q_OBJECT
public:
    ~Httpmgr();

    void PostHttpReq(QUrl url, QJsonObject json, ReqId req_id, Modules mod);

private:
    //基类中使用new调用子类的构造函数，而子类的构造函数是私有的
    //所以这里将基类声明为友元
    friend class Singleton<Httpmgr>;

    Httpmgr();

    QNetworkAccessManager _manager;

private slots:
    void slot_http_finish(ReqId id, QString res, ErrorCodes err, Modules mod);

signals:
    //http发送结束后发送信号
    void sig_http_finish(ReqId id, QString res, ErrorCodes err, Modules mod);
    void sig_reg_mod_finish(ReqId id, QString res, ErrorCodes err);
    void sig_reset_mod_finish(ReqId id, QString res, ErrorCodes err);
    void sig_login_mod_finish(ReqId id, QString res, ErrorCodes err);
};

#endif // HTTPMGR_H
