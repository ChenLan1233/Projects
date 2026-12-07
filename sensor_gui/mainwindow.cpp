#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QHeaderView>
#include <QMessageBox>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QTableWidgetItem>
#include <QVariant>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->sensorTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch);

    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(
        "/home/chenlan/projects/sensor_system/sensor_gui/sensors.db");

    if (!db.open()) {
        QMessageBox::critical(this, "数据库打开失败", db.lastError().text());
        return;
    }

    loadRecords(db);
}

void MainWindow::loadRecords(const QSqlDatabase &db)
{
    QSqlQuery query(db);

    if (!query.exec(
            "SELECT sensor_id, temperature, humidity, pressure, collected_at, "
            "CASE alarm_flag WHEN 0 THEN '正常' WHEN 1 THEN '报警' ELSE '未知' END "
            "FROM sensor_records ORDER BY record_id")) {
        QMessageBox::critical(this, "查询失败", query.lastError().text());
        return;
    }

    auto *table = ui->sensorTable;
    table->setRowCount(0);

    while (query.next()) {
        const int row = table->rowCount();
        table->insertRow(row);

        for (int column = 0; column < table->columnCount(); ++column) {
            table->setItem(row, column,
                           new QTableWidgetItem(query.value(column).toString()));
        }
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}