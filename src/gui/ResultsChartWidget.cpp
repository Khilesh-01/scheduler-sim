#include "ResultsChartWidget.hpp"
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>
#include <QVBoxLayout>
#include <QFile>
#include <QTextStream>
#include <QPushButton>
#include <QScrollArea>
#include <QDebug>
#include <cmath>
#include <sstream>
#include <map>
#include <vector>
#include <QPointF>

using namespace QtCharts;

ResultsChartWidget::ResultsChartWidget(QWidget *parent)
    : QWidget(parent)
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    QPushButton *loadButton = new QPushButton("Load Results");
    loadButton->setStyleSheet("QPushButton { color:white;}");
    connect(loadButton, &QPushButton::clicked, this, &ResultsChartWidget::loadResults);
    mainLayout->addWidget(loadButton);

    scrollArea = new QScrollArea();
    QWidget *chartsContainer = new QWidget();
    chartsLayout = new QVBoxLayout(chartsContainer);
    scrollArea->setWidget(chartsContainer);
    scrollArea->setWidgetResizable(true);

    mainLayout->addWidget(scrollArea);
}

struct CsvRow
{
    QString policy;
    double procs;
    double makespan;
    double cpu_util;
    double throughput;
    double avg_turn;
    double avg_wait;
    double jain;
    double deadline_misses;
    double avg_lateness;
};

static std::vector<CsvRow> parseCsv(const QString &filePath)
{
    std::vector<CsvRow> rows;

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qWarning() << "Could not open CSV file:" << filePath;
        return rows;
    }

    QTextStream in(&file);
    QString header = in.readLine(); // discard header row

    while (!in.atEnd())
    {
        QString line = in.readLine().trimmed();
        if (line.isEmpty())
            continue;

        QStringList parts = line.split(',');
        if (parts.size() < 9)
            continue;

        CsvRow row;
        row.policy = parts[0];
        row.makespan = parts[1].toDouble();
        row.cpu_util = parts[2].toDouble();
        row.throughput = parts[3].toDouble();
        row.avg_turn = parts[4].toDouble();
        row.avg_wait = parts[5].toDouble();
        row.jain = parts[6].toDouble();
        row.deadline_misses = parts[7].toDouble();
        row.avg_lateness = parts[8].toDouble();

        // Infer "procs" (x-axis) from filename or extra field if available
        // For now, assume it's in makespan or another column
        row.procs = (parts.size() > 9) ? parts[9].toDouble() : 0.0;

        rows.push_back(row);
    }

    return rows;
}

static std::map<std::string, std::vector<QPointF>>
buildMetricSeries(const std::vector<CsvRow> &rows,
                  const std::string &metric,
                  bool useProcsAsX = true)
{
    std::map<std::string, std::vector<QPointF>> result;

    for (const auto &r : rows)
    {
        double x = useProcsAsX ? r.procs : r.makespan;
        double y = 0.0;

        if (metric == "throughput")
            y = r.throughput;
        else if (metric == "turnaround")
            y = r.avg_turn;
        else if (metric == "wait")
            y = r.avg_wait;
        else if (metric == "cpu_util")
            y = r.cpu_util;
        else if (metric == "jain")
            y = r.jain;
        else if (metric == "misses")
            y = r.deadline_misses;
        else if (metric == "lateness")
            y = r.avg_lateness;

        result[r.policy.toStdString()].push_back(QPointF(x, y));
    }

    return result;
}

QChart *makeLineChart(const QString &title,
                      const QString &xLabel,
                      const QString &yLabel,
                      const std::map<std::string, std::vector<QPointF>> &seriesMap,
                      bool forceZeroBaseline = false,
                      double yMinOverride = std::numeric_limits<double>::quiet_NaN(),
                      double yMaxOverride = std::numeric_limits<double>::quiet_NaN())
{
    QChart *chart = new QChart();
    chart->setTitle(title);
    chart->setMinimumHeight(400);

    double xMin = std::numeric_limits<double>::max();
    double xMax = std::numeric_limits<double>::lowest();
    double yMin = std::numeric_limits<double>::max();
    double yMax = std::numeric_limits<double>::lowest();

    for (const auto &[name, pts] : seriesMap)
    {
        QLineSeries *series = new QLineSeries();
        series->setName(QString::fromStdString(name));
        for (auto &p : pts)
        {
            series->append(p);
            xMin = std::min(xMin, p.x());
            xMax = std::max(xMax, p.x());
            yMin = std::min(yMin, p.y());
            yMax = std::max(yMax, p.y());
        }
        chart->addSeries(series);
    }

    QValueAxis *axisX = new QValueAxis();
    axisX->setTitleText(xLabel);
    axisX->setLabelFormat("%.0f"); // integers only for x-axis
    chart->addAxis(axisX, Qt::AlignBottom);

    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText(yLabel);
    axisY->setLabelFormat("%.2f"); // 2 decimal precision
    chart->addAxis(axisY, Qt::AlignLeft);

    for (auto *s : chart->series())
    {
        s->attachAxis(axisX);
        s->attachAxis(axisY);
    }

    // Expand ranges a bit so values aren’t on the edge
    if (!std::isnan(yMinOverride) && !std::isnan(yMaxOverride))
    {
        axisY->setRange(yMinOverride, yMaxOverride);
    }
    else
    {
        double padY = (yMax - yMin) * 0.1; // add 10% padding
        if (padY <= 0)
            padY = 1.0; // safety for flat data
        if (forceZeroBaseline)
            axisY->setRange(0, yMax + padY);
        else
            axisY->setRange(yMin - padY, yMax + padY);
    }

    double padX = (xMax - xMin) * 0.1;
    if (padX <= 0)
        padX = 1.0;
    axisX->setRange(xMin - padX, xMax + padX);

    chart->legend()->setAlignment(Qt::AlignBottom);

    return chart;
}

