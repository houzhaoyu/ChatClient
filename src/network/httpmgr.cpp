#include <QNetworkReply>
#include "httpmgr.h"

Httpmgr::Httpmgr()
{
    connect(this, &Httpmgr::sig_http_finish, this, &Httpmgr::slot_http_finish);
}

Httpmgr::~Httpmgr()
{

}

void Httpmgr::PostHttpReq(QUrl url, QJsonObject json, ReqId req_id, Modules mod)
{
    QByteArray data = QJsonDocument(json).toJson();
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setHeader(QNetworkRequest::ContentLengthHeader, QByteArray::number(data.length()));
    //???
    auto self = shared_from_this();
    QNetworkReply * reply = _manager.post(request, data);
    //lambda表达式使用this是不安全的
    //该lambda表达式是回调函数，最终调用时可能当前对象已经被析构了
    // QObject::connect(reply, &QNetworkReply::finished, [this](){

    // })
    QObject::connect(reply, &QNetworkReply::finished, [self, reply, req_id, mod](){
        //遇到错误
        if(reply->error() != QNetworkReply::NoError)
        {
            qDebug() << reply->errorString();
            //发送信号通知
            emit self->sig_http_finish(req_id, "", ErrorCodes::ERR_NETWORK, mod);
            reply->deleteLater();
            return;
        }

        //无错误
        QString res = reply->readAll();
        //通知发送完成
        emit self->sig_http_finish(req_id, res, ErrorCodes::SUCCESS, mod);
        reply->deleteLater();
        return;
    });
}

void Httpmgr::slot_http_finish(ReqId id, QString res, ErrorCodes err, Modules mod)
{
    if(mod == Modules::REGISTERMOD)
    {
        //发送信号通知指定模块http的响应结束了
        emit sig_reg_mod_finish(id, res, err);
    }

    if(mod == Modules::RESETMOD)
    {
        emit sig_reset_mod_finish(id, res, err);
    }

    if(mod == Modules::LOGINMOD){
        emit sig_login_mod_finish(id, res, err);
    }
}
