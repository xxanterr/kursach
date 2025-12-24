#include "ClientWindow.h"
#include "LoginWindow.h"
#include "Product.h"
#include "Order.h"
#include <QHeaderView>
#include <QTimer>
#include <QStringList>
#include <QGroupBox>
#include <QDoubleValidator>

ClientWindow::ClientWindow(DataManager* dm, User* user, QWidget *parent)
    : QMainWindow(parent)
    , dataManager(dm)
    , currentUser(user)
    , cart(new Cart(user->getId()))
{
    setWindowTitle("👤 Клиент: " + QString::fromStdString(user->getLogin()));
    setMinimumSize(900, 600);
    
    setupUI();
    
    // Автообновление заказов каждую секунду
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [this]() {
        refreshOrdersTable();
    });
    timer->start(1000);
}

ClientWindow::~ClientWindow()
{
    delete cart;
}

void ClientWindow::setupUI()
{
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    
    // Заголовок и баланс
    QHBoxLayout *headerLayout = new QHBoxLayout();
    QLabel *titleLabel = new QLabel("👤 КЛИЕНТ: " + QString::fromStdString(currentUser->getLogin()), this);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(16);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    headerLayout->addWidget(titleLabel);
    
    balanceLabel = new QLabel("💰 Баланс: " + QString::number(currentUser->getBalance(), 'f', 2) + " BYN", this);
    QFont balanceFont = balanceLabel->font();
    balanceFont.setPointSize(14);
    balanceFont.setBold(true);
    balanceLabel->setFont(balanceFont);
    balanceLabel->setStyleSheet("color: #4CAF50;");
    headerLayout->addStretch();
    headerLayout->addWidget(balanceLabel);
    
    mainLayout->addLayout(headerLayout);
    
    // Пополнение баланса
    QHBoxLayout *depositLayout = new QHBoxLayout();
    depositLayout->addWidget(new QLabel("Пополнить баланс:", this));
    depositEdit = new QLineEdit(this);
    depositEdit->setPlaceholderText("Сумма");
    depositEdit->setValidator(new QDoubleValidator(0, 10000, 2, this));
    depositLayout->addWidget(depositEdit);
    depositButton = new QPushButton("Пополнить", this);
    depositButton->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; padding: 6px; }");
    connect(depositButton, &QPushButton::clicked, this, &ClientWindow::onDepositClicked);
    depositLayout->addWidget(depositButton);
    mainLayout->addLayout(depositLayout);
    
    // Вкладки
    QTabWidget *tabWidget = new QTabWidget(this);
    setupMenuTab(tabWidget);
    setupCartTab(tabWidget);
    setupOrdersTab(tabWidget);
    
    mainLayout->addWidget(tabWidget);
    
    // Кнопка назад
    QPushButton *backButton = new QPushButton("← Выйти", this);
    backButton->setStyleSheet("QPushButton { background-color: #f44336; color: white; padding: 8px; }");
    connect(backButton, &QPushButton::clicked, this, &ClientWindow::onBackClicked);
    mainLayout->addWidget(backButton);
}

void ClientWindow::setupMenuTab(QTabWidget* tabWidget)
{
    QWidget *menuTab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(menuTab);
    
    // Таблица товаров
    productsTable = new QTableWidget(this);
    productsTable->setColumnCount(5);
    productsTable->setHorizontalHeaderLabels(QStringList() << "ID" << "Название" << "Цена" << "Категория" << "В наличии");
    productsTable->horizontalHeader()->setStretchLastSection(true);
    productsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    layout->addWidget(productsTable);
    
    // Форма добавления в корзину
    QHBoxLayout *addLayout = new QHBoxLayout();
    addLayout->addWidget(new QLabel("Количество:", this));
    quantitySpin = new QSpinBox(this);
    quantitySpin->setRange(1, 100);
    quantitySpin->setValue(1);
    addLayout->addWidget(quantitySpin);
    
    addToCartButton = new QPushButton("Добавить в корзину", this);
    addToCartButton->setStyleSheet("QPushButton { background-color: #2196F3; color: white; padding: 8px; }");
    connect(addToCartButton, &QPushButton::clicked, this, &ClientWindow::onAddToCartClicked);
    addLayout->addWidget(addToCartButton);
    addLayout->addStretch();
    
    layout->addLayout(addLayout);
    
    tabWidget->addTab(menuTab, "Меню");
    refreshProductsTable();
}

