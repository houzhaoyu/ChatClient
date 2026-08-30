#ifndef FRIENDMGR_H
#define FRIENDMGR_H

#include <QObject>
#include <memory>
#include <mutex>
#include <QMap>
#include <vector>
#include <QJsonArray>
#include "singleton.h"
#include "userdata.h"

// 好友管理器：负责好友列表、好友申请、联系人分页
class FriendMgr : public QObject, public Singleton<FriendMgr>,
                  public std::enable_shared_from_this<FriendMgr>
{
    Q_OBJECT
public:
    friend class Singleton<FriendMgr>;
    ~FriendMgr();

    void AppendApplyList(QJsonArray array);
    std::vector<std::shared_ptr<ApplyInfo>> GetApplyList();
    void AddApplyList(std::shared_ptr<ApplyInfo> app);
    bool AlreadyApply(int uid);

    void AppendFriendList(QJsonArray array);
    bool CheckFriendById(int uid);
    void AddFriend(std::shared_ptr<AuthRsp> auth_rsp);
    void AddFriend(std::shared_ptr<AuthInfo> auth_info);
    std::shared_ptr<UserInfo> GetFriendById(int uid);

    // 联系人分页
    std::vector<std::shared_ptr<UserInfo>> GetConListPerPage();
    void UpdateContactLoadedCount();
    bool IsLoadChatFin();

public slots:
    void SlotAddFriendRsp(std::shared_ptr<AuthRsp> rsp);
    void SlotAddFriendAuth(std::shared_ptr<AuthInfo> auth);

private:
    FriendMgr();

    std::vector<std::shared_ptr<ApplyInfo>> _apply_list;
    std::vector<std::shared_ptr<UserInfo>> _friend_list;
    QMap<int, std::shared_ptr<UserInfo>> _friend_map;
    int _chat_loaded;
    int _contact_loaded;
    std::mutex _mtx;
};

#endif // FRIENDMGR_H
