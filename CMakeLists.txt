cmake_minimum_required(VERSION 3.16)

project(ChatApp VERSION 1.0 LANGUAGES CXX)

# --- Qt 相关配置 ---
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 自动处理 Qt 的元对象编译(MOC)、UI转换(UIC)和资源编译(RCC)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# 查找所需的 Qt 模块
find_package(Qt6 REQUIRED COMPONENTS Widgets Network)
# 如果你使用的是 Qt5，请取消下面行的注释并注释掉上面的 Qt6 行
# find_package(Qt5 REQUIRED COMPONENTS Widgets Network)

# --- 收集源文件 ---

# 1. 通用逻辑
set(COMMON_SOURCES
    src/common/global.cpp
    src/common/global.h
    src/common/userdata.cpp
    src/common/userdata.h
    src/common/sessionmgr.cpp
    src/common/sessionmgr.h
    src/common/friendmgr.cpp
    src/common/friendmgr.h
    src/common/chatthreadmgr.cpp
    src/common/chatthreadmgr.h
    src/common/transfermgr.cpp
    src/common/transfermgr.h
    src/common/singleton.h
)

# 2. 网络模块
set(NETWORK_SOURCES
    src/network/httpmgr.cpp
    src/network/httpmgr.h
    src/network/tcpmgr.cpp
    src/network/tcpmgr.h
    src/network/filetcpmgr.cpp
    src/network/filetcpmgr.h
)

# 3. UI 模块 - 认证 (包含 .ui 文件)
set(UI_AUTH_SOURCES
    src/ui/auth/logindialog.cpp
    src/ui/auth/logindialog.h
    src/ui/auth/logindialog.ui
    src/ui/auth/registerdialog.cpp
    src/ui/auth/registerdialog.h
    src/ui/auth/registerdialog.ui
    src/ui/auth/resetdialog.cpp
    src/ui/auth/resetdialog.h
    src/ui/auth/resetdialog.ui
    src/ui/auth/loadingdlg.cpp
    src/ui/auth/loadingdlg.h
    src/ui/auth/loadingdlg.ui
)

# 4. UI 模块 - 主界面
set(UI_MAIN_SOURCES
    src/ui/main/mainwindow.cpp
    src/ui/main/mainwindow.h
    src/ui/main/mainwindow.ui
    src/ui/main/chatdialog.cpp
    src/ui/main/chatdialog.h
    src/ui/main/chatdialog.ui
    src/ui/main/userinfopage.cpp
    src/ui/main/userinfopage.h
    src/ui/main/userinfopage.ui
)

# 5. UI 模块 - 聊天组件
set(UI_CHAT_SOURCES
    src/ui/chat/chatpage.cpp
    src/ui/chat/chatpage.h
    src/ui/chat/chatpage.ui
    src/ui/chat/chatview.cpp
    src/ui/chat/chatview.h
    src/ui/chat/chatuserlist.cpp
    src/ui/chat/chatuserlist.h
    src/ui/chat/chatuserwid.cpp
    src/ui/chat/chatuserwid.h
    src/ui/chat/chatuserwid.ui
    src/ui/chat/messagetextedit.cpp
    src/ui/chat/messagetextedit.h
    src/ui/chat/contactuserlist.cpp
    src/ui/chat/contactuserlist.h
    src/ui/chat/customizeedit.cpp
    src/ui/chat/customizeedit.h
    src/ui/chat/grouptipitem.cpp
    src/ui/chat/grouptipitem.h
    src/ui/chat/grouptipitem.ui
)

# 6. UI 模块 - 搜索组件
set(UI_SEARCH_SOURCES
    src/ui/search/searchedit.cpp
    src/ui/search/searchedit.h
    src/ui/search/searchlist.cpp
    src/ui/search/searchlist.h
    src/ui/search/adduseritem.cpp
    src/ui/search/adduseritem.h
    src/ui/search/adduseritem.ui
    src/ui/search/applyfriend.cpp
    src/ui/search/applyfriend.h
    src/ui/search/applyfriend.ui
    src/ui/search/applyfrienditem.cpp
    src/ui/search/applyfrienditem.h
    src/ui/search/applyfrienditem.ui
    src/ui/search/applyfriendpage.cpp
    src/ui/search/applyfriendpage.h
    src/ui/search/applyfriendpage.ui
    src/ui/search/authenfriend.cpp
    src/ui/search/authenfriend.h
    src/ui/search/authenfriend.ui
    src/ui/search/applyfriendlist.cpp
    src/ui/search/applyfriendlist.h
    src/ui/search/findsuccessdlg.cpp
    src/ui/search/findsuccessdlg.h
    src/ui/search/findsuccessdlg.ui
    src/ui/search/findfaildlg.cpp
    src/ui/search/findfaildlg.h
    src/ui/search/findfaildlg.ui
    src/ui/search/friendinfopage.cpp
    src/ui/search/friendinfopage.h
    src/ui/search/friendinfopage.ui
)

