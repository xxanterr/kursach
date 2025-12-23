#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>

enum class ProductCategory {
    BURGER, SNACK, DRINK, COMBO, DESSERT, OTHER
};

class Product {
private:
    int id;
    std::string name;
    double basePrice;      // Базовая цена (без скидки)
    ProductCategory category;
    bool isAvailable;
    
    // СИСТЕМА СКИДОК
    bool hasDiscount;      // Есть ли скидка
    double discountPercent; // Процент скидки (например, 15.0 для 15%)
    
    static int nextId;
    
public:
    // Конструктор
    Product(const std::string& name, double price, 
            ProductCategory category = ProductCategory::OTHER, 
            bool isAvailable = true);
    
    // Геттеры
    int getId() const;
    std::string getName() const;
    double getBasePrice() const;          // Цена без скидки
    double getFinalPrice() const;         // Цена со скидкой
    ProductCategory getCategory() const;
    bool getIsAvailable() const;
    
    // Скидки
    bool getHasDiscount() const;
    double getDiscountPercent() const;
    double getDiscountAmount() const;     // Сумма скидки в BYN
    double getOldPrice() const;           // Для отображения "старой" цены
    
    // Сеттеры
    void setName(const std::string& name);
    void setBasePrice(double price);
    void setCategory(ProductCategory category);
    void setIsAvailable(bool available);
    
    // Управление скидками (для админа)
    void setDiscount(double percent);     // Установить скидку в %
    void removeDiscount();                // Убрать скидку
    
    // Отображение
    void display() const;
    
    // Статические методы
    static std::string categoryToString(ProductCategory category);

    // Для работы с файлами
    std::string toFileString() const;
    static Product fromFileString(const std::string& str);
};

#endif