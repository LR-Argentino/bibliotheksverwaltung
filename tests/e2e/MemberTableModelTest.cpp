#include <vector>

#include <QAbstractItemModelTester>
#include <QObject>
#include <QSignalSpy>
#include <QtTest>

#include "TestRuns.hpp"
#include "bib/Member.hpp"
#include "bib/app/MemberTableModel.hpp"
#include "bib/app/TableRoles.hpp"

using bib::app::MemberTableModel;
using Column = MemberTableModel::Column;

namespace {
    std::vector<bib::Member> twoMembers() {
        return {
            {42, "Lena", "Hoffmann", "lena.h@example.de"},
            {108, "Jana", "Krüger", "j.krueger@example.de"},
        };
    }

    QModelIndex cell(const MemberTableModel& model, int row, Column column) {
        return model.index(row, static_cast<int>(column));
    }
}

class MemberTableModelTest : public QObject {
    Q_OBJECT

private slots:
    void showsColumnTitles() {
        const MemberTableModel model;
        QStringList titles;
        for (int column = 0; column < model.columnCount(); ++column) {
            titles << model.headerData(column, Qt::Horizontal).toString();
        }
        QCOMPARE(titles, QStringList({"Ausweis-Nr.", "Name", "E-Mail"}));
    }

    void setItemsReplacesRows() {
        MemberTableModel model;
        const QSignalSpy reset(&model, &QAbstractItemModel::modelReset);

        model.setItems(twoMembers());
        QCOMPARE(model.rowCount(), 2);

        model.setItems({});
        QCOMPARE(model.rowCount(), 0);
        QCOMPARE(reset.count(), 2);
    }

    void itemAtReturnsMemberOfRow() {
        MemberTableModel model;
        model.setItems(twoMembers());
        QCOMPARE(model.itemAt(0).id(), 42U);
        QCOMPARE(model.itemAt(1).id(), 108U);
    }

    void showsMember() {
        MemberTableModel model;
        model.setItems(twoMembers());
        QCOMPARE(cell(model, 0, Column::Id).data().toString(), "A-0042");
        QCOMPARE(cell(model, 0, Column::Name).data().toString(), "Lena Hoffmann");
        QCOMPARE(cell(model, 0, Column::Email).data().toString(), "lena.h@example.de");
        QCOMPARE(cell(model, 1, Column::Name).data().toString(), "Jana Krüger");
    }

    void sortsIdAsNumber() {
        MemberTableModel model;
        model.setItems(twoMembers());
        QCOMPARE(cell(model, 0, Column::Id).data(bib::app::sortRole), QVariant(42U));
        QCOMPARE(cell(model, 0, Column::Name).data(bib::app::sortRole), QVariant("Lena Hoffmann"));
    }

    void followsModelRules() {
        MemberTableModel model;
        const QAbstractItemModelTester tester(&model, QAbstractItemModelTester::FailureReportingMode::QtTest);
        model.setItems(twoMembers());
        model.setItems({});
    }
};

int runMemberTableModelTest(const QStringList& arguments) {
    MemberTableModelTest test;
    return QTest::qExec(&test, arguments);
}

#include "MemberTableModelTest.moc"