void ClientWindow::setupCartTab(QTabWidget* tabWidget)
{
    QWidget *cartTab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(cartTab);
    
    // Таблица корзины
    cartTable = new QTableWidget(this);
    cartTable->setColumnCount(4);
    cartTable->setHorizontalHeaderLabels(QStringList() << "ID" << "Название" << "Количество" << "Цена");
    cartTable->horizontalHeader()->setStretchLastSection(true);
    cartTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    layout->addWidget(cartTable);
    
    // Итого
    cartTotalLabel = new QLabel("💰 Итого: 0.00 BYN", this);
    QFont totalFont = cartTotalLabel->font();
    totalFont.setPointSize(14);
    totalFont.setBold(true);
    cartTotalLabel->setFont(totalFont);
    cartTotalLabel->setStyleSheet("color: #2196F3;");
    layout->addWidget(cartTotalLabel);
    
    // Кнопки управления корзиной
    QHBoxLayout *cartButtonsLayout = new QHBoxLayout();
    removeFromCartButton = new QPushButton("Удалить из корзины", this);
    removeFromCartButton->setStyleSheet("QPushButton { background-color: #f44336; color: white; padding: 8px; }");
    connect(removeFromCartButton, &QPushButton::clicked, this, &ClientWindow::onRemoveFromCartClicked);
    cartButtonsLayout->addWidget(removeFromCartButton);
    cartButtonsLayout->addStretch();
    layout->addLayout(cartButtonsLayout);
    
    // Оформление заказа
    QGroupBox *checkoutGroup = new QGroupBox("Оформить заказ", this);
    QVBoxLayout *checkoutLayout = new QVBoxLayout(checkoutGroup);
    
    QHBoxLayout *addressLayout = new QHBoxLayout();
    addressLayout->addWidget(new QLabel("Адрес доставки:", this));
    addressEdit = new QLineEdit(this);
    addressEdit->setPlaceholderText("Введите адрес доставки");
    addressLayout->addWidget(addressEdit);
    checkoutLayout->addLayout(addressLayout);
    
    checkoutButton = new QPushButton("Оформить заказ", this);
    checkoutButton->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; padding: 10px; font-size: 14px; }");
    connect(checkoutButton, &QPushButton::clicked, this, &ClientWindow::onCheckoutClicked);
    checkoutLayout->addWidget(checkoutButton);
    
    layout->addWidget(checkoutGroup);
    
    tabWidget->addTab(cartTab, "Корзина");
    refreshCartTable();
}

void ClientWindow::setupOrdersTab(QTabWidget* tabWidget)
{
    QWidget *ordersTab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(ordersTab);
    
    ordersTable = new QTableWidget(this);
    ordersTable->setColumnCount(5);
    ordersTable->setHorizontalHeaderLabels(QStringList() << "ID" << "Сумма" << "Статус" << "Адрес" << "Время");
    ordersTable->horizontalHeader()->setStretchLastSection(true);
    layout->addWidget(ordersTable);
    
    tabWidget->addTab(ordersTab, "Мои заказы");
    refreshOrdersTable();
}

void ClientWindow::refreshProductsTable()
{
    productsTable->setRowCount(0);
    const auto& products = dataManager->getAllProducts();
    
    for (const auto& product : products) {
        if (!product.getIsAvailable()) continue;
        
        int row = productsTable->rowCount();
        productsTable->insertRow(row);
        
        productsTable->setItem(row, 0, new QTableWidgetItem(QString::number(product.getId())));
        productsTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(product.getName())));
        
        QString priceStr = QString::number(product.getFinalPrice(), 'f', 2) + " BYN";
        if (product.getHasDiscount()) {
            priceStr += " (-" + QString::number(product.getDiscountPercent(), 'f', 1) + "%)";
        }
        productsTable->setItem(row, 2, new QTableWidgetItem(priceStr));
        productsTable->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(Product::categoryToString(product.getCategory()))));
        productsTable->setItem(row, 4, new QTableWidgetItem("Да"));
    }
}

