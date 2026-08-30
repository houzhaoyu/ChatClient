#include "sessionmgr.h"
#include "transfermgr.h"
#include "filetcpmgr.h"
#include <QDir>
#include <QFileInfo>
#include <QRegularExpression>

SessionMgr::~SessionMgr()
{

}

SessionMgr::SessionMgr():_user_info(nullptr)
{

}

void SessionMgr::SetUserInfo(std::shared_ptr<UserInfo> user_info) {
    std::lock_guard<std::mutex> lock(_mtx);
    _user_info = user_info;
}

void SessionMgr::SetToken(QString token)
{
    std::lock_guard<std::mutex> lock(_mtx);
    _token = token;
}

QString SessionMgr::GetToken(){
    std::lock_guard<std::mutex> lock(_mtx);
    return _token;
}

int SessionMgr::GetUid()
{
    std::lock_guard<std::mutex> lock(_mtx);
    return _user_info->_uid;
}

QString SessionMgr::GetName()
{
    std::lock_guard<std::mutex> lock(_mtx);
    return _user_info->_name;
}

QString SessionMgr::GetNick()
{
    std::lock_guard<std::mutex> lock(_mtx);
    return _user_info->_nick;
}

QString SessionMgr::GetIcon()
{
    std::lock_guard<std::mutex> lock(_mtx);
    return _user_info->_icon;
}

QPixmap SessionMgr::GetAvatar(const QString &uid, const QString &icon)
{
    //使用正则表达式检查是否使用默认头像
    QRegularExpression regex("^:/res/head_(\\d+)\\.jpg$");
    QRegularExpressionMatch match = regex.match(icon);
    if (icon.isEmpty() ||match.hasMatch()) {
        // 如果是默认头像（:/res/head_X.jpg 格式）
        QPixmap pixmap(icon); // 加载默认头像图片
        return pixmap;
    }
    else {
        // 如果是用户上传的头像，获取存储目录
        QDir avatarsDir(getUserAvatarDir(uid));
        auto file_name = QFileInfo(icon).fileName();
        // 确保目录存在
        if (avatarsDir.exists()) {
            QString avatarPath = avatarsDir.filePath(file_name); // 获取上传头像的完整路径
            QPixmap pixmap(avatarPath); // 加载上传的头像图片
            if (!pixmap.isNull()) {
                return pixmap;
            }
            else {
                qWarning() << "无法加载上传的头像：" << avatarPath;
            }
        }
        else {
            qWarning() << "头像存储目录不存在：" << avatarsDir.path();
            QString avatarPath = avatarsDir.filePath(QFileInfo(icon).fileName());
            avatarsDir.mkpath(".");
        }

        QString avatarPath = avatarsDir.filePath(file_name);
        QString req_type = QString::number(GetUid()) == uid ? "self_icon" : "other_icon";
        //判断是否正在下载
        bool is_loading = TransferMgr::GetInstance()->IsDownLoading(icon);
        if (is_loading) {
            qWarning() << "正在下载: " << icon;
        }
        else {
            //发送请求获取资源
            auto download_info = std::make_shared<DownloadInfo>();
            download_info->_name = icon;
            download_info->_current_size = 0;
            download_info->_seq = 1;
            download_info->_total_size = 0;
            download_info->_client_path = avatarPath;
            //添加文件到管理者
            TransferMgr::GetInstance()->AddDownloadFile(icon, download_info);
            //发送消息
            FileTcpMgr::GetInstance()->SendDownloadInfo(download_info, req_type);
        }
    }
}

QString SessionMgr::GetDesc()
{
    std::lock_guard<std::mutex> lock(_mtx);
    return _user_info->_desc;
}

void SessionMgr::SetIcon(QString name) {
    std::lock_guard<std::mutex> lock(_mtx);
    _user_info->_icon = name;
}

std::shared_ptr<UserInfo> SessionMgr::GetUserInfo()
{
    std::lock_guard<std::mutex> lock(_mtx);
    return _user_info;
}
