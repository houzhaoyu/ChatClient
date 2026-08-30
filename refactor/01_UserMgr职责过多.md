# 问题 1：UserMgr 职责过多（上帝类）—— 详细重构方案

> 本文档为 [`01_UserMgr职责过多.md`](01_UserMgr职责过多.md) 的详细落地版本。
> 目标：将 `UserMgr` 从"上帝类"拆分为 4 个单一职责管理器 + 1 个 UI 控制器，并给出可逐步实施、每步可独立编译验证的迁移路径。

---

## 1. 现状全景（基于真实调用统计）

`UserMgr` 的公开方法 + slots 共 **43 个**，被 **15 个源文件**、**140 处**调用。按职责域统计如下：

### 1.1 会话 / 当前用户（Session）

| 方法 | 调用文件数 | 主要调用点 |
|---|---|---|
| `GetUid()` | 极高（约 20+） | 全部网络层与 UI 层 |
| `GetToken()` | 高 | `tcpmgr.cpp`、`filetcpmgr.cpp`、`chatpage.cpp`、`userinfopage.cpp` |
| `GetUserInfo()` | 中 | `chatpage.cpp`、`chatdialog.cpp` |
| `GetAvatar()` | 中 | `chatpage.cpp`、`chatuserwid.cpp`、`userinfopage.cpp`、`applyfrienditem.cpp`、`friendinfopage.cpp`、`chatdialog.cpp` |
| `GetName/GetNick/GetIcon/GetDesc` | 低 | `userinfopage.cpp`、`applyfriend.cpp`、`chatdialog.cpp`、`chatuserwid.cpp` |
| `SetUserInfo/SetToken/SetIcon` | 低 | `tcpmgr.cpp`、`userinfopage.cpp` |

### 1.2 好友 / 好友申请（Friend）

| 方法 | 调用文件 |
|---|---|
| `GetFriendById()` | `chatpage.cpp`、`chatuserwid.cpp` |
| `CheckFriendById()` | `chatdialog.cpp`、`contactuserlist.cpp`、`searchlist.cpp` |
| `AddFriend(AuthRsp)` / `AddFriend(AuthInfo)` | `chatdialog.cpp` |
| `AppendApplyList()` / `GetApplyList()` / `AddApplyList()` / `AlreadyApply()` | `tcpmgr.cpp`、`applyfriendpage.cpp`、`chatdialog.cpp` |
| `AppendFriendList()` | `tcpmgr.cpp` |
| `SlotAddFriendRsp()` / `SlotAddFriendAuth()` | 信号槽（→ 转发 `AddFriend`） |

### 1.3 聊天会话（ChatThread）

| 方法 | 调用文件 |
|---|---|
| `GetChatThreadByThreadId()` | `chatdialog.cpp`（约 7 处） |
| `GetChatThreadByUid()` | `chatdialog.cpp` |
| `AddChatThreadData()` | `chatdialog.cpp`（约 3 处） |
| `GetCurLoadData()` / `GetNextLoadData()` | `chatdialog.cpp` |
| `GetLastChatThreadId()` / `SetLastChatThreadId()` | `chatdialog.cpp` |
| `GetThreadIdByUid()` | **未被调用（疑似死代码）** |

### 1.4 分页游标（Paging）

| 方法 | 调用文件 | 状态 |
|---|---|---|
| `GetConListPerPage()` / `UpdateContactLoadedCount()` | `contactuserlist.cpp`、`chatdialog.cpp` | 在用 |
| `IsLoadChatFin()` | `chatuserlist.cpp`、`contactuserlist.cpp` | 在用 |
| `GetChatListPerPage()` / `UpdateChatLoadedCount()` | 仅 `chatdialog.cpp` 中被注释 | 疑似废弃 |
| `IsLoadConFin()` | **未被调用** | 疑似死代码 |

### 1.5 文件传输（Transfer）

