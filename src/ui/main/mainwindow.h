#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

// 自定义头文件
#include "logindialog.h"
#include "registerdialog.h"
#include "resetdialog.h"
#include "chatdialog.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

enum UIStatus{
    LOGIN_UI,
    REGISTER_UI,
    RESET_UI,
    CHAT_UI
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    void SlotSwitchReg();
    void SlotSwitchLogin();
    void SlotSwitchReset();
    void SlotSwitchLogin2();
    void SlotSwitchChat();
    void SlotOffline();
    void SlotExcepConOffline();

private:
    Ui::MainWindow *ui;
    // 登录界面
    LoginDialog * _login_dlg;
    // 注册界面
    RegisterDialog* _register_dlg;
    //重置密码界面
    ResetDialog * _reset_dlg;
    //聊天界面
    ChatDialog * _chat_dlg;

    UIStatus _ui_status;
    void offlineLogin();
};
#endif // MAINWINDOW_H
