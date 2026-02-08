#include "mainwindow.h"
#include <QHBoxLayout>
#include <QMessageBox>
#include <QInputDialog>
#include <QDate>
#include <QSqlError>
#include <QFormLayout>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QDateEdit>
#include <QTimeEdit>
#include <QDialog>
#include <QLineEdit>
#include <QDialogButtonBox>
#include <vector>


// ==================== РЕАЛИЗАЦИЯ setupUI() ====================

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setupUI();
    displayData();
}

// ==================== РЕАЛИЗАЦИЯ setupUI() ====================
void MainWindow::setupUI() {
    QWidget* centralWidget = new QWidget(this);
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);

    // Заголовок
    QLabel* title = new QLabel("📦 Продуктовый магазин", this);
    title->setStyleSheet("font-size: 18px; font-weight: bold; padding: 10px;");
    mainLayout->addWidget(title);

    // Вкладки для разных сущностей
    tabWidget = new QTabWidget(this);

    // Вкладка категорий
    QWidget* categoriesTab = new QWidget();
    QVBoxLayout* categoriesLayout = new QVBoxLayout(categoriesTab);
    categoriesTable = new QTableWidget(this);
    categoriesTable->setColumnCount(2);
    categoriesTable->setHorizontalHeaderLabels(QStringList() << "ID" << "Название категории");
    categoriesTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    categoriesTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    categoriesTable->setSelectionMode(QAbstractItemView::SingleSelection);

    // Кнопка добавить и удалить
    QHBoxLayout* categoriesBtnLayout = new QHBoxLayout();
    QPushButton* addCategoryBtn = new QPushButton("+ Добавить категорию", this);
    QPushButton* deleteCategoryBtn = new QPushButton("Удалить", this);
    connect(addCategoryBtn, &QPushButton::clicked, this, &MainWindow::addCategory);
    connect(deleteCategoryBtn, &QPushButton::clicked, this, &MainWindow::deleteRow);

    categoriesBtnLayout->addWidget(deleteCategoryBtn);
    categoriesBtnLayout->addWidget(addCategoryBtn);
    categoriesBtnLayout->addStretch();
    categoriesLayout->addWidget(categoriesTable);
    categoriesLayout->addLayout(categoriesBtnLayout);
    tabWidget->addTab(categoriesTab, "Категории");

    // Вкладка товаров
    QHBoxLayout* productButtonsLayout = new QHBoxLayout();
    QWidget* productsTab = new QWidget();
    QVBoxLayout* productsLayout = new QVBoxLayout(productsTab);
    productsTable = new QTableWidget(this);
    productsTable->setColumnCount(4);
    productsTable->setHorizontalHeaderLabels(
        QStringList() << "ID" << "Название" << "Категория" << "Производитель");
    productsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    productsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    productsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    // Кнопка добавить и удалить
    QPushButton* deleteProductBtn = new QPushButton("Удалить", this);
    QPushButton* addProductBtn = new QPushButton("+ Добавить товар", this);
    connect(deleteProductBtn, &QPushButton::clicked, this, &MainWindow::deleteRow);
    connect(addProductBtn, &QPushButton::clicked, this, &MainWindow::addProduct);

    productButtonsLayout->addWidget(deleteProductBtn);
    productButtonsLayout->addWidget(addProductBtn);
    productButtonsLayout->addStretch();
    productsLayout->addWidget(productsTable);
    productsLayout->addLayout(productButtonsLayout);
    tabWidget->addTab(productsTab, "Товары");

    // Вкладка склада
    QWidget* warehouseTab = new QWidget();
    QVBoxLayout* warehouseLayout = new QVBoxLayout(warehouseTab);
    warehouseTable = new QTableWidget(this);
    warehouseTable->setColumnCount(10);
    warehouseTable->setHorizontalHeaderLabels(
        QStringList() << "ID" << "Склад" << "Адрес" << "Категория" << "Товар"
                      << "Кол-во" << "Цена" << "Стоимость" << "Срок" << "Производитель");
    warehouseTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    warehouseTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    warehouseTable->setSelectionMode(QAbstractItemView::SingleSelection);
    // Кнопка добавить и удалить
    QHBoxLayout* warehouseButtonsLayout = new QHBoxLayout();
    QPushButton* deleteWarehouseBtn = new QPushButton("Удалить", this);
    QPushButton* addWarehouseBtn = new QPushButton("+ Добавить на склад", this);
    connect(deleteWarehouseBtn, &QPushButton::clicked, this, &MainWindow::deleteRow);
    connect(addWarehouseBtn, &QPushButton::clicked, this, &MainWindow::addWarehouseItem);

    warehouseButtonsLayout->addWidget(deleteWarehouseBtn);
    warehouseButtonsLayout->addWidget(addWarehouseBtn);
    warehouseButtonsLayout->addStretch();

    warehouseLayout->addWidget(warehouseTable);
    warehouseLayout->addLayout(warehouseButtonsLayout);
    tabWidget->addTab(warehouseTab, "Склад");

    // Вкладка доставки
    QWidget* deliveryTab = new QWidget();
    QVBoxLayout* deliveryLayout = new QVBoxLayout(deliveryTab);
    deliveryTable = new QTableWidget(this);
    deliveryTable->setColumnCount(6);
    deliveryTable->setHorizontalHeaderLabels(
        QStringList() << "ID" << "Тип доставки" << "Адрес" << "Стоимость" << "Время" << "№ заказа");
    deliveryTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    deliveryTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    deliveryTable->setSelectionMode(QAbstractItemView::SingleSelection);
    // Кнопка добавить и удалить
    QHBoxLayout* deliveryButtonsLayout = new QHBoxLayout();
    QPushButton* deleteDeliveryBtn = new QPushButton("Удалить", this);
    QPushButton* addDeliveryBtn = new QPushButton("+ Добавить доставку", this);
    connect(deleteDeliveryBtn, &QPushButton::clicked, this, &MainWindow::deleteRow);
    connect(addDeliveryBtn, &QPushButton::clicked, this, &MainWindow::addDelivery);

    deliveryButtonsLayout->addWidget(deleteDeliveryBtn);
    deliveryButtonsLayout->addWidget(addDeliveryBtn);
    deliveryButtonsLayout->addStretch();
    deliveryLayout->addWidget(deliveryTable);
    deliveryLayout->addLayout(deliveryButtonsLayout);
    tabWidget->addTab(deliveryTab, "Доставка");
    // Вкладка заказов
    QWidget* ordersTab = new QWidget();
    QVBoxLayout* ordersLayout = new QVBoxLayout(ordersTab);
    ordersTable = new QTableWidget(this);
    ordersTable->setColumnCount(9);
    ordersTable->setHorizontalHeaderLabels(
        QStringList() << "ID" << "№ заказа" << "Доставка" << "Склад" << "Категория"
                      << "Товар" << "Кол-во" << "Стоимость" << "Адрес" << "Дата");
    ordersTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ordersTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ordersTable->setSelectionMode(QAbstractItemView::SingleSelection);
    // Кнопка добавить и удалить
    QHBoxLayout* orderButtonsLayout = new QHBoxLayout();
    QPushButton* deleteOrderBtn = new QPushButton("Удалить", this);
    QPushButton* addOrderBtn = new QPushButton("Создать заказ", this);
    QPushButton* refreshBtn = new QPushButton("Обновить", this);
    QPushButton* showStatsBtn = new QPushButton("Статистика", this);

    connect(deleteOrderBtn, &QPushButton::clicked, this, &MainWindow::deleteRow);
    connect(addOrderBtn, &QPushButton::clicked, this, &MainWindow::addOrder);
    connect(refreshBtn, &QPushButton::clicked, this, &MainWindow::refreshData);
    connect(showStatsBtn, &QPushButton::clicked, this, &MainWindow::showStatistics);

    orderButtonsLayout->addWidget(deleteOrderBtn);
    orderButtonsLayout->addWidget(addOrderBtn);
    orderButtonsLayout->addWidget(refreshBtn);
    orderButtonsLayout->addWidget(showStatsBtn);
    orderButtonsLayout->addStretch();

    ordersLayout->addWidget(ordersTable);
    ordersLayout->addLayout(orderButtonsLayout);
    tabWidget->addTab(ordersTab, "Заказы");

    mainLayout->addWidget(tabWidget);

    // Панель информации
    QGroupBox* infoGroup = new QGroupBox("📊 Информация о системе", this);
    QVBoxLayout* infoLayout = new QVBoxLayout(infoGroup);
    infoDisplay = new QTextEdit(this);
    infoDisplay->setReadOnly(true);
    infoDisplay->setMaximumHeight(150);
    infoLayout->addWidget(infoDisplay);
    mainLayout->addWidget(infoGroup);

    setCentralWidget(centralWidget);
    resize(1200, 800);
    setWindowTitle("Продуктовый магазин");
}
// ==================== РЕАЛИЗАЦИЯ КЛАССА CATEGORY ====================

