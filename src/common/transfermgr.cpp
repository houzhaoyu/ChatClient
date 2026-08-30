#include "transfermgr.h"

TransferMgr::~TransferMgr()
{

}

TransferMgr::TransferMgr()
{

}

void TransferMgr::AddUploadFile(QString name, std::shared_ptr<QFileInfo> file_info)
{
    std::lock_guard<std::mutex> lock(_upload_mtx);
    _name_to_upload_info.insert(name, file_info);
}

void TransferMgr::RmvUploadFile(QString name)
{
    std::lock_guard<std::mutex> lock(_upload_mtx);
    _name_to_upload_info.remove(name);
}

std::shared_ptr<QFileInfo> TransferMgr::GetUploadInfoByName(QString name)
{
    std::lock_guard<std::mutex> lock(_upload_mtx);
    auto iter = _name_to_upload_info.find(name);
    if(iter == _name_to_upload_info.end()){
        return nullptr;
    }

    return iter.value();
}

bool TransferMgr::IsDownLoading(QString name) {
    std::lock_guard<std::mutex> lock(_download_mtx);
    auto iter = _name_to_download_info.find(name);
    if (iter == _name_to_download_info.end()) {
        return false;
    }

    return true;
}

void TransferMgr::AddDownloadFile(QString name,
                                  std::shared_ptr<DownloadInfo> file_info) {
    std::lock_guard<std::mutex> lock(_download_mtx);
    _name_to_download_info[name] = file_info;
}

void TransferMgr::RmvDownloadFile(QString name) {
    std::lock_guard<std::mutex> lock(_download_mtx);
    _name_to_download_info.remove(name);
}

std::shared_ptr<DownloadInfo> TransferMgr::GetDownloadInfo(QString name)
{
    std::lock_guard<std::mutex> lock(_download_mtx);
    auto iter = _name_to_download_info.find(name);
    if (iter == _name_to_download_info.end()) {
        return nullptr;
    }

    return iter.value();
}

void TransferMgr::AddTransFile(QString name, std::shared_ptr<MsgInfo> msg_info)
{
    std::lock_guard<std::mutex> mtx(_trans_mtx);
    _name_to_msg_info[name] = msg_info;
}

std::shared_ptr<MsgInfo> TransferMgr::GetTransFileByName(QString name) {
    std::lock_guard<std::mutex> mtx(_trans_mtx);
    auto iter = _name_to_msg_info.find(name);
    if (iter == _name_to_msg_info.end()) {
        return nullptr;
    }

    return *iter;
}

void TransferMgr::RmvTransFileByName(QString name) {
    std::lock_guard<std::mutex> mtx(_trans_mtx);
    auto iter = _name_to_msg_info.find(name);
    if (iter == _name_to_msg_info.end()) {
        return ;
    }

    _name_to_msg_info.erase(iter);
}

void TransferMgr::PauseTransFileByName(QString name) {
    std::lock_guard<std::mutex> mtx(_trans_mtx);
    auto iter = _name_to_msg_info.find(name);
    if (iter == _name_to_msg_info.end()) {
        return;
    }

    iter.value()->_transfer_state = TransferState::Paused;
}

void TransferMgr::ResumeTransFileByName(QString name)
{
    std::lock_guard<std::mutex> mtx(_trans_mtx);
    auto iter = _name_to_msg_info.find(name);
    if (iter == _name_to_msg_info.end()) {
        return;
    }

    if (iter.value()->_transfer_type == TransferType::Download) {
        iter.value()->_transfer_state = TransferState::Downloading;
        return;
    }

    if (iter.value()->_transfer_type == TransferType::Upload) {
        iter.value()->_transfer_state = TransferState::Uploading;
        return;
    }
}

bool TransferMgr::TransFileIsUploading(QString name) {
    std::lock_guard<std::mutex> mtx(_trans_mtx);
    auto iter = _name_to_msg_info.find(name);
    if (iter == _name_to_msg_info.end()) {
        return false;
    }

    if (iter.value()->_transfer_state == TransferState::Uploading) {
        return true;
    }

    return false;
}

std::shared_ptr<MsgInfo> TransferMgr::GetFreeUploadFile() {
    std::lock_guard<std::mutex> mtx(_trans_mtx);
    if (_name_to_msg_info.isEmpty()) {
        return nullptr;
    }

    for (auto iter = _name_to_msg_info.begin(); iter != _name_to_msg_info.end(); iter++) {
        //只要传输状态不是暂停则返回一个可用的待传输文件
        if ((iter.value()->_transfer_state != TransferState::Paused) &&
            (iter.value()->_transfer_type == TransferType::Upload)) {
            return iter.value();
        }
    }

    //没有找到等待传输的文件则返回空
    return nullptr;
}
