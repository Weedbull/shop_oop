#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QHeaderView>
#include <QVBoxLayout>
#include <QPushButton>
#include <QGroupBox>
#include <QLabel>
#include <QTextEdit>
#include <QDebug>
#include <QVector>
#include <QString>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QFormLayout>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QDateEdit>
#include <QTimeEdit>
#include <QDialog>
#include <QLineEdit>
#include <QDialogButtonBox>
#include <QMessageBox>
#include <QInputDialog>
#include <string>

// ==================== БАЗОВЫЕ КЛАССЫ СУЩНОСТЕЙ ====================

class Category {
private:
    int id;
    std::string name;
public:
    Category(int id = 0, const std::string& name = "");
    int getId() const;
    std::string getName() const;
    void rename(const std::string& newName);
};

class Product {
private:
    int id;
    std::string name;
    std::string category;
    std::string manufacturer;
public:
    Product(int id = 0, const std::string& name = "",
            const std::string& category = "", const std::string& manufacturer = "");

    int getId() const;
    std::string getName() const;
    std::string getCategory() const;
    std::string getManufacturer() const;
    void setName(const std::string& n);
    void setManufacturer(const std::string& m);
};

class WarehouseItem {
private:
    int id;
    std::string warehouseName;
    std::string address;
    std::string category;
    std::string product;
    int amount;
    double pricePerUnit;
    double totalCost;
    std::string shelfLife;
    std::string manufacturer;
public:
    WarehouseItem(int id = 0, const std::string& warehouseName = "", const std::string& address = "",
                  const std::string& category = "", const std::string& product = "", int amount = 0,
                  double pricePerUnit = 0.0, double totalCost = 0.0, const std::string& shelfLife = "",
                  const std::string& manufacturer = "");

    int getId() const;
    std::string getWarehouseName() const;
    std::string getAddress() const;
    std::string getCategory() const;
    std::string getProduct() const;
    int getAmount() const;
    double getPricePerUnit() const;
    double getTotalCost() const;
    std::string getShelfLife() const;
    std::string getManufacturer() const;

    QString toString() const;
};

class Delivery {
private:
    int id;
    std::string name;
    std::string address;
    double price;
    std::string time;
    int orderNumber;
public:
    Delivery(int id = 0, const std::string& name = "", const std::string& address = "",
             double price = 0.0, const std::string& time = "", int orderNumber = 0);

    int getId() const;
    std::string getName() const;
    std::string getAddress() const;
    double getPrice() const;
    std::string getTime() const;
    int getOrderNumber() const;
};

class Order {
private:
    int id;
    int orderNumber;
    std::string warehouseName;
    std::string deliveryName;
    std::string categoryName;
    std::string productCategory;
    std::string productName;
    int amount;
    double totalCost;
    std::string address;
    std::string date;
public:
    Order(int id = 0, int orderNumber = 0, const std::string& deliveryName = "",
          const std::string& categoryName = "", const std::string warehouseName = "",
          const std::string& productName = "", int amount = 0, double totalCost = 0.0,
          const std::string& address = "", const std::string& date = "");

    int getId() const;
    int getOrderNumber() const;
    std::string getWarehouseName() const;
    std::string getDeliveryName() const;
    std::string getCategoryName() const;
    std::string getProductCategory() const;
    std::string getProductName() const;
    int getAmount() const;
    double getTotalCost() const;
    std::string getAddress() const;
    std::string getDate() const;

    void setTotalCost(double sum);
    void calculateTotal();
    QString toString() const;
};

// ==================== DBManager ====================

class DBManager {
private:
    QSqlDatabase db;
    DBManager();
    ~DBManager() = default;
    DBManager(const DBManager&) = delete;
    DBManager& operator=(const DBManager&) = delete;

public:
    static DBManager& instance();
    QSqlDatabase& openDB();
    void closeDB();
    void createTables();
    bool isDatabaseEmpty();
    void initializeTestData();
};

// ==================== МЕНЕДЖЕРЫ ====================

class CategoryManager {
private:
    QSqlDatabase& db;

public:
    CategoryManager();
    void addCategory(const Category& c);
    void checkCategory(int id_, std::string name_);
    std::vector<Category> getAllCategories();
    bool deleteCategory(int id);
};

class ProductManager {
private:
    QSqlDatabase& db;

public:
    ProductManager();
    void addProducts(const Product& p);
    void checkProducts(int id_, std::string name_);
    std::vector<Product> getAllProducts();
    bool deleteProduct(int id);
};

class WarehouseManager {
private:
    QSqlDatabase& db;

public:
    WarehouseManager();
    bool deductFromWarehouseSimple(const std::string& warehouseName, const std::string& productName, int quantity);
    void addWarehouseItem(const WarehouseItem& item);
    std::vector<WarehouseItem> getAllWarehouseItems();
    bool deleteWarehouseItem(int id);
    double getTotalInventoryValue();
    int getTotalItemsCount();
};

class DeliveryManager {
private:
    QSqlDatabase& db;

public:
    DeliveryManager();
    void addDelivery(const Delivery& item);
    std::vector<Delivery> getAllDeliveries();
    bool deleteDelivery(int id);
};

class OrderManager {
private:
    QSqlDatabase& db;

public:
    OrderManager();
    void addOrder(const Order& item);
    std::vector<Order> getAllOrders();
    bool deleteOrder(int id);
};

// ==================== ГЛАВНОЕ ОКНО ====================

class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    QTabWidget* tabWidget;
    QTableWidget* categoriesTable;
    QTableWidget* productsTable;
    QTableWidget* warehouseTable;
    QTableWidget* deliveryTable;
    QTableWidget* ordersTable;
    QTextEdit* infoDisplay;

    CategoryManager categoryManager;
    ProductManager productManager;
    WarehouseManager warehouseManager;
    DeliveryManager deliveryManager;
    OrderManager orderManager;

    void setupUI();
    void displayData();
    void updateInfoDisplay();

public:
    MainWindow(QWidget* parent = nullptr);

private slots:
    void deleteRow();
    void refreshData();
    void addOrder();
    void showStatistics();
    void addCategory();
    void addProduct();
    void addWarehouseItem();
    void addDelivery();
};

#endif // MAINWINDOW_H