Category::Category(int id, const std::string& name) : id(id), name(name) {}

int Category::getId() const {
    return id;
}
std::string Category::getName() const {
    return name;
}
void Category::rename(const std::string& newName) {
    name = newName;
}
// ==================== РЕАЛИЗАЦИЯ КЛАССА PRODUCT ====================

Product::Product(int id, const std::string& name, const std::string& category, const std::string& manufacturer)
    : id(id), name(name), category(category), manufacturer(manufacturer) {}

int Product::getId() const {
    return id;
}
std::string Product::getName() const {
    return name;
}
std::string Product::getCategory() const {
    return category;
}
std::string Product::getManufacturer() const {
    return manufacturer;
}
void Product::setName(const std::string& n) {
    name = n;
}
void Product::setManufacturer(const std::string& m) {
    manufacturer = m;
}
// ==================== РЕАЛИЗАЦИЯ КЛАССА WAREHOUSEITEM ====================

WarehouseItem::WarehouseItem(int id, const std::string& warehouseName, const std::string& address,
                             const std::string& category, const std::string& product, int amount,
                             double pricePerUnit, double totalCost, const std::string& shelfLife,
                             const std::string& manufacturer)
    : id(id), warehouseName(warehouseName), address(address), category(category),
    product(product), amount(amount), pricePerUnit(pricePerUnit), totalCost(totalCost),
    shelfLife(shelfLife), manufacturer(manufacturer) {}

int WarehouseItem::getId() const {
    return id;
}
std::string WarehouseItem::getWarehouseName() const {
    return warehouseName;
}
std::string WarehouseItem::getAddress() const {
    return address;
}
std::string WarehouseItem::getCategory() const {
    return category;
}
std::string WarehouseItem::getProduct() const {
    return product;
}
int WarehouseItem::getAmount() const {
    return amount;
}
double WarehouseItem::getPricePerUnit() const {
    return pricePerUnit;
}
double WarehouseItem::getTotalCost() const {
    return totalCost;
}
std::string WarehouseItem::getShelfLife() const {
    return shelfLife;
}
std::string WarehouseItem::getManufacturer() const {
    return manufacturer;
}

QString WarehouseItem::toString() const {
    return QString("%1 (%2): %3 шт. x %4 руб. = %5 руб.")
        .arg(QString::fromStdString(product), QString::fromStdString(warehouseName))
        .arg(amount)
        .arg(pricePerUnit, 0, 'f', 2)
        .arg(totalCost, 0, 'f', 2);
}

// ==================== РЕАЛИЗАЦИЯ КЛАССА DELIVERY ====================

Delivery::Delivery(int id, const std::string& name, const std::string& address,
                   double price, const std::string& time, int orderNumber)
    : id(id), name(name), address(address), price(price),
    time(time), orderNumber(orderNumber) {}

int Delivery::getId() const {
    return id;
}
std::string Delivery::getName() const {
    return name;
}
std::string Delivery::getAddress() const {
    return address;
}
double Delivery::getPrice() const {
    return price;
}
std::string Delivery::getTime() const {
    return time;
}
int Delivery::getOrderNumber() const {
    return orderNumber;
}

// ==================== РЕАЛИЗАЦИЯ КЛАССА ORDER ====================

Order::Order(int id, int orderNumber, const std::string& deliveryName,
             const std::string& categoryName, const std::string warehouseName,
             const std::string& productName, int amount, double totalCost,
             const std::string& address, const std::string& date)
    : id(id), orderNumber(orderNumber),
    warehouseName(warehouseName),
    deliveryName(deliveryName),
    categoryName(categoryName),
    productName(productName),
    amount(amount), totalCost(totalCost),
    address(address), date(date) {}

int Order::getId() const {
    return id;
}
int Order::getOrderNumber() const {
    return orderNumber;
}
std::string Order::getWarehouseName() const {
    return warehouseName;
}
std::string Order::getDeliveryName() const {
    return deliveryName;
}
std::string Order::getCategoryName() const {
    return categoryName;
}
std::string Order::getProductCategory() const {
    return productCategory;
}
std::string Order::getProductName() const {
    return productName;
}
int Order::getAmount() const {
    return amount;
}
double Order::getTotalCost() const {
    return totalCost;
}
std::string Order::getAddress() const {
    return address;
}
std::string Order::getDate() const {
    return date;
}
void Order::setTotalCost(double sum) {
    totalCost = sum;
}
void Order::calculateTotal() {
    totalCost = amount * 100.0;
}
QString Order::toString() const {
    return QString("Заказ #%1 от %2\nТовар: %3 (%4 шт.)\nДоставка: %5\nИтого: %6 руб.")
        .arg(QString::number(orderNumber), QString::fromStdString(date),
             QString::fromStdString(productName), QString::number(amount),
             QString::fromStdString(deliveryName), QString::number(totalCost, 'f', 2));
}

// ==================== РЕАЛИЗАЦИЯ DBManager ====================

DBManager::DBManager() {
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("shop.db");

    if (!db.open()) {
        qDebug() << "Error connection:" << db.lastError().text();
        return;
    }
    qDebug() << "Connection is successfull to db";
    createTables();
    if (isDatabaseEmpty()) {
        initializeTestData();
    }
}

DBManager& DBManager::instance(){
    static DBManager inst;
    return inst;
}

QSqlDatabase& DBManager::openDB(){
    return db;
}

void DBManager::closeDB(){
    db.close();
    qDebug() << "Connection is closed";
}