void ResultsChartWidget::loadResults()
{
    // Clear old charts
    QLayoutItem *child;
    while ((child = chartsLayout->takeAt(0)) != nullptr)
    {
        delete child->widget();
        delete child;
    }

    // === Load CSV files ===
    auto quantumRows = parseCsv("../output/experiments/quantum_sweep.csv");
    auto procsRows = parseCsv("../output/experiments/process_count_sweep.csv");

    // === Build data series ===
    // RR Quantum sweep (x = quantum)
    auto qThroughput = buildMetricSeries(quantumRows, "throughput", true);
    auto qTurnaround = buildMetricSeries(quantumRows, "turnaround", true);
    auto qWait = buildMetricSeries(quantumRows, "wait", true);
    auto qCpuUtil = buildMetricSeries(quantumRows, "cpu_util", true);
    auto qFairness = buildMetricSeries(quantumRows, "jain", true);

    // Process count sweep (x = procs)
    auto pThroughput = buildMetricSeries(procsRows, "throughput", true);
    auto pTurnaround = buildMetricSeries(procsRows, "turnaround", true);
    auto pWait = buildMetricSeries(procsRows, "wait", true);
    auto pCpuUtil = buildMetricSeries(procsRows, "cpu_util", true);
    auto pFairness = buildMetricSeries(procsRows, "jain", true);
    auto pMisses = buildMetricSeries(procsRows, "misses", true);
    auto pLateness = buildMetricSeries(procsRows, "lateness", true);
    
    // === Add charts ===
    chartsLayout->addWidget(new QChartView(
        makeLineChart("RR Quantum vs Throughput", "Quantum", "Throughput", qThroughput, true)));

    chartsLayout->addWidget(new QChartView(
        makeLineChart("RR Quantum vs Avg Turnaround", "Quantum", "Turnaround", qTurnaround, true)));

    chartsLayout->addWidget(new QChartView(
        makeLineChart("RR Quantum vs Avg Wait", "Quantum", "Wait", qWait, true)));

    chartsLayout->addWidget(new QChartView(
        makeLineChart("RR Quantum vs CPU Utilization", "Quantum", "Utilization", qCpuUtil, true)));

    chartsLayout->addWidget(new QChartView(
        makeLineChart("RR Quantum vs Fairness (Jain)", "Quantum", "Fairness", qFairness, true)));

    chartsLayout->addWidget(new QChartView(
        makeLineChart("Process Count vs Throughput", "Process Count", "Throughput", pThroughput)));

    chartsLayout->addWidget(new QChartView(
        makeLineChart("Process Count vs Avg Turnaround", "Process Count", "Turnaround", pTurnaround)));

    chartsLayout->addWidget(new QChartView(
        makeLineChart("Process Count vs Avg Wait", "Process Count", "Wait", pWait)));

    chartsLayout->addWidget(new QChartView(
        makeLineChart("Process Count vs CPU Utilization", "Process Count", "Utilization", pCpuUtil)));

    chartsLayout->addWidget(new QChartView(
        makeLineChart("Process Count vs Fairness (Jain)", "Process Count", "Fairness", pFairness)));

    chartsLayout->addWidget(new QChartView(
        makeLineChart("Process Count vs Deadline Misses", "Process Count", "Misses", pMisses)));

    chartsLayout->addWidget(new QChartView(
        makeLineChart("Process Count vs Avg Lateness", "Process Count", "Lateness", pLateness)));
}
