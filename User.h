#ifndef USER_H
#define USER_H

#include <string>

enum class UserRole {
    ADMIN,     // 0
    CLIENT     // 1
};

class User {
private:
    int id;
    std::string login;
    std::string passwordHash;
    UserRole role;
    double balance;
    
    static int nextId;
    
public:
    // Конструкторы
    User(const std::string& login, const std::string& passwordHash,
         UserRole role, double balance = 0.0);
    
    // Конструктор для админа (с forceId)
    User(int forceId, const std::string& login, const std::string& passwordHash,
         UserRole role, double balance);
    
    // Геттеры
    int getId() const;
    std::string getLogin() const;
    std::string getPasswordHash() const;
    UserRole getRole() const;
    double getBalance() const;
    
    // Проверки
    bool isAdmin() const;
    bool isClient() const;
    
    // Финансы
    void deposit(double amount);
    bool withdraw(double amount);
    
    // Статические методы
    static User createAdmin();
    static std::string roleToString(UserRole role);

    //Хэширование пароля
    static std::string hashPassword(const std::string& password);

    // Для работы с файлами
    std::string toFileString() const;
    static User fromFileString(const std::string& str);
};

#endif