void DBManager::createTables() {
    QSqlQuery query;

    // Таблица категорий
    query.exec("CREATE TABLE IF NOT EXISTS categories ("
               "id INTEGER PRIMARY KEY, "
               "name TEXT NOT NULL UNIQUE)");

    // Таблица продуктов
    query.exec("CREATE TABLE IF NOT EXISTS products ("
               "id INTEGER PRIMARY KEY, "
               "name TEXT NOT NULL, "
               "category TEXT NOT NULL, "
               "manufacturer TEXT NOT NULL)");

    // Таблица склада
    query.exec("CREATE TABLE IF NOT EXISTS warehouse ("
               "id INTEGER PRIMARY KEY, "
               "warehouse_name TEXT NOT NULL, "
               "address TEXT NOT NULL, "
               "category TEXT NOT NULL, "
               "product TEXT NOT NULL, "
               "amount INTEGER NOT NULL, "
               "price_per_unit REAL NOT NULL, "
               "total_cost REAL NOT NULL, "
               "shelf_life TEXT NOT NULL, "
               "manufacturer TEXT NOT NULL)");

    // Таблица доставки
    query.exec("CREATE TABLE IF NOT EXISTS deliveries ("
               "id INTEGER PRIMARY KEY, "
               "name TEXT NOT NULL, "
               "address TEXT NOT NULL, "
               "price REAL NOT NULL, "
               "time TEXT NOT NULL, "
               "order_number INTEGER)");

    // Таблица заказов
    query.exec("CREATE TABLE IF NOT EXISTS orders ("
               "id INTEGER PRIMARY KEY, "
               "order_number INTEGER NOT NULL, "
               "delivery_name TEXT NOT NULL, "
               "warehouse_name TEXT NOT NULL, "
               "category_name TEXT NOT NULL, "
               "product_name TEXT NOT NULL, "
               "amount INTEGER NOT NULL, "
               "total_cost REAL NOT NULL, "
               "address TEXT NOT NULL, "
               "date TEXT NOT NULL)");
}

bool DBManager::isDatabaseEmpty() {
    QSqlQuery query("SELECT COUNT(*) FROM categories");
    if (query.next()) {
        return query.value(0).toInt() == 0;
    }
    return true;
}

void DBManager::initializeTestData() {
    qDebug() << "Инициализация тестовых данных...";

    QSqlQuery query;

    // Добавляем категории
    QStringList categories = {"Фрукты", "Овощи", "Молочные продукты",
                              "Мясные продукты", "Кондитерские изделия", "Вода"};

    for (int i = 0; i < categories.size(); ++i) {
        query.prepare("INSERT INTO categories (id, name) VALUES (?, ?)");
        query.addBindValue(i + 1);
        query.addBindValue(categories[i]);
        query.exec();
    }

    // Добавляем продукты
    query.exec("INSERT INTO products VALUES (1, 'Апельсин', 'Фрукты', 'Global Village')");
    query.exec("INSERT INTO products VALUES (2, 'Огурец', 'Овощи', 'Деревня Домодедово')");
    query.exec("INSERT INTO products VALUES (3, 'Молоко отборное', 'Молочные продукты', 'Терра Нова')");
    query.exec("INSERT INTO products VALUES (4, 'Говядина', 'Мясные продукты', 'Мираторг')");
    query.exec("INSERT INTO products VALUES (5, 'Брауни', 'Кондитерские изделия', 'Кондитерская номер 1')");
    query.exec("INSERT INTO products VALUES (6, 'Вода негазированная', 'Вода', 'Шишкин лес')");

    // Добавляем данные на склад
    query.exec("INSERT INTO warehouse VALUES (1, 'Санкт-Петербург', 'Адрес склада СПБ', 'Фрукты', 'Апельсин', 200, 50.0, 10000.0, '2 месяца', 'Global Village')");
    query.exec("INSERT INTO warehouse VALUES (2, 'Ленобласть', 'Адрес склада ЛО', 'Овощи', 'Огурец', 300, 5.0, 1500.0, '2 месяца', 'Деревня Домодедово')");

    // Добавляем способы доставки
    query.exec("INSERT INTO deliveries VALUES (1, 'Доставка до дома', 'Адрес доставки', 100.0, '17:00', 100)");
    query.exec("INSERT INTO deliveries VALUES (2, 'Самовывоз из магазина', 'Адрес магазина', 0.0, '18:00', 101)");

    qDebug() << "Тестовые данные добавлены";
}

// ==================== РЕАЛИЗАЦИЯ CategoryManager ====================

CategoryManager::CategoryManager() : db(DBManager::instance().openDB()) {
    // Создаем таблицу при необходимости
    QSqlQuery query(db);
    query.prepare("CREATE TABLE IF NOT EXISTS categories ("
                  "id INTEGER PRIMARY KEY,"
                  "name TEXT NOT NULL)");
    query.exec();
}

void CategoryManager::addCategory(const Category& c) {
    QSqlQuery query(db);
    query.prepare("INSERT INTO categories (id, name) VALUES (:id, :name)");
    query.bindValue(":id", c.getId());
    query.bindValue(":name", QString::fromStdString(c.getName()));

    if (!query.exec()) {
        qDebug() << "Ошибка добавления категории:" << query.lastError().text();
    } else {
        qDebug() << "Категория добавлена в БД:" << c.getId() << c.getName();
    }
}

void CategoryManager::checkCategory(int id_, std::string name_) {
    QSqlQuery query(db);
    query.prepare("SELECT * FROM categories WHERE id = :id AND name = :name");
    query.bindValue(":id", id_);
    query.bindValue(":name", QString::fromStdString(name_));

    if (!query.exec()) {
        qDebug() << "Ошибка проверки категории:" << query.lastError().text();
    } else {
        if (query.next()) {
            qDebug() << "Категория найдена:" << query.value(0).toInt() << query.value(1).toString();
        } else {
            qDebug() << "Категория не найдена";
        }
    }
}

std::vector<Category> CategoryManager::getAllCategories() {
    std::vector<Category> categories;

    QSqlQuery query(db);
    query.prepare("SELECT id, name FROM categories ORDER BY id");

    if (!query.exec()) {
        qDebug() << "Ошибка загрузки категорий:" << query.lastError().text();
        return categories;
    }

    while (query.next()) {
        int id = query.value(0).toInt();
        std::string name = query.value(1).toString().toStdString();
        categories.push_back(Category(id, name));
    }

    return categories;
}

bool CategoryManager::deleteCategory(int id) {
    QSqlQuery query(db);
    query.prepare("DELETE FROM categories WHERE id = :id");
    query.bindValue(":id", id);
    return query.exec();
}

// ==================== РЕАЛИЗАЦИЯ ProductManager ====================

ProductManager::ProductManager() : db(DBManager::instance().openDB()) {
    QSqlQuery query(db);
    query.prepare("CREATE TABLE IF NOT EXISTS products (id INTEGER PRIMARY KEY,"
                  "name TEXT NOT NULL,"
                  "category TEXT NOT NULL,"
                  "manufacturer TEXT NOT NULL)");
    query.exec();
}

