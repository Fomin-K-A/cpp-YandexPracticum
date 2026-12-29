#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    map_model_.iterator = map_model_.items.begin();
    ApplyModel();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::ApplyModel()
{
    auto iterator = map_model_.iterator;

    ui->list_widget->clear();

    for (auto iter = map_model_.items.begin(); iter != map_model_.items.end(); iter++) {
        std::string first_tmp = iter->first;
        std::string second_tmp = iter->second;
        QString line = QString::fromStdString(first_tmp + ": " + second_tmp);
        ui->list_widget->addItem(line);
    }

    ui->list_widget->addItem("end");

    auto size = map_model_.items.size();
    ui->txt_size->setText(QString::number(size));

    map_model_.iterator = iterator;

    ApplyIterator();
}

void MainWindow::ApplyIterator()
{
    const int index = std::distance(map_model_.items.begin(), map_model_.iterator);
    ui->list_widget->setCurrentRow(index);

    const bool is_iterator_end = map_model_.iterator == map_model_.items.end();

    ui->btn_inc_iterator->setEnabled(!is_iterator_end);
    ui->btn_erase->setEnabled(!is_iterator_end);
    ui->btn_dec_iterator->setEnabled(map_model_.iterator != map_model_.items.begin());

    if (is_iterator_end) {
        ui->txt_elem_key->clear();
        ui->txt_elem_value->clear();
    } else {
        ui->txt_elem_key->setText(QString::fromStdString(map_model_.iterator->first));
        ui->txt_elem_value->setText(QString::fromStdString(map_model_.iterator->second));
    }
}

void MainWindow::on_btn_books_clicked()
{
    map_model_.items = ::authors_and_books;
    map_model_.iterator = map_model_.items.begin();
    ApplyModel();
}

void MainWindow::on_btn_words_clicked()
{
    map_model_.items = ::words;
    map_model_.iterator = map_model_.items.begin();
    ApplyModel();
}

void MainWindow::on_btn_begin_clicked()
{
    map_model_.iterator = map_model_.items.begin();
    ApplyIterator();
}

void MainWindow::on_btn_end_clicked()
{
    map_model_.iterator = map_model_.items.end();
    ApplyIterator();
}

void MainWindow::on_btn_dec_iterator_clicked()
{
    if (map_model_.iterator == map_model_.items.begin()) {
        return;
    }
    --map_model_.iterator;
    ApplyIterator();
}

void MainWindow::on_btn_inc_iterator_clicked()
{
    if (map_model_.iterator == map_model_.items.end()) {
        return;
    }
    ++map_model_.iterator;
    ApplyIterator();
}

void MainWindow::on_list_widget_currentRowChanged(int currentRow)
{
    if (currentRow == -1) {
        ui->txt_elem_key->clear();
        ui->txt_elem_value->clear();
        return;
    }

    auto iter = std::next(map_model_.items.begin(), currentRow);

    map_model_.iterator = iter;
    ApplyIterator();
}

void MainWindow::on_btn_clear_clicked()
{
    map_model_.items.clear();
    map_model_.iterator = map_model_.items.begin();
    ApplyModel();
}

void MainWindow::on_btn_set_by_key_clicked()
{
    QString key = ui->txt_elem_key->text();
    QString value = ui->txt_elem_value->text();

    map_model_.items[key.toStdString()] = value.toStdString();
    ApplyModel();
}

void MainWindow::on_btn_erase_clicked()
{
    if (map_model_.iterator != map_model_.items.end()) {
        map_model_.items.erase(map_model_.iterator);
        map_model_.iterator = map_model_.items.begin();
        ApplyModel();
    }
}

void MainWindow::on_btn_find_clicked()
{
    QString find = ui->txt_elem_key->text();
    auto iter = map_model_.items.find(find.toStdString());
    map_model_.iterator = iter;

    ApplyIterator();
}
