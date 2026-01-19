#pragma once
#include <QTableWidget>
#include <QWidget>
#include <QString>

class ResultsTableWidget : public QTableWidget
{
    Q_OBJECT
public:
    ResultsTableWidget(QWidget *parent = nullptr);
    void loadCsv(const QString &filePath);
};
