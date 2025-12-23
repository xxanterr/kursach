#include "Cart.h"
#include "DataManager.h"
#include "Product.h"
#include "Order.h"
#include <iostream>
#include <iomanip>

// Конструктор
Cart::Cart(int userId)
    : userId(userId)
{}

// Добавление товара
void Cart::addItem(int productId, int quantity) {
    if (quantity <= 0) return; // отрицательные количества не добавляем

    // Проверяем, есть ли уже товар
    for (auto& item : items) {
        if (item.first == productId) {
            item.second += quantity; // увеличиваем количество
            return;
        }
    }

    // Если товара нет — добавляем новую запись
    items.push_back({productId, quantity});
}

// Удаление товара
void Cart::removeItem(int productId) {
    for (auto it = items.begin(); it != items.end(); ++it) {
        if (it->first == productId) {
            items.erase(it);
            return;
        }
    }
}

// Очистить корзину
void Cart::clear() {
    items.clear();
}

// Подсчёт суммы корзины
double Cart::getTotal(const DataManager& dm) const {
    double total = 0.0;
    for (const auto& item : items) {
        const Product* product = dm.getProductById(item.first); // <- исправлено
        if (product && product->getIsAvailable()) {
            total += product->getFinalPrice() * item.second;
        }
    }
    return total;
}

// Показать содержимое корзины
void Cart::display(const DataManager& dm) const {
    std::cout << "\n🛒 КОРЗИНА (пользователь #" << userId << ")\n";
    std::cout << "------------------------------------\n";

    if (items.empty()) {
        std::cout << "(пока пусто)\n";
        return;
    }

    double total = 0.0;

    for (const auto& item : items) {
        const Product* product = dm.getProductById(item.first); // <- исправлено
        if (product) {
            double price = product->getFinalPrice();
            double subtotal = price * item.second;
            total += subtotal;

            std::cout << std::setw(2) << product->getId() << ". "
                      << product->getName() << "  x" << item.second
                      << " = " << subtotal << " BYN";
            
            if (product->getHasDiscount())
                std::cout << "  (-" << product->getDiscountPercent() << "%)";
            
            std::cout << "\n";
        }
    }

    std::cout << "------------------------------------\n";
    std::cout << "💰 Итого: " << total << " BYN\n";
}

// Создание заказа
Order Cart::createOrder(const DataManager& dm, const std::string& address) const {
    double total = getTotal(dm);
    Order order(userId, items, total, address);
    return order; // возвращаем готовый заказ
}

// Геттеры
int Cart::getUserId() const { 
    return userId; 
}

const std::vector<std::pair<int, int>>& Cart::getItems() const { 
    return items; 
}