#ifndef CLIENTWINDOW_H
#define CLIENTWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QTableWidget>
#include <QLineEdit>
#include <QLabel>
#include <QSpinBox>
#include <QMessageBox>
#include <QTabWidget>
#include "DataManager.h"
#include "User.h"
#include "Cart.h"

class ClientWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit ClientWindow(DataManager* dm, User* user, QWidget *parent = nullptr);
    ~ClientWindow();

private slots:
    void onBackClicked();
    void onAddToCartClicked();
    void onRemoveFromCartClicked();
    void onCheckoutClicked();
    void onDepositClicked();
    void refreshProductsTable();
    void refreshCartTable();
    void refreshOrdersTable();

private:
    void setupUI();
    void setupMenuTab(QTabWidget* tabWidget);
    void setupCartTab(QTabWidget* tabWidget);
    void setupOrdersTab(QTabWidget* tabWidget);
    void updateBalanceLabel();
    
    DataManager* dataManager;
    User* currentUser;
    Cart* cart;
    
    // Menu tab
    QTableWidget *productsTable;
    QSpinBox *quantitySpin;
    QPushButton *addToCartButton;
    
    // Cart tab
    QTableWidget *cartTable;
    QLabel *cartTotalLabel;
    QPushButton *removeFromCartButton;
    QPushButton *checkoutButton;
    QLineEdit *addressEdit;
    
    // Orders tab
    QTableWidget *ordersTable;
    
    // Balance
    QLabel *balanceLabel;
    QLineEdit *depositEdit;
    QPushButton *depositButton;
};

#endif // CLIENTWINDOW_H

