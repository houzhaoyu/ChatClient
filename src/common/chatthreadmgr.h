#ifndef CHATTHREADMGR_H
#define CHATTHREADMGR_H

#include <QObject>
#include <memory>
#include <mutex>
#include <QMap>
#include <vector>
#include "singleton.h"
#include "userdata.h"

// 聊天会话管理器：负责会话数据、会话列表、消息缓存的存取
class ChatThreadMgr : public QObject, public Singleton<ChatThreadMgr>,
                      public std::enable_shared_from_this<ChatThreadMgr>
{
    Q_OBJECT
public:
    friend class Singleton<ChatThreadMgr>;
    ~ChatThreadMgr();

    int GetLastChatThreadId();
    void SetLastChatThreadId(int id);
    void AddChatThreadData(std::shared_ptr<ChatThreadData> chat_thread_data, int other_uid);
    std::shared_ptr<ChatThreadData> GetChatThreadByThreadId(int thread_id);
    std::shared_ptr<ChatThreadData> GetChatThreadByUid(int uid);
    std::shared_ptr<ChatThreadData> GetCurLoadData();
    std::shared_ptr<ChatThreadData> GetNextLoadData();

private:
    ChatThreadMgr();

    // 会话id到数据的映射
    QMap<int, std::shared_ptr<ChatThreadData>> _chat_map;
    // 会话id顺序列表
    std::vector<int> _chat_thread_ids;
    // 当前正在加载的会话索引
    int _cur_load_chat_index;
    // 上一个会话id
    int _last_chat_thread_id;
    // 其他用户uid和会话id的映射
    QMap<int, int> _uid_to_thread_id;
    std::mutex _mtx;
};

#endif // CHATTHREADMGR_H
