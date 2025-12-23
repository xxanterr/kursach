#include "Product.h"
#include <iostream>
#include <sstream>
#include <iomanip> // для форматирования вывода

int Product::nextId = 1;

// Конструктор
Product::Product(const std::string& name, double price, 
                 ProductCategory category, bool isAvailable)
    : id(nextId++), name(name), basePrice(price), category(category),
      isAvailable(isAvailable), hasDiscount(false), discountPercent(0.0)
{
    if (price < 0) this->basePrice = 0.0;
}

// Геттеры
int Product::getId() const { return id; }
std::string Product::getName() const { return name; }
double Product::getBasePrice() const { return basePrice; }

// Цена со скидкой
double Product::getFinalPrice() const {
    if (hasDiscount) {
        return basePrice * (1.0 - discountPercent / 100.0);
    }
    return basePrice;
}

ProductCategory Product::getCategory() const { return category; }
bool Product::getIsAvailable() const { return isAvailable; }

// Скидки
bool Product::getHasDiscount() const { return hasDiscount; }
double Product::getDiscountPercent() const { return discountPercent; }

// Сумма скидки в BYN
double Product::getDiscountAmount() const {
    if (hasDiscount) {
        return basePrice * (discountPercent / 100.0);
    }
    return 0.0;
}

// Старая цена для отображения
double Product::getOldPrice() const {
    return basePrice;
}

// Сеттеры
void Product::setName(const std::string& name) {
    if (!name.empty()) this->name = name;
}

void Product::setBasePrice(double price) {
    if (price >= 0) {
        this->basePrice = price;
    }
}

void Product::setCategory(ProductCategory category) {
    this->category = category;
}

void Product::setIsAvailable(bool available) {
    this->isAvailable = available;
}

// Управление скидками
void Product::setDiscount(double percent) {
    if (percent >= 0 && percent <= 100) {
        hasDiscount = true;
        discountPercent = percent;
    }
}

void Product::removeDiscount() {
    hasDiscount = false;
    discountPercent = 0.0;
}

// Отображение товара
void Product::display() const {
    std::cout << id << ". " << name << " - ";
    
    if (hasDiscount) {
        // Форматированный вывод: старая цена → новая цена
        std::cout << std::fixed << std::setprecision(2);
        std::cout << basePrice << " → " << getFinalPrice() 
                  << " BYN (-" << discountPercent << "%)";
        std::cout << " [СКИДКА!]";
    } else {
        std::cout << basePrice << " BYN";
    }
    
    if (!isAvailable) {
        std::cout << " (нет в наличии)";
    }
    
    std::cout << " [" << categoryToString(category) << "]" << std::endl;
}

// Конвертация категории в строку
std::string Product::categoryToString(ProductCategory category) {
    switch(category) {
        case ProductCategory::BURGER:  return "Бургер";
        case ProductCategory::SNACK:   return "Закуска";
        case ProductCategory::DRINK:   return "Напиток";
        case ProductCategory::COMBO:   return "Комбо";
        case ProductCategory::DESSERT: return "Десерт";
        case ProductCategory::OTHER:   return "Другое";
        default: return "Неизвестно";
    }
}


std::string Product::toFileString() const {
    std::ostringstream oss;
    oss << id << "|"
        << name << "|"
        << basePrice << "|"
        << static_cast<int>(category) << "|"
        << isAvailable << "|"
        << hasDiscount << "|"
        << discountPercent;
    return oss.str();
}

Product Product::fromFileString(const std::string& str) {
    std::istringstream iss(str);
    std::string token;
    std::vector<std::string> tokens;
    
    while (std::getline(iss, token, '|')) {
        tokens.push_back(token);
    }
    
    if (tokens.size() >= 7) {
        int id = std::stoi(tokens[0]);
        std::string name = tokens[1];
        double basePrice = std::stod(tokens[2]);
        ProductCategory category = static_cast<ProductCategory>(std::stoi(tokens[3]));
        bool isAvailable = (tokens[4] == "1" || tokens[4] == "true");
        bool hasDiscount = (tokens[5] == "1" || tokens[5] == "true");
        double discountPercent = std::stod(tokens[6]);
        
        // Обновляем nextId
        if (id >= nextId) nextId = id + 1;
        
        Product product(name, basePrice, category, isAvailable);
        product.id = id; // Устанавливаем правильный ID
        
        if (hasDiscount) {
            product.setDiscount(discountPercent);
        }
        
        return product;
    }
    
    return Product("Ошибка", 0.0, ProductCategory::OTHER, false);
}