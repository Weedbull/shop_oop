/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Widgets
{
public:
    QWidget *centralwidget;
    QGroupBox *groupBox;
    QWidget *widget;
    QVBoxLayout *verticalLayout_5;
    QPushButton *calculate;
    QGridLayout *gridLayout;
    QLabel *label_4;
    QComboBox *category;
    QLineEdit *amount_7;
    QLabel *label;
    QLineEdit *amount_4;
    QLineEdit *amount_6;
    QLabel *label_10;
    QLineEdit *amount_2;
    QLabel *label_6;
    QLineEdit *amount_8;
    QLineEdit *amount_5;
    QLabel *label_2;
    QLabel *label_3;
    QComboBox *category_2;
    QComboBox *category_6;
    QComboBox *category_4;
    QComboBox *category_7;
    QLabel *label_7;
    QVBoxLayout *verticalLayout;
    QCheckBox *juice_1;
    QCheckBox *Milk_2;
    QCheckBox *bred_white_3;
    QCheckBox *bred_black_4;
    QCheckBox *eggs_5;
    QCheckBox *meat_m_6;
    QCheckBox *chiken_g_7;
    QCheckBox *chiken_n_8;
    QLabel *label_8;
    QLabel *label_9;
    QLabel *label_12;
    QComboBox *category_8;
    QLineEdit *amount;
    QLineEdit *amount_3;
    QComboBox *category_5;
    QComboBox *category_3;
    QLabel *label_11;
    QLabel *label_13;
    QWidget *widget1;
    QVBoxLayout *verticalLayout_3;
    QLabel *result;
    QVBoxLayout *verticalLayout_2;
    QLabel *summa_products;
    QLabel *discount;
    QLabel *total_amount;
    QLabel *total;
    QWidget *widget2;
    QVBoxLayout *verticalLayout_4;
    QLabel *label_5;
    QRadioButton *payment_card;
    QRadioButton *payment_nal;
    QLabel *images;
    QMenuBar *menubar;
    QMenu *menu_4331;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *Widgets)
    {
        if (Widgets->objectName().isEmpty())
            Widgets->setObjectName("Widgets");
        Widgets->resize(725, 733);
        centralwidget = new QWidget(Widgets);
        centralwidget->setObjectName("centralwidget");
        groupBox = new QGroupBox(centralwidget);
        groupBox->setObjectName("groupBox");
        groupBox->setGeometry(QRect(30, 60, 641, 551));
        widget = new QWidget(groupBox);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(20, 30, 607, 367));
        verticalLayout_5 = new QVBoxLayout(widget);
        verticalLayout_5->setObjectName("verticalLayout_5");
        verticalLayout_5->setContentsMargins(0, 0, 0, 0);
        calculate = new QPushButton(widget);
        calculate->setObjectName("calculate");

        verticalLayout_5->addWidget(calculate);

        gridLayout = new QGridLayout();
        gridLayout->setObjectName("gridLayout");
        label_4 = new QLabel(widget);
        label_4->setObjectName("label_4");

        gridLayout->addWidget(label_4, 4, 2, 1, 1);

        category = new QComboBox(widget);
        category->addItem(QString());
        category->addItem(QString());
        category->addItem(QString());
        category->addItem(QString());
        category->addItem(QString());
        category->setObjectName("category");

        gridLayout->addWidget(category, 1, 1, 1, 1);

        amount_7 = new QLineEdit(widget);
        amount_7->setObjectName("amount_7");

        gridLayout->addWidget(amount_7, 7, 3, 1, 1);

        label = new QLabel(widget);
        label->setObjectName("label");

        gridLayout->addWidget(label, 1, 2, 1, 1);

        amount_4 = new QLineEdit(widget);
        amount_4->setObjectName("amount_4");

        gridLayout->addWidget(amount_4, 4, 3, 1, 1);

        amount_6 = new QLineEdit(widget);
        amount_6->setObjectName("amount_6");

        gridLayout->addWidget(amount_6, 6, 3, 1, 1);

        label_10 = new QLabel(widget);
        label_10->setObjectName("label_10");

        gridLayout->addWidget(label_10, 0, 0, 1, 1);

        amount_2 = new QLineEdit(widget);
        amount_2->setObjectName("amount_2");

        gridLayout->addWidget(amount_2, 2, 3, 1, 1);

        label_6 = new QLabel(widget);
        label_6->setObjectName("label_6");

        gridLayout->addWidget(label_6, 5, 2, 1, 1);

        amount_8 = new QLineEdit(widget);
        amount_8->setObjectName("amount_8");

        gridLayout->addWidget(amount_8, 8, 3, 1, 1);

        amount_5 = new QLineEdit(widget);
        amount_5->setObjectName("amount_5");

        gridLayout->addWidget(amount_5, 5, 3, 1, 1);

        label_2 = new QLabel(widget);
        label_2->setObjectName("label_2");

        gridLayout->addWidget(label_2, 2, 2, 1, 1);

        label_3 = new QLabel(widget);
        label_3->setObjectName("label_3");

        gridLayout->addWidget(label_3, 3, 2, 1, 1);

        category_2 = new QComboBox(widget);
        category_2->addItem(QString());
        category_2->addItem(QString());
        category_2->addItem(QString());
        category_2->addItem(QString());
        category_2->addItem(QString());
        category_2->setObjectName("category_2");

        gridLayout->addWidget(category_2, 2, 1, 1, 1);

        category_6 = new QComboBox(widget);
        category_6->addItem(QString());
        category_6->addItem(QString());
        category_6->addItem(QString());
        category_6->addItem(QString());
        category_6->addItem(QString());
        category_6->setObjectName("category_6");

        gridLayout->addWidget(category_6, 6, 1, 1, 1);

        category_4 = new QComboBox(widget);
        category_4->addItem(QString());
        category_4->addItem(QString());
        category_4->addItem(QString());
        category_4->addItem(QString());
        category_4->addItem(QString());
        category_4->setObjectName("category_4");

        gridLayout->addWidget(category_4, 4, 1, 1, 1);

        category_7 = new QComboBox(widget);
        category_7->addItem(QString());
        category_7->addItem(QString());
        category_7->addItem(QString());
        category_7->addItem(QString());
        category_7->addItem(QString());
        category_7->setObjectName("category_7");

        gridLayout->addWidget(category_7, 7, 1, 1, 1);

        label_7 = new QLabel(widget);
        label_7->setObjectName("label_7");

        gridLayout->addWidget(label_7, 6, 2, 1, 1);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        juice_1 = new QCheckBox(widget);
        juice_1->setObjectName("juice_1");

        verticalLayout->addWidget(juice_1);

        Milk_2 = new QCheckBox(widget);
        Milk_2->setObjectName("Milk_2");

        verticalLayout->addWidget(Milk_2);

        bred_white_3 = new QCheckBox(widget);
        bred_white_3->setObjectName("bred_white_3");

        verticalLayout->addWidget(bred_white_3);

        bred_black_4 = new QCheckBox(widget);
        bred_black_4->setObjectName("bred_black_4");

        verticalLayout->addWidget(bred_black_4);

        eggs_5 = new QCheckBox(widget);
        eggs_5->setObjectName("eggs_5");

        verticalLayout->addWidget(eggs_5);

        meat_m_6 = new QCheckBox(widget);
        meat_m_6->setObjectName("meat_m_6");

        verticalLayout->addWidget(meat_m_6);

        chiken_g_7 = new QCheckBox(widget);
        chiken_g_7->setObjectName("chiken_g_7");

        verticalLayout->addWidget(chiken_g_7);

        chiken_n_8 = new QCheckBox(widget);
        chiken_n_8->setObjectName("chiken_n_8");

        verticalLayout->addWidget(chiken_n_8);


        gridLayout->addLayout(verticalLayout, 1, 0, 8, 1);

        label_8 = new QLabel(widget);
        label_8->setObjectName("label_8");

        gridLayout->addWidget(label_8, 7, 2, 1, 1);

        label_9 = new QLabel(widget);
        label_9->setObjectName("label_9");

        gridLayout->addWidget(label_9, 8, 2, 1, 1);

        label_12 = new QLabel(widget);
        label_12->setObjectName("label_12");

        gridLayout->addWidget(label_12, 0, 2, 1, 1);

        category_8 = new QComboBox(widget);
        category_8->addItem(QString());
        category_8->addItem(QString());
        category_8->addItem(QString());
        category_8->addItem(QString());
        category_8->addItem(QString());
        category_8->setObjectName("category_8");

        gridLayout->addWidget(category_8, 8, 1, 1, 1);

        amount = new QLineEdit(widget);
        amount->setObjectName("amount");

        gridLayout->addWidget(amount, 1, 3, 1, 1);

        amount_3 = new QLineEdit(widget);
        amount_3->setObjectName("amount_3");

        gridLayout->addWidget(amount_3, 3, 3, 1, 1);

        category_5 = new QComboBox(widget);
        category_5->addItem(QString());
        category_5->addItem(QString());
        category_5->addItem(QString());
        category_5->addItem(QString());
        category_5->addItem(QString());
        category_5->setObjectName("category_5");

        gridLayout->addWidget(category_5, 5, 1, 1, 1);

        category_3 = new QComboBox(widget);
        category_3->addItem(QString());
        category_3->addItem(QString());
        category_3->addItem(QString());
        category_3->addItem(QString());
        category_3->addItem(QString());
        category_3->setObjectName("category_3");

        gridLayout->addWidget(category_3, 3, 1, 1, 1);

        label_11 = new QLabel(widget);
        label_11->setObjectName("label_11");

        gridLayout->addWidget(label_11, 0, 1, 1, 1);

        label_13 = new QLabel(widget);
        label_13->setObjectName("label_13");

        gridLayout->addWidget(label_13, 0, 3, 1, 1);


        verticalLayout_5->addLayout(gridLayout);

        widget1 = new QWidget(groupBox);
        widget1->setObjectName("widget1");
        widget1->setGeometry(QRect(20, 400, 241, 132));
        verticalLayout_3 = new QVBoxLayout(widget1);
        verticalLayout_3->setObjectName("verticalLayout_3");
        verticalLayout_3->setContentsMargins(0, 0, 0, 0);
        result = new QLabel(widget1);
        result->setObjectName("result");

        verticalLayout_3->addWidget(result);

        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName("verticalLayout_2");
        summa_products = new QLabel(widget1);
        summa_products->setObjectName("summa_products");

        verticalLayout_2->addWidget(summa_products);

        discount = new QLabel(widget1);
        discount->setObjectName("discount");

        verticalLayout_2->addWidget(discount);

        total_amount = new QLabel(widget1);
        total_amount->setObjectName("total_amount");

        verticalLayout_2->addWidget(total_amount);

        total = new QLabel(widget1);
        total->setObjectName("total");

        verticalLayout_2->addWidget(total);


        verticalLayout_3->addLayout(verticalLayout_2);

        widget2 = new QWidget(groupBox);
        widget2->setObjectName("widget2");
        widget2->setGeometry(QRect(260, 400, 111, 71));
        verticalLayout_4 = new QVBoxLayout(widget2);
        verticalLayout_4->setObjectName("verticalLayout_4");
        verticalLayout_4->setContentsMargins(0, 0, 0, 0);
        label_5 = new QLabel(widget2);
        label_5->setObjectName("label_5");

        verticalLayout_4->addWidget(label_5);

        payment_card = new QRadioButton(widget2);
        payment_card->setObjectName("payment_card");

        verticalLayout_4->addWidget(payment_card);

        payment_nal = new QRadioButton(widget2);
        payment_nal->setObjectName("payment_nal");

        verticalLayout_4->addWidget(payment_nal);

        images = new QLabel(centralwidget);
        images->setObjectName("images");
        images->setGeometry(QRect(30, 10, 51, 41));
        Widgets->setCentralWidget(centralwidget);
        menubar = new QMenuBar(Widgets);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 725, 25));
        menu_4331 = new QMenu(menubar);
        menu_4331->setObjectName("menu_4331");
        Widgets->setMenuBar(menubar);
        statusbar = new QStatusBar(Widgets);
        statusbar->setObjectName("statusbar");
        Widgets->setStatusBar(statusbar);

        menubar->addAction(menu_4331->menuAction());

        retranslateUi(Widgets);

        QMetaObject::connectSlotsByName(Widgets);
    } // setupUi

    void retranslateUi(QMainWindow *Widgets)
    {
        Widgets->setWindowTitle(QCoreApplication::translate("Widgets", "MainWindow", nullptr));
        groupBox->setTitle(QCoreApplication::translate("Widgets", "\320\234\320\260\320\263\320\260\320\267\320\270\320\275 \320\277\321\200\320\276\320\264\321\203\320\272\321\202\320\276\320\262", nullptr));
        calculate->setText(QCoreApplication::translate("Widgets", "\320\240\320\260\321\201\321\201\321\207\320\270\321\202\320\260\321\202\321\214", nullptr));
        label_4->setText(QCoreApplication::translate("Widgets", "45 \321\200", nullptr));
        category->setItemText(0, QCoreApplication::translate("Widgets", "\320\241\320\276\320\272\320\270", nullptr));
        category->setItemText(1, QCoreApplication::translate("Widgets", "\320\234\321\217\321\201\320\276", nullptr));
        category->setItemText(2, QCoreApplication::translate("Widgets", "\320\222\320\276\320\264\320\260", nullptr));
        category->setItemText(3, QCoreApplication::translate("Widgets", "\320\221\320\260\320\272\320\260\320\273\320\265\321\217", nullptr));
        category->setItemText(4, QCoreApplication::translate("Widgets", "\320\234\320\276\320\273\320\276\321\207\320\275\320\260\321\217 \320\277\321\200\320\276\320\264\321\203\320\272\321\206\320\270\321\217", nullptr));

        amount_7->setText(QCoreApplication::translate("Widgets", "1", nullptr));
        label->setText(QCoreApplication::translate("Widgets", "150 \321\200", nullptr));
        amount_4->setText(QCoreApplication::translate("Widgets", "1", nullptr));
        amount_6->setText(QCoreApplication::translate("Widgets", "1", nullptr));
        label_10->setText(QCoreApplication::translate("Widgets", "\320\242\320\276\320\262\320\260\321\200\321\213", nullptr));
        amount_2->setText(QCoreApplication::translate("Widgets", "1", nullptr));
        label_6->setText(QCoreApplication::translate("Widgets", "120 \321\200", nullptr));
        amount_8->setText(QCoreApplication::translate("Widgets", "1", nullptr));
        amount_5->setText(QCoreApplication::translate("Widgets", "1", nullptr));
        label_2->setText(QCoreApplication::translate("Widgets", "80 \321\200", nullptr));
        label_3->setText(QCoreApplication::translate("Widgets", "40 \321\200", nullptr));
        category_2->setItemText(0, QCoreApplication::translate("Widgets", "\320\234\320\276\320\273\320\276\321\207\320\275\320\260\321\217 \320\277\321\200\320\276\320\264\321\203\320\272\321\206\320\270\321\217", nullptr));
        category_2->setItemText(1, QCoreApplication::translate("Widgets", "\320\234\321\217\321\201\320\276", nullptr));
        category_2->setItemText(2, QCoreApplication::translate("Widgets", "\320\241\320\276\320\272\320\270", nullptr));
        category_2->setItemText(3, QCoreApplication::translate("Widgets", "\320\222\320\276\320\264\320\260", nullptr));
        category_2->setItemText(4, QCoreApplication::translate("Widgets", "\320\221\320\260\320\272\320\260\320\273\320\265\321\217", nullptr));

        category_6->setItemText(0, QCoreApplication::translate("Widgets", "\320\234\321\217\321\201\320\276", nullptr));
        category_6->setItemText(1, QCoreApplication::translate("Widgets", "\320\241\320\276\320\272\320\270", nullptr));
        category_6->setItemText(2, QCoreApplication::translate("Widgets", "\320\222\320\276\320\264\320\260", nullptr));
        category_6->setItemText(3, QCoreApplication::translate("Widgets", "\320\221\320\260\320\272\320\260\320\273\320\265\321\217", nullptr));
        category_6->setItemText(4, QCoreApplication::translate("Widgets", "\320\234\320\276\320\273\320\276\321\207\320\275\320\260\321\217 \320\277\321\200\320\276\320\264\321\203\320\272\321\206\320\270\321\217", nullptr));

        category_4->setItemText(0, QCoreApplication::translate("Widgets", "\320\221\320\260\320\272\320\260\320\273\320\265\321\217", nullptr));
        category_4->setItemText(1, QCoreApplication::translate("Widgets", "\320\234\321\217\321\201\320\276", nullptr));
        category_4->setItemText(2, QCoreApplication::translate("Widgets", "\320\241\320\276\320\272\320\270", nullptr));
        category_4->setItemText(3, QCoreApplication::translate("Widgets", "\320\222\320\276\320\264\320\260", nullptr));
        category_4->setItemText(4, QCoreApplication::translate("Widgets", "\320\234\320\276\320\273\320\276\321\207\320\275\320\260\321\217 \320\277\321\200\320\276\320\264\321\203\320\272\321\206\320\270\321\217", nullptr));

        category_7->setItemText(0, QCoreApplication::translate("Widgets", "\320\234\321\217\321\201\320\276", nullptr));
        category_7->setItemText(1, QCoreApplication::translate("Widgets", "\320\241\320\276\320\272\320\270", nullptr));
        category_7->setItemText(2, QCoreApplication::translate("Widgets", "\320\222\320\276\320\264\320\260", nullptr));
        category_7->setItemText(3, QCoreApplication::translate("Widgets", "\320\221\320\260\320\272\320\260\320\273\320\265\321\217", nullptr));
        category_7->setItemText(4, QCoreApplication::translate("Widgets", "\320\234\320\276\320\273\320\276\321\207\320\275\320\260\321\217 \320\277\321\200\320\276\320\264\321\203\320\272\321\206\320\270\321\217", nullptr));

        label_7->setText(QCoreApplication::translate("Widgets", "350 \321\200", nullptr));
        juice_1->setText(QCoreApplication::translate("Widgets", "\320\241\320\276\320\272 \320\260\320\277\320\265\320\273\321\214\321\201\320\270\320\275\320\276\320\262\321\213\320\271", nullptr));
        Milk_2->setText(QCoreApplication::translate("Widgets", "\320\234\320\276\320\273\320\276\320\272\320\276 \321\201\321\202\320\265\321\200\320\270\320\260\320\273\320\270\320\267\320\276\320\262\320\260\320\275\320\275\320\276\320\265 1\320\273", nullptr));
        bred_white_3->setText(QCoreApplication::translate("Widgets", "\320\245\320\273\320\265\320\261 \320\261\320\265\320\273\321\213\320\271 300 \320\263\321\200", nullptr));
        bred_black_4->setText(QCoreApplication::translate("Widgets", "\320\245\320\273\320\265\320\261 \321\207\320\265\321\200\320\275\321\213\320\271 300 \320\263\321\200", nullptr));
        eggs_5->setText(QCoreApplication::translate("Widgets", "\320\257\320\271\321\206\320\260 \321\201\320\276\321\200\321\202\320\270\321\200\320\276\320\262\320\260\320\275\320\275\321\213\320\265", nullptr));
        meat_m_6->setText(QCoreApplication::translate("Widgets", "\320\234\321\200\320\260\320\274\320\276\321\200\320\275\320\260\321\217 \320\263\320\276\320\262\321\217\320\264\320\270\320\275\320\260 500 \320\263\321\200", nullptr));
        chiken_g_7->setText(QCoreApplication::translate("Widgets", "\320\232\321\203\321\200\320\270\320\275\320\275\320\260\321\217 \320\263\321\200\321\203\320\264\320\272\320\260 300 \320\263\321\200", nullptr));
        chiken_n_8->setText(QCoreApplication::translate("Widgets", "\320\232\321\203\321\200\320\270\320\275\320\275\321\213\320\265 \320\275\320\276\320\266\320\272\320\270 500 \320\263\321\200", nullptr));
        label_8->setText(QCoreApplication::translate("Widgets", "200 \321\200", nullptr));
        label_9->setText(QCoreApplication::translate("Widgets", "180 \321\200", nullptr));
        label_12->setText(QCoreApplication::translate("Widgets", "\320\246\320\265\320\275\320\260", nullptr));
        category_8->setItemText(0, QCoreApplication::translate("Widgets", "\320\234\321\217\321\201\320\276", nullptr));
        category_8->setItemText(1, QCoreApplication::translate("Widgets", "\320\241\320\276\320\272\320\270", nullptr));
        category_8->setItemText(2, QCoreApplication::translate("Widgets", "\320\222\320\276\320\264\320\260", nullptr));
        category_8->setItemText(3, QCoreApplication::translate("Widgets", "\320\221\320\260\320\272\320\260\320\273\320\265\321\217", nullptr));
        category_8->setItemText(4, QCoreApplication::translate("Widgets", "\320\234\320\276\320\273\320\276\321\207\320\275\320\260\321\217 \320\277\321\200\320\276\320\264\321\203\320\272\321\206\320\270\321\217", nullptr));

        amount->setText(QCoreApplication::translate("Widgets", "1", nullptr));
        amount_3->setText(QCoreApplication::translate("Widgets", "1", nullptr));
        category_5->setItemText(0, QCoreApplication::translate("Widgets", "\320\221\320\260\320\272\320\260\320\273\320\265\321\217", nullptr));
        category_5->setItemText(1, QCoreApplication::translate("Widgets", "\320\234\321\217\321\201\320\276", nullptr));
        category_5->setItemText(2, QCoreApplication::translate("Widgets", "\320\241\320\276\320\272\320\270", nullptr));
        category_5->setItemText(3, QCoreApplication::translate("Widgets", "\320\222\320\276\320\264\320\260", nullptr));
        category_5->setItemText(4, QCoreApplication::translate("Widgets", "\320\234\320\276\320\273\320\276\321\207\320\275\320\260\321\217 \320\277\321\200\320\276\320\264\321\203\320\272\321\206\320\270\321\217", nullptr));

        category_3->setItemText(0, QCoreApplication::translate("Widgets", "\320\221\320\260\320\272\320\260\320\273\320\265\321\217", nullptr));
        category_3->setItemText(1, QCoreApplication::translate("Widgets", "\320\234\321\217\321\201\320\276", nullptr));
        category_3->setItemText(2, QCoreApplication::translate("Widgets", "\320\241\320\276\320\272\320\270", nullptr));
        category_3->setItemText(3, QCoreApplication::translate("Widgets", "\320\222\320\276\320\264\320\260", nullptr));
        category_3->setItemText(4, QCoreApplication::translate("Widgets", "\320\234\320\276\320\273\320\276\321\207\320\275\320\260\321\217 \320\277\321\200\320\276\320\264\321\203\320\272\321\206\320\270\321\217", nullptr));

        label_11->setText(QCoreApplication::translate("Widgets", "\320\232\320\260\321\202\320\265\320\263\320\276\321\200\320\270\321\217", nullptr));
        label_13->setText(QCoreApplication::translate("Widgets", "\320\232\320\276\320\273\320\270\321\207\320\265\321\201\321\202\320\262\320\276", nullptr));
        result->setText(QCoreApplication::translate("Widgets", "\320\240\320\265\320\267\321\203\320\273\321\214\321\202\320\260\321\202:", nullptr));
        summa_products->setText(QCoreApplication::translate("Widgets", "\320\241\321\203\320\274\320\274\320\260 \320\277\321\200\320\276\320\264\321\203\320\272\321\202\320\276\320\262:", nullptr));
        discount->setText(QCoreApplication::translate("Widgets", "\320\241\320\272\320\270\320\264\320\272\320\260:", nullptr));
        total_amount->setText(QCoreApplication::translate("Widgets", "\320\232\320\276\320\273\320\270\321\207\320\265\321\201\321\202\320\262\320\276 \321\202\320\276\320\262\320\260\321\200\320\276\320\262:", nullptr));
        total->setText(QCoreApplication::translate("Widgets", "\320\230\321\202\320\276\320\263\320\276", nullptr));
        label_5->setText(QCoreApplication::translate("Widgets", "\320\236\320\277\320\273\320\260\321\202\320\260:", nullptr));
        payment_card->setText(QCoreApplication::translate("Widgets", "\320\232\320\260\321\200\321\202\320\276\320\271", nullptr));
        payment_nal->setText(QCoreApplication::translate("Widgets", "\320\235\320\260\320\273\320\270\321\207\320\275\321\213\320\265", nullptr));
        images->setText(QCoreApplication::translate("Widgets", "\320\232\320\260\321\200\321\202\320\270\320\275\320\272\320\260", nullptr));
        menu_4331->setTitle(QCoreApplication::translate("Widgets", "\320\221\321\213\320\272\320\276\320\262\321\201\320\272\320\270\320\271 \320\220.\320\222. 4331\320\267", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Widgets: public Ui_Widgets {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