| 方法 | 调用文件 |
|---|---|
| `GetTransFileByName()` / `AddTransFile()` / `RmvTransFileByName()` | `tcpmgr.cpp`、`filetcpmgr.cpp`、`chatpage.cpp` |
| `GetFreeUploadFile()` / `GetFreeDownloadFile()` | `filetcpmgr.cpp`（`GetFreeDownloadFile` 疑似死代码） |
| `TransFileIsUploading()` | `filetcpmgr.cpp` |
| `PauseTransFileByName()` / `ResumeTransFileByName()` | `chatpage.cpp` |
| `AddUploadFile()` / `RmvUploadFile()` / `GetUploadInfoByName()` | `userinfopage.cpp`、`filetcpmgr.cpp` |
| `AddDownloadFile()` / `RmvDownloadFile()` / `GetDownloadInfo()` / `IsDownLoading()` | `chatpage.cpp`、`chatdialog.cpp`、`userinfopage.cpp`、`filetcpmgr.cpp` |

### 1.6 UI 相关（越层）

| 方法 | 调用文件 |
|---|---|
| `AddLabelToReset()` | `chatpage.cpp`、`chatdialog.cpp`、`userinfopage.cpp` |
| `ResetLabelIcon()` | `chatdialog.cpp` |

---

## 2. 目标架构

拆分后，`src/common` 下新增 4 个管理器，UI 相关逻辑移入 `src/ui/widgets`：

```
src/common/
    sessionmgr.h/.cpp       SessionMgr     —— 当前用户、token、头像目录
    friendmgr.h/.cpp        FriendMgr      —— 好友、好友申请、分页
    chatthreadmgr.h/.cpp    ChatThreadMgr  —— 会话数据、消息缓存
    transfermgr.h/.cpp      TransferMgr    —— 上传/下载/分片传输状态
    usermgr.h/.cpp          UserMgr        —— 过渡期薄门面（可选保留）
src/ui/widgets/
    avatarrefreshcontroller.h/.cpp —— 头像刷新（QLabel 集合）
```

每个新管理器保持与现有 `UserMgr` **相同的模式**：继承 `Singleton<T>` + `QObject` + `enable_shared_from_this<T>`，这样现有 `XxxMgr::GetInstance()->Method()` 的调用点只需改类名，最小化迁移成本。

---

## 3. 各管理器接口设计（完整签名）

### 3.1 SessionMgr

```cpp
class SessionMgr : public QObject, public Singleton<SessionMgr>,
                   public std::enable_shared_from_this<SessionMgr> {
    Q_OBJECT
public:
    friend class Singleton<SessionMgr>;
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
    QPixmap GetAvatar(const QString& uid, const QString& icon); // 见 §3.5 耦合说明
private:
    SessionMgr() = default;
    std::shared_ptr<UserInfo> _user_info;
    QString _token;
    std::mutex _mtx;
};
```

### 3.2 FriendMgr

```cpp
class FriendMgr : public QObject, public Singleton<FriendMgr>,
                  public std::enable_shared_from_this<FriendMgr> {
    Q_OBJECT
public:
    friend class Singleton<FriendMgr>;
    void AppendApplyList(QJsonArray array);
    std::vector<std::shared_ptr<ApplyInfo>> GetApplyList();
    void AddApplyList(std::shared_ptr<ApplyInfo> app);
    bool AlreadyApply(int uid);
    void AppendFriendList(QJsonArray array);
    bool CheckFriendById(int uid);
    void AddFriend(std::shared_ptr<AuthRsp> auth_rsp);
    void AddFriend(std::shared_ptr<AuthInfo> auth_info);
    std::shared_ptr<UserInfo> GetFriendById(int uid);
    // 分页（联系人）
    std::vector<std::shared_ptr<UserInfo>> GetConListPerPage();
    void UpdateContactLoadedCount();
    bool IsLoadConFin();
public slots:
    void SlotAddFriendRsp(std::shared_ptr<AuthRsp> rsp);
    void SlotAddFriendAuth(std::shared_ptr<AuthInfo> auth);
private:
    FriendMgr() : _contact_loaded(0) {}
    std::vector<std::shared_ptr<ApplyInfo>> _apply_list;
    std::vector<std::shared_ptr<UserInfo>> _friend_list;
    QMap<int, std::shared_ptr<UserInfo>> _friend_map;
    int _contact_loaded;
    std::mutex _mtx;
};
```

