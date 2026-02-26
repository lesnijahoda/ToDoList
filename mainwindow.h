#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <qlistwidget.h>
#include <QTimer>
#include <QDateTime>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_addButton_clicked();
    void on_deleteButton_clicked();
    void saveTasks();
    void loadTasks();
    void on_seznam_itemDoubleClicked(QListWidgetItem *item);
    void checkTime();


private:
    Ui::MainWindow *ui;
    QTimer *timer;
    QDateTime studyTime;
};
#endif // MAINWINDOW_H
