#include <QCoreApplication>
#include <QTest>
#include "../mainwindow.h"
// add necessary includes here

class UITest : public QObject
{
    Q_OBJECT

public:
    UITest();
    ~UITest();

private slots:
    void initTestCase();
    void init();
    void cleanupTestCase();
    void cleanup();
    void test_case1();
private:
    MainWindow *mainwindow = nullptr;
};

UITest::UITest() {}

UITest::~UITest() {}

void UITest::initTestCase()
{
    // code to be executed before the first test function
    mainwindow = new MainWindow();
    QVERIFY2(mainwindow, "Mainwindow konnte nicht instantiiert werden!");

}

void UITest::init()
{
    // code to be executed before each test function
}

void UITest::cleanupTestCase()
{
    // code to be executed after the last test function
}

void UITest::cleanup()
{
    // code to be executed after each test function
    delete mainwindow;
}

void UITest::test_case1() {}

QTEST_MAIN(UITest)

#include "tst_uitest.moc"
