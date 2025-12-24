#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QMessageBox>
#include "DataManager.h"
#include "User.h"

class AdminWindow;
class ClientWindow;

class LoginWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit LoginWindow(QWidget *parent = nullptr);
    ~LoginWindow();

private slots:
    void onLoginClicked();
    void onRegisterClicked();
    void onAdminLoginClicked();

private:
    void setupUI();
    void loadData();
    void saveData();
    
    QWidget *centralWidget;
    QVBoxLayout *mainLayout;
    
    QLineEdit *loginEdit;
    QLineEdit *passwordEdit;
    QPushButton *loginButton;
    QPushButton *registerButton;
    QPushButton *adminButton;
    
    DataManager *dataManager;
    AdminWindow *adminWindow;
    ClientWindow *clientWindow;
};

#endif // LOGINWINDOW_H


