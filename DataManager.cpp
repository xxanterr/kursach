#include "DataManager.h"
#include <fstream>
#include <sstream>
#include <iostream>

// ================== ПОЛЬЗОВАТЕЛИ ==================

void DataManager::addUser(const User& user) {
    users.push_back(user);
}

bool DataManager::removeUserById(int id) {
    for (auto it = users.begin(); it != users.end(); ++it) {
        if (it->getId() == id) {
            users.erase(it);
            return true;
        }
    }
    return false;
}

bool DataManager::removeOrdersByUserId(int userId) {
    bool removed = false;
    for (auto it = orders.begin(); it != orders.end(); ) {
        if (it->getUserId() == userId) {
            it = orders.erase(it);
            removed = true;
        } else {
            ++it;
        }
    }
    return removed;
}

User* DataManager::getUserById(int id) {
    for (auto& user : users) {
        if (user.getId() == id) return &user;
    }
    return nullptr;
}

User* DataManager::getUserByLogin(const std::string& login) {
    for (auto& user : users) {
        if (user.getLogin() == login) return &user;
    }
    return nullptr;
}

const std::vector<User>& DataManager::getAllUsers() const {
    return users;
}

// ================== ТОВАРЫ ==================

void DataManager::addProduct(const Product& product) {
    products.push_back(product);
}

bool DataManager::removeProductById(int id) {
    for (auto it = products.begin(); it != products.end(); ++it) {
        if (it->getId() == id) {
            products.erase(it);
            return true;
        }
    }
    return false;
}

// Non-const версия (для обычного использования)
Product* DataManager::getProductById(int id) {
    for (auto& product : products) {
        if (product.getId() == id) return &product;
    }
    return nullptr;
}

// Const версия (для использования в const методах)
const Product* DataManager::getProductById(int id) const {
    for (const auto& product : products) {
        if (product.getId() == id) return &product;
    }
    return nullptr;
}

const std::vector<Product>& DataManager::getAllProducts() const {
    return products;
}

// ================== ЗАКАЗЫ ==================

void DataManager::addOrder(const Order& order) {
    orders.push_back(order);
}

// Non-const версия (для обычного использования)
Order* DataManager::getOrderById(int id) {
    for (auto& order : orders) {
        if (order.getId() == id) return &order;
    }
    return nullptr;
}

// Const версия (для использования в const методах)
const Order* DataManager::getOrderById(int id) const {
    for (const auto& order : orders) {
        if (order.getId() == id) return &order;
    }
    return nullptr;
}

const std::vector<Order>& DataManager::getAllOrders() const {
    return orders;
}

// ================== ФАЙЛЫ ==================

void DataManager::saveUsersToFile(const std::string& file) const {
    std::ofstream outFile(file);
    if (!outFile) return;
    
    for (const auto& user : users) {
        outFile << user.toFileString() << "\n";
    }
}

void DataManager::saveProductsToFile(const std::string& file) const {
    std::ofstream outFile(file);
    if (!outFile) return;
    
    for (const auto& product : products) {
        outFile << product.toFileString() << "\n";
    }
}

void DataManager::saveOrdersToFile(const std::string& file) const {
    std::ofstream outFile(file);
    if (!outFile) return;
    
    for (const auto& order : orders) {
        outFile << order.toFileString() << "\n";
    }
}

void DataManager::loadUsersFromFile(const std::string& file) {
    std::ifstream inFile(file);
    if (!inFile) return;
    
    users.clear();
    std::string line;
    while (std::getline(inFile, line)) {
        if (!line.empty()) {
            users.push_back(User::fromFileString(line));
        }
    }
}

void DataManager::loadProductsFromFile(const std::string& file) {
    std::ifstream inFile(file);
    if (!inFile) return;
    
    products.clear();
    std::string line;
    while (std::getline(inFile, line)) {
        if (!line.empty()) {
            products.push_back(Product::fromFileString(line));
        }
    }
}

void DataManager::loadOrdersFromFile(const std::string& file) {
    std::ifstream inFile(file);
    if (!inFile) return;
    
    orders.clear();
    std::string line;
    while (std::getline(inFile, line)) {
        if (!line.empty()) {
            orders.push_back(Order::fromFileString(line));
        }
    }
}

void DataManager::saveAll(const std::string& usersFile,
                          const std::string& productsFile,
                          const std::string& ordersFile) const {
    saveUsersToFile(usersFile);
    saveProductsToFile(productsFile);
    saveOrdersToFile(ordersFile);
}

void DataManager::updateAllOrders() {
    for (auto& order : orders) {
        order.updateStatus();
    }
}