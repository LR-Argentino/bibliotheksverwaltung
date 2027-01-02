//
// Created by Luca Argentino on 25.12.2026.
//
#include <QObject>
#include <QtTest>
#include <QWidget>

#include "TestRuns.hpp"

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

int runEmptyWindowTest(const QStringList& arguments) {
    EmptyWindowTest test;
    return QTest::qExec(&test, arguments);
}

#include "EmptyWindowTest.moc"