void ProductManager::addProducts(const Product& p) {
    QSqlQuery query(db);
    query.prepare("INSERT INTO products (id, name, category, manufacturer) VALUES (:id, :name, :category, :manufacturer)");
    query.bindValue(":id", p.getId());
    query.bindValue(":name", QString::fromStdString(p.getName()));
    query.bindValue(":category", QString::fromStdString(p.getCategory()));
    query.bindValue(":manufacturer", QString::fromStdString(p.getManufacturer()));

    if (!query.exec()) {
        qDebug() << "Ошибка добавления продукта:" << query.lastError().text();
    } else {
        qDebug() << "Продукт добавлен в БД:" << p.getId() << p.getName();
    }
}

void ProductManager::checkProducts(int id_, std::string name_) {
    QSqlQuery query(db);
    query.prepare("SELECT * FROM products WHERE id = :id AND name = :name");
    query.bindValue(":id", id_);
    query.bindValue(":name", QString::fromStdString(name_));

    if (!query.exec()) {
        qDebug() << "Ошибка проверки продукта:" << query.lastError().text();
    } else {
        if (query.next()) {
            qDebug() << "Продукт найден:" << query.value(0).toInt() << query.value(1).toString();
        } else {
            qDebug() << "Продукт не найден";
        }
    }
}

std::vector<Product> ProductManager::getAllProducts() {
    std::vector<Product> products;

    QSqlQuery query(db);
    query.prepare("SELECT id, name, category, manufacturer FROM products ORDER BY id");

    if (!query.exec()) {
        qDebug() << "Ошибка загрузки продуктов:" << query.lastError().text();
        return products;
    }

    while (query.next()) {
        int id = query.value(0).toInt();
        std::string name = query.value(1).toString().toStdString();
        std::string category = query.value(2).toString().toStdString();
        std::string manufacturer = query.value(3).toString().toStdString();
        products.push_back(Product(id, name, category, manufacturer));
    }

    return products;
}

bool ProductManager::deleteProduct(int id) {
    QSqlQuery query(db);
    query.prepare("DELETE FROM products WHERE id = :id");
    query.bindValue(":id", id);

    return query.exec();
}

// ==================== РЕАЛИЗАЦИЯ WarehouseManager ====================

WarehouseManager::WarehouseManager() : db(DBManager::instance().openDB()) {
    QSqlQuery query(db);
    query.prepare("CREATE TABLE IF NOT EXISTS warehouse ("
                  "id INTEGER PRIMARY KEY, "
                  "warehouse_name TEXT NOT NULL, "
                  "address TEXT NOT NULL, "
                  "category TEXT NOT NULL, "
                  "product TEXT NOT NULL, "
                  "amount INTEGER NOT NULL, "
                  "price_per_unit REAL NOT NULL, "
                  "total_cost REAL NOT NULL, "
                  "shelf_life TEXT NOT NULL, "
                  "manufacturer TEXT NOT NULL)");
    query.exec();
}

void WarehouseManager::addWarehouseItem(const WarehouseItem& item) {
    QSqlQuery query(db);
    query.prepare("INSERT INTO warehouse (id, warehouse_name, address, category, product, amount, price_per_unit, total_cost, shelf_life, manufacturer) "
                  "VALUES (:id, :warehouse_name, :address, :category, :product, :amount, :price_per_unit, :total_cost, :shelf_life, :manufacturer)");

    query.bindValue(":id", item.getId());
    query.bindValue(":warehouse_name", QString::fromStdString(item.getWarehouseName()));
    query.bindValue(":address", QString::fromStdString(item.getAddress()));
    query.bindValue(":category", QString::fromStdString(item.getCategory()));
    query.bindValue(":product", QString::fromStdString(item.getProduct()));
    query.bindValue(":amount", item.getAmount());
    query.bindValue(":price_per_unit", item.getPricePerUnit());
    query.bindValue(":total_cost", item.getTotalCost());
    query.bindValue(":shelf_life", QString::fromStdString(item.getShelfLife()));
    query.bindValue(":manufacturer", QString::fromStdString(item.getManufacturer()));

    if (!query.exec()) {
        qDebug() << "Ошибка добавления на склад:" << query.lastError().text();
    } else {
        qDebug() << "Товар добавлен на склад:" << item.getId() << item.getProduct();
    }
}

std::vector<WarehouseItem> WarehouseManager::getAllWarehouseItems() {
    std::vector<WarehouseItem> items;

    QSqlQuery query(db);
    query.prepare("SELECT id, warehouse_name, address, category, product, amount, price_per_unit, total_cost, shelf_life, manufacturer FROM warehouse ORDER BY id");

    if (!query.exec()) {
        qDebug() << "Ошибка загрузки склада:" << query.lastError().text();
        return items;
    }

    while (query.next()) {
        int id = query.value(0).toInt();
        std::string warehouseName = query.value(1).toString().toStdString();
        std::string address = query.value(2).toString().toStdString();
        std::string category = query.value(3).toString().toStdString();
        std::string product = query.value(4).toString().toStdString();
        int amount = query.value(5).toInt();
        double pricePerUnit = query.value(6).toDouble();
        double totalCost = query.value(7).toDouble();
        std::string shelfLife = query.value(8).toString().toStdString();
        std::string manufacturer = query.value(9).toString().toStdString();

        items.push_back(WarehouseItem(id, warehouseName, address, category, product,
                                      amount, pricePerUnit, totalCost, shelfLife, manufacturer));
    }

    return items;
}

bool WarehouseManager::deductFromWarehouseSimple(const std::string& warehouseName,
                                                 const std::string& productName,
                                                 int quantity) {
    QSqlQuery query(db);

    // Находим первую запись товара на складе
    query.prepare("SELECT id, amount FROM warehouse "
                  "WHERE warehouse_name = :warehouse_name AND product = :product "
                  "ORDER BY id LIMIT 1");
    query.bindValue(":warehouse_name", QString::fromStdString(warehouseName));
    query.bindValue(":product", QString::fromStdString(productName));

    if (!query.exec() || !query.next()) {
        qDebug() << "Товар не найден на складе";
        return false;
    }

    int id = query.value(0).toInt();
    int currentAmount = query.value(1).toInt();

    // Проверяем наличие
    if (currentAmount < quantity) {
        qDebug() << "Недостаточно товара. Есть:" << currentAmount << "Нужно:" << quantity;
        return false;
    }

    // Обновляем количество
    QSqlQuery updateQuery(db);
    updateQuery.prepare("UPDATE warehouse SET amount = amount - :quantity "
                        "WHERE id = :id");
    updateQuery.bindValue(":quantity", quantity);
    updateQuery.bindValue(":id", id);

    if (!updateQuery.exec()) {
        qDebug() << "Ошибка при списании:" << updateQuery.lastError().text();
        return false;
    }

    // Пересчитываем стоимость
    QSqlQuery recalcQuery(db);
    recalcQuery.prepare("UPDATE warehouse SET total_cost = amount * price_per_unit "
                        "WHERE id = :id");
    recalcQuery.bindValue(":id", id);
    recalcQuery.exec();

    // Удаляем если количество 0
    QSqlQuery deleteQuery(db);
    deleteQuery.prepare("DELETE FROM warehouse WHERE amount <= 0 AND id = :id");
    deleteQuery.bindValue(":id", id);
    deleteQuery.exec();

    qDebug() << "Товар списан успешно";
    return true;
}

