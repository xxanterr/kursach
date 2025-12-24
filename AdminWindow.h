#ifndef ADMINWINDOW_H
#define ADMINWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QTableWidget>
#include <QLineEdit>
#include <QLabel>
#include <QSpinBox>
#include <QComboBox>
#include <QMessageBox>
#include <QTabWidget>
#include "DataManager.h"

class AdminWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit AdminWindow(DataManager* dm, QWidget *parent = nullptr);
    ~AdminWindow();

private slots:
    void onBackClicked();
    void onAddProductClicked();
    void onSetDiscountClicked();
    void onDeleteProductClicked();
    void onDeleteUserClicked();
    void onUpdateDeliveryTimeClicked();
    void refreshProductsTable();
    void refreshUsersTable();
    void refreshOrdersTable();

private:
    void setupUI();
    void setupProductsTab();
    void setupUsersTab();
    void setupOrdersTab();
    void setupSettingsTab();
    void persistData();
    
    DataManager* dataManager;
    QTabWidget *tabWidget;
    
    // Products tab
    QTableWidget *productsTable;
    QLineEdit *productNameEdit;
    QLineEdit *productPriceEdit;
    QComboBox *productCategoryCombo;
    QPushButton *addProductButton;
    QPushButton *setDiscountButton;
    QLineEdit *discountProductIdEdit;
    QLineEdit *discountPercentEdit;
    QLineEdit *deleteProductIdEdit;
    QPushButton *deleteProductButton;
    
    // Users tab
    QTableWidget *usersTable;
    QLineEdit *deleteUserIdEdit;
    QPushButton *deleteUserButton;
    
    // Orders tab
    QTableWidget *ordersTable;
    
    // Settings tab
    QSpinBox *createdDurationSpin;
    QSpinBox *onWayDurationSpin;
    QPushButton *updateTimeButton;
};

#endif // ADMINWINDOW_H


