#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pushButton_clicked();
    void on_simulationButton_clicked(); 
    void on_deleteRecordButton_clicked();

private:
    void loadRecords(const QSqlDatabase &db);
    void updateAverages();
    void collectSimulatedRecord();
    QTimer *simulationTimer = nullptr;
    Ui::MainWindow *ui;
};

#endif