# 📚 Объяснение Qt GUI интерфейса для новичков

## 🚀 Как запустить проект

### Шаг 1: Установите Qt (если еще не установлен)
- macOS: `brew install qt` или скачайте с qt.io
- Linux: `sudo apt-get install qt5-default` (Ubuntu/Debian)
- Windows: скачайте Qt Creator с qt.io

### Шаг 2: Соберите проект
Откройте терминал в папке проекта и выполните:

```bash
# Создать Makefile из .pro файла
qmake FoodDelivery.pro

# Скомпилировать проект
make

# Запустить программу
./FoodDelivery
```

Или в Qt Creator:
1. Откройте `FoodDelivery.pro`
2. Нажмите "Configure Project"
3. Нажмите зеленую кнопку "Run" (▶️)

---

## 🏗️ Архитектура Qt приложения

### 1. Точка входа - main.cpp

```cpp
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);  // Создаем приложение Qt
    
    LoginWindow window;             // Создаем главное окно
    window.show();                 // Показываем окно
    
    return app.exec();             // Запускаем цикл обработки событий
}
```

**Что происходит:**
- `QApplication` - это "движок" Qt, который обрабатывает все события (клики, нажатия клавиш и т.д.)
- `app.exec()` - запускает бесконечный цикл, который ждет действий пользователя
- Когда пользователь закрывает окно, цикл завершается и программа выходит

---

## 🪟 Как работают окна

### Базовые классы Qt:

1. **QMainWindow** - главное окно с меню, панелями инструментов
2. **QWidget** - базовый элемент интерфейса (кнопка, поле ввода и т.д.)
3. **QLayout** - контейнер, который автоматически размещает виджеты

### Пример: LoginWindow

```cpp
class LoginWindow : public QMainWindow
{
    Q_OBJECT  // ← Это магия Qt! Позволяет использовать сигналы/слоты
    
private:
    QLineEdit *loginEdit;      // Поле для ввода логина
    QPushButton *loginButton;  // Кнопка "Войти"
    DataManager *dataManager;  // Наша бизнес-логика
};
```

**Что такое Q_OBJECT?**
- Это макрос Qt, который добавляет в класс возможность использовать:
  - **Сигналы (signals)** - события (например, "кнопка нажата")
  - **Слоты (slots)** - функции, которые выполняются при событии

---

## 🔌 Сигналы и Слоты (Signals & Slots)

Это основа Qt! Это как система событий.

### Как это работает:

```cpp
// В setupUI() мы создаем кнопку
loginButton = new QPushButton("Войти как клиент", this);

// Подключаем сигнал к слоту
connect(loginButton, &QPushButton::clicked, 
        this, &LoginWindow::onLoginClicked);
```

**Перевод на русский:**
- Когда кнопка `loginButton` испускает сигнал `clicked` (нажата)
- Вызови функцию `onLoginClicked()` в объекте `this` (LoginWindow)

### Пример слота:

```cpp
private slots:
    void onLoginClicked();  // ← Это слот, выполнится при нажатии кнопки
```

```cpp
void LoginWindow::onLoginClicked()
{
    QString login = loginEdit->text();  // Получаем текст из поля ввода
    
    User* user = dataManager->getUserByLogin(login.toStdString());
    if (user && user->isClient()) {
        // Открываем окно клиента
        clientWindow = new ClientWindow(dataManager, user, this);
        clientWindow->show();
        this->hide();  // Скрываем окно входа
    }
}
```

---

## 📐 Layouts (Макеты) - как размещать элементы

### QVBoxLayout - вертикальное размещение

```cpp
QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

mainLayout->addWidget(titleLabel);      // Сверху
mainLayout->addWidget(loginEdit);        // Ниже
mainLayout->addWidget(passwordEdit);     // Еще ниже
mainLayout->addWidget(loginButton);      // В самом низу
```

**Результат:**
```
┌─────────────────┐
│   Заголовок     │
├─────────────────┤
│   Логин:        │
│   [поле ввода]  │
├─────────────────┤
│   Пароль:       │
│   [поле ввода]  │
├─────────────────┤
│  [Кнопка Войти] │
└─────────────────┘
```

### QHBoxLayout - горизонтальное размещение

```cpp
QHBoxLayout *rowLayout = new QHBoxLayout();
rowLayout->addWidget(new QLabel("Логин:", this));
rowLayout->addWidget(loginEdit);  // Рядом с лейблом
```

**Результат:**
```
┌─────────────────────────┐
│ Логин: [поле ввода]     │
└─────────────────────────┘
```

---

## 🎨 Основные виджеты Qt

### 1. QLabel - текст
```cpp
QLabel *label = new QLabel("Привет!", this);
```

### 2. QLineEdit - поле ввода одной строки
```cpp
QLineEdit *edit = new QLineEdit(this);
edit->setPlaceholderText("Введите логин");
QString text = edit->text();  // Получить текст
```

### 3. QPushButton - кнопка
```cpp
QPushButton *btn = new QPushButton("Нажми меня", this);
connect(btn, &QPushButton::clicked, this, &MyClass::onButtonClicked);
```

### 4. QTableWidget - таблица
```cpp
QTableWidget *table = new QTableWidget(this);
table->setColumnCount(3);
table->setHorizontalHeaderLabels(QStringList() << "ID" << "Название" << "Цена");

// Добавить строку
int row = table->rowCount();
table->insertRow(row);
table->setItem(row, 0, new QTableWidgetItem("1"));
table->setItem(row, 1, new QTableWidgetItem("Чизбургер"));
```

