#include <iostream>
#include <string>
#include <limits>
#include "DataManager.h"
#include "User.h"
#include "Product.h"
#include "Cart.h"
#include "Order.h"

using namespace std;

// Прототипы функций
void showAdminMenu(DataManager& dm);
void showClientMenu(DataManager& dm, User& currentUser);
void showProducts(const DataManager& dm);
void adminManageProducts(DataManager& dm);
void adminManageUsers(DataManager& dm);
void adminManageOrders(DataManager& dm);

int main() {
    DataManager dm;
    
    // Загрузка данных из файлов
    dm.loadUsersFromFile("users.txt");
    dm.loadProductsFromFile("products.txt");
    dm.loadOrdersFromFile("orders.txt");
    
    // Добавим тестовые данные если файлы пустые
    if (dm.getAllUsers().empty()) {
        User admin = User::createAdmin();
        dm.addUser(admin);
        
        User client("user1", "5f4dcc3b5aa765d61d8327deb882cf99", UserRole::CLIENT, 100.0);
        dm.addUser(client);
        
        cout << "✅ Созданы тестовые пользователи (admin/admin, user1/password)\n";
    }
    
    if (dm.getAllProducts().empty()) {
        Product p1("Чизбургер", 5.5, ProductCategory::BURGER);
        Product p2("Кола", 3.0, ProductCategory::DRINK);
        Product p3("Картошка фри", 4.0, ProductCategory::SNACK);
        Product p4("Наггетсы", 6.0, ProductCategory::SNACK);
        Product p5("Молочный коктейль", 4.5, ProductCategory::DRINK);
        
        p2.setDiscount(10); // Скидка 10% на колу
        p4.setDiscount(15); // Скидка 15% на наггетсы
        
        dm.addProduct(p1);
        dm.addProduct(p2);
        dm.addProduct(p3);
        dm.addProduct(p4);
        dm.addProduct(p5);
        
        cout << "✅ Созданы тестовые товары\n";
    }
    
    // Главный цикл
    while (true) {
        cout << "\n🍔 FOOD DELIVERY SYSTEM 🍔\n";
        cout << "1. Войти как администратор\n";
        cout << "2. Войти как клиент\n";
        cout << "3. Выйти\n";
        cout << "4. Регистрация\n"; 
        cout << "Выберите: ";
        
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        if (choice == 1) {
            // Простая авторизация админа
            string login, password;
            cout << "Логин: ";
            getline(cin, login);
            cout << "Пароль: ";
            getline(cin, password);
            
            User* user = dm.getUserByLogin(login);
            if (user && user->isAdmin() && 
                user->getPasswordHash() == "21232f297a57a5a743894a0e4a801fc3") { // хеш "admin"
                cout << "✅ Авторизация успешна!\n";
                showAdminMenu(dm);
            } else {
                cout << "❌ Ошибка авторизации!\n";
            }
        }
        else if (choice == 2) {
    // Авторизация клиента
    string login, password;
    cout << "Логин: ";
    getline(cin, login);
    cout << "Пароль (введите password для тестового пользователя): ";
    getline(cin, password);
    
    User* user = dm.getUserByLogin(login);
    if (user && user->isClient()) {
        cout << "✅ Вход выполнен! Баланс: " << user->getBalance() << " BYN\n";
        // Исправлено: передаем user, а не dm
        showClientMenu(dm, *user);  // <- ВОТ ТУТ ИСПРАВЛЕНО
    } else {
        cout << "❌ Ошибка входа. Используйте user1/password\n";
    }
}
        else if (choice == 3) {
            // Сохраняем и выходим
            dm.saveUsersToFile("users.txt");
            dm.saveProductsToFile("products.txt");
            dm.saveOrdersToFile("orders.txt");
            cout << "✅ Данные сохранены\n";
            break;
        }
        else if (choice == 4) {
    string login, password;
    cout << "Придумайте логин: ";
    getline(cin, login);
    
    if (dm.getUserByLogin(login)) {
        cout << "❌ Логин уже занят!\n";
        continue;
    }
    
    cout << "Придумайте пароль: ";
    getline(cin, password);
    
    string hashedPassword = User::hashPassword(password);
    User newUser(login, hashedPassword, UserRole::CLIENT, 0.0);
    dm.addUser(newUser);
    
    cout << "✅ Регистрация успешна! Войдите под своим логином.\n";
}
        else {
            cout << "❌ Неверный выбор!\n";
        }

        
    }
    
    
    return 0;
}

void showAdminMenu(DataManager& dm) {
    while (true) {
        cout << "\n🔧 АДМИН-ПАНЕЛЬ\n";
        cout << "1. Управление товарами\n";
        cout << "2. Управление пользователями\n";
        cout << "3. Управление заказами\n";
        cout << "4. Настройки времени доставки\n";
        cout << "5. Вернуться в главное меню\n";
        cout << "Выберите: ";
        
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        if (choice == 1) adminManageProducts(dm);
        else if (choice == 2) adminManageUsers(dm);
        else if (choice == 3) adminManageOrders(dm);
        else if (choice == 4) {
            cout << "\n⏰ НАСТРОЙКИ ВРЕМЕНИ ДОСТАВКИ\n";
            cout << "Текущие настройки:\n";
            cout << "- В статусе 'Создан': " << Order::getCreatedDuration() << " сек\n";
            cout << "- В пути: " << Order::getOnWayDuration() << " сек\n";
            
            cout << "\nНовое время в статусе 'Создан' (сек): ";
            int created;
            cin >> created;
            Order::setCreatedDuration(created);
            
            cout << "Новое время в пути (сек): ";
            int onway;
            cin >> onway;
            Order::setOnWayDuration(onway);
            
            cout << "✅ Настройки обновлены!\n";
        }
        else if (choice == 5) break;
        else cout << "❌ Неверный выбор!\n";
    }
}

