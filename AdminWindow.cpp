#include "AdminWindow.h"
#include "LoginWindow.h"
#include "Product.h"
#include "User.h"
#include "Order.h"
#include <QHeaderView>
#include <QTimer>
#include <QStringList>
#include <QGroupBox>
#include <QDoubleValidator>
#include <QIntValidator>
#include <ctime>

AdminWindow::AdminWindow(DataManager* dm, QWidget *parent)
    : QMainWindow(parent)
    , dataManager(dm)
{
    setWindowTitle("🔧 Админ-панель");
    setMinimumSize(900, 600);
    
    setupUI();
    
    // Автообновление таблиц каждую секунду
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [this]() {
        refreshOrdersTable();
    });
    timer->start(1000);
}

AdminWindow::~AdminWindow()
{
}

void AdminWindow::setupUI()
{
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    
    // Заголовок
    QLabel *titleLabel = new QLabel("🔧 АДМИН-ПАНЕЛЬ", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(16);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    mainLayout->addWidget(titleLabel);
    
    // Вкладки
    tabWidget = new QTabWidget(this);
    setupProductsTab();
    setupUsersTab();
    setupOrdersTab();
    setupSettingsTab();
    
    mainLayout->addWidget(tabWidget);
    
    // Кнопка назад
    QPushButton *backButton = new QPushButton("← Вернуться", this);
    backButton->setStyleSheet("QPushButton { background-color: #f44336; color: white; padding: 8px; }");
    connect(backButton, &QPushButton::clicked, this, &AdminWindow::onBackClicked);
    mainLayout->addWidget(backButton);
}

void AdminWindow::setupProductsTab()
{
    QWidget *productsTab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(productsTab);
    
    // Таблица товаров
    productsTable = new QTableWidget(this);
    productsTable->setColumnCount(6);
    productsTable->setHorizontalHeaderLabels(QStringList() << "ID" << "Название" << "Цена" << "Категория" << "Скидка" << "В наличии");
    productsTable->horizontalHeader()->setStretchLastSection(true);
    productsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    layout->addWidget(productsTable);
    
    // Форма добавления товара
    QGroupBox *addProductGroup = new QGroupBox("Добавить товар", this);
    QVBoxLayout *addLayout = new QVBoxLayout(addProductGroup);
    
    QHBoxLayout *nameLayout = new QHBoxLayout();
    nameLayout->addWidget(new QLabel("Название:", this));
    productNameEdit = new QLineEdit(this);
    nameLayout->addWidget(productNameEdit);
    addLayout->addLayout(nameLayout);
    
    QHBoxLayout *priceLayout = new QHBoxLayout();
    priceLayout->addWidget(new QLabel("Цена:", this));
    productPriceEdit = new QLineEdit(this);
    productPriceEdit->setValidator(new QDoubleValidator(0, 10000, 2, this));
    priceLayout->addWidget(productPriceEdit);
    addLayout->addLayout(priceLayout);
    
    QHBoxLayout *categoryLayout = new QHBoxLayout();
    categoryLayout->addWidget(new QLabel("Категория:", this));
    productCategoryCombo = new QComboBox(this);
    productCategoryCombo->addItems(QStringList() << "Бургер" << "Закуска" << "Напиток" << "Комбо" << "Десерт" << "Другое");
    categoryLayout->addWidget(productCategoryCombo);
    addLayout->addLayout(categoryLayout);
    
    addProductButton = new QPushButton("Добавить товар", this);
    addProductButton->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; padding: 8px; }");
    connect(addProductButton, &QPushButton::clicked, this, &AdminWindow::onAddProductClicked);
    addLayout->addWidget(addProductButton);
    
    layout->addWidget(addProductGroup);
    
    // Форма установки скидки
    QGroupBox *discountGroup = new QGroupBox("Установить скидку", this);
    QVBoxLayout *discountLayout = new QVBoxLayout(discountGroup);
    
    QHBoxLayout *discountIdLayout = new QHBoxLayout();
    discountIdLayout->addWidget(new QLabel("ID товара:", this));
    discountProductIdEdit = new QLineEdit(this);
    discountProductIdEdit->setValidator(new QIntValidator(1, 10000, this));
    discountIdLayout->addWidget(discountProductIdEdit);
    discountLayout->addLayout(discountIdLayout);
    
    QHBoxLayout *discountPercentLayout = new QHBoxLayout();
    discountPercentLayout->addWidget(new QLabel("Скидка (%):", this));
    discountPercentEdit = new QLineEdit(this);
    discountPercentEdit->setValidator(new QDoubleValidator(0, 100, 2, this));
    discountPercentLayout->addWidget(discountPercentEdit);
    discountLayout->addLayout(discountPercentLayout);
    
    setDiscountButton = new QPushButton("Установить скидку", this);
    setDiscountButton->setStyleSheet("QPushButton { background-color: #FF9800; color: white; padding: 8px; }");
    connect(setDiscountButton, &QPushButton::clicked, this, &AdminWindow::onSetDiscountClicked);
    discountLayout->addWidget(setDiscountButton);
    
    layout->addWidget(discountGroup);

    // Форма удаления товара
    QGroupBox *deleteGroup = new QGroupBox("Удалить товар", this);
    QVBoxLayout *deleteLayout = new QVBoxLayout(deleteGroup);
    QHBoxLayout *deleteIdLayout = new QHBoxLayout();
    deleteIdLayout->addWidget(new QLabel("ID товара:", this));
    deleteProductIdEdit = new QLineEdit(this);
    deleteProductIdEdit->setValidator(new QIntValidator(1, 10000, this));
    deleteIdLayout->addWidget(deleteProductIdEdit);
    deleteLayout->addLayout(deleteIdLayout);

    deleteProductButton = new QPushButton("Удалить товар", this);
    deleteProductButton->setStyleSheet("QPushButton { background-color: #e53935; color: white; padding: 8px; }");
    connect(deleteProductButton, &QPushButton::clicked, this, &AdminWindow::onDeleteProductClicked);
    deleteLayout->addWidget(deleteProductButton);

    layout->addWidget(deleteGroup);
    
    tabWidget->addTab(productsTab, "Товары");
    refreshProductsTable();
}

