#include <QCoreApplication>
#include <QTest>
#include "../mainwindow.h"
// REVIEW(34) [FEHLER]: NexusCommand und calculateCRC8 werden benutzt, aber die Header sind auskommentiert. Einkommentieren: common_defs.h und common_functions.h.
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
    // REVIEW(35) [FEHLER]: cleanup() läuft nach *jedem* Test. Ab dem zweiten Test ist mainwindow schon gelöscht (doppeltes delete). delete nach cleanupTestCase() verschieben, oder das Fenster in init() neu anlegen.
    delete mainwindow;
}

void UITest::testCRC() {

    // REVIEW(36): Dieser Test vergleicht den CRC mit sich selbst und kann nie fehlschlagen. Besser: QCOMPARE(calculateCRC8("123456789", 9), 0xA1) als bekannter Prüfwert, plus ein Test, der ein gekipptes Bit erkennt. Q_ASSERT ist kein Test-Makro (und im Release-Build aus), QCOMPARE/QVERIFY nutzen.
    uint8_t crc1 = calculateCRC8(reinterpret_cast<uint8_t*>(&TESTcommand),sizeof(TESTcommand)-1);
    uint8_t crc2 = calculateCRC8(reinterpret_cast<uint8_t*>(&TESTcommand),sizeof(TESTcommand)-1);
    Q_ASSERT(crc1 == crc2);
}

QTEST_MAIN(UITest)

#include "tst_uitest.moc"
