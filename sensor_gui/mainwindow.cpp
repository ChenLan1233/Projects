#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QHeaderView>
#include <QLineEdit>
#include <QMessageBox>
#include <QSqlError>
#include <QSqlQuery>
#include <QStatusBar>
#include <QString>
#include <QTableWidgetItem>
#include <QVariant>
#include <cmath>
#include <QSpinBox>
#include <QStatusBar>
#include <utility>

extern "C" {
#include "simulation.h"
#include "analysis.h"
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    connect(ui->sensorIdEdit, &QLineEdit::textChanged,
        this, &MainWindow::updateAverages);

    simulationTimer = new QTimer(this);
    simulationTimer->setInterval(2000);

    connect(simulationTimer, &QTimer::timeout,
        this, &MainWindow::collectSimulatedRecord);    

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

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
    loadRecords(QSqlDatabase::database());
}

void MainWindow::loadRecords(const QSqlDatabase &db)
{
    const QString input = ui->sensorIdEdit->text().trimmed();
    const bool showAll = input.isEmpty();

    bool validId = false;
    const qlonglong sensorId = input.toLongLong(&validId);
    updateAverages();
    if (!showAll && !validId) {
        QMessageBox::warning(this, "编号错误", "请输入整数传感器编号。");
        return;
    }

    // 顺序与 Qt Designer 里设置的选项一致。
    const QString columns[] = {"temperature", "humidity", "pressure"};
    const int measurement = ui->measurementComboBox->currentIndex();

    const QString minText = ui->minValueEdit->text().trimmed().toLower();
    const QString maxText = ui->maxValueEdit->text().trimmed().toLower();

    const bool hasMin = !minText.isEmpty() && minText != QStringLiteral("all");
    const bool hasMax = !maxText.isEmpty() && maxText != QStringLiteral("all");

    bool minOk = false;
    bool maxOk = false;
    float minValue = minText.toFloat(&minOk);
    float maxValue = maxText.toFloat(&maxOk);

    if ((hasMin && !minOk) || (hasMax && !maxOk)) {
        QMessageBox::warning(this, "范围错误", "请输入数字或 all。");
        return;
    }
    const bool descending = hasMin && hasMax && minValue > maxValue;
    if (descending) {
        std::swap(minValue, maxValue);
    }

    const GetValueFunc getters[] = {getTemperature, getHumidity, getPressure};
    const bool useRange = (hasMin || hasMax) && measurement >= 0 && measurement < 3;

    const int mode = ui->statisticComboBox->currentIndex();

    QString sql = QStringLiteral(
        "WITH matched AS ("
        "    SELECT * FROM sensor_records "
        "    WHERE (:show_all = 1 OR sensor_id = :sensor_id)"
        ") "
        "SELECT sensor_id, temperature, humidity, pressure, collected_at, "
        "       CASE alarm_flag WHEN 0 THEN '正常' WHEN 1 THEN '报警' "
        "            ELSE '未知' END "
        "FROM matched");
        if (measurement == 3) {
            sql += QStringLiteral(" WHERE alarm_flag = 1");
        } else if (mode == 1 || mode == 2) {
            if (measurement < 0 || measurement >= 3) {
                QMessageBox::warning(this, "缺少选项", "请选择测量项目。");
                return;
        }

        const QString &column = columns[measurement];
        const QString function = mode == 1 ? QStringLiteral("MAX")
                                           : QStringLiteral("MIN");

        sql += QStringLiteral(" WHERE %1 = (SELECT %2(%1) FROM matched)")
                   .arg(column, function);
    }
    if (hasMin && hasMax && useRange) {
        const QString direction = descending ? QStringLiteral("DESC")
                                            : QStringLiteral("ASC");
        sql += QStringLiteral(" ORDER BY %1 %2, record_id")
                .arg(columns[measurement], direction);
    } else {
        sql += QStringLiteral(" ORDER BY record_id");
    }

    QSqlQuery query(db);
    if (!query.prepare(sql)) {
        QMessageBox::critical(this, "查询准备失败", query.lastError().text());
        return;
    }

    query.bindValue(":show_all", showAll ? 1 : 0);
    query.bindValue(":sensor_id", sensorId);
    if (!query.exec()) {
        QMessageBox::critical(this, "查询失败", query.lastError().text());
        return;
    }

    auto *table = ui->sensorTable;
    table->setRowCount(0);

    while (query.next()) {
        const int row = table->rowCount();

    if (useRange) {
        if (query.value(measurement + 1).isNull()) {
            continue;
        }

        SensorData record{};
        record.temperature = query.value(1).toFloat();
        record.humidity = query.value(2).toFloat();
        record.pressure = static_cast<float>(query.value(3).toDouble() / 10.0);

        SensorData matched{};
        const GetValueFunc getValue = getters[measurement];

        if (hasMin && filterData(&record, 1, getValue, minValue, 1, &matched) == 0) {
            continue;
        }
        if (hasMax && filterData(&record, 1, getValue, maxValue, 0, &matched) == 0) {
            continue;
        }
    }
        table->insertRow(row);

        for (int column = 0; column < 6; ++column) {
            const auto value = query.value(column);
            QString text = value.toString();
            if (column >= 1 && column <= 3 && !value.isNull()) {
                double displayValue = value.toDouble();
                if (column == 3) {
                    displayValue /= 10.0;
                }
            text = QString::number(displayValue, 'f', 2);
            }
            table->setItem(row, column, new QTableWidgetItem(text));
        }
    }

    statusBar()->showMessage(
        QStringLiteral("查询结果：%1 条").arg(table->rowCount()));
}