void AdminWindow::setupUsersTab()
{
    QWidget *usersTab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(usersTab);
    
    usersTable = new QTableWidget(this);
    usersTable->setColumnCount(4);
    usersTable->setHorizontalHeaderLabels(QStringList() << "ID" << "Логин" << "Роль" << "Баланс (BYN)");
    usersTable->horizontalHeader()->setStretchLastSection(true);
    layout->addWidget(usersTable);

    // Блок удаления пользователя
    QGroupBox *deleteUserGroup = new QGroupBox("Удалить пользователя", this);
    QVBoxLayout *deleteUserLayout = new QVBoxLayout(deleteUserGroup);
    QHBoxLayout *deleteUserIdLayout = new QHBoxLayout();
    deleteUserIdLayout->addWidget(new QLabel("ID пользователя:", this));
    deleteUserIdEdit = new QLineEdit(this);
    deleteUserIdEdit->setValidator(new QIntValidator(0, 100000, this));
    deleteUserIdLayout->addWidget(deleteUserIdEdit);
    deleteUserLayout->addLayout(deleteUserIdLayout);

    deleteUserButton = new QPushButton("Удалить пользователя", this);
    deleteUserButton->setStyleSheet("QPushButton { background-color: #e53935; color: white; padding: 8px; }");
    connect(deleteUserButton, &QPushButton::clicked, this, &AdminWindow::onDeleteUserClicked);
    deleteUserLayout->addWidget(deleteUserButton);

    layout->addWidget(deleteUserGroup);

    tabWidget->addTab(usersTab, "Пользователи");
    refreshUsersTable();
}

void AdminWindow::setupOrdersTab()
{
    QWidget *ordersTab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(ordersTab);
    
    ordersTable = new QTableWidget(this);
    ordersTable->setColumnCount(5);
    ordersTable->setHorizontalHeaderLabels(QStringList() << "ID" << "Пользователь" << "Сумма" << "Статус" << "Адрес");
    ordersTable->horizontalHeader()->setStretchLastSection(true);
    layout->addWidget(ordersTable);
    
    tabWidget->addTab(ordersTab, "Заказы");
    refreshOrdersTable();
}

