#ifndef CART_H
#define CART_H

#include <vector>
#include <utility>
#include <string>

class Product;
class Order;
class DataManager;

class Cart {
private:
    int userId;  // ID владельца корзины
    std::vector<std::pair<int, int>> items;  // {id товара, количество}

public:
    // Конструктор
    Cart(int userId);

    // Работа с товарами
    void addItem(int productId, int quantity = 1);
    void removeItem(int productId);
    void clear();

    // Подсчёт
    double getTotal(const DataManager& dm) const;

    // Отображение
    void display(const DataManager& dm) const;

    // Оформить заказ
    Order createOrder(const DataManager& dm, const std::string& address) const;

    // Геттеры
    int getUserId() const;
    const std::vector<std::pair<int, int>>& getItems() const;
};

#endif