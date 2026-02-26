#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFile>
#include <QTextStream>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    loadTasks();   // ← načtení při startu
    studyTime = QDateTime::currentDateTime().addSecs(5);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout,this,&MainWindow::checkTime);
    timer->start(1000); //kazdou secundu
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::saveTasks()
{
    QFile file("tasks.txt");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return;

    QTextStream out(&file);

    for (int i = 0; i < ui->seznam->count(); ++i) {
        out << ui->seznam->item(i)->text() << "\n";
    }
}

void MainWindow::loadTasks()
{
    QFile file("tasks.txt");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream in(&file);

    while (!in.atEnd()) {
        ui->seznam->addItem(in.readLine());
    }
}

void MainWindow::on_addButton_clicked()
{
    QString text = ui->ukol->text();
    if (!text.isEmpty()) {
        ui->seznam->addItem(text);
        ui->ukol->clear();
        saveTasks();   // ← automatické ukládání
    }


}

void MainWindow::on_deleteButton_clicked()
{
    QListWidgetItem *item = ui->seznam->currentItem();
    if (item) {
        delete item;
        saveTasks();   // ← automatické ukládání
    }
}

void MainWindow::on_seznam_itemDoubleClicked(QListWidgetItem *item)
{
    if (item->background() == Qt::green) {
        item->setBackground(Qt::white);
    } else {
        item->setBackground(Qt::green);
    }

    saveTasks();
}

void MainWindow::checkTime()
{
    /*if(QDateTime::currentDateTime() >= studyTime){
        QMessageBox::information(this,"Čas se učit", "Je čas se učit");
    };
    timer->stop();
    */
    qDebug() << "Timer běží:" << QDateTime::currentDateTime();

    if (QDateTime::currentDateTime() >= studyTime) {
        QMessageBox::information(this, "Test", "Čas!");
        timer->stop();
    }
}