bool WarehouseManager::deleteWarehouseItem(int id) {
    QSqlQuery query(db);
    query.prepare("SELECT * FROM orders");
    if (query.exec()){
        if(query.next()){
            qDebug() << "Есть существующие заказы! Удаление невозможно";
            return false;
        }
    }
    query.prepare("DELETE FROM warehouse WHERE id = :id");
    query.bindValue(":id", id);

    return query.exec();
}

double WarehouseManager::getTotalInventoryValue() {
    QSqlQuery query(db);
    query.prepare("SELECT SUM(total_cost) FROM warehouse");

    if (query.exec() && query.next()) {
        return query.value(0).toDouble();
    }

    return 0.0;
}

int WarehouseManager::getTotalItemsCount() {
    QSqlQuery query(db);
    query.prepare("SELECT SUM(amount) FROM warehouse");

    if (query.exec() && query.next()) {
        return query.value(0).toInt();
    }

    return 0;
}

// ==================== РЕАЛИЗАЦИЯ DeliveryManager ====================

DeliveryManager::DeliveryManager() : db(DBManager::instance().openDB()) {}

void DeliveryManager::addDelivery(const Delivery& item) {
    QSqlQuery query(db);
    query.prepare("INSERT INTO deliveries (id, name, address, price, time, order_number) "
                  "VALUES (:id, :name, :address, :price, :time, :order_number)");

    query.bindValue(":id", item.getId());
    query.bindValue(":name", QString::fromStdString(item.getName()));
    query.bindValue(":address", QString::fromStdString(item.getAddress()));
    query.bindValue(":price", item.getPrice());
    query.bindValue(":time", QString::fromStdString(item.getTime()));
    query.bindValue(":order_number", item.getOrderNumber());

    if (!query.exec()) {
        qDebug() << "Ошибка добавления доставки:" << query.lastError().text();
    } else {
        qDebug() << "Доставка добавлена:" << item.getId() << item.getName();
    }
}

std::vector<Delivery> DeliveryManager::getAllDeliveries() {
    std::vector<Delivery> deliveries;

    QSqlQuery query(db);
    query.prepare("SELECT id, name, address, price, time, order_number FROM deliveries ORDER BY id");

    if (!query.exec()) {
        qDebug() << "Ошибка загрузки доставок:" << query.lastError().text();
        return deliveries;
    }

    while (query.next()) {
        int id = query.value(0).toInt();
        std::string name = query.value(1).toString().toStdString();
        std::string address = query.value(2).toString().toStdString();
        double price = query.value(3).toDouble();
        std::string time = query.value(4).toString().toStdString();
        int orderNumber = query.value(5).toInt();

        deliveries.push_back(Delivery(id, name, address, price, time, orderNumber));
    }

    return deliveries;
}

bool DeliveryManager::deleteDelivery(int id) {
    QSqlQuery query(db);
    query.prepare("DELETE FROM deliveries WHERE id = :id");
    query.bindValue(":id", id);

    return query.exec();
}

// ==================== РЕАЛИЗАЦИЯ OrderManager ====================

OrderManager::OrderManager() : db(DBManager::instance().openDB()) {}

void OrderManager::addOrder(const Order& item) {
    QSqlQuery query(db);
    query.prepare("INSERT INTO orders (id, order_number, warehouse_name, delivery_name, category_name, product_name, amount, total_cost, address, date) "
                  "VALUES (:id, :order_number, :warehouse_name, :delivery_name, :category_name, :product_name, :amount, :total_cost, :address, :date)");

    query.bindValue(":id", item.getId());
    query.bindValue(":order_number", item.getOrderNumber());
    query.bindValue(":warehouse_name", QString::fromStdString(item.getWarehouseName()));
    query.bindValue(":delivery_name", QString::fromStdString(item.getDeliveryName()));
    query.bindValue(":category_name", QString::fromStdString(item.getCategoryName()));
    query.bindValue(":product_name", QString::fromStdString(item.getProductName()));
    query.bindValue(":amount", item.getAmount());
    query.bindValue(":total_cost", item.getTotalCost());
    query.bindValue(":address", QString::fromStdString(item.getAddress()));
    query.bindValue(":date", QString::fromStdString(item.getDate()));

    if (!query.exec()) {
        qDebug() << "Ошибка добавления заказа:" << query.lastError().text();
    } else {
        qDebug() << "Заказ добавлен:" << item.getId() << "№" << item.getOrderNumber();
    }
}

std::vector<Order> OrderManager::getAllOrders() {
    std::vector<Order> orders;

    QSqlQuery query(db);
    query.prepare("SELECT id, order_number, delivery_name, category_name, product_name, amount, total_cost, address, date FROM orders ORDER BY id");

    if (!query.exec()) {
        qDebug() << "Ошибка загрузки заказов:" << query.lastError().text();
        return orders;
    }

    while (query.next()) {
        int id = query.value(0).toInt();
        int orderNumber = query.value(1).toInt();
        std::string deliveryName = query.value(2).toString().toStdString();
        std::string warehouseName = query.value(3).toString().toStdString();
        std::string categoryName = query.value(4).toString().toStdString();
        std::string productName = query.value(5).toString().toStdString();
        int amount = query.value(6).toInt();
        double totalCost = query.value(7).toDouble();
        std::string address = query.value(8).toString().toStdString();
        std::string date = query.value(9).toString().toStdString();

        orders.push_back(Order(id, orderNumber, deliveryName, categoryName,
                               warehouseName, productName,
                               amount,
                               totalCost,
                               address,
                               date));
    }

    return orders;
}

bool OrderManager::deleteOrder(int id) {
    QSqlQuery query(db);
    query.prepare("DELETE FROM orders WHERE id = :id");
    query.bindValue(":id", id);

    return query.exec();
}

// ==================== РЕАЛИЗАЦИЯ МЕТОДОВ ДОБАВЛЕНИЯ ====================

void MainWindow::addCategory() {
    bool ok;
    QString name = QInputDialog::getText(this, "Новая категория",
                                         "Введите название категории:",
                                         QLineEdit::Normal, "", &ok);
    if (ok && !name.isEmpty()) {
        // Находим максимальный ID
        auto categories = categoryManager.getAllCategories();
        int newId = 1;
        for (const auto& cat : categories) {
            if (cat.getId() >= newId) {
                newId = cat.getId() + 1;
            }
        }

        Category newCategory(newId, name.toStdString());
        categoryManager.addCategory(newCategory);

        refreshData();
        QMessageBox::information(this, "Успех",
                                 QString("Категория '%1' добавлена!").arg(name));
    }
}