void MainWindow::updateAverages()
{
    const QString input = ui->sensorIdEdit->text().trimmed();
    if (input.isEmpty()) {
        ui->averagesLabel->setText("输入传感器编号后显示平均值");
        return;
    }

    bool ok = false;
    const int sensorId = input.toInt(&ok);
    if (!ok || sensorId <= 0) {
        ui->averagesLabel->setText("请输入正整数传感器编号");
        return;
    }

    QSqlQuery query(QSqlDatabase::database());
    if (!query.prepare(
            "SELECT AVG(temperature), AVG(humidity), AVG(pressure) / 10.0 "
            "FROM sensor_records WHERE sensor_id = :sensor_id")) {
        ui->averagesLabel->setText("平均值查询准备失败");
        return;
    }

    query.bindValue(":sensor_id", sensorId);
    if (!query.exec() || !query.next()) {
        ui->averagesLabel->setText("平均值查询失败");
        return;
    }

    const auto formatAverage = [](const QVariant &value, const QString &unit) {
        return value.isNull()
            ? QStringLiteral("暂无数据")
            : QString::number(value.toDouble(), 'f', 2) + unit;
    };

    ui->averagesLabel->setText(
        QStringLiteral("平均温度：%1　平均湿度：%2　平均气压：%3")
            .arg(formatAverage(query.value(0), QStringLiteral(" °C")),
                 formatAverage(query.value(1), QStringLiteral("%")),
                 formatAverage(query.value(2), QStringLiteral(" kPa"))));
}

