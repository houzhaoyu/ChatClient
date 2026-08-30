#ifndef SESSIONMGR_H
#define SESSIONMGR_H

#include <QObject>
#include <memory>
#include <mutex>
#include <QPixmap>
#include "singleton.h"
#include "userdata.h"

// 会话管理器：负责当前用户信息、token、头像
class SessionMgr : public QObject, public Singleton<SessionMgr>,
                   public std::enable_shared_from_this<SessionMgr>
{
    Q_OBJECT
public:
    friend class Singleton<SessionMgr>;
    ~SessionMgr();

    void SetUserInfo(std::shared_ptr<UserInfo> user_info);
    std::shared_ptr<UserInfo> GetUserInfo();
    void SetToken(QString token);
    QString GetToken();
    int GetUid();
    QString GetName();
    QString GetNick();
    QString GetIcon();
    void SetIcon(QString name);
    QString GetDesc();
    QPixmap GetAvatar(const QString& uid, const QString& icon);

private:
    SessionMgr();

    std::shared_ptr<UserInfo> _user_info;
    QString _token;
    std::mutex _mtx;
};

#endif // SESSIONMGR_H
