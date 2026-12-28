//
// Created by Luca Argentino on 25.12.2026.
//
#include <QObject>
#include <QtTest>
#include <QWidget>

class EmptyWindowTest : public QObject {
    Q_OBJECT
    private slots:

    void isHiddenBeforeShow() {
        QWidget window;
        QVERIFY(window.isHidden());
    }

    void opensEmptyWindow() {
        QWidget window;
        window.show();
        QVERIFY(QTest::qWaitForWindowExposed(&window));
        QVERIFY(window.isVisible());
    }

};

QTEST_MAIN(EmptyWindowTest)
#include "EmptyWindowTest.moc"