void showClientMenu(DataManager& dm, User& currentUser) {
    Cart cart(currentUser.getId());
    
    while (true) {
        cout << "\n👤 КЛИЕНТ: " << currentUser.getLogin() << "\n";
        cout << "💰 Баланс: " << currentUser.getBalance() << " BYN\n";
        cout << "1. Посмотреть меню\n";
        cout << "2. Добавить в корзину\n";
        cout << "3. Посмотреть корзину\n";
        cout << "4. Оформить заказ\n";
        cout << "5. Мои заказы\n";
        cout << "6. Пополнить баланс\n";
        cout << "7. Выйти\n";
        cout << "Выберите: ";
        
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        if (choice == 1) showProducts(dm);
        else if (choice == 2) {
            showProducts(dm);
            cout << "ID товара: ";
            int id;
            cin >> id;
            cout << "Количество: ";
            int qty;
            cin >> qty;
            cart.addItem(id, qty);
            cout << "✅ Добавлено в корзину!\n";
        }
        else if (choice == 3) cart.display(dm);
        else if (choice == 4) {
            if (cart.getItems().empty()) {
                cout << "❌ Корзина пуста!\n";
                continue;
            }
            
            cart.display(dm);
            cout << "\nАдрес доставки: ";
            string address;
            getline(cin, address);
            
            // Проверяем баланс
            double total = cart.getTotal(dm);
            cout << "Сумма к оплате: " << total << " BYN\n";
            
            cout << "Оплатить? (1-Да, 0-Нет): ";
            int confirm;
            cin >> confirm;
            
            if (confirm == 1) {
                Order order = cart.createOrder(dm, address);
                if (order.payFromBalance(currentUser)) {
                    dm.addOrder(order);
                    cart.clear();
                    cout << "✅ Заказ #" << order.getId() << " создан и оплачен!\n";
                } else {
                    cout << "❌ Недостаточно средств!\n";
                }
            }
        }
        else if (choice == 5) {
            cout << "\n📋 МОИ ЗАКАЗЫ:\n";
            const auto& orders = dm.getAllOrders();
            bool found = false;
            for (const auto& order : orders) {
                if (order.getUserId() == currentUser.getId()) {
                    order.displayShort();
                    found = true;
                }
            }
            if (!found) cout << "Заказов нет\n";
        }
        else if (choice == 6) {
            cout << "Сумма пополнения: ";
            double amount;
            cin >> amount;
            currentUser.deposit(amount);
            cout << "✅ Баланс пополнен. Текущий: " << currentUser.getBalance() << " BYN\n";
        }
        else if (choice == 7) break;
        else cout << "❌ Неверный выбор!\n";
    }
}

void showProducts(const DataManager& dm) {
    cout << "\n📦 МЕНЮ:\n";
    const auto& products = dm.getAllProducts();
    for (const auto& product : products) {
        product.display();
    }
}

void adminManageProducts(DataManager& dm) {
    while (true) {
        cout << "\n🛠️ УПРАВЛЕНИЕ ТОВАРАМИ\n";
        showProducts(dm);
        cout << "\n1. Добавить товар\n";
        cout << "2. Изменить товар\n";
        cout << "3. Установить скидку\n";
        cout << "4. Вернуться\n";
        cout << "Выберите: ";
        
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        if (choice == 1) {
            string name;
            double price;
            int cat;
            
            cout << "Название: ";
            getline(cin, name);
            cout << "Цена: ";
            cin >> price;
            cout << "Категория (0-Бургер, 1-Закуска, 2-Напиток, 3-Комбо, 4-Десерт, 5-Другое): ";
            cin >> cat;
            
            Product newProduct(name, price, static_cast<ProductCategory>(cat));
            dm.addProduct(newProduct);
            cout << "✅ Товар добавлен!\n";
        }
        else if (choice == 4) break;
        else cout << "❌ Функция в разработке\n";
    }
}

void adminManageUsers(DataManager& dm) {
    cout << "\n👥 УПРАВЛЕНИЕ ПОЛЬЗОВАТЕЛЯМИ\n";
    const auto& users = dm.getAllUsers();
    for (const auto& user : users) {
        cout << "#" << user.getId() << " | " << user.getLogin() 
             << " | " << User::roleToString(user.getRole())
             << " | " << user.getBalance() << " BYN\n";
    }
    cout << "\n(Функции редактирования в разработке)\n";
}

void adminManageOrders(DataManager& dm) {
    cout << "\n📋 УПРАВЛЕНИЕ ЗАКАЗАМИ\n";
    const auto& orders = dm.getAllOrders();
    for (const auto& order : orders) {
        order.displayShort();
    }
    cout << "\n(Функции управления в разработке)\n";
}