# 7. UI 模块 - 通用小部件 (Widgets)
set(UI_WIDGET_SOURCES
    src/ui/widgets/clickedbtn.cpp
    src/ui/widgets/clickedbtn.h
    src/ui/widgets/clickedlabel.cpp
    src/ui/widgets/clickedlabel.h
    src/ui/widgets/statewidget.cpp
    src/ui/widgets/statewidget.h
    src/ui/widgets/timerbtn.cpp
    src/ui/widgets/timerbtn.h
    src/ui/widgets/listitembase.cpp
    src/ui/widgets/listitembase.h
    src/ui/widgets/statelabel.cpp
    src/ui/widgets/statelabel.h
    src/ui/widgets/friendlabel.cpp
    src/ui/widgets/friendlabel.h
    src/ui/widgets/friendlabel.ui
    src/ui/widgets/invaliditem.cpp
    src/ui/widgets/invaliditem.h
    src/ui/widgets/conuseritem.cpp
    src/ui/widgets/conuseritem.h
    src/ui/widgets/conuseritem.ui
    src/ui/widgets/lineitem.cpp
    src/ui/widgets/lineitem.h
    src/ui/widgets/lineitem.ui
    src/ui/widgets/imagecropperdialog.cpp
    src/ui/widgets/imagecropperdialog.h
    src/ui/widgets/imagecropperdialog.ui
    src/ui/widgets/imagecropperlabel.cpp
    src/ui/widgets/imagecropperlabel.h
    src/ui/widgets/clickedoncelabel.cpp
    src/ui/widgets/clickedoncelabel.h
    src/ui/widgets/clickablelabel.cpp
    src/ui/widgets/clickablelabel.h
    src/ui/widgets/avatarrefreshcontroller.cpp
    src/ui/widgets/avatarrefreshcontroller.h
)

# 8. UI 模块 - 气泡系统 (Bubbles)
set(UI_BUBBLE_SOURCES
    src/ui/bubbles/bubbleframe.cpp
    src/ui/bubbles/bubbleframe.h
    src/ui/bubbles/chatitembase.cpp
    src/ui/bubbles/chatitembase.h
    src/ui/bubbles/textbubble.cpp
    src/ui/bubbles/textbubble.h
    src/ui/bubbles/picturebubble.cpp
    src/ui/bubbles/picturebubble.h
)

# 9. 资源文件
set(RESOURCES
    res/rc.qrc
)

# --- 定义可执行文件 ---

# Windows 下增加 WIN32 属性以隐藏控制台窗口
add_executable(ChatApp
    main.cpp
    ${COMMON_SOURCES}
    ${NETWORK_SOURCES}
    ${UI_AUTH_SOURCES}
    ${UI_MAIN_SOURCES}
    ${UI_CHAT_SOURCES}
    ${UI_SEARCH_SOURCES}
    ${UI_WIDGET_SOURCES}
    ${UI_BUBBLE_SOURCES}
    ${RESOURCES}
)

# --- 配置包含路径 ---
# 这样你可以在代码中直接写 #include "logindialog.h" 而不需要写全路径
target_include_directories(ChatApp PRIVATE
    src/common
    src/network
    src/ui/auth
    src/ui/main
    src/ui/chat
    src/ui/search
    src/ui/widgets
    src/ui/bubbles
)

# --- 链接库 ---
target_link_libraries(ChatApp PRIVATE
    Qt6::Widgets
    Qt6::Network
)

# --- 处理配置文件 (config.ini) ---
# 在编译完成后，将 config.ini 拷贝到可执行文件所在的目录
add_custom_command(TARGET ChatApp POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
    "${CMAKE_CURRENT_SOURCE_DIR}/config.ini"
    "$<TARGET_FILE_DIR:ChatApp>/config.ini"
)

# 针对 Windows 的额外处理（可选）
if(WIN32)
    set_target_properties(ChatApp PROPERTIES WIN32_EXECUTABLE TRUE)
endif()
