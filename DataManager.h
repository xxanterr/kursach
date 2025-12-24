#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include <vector>
#include <string>
#include "User.h"
#include "Product.h"
#include "Order.h"

class DataManager {
private:
    std::vector<User> users;
    std::vector<Product> products;
    std::vector<Order> orders;

public:
    DataManager() = default;

    // === Пользователи ===
    void addUser(const User& user);
    bool removeUserById(int id);
    bool removeOrdersByUserId(int userId);
    User* getUserById(int id);
    User* getUserByLogin(const std::string& login);
    const std::vector<User>& getAllUsers() const;

    // === Товары ===
    void addProduct(const Product& product);
    bool removeProductById(int id);
    
    // Нужны ДВА метода: const и non-const версии
    const Product* getProductById(int id) const;  // Для const объектов
    Product* getProductById(int id);              // Для non-const объектов
    
    const std::vector<Product>& getAllProducts() const;

    // === Заказы ===
    void addOrder(const Order& order);
    
    // Нужны ДВА метода: const и non-const версии
    const Order* getOrderById(int id) const;  // Для const объектов
    Order* getOrderById(int id);              // Для non-const объектов
    
    const std::vector<Order>& getAllOrders() const;

    // === Сохранение / загрузка ===
    void saveUsersToFile(const std::string& file) const;
    void saveProductsToFile(const std::string& file) const;
    void saveOrdersToFile(const std::string& file) const;

    void loadUsersFromFile(const std::string& file);
    void loadProductsFromFile(const std::string& file);
    void loadOrdersFromFile(const std::string& file);
    
    // Обновление статусов всех заказов
    void updateAllOrders();

    // Сохранить все данные в стандартные файлы
    void saveAll(const std::string& usersFile = "users.txt",
                 const std::string& productsFile = "products.txt",
                 const std::string& ordersFile = "orders.txt") const;
};

#endif