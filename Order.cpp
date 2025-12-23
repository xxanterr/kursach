#include "Order.h"
#include "User.h"
#include "DataManager.h"
#include "Product.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <ctime>

// Инициализация статических переменных
int Order::nextId = 1;
int Order::createdDuration = 3;    // 3 сек в CREATED (быстро)
int Order::onWayDuration = 20;     // 20 сек в пути (демо)

// Конструкторы
Order::Order() 
    : id(-1), userId(-1), totalAmount(0.0), status(OrderStatus::CREATED),
      deliveryAddress(""), createdAt(0), statusTime(0) 
{}

Order::Order(int userId, const std::vector<std::pair<int, int>>& items,
             double total, const std::string& address)
    : id(nextId++), userId(userId), items(items), totalAmount(total),
      status(OrderStatus::CREATED), deliveryAddress(address),
      createdAt(std::time(nullptr)), statusTime(std::time(nullptr))
{}

// Геттеры
int Order::getId() const { return id; }
int Order::getUserId() const { return userId; }
double Order::getTotalAmount() const { return totalAmount; }
OrderStatus Order::getStatus() const { return status; }
std::string Order::getDeliveryAddress() const { return deliveryAddress; }
time_t Order::getCreatedAt() const { return createdAt; }
time_t Order::getStatusTime() const { return statusTime; }
const std::vector<std::pair<int, int>>& Order::getItems() const { return items; }

// Смена статуса
void Order::setStatus(OrderStatus newStatus) {
    status = newStatus;
    statusTime = std::time(nullptr);
}

// Автоматическое обновление
void Order::updateStatus() {
    if (status == OrderStatus::DELIVERED || 
        status == OrderStatus::CANCELLED) {
        return;
    }
    
    time_t now = std::time(nullptr);
    int secondsPassed = static_cast<int>(now - statusTime);
    int requiredSeconds = getStatusDuration(status);
    
    if (secondsPassed >= requiredSeconds) {
        if (status == OrderStatus::CREATED) {
            setStatus(OrderStatus::ON_WAY);
        } else if (status == OrderStatus::ON_WAY) {
            setStatus(OrderStatus::DELIVERED);
        }
    }
}

// Длительность статуса
int Order::getStatusDuration(OrderStatus status) {
    switch(status) {
        case OrderStatus::CREATED:   return createdDuration;
        case OrderStatus::ON_WAY:    return onWayDuration;
        default: return 0;
    }
}

// === НАСТРОЙКИ ВРЕМЕНИ (админ может менять) ===
void Order::setCreatedDuration(int seconds) {
    if (seconds >= 1 && seconds <= 3600) {
        createdDuration = seconds;
    }
}

void Order::setOnWayDuration(int seconds) {
    if (seconds >= 1 && seconds <= 3600) {
        onWayDuration = seconds;
    }
}

int Order::getCreatedDuration() { return createdDuration; }
int Order::getOnWayDuration() { return onWayDuration; }

// Оплата с баланса
bool Order::payFromBalance(User& user) {
    if (user.withdraw(totalAmount)) {
        setStatus(OrderStatus::CREATED); // После оплаты → CREATED
        return true;
    }
    return false; // Недостаточно средств
}

// Краткое отображение
void Order::displayShort() const {
    std::cout << "#" << id << " | " 
              << formatTime(createdAt) << " | "
              << totalAmount << " BYN | "
              << statusToString(status);
    
    // Таймер для активных заказов
    if (status != OrderStatus::DELIVERED && 
        status != OrderStatus::CANCELLED) {
        int secondsLeft = getStatusDuration(status) - 
                         (std::time(nullptr) - statusTime);
        if (secondsLeft > 0) {
            std::cout << " (" << secondsLeft << " сек)";
        }
    }
    std::cout << "\n";
}

