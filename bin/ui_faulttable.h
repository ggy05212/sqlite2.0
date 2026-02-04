/********************************************************************************
** Form generated from reading UI file 'faulttable.ui'
**
** Created by: Qt User Interface Compiler version 5.12.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FAULTTABLE_H
#define UI_FAULTTABLE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_FaultTable
{
public:
    QGridLayout *gridLayout_8;
    QTabWidget *tabWidget;
    QWidget *tab_2;
    QGridLayout *gridLayout_7;
    QGroupBox *groupBox_5;
    QHBoxLayout *horizontalLayout_14;
    QGridLayout *gridLayout_6;
    QHBoxLayout *horizontalLayout_15;
    QLabel *label_11;
    QComboBox *cboVehicle_2;
    QHBoxLayout *horizontalLayout_16;
    QLabel *label_12;
    QComboBox *cboEquipment_2;
    QHBoxLayout *horizontalLayout_17;
    QLabel *label_13;
    QLineEdit *lineEdit_2;
    QTableWidget *tableWidget_2;
    QWidget *tab;
    QGridLayout *gridLayout_5;
    QGroupBox *groupBox_3;
    QGridLayout *gridLayout_4;
    QHBoxLayout *horizontalLayout_13;
    QHBoxLayout *horizontalLayout_9;
    QLabel *label_7;
    QLineEdit *lePartName;
    QHBoxLayout *horizontalLayout_10;
    QLabel *label_8;
    QLineEdit *leFaultReason;
    QHBoxLayout *horizontalLayout_11;
    QLabel *label_9;
    QLineEdit *leRepairSuggest;
    QHBoxLayout *horizontalLayout_12;
    QLabel *label_10;
    QLineEdit *leProbability;
    QPushButton *pushButton;
    QTableWidget *tableWidget;
    QGroupBox *groupBox;
    QHBoxLayout *horizontalLayout_4;
    QGridLayout *gridLayout_2;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QComboBox *cboVehicle;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_2;
    QComboBox *cboEquipment;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_3;
    QLineEdit *lineEdit;
    QGroupBox *groupBox_2;
    QGridLayout *gridLayout_3;
    QHBoxLayout *horizontalLayout_8;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label_4;
    QLineEdit *leVehicleName;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_5;
    QLineEdit *leEquipmentName;
    QHBoxLayout *horizontalLayout_7;
    QLabel *label_6;
    QLineEdit *leFaultPhenomenon;
    QPushButton *commitbutton;

    void setupUi(QWidget *FaultTable)
    {
        if (FaultTable->objectName().isEmpty())
            FaultTable->setObjectName(QString::fromUtf8("FaultTable"));
        FaultTable->resize(967, 625);
        gridLayout_8 = new QGridLayout(FaultTable);
        gridLayout_8->setObjectName(QString::fromUtf8("gridLayout_8"));
        tabWidget = new QTabWidget(FaultTable);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tab_2 = new QWidget();
        tab_2->setObjectName(QString::fromUtf8("tab_2"));
        gridLayout_7 = new QGridLayout(tab_2);
        gridLayout_7->setObjectName(QString::fromUtf8("gridLayout_7"));
        groupBox_5 = new QGroupBox(tab_2);
        groupBox_5->setObjectName(QString::fromUtf8("groupBox_5"));
        horizontalLayout_14 = new QHBoxLayout(groupBox_5);
        horizontalLayout_14->setObjectName(QString::fromUtf8("horizontalLayout_14"));
        gridLayout_6 = new QGridLayout();
        gridLayout_6->setObjectName(QString::fromUtf8("gridLayout_6"));
        horizontalLayout_15 = new QHBoxLayout();
        horizontalLayout_15->setObjectName(QString::fromUtf8("horizontalLayout_15"));
        label_11 = new QLabel(groupBox_5);
        label_11->setObjectName(QString::fromUtf8("label_11"));

        horizontalLayout_15->addWidget(label_11);

        cboVehicle_2 = new QComboBox(groupBox_5);
        cboVehicle_2->setObjectName(QString::fromUtf8("cboVehicle_2"));

        horizontalLayout_15->addWidget(cboVehicle_2);


        gridLayout_6->addLayout(horizontalLayout_15, 0, 0, 1, 1);

        horizontalLayout_16 = new QHBoxLayout();
        horizontalLayout_16->setObjectName(QString::fromUtf8("horizontalLayout_16"));
        label_12 = new QLabel(groupBox_5);
        label_12->setObjectName(QString::fromUtf8("label_12"));

        horizontalLayout_16->addWidget(label_12);

        cboEquipment_2 = new QComboBox(groupBox_5);
        cboEquipment_2->setObjectName(QString::fromUtf8("cboEquipment_2"));

        horizontalLayout_16->addWidget(cboEquipment_2);


        gridLayout_6->addLayout(horizontalLayout_16, 0, 1, 1, 1);

        horizontalLayout_17 = new QHBoxLayout();
        horizontalLayout_17->setObjectName(QString::fromUtf8("horizontalLayout_17"));
        label_13 = new QLabel(groupBox_5);
        label_13->setObjectName(QString::fromUtf8("label_13"));

        horizontalLayout_17->addWidget(label_13);

        lineEdit_2 = new QLineEdit(groupBox_5);
        lineEdit_2->setObjectName(QString::fromUtf8("lineEdit_2"));

        horizontalLayout_17->addWidget(lineEdit_2);


        gridLayout_6->addLayout(horizontalLayout_17, 0, 2, 1, 1);


        horizontalLayout_14->addLayout(gridLayout_6);


        gridLayout_7->addWidget(groupBox_5, 0, 0, 1, 1);

        tableWidget_2 = new QTableWidget(tab_2);
        tableWidget_2->setObjectName(QString::fromUtf8("tableWidget_2"));

        gridLayout_7->addWidget(tableWidget_2, 1, 0, 1, 1);

        tabWidget->addTab(tab_2, QString());
        tab = new QWidget();
        tab->setObjectName(QString::fromUtf8("tab"));
        gridLayout_5 = new QGridLayout(tab);
        gridLayout_5->setObjectName(QString::fromUtf8("gridLayout_5"));
        groupBox_3 = new QGroupBox(tab);
        groupBox_3->setObjectName(QString::fromUtf8("groupBox_3"));
        gridLayout_4 = new QGridLayout(groupBox_3);
        gridLayout_4->setObjectName(QString::fromUtf8("gridLayout_4"));
        horizontalLayout_13 = new QHBoxLayout();
        horizontalLayout_13->setObjectName(QString::fromUtf8("horizontalLayout_13"));
        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setObjectName(QString::fromUtf8("horizontalLayout_9"));
        label_7 = new QLabel(groupBox_3);
        label_7->setObjectName(QString::fromUtf8("label_7"));

        horizontalLayout_9->addWidget(label_7);

        lePartName = new QLineEdit(groupBox_3);
        lePartName->setObjectName(QString::fromUtf8("lePartName"));

        horizontalLayout_9->addWidget(lePartName);


        horizontalLayout_13->addLayout(horizontalLayout_9);

        horizontalLayout_10 = new QHBoxLayout();
        horizontalLayout_10->setObjectName(QString::fromUtf8("horizontalLayout_10"));
        label_8 = new QLabel(groupBox_3);
        label_8->setObjectName(QString::fromUtf8("label_8"));

        horizontalLayout_10->addWidget(label_8);

        leFaultReason = new QLineEdit(groupBox_3);
        leFaultReason->setObjectName(QString::fromUtf8("leFaultReason"));

        horizontalLayout_10->addWidget(leFaultReason);


        horizontalLayout_13->addLayout(horizontalLayout_10);

        horizontalLayout_11 = new QHBoxLayout();
        horizontalLayout_11->setObjectName(QString::fromUtf8("horizontalLayout_11"));
        label_9 = new QLabel(groupBox_3);
        label_9->setObjectName(QString::fromUtf8("label_9"));

        horizontalLayout_11->addWidget(label_9);

        leRepairSuggest = new QLineEdit(groupBox_3);
        leRepairSuggest->setObjectName(QString::fromUtf8("leRepairSuggest"));

        horizontalLayout_11->addWidget(leRepairSuggest);


        horizontalLayout_13->addLayout(horizontalLayout_11);

        horizontalLayout_12 = new QHBoxLayout();
        horizontalLayout_12->setObjectName(QString::fromUtf8("horizontalLayout_12"));
        label_10 = new QLabel(groupBox_3);
        label_10->setObjectName(QString::fromUtf8("label_10"));

        horizontalLayout_12->addWidget(label_10);

        leProbability = new QLineEdit(groupBox_3);
        leProbability->setObjectName(QString::fromUtf8("leProbability"));

        horizontalLayout_12->addWidget(leProbability);


        horizontalLayout_13->addLayout(horizontalLayout_12);

        pushButton = new QPushButton(groupBox_3);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));

        horizontalLayout_13->addWidget(pushButton);


        gridLayout_4->addLayout(horizontalLayout_13, 0, 0, 1, 1);


        gridLayout_5->addWidget(groupBox_3, 2, 0, 1, 1);

        tableWidget = new QTableWidget(tab);
        tableWidget->setObjectName(QString::fromUtf8("tableWidget"));

        gridLayout_5->addWidget(tableWidget, 3, 0, 1, 1);

        groupBox = new QGroupBox(tab);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        horizontalLayout_4 = new QHBoxLayout(groupBox);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        gridLayout_2 = new QGridLayout();
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label = new QLabel(groupBox);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout->addWidget(label);

        cboVehicle = new QComboBox(groupBox);
        cboVehicle->setObjectName(QString::fromUtf8("cboVehicle"));

        horizontalLayout->addWidget(cboVehicle);


        gridLayout_2->addLayout(horizontalLayout, 0, 0, 1, 1);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        label_2 = new QLabel(groupBox);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        horizontalLayout_2->addWidget(label_2);

        cboEquipment = new QComboBox(groupBox);
        cboEquipment->setObjectName(QString::fromUtf8("cboEquipment"));

        horizontalLayout_2->addWidget(cboEquipment);


        gridLayout_2->addLayout(horizontalLayout_2, 0, 1, 1, 1);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label_3 = new QLabel(groupBox);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        horizontalLayout_3->addWidget(label_3);

        lineEdit = new QLineEdit(groupBox);
        lineEdit->setObjectName(QString::fromUtf8("lineEdit"));

        horizontalLayout_3->addWidget(lineEdit);


        gridLayout_2->addLayout(horizontalLayout_3, 0, 2, 1, 1);


        horizontalLayout_4->addLayout(gridLayout_2);


        gridLayout_5->addWidget(groupBox, 0, 0, 1, 1);

        groupBox_2 = new QGroupBox(tab);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        gridLayout_3 = new QGridLayout(groupBox_2);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setObjectName(QString::fromUtf8("horizontalLayout_8"));
        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        label_4 = new QLabel(groupBox_2);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        horizontalLayout_6->addWidget(label_4);

        leVehicleName = new QLineEdit(groupBox_2);
        leVehicleName->setObjectName(QString::fromUtf8("leVehicleName"));

        horizontalLayout_6->addWidget(leVehicleName);


        horizontalLayout_8->addLayout(horizontalLayout_6);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        label_5 = new QLabel(groupBox_2);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        horizontalLayout_5->addWidget(label_5);

        leEquipmentName = new QLineEdit(groupBox_2);
        leEquipmentName->setObjectName(QString::fromUtf8("leEquipmentName"));

        horizontalLayout_5->addWidget(leEquipmentName);


        horizontalLayout_8->addLayout(horizontalLayout_5);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        label_6 = new QLabel(groupBox_2);
        label_6->setObjectName(QString::fromUtf8("label_6"));

        horizontalLayout_7->addWidget(label_6);

        leFaultPhenomenon = new QLineEdit(groupBox_2);
        leFaultPhenomenon->setObjectName(QString::fromUtf8("leFaultPhenomenon"));

        horizontalLayout_7->addWidget(leFaultPhenomenon);


        horizontalLayout_8->addLayout(horizontalLayout_7);


        gridLayout_3->addLayout(horizontalLayout_8, 0, 0, 1, 1);

        commitbutton = new QPushButton(groupBox_2);
        commitbutton->setObjectName(QString::fromUtf8("commitbutton"));

        gridLayout_3->addWidget(commitbutton, 0, 1, 1, 1);


        gridLayout_5->addWidget(groupBox_2, 1, 0, 1, 1);

        tabWidget->addTab(tab, QString());

        gridLayout_8->addWidget(tabWidget, 0, 0, 1, 1);


        retranslateUi(FaultTable);

        tabWidget->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(FaultTable);
    } // setupUi

    void retranslateUi(QWidget *FaultTable)
    {
        FaultTable->setWindowTitle(QApplication::translate("FaultTable", "Form", nullptr));
        groupBox_5->setTitle(QApplication::translate("FaultTable", "\346\225\205\351\232\234\347\255\233\351\200\211", nullptr));
        label_11->setText(QApplication::translate("FaultTable", "\350\275\246\345\236\213\357\274\232", nullptr));
        label_12->setText(QApplication::translate("FaultTable", "\346\225\205\351\232\234\351\203\250\344\273\266\357\274\232", nullptr));
        label_13->setText(QApplication::translate("FaultTable", "\350\276\223\345\205\245\346\241\206\357\274\232", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_2), QApplication::translate("FaultTable", "Tab 2", nullptr));
        groupBox_3->setTitle(QApplication::translate("FaultTable", "\346\226\260\345\242\236\346\225\205\351\232\234\357\274\232", nullptr));
        label_7->setText(QApplication::translate("FaultTable", "\351\203\250\344\273\266\345\220\215\347\247\260\357\274\232", nullptr));
        label_8->setText(QApplication::translate("FaultTable", "\346\225\205\351\232\234\345\216\237\345\233\240\357\274\232", nullptr));
        label_9->setText(QApplication::translate("FaultTable", "\347\273\264\344\277\256\345\273\272\350\256\256\357\274\232", nullptr));
        label_10->setText(QApplication::translate("FaultTable", "\346\225\205\351\232\234\346\246\202\347\216\207\357\274\232", nullptr));
        pushButton->setText(QApplication::translate("FaultTable", "\344\277\235\345\255\230", nullptr));
        groupBox->setTitle(QApplication::translate("FaultTable", "\346\225\205\351\232\234\347\255\233\351\200\211", nullptr));
        label->setText(QApplication::translate("FaultTable", "\350\275\246\345\236\213\357\274\232", nullptr));
        label_2->setText(QApplication::translate("FaultTable", "\346\225\205\351\232\234\351\203\250\344\273\266\357\274\232", nullptr));
        label_3->setText(QApplication::translate("FaultTable", "\350\276\223\345\205\245\346\241\206\357\274\232", nullptr));
        groupBox_2->setTitle(QApplication::translate("FaultTable", "\345\242\236\345\212\240\350\275\246\345\236\213\344\270\216\350\256\276\345\244\207", nullptr));
        label_4->setText(QApplication::translate("FaultTable", "\350\275\246\345\236\213\357\274\232", nullptr));
        label_5->setText(QApplication::translate("FaultTable", "\346\225\205\351\232\234\350\256\276\345\244\207\357\274\232", nullptr));
        label_6->setText(QApplication::translate("FaultTable", "\346\225\205\351\232\234\347\216\260\350\261\241\357\274\232", nullptr));
        commitbutton->setText(QApplication::translate("FaultTable", "\347\241\256\350\256\244", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab), QApplication::translate("FaultTable", "Tab 1", nullptr));
    } // retranslateUi

};

namespace Ui {
    class FaultTable: public Ui_FaultTable {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FAULTTABLE_H