void MainWindow::addProduct() {
    QDialog dialog(this);
    dialog.setWindowTitle("Добавить товар");
    dialog.resize(400, 250);

    QFormLayout layout(&dialog);

    QLineEdit nameEdit;
    nameEdit.setPlaceholderText("Введите название товара");
    layout.addRow("Название товара:", &nameEdit);

    // Комбобокс с категориями
    QComboBox categoryCombo;

    auto categories = categoryManager.getAllCategories();
    for (const auto& category : categories) {
        categoryCombo.addItem(QString::fromStdString(category.getName()));
    }

    if (categories.empty()) {
        categoryCombo.setEditable(true);
        categoryCombo.addItem("");
        categoryCombo.setCurrentText("");
    }

    layout.addRow("Категория:", &categoryCombo);

    QLineEdit manufacturerEdit;
    manufacturerEdit.setPlaceholderText("Введите производителя");
    layout.addRow("Производитель:", &manufacturerEdit);

    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel,
                               Qt::Horizontal, &dialog);
    layout.addRow(&buttonBox);

    QPushButton* okButton = buttonBox.button(QDialogButtonBox::Ok);
    okButton->setEnabled(false);

    auto updateOkButton = [&]() {
        bool valid = !nameEdit.text().trimmed().isEmpty() &&
                     !categoryCombo.currentText().trimmed().isEmpty() &&
                     !manufacturerEdit.text().trimmed().isEmpty();
        okButton->setEnabled(valid);
    };

    connect(&nameEdit, &QLineEdit::textChanged, updateOkButton);
    connect(&categoryCombo, &QComboBox::currentTextChanged, updateOkButton);
    connect(&manufacturerEdit, &QLineEdit::textChanged, updateOkButton);

    connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        QString name = nameEdit.text().trimmed();
        QString category = categoryCombo.currentText().trimmed();
        QString manufacturer = manufacturerEdit.text().trimmed();

        // Находим максимальный ID
        auto products = productManager.getAllProducts();
        int newId = 1;
        for (const auto& prod : products) {
            if (prod.getId() >= newId) {
                newId = prod.getId() + 1;
            }
        }

        Product newProduct(newId, name.toStdString(), category.toStdString(), manufacturer.toStdString());
        productManager.addProducts(newProduct);

        QMessageBox::information(this, "Успех",
                                 QString("Товар '%1' добавлен успешно!").arg(name));

        refreshData();
    }
}

void MainWindow::displayData() {
    // Категории
    auto categories = categoryManager.getAllCategories();
    categoriesTable->setRowCount(categories.size());
    for (size_t i = 0; i < categories.size(); ++i) {
        categoriesTable->setItem(i, 0, new QTableWidgetItem(QString::number(categories[i].getId())));
        categoriesTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(categories[i].getName())));
    }

    // Товары
    auto products = productManager.getAllProducts();
    productsTable->setRowCount(products.size());
    for (size_t i = 0; i < products.size(); ++i) {
        productsTable->setItem(i, 0, new QTableWidgetItem(QString::number(products[i].getId())));
        productsTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(products[i].getName())));
        productsTable->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(products[i].getCategory())));
        productsTable->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(products[i].getManufacturer())));
    }

    // Склад
    auto warehouseItems = warehouseManager.getAllWarehouseItems();
    warehouseTable->setRowCount(warehouseItems.size());
    for (size_t i = 0; i < warehouseItems.size(); ++i) {
        warehouseTable->setItem(i, 0, new QTableWidgetItem(QString::number(warehouseItems[i].getId())));
        warehouseTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(warehouseItems[i].getWarehouseName())));
        warehouseTable->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(warehouseItems[i].getAddress())));
        warehouseTable->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(warehouseItems[i].getCategory())));
        warehouseTable->setItem(i, 4, new QTableWidgetItem(QString::fromStdString(warehouseItems[i].getProduct())));
        warehouseTable->setItem(i, 5, new QTableWidgetItem(QString::number(warehouseItems[i].getAmount())));
        warehouseTable->setItem(i, 6, new QTableWidgetItem(QString::number(warehouseItems[i].getPricePerUnit(), 'f', 2)));
        warehouseTable->setItem(i, 7, new QTableWidgetItem(QString::number(warehouseItems[i].getTotalCost(), 'f', 2)));
        warehouseTable->setItem(i, 8, new QTableWidgetItem(QString::fromStdString(warehouseItems[i].getShelfLife())));
        warehouseTable->setItem(i, 9, new QTableWidgetItem(QString::fromStdString(warehouseItems[i].getManufacturer())));
    }

    // Доставка
    auto deliveries = deliveryManager.getAllDeliveries();
    deliveryTable->setRowCount(deliveries.size());
    for (size_t i = 0; i < deliveries.size(); ++i) {
        deliveryTable->setItem(i, 0, new QTableWidgetItem(QString::number(deliveries[i].getId())));
        deliveryTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(deliveries[i].getName())));
        deliveryTable->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(deliveries[i].getAddress())));
        deliveryTable->setItem(i, 3, new QTableWidgetItem(QString::number(deliveries[i].getPrice(), 'f', 2)));
        deliveryTable->setItem(i, 4, new QTableWidgetItem(QString::fromStdString(deliveries[i].getTime())));
        deliveryTable->setItem(i, 5, new QTableWidgetItem(QString::number(deliveries[i].getOrderNumber())));
    }

    // Заказы
    auto orders = orderManager.getAllOrders();
    ordersTable->setRowCount(orders.size());
    for (size_t i = 0; i < orders.size(); ++i) {
        ordersTable->setItem(i, 0, new QTableWidgetItem(QString::number(orders[i].getId())));
        ordersTable->setItem(i, 1, new QTableWidgetItem(QString::number(orders[i].getOrderNumber())));
        ordersTable->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(orders[i].getDeliveryName())));
        ordersTable->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(orders[i].getWarehouseName())));
        ordersTable->setItem(i, 4, new QTableWidgetItem(QString::fromStdString(orders[i].getCategoryName())));
        ordersTable->setItem(i, 5, new QTableWidgetItem(QString::fromStdString(orders[i].getProductName())));
        ordersTable->setItem(i, 6, new QTableWidgetItem(QString::number(orders[i].getAmount())));
        ordersTable->setItem(i, 7, new QTableWidgetItem(QString::number(orders[i].getTotalCost(), 'f', 2)));
        ordersTable->setItem(i, 8, new QTableWidgetItem(QString::fromStdString(orders[i].getAddress())));
        ordersTable->setItem(i, 9, new QTableWidgetItem(QString::fromStdString(orders[i].getDate())));
    }

    updateInfoDisplay();
}
// ==================== РЕАЛИЗАЦИЯ ОСТАЛЬНЫХ МЕТОДОВ ====================

void MainWindow::refreshData() {
    displayData();
    QMessageBox::information(this, "Обновление", "Данные успешно обновлены!");
}

void MainWindow::showStatistics() {
    double warehouseValue = warehouseManager.getTotalInventoryValue();
    int totalItems = warehouseManager.getTotalItemsCount();
    auto categories = categoryManager.getAllCategories();
    auto products = productManager.getAllProducts();
    auto deliveries = deliveryManager.getAllDeliveries();

    QString stats = QString("Общая стоимость товаров на складе: %1 руб.\n"
                            "Общее количество товаров: %2 шт.\n"
                            "Категорий товаров: %3\n"
                            "Товаров в каталоге: %4\n"
                            "Типов доставки: %5")
                        .arg(warehouseValue, 0, 'f', 2)
                        .arg(totalItems)
                        .arg(categories.size())
                        .arg(products.size())
                        .arg(deliveries.size());

    QMessageBox::information(this, "Статистика системы", stats);
}