void AdminWindow::setupSettingsTab()
{
    QWidget *settingsTab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(settingsTab);
    
    QGroupBox *timeGroup = new QGroupBox("Настройки времени доставки", this);
    QVBoxLayout *timeLayout = new QVBoxLayout(timeGroup);
    
    QHBoxLayout *createdLayout = new QHBoxLayout();
    createdLayout->addWidget(new QLabel("Время в статусе 'Создан' (сек):", this));
    createdDurationSpin = new QSpinBox(this);
    createdDurationSpin->setRange(1, 3600);
    createdDurationSpin->setValue(Order::getCreatedDuration());
    createdLayout->addWidget(createdDurationSpin);
    timeLayout->addLayout(createdLayout);
    
    QHBoxLayout *onWayLayout = new QHBoxLayout();
    onWayLayout->addWidget(new QLabel("Время в пути (сек):", this));
    onWayDurationSpin = new QSpinBox(this);
    onWayDurationSpin->setRange(1, 3600);
    onWayDurationSpin->setValue(Order::getOnWayDuration());
    onWayLayout->addWidget(onWayDurationSpin);
    timeLayout->addLayout(onWayLayout);
    
    updateTimeButton = new QPushButton("Обновить настройки", this);
    updateTimeButton->setStyleSheet("QPushButton { background-color: #2196F3; color: white; padding: 8px; }");
    connect(updateTimeButton, &QPushButton::clicked, this, &AdminWindow::onUpdateDeliveryTimeClicked);
    timeLayout->addWidget(updateTimeButton);
    
    layout->addWidget(timeGroup);
    layout->addStretch();
    
    tabWidget->addTab(settingsTab, "Настройки");
}

void AdminWindow::refreshProductsTable()
{
    productsTable->setRowCount(0);
    const auto& products = dataManager->getAllProducts();
    
    for (const auto& product : products) {
        int row = productsTable->rowCount();
        productsTable->insertRow(row);
        
        productsTable->setItem(row, 0, new QTableWidgetItem(QString::number(product.getId())));
        productsTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(product.getName())));
        productsTable->setItem(row, 2, new QTableWidgetItem(QString::number(product.getFinalPrice(), 'f', 2) + " BYN"));
        productsTable->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(Product::categoryToString(product.getCategory()))));
        
        if (product.getHasDiscount()) {
            productsTable->setItem(row, 4, new QTableWidgetItem(QString::number(product.getDiscountPercent(), 'f', 1) + "%"));
        } else {
            productsTable->setItem(row, 4, new QTableWidgetItem("Нет"));
        }
        
        productsTable->setItem(row, 5, new QTableWidgetItem(product.getIsAvailable() ? "Да" : "Нет"));
    }
}

void AdminWindow::refreshUsersTable()
{
    usersTable->setRowCount(0);
    const auto& users = dataManager->getAllUsers();
    
    for (const auto& user : users) {
        int row = usersTable->rowCount();
        usersTable->insertRow(row);
        
        usersTable->setItem(row, 0, new QTableWidgetItem(QString::number(user.getId())));
        usersTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(user.getLogin())));
        usersTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(User::roleToString(user.getRole()))));
        usersTable->setItem(row, 3, new QTableWidgetItem(QString::number(user.getBalance(), 'f', 2)));
    }
}

void AdminWindow::refreshOrdersTable()
{
    // Обновляем статусы всех заказов
    dataManager->updateAllOrders();
    
    ordersTable->setRowCount(0);
    const auto& orders = dataManager->getAllOrders();
    
    for (const auto& order : orders) {
        int row = ordersTable->rowCount();
        ordersTable->insertRow(row);
        
        ordersTable->setItem(row, 0, new QTableWidgetItem(QString::number(order.getId())));
        
        User* user = dataManager->getUserById(order.getUserId());
        QString userName = user ? QString::fromStdString(user->getLogin()) : "Неизвестно";
        ordersTable->setItem(row, 1, new QTableWidgetItem(userName));
        
        ordersTable->setItem(row, 2, new QTableWidgetItem(QString::number(order.getTotalAmount(), 'f', 2) + " BYN"));
        ordersTable->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(Order::statusToString(order.getStatus()))));
        ordersTable->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(order.getDeliveryAddress())));
    }
}

