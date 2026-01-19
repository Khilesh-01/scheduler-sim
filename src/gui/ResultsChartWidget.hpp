#pragma once
#include <QWidget>
#include <QScrollArea>
#include <QVBoxLayout>
#include <vector>
#include <string>
#include <QTabWidget>

namespace QtCharts
{
    class QChart;
    class QChartView;
}

class ResultsChartWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ResultsChartWidget(QWidget *parent = nullptr);
    void loadResults();

// private slots:

private:
    QScrollArea *scrollArea;
    QWidget *chartsContainer;
    QVBoxLayout *chartsLayout;
    QTabWidget *tabWidget;
    void setupCharts();
};

// #ifndef RESULTSCHARTWIDGET_H
// #define RESULTSCHARTWIDGET_H

// #include <QWidget>
// #include <QString>
// #include <vector>
// #include <QtCharts/QChartView>
// #include <QtCharts/QChart>
// #include <QtCharts/QBarSeries>
// #include <QtCharts/QBarSet>
// #include <QtCharts/QBarCategoryAxis>
// #include <QtCharts/QValueAxis>
// #include <QtCharts/QLineSeries>
// #include <QVBoxLayout>
// #include <QPushButton>
// #include <QString>
// #include <map>

// QT_CHARTS_USE_NAMESPACE

// QT_BEGIN_NAMESPACE
// class QPushButton;
// class QTabWidget;   
// QT_END_NAMESPACE

// class ResultsChartWidget : public QWidget
// {
//     Q_OBJECT
// public:
//     explicit ResultsChartWidget(QWidget *parent = nullptr);

// public slots:
//     void loadResults(); // load ../output/compare_results.csv on demand

// private:
//     QVBoxLayout *layout;
//     std::vector<QChartView *> chartViews;
//     QPushButton *loadButton;
//     QTabWidget *tabs;

//     void clearCharts();
//     void addLineChart(const QString &title,
//                       const std::vector<double> &x,
//                       const std::vector<double> &y,
//                       const QString &xlabel,
//                       const QString &ylabel);

//     void addGroupedBarChart(const QString &title,
//                             const std::vector<int> &x,
//                             const std::map<QString, std::vector<double>> &series,
//                             const QString &xlabel,
//                             const QString &ylabel);

//     void buildUi();
//     bool parseCsv(const QString &path,
//                   std::vector<QString> &policies,
//                   std::vector<double> &cpu_util,
//                   std::vector<double> &throughput,
//                   std::vector<double> &avg_turn,
//                   std::vector<double> &avg_wait);

//     void populateThroughputChart(const std::vector<QString> &policies, const std::vector<double> &throughput);
//     void populateTurnaroundWaitChart(const std::vector<QString> &policies, const std::vector<double> &avg_turn, const std::vector<double> &avg_wait);
//     void populateCpuUtilChart(const std::vector<QString> &policies, const std::vector<double> &cpu_util);
// };

// #endif // RESULTSCHARTWIDGET_H
