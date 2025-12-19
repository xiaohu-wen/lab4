#include "loginview.h"
#include "ui_loginview.h"
#include "idatabase.h"
#include <QDebug>

LoginView::LoginView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LoginView)
{
    ui->setupUi(this);

    // 手动绑定登录按钮
    QPushButton *loginBtn = ui->btSiginin;
    if (loginBtn) {
        connect(loginBtn, &QPushButton::clicked,
                this, &LoginView::on_btSignin_clicked);
        qDebug() << "✅ 登录按钮已绑定";
    }
}

LoginView::~LoginView()
{
    delete ui;
}

void LoginView::on_btSignin_clicked()
{
    qDebug() << "🔍 登录槽函数触发";

    // 获取输入
    QString userName = ui->inputUserName->text().trimmed();
    QString password = ui->inputUserPassword->text().trimmed();
    qDebug() << "📝 账号：" << userName << " 密码：" << password;

    // 空值校验
    if (userName.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "提示", "账号/密码不能为空！");
        return;
    }

    // 调用数据库登录
    QString status = IDatabase::getInstance().userLogin(userName, password);
    qDebug() << "📊 登录状态：" << status;

    // 结果处理
    if (status == "loginOK") {
        QMessageBox::information(this, "提示", "登录成功！");
        emit loginSuccess();
    } else if (status == "wrongPassword") {
        QMessageBox::warning(this, "提示", "密码错误！");
        ui->inputUserPassword->clear();
    } else if (status == "wrongUsername") {
        QMessageBox::warning(this, "提示", "用户名不存在！");
        ui->inputUserName->clear();
    } else {
        QMessageBox::critical(this, "错误", "登录失败：" + status);
    }
}