> 说明：`_chat_loaded` / `GetChatListPerPage` / `UpdateChatLoadedCount` / `IsLoadChatFin` 在当前代码里已被注释或未被调用，属于**待清理死代码**，拆分时**直接删除**而非迁移。若后续聊天页分页需要，再按联系人分页的同一模板补回。

### 3.3 ChatThreadMgr

```cpp
class ChatThreadMgr : public QObject, public Singleton<ChatThreadMgr>,
                      public std::enable_shared_from_this<ChatThreadMgr> {
    Q_OBJECT
public:
    friend class Singleton<ChatThreadMgr>;
    int GetLastChatThreadId();
    void SetLastChatThreadId(int id);
    void AddChatThreadData(std::shared_ptr<ChatThreadData> chat_thread_data, int other_uid);
    int GetThreadIdByUid(int uid);
    std::shared_ptr<ChatThreadData> GetChatThreadByThreadId(int thread_id);
    std::shared_ptr<ChatThreadData> GetChatThreadByUid(int uid);
    std::shared_ptr<ChatThreadData> GetCurLoadData();
    std::shared_ptr<ChatThreadData> GetNextLoadData();
private:
    ChatThreadMgr() : _cur_load_chat_index(0), _last_chat_thread_id(0) {}
    QMap<int, std::shared_ptr<ChatThreadData>> _chat_map;
    std::vector<int> _chat_thread_ids;
    int _cur_load_chat_index;
    int _last_chat_thread_id;
    QMap<int, int> _uid_to_thread_id;
    std::mutex _mtx;
};
```

### 3.4 TransferMgr

```cpp
class TransferMgr : public QObject, public Singleton<TransferMgr>,
                    public std::enable_shared_from_this<TransferMgr> {
    Q_OBJECT
public:
    friend class Singleton<TransferMgr>;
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
    std::shared_ptr<MsgInfo> GetFreeDownloadFile();
    void PauseTransFileByName(QString name);
    void ResumeTransFileByName(QString name);
    bool TransFileIsUploading(QString name);
private:
    TransferMgr() = default;
    QMap<QString, std::shared_ptr<QFileInfo>> _name_to_upload_info;
    std::mutex _upload_mtx;
    QMap<QString, std::shared_ptr<DownloadInfo>> _name_to_download_info;
    std::mutex _download_mtx;
    QHash<QString, std::shared_ptr<MsgInfo>> _name_to_msg_info;
    std::mutex _trans_mtx;
};
```

### 3.5 已知耦合点：`GetAvatar`

`GetAvatar` 同时依赖「当前 uid」（Session）与「触发头像下载」（Transfer），是当前最纠缠的方法。迁移时**保持签名不变，放入 SessionMgr**，内部通过 `TransferMgr::GetInstance()` 委托下载相关调用（`IsDownLoading` / `AddDownloadFile`）。长期再进一步拆为「纯路径计算」+「UI 触发下载」两步。

### 3.6 AvatarRefreshController（UI 层）

```cpp
class AvatarRefreshController : public QObject {
    Q_OBJECT
public:
    static AvatarRefreshController& Instance(); // 或普通成员注入到 ChatDialog
    void AddLabelToReset(QString path, QLabel* label);
    void ResetLabelIcon(QString path);
private:
    QHash<QString, QList<QLabel*>> _path_to_reset_labels;
    std::mutex _mtx;
};
```

> 该控制器天然属于 UI 生命周期，不必用全局单例，可改为 `ChatDialog` 的成员，通过信号槽与网络层解耦。

