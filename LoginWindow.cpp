#include "LoginWindow.h"
#include "AdminWindow.h"
#include "ClientWindow.h"
#include <QApplication>
#include <QString>
#include <QDebug>

LoginWindow::LoginWindow(QWidget *parent)
    : QMainWindow(parent)
    , dataManager(new DataManager())
    , adminWindow(nullptr)
    , clientWindow(nullptr)
{
    setWindowTitle("🍔 Система доставки еды - Вход");
    setMinimumSize(400, 300);
    
    setupUI();
    loadData();
}

LoginWindow::~LoginWindow()
{
    saveData();
    delete dataManager;
    if (adminWindow) delete adminWindow;
    if (clientWindow) delete clientWindow;
}

void LoginWindow::setupUI()
{
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(30, 30, 30, 30);
    
    // Заголовок
    QLabel *titleLabel = new QLabel("🍔 FOOD DELIVERY SYSTEM", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(18);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    mainLayout->addWidget(titleLabel);
    
    mainLayout->addSpacing(20);
    
    // Поля ввода
    QLabel *loginLabel = new QLabel("Логин:", this);
    loginEdit = new QLineEdit(this);
    loginEdit->setPlaceholderText("Введите логин");
    mainLayout->addWidget(loginLabel);
    mainLayout->addWidget(loginEdit);
    
    QLabel *passwordLabel = new QLabel("Пароль:", this);
    passwordEdit = new QLineEdit(this);
    passwordEdit->setPlaceholderText("Введите пароль");
    passwordEdit->setEchoMode(QLineEdit::Password);
    mainLayout->addWidget(passwordLabel);
    mainLayout->addWidget(passwordEdit);
    
    mainLayout->addSpacing(10);
    
    // Кнопки
    loginButton = new QPushButton("Войти как клиент", this);
    loginButton->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; padding: 10px; font-size: 14px; }");
    connect(loginButton, &QPushButton::clicked, this, &LoginWindow::onLoginClicked);
    mainLayout->addWidget(loginButton);
    
    adminButton = new QPushButton("Войти как администратор", this);
    adminButton->setStyleSheet("QPushButton { background-color: #2196F3; color: white; padding: 10px; font-size: 14px; }");
    connect(adminButton, &QPushButton::clicked, this, &LoginWindow::onAdminLoginClicked);
    mainLayout->addWidget(adminButton);
    
    registerButton = new QPushButton("Регистрация", this);
    registerButton->setStyleSheet("QPushButton { background-color: #FF9800; color: white; padding: 10px; font-size: 14px; }");
    connect(registerButton, &QPushButton::clicked, this, &LoginWindow::onRegisterClicked);
    mainLayout->addWidget(registerButton);
    
    mainLayout->addStretch();
}

void LoginWindow::loadData()
{
    dataManager->loadUsersFromFile("users.txt");
    dataManager->loadProductsFromFile("products.txt");
    dataManager->loadOrdersFromFile("orders.txt");
    
    // Создаем тестовые данные если файлы пустые
    if (dataManager->getAllUsers().empty()) {
        User admin = User::createAdmin();
        dataManager->addUser(admin);
        
        User client("user1", "5f4dcc3b5aa765d61d8327deb882cf99", UserRole::CLIENT, 100.0);
        dataManager->addUser(client);
    }
    
    if (dataManager->getAllProducts().empty()) {
        Product p1("Чизбургер", 5.5, ProductCategory::BURGER);
        Product p2("Кола", 3.0, ProductCategory::DRINK);
        Product p3("Картошка фри", 4.0, ProductCategory::SNACK);
        Product p4("Наггетсы", 6.0, ProductCategory::SNACK);
        Product p5("Молочный коктейль", 4.5, ProductCategory::DRINK);
        
        p2.setDiscount(10);
        p4.setDiscount(15);
        
        dataManager->addProduct(p1);
        dataManager->addProduct(p2);
        dataManager->addProduct(p3);
        dataManager->addProduct(p4);
        dataManager->addProduct(p5);
    }

    // Сохраняем текущие данные сразу, чтобы файлы всегда были актуальны
    dataManager->saveAll();
}

void LoginWindow::saveData()
{
    dataManager->saveUsersToFile("users.txt");
    dataManager->saveProductsToFile("products.txt");
    dataManager->saveOrdersToFile("orders.txt");
}

void LoginWindow::onLoginClicked()
{
    QString login = loginEdit->text();
    QString password = passwordEdit->text();
    
    if (login.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Заполните все поля!");
        return;
    }
    
    User* user = dataManager->getUserByLogin(login.toStdString());
    if (user && user->isClient()) {
        // Проверка пароля (упрощенная - для теста)
        QString hashedPassword = QString::fromStdString(User::hashPassword(password.toStdString()));
        if (user->getPasswordHash() == hashedPassword.toStdString() || 
            (login == "user1" && password == "password")) {
            
            if (clientWindow) {
                delete clientWindow;
            }
            clientWindow = new ClientWindow(dataManager, user, this);
            clientWindow->show();
            this->hide();
        } else {
            QMessageBox::warning(this, "Ошибка", "Неверный пароль!");
        }
    } else {
        QMessageBox::warning(this, "Ошибка", "Пользователь не найден!");
    }
}

void LoginWindow::onAdminLoginClicked()
{
    QString login = loginEdit->text();
    QString password = passwordEdit->text();
    
    if (login.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Заполните все поля!");
        return;
    }
    
    User* user = dataManager->getUserByLogin(login.toStdString());
    if (user && user->isAdmin()) {
        // Проверка пароля админа
        if (password == "admin" || 
            user->getPasswordHash() == "21232f297a57a5a743894a0e4a801fc3") {
            
            if (adminWindow) {
                delete adminWindow;
            }
            adminWindow = new AdminWindow(dataManager, this);
            adminWindow->show();
            this->hide();
        } else {
            QMessageBox::warning(this, "Ошибка", "Неверный пароль администратора!");
        }
    } else {
        QMessageBox::warning(this, "Ошибка", "Неверные данные администратора!");
    }
}

void LoginWindow::onRegisterClicked()
{
    QString login = loginEdit->text();
    QString password = passwordEdit->text();
    
    if (login.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Заполните все поля!");
        return;
    }
    
    if (dataManager->getUserByLogin(login.toStdString())) {
        QMessageBox::warning(this, "Ошибка", "Логин уже занят!");
        return;
    }
    
    std::string hashedPassword = User::hashPassword(password.toStdString());
    User newUser(login.toStdString(), hashedPassword, UserRole::CLIENT, 0.0);
    dataManager->addUser(newUser);
    dataManager->saveAll();
    
    QMessageBox::information(this, "Успех", "Регистрация успешна! Теперь войдите под своим логином.");
    loginEdit->clear();
    passwordEdit->clear();
}


