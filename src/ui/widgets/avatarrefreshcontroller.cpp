#include "avatarrefreshcontroller.h"
#include <QPixmap>

AvatarRefreshController::~AvatarRefreshController()
{

}

AvatarRefreshController::AvatarRefreshController()
{

}

void AvatarRefreshController::AddLabelToReset(QString path, QLabel* label)
{
    auto iter = _path_to_reset_labels.find(path);
    if (iter == _path_to_reset_labels.end()) {
        QList<QLabel*> list;
        list.append(label);
        _path_to_reset_labels.insert(path, list);
        return;
    }

    iter->append(label);
}

void AvatarRefreshController::ResetLabelIcon(QString path)
{
    auto iter = _path_to_reset_labels.find(path);
    if (iter == _path_to_reset_labels.end()) {
        return;
    }

    for (auto ele_iter = iter.value().begin(); ele_iter != iter.value().end(); ele_iter++) {
        QPixmap pixmap(path); // 加载上传的头像图片
        if (!pixmap.isNull()) {
            QPixmap scaledPixmap = pixmap.scaled((*ele_iter)->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
            (*ele_iter)->setPixmap(scaledPixmap);
            (*ele_iter)->setScaledContents(true);
        }
        else {
            qWarning() << "无法加载上传的头像：" << path;
        }
    }

    _path_to_reset_labels.erase(iter);
}
