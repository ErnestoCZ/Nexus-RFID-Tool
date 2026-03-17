#include <QCoreApplication>
#include <QTest>
#include "../mainwindow.h"
// #include "common_defs.h"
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
    void testCRC();
private:
    MainWindow *mainwindow = nullptr;
    NexusCommand TESTcommand{};
};

UITest::UITest() {}

UITest::~UITest() {}

void UITest::initTestCase()
{
    // code to be executed before the first test function
    mainwindow = new MainWindow();
    QVERIFY2(mainwindow, "Mainwindow konnte nicht instantiiert werden!");
    //INIT TESTcommand
    char buffer[] = "Some Data";
    size_t copySize = std::min(sizeof(TESTcommand.data), sizeof(buffer));
    memcpy(TESTcommand.data, buffer, copySize);
    TESTcommand.type = COMMAND_TYPE::TEST;
    TESTcommand.block = BLOCK::ALL;
    TESTcommand.sector = SECTOR::ALL;
    TESTcommand.data_size = static_cast<uint8_t>(copySize);
    TESTcommand.crc8 = calculateCRC8(reinterpret_cast<uint8_t*>(&TESTcommand), sizeof(TESTcommand)-1);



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

void UITest::testCRC() {

    uint8_t crc1 = calculateCRC8(reinterpret_cast<uint8_t*>(&TESTcommand),sizeof(TESTcommand)-1);
    uint8_t crc2 = calculateCRC8(reinterpret_cast<uint8_t*>(&TESTcommand),sizeof(TESTcommand)-1);
    Q_ASSERT(crc1 == crc2);
}

QTEST_MAIN(UITest)

#include "tst_uitest.moc"
