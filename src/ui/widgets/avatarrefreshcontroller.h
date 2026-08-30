#ifndef AVATARREFRESHCONTROLLER_H
#define AVATARREFRESHCONTROLLER_H

#include <QObject>
#include <QHash>
#include <QList>
#include <QLabel>
#include "singleton.h"

// 头像刷新控制器（UI 层）：负责缓存待刷新的头像 QLabel 并统一刷新
class AvatarRefreshController : public QObject, public Singleton<AvatarRefreshController>
{
    Q_OBJECT
public:
    friend class Singleton<AvatarRefreshController>;
    ~AvatarRefreshController();

    // 添加资源路径到将要重置的 Label 集合
    void AddLabelToReset(QString path, QLabel* label);
    // 重置指定路径对应的所有 Label 头像
    void ResetLabelIcon(QString path);

private:
    AvatarRefreshController();

    QHash<QString, QList<QLabel*>> _path_to_reset_labels;
};

#endif // AVATARREFRESHCONTROLLER_H
