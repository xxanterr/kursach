#ifndef ORDER_H
#define ORDER_H

#include <vector>
#include <string>
#include <ctime>
#include <utility>

class User;
class DataManager;

// 4 статуса
enum class OrderStatus {
    CREATED,    // Создан (0)
    ON_WAY,     // В пути (1)
    DELIVERED,  // Доставлен (2)
    CANCELLED   // Отменен (3)
};

class Order {
private:
    int id;
    int userId;
    std::vector<std::pair<int, int>> items;
    double totalAmount;
    OrderStatus status;
    std::string deliveryAddress;
    
    time_t createdAt;     // Когда создан
    time_t statusTime;    // Когда статус сменился
    
    // СТАТИЧЕСКИЕ НАСТРОЙКИ ВРЕМЕНИ
    static int createdDuration;   // секунд в CREATED (по умолч. 3)
    static int onWayDuration;     // секунд в ON_WAY (по умолч. 20)
    
    static int nextId;
    
public:
    Order();
    Order(int userId, const std::vector<std::pair<int, int>>& items,
          double total, const std::string& address);
    
    // Геттеры
    int getId() const;
    int getUserId() const;
    double getTotalAmount() const;
    OrderStatus getStatus() const;
    std::string getDeliveryAddress() const;
    time_t getCreatedAt() const;
    time_t getStatusTime() const;
    const std::vector<std::pair<int, int>>& getItems() const;
    
    // Смена статуса
    void setStatus(OrderStatus newStatus);
    
    // Автоматическое обновление
    void updateStatus();
    
    // Оплата с баланса
    bool payFromBalance(User& user);
    
    // Отображение
    void displayShort() const;
    void displayFull(const DataManager& dm) const;
    
    // Для файла
    std::string toFileString() const;
    static Order fromFileString(const std::string& str);
    
    // Утилиты
    static std::string statusToString(OrderStatus status);
    static std::string formatTime(time_t time);
    
    // === НАСТРОЙКИ ВРЕМЕНИ ===
    static int getStatusDuration(OrderStatus status);
    static void setCreatedDuration(int seconds);   // Изменить время CREATED
    static void setOnWayDuration(int seconds);     // Изменить время ON_WAY
    static int getCreatedDuration();               // Получить текущее время
    static int getOnWayDuration();                 // Получить текущее время
};

#endif // ORDER_H