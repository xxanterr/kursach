#include "User.h"
#include <sstream>
#include <functional> // для std::hash
#include <iomanip>

// 1. Статическая переменная
int User::nextId = 1;

// 2. Конструктор для обычных пользователей
User::User(const std::string& login, const std::string& passwordHash,
           UserRole role, double balance)
    : id(nextId++),
      login(login),
      passwordHash(passwordHash),
      role(role),
      balance(balance)
{}

// 3. Конструктор для админа (с forceId)
User::User(int forceId, const std::string& login,
           const std::string& passwordHash, UserRole role, double balance)
    : id(forceId),
      login(login),
      passwordHash(passwordHash),
      role(role),
      balance(balance)
{}

// 4. ГЕТТЕРЫ
int User::getId() const {
    return id;
}

std::string User::getLogin() const {
    return login;
}

std::string User::getPasswordHash() const {
    return passwordHash;
}

UserRole User::getRole() const {
    return role;
}

double User::getBalance() const {
    return balance;
}

// 5. ПРОВЕРКИ РОЛЕЙ (с enum class)
bool User::isAdmin() const {
    return role == UserRole::ADMIN;  // ← UserRole:: обязательно!
}

bool User::isClient() const {
    return role == UserRole::CLIENT; // ← UserRole:: обязательно!
}

// 6. ОПЕРАЦИИ С БАЛАНСОМ
void User::deposit(double amount) {
    if (amount > 0) {
        balance += amount;
    }
}

bool User::withdraw(double amount) {
    if (amount > 0 && amount <= balance) {
        balance -= amount;
        return true;
    }
    return false;
}

// 7. СТАТИЧЕСКИЕ МЕТОДЫ
User User::createAdmin() {
    // Используем конструктор с forceId=0
    return User(0,
                "admin",
                "21232f297a57a5a743894a0e4a801fc3",
                UserRole::ADMIN,  // ← UserRole::ADMIN
                0.0);
}

std::string User::roleToString(UserRole role) {
    if (role == UserRole::ADMIN) {
        return "Администратор";
    } else if (role == UserRole::CLIENT) {
        return "Клиент";
    }
    return "Неизвестная роль";
}

std::string User::toFileString() const {
    std::ostringstream oss;
    oss << id << "|"
        << login << "|"
        << passwordHash << "|"
        << static_cast<int>(role) << "|"
        << balance;
    return oss.str();
}


std::string User::hashPassword(const std::string& password) {
    // Простой хеш через std::hash (не для продакшена!)
    std::hash<std::string> hasher;
    size_t hashValue = hasher(password);
    
    // Преобразуем в строку в hex формате
    std::stringstream ss;
    ss << std::hex << hashValue;
    return ss.str();
}


User User::fromFileString(const std::string& str) {
    std::istringstream iss(str);
    std::string token;
    std::vector<std::string> tokens;
    
    while (std::getline(iss, token, '|')) {
        tokens.push_back(token);
    }
    
    if (tokens.size() >= 5) {
        int id = std::stoi(tokens[0]);
        std::string login = tokens[1];
        std::string passwordHash = tokens[2];
        UserRole role = static_cast<UserRole>(std::stoi(tokens[3]));
        double balance = std::stod(tokens[4]);
        
        // Обновляем nextId
        if (id >= nextId) nextId = id + 1;
        
        return User(id, login, passwordHash, role, balance);
    }
    
    return User("error", "error", UserRole::CLIENT, 0.0);
}