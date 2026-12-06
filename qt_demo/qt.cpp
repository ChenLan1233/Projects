#include <QApplication>
#include <QLabel>
#include <QString>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

#include "sensor.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    SensorData data{};
    data.temperature = 35.0f;

    QWidget window;
    window.setWindowTitle(QStringLiteral("传感器监测"));
    window.resize(420, 180);

    QLabel label;
    label.setText(QStringLiteral("温度：%1 °C").arg(data.temperature, 0, 'f', 1));
    label.setAlignment(Qt::AlignCenter);

    QPushButton button(QStringLiteral("刷新温度"));

    QVBoxLayout layout(&window);
    layout.addWidget(&label);
    layout.addWidget(&button);

    window.show();
    return app.exec();
}