void ClientWindow::refreshCartTable()
{
    cartTable->setRowCount(0);
    const auto& items = cart->getItems();
    
    double total = 0.0;
    
    for (const auto& item : items) {
        const Product* product = dataManager->getProductById(item.first);
        if (!product) continue;
        
        int row = cartTable->rowCount();
        cartTable->insertRow(row);
        
        double itemPrice = product->getFinalPrice() * item.second;
        total += itemPrice;
        
        cartTable->setItem(row, 0, new QTableWidgetItem(QString::number(product->getId())));
        cartTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(product->getName())));
        cartTable->setItem(row, 2, new QTableWidgetItem(QString::number(item.second)));
        cartTable->setItem(row, 3, new QTableWidgetItem(QString::number(itemPrice, 'f', 2) + " BYN"));
    }
    
    cartTotalLabel->setText("💰 Итого: " + QString::number(total, 'f', 2) + " BYN");
}

void ClientWindow::refreshOrdersTable()
{
    // Обновляем статусы всех заказов
    dataManager->updateAllOrders();
    
    ordersTable->setRowCount(0);
    const auto& orders = dataManager->getAllOrders();
    
    for (const auto& order : orders) {
        if (order.getUserId() != currentUser->getId()) continue;
        
        int row = ordersTable->rowCount();
        ordersTable->insertRow(row);
        
        ordersTable->setItem(row, 0, new QTableWidgetItem(QString::number(order.getId())));
        ordersTable->setItem(row, 1, new QTableWidgetItem(QString::number(order.getTotalAmount(), 'f', 2) + " BYN"));
        ordersTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(Order::statusToString(order.getStatus()))));
        ordersTable->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(order.getDeliveryAddress())));
        ordersTable->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(Order::formatTime(order.getCreatedAt()))));
    }
}

void ClientWindow::onAddToCartClicked()
{
    QList<QTableWidgetItem*> selected = productsTable->selectedItems();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Выберите товар из таблицы!");
        return;
    }
    
    int row = selected[0]->row();
    QTableWidgetItem* idItem = productsTable->item(row, 0);
    if (!idItem) return;
    
    int productId = idItem->text().toInt();
    int quantity = quantitySpin->value();
    
    cart->addItem(productId, quantity);
    QMessageBox::information(this, "Успех", "Товар добавлен в корзину!");
    refreshCartTable();
}

void ClientWindow::onRemoveFromCartClicked()
{
    QList<QTableWidgetItem*> selected = cartTable->selectedItems();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Выберите товар из корзины!");
        return;
    }
    
    int row = selected[0]->row();
    QTableWidgetItem* idItem = cartTable->item(row, 0);
    if (!idItem) return;
    
    int productId = idItem->text().toInt();
    cart->removeItem(productId);
    refreshCartTable();
}

void ClientWindow::onCheckoutClicked()
{
    if (cart->getItems().empty()) {
        QMessageBox::warning(this, "Ошибка", "Корзина пуста!");
        return;
    }
    
    QString address = addressEdit->text();
    if (address.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите адрес доставки!");
        return;
    }
    
    double total = cart->getTotal(*dataManager);
    
    int ret = QMessageBox::question(this, "Подтверждение", 
                                    "Сумма к оплате: " + QString::number(total, 'f', 2) + " BYN\n\nОплатить?",
                                    QMessageBox::Yes | QMessageBox::No);
    
    if (ret == QMessageBox::Yes) {
        Order order = cart->createOrder(*dataManager, address.toStdString());
        if (order.payFromBalance(*currentUser)) {
            dataManager->addOrder(order);
            cart->clear();
            addressEdit->clear();
            refreshCartTable();
            refreshOrdersTable();
            updateBalanceLabel();
            QMessageBox::information(this, "Успех", "Заказ #" + QString::number(order.getId()) + " создан и оплачен!");
        } else {
            QMessageBox::warning(this, "Ошибка", "Недостаточно средств на балансе!");
        }
    }
}

void ClientWindow::onDepositClicked()
{
    QString amountStr = depositEdit->text();
    if (amountStr.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите сумму!");
        return;
    }
    
    double amount = amountStr.toDouble();
    if (amount <= 0) {
        QMessageBox::warning(this, "Ошибка", "Сумма должна быть больше 0!");
        return;
    }
    
    currentUser->deposit(amount);
    depositEdit->clear();
    updateBalanceLabel();
    QMessageBox::information(this, "Успех", "Баланс пополнен!");
}

void ClientWindow::updateBalanceLabel()
{
    balanceLabel->setText("💰 Баланс: " + QString::number(currentUser->getBalance(), 'f', 2) + " BYN");
}

void ClientWindow::onBackClicked()
{
    LoginWindow* loginWindow = qobject_cast<LoginWindow*>(parent());
    if (loginWindow) {
        loginWindow->show();
    }
    this->close();
}

