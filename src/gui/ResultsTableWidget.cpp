#include "ResultsTableWidget.hpp"
#include <QFile>
#include <QTextStream>
#include <QHeaderView>

ResultsTableWidget::ResultsTableWidget(QWidget *parent)
    : QTableWidget(parent)
{
    setEditTriggers(QAbstractItemView::NoEditTriggers);
    setSelectionBehavior(QAbstractItemView::SelectRows);
    setSelectionMode(QAbstractItemView::SingleSelection);
    horizontalHeader()->setStretchLastSection(true);
    setSortingEnabled(true);
}

void ResultsTableWidget::loadCsv(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream in(&file);
    QString headerLine = in.readLine();
    QStringList headers = headerLine.split(",");
    setColumnCount(headers.size());
    setHorizontalHeaderLabels(headers);
    setStyleSheet("QTableWidget { background: #3a3a3a; color: #ffffffff; }");

    int row = 0;
    while (!in.atEnd())
    {
        QString line = in.readLine();
        QStringList fields = line.split(",");
        insertRow(row);
        for (int col = 0; col < fields.size(); ++col)
            setItem(row, col, new QTableWidgetItem(fields[col]));
        row++;
    }
}