// Подробное отображение
void Order::displayFull(const DataManager& dm) const {
    std::cout << "\n════════════════════════════════════\n";
    std::cout << "           ЗАКАЗ #" << id << "\n";
    std::cout << "════════════════════════════════════\n";
    
    std::cout << "📅 Создан: " << formatTime(createdAt) << "\n";
    std::cout << "🏷️  Статус: " << statusToString(status) << "\n";
    
    if (status == OrderStatus::ON_WAY) {
        int secondsLeft = onWayDuration - (std::time(nullptr) - statusTime);
        if (secondsLeft > 0) {
            std::cout << "⏳ Доставка через: " << secondsLeft << " сек\n";
        }
    }
    
    std::cout << "📦 Адрес: " << deliveryAddress << "\n";
    std::cout << "💰 Сумма: " << totalAmount << " BYN\n\n";
    
    std::cout << "🛒 Состав:\n";
    double total = 0.0;
    for (const auto& item : items) {
        const Product* product = dm.getProductById(item.first);
        if (product) {
            double itemPrice = product->getFinalPrice() * item.second; // ← исправлено
            total += itemPrice;
            std::cout << "  " << product->getName() 
                      << " x" << item.second 
                      << " = " << itemPrice << " BYN\n";
        }
    }
    
    std::cout << "\n💳 Оплата: с баланса\n";
    std::cout << "════════════════════════════════════\n";
}

// В строку для файла
std::string Order::toFileString() const {
    std::ostringstream oss;
    oss << id << "|" << userId << "|" << totalAmount << "|"
        << static_cast<int>(status) << "|" << deliveryAddress << "|"
        << createdAt << "|" << statusTime << "|";
    
    // items: "1:2;3:1"
    for (size_t i = 0; i < items.size(); ++i) {
        if (i > 0) oss << ";";
        oss << items[i].first << ":" << items[i].second;
    }
    
    return oss.str();
}

// Из строки файла
Order Order::fromFileString(const std::string& str) {
    Order order;
    std::istringstream iss(str);
    std::string token;
    std::vector<std::string> tokens;
    
    while (std::getline(iss, token, '|')) {
        tokens.push_back(token);
    }
    
    if (tokens.size() >= 7) {
        order.id = std::stoi(tokens[0]);
        order.userId = std::stoi(tokens[1]);
        order.totalAmount = std::stod(tokens[2]);
        order.status = static_cast<OrderStatus>(std::stoi(tokens[3]));
        order.deliveryAddress = tokens[4];
        order.createdAt = static_cast<time_t>(std::stoll(tokens[5]));
        order.statusTime = static_cast<time_t>(std::stoll(tokens[6]));
        
        if (order.id >= nextId) nextId = order.id + 1;
        
        if (tokens.size() >= 8 && !tokens[7].empty()) {
            std::istringstream itemsStream(tokens[7]);
            std::string itemToken;
            while (std::getline(itemsStream, itemToken, ';')) {
                size_t colonPos = itemToken.find(':');
                if (colonPos != std::string::npos) {
                    int productId = std::stoi(itemToken.substr(0, colonPos));
                    int quantity = std::stoi(itemToken.substr(colonPos + 1));
                    order.items.push_back({productId, quantity});
                }
            }
        }
    }
    
    return order;
}

// Статус в строку
std::string Order::statusToString(OrderStatus status) {
    switch(status) {
        case OrderStatus::CREATED:   return "📝 Создан";
        case OrderStatus::ON_WAY:    return "🚚 В пути";
        case OrderStatus::DELIVERED: return "✅ Доставлен";
        case OrderStatus::CANCELLED: return "❌ Отменен";
        default: return "?";
    }
}

// Форматирование времени
std::string Order::formatTime(time_t time) {
    if (time == 0) return "--:--";
    struct tm* timeinfo = localtime(&time);
    char buffer[10];
    strftime(buffer, sizeof(buffer), "%H:%M", timeinfo);
    return std::string(buffer);
}