void AdminWindow::onAddProductClicked()
{
    QString name = productNameEdit->text();
    QString priceStr = productPriceEdit->text();
    
    if (name.isEmpty() || priceStr.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Заполните все поля!");
        return;
    }
    
    double price = priceStr.toDouble();
    if (price <= 0) {
        QMessageBox::warning(this, "Ошибка", "Цена должна быть больше 0!");
        return;
    }
    
    ProductCategory category = static_cast<ProductCategory>(productCategoryCombo->currentIndex());
    Product newProduct(name.toStdString(), price, category);
    dataManager->addProduct(newProduct);
    
    QMessageBox::information(this, "Успех", "Товар добавлен!");
    productNameEdit->clear();
    productPriceEdit->clear();
    refreshProductsTable();
    persistData();
}

void AdminWindow::onSetDiscountClicked()
{
    QString idStr = discountProductIdEdit->text();
    QString percentStr = discountPercentEdit->text();
    
    if (idStr.isEmpty() || percentStr.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Заполните все поля!");
        return;
    }
    
    int id = idStr.toInt();
    double percent = percentStr.toDouble();
    
    if (percent < 0 || percent > 100) {
        QMessageBox::warning(this, "Ошибка", "Скидка должна быть от 0 до 100%!");
        return;
    }
    
    Product* product = dataManager->getProductById(id);
    if (!product) {
        QMessageBox::warning(this, "Ошибка", "Товар не найден!");
        return;
    }
    
    product->setDiscount(percent);
    QMessageBox::information(this, "Успех", "Скидка установлена!");
    discountProductIdEdit->clear();
    discountPercentEdit->clear();
    refreshProductsTable();
    persistData();
}

void AdminWindow::onDeleteProductClicked()
{
    QString idStr = deleteProductIdEdit->text();
    if (idStr.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите ID товара!");
        return;
    }

    int id = idStr.toInt();
    if (dataManager->removeProductById(id)) {
        QMessageBox::information(this, "Успех", "Товар удален.");
        deleteProductIdEdit->clear();
        refreshProductsTable();
        persistData();
    } else {
        QMessageBox::warning(this, "Ошибка", "Товар с таким ID не найден.");
    }
}

void AdminWindow::onDeleteUserClicked()
{
    QString idStr = deleteUserIdEdit->text();
    if (idStr.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите ID пользователя!");
        return;
    }

    int id = idStr.toInt();
    if (id == 0) {
        QMessageBox::warning(this, "Ошибка", "Нельзя удалить администратора.");
        return;
    }

    if (dataManager->removeUserById(id)) {
        // Удаляем все заказы пользователя
        dataManager->removeOrdersByUserId(id);
        QMessageBox::information(this, "Успех", "Пользователь удален.");
        deleteUserIdEdit->clear();
        refreshUsersTable();
        refreshOrdersTable();
        persistData();
    } else {
        QMessageBox::warning(this, "Ошибка", "Пользователь не найден.");
    }
}

void AdminWindow::onUpdateDeliveryTimeClicked()
{
    int created = createdDurationSpin->value();
    int onWay = onWayDurationSpin->value();
    
    Order::setCreatedDuration(created);
    Order::setOnWayDuration(onWay);
    
    QMessageBox::information(this, "Успех", "Настройки обновлены!");
    persistData();
}

void AdminWindow::onBackClicked()
{
    LoginWindow* loginWindow = qobject_cast<LoginWindow*>(parent());
    if (loginWindow) {
        loginWindow->show();
    }
    this->close();
}

void AdminWindow::persistData()
{
    dataManager->saveAll();
}