void MainWindow::addWarehouseItem() {
    QDialog dialog(this);
    dialog.setWindowTitle("Добавить товар на склад");
    dialog.resize(500, 350);

    QFormLayout layout(&dialog);

    QComboBox warehouseCombo;
    warehouseCombo.addItem("Санкт-Петербург");
    warehouseCombo.addItem("Ленобласть");
    warehouseCombo.addItem("Москва");
    warehouseCombo.addItem("Московская область");
    warehouseCombo.setCurrentIndex(0);
    layout.addRow("Склад:", &warehouseCombo);

    QLineEdit addressEdit;
    addressEdit.setPlaceholderText("Введите адрес склада");
    addressEdit.setText("ул. Примерная, 123");
    layout.addRow("Адрес склада:", &addressEdit);

    // Комбобокс с товарами
    QComboBox productCombo;
    auto products = productManager.getAllProducts();
    for (const auto& product : products) {
        productCombo.addItem(QString::fromStdString(product.getName()), QVariant(product.getId()));
    }
    layout.addRow("Товар:", &productCombo);

    QSpinBox amountSpin;
    amountSpin.setRange(1, 10000);
    amountSpin.setValue(100);
    layout.addRow("Количество:", &amountSpin);

    QDoubleSpinBox priceSpin;
    priceSpin.setRange(0.01, 100000.0);
    priceSpin.setValue(50.0);
    priceSpin.setDecimals(2);
    priceSpin.setPrefix("₽ ");
    layout.addRow("Цена за штуку:", &priceSpin);

    QLineEdit shelfLifeEdit;
    shelfLifeEdit.setPlaceholderText("Например: 2 месяца");
    shelfLifeEdit.setText("2 месяца");
    layout.addRow("Срок годности:", &shelfLifeEdit);

    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel,
                               Qt::Horizontal, &dialog);
    layout.addRow(&buttonBox);

    connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        QString warehouseName = warehouseCombo.currentText();
        QString address = addressEdit.text().trimmed();

        // Получаем информацию о выбранном товаре
        QString productName = productCombo.currentText();
        QString category = "";
        QString manufacturer = "";

        int productId = productCombo.currentData().toInt();
        for (const auto& product : products) {
            if (product.getId() == productId) {
                category = QString::fromStdString(product.getCategory());
                manufacturer = QString::fromStdString(product.getManufacturer());
                break;
            }
        }

        int amount = amountSpin.value();
        double pricePerUnit = priceSpin.value();
        double totalCost = amount * pricePerUnit;
        QString shelfLife = shelfLifeEdit.text().trimmed();

        // Генерируем новый ID
        auto warehouseItems = warehouseManager.getAllWarehouseItems();
        int newId = 1;
        for (const auto& item : warehouseItems) {
            if (item.getId() >= newId) {
                newId = item.getId() + 1;
            }
        }

        // Добавляем на склад
        WarehouseItem newItem(newId,
                              warehouseName.toStdString(),
                              address.toStdString(),
                              category.toStdString(),
                              productName.toStdString(),
                              amount, pricePerUnit, totalCost,
                              shelfLife.toStdString(),
                              manufacturer.toStdString());

        warehouseManager.addWarehouseItem(newItem);

        QMessageBox::information(this, "Успех",
                                 QString("Товар '%1' добавлен на склад '%2' в количестве %3 шт.")
                                     .arg(productName).arg(warehouseName).arg(amount));

        refreshData();
    }
}

void MainWindow::addDelivery() {
    QDialog dialog(this);
    dialog.setWindowTitle("Добавить способ доставки");
    dialog.resize(400, 250);

    QFormLayout layout(&dialog);

    QComboBox deliveryTypeCombo;
    deliveryTypeCombo.addItem("Доставка до дома");
    deliveryTypeCombo.addItem("Самовывоз из магазина");
    deliveryTypeCombo.addItem("Доставка курьером");
    deliveryTypeCombo.addItem("Почта России");
    layout.addRow("Тип доставки:", &deliveryTypeCombo);

    QLineEdit addressEdit;
    addressEdit.setPlaceholderText("Введите адрес доставки/магазина");
    layout.addRow("Адрес:", &addressEdit);

    QDoubleSpinBox priceSpin;
    priceSpin.setRange(0.0, 5000.0);
    priceSpin.setValue(100.0);
    priceSpin.setDecimals(2);
    priceSpin.setPrefix("₽ ");
    layout.addRow("Стоимость доставки:", &priceSpin);

    QTimeEdit timeEdit;
    timeEdit.setDisplayFormat("HH:mm");
    timeEdit.setTime(QTime(17, 0));
    layout.addRow("Время доставки:", &timeEdit);
// Добавил orderNumbercombobox для списка доступных заказов
    QComboBox orderNumbercombobox;

    auto orderNumbers = orderManager.getAllOrders();
    for (const auto& orders_n : orderNumbers) {
        orderNumbercombobox.addItem(QString::number(orders_n.getOrderNumber()),
                                    orders_n.getOrderNumber());
    }

    layout.addRow("Номер заказа:", &orderNumbercombobox);
// Добавил orderNumbercombobox для списка доступных заказов

    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel,
                               Qt::Horizontal, &dialog);
    layout.addRow(&buttonBox);

    connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        if (addressEdit.text().trimmed().isEmpty()){
            QMessageBox::warning(this, "Ошибка", "Адрес обязателен для заполнения");
            return;
        }

        QString name = deliveryTypeCombo.currentText();
        QString address = addressEdit.text().trimmed();
        double price = priceSpin.value();
        QString time = timeEdit.time().toString("HH:mm");
// Изменил в условии orderNumbercombobox для списка доступных заказов в int
        int orderNumber = orderNumbercombobox.currentText().toInt();
// Изменил в условии orderNumbercombobox для списка доступных заказов в int
        // Генерируем новый ID
        auto deliveries = deliveryManager.getAllDeliveries();
        int newId = 1;
        for (const auto& delivery : deliveries) {
            if (delivery.getId() >= newId) {
                newId = delivery.getId() + 1;
            }
        }

        // Добавляем доставку
        Delivery newDelivery(newId,
                             name.toStdString(),
                             address.toStdString(),
                             price,
                             time.toStdString(),
                             orderNumber);

        deliveryManager.addDelivery(newDelivery);

        QMessageBox::information(this, "Успех",
                                 QString("Способ доставки '%1' добавлен успешно!").arg(name));

        refreshData();
    }
}