### 5. QTabWidget - вкладки
```cpp
QTabWidget *tabs = new QTabWidget(this);
tabs->addTab(menuTab, "Меню");
tabs->addTab(cartTab, "Корзина");
```

### 6. QMessageBox - диалоговое окно
```cpp
QMessageBox::information(this, "Успех", "Товар добавлен!");
QMessageBox::warning(this, "Ошибка", "Заполните все поля!");
```

---

## 🔄 Как работает наше приложение

### Поток выполнения:

```
1. main() запускается
   ↓
2. Создается QApplication
   ↓
3. Создается LoginWindow
   ↓
4. LoginWindow::setupUI() создает все элементы интерфейса
   ↓
5. window.show() - показываем окно
   ↓
6. app.exec() - начинаем ждать события
   ↓
7. Пользователь нажимает кнопку "Войти"
   ↓
8. Qt вызывает LoginWindow::onLoginClicked()
   ↓
9. Проверяем логин/пароль
   ↓
10. Если OK - создаем ClientWindow и показываем его
    ↓
11. Скрываем LoginWindow
    ↓
12. Продолжаем ждать события в app.exec()
```

---

## 📦 Структура нашего проекта

```
LoginWindow (главное окно входа)
    ├── Поля ввода (логин, пароль)
    ├── Кнопки (Войти, Регистрация, Админ)
    └── DataManager (загружает данные из файлов)
         │
         ├── При нажатии "Войти как клиент"
         │   └──→ ClientWindow
         │        ├── Вкладка "Меню" (таблица товаров)
         │        ├── Вкладка "Корзина" (товары в корзине)
         │        └── Вкладка "Мои заказы" (история)
         │
         └── При нажатии "Войти как администратор"
             └──→ AdminWindow
                  ├── Вкладка "Товары" (управление)
                  ├── Вкладка "Пользователи"
                  ├── Вкладка "Заказы"
                  └── Вкладка "Настройки"
```

---

## ⏰ Автообновление (QTimer)

В AdminWindow и ClientWindow есть таймер, который обновляет статусы заказов:

```cpp
QTimer *timer = new QTimer(this);
connect(timer, &QTimer::timeout, this, &AdminWindow::refreshOrdersTable);
timer->start(1000);  // Каждую секунду (1000 мс)
```

**Что происходит:**
- Каждую секунду таймер испускает сигнал `timeout`
- Вызывается `refreshOrdersTable()`
- Обновляются статусы заказов (Создан → В пути → Доставлен)

---

## 💾 Работа с данными

### DataManager - центральный менеджер данных

```cpp
DataManager *dataManager = new DataManager();

// Загрузить данные при старте
dataManager->loadUsersFromFile("users.txt");
dataManager->loadProductsFromFile("products.txt");
dataManager->loadOrdersFromFile("orders.txt");

// Использовать данные
User* user = dataManager->getUserByLogin("user1");
Product* product = dataManager->getProductById(1);

// Сохранить при выходе
dataManager->saveUsersToFile("users.txt");
```

**Важно:** DataManager живет в LoginWindow и передается в другие окна через указатель.

---

## 🎯 Основные концепции Qt

### 1. Родитель-потомок (Parent-Child)
```cpp
QPushButton *btn = new QPushButton("OK", this);
//                                    ^^^^
//                                    this = родитель
```
- Когда родитель удаляется, все потомки удаляются автоматически
- Это предотвращает утечки памяти

### 2. Указатели на виджеты
```cpp
QLineEdit *loginEdit;  // Указатель, не объект!
```
- Виджеты создаются через `new` и живут в куче
- Qt сам управляет их жизнью через parent-child

### 3. QString вместо std::string
```cpp
QString text = "Привет";
QString login = loginEdit->text();
std::string stdStr = login.toStdString();  // Конвертация
```

### 4. Стили через CSS
```cpp
button->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; }");
```

---

## 🐛 Частые ошибки новичков

### ❌ Ошибка 1: Забыли Q_OBJECT
```cpp
class MyWindow : public QMainWindow
{
    // Q_OBJECT  ← ЗАБЫЛИ!
    // Сигналы/слоты не будут работать
};
```

### ❌ Ошибка 2: Неправильный connect
```cpp
// НЕПРАВИЛЬНО:
connect(button, clicked, this, onButtonClicked);

// ПРАВИЛЬНО:
connect(button, &QPushButton::clicked, this, &MyClass::onButtonClicked);
```

### ❌ Ошибка 3: Забыли show()
```cpp
ClientWindow *window = new ClientWindow(...);
// window->show();  ← ЗАБЫЛИ! Окно не появится
```

---

## 📝 Резюме

1. **Qt = набор классов для GUI**
2. **Сигналы/Слоты = система событий** (кнопка нажата → вызвать функцию)
3. **Layouts = автоматическое размещение элементов**
4. **QApplication.exec() = главный цикл программы**
5. **Parent-Child = автоматическое управление памятью**

---

## 🎓 Что дальше?

1. Попробуйте изменить цвета кнопок в `setStyleSheet()`
2. Добавьте новую кнопку в LoginWindow
3. Создайте новое диалоговое окно для редактирования товара
4. Изучите документацию Qt: https://doc.qt.io/

Удачи! 🚀


