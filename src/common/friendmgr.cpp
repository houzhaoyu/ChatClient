#include "friendmgr.h"
#include <QJsonArray>

FriendMgr::~FriendMgr()
{

}

FriendMgr::FriendMgr():_chat_loaded(0), _contact_loaded(0)
{

}

void FriendMgr::AppendApplyList(QJsonArray array)
{
    qDebug() << "FriendMgr::AppendApplyList, list len = " << array.size();
    // 遍历 QJsonArray 并输出每个元素
    for (const QJsonValue &value : array) {
        auto name = value["name"].toString();
        auto desc = value["desc"].toString();
        auto icon = value["icon"].toString();
        auto nick = value["nick"].toString();
        auto sex = value["sex"].toInt();
        auto uid = value["uid"].toInt();
        auto status = value["status"].toInt();
        auto info = std::make_shared<ApplyInfo>(uid, name,
                                                desc, icon, nick, sex, status);
        std::lock_guard<std::mutex> lock(_mtx);
        _apply_list.push_back(info);
    }
}

void FriendMgr::AppendFriendList(QJsonArray array) {
    qDebug() << "FriendMgr::AppendFriendList, list len = " << array.size();

    // 遍历 QJsonArray 并输出每个元素
    for (const QJsonValue& value : array) {
        auto name = value["name"].toString();
        auto desc = value["desc"].toString();
        auto icon = value["icon"].toString();
        auto nick = value["nick"].toString();
        auto sex = value["sex"].toInt();
        auto uid = value["uid"].toInt();
        auto back = value["back"].toString();

        auto info = std::make_shared<UserInfo>(uid, name,
                                               nick, icon, sex, desc, back);
        std::lock_guard<std::mutex> lock(_mtx);
        _friend_list.push_back(info);
        _friend_map.insert(uid, info);
    }
}

std::vector<std::shared_ptr<ApplyInfo> > FriendMgr::GetApplyList()
{
    std::lock_guard<std::mutex> lock(_mtx);
    return _apply_list;
}

void FriendMgr::AddApplyList(std::shared_ptr<ApplyInfo> app)
{
    std::lock_guard<std::mutex> lock(_mtx);
    _apply_list.push_back(app);
}

bool FriendMgr::AlreadyApply(int uid)
{
    std::lock_guard<std::mutex> lock(_mtx);
    for(auto& apply: _apply_list){
        if(apply->_uid == uid){
            return true;
        }
    }

    return false;
}

std::vector<std::shared_ptr<UserInfo>> FriendMgr::GetConListPerPage() {
    std::lock_guard<std::mutex> lock(_mtx);
    std::vector<std::shared_ptr<UserInfo>> friend_list;
    int begin = _contact_loaded;
    int end = begin + CHAT_COUNT_PER_PAGE;

    if (begin >= _friend_list.size()) {
        return friend_list;
    }

    if (end > _friend_list.size()) {
        friend_list = std::vector<std::shared_ptr<UserInfo>>(_friend_list.begin() + begin, _friend_list.end());
        return friend_list;
    }

    friend_list = std::vector<std::shared_ptr<UserInfo>>(_friend_list.begin() + begin, _friend_list.begin() + end);
    return friend_list;
}

void FriendMgr::UpdateContactLoadedCount() {
    std::lock_guard<std::mutex> lock(_mtx);
    int begin = _contact_loaded;
    int end = begin + CHAT_COUNT_PER_PAGE;

    if (begin >= _friend_list.size()) {
        return;
    }

    if (end > _friend_list.size()) {
        _contact_loaded = _friend_list.size();
        return;
    }

    _contact_loaded = end;
}

bool FriendMgr::IsLoadChatFin() {
    std::lock_guard<std::mutex> lock(_mtx);
    if (_chat_loaded >= _friend_list.size()) {
        return true;
    }

    return false;
}

bool FriendMgr::CheckFriendById(int uid)
{
    std::lock_guard<std::mutex> lock(_mtx);
    auto iter = _friend_map.find(uid);
    if(iter == _friend_map.end()){
        return false;
    }

    return true;
}

void FriendMgr::AddFriend(std::shared_ptr<AuthRsp> auth_rsp)
{
    std::lock_guard<std::mutex> lock(_mtx);
    auto friend_info = std::make_shared<UserInfo>(auth_rsp);
    _friend_map[friend_info->_uid] = friend_info;
}

void FriendMgr::AddFriend(std::shared_ptr<AuthInfo> auth_info)
{
    std::lock_guard<std::mutex> lock(_mtx);
    auto friend_info = std::make_shared<UserInfo>(auth_info);
    _friend_map[friend_info->_uid] = friend_info;
}

std::shared_ptr<UserInfo> FriendMgr::GetFriendById(int uid)
{
    std::lock_guard<std::mutex> lock(_mtx);
    auto find_it = _friend_map.find(uid);
    if(find_it == _friend_map.end()){
        return nullptr;
    }

    return *find_it;
}

void FriendMgr::SlotAddFriendRsp(std::shared_ptr<AuthRsp> rsp)
{
    AddFriend(rsp);
}

void FriendMgr::SlotAddFriendAuth(std::shared_ptr<AuthInfo> auth)
{
    AddFriend(auth);
}