---

## 4. 迁移映射表（旧方法 → 新类）

| 旧方法（UserMgr） | 新归属 | 迁移方式 |
|---|---|---|
| `SetUserInfo` / `GetUserInfo` / `SetToken` / `GetToken` / `GetUid` / `GetName` / `GetNick` / `GetIcon` / `SetIcon` / `GetDesc` / `GetAvatar` | `SessionMgr` | 直接搬移 |
| `AppendApplyList` / `GetApplyList` / `AddApplyList` / `AlreadyApply` / `AppendFriendList` / `CheckFriendById` / `AddFriend(x2)` / `GetFriendById` | `FriendMgr` | 直接搬移 |
| `GetConListPerPage` / `UpdateContactLoadedCount` / `IsLoadConFin` | `FriendMgr` | 直接搬移 |
| `SlotAddFriendRsp` / `SlotAddFriendAuth` | `FriendMgr` | 直接搬移 |
| `GetLastChatThreadId` / `SetLastChatThreadId` / `AddChatThreadData` / `GetThreadIdByUid` / `GetChatThreadByThreadId` / `GetChatThreadByUid` / `GetCurLoadData` / `GetNextLoadData` | `ChatThreadMgr` | 直接搬移 |
| `AddUploadFile` / `RmvUploadFile` / `GetUploadInfoByName` | `TransferMgr` | 直接搬移 |
| `IsDownLoading` / `AddDownloadFile` / `RmvDownloadFile` / `GetDownloadInfo` | `TransferMgr` | 直接搬移 |
| `AddTransFile` / `GetTransFileByName` / `RmvTransFileByName` / `GetFreeUploadFile` / `GetFreeDownloadFile` / `PauseTransFileByName` / `ResumeTransFileByName` / `TransFileIsUploading` | `TransferMgr` | 直接搬移 |
| `AddLabelToReset` / `ResetLabelIcon` | `AvatarRefreshController` | 移出 common 层 |
| `GetChatListPerPage` / `UpdateChatLoadedCount` / `IsLoadChatFin` / `GetThreadIdByUid` / `GetFreeDownloadFile` / `IsLoadConFin` | **删除** | 死代码，不迁移 |

---

## 5. 分步实施计划（每步可独立编译）

### Step 0：准备（无行为变化）
1. 备份当前 `usermgr.h/.cpp`。
2. 新建 4 个头文件骨架 + `AvatarRefreshController` 骨架，暂不接入 CMake。
3. 编译通过（未引用新文件，纯验证环境）。

### Step 1：抽取 `TransferMgr`（风险最低，先行试点）
1. 从 `usermgr.h/.cpp` 剪切传输相关成员与方法到 `transfermgr.h/.cpp`。
2. 全局替换调用点：`UserMgr::GetInstance()->` → `TransferMgr::GetInstance()->`（仅针对传输方法，共约 40 处）。
3. `SessionMgr` 尚未建立，`GetAvatar` 内部对 `IsDownLoading`/`AddDownloadFile` 的调用临时保留在 `UserMgr`，改为委托 `TransferMgr::GetInstance()`。
4. 更新 `CMakeLists.txt` 的 `COMMON_SOURCES`。
5. **验收**：编译通过；图片上传/下载、头像下载功能回归测试正常。

### Step 2：抽取 `ChatThreadMgr`
1. 剪切会话相关成员与方法（8 个）。
2. 替换 `chatdialog.cpp` 中的调用（约 20 处）。
3. 更新 CMake。
4. **验收**：聊天会话加载、分页切换、私聊创建回归正常。

### Step 3：抽取 `FriendMgr`
1. 剪切好友/申请/联系人分页相关方法与成员。
2. 替换 `tcpmgr.cpp`、`chatdialog.cpp`、`contactuserlist.cpp`、`searchlist.cpp`、`applyfriendpage.cpp` 等调用（约 20 处）。
3. **同时删除死代码**：`GetChatListPerPage` / `UpdateChatLoadedCount` / `IsLoadChatFin`。
4. 更新 CMake。
5. **验收**：好友列表、好友申请、搜索加好友、联系人分页回归正常。

