#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <algorithm>
#include <iterator>
#include <QMessageBox>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ApplyModel();
    ApplyIterator();
}


MainWindow::~MainWindow() {
    delete ui;
}


void MainWindow::ApplyModel()
{
    const auto preserve_iter = vector_model_.iterator;

    ui->list_widget->clear();
    int row = 0;
    for (const auto& item : vector_model_.items) {
        ui->list_widget->addItem(QString::number(row) + ": " +
                                 QString::fromStdString(item));
        ++row;
    }
    ui->list_widget->addItem("end");

    ui->btn_pop_back->setEnabled(!vector_model_.items.empty());
    UpdateSize();

    vector_model_.iterator = preserve_iter;
    ApplyIterator();

    QString capacityStr = QString::number(vector_model_.items.capacity());
    ui->txt_capacity->setText(capacityStr);
}


void MainWindow::on_btn_days_of_week_clicked()
{
    vector_model_.items = days_of_week;
    vector_model_.iterator = vector_model_.items.begin();
    ApplyModel();
}

void MainWindow::on_btn_month_clicked()
{
    vector_model_.items = months_of_year;
    vector_model_.iterator = vector_model_.items.begin();
    ApplyModel();
}


void MainWindow::on_btn_push_back_clicked()
{
    vector_model_.items.push_back(ui->txt_elem_content->text().toStdString());
    vector_model_.iterator = vector_model_.items.begin();
    ApplyModel();
}

void MainWindow::on_btn_pop_back_clicked()
{
    if (vector_model_.items.empty()) {
        return;
    }

    vector_model_.items.pop_back();
    vector_model_.iterator = vector_model_.items.begin();
    ApplyModel();
}


void MainWindow::on_btn_clear_clicked()
{
    vector_model_.items.clear();
    vector_model_.iterator = vector_model_.items.begin();
    ApplyModel();
}


void MainWindow::UpdateSize() {
    ui->txt_size->setText(QString::number(vector_model_.items.size()));
}

void MainWindow::ApplyIterator()
{
    auto distance = std::distance(vector_model_.items.begin(), vector_model_.iterator);
    ui->list_widget->setCurrentRow(distance);

    bool is_end = (vector_model_.iterator == vector_model_.items.end());

    ui->btn_edit->setDisabled(is_end);
    ui->btn_plus->setDisabled(is_end);
    ui->btn_erase->setDisabled(is_end);

    ui->btn_minus->setDisabled(vector_model_.iterator == vector_model_.items.begin());

    if (!is_end) {
        ui->txt_elem_content->setText(QString::fromStdString(*vector_model_.iterator));
    } else {
        ui->txt_elem_content->clear();
    }
}

void MainWindow::on_list_widget_currentRowChanged(int currentRow)
{
    if (currentRow < 0) {
        return;
    }

    vector_model_.iterator = vector_model_.items.begin() + currentRow;

    ApplyIterator();
}


void MainWindow::on_btn_insert_clicked()
{
    const auto text = ui->txt_elem_content->text().toStdString();
    vector_model_.items.insert(vector_model_.iterator, text);
    vector_model_.iterator = vector_model_.items.begin();
    ApplyModel();
}

void MainWindow::on_btn_erase_clicked()
{
    if (vector_model_.iterator == vector_model_.items.end()) {
        return;
    }

    vector_model_.items.erase(vector_model_.iterator);
    vector_model_.iterator = vector_model_.items.begin();
    ApplyModel();
}


void MainWindow::on_btn_minus_clicked()
{
    if (vector_model_.iterator != vector_model_.items.begin()) {
        --vector_model_.iterator;
        ApplyIterator();
    }
}


void MainWindow::on_btn_plus_clicked()
{
    if(vector_model_.iterator != vector_model_.items.end()){
        ++vector_model_.iterator;
        ApplyIterator();
    }
}


void MainWindow::on_btn_begin_clicked()
{
    vector_model_.iterator = vector_model_.items.begin();
    ApplyIterator();
}




void MainWindow::on_btn_end_clicked()
{
    vector_model_.iterator = vector_model_.items.end();
    ApplyIterator();
}


void MainWindow::on_btn_edit_clicked()
{
    if (vector_model_.iterator == vector_model_.items.end()) {
        return;
    }

    const QString text = ui->txt_elem_content->text();
    *vector_model_.iterator = text.toStdString();

    const int row = ui->list_widget->currentRow();
    ui->list_widget->currentItem()->setText(QString::number(row) + ": " + text);
}

void MainWindow::on_btn_reserve_clicked()
{
    int new_capacity = ui->txt_capacity->text().toInt();
    if(new_capacity < vector_model_.items.size()){
        vector_model_.items.resize(new_capacity);
        vector_model_.items.shrink_to_fit();
    }
    vector_model_.items.reserve(new_capacity);

    vector_model_.iterator = vector_model_.items.begin();

    ApplyModel();
}


void MainWindow::on_btn_resize_clicked()
{
    int new_size = ui->txt_size->text().toInt();
    vector_model_.items.resize(new_size);

    vector_model_.iterator = vector_model_.items.begin();

    ApplyModel();
}


void MainWindow::on_btn_find_clicked()
{
    const auto value = ui->txt_elem_content->text().toStdString();
    auto& items = vector_model_.items;
    vector_model_.iterator = std::find(items.begin(), items.end(), value);
    ApplyIterator();
}

void MainWindow::on_btn_count_clicked()
{
    const auto value = ui->le_count->text().toStdString();
    const auto& items = vector_model_.items;
    const auto matches = std::count(items.begin(), items.end(), value);
    ui->lbl_count->setText(QString::number(matches));
}

void MainWindow::on_btn_min_element_clicked()
{
    auto& items = vector_model_.items;
    vector_model_.iterator = std::min_element(items.begin(), items.end());
    ApplyIterator();
}

void MainWindow::on_btn_max_element_clicked()
{
    auto& items = vector_model_.items;
    vector_model_.iterator = std::max_element(items.begin(), items.end());
    ApplyIterator();
}

void MainWindow::on_btn_sort_clicked()
{
    auto& items = vector_model_.items;
    std::sort(items.begin(), items.end());
    ApplyModel();
}

void MainWindow::on_btn_sOrT_clicked()
{
    auto& items = vector_model_.items;
    std::sort(items.begin(),items.end(),[](const std::string& a,const std::string& b){
        QString a_tmp = QString::fromStdString(a);
        QString b_tmp = QString::fromStdString(b);
        return QString::compare(a_tmp, b_tmp, Qt::CaseInsensitive) < 0;
    });

    ApplyModel();
}


void MainWindow::on_btn_unique_clicked()
{
    if (vector_model_.items.empty()) {
        return;
    }

    if (!std::is_sorted(vector_model_.items.begin(), vector_model_.items.end())) {
        return;
    }
    auto to_del = std::unique(vector_model_.items.begin(), vector_model_.items.end());
    vector_model_.items.erase(to_del, vector_model_.items.end());

    vector_model_.iterator = vector_model_.items.begin();

    ApplyModel();
    ApplyIterator();
}



void MainWindow::on_btn_reverse_clicked()
{
    if(vector_model_.items.empty()){
        return;
    }

    std::reverse(vector_model_.items.begin(),vector_model_.items.end());

    ApplyModel();
    ApplyIterator();
}


void MainWindow::on_btn_shuffle_clicked()
{
    std::shuffle(vector_model_.items.begin(),vector_model_.items.end(),random_gen_);

    ApplyModel();
    ApplyIterator();
}