void MainWindow::on_simulationButton_clicked()
{
    const int count = ui->recordCountSpinBox->value();

    const auto roundToTwo = [](double value) {
        return std::round(value * 100.0) / 100.0;
    };

    const QString input = ui->sensorIdEdit->text().trimmed();

    bool ok = false;
    const int sensorId = input.toInt(&ok);
    if (!ok || sensorId <= 0) {
        QMessageBox::warning(this, "编号错误", "请输入正整数传感器编号。");
        return;
    }

    if (count <= 0) {
        QMessageBox::warning(this, "条数错误", "请至少生成一条记录。");
        return;
    }

    SensorList list;
    initList(&list);

    const int added = generateAndAddSensorDataForId(&list, count, sensorId);
    if (added != count) {
        freeList(&list);
        QMessageBox::critical(this, "生成失败", "未能生成指定条数。");
        return;
    }

    SensorData *records = nullptr;
    const int recordCount = listToArray(&list, &records);
    freeList(&list);

    std::unique_ptr<SensorData, decltype(&freeArray)> batch(records, &freeArray);
    if (recordCount != count) {
        QMessageBox::critical(this, "生成失败", "无法把链表拷贝到数组。");
        return;
    }

    const float avgTemperature = getAverageValue(batch.get(), recordCount, getTemperature);
    const float avgHumidity = getAverageValue(batch.get(), recordCount, getHumidity);
    const float avgPressure = getAverageValue(batch.get(), recordCount, getPressure);

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.transaction()) {
        QMessageBox::critical(this, "无法开始写入", db.lastError().text());
        return;
    }

    QSqlQuery query(db);
    if (!query.prepare(
            "INSERT INTO sensor_records "
            "(sensor_id, temperature, humidity, pressure, collected_at, alarm_flag) "
            "VALUES (?, ?, ?, ?, ?, ?)")) {
        const QString error = query.lastError().text();
        db.rollback();
        QMessageBox::critical(this, "无法准备写入", error);
        return;
    }

    for (int i = 0; i < recordCount; i++) {
        const SensorData &data = batch.get()[i];

        query.bindValue(0, data.id);
        query.bindValue(1, roundToTwo(data.temperature));
        query.bindValue(2, roundToTwo(data.humidity));
        query.bindValue(3, roundToTwo(data.pressure * 10.0));
        query.bindValue(4, QString::fromLatin1(data.time));
        query.bindValue(5, data.alarmFlag);

        if (!query.exec()) {
            const QString error = query.lastError().text();
            query.finish();
            db.rollback();
            QMessageBox::critical(this, "保存模拟记录失败", error);
            return;
        }
    }

    query.finish();
    if (!db.commit()) {
        const QString error = db.lastError().text();
        db.rollback();
        QMessageBox::critical(this, "保存模拟记录失败", error);
        return;
    }

    loadRecords(db);
    
    statusBar()->showMessage(
    QStringLiteral("本批生成 %1 条 | 平均温度 %2 °C | 平均湿度 %3% | 平均气压 %4 kPa")
        .arg(recordCount)
        .arg(avgTemperature, 0, 'f', 2)
        .arg(avgHumidity, 0, 'f', 2)
        .arg(avgPressure, 0, 'f', 2));
}

void MainWindow::collectSimulatedRecord()
{
    SensorData data{};
    generateSensorData(&data, 1);

    const QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery query(db);

    if (query.prepare(
            "INSERT INTO sensor_records "
            "(sensor_id, temperature, humidity, pressure, collected_at, alarm_flag) "
            "VALUES (?, ?, ?, ?, ?, ?)")) {
        query.addBindValue(data.id);
        query.addBindValue(data.temperature);
        query.addBindValue(data.humidity);
        query.addBindValue(data.pressure * 10.0);
        query.addBindValue(QString::fromLatin1(data.time));
        query.addBindValue(data.alarmFlag);

        if (query.exec()) {
            loadRecords(db);
            return;
        }
    }

    simulationTimer->stop();
    ui->simulationButton->setText("开始模拟采集");
    QMessageBox::critical(this, "保存模拟记录失败", query.lastError().text());
}

void MainWindow::on_deleteRecordButton_clicked()
{
    const QString input = ui->sensorIdEdit->text().trimmed();

    bool ok = false;
    const qlonglong sensorId = input.toLongLong(&ok);
    if (!ok) {
        QMessageBox::warning(this, "输入错误", "请输入要删除的传感器编号。");
        return;
    }

    const auto answer = QMessageBox::question(
        this,
        "确认批量删除",
        QStringLiteral("确定删除传感器 %1 的全部记录吗？").arg(sensorId),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No);

    if (answer != QMessageBox::Yes) {
        return;
    }

    const QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery query(db);

    if (!query.prepare("DELETE FROM sensor_records WHERE sensor_id = :sensor_id")) {
        QMessageBox::critical(this, "删除失败", query.lastError().text());
        return;
    }

    query.bindValue(":sensor_id", sensorId);
    if (!query.exec()) {
        QMessageBox::critical(this, "删除失败", query.lastError().text());
        return;
    }

    const auto deletedCount = query.numRowsAffected();
    query.finish();

    loadRecords(db);
    statusBar()->showMessage(
        QStringLiteral("已删除传感器 %1 的 %2 条记录")
            .arg(sensorId)
            .arg(deletedCount));
}