### Step 4：抽取 `SessionMgr`
1. 剪切会话相关方法与成员（11 个）。
2. 替换 `tcpmgr.cpp`、`chatpage.cpp`、`chatdialog.cpp`、`userinfopage.cpp`、`applyfriend.cpp`、`applyfrienditem.cpp`、`friendinfopage.cpp`、`chatuserwid.cpp`、`searchlist.cpp`、`authenfriend.cpp` 中的调用（约 40 处）。
3. 更新 CMake。
4. **验收**：登录、个人资料、头像显示回归正常。

### Step 5：移出 UI 逻辑 `AvatarRefreshController`
1. 将 `AddLabelToReset` / `ResetLabelIcon` / `_path_to_reset_labels` 移到 `src/ui/widgets/avatarrefreshcontroller`。
2. 替换 `chatpage.cpp`、`chatdialog.cpp`、`userinfopage.cpp` 的调用（3 + 3 处）。
3. 更新 CMake 的 `UI_WIDGET_SOURCES`。
4. **验收**：头像下载完成后自动刷新正常。

### Step 6：清理 `UserMgr`
1. 此时 `UserMgr` 已无任何方法与成员，删除 `usermgr.h/.cpp`。
2. 全量搜索 `UserMgr::` 确认无残留引用。
3. **验收**：全量编译通过，无告警。

---

## 6. 过渡期兼容策略

- **推荐：直接替换**。所有调用点从 `UserMgr::GetInstance()` 改为对应 `XxxMgr::GetInstance()`，因为是纯搬移、签名不变，风险可控。
- **备选：保留薄门面**。若担心一次性改动过大，可在 Step 1~5 期间保留 `UserMgr`，让它的每个方法内部转发到新管理器。但会在终点（Step 6）再删一次，增加一次冗余，故仅在「需要分多个 PR 落地」时采用。

---

## 7. 风险与回滚

| 风险 | 缓解 |
|---|---|
| 跨线程调用（各 Mgr 跑在 `TcpThread`/`FileTcpThread`/UI 线程） | 每个新管理器独立持锁，锁语义与原先一致，不改变线程模型 |
| `GetAvatar` 的 Session/Transfer 耦合 | 见 §3.5，先委托、后拆分 |
| 替换遗漏导致运行期空指针 | Step 6 全量 `Grep "UserMgr::"` 兜底 + 编译期类型检查 |
| 死代码误删 | 死代码清单已在上表列明，删除前再 `Grep` 确认无调用 |
| 回滚 | 每步独立 commit，出问题可单独 revert 该 step |

---

## 8. 验收标准

- [ ] `UserMgr` 已删除，全项目无 `UserMgr::` 引用。
- [ ] 4 个新管理器 + 1 个 UI 控制器均单一职责，无 `QLabel` 依赖进入 `src/common`。
- [ ] 三把 `_mtx` 命名统一为各自语义（`_session_mtx`/`_friend_mtx`/`_chat_mtx`/`_upload_mtx`/`_download_mtx`/`_trans_mtx`）。
- [ ] 死代码（6 个方法）已清除。
- [ ] 全量编译通过，登录/聊天/好友/文件传输/头像下载手工回归通过。

---

## 9. 相关文件

- [`src/common/usermgr.h`](../src/common/usermgr.h)
- [`src/common/usermgr.cpp`](../src/common/usermgr.cpp)
- [`CMakeLists.txt`](../CMakeLists.txt)（`COMMON_SOURCES`、`UI_WIDGET_SOURCES`）
- 主要调用方：`tcpmgr.cpp`、`filetcpmgr.cpp`、`chatdialog.cpp`、`chatpage.cpp`、`userinfopage.cpp`、`contactuserlist.cpp`
