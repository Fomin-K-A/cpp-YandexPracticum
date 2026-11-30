#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QMessageBox>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow) {
    ui->setupUi(this);

    ApplyModel();
}


MainWindow::~MainWindow() {
    delete ui;
}


void MainWindow::ApplyModel() {
    ui->list_widget->clear();

    for(int i = 0; i < vector_model_.items.size();i++){
        ui->list_widget->addItem(QString::number(i) + ": " + QString::fromStdString(vector_model_.items[i]));
    }

    if(vector_model_.items.empty()){
        ui->btn_pop_back->setDisabled(true);
    }
    else{
        ui->btn_pop_back->setDisabled(false);
    }

    UpdateSize();
}


void MainWindow::on_btn_days_of_week_clicked()
{
    vector_model_.items = days_of_week;
    ApplyModel();
}


void MainWindow::on_btn_month_clicked()
{
    vector_model_.items = months_of_year;
    ApplyModel();
}


void MainWindow::on_btn_pop_back_clicked()
{
    vector_model_.items.pop_back();
    ApplyModel();
}


void MainWindow::on_btn_push_back_clicked()
{
    QString text = ui->txt_elem_content->text();
    vector_model_.items.push_back(text.toStdString());
    ApplyModel();
}


void MainWindow::on_btn_clear_clicked()
{
    vector_model_.items.clear();
    ApplyModel();
}


void MainWindow::UpdateSize() {
    ui->txt_size->setText(QString::number(vector_model_.items.size()));
}