void MainWindow::addOrder() {
    QDialog dialog(this);
    dialog.setWindowTitle("Создать новый заказ");
    dialog.resize(500, 350);

    QFormLayout layout(&dialog);

    // Номер заказа (можно автогенерировать)
    QSpinBox orderNumberSpin;
    orderNumberSpin.setRange(100, 999);

    // Получаем текущие заказы для генерации номера
    auto orders = orderManager.getAllOrders();
    int maxOrderNumber = 100;
    for (const auto& order : orders) {
        if (order.getOrderNumber() > maxOrderNumber) {
            maxOrderNumber = order.getOrderNumber();
        }
    }
    orderNumberSpin.setValue(maxOrderNumber + 1);

    orderNumberSpin.setReadOnly(false);
    layout.addRow("Номер заказа:", &orderNumberSpin);

    // Комбобокс со складами
    QComboBox warehouseComboBox;
    warehouseComboBox.addItem("Санкт-Петербург");
    warehouseComboBox.addItem("Ленобласть");
    warehouseComboBox.addItem("Москва");
    warehouseComboBox.addItem("Московская область");
    layout.addRow("Склад:", &warehouseComboBox);
    // омбобокс с категориями
    QComboBox categoryCombo;
    auto categories = categoryManager.getAllCategories();
    for(const auto& category : categories) {
        categoryCombo.addItem(QString::fromStdString(category.getName()));
    }
    layout.addRow("Категория:", &categoryCombo);
    // Дата заказа
    QDateEdit dateEdit;
    dateEdit.setDate(QDate::currentDate());
    dateEdit.setCalendarPopup(true);
    layout.addRow("Дата заказа:", &dateEdit);

    // Выбор товара
    QComboBox productCombo;
    auto products = productManager.getAllProducts();
    for (const auto& product : products) {
        productCombo.addItem(QString::fromStdString(product.getName()), QVariant(product.getId()));
    }
    layout.addRow("Товар:", &productCombo);

    // Количество
    QSpinBox amountSpin;
    amountSpin.setRange(1, 1000);
    amountSpin.setValue(1);
    layout.addRow("Количество:", &amountSpin);

    // Способ доставки
    QComboBox deliveryCombo;
    auto deliveries = deliveryManager.getAllDeliveries();
    for (const auto& delivery : deliveries) {
        deliveryCombo.addItem(QString::fromStdString(delivery.getName()));
    }
    if (deliveries.empty()) {
        deliveryCombo.addItem("Доставка до дома");
        deliveryCombo.addItem("Самовывоз");
    }
    layout.addRow("Способ доставки:", &deliveryCombo);

    // Адрес доставки
    QLineEdit addressEdit;
    addressEdit.setPlaceholderText("Введите адрес доставки");
    addressEdit.setText("ул. Примерная, 123");
    layout.addRow("Адрес доставки:", &addressEdit);

    // Итоговая стоимость (авторасчет)
    QLabel totalCostLabel("0.00 ₽");
    totalCostLabel.setStyleSheet("font-weight: bold; color: green; font-size: 14px;");

    // Автоматический расчет стоимости при изменении количества
    auto updateTotalCost = [&amountSpin, &totalCostLabel]() {
        double total = amountSpin.value() * 100.0; // Базовая цена 100 руб за штуку
        totalCostLabel.setText(QString("%1 ₽").arg(total, 0, 'f', 2));
    };

    connect(&amountSpin, QOverload<int>::of(&QSpinBox::valueChanged), updateTotalCost);

    layout.addRow("Итоговая стоимость:", &totalCostLabel);
    updateTotalCost(); // Инициализация

    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel,
                               Qt::Horizontal, &dialog);
    layout.addRow(&buttonBox);

    connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        int orderNumber = orderNumberSpin.value();
        QString date = dateEdit.date().toString("yyyy-MM-dd");
        QString productName = productCombo.currentText();
        QString deliveryName = deliveryCombo.currentText();
        QString warehouseName = warehouseComboBox.currentText();
        QString categoryName = categoryCombo.currentText();
        int amount = amountSpin.value();
        QString address = addressEdit.text().trimmed();
        double totalCost = amount * 100.0; // Простой расчет

        // Генерируем новый ID
        int newId = 1;
        for (const auto& order : orders) {
            if (order.getId() >= newId) {
                newId = order.getId() + 1;
            }
        }
        // Создаем и добавляем заказ
        Order newOrder(newId, orderNumber,
                       deliveryName.toStdString(),
                       warehouseName.toStdString(),
                       categoryName.toStdString(),
                       productName.toStdString(),
                       amount, totalCost,
                       address.toStdString(),
                       date.toStdString());

        orderManager.addOrder(newOrder);

        if (!warehouseManager.deductFromWarehouseSimple(
                warehouseName.toStdString(),
                productName.toStdString(),
                amount)) {
            QMessageBox::critical(this, "Ошибка", "Не удалось списать товар со склада, количество не предусмотрено!");

            // Отменяем созданный заказ если нужно
            orderManager.deleteOrder(newId);

            return;
        }
        QMessageBox::information(this, "Заказ создан",
                                 QString("Заказ #%1 создан успешно!\n"
                                         "Товар: %2 (%3 шт.)\n"
                                         "Доставка: %4\n"
                                         "Итого: %5 ₽")
                                     .arg(orderNumber)
                                     .arg(productName)
                                     .arg(amount)
                                     .arg(deliveryName)
                                     .arg(totalCost, 0, 'f', 2));


        refreshData();
    }
}

void MainWindow::updateInfoDisplay() {
    double warehouseValue = warehouseManager.getTotalInventoryValue();
    int totalItems = warehouseManager.getTotalItemsCount();
    auto categories = categoryManager.getAllCategories();
    auto products = productManager.getAllProducts();
    auto deliveries = deliveryManager.getAllDeliveries();
    auto orders = orderManager.getAllOrders();

    QString infoText = "<b>Статистика системы:</b><br>";
    infoText += QString("Общая стоимость товаров на складе: %1 руб.<br>"
                        "Общее количество товаров: %2 шт.<br>"
                        "Категорий товаров: %3<br>"
                        "Товаров в каталоге: %4<br>"
                        "Типов доставки: %5<br>"
                        "Всего заказов: %6")
                    .arg(warehouseValue, 0, 'f', 2)
                    .arg(totalItems)
                    .arg(categories.size())
                    .arg(products.size())
                    .arg(deliveries.size())
                    .arg(orders.size());

    infoDisplay->setHtml(infoText);
}
// ==================== РЕАЛИЗАЦИЯ deleteCategory() ====================
void MainWindow::deleteRow(){
    int index = tabWidget->currentIndex();
    if (index == 0){
        int row = categoriesTable->currentRow();
        if(row < 0) return;
        int id = categoriesTable->item(row, 0)->text().toInt();
        categoryManager.deleteCategory(id);
    }
    if (index == 1){
        int row = productsTable->currentRow();
        if(row < 0) return;
        int id = productsTable->item(row, 0)->text().toInt();
        productManager.deleteProduct(id);
    }
    if (index == 2){
        int row = warehouseTable->currentRow();
        if(row < 0) return;
        int id = warehouseTable->item(row, 0)->text().toInt();
        if(!warehouseManager.deleteWarehouseItem(id)){
            QMessageBox::information(this, "Не успешно,", "Ошибка удаления, есть существующие заказы!");
            return;
        };
    }
    if (index == 3){
        int row = deliveryTable->currentRow();
        if(row < 0) return;
        int id = deliveryTable->item(row, 0)->text().toInt();
        deliveryManager.deleteDelivery(id);
    }
    if (index == 4){
        int row = ordersTable->currentRow();
        if(row < 0) return;
        int id = ordersTable->item(row, 0)->text().toInt();
        orderManager.deleteOrder(id);
    }

    QMessageBox::information(this, "Успех", "Строка удалена");
    refreshData();
}
