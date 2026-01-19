#include <QApplication>
#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QLineEdit>
#include <QLabel>
#include <QComboBox>
#include <QSpinBox>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QMessageBox>
#include <QDebug>

#include "../include/Process.hpp"
#include "../include/Simulator.hpp"
#include "gui/GanttWidget.hpp"
#include "gui/ResultsChartWidget.hpp"
#include "gui/ExperimentsWidget.hpp"
#include "gui/SimulatorWidget.hpp"

// Helper to parse burst string like C:5,I:3,C:4
static std::vector<Burst> parseBursts(const QString &s)
{
    std::vector<Burst> out;
    auto parts = s.split(",", Qt::SkipEmptyParts);
    for (auto &p : parts)
    {
        auto t = p.split(":");
        if (t.size() != 2)
            continue;
        QString k = t[0].trimmed();
        int val = t[1].trimmed().toInt();
        if (k.startsWith("C") || k.startsWith("c"))
            out.emplace_back(true, val);
        else
            out.emplace_back(false, val);
    }
    return out;
}

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    qRegisterMetaType<SimulatorResult>("SimulatorResult");
    
    QWidget w;
    w.setStyleSheet("background-color: #6b6b6b;");
    w.setWindowTitle("Process Scheduler - GUI");
    QVBoxLayout *rootLayout = new QVBoxLayout(&w);

    QTabWidget *tabs = new QTabWidget();

    // ---------------- Simulator tab ----------------
    QWidget *simTab = new QWidget();
    QVBoxLayout *mainL = new QVBoxLayout(simTab);

    QTableWidget *table = new QTableWidget(0, 7);
    table->setHorizontalHeaderLabels({"PID", "Arrival", "Priority", "Bursts (C:5,I:3,... )", "Tickets", "Deadline", "Period"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    QPushButton *addRow = new QPushButton("Add Process");
    QPushButton *delRow = new QPushButton("Delete Selected");

    QHBoxLayout *rowButtons = new QHBoxLayout();
    rowButtons->addWidget(addRow);
    rowButtons->addWidget(delRow);

    QHBoxLayout *policyLay = new QHBoxLayout();
    QLabel *polLab = new QLabel("Policy:");
    QComboBox *polBox = new QComboBox();
    polBox->addItems({"FCFS", "SJF", "SRTF", "RR", "PRIORITY", "MLFQ", "LOTTERY", "STRIDE", "EDF", "RMS"});
    QLabel *qLab = new QLabel("Quantum:");
    QSpinBox *qSpin = new QSpinBox();
    qSpin->setMinimum(1);
    qSpin->setValue(2);
    policyLay->addWidget(polLab);
    policyLay->addWidget(polBox);
    policyLay->addWidget(qLab);
    policyLay->addWidget(qSpin);

    QPushButton *runBtn = new QPushButton("Run Simulation");

    GanttWidget *gantt = new GanttWidget();
    gantt->setMinimumHeight(200);

    mainL->addWidget(table);
    mainL->addLayout(rowButtons);
    mainL->addLayout(policyLay);
    mainL->addWidget(runBtn);
    mainL->addWidget(gantt);

    QObject::connect(addRow, &QPushButton::clicked, [&]()
                     {
        int r = table->rowCount(); table->insertRow(r);
        table->setItem(r,0, new QTableWidgetItem(QString::number(r+1)));
        table->setItem(r,1, new QTableWidgetItem("0"));
        table->setItem(r,2, new QTableWidgetItem("1"));
        table->setItem(r,3, new QTableWidgetItem("C:5"));
        table->setItem(r,4, new QTableWidgetItem("1"));
        table->setItem(r,5, new QTableWidgetItem("-1"));
        table->setItem(r,6, new QTableWidgetItem("0")); });
    QObject::connect(delRow, &QPushButton::clicked, [&]()
                     {
        auto sel = table->selectedItems(); if(sel.empty()) return; table->removeRow(sel[0]->row()); });

    QObject::connect(runBtn, &QPushButton::clicked, [&]()
                     {
        std::vector<Process> procs;
        for(int r=0;r<table->rowCount();++r){
            bool ok;
            int pid = table->item(r,0)? table->item(r,0)->text().toInt(&ok) : (r+1);
            int at = table->item(r,1)? table->item(r,1)->text().toInt(&ok) : 0;
            int pr = table->item(r,2)? table->item(r,2)->text().toInt(&ok) : 1;
            QString bursts = table->item(r,3)? table->item(r,3)->text() : QString("C:5");
            int tickets = table->item(r,4)? table->item(r,4)->text().toInt(&ok) : 1;
            int deadline = table->item(r,5)? table->item(r,5)->text().toInt(&ok) : -1;
            int period = table->item(r,6)? table->item(r,6)->text().toInt(&ok) : 0;
            Process p(pid, at, pr);
            p.bursts = parseBursts(bursts);
            p.tickets = tickets; p.deadline = deadline; p.period = period;
            if(p.bursts.empty()) { QMessageBox::warning(&w, "Input error", "Process "+QString::number(pid)+" has no bursts."); return; }
            p.remainingBurstTime = p.bursts[0].timeNeeded;
            procs.push_back(p);
        }
        if(procs.empty()){ QMessageBox::information(&w, "No processes","Add at least one process."); return; }
        Policy policy = Policy::FCFS; int polIdx = polBox->currentIndex();
        switch(polIdx){ case 0: policy=Policy::FCFS; break; case 1: policy=Policy::SJF; break; case 2: policy=Policy::SRTF; break; case 3: policy=Policy::RR; break; case 4: policy=Policy::PRIORITY; break; case 5: policy=Policy::MLFQ; break; case 6: policy=Policy::LOTTERY; break; case 7: policy=Policy::STRIDE; break; case 8: policy=Policy::EDF; break; case 9: policy=Policy::RMS; break; }
        int quantum = qSpin->value();
        Simulator sim; SimulatorResult res = sim.run(procs, policy, quantum, false);
        gantt->setTimeline(res.timeline);
        gantt->update(); });

        
    ExperimentsWidget *expWidget = new ExperimentsWidget();
    ResultsChartWidget *resultsWidget = new ResultsChartWidget();
    SimulatorWidget *simulatorWidget = new SimulatorWidget();
    
    // ---------------- Results tab ----------------    
    // tabs->addTab(simTab, "Simulator");
    tabs->addTab(simulatorWidget, "Simulator");
    tabs->addTab(resultsWidget, "Results");
    tabs->addTab(expWidget, "Experiments");

    tabs->setStyleSheet(R"(
        QTabBar::tab {
            background: #4b4b4b;
            color: white;
            padding: 8px;
            border-top-left-radius: 6px;
            border-top-right-radius: 6px;
        }
        QTabBar::tab:selected {
            background: #5c5c5c;
            font-weight: bold;
        }
        QWidget {
            background-color: #4b4b4b;
        }
    )");

    // Connect auto-refresh
    QObject::connect(expWidget, &ExperimentsWidget::experimentsFinished,
                     resultsWidget, &ResultsChartWidget::loadResults);

    QObject::connect(expWidget, &ExperimentsWidget::experimentsProgress,
                     [](int current, int total, QString details)
                     {
                         qDebug() << "Progress:" << current << "/" << total << details;
                     });

    rootLayout->addWidget(tabs);
    w.resize(1000, 700);
    w.show();
    return app.exec();
}
