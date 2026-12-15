#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pb_add_clicked() {
    auto movie = GetMovie();
    if(movie.name.isEmpty()){
        return;
    }
    int index = movies_.indexOf(movie);
    if(index != -1){
        movies_[index] = movie;
    }else{
        movies_.push_back(movie);
    }

    ApplyModel(movie);
    ApplyMovie(movie);
}

void MainWindow::ApplyModel(const Movie &selection) {
    QList<Movie> done_movie;
    QList<Movie> wait_movie;
    for(auto& movie : movies_){
        if(movie.is_watched){
            done_movie.push_back(movie);
            continue;
        }
        wait_movie.push_back(movie);
    }

    auto string_done = ToString(done_movie);
    auto string_wait = ToString(wait_movie);

    ui->cb_list_done->clear();
    ui->cb_list_done->addItems(string_done);

    ui->cb_list_wait->clear();
    ui->cb_list_wait->addItems(string_wait);

    if(selection.is_watched){
        ui->cb_list_done->setCurrentIndex(string_done.indexOf(ToString(selection)));
        return;
    }
    ui->cb_list_wait->setCurrentIndex(string_wait.indexOf(ToString(selection)));
}

QString MainWindow::ToString(const Movie &movie) {
    QString str_genre = "";
    switch(movie.genre) {
    case Genre::kComedy : str_genre = "Комедия"; break;
    case Genre::kAction : str_genre = "Боевик"; break;
    case Genre::kDrama : str_genre = "Драма"; break;
    case Genre::kFairyTale : str_genre = "Сказка"; break;
    case Genre::kAnimation : str_genre = "Мультфильм"; break;
    case Genre::kHorror : str_genre = "Ужасы"; break;
    }
    return str_genre + " '" + movie.name + "' рейтинг: " + QString::number(movie.rating);
}

QStringList MainWindow::ToString(const QList<Movie> &movies) {
    QStringList result;
    for(auto& tmp : movies){
        result.push_back(ToString(tmp));
    }
    return result;
}

Movie MainWindow::GetMovie() const {
  return Movie{.name = ui->le_name->text(),
    .genre = static_cast<Genre>(ui->cb_genre->currentIndex()),
    .rating = ui->dsb_rating->value(),
    .is_watched = ui->chb_is_done->isChecked()};
}

void MainWindow::ApplyMovie(const Movie &movie) {
    ui->le_name->setText(movie.name);
    ui->cb_genre->setCurrentIndex(static_cast<int>(movie.genre));
    ui->dsb_rating->setValue(movie.rating);
    ui->chb_is_done->setCheckState(movie.is_watched ? Qt::CheckState::Checked : Qt::CheckState::Unchecked);
}

void MainWindow::on_cb_list_wait_currentIndexChanged(int index) {
    if(index >=0){
        QList<Movie> wait_movie;
        for(const auto& movie : movies_){
            if(!movie.is_watched){
            wait_movie.push_back(movie);
            }
        }
        ApplyMovie(wait_movie[index]);
    }
}

void MainWindow::on_cb_list_done_currentIndexChanged(int index) {
    if(index >= 0){
        QList<Movie> done_movie;
        for(const auto& movie : movies_){
            if(movie.is_watched){
                done_movie.push_back(movie);
            }
        }
        ApplyMovie(done_movie[index]);
    }
}
