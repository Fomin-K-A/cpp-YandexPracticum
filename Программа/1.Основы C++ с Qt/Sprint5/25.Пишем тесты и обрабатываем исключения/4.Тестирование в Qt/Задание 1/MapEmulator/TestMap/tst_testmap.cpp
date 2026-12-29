#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QTest>

#include "mainwindow.h"
#include "model.h"

class TestMap : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void init();

    void TestSizeInit();
    void TestSizeWithBooks();
    void TestSizeWithAddedItem();

    void TestMainWidgetInit();
    void TestMainWidgetWithBooks();
    void TestMainWidgetWithAddedItem();

    void TestEnableButtonsInit();
    void TestEnableButtonsWithBooks();
    void TestEnableButtonsWithAddedItem();

private:
    void AddItem();

    MainWindow window_;
    QLineEdit* size_ = nullptr;
    QLineEdit* key_ = nullptr;
    QLineEdit* value_ = nullptr;
    QListWidget* list_ = nullptr;

    QPushButton* clear_button_ = nullptr;
    QPushButton* books_button_ = nullptr;
    QPushButton* set_button_ = nullptr;
    QPushButton* inc_button_ = nullptr;
    QPushButton* dec_button_ = nullptr;
    QPushButton* erase_button_ = nullptr;
};

void TestMap::initTestCase()
{
    size_ = window_.findChild<QLineEdit*>("txt_size");
    key_ = window_.findChild<QLineEdit*>("txt_elem_key");
    value_ = window_.findChild<QLineEdit*>("txt_elem_value");
    list_ = window_.findChild<QListWidget*>("list_widget");

    clear_button_ = window_.findChild<QPushButton*>("btn_clear");
    books_button_ = window_.findChild<QPushButton*>("btn_books");
    set_button_ = window_.findChild<QPushButton*>("btn_set_by_key");
    inc_button_ = window_.findChild<QPushButton*>("btn_inc_iterator");
    dec_button_ = window_.findChild<QPushButton*>("btn_dec_iterator");
    erase_button_ = window_.findChild<QPushButton*>("btn_erase");

    QVERIFY(size_ != nullptr);
    QVERIFY(key_ != nullptr);
    QVERIFY(value_ != nullptr);
    QVERIFY(list_ != nullptr);
    QVERIFY(clear_button_ != nullptr);
    QVERIFY(books_button_ != nullptr);
    QVERIFY(set_button_ != nullptr);
    QVERIFY(inc_button_ != nullptr);
    QVERIFY(dec_button_ != nullptr);
    QVERIFY(erase_button_ != nullptr);
}

void TestMap::init()
{
    QTest::mouseClick(clear_button_, Qt::LeftButton);
}

void TestMap::AddItem()
{
    QTest::keyClicks(key_, "Pushkin");
    QTest::keyClicks(value_, "Evgeny Onegin");
    QTest::mouseClick(set_button_, Qt::LeftButton);
}

// Первая группа. Размер словаря без служебной строки end.
void TestMap::TestSizeInit()
{
    QCOMPARE(size_->text(), QStringLiteral("0"));
}

void TestMap::TestSizeWithBooks()
{
    QTest::mouseClick(books_button_, Qt::LeftButton);
    QCOMPARE(size_->text(), QString::number(authors_and_books.size()));
}

void TestMap::TestSizeWithAddedItem()
{
    AddItem();
    QCOMPARE(size_->text(), QStringLiteral("1"));
}

// Вторая группа. Сначала проверяем число строк, затем их содержимое.
void TestMap::TestMainWidgetInit()
{
    QCOMPARE(list_->count(), 1);
    QCOMPARE(list_->item(0)->text(), QStringLiteral("end"));
}

void TestMap::TestMainWidgetWithBooks()
{
    QTest::mouseClick(books_button_, Qt::LeftButton);
    QCOMPARE(list_->count(), static_cast<int>(authors_and_books.size()) + 1);

    int row = 0;
    for (const auto& [author, book] : authors_and_books) {
        const QString expected = QString::fromStdString(author + ": " + book);
        QCOMPARE(list_->item(row)->text(), expected);
        ++row;
    }
    QCOMPARE(list_->item(row)->text(), QStringLiteral("end"));
}

void TestMap::TestMainWidgetWithAddedItem()
{
    AddItem();
    QCOMPARE(list_->count(), 2);
    QCOMPARE(list_->item(0)->text(), QStringLiteral("Pushkin: Evgeny Onegin"));
    QCOMPARE(list_->item(1)->text(), QStringLiteral("end"));
}

// Третья группа. Доступность кнопок зависит от положения итератора.
void TestMap::TestEnableButtonsInit()
{
    // У пустого словаря begin() совпадает с end().
    QVERIFY(!inc_button_->isEnabled());
    QVERIFY(!dec_button_->isEnabled());
    QVERIFY(!erase_button_->isEnabled());
}

void TestMap::TestEnableButtonsWithBooks()
{
    QTest::mouseClick(books_button_, Qt::LeftButton);

    // После загрузки книг выбран первый элемент.
    QVERIFY(inc_button_->isEnabled());
    QVERIFY(!dec_button_->isEnabled());
    QVERIFY(erase_button_->isEnabled());
}

void TestMap::TestEnableButtonsWithAddedItem()
{
    AddItem();

    // Вставка сохраняет итератор на end(). Можно только шагнуть назад.
    QVERIFY(!inc_button_->isEnabled());
    QVERIFY(dec_button_->isEnabled());
    QVERIFY(!erase_button_->isEnabled());
}

QTEST_MAIN(TestMap)

#include "tst_testmap.moc"
