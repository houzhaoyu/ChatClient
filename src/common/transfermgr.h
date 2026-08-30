#ifndef TRANSFERMGR_H
#define TRANSFERMGR_H

#include <QObject>
#include <memory>
#include <mutex>
#include <QMap>
#include <QHash>
#include <QFileInfo>
#include "singleton.h"
#include "userdata.h"

// 文件传输管理器：负责上传/下载/分片传输状态，单一职责
class TransferMgr : public QObject, public Singleton<TransferMgr>,
                    public std::enable_shared_from_this<TransferMgr>
{
    Q_OBJECT
public:
    friend class Singleton<TransferMgr>;
    ~TransferMgr();

    // 上传文件（头像等）
    void AddUploadFile(QString name, std::shared_ptr<QFileInfo> file_info);
    void RmvUploadFile(QString name);
    std::shared_ptr<QFileInfo> GetUploadInfoByName(QString name);

    // 下载文件（头像等）
    bool IsDownLoading(QString name);
    void AddDownloadFile(QString name, std::shared_ptr<DownloadInfo> file_info);
    void RmvDownloadFile(QString name);
    std::shared_ptr<DownloadInfo> GetDownloadInfo(QString name);

    // 分片传输（图片消息）
    void AddTransFile(QString name, std::shared_ptr<MsgInfo> msg_info);
    std::shared_ptr<MsgInfo> GetTransFileByName(QString name);
    void RmvTransFileByName(QString name);
    std::shared_ptr<MsgInfo> GetFreeUploadFile();
    void PauseTransFileByName(QString name);
    void ResumeTransFileByName(QString name);
    bool TransFileIsUploading(QString name);

private:
    TransferMgr();

    // 上传文件信息映射
    QMap<QString, std::shared_ptr<QFileInfo>> _name_to_upload_info;
    std::mutex _upload_mtx;

    // 下载文件信息映射
    QMap<QString, std::shared_ptr<DownloadInfo>> _name_to_download_info;
    std::mutex _download_mtx;

    // 分片传输状态映射
    QHash<QString, std::shared_ptr<MsgInfo>> _name_to_msg_info;
    std::mutex _trans_mtx;
};

#endif // TRANSFERMGR_H
