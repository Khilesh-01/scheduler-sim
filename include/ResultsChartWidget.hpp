#pragma once
#include <QWidget>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#include <QVBoxLayout>
#include <QPushButton>
#include <QString>
#include <map>

QT_CHARTS_USE_NAMESPACE

class ResultsChartWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ResultsChartWidget(QWidget *parent = nullptr);

public slots:
    void loadResults(); // Reads CSV + rebuilds charts

private:
    QVBoxLayout *layout;
    std::vector<QChartView *> chartViews;

    void clearCharts();
    void addLineChart(const QString &title,
                      const std::vector<double> &x,
                      const std::vector<double> &y,
                      const QString &xlabel,
                      const QString &ylabel);

    void addGroupedBarChart(const QString &title,
                            const std::vector<int> &x,
                            const std::map<QString, std::vector<double>> &series,
                            const QString &xlabel,
                            const QString &ylabel);
};
