#include "ExperimentsWidget.hpp"

#include <QGroupBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QProcess>
#include <QFileInfo>
#include <QTime>
#include <QDebug>
#include <QScrollArea>
#include <QStyleFactory>
#include <QFrame>
#include <QProgressBar>
#include <QTextCursor>

// helper to create card-like group boxes
static QGroupBox *makeCard(const QString &title)
{
    QGroupBox *box = new QGroupBox(title);
    box->setStyleSheet(R"(
        QGroupBox {
            border: 2px solid #444;
            border-radius: 12px;
            margin-top: 1ex;
            color: #ffffffff;
            font-weight: bold;
            padding: 6px;
            background: #2b2b2b;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 10px;
            padding: 0 5px 0 5px;
        }
    )");
    return box;
}

ExperimentsWidget::ExperimentsWidget(QWidget *parent)
    : QWidget(parent),
      qMin(nullptr), qMax(nullptr), qStep(nullptr),
      pMin(nullptr), pMax(nullptr), pStep(nullptr),
      workloadType(nullptr), runButton(nullptr),
      stopButton(nullptr), logOutput(nullptr), progressBar(nullptr)
{
    QVBoxLayout *layout = new QVBoxLayout(this);

    // Algorithm selection
    QGroupBox *algoBox = makeCard("Algorithms");
    QVBoxLayout *algoLayout = new QVBoxLayout(algoBox);
    QStringList algos = {"FCFS", "SJF", "SRTF", "RR",
                         "PRIORITY", "MLFQ", "LOTTERY", "EDF", "RMS"};
    for (const QString &a : algos)
    {
        QCheckBox *chk = new QCheckBox(a);
        chk->setStyleSheet(R"(
            QCheckBox {
                color: #E0E0E0;
                font: 13px 'Segoe UI';
                spacing: 6px;
            }
            QCheckBox::indicator {
                width: 18px;
                height: 18px;
                border-radius: 4px;
                border: 1px solid #888;
                background-color: #333;
            }
            QCheckBox::indicator:checked {
                background-color: #00BCD4;
                border: 1px solid #00BCD4;
            }
        )");
        algoChecks.insert(a.toUpper(), chk);
        algoLayout->addWidget(chk);
    }
    layout->addWidget(algoBox);

    // Quantum sweep
    QGroupBox *qBox = makeCard("Quantum Sweep");
    QHBoxLayout *qLayout = new QHBoxLayout(qBox);
    qMin = new QSpinBox();
    qMin->setRange(1, 100);
    qMin->setValue(1);
    qMax = new QSpinBox();
    qMax->setRange(1, 100);
    qMax->setValue(20);
    qStep = new QSpinBox();
    qStep->setRange(1, 10);
    qStep->setValue(1);

    qMin->setStyleSheet(R"(
        QSpinBox {
            background-color: #3b3b3b;"
            border: 1px solid #4b4b4b;"
            border-radius: 5px;
            padding: 2px;
            color: white;
            font: bold 12px 'Arial';
        }
    )");
    qMax->setStyleSheet(R"(
        QSpinBox {
            background-color: #3b3b3b;"
            border: 1px solid #4b4b4b;"
            border-radius: 5px;
            padding: 2px;
            color: white;
            font: bold 12px 'Arial';
        }
    )");
    qStep->setStyleSheet(R"(
        QSpinBox {
            background-color: #3b3b3b;"
            border: 1px solid #4b4b4b;"
            border-radius: 5px;
            padding: 2px;
            color: white;
            font: bold 12px 'Arial';
        }
    )");

    qLayout->addWidget(new QLabel("Min:"));
    qLayout->addWidget(qMin);
    qLayout->addWidget(new QLabel("Max:"));
    qLayout->addWidget(qMax);
    qLayout->addWidget(new QLabel("Step:"));
    qLayout->addWidget(qStep);
    layout->addWidget(qBox);

    // Process sweep
    QGroupBox *pBox = makeCard("Process Sweep");
    QHBoxLayout *pLayout = new QHBoxLayout(pBox);
    pMin = new QSpinBox();
    pMin->setRange(1, 100);
    pMin->setValue(2);
    pMax = new QSpinBox();
    pMax->setRange(1, 200);
    pMax->setValue(20);
    pStep = new QSpinBox();
    pStep->setRange(1, 20);
    pStep->setValue(2);

    pMin->setStyleSheet(R"(
        QSpinBox {
            background-color: #3b3b3b;"
            border: 1px solid #4b4b4b;"
            border-radius: 5px;
            padding: 2px;
            color: white;
            font: bold 12px 'Arial';
        }
    )");
    pMax->setStyleSheet(R"(
        QSpinBox {
            background-color: #3b3b3b;"
            border: 1px solid #4b4b4b;"
            border-radius: 5px;
            padding: 2px;
            color: white;
            font: bold 12px 'Arial';
        }
    )");
    pStep->setStyleSheet(R"(
        QSpinBox {
            background-color: #3b3b3b;"
            border: 1px solid #4b4b4b;"
            border-radius: 5px;
            padding: 2px;
            color: white;
            font: bold 12px 'Arial';
        }
    )");

    pLayout->addWidget(new QLabel("Min:"));
    pLayout->addWidget(pMin);
    pLayout->addWidget(new QLabel("Max:"));
    pLayout->addWidget(pMax);
    pLayout->addWidget(new QLabel("Step:"));
    pLayout->addWidget(pStep);
    layout->addWidget(pBox);

    // Workload type
    QGroupBox *workBox = makeCard("Workload");
    QVBoxLayout *workLayout = new QVBoxLayout(workBox);
    workloadType = new QComboBox();
    workloadType->addItems({"Random", "Periodic", "Heavy", "Light"});
    workloadType->setStyleSheet(R"(
        QComboBox {
            background-color: #2E2E2E;
            color: #E0E0E0;
            padding: 6px;
            border-radius: 6px;
        }
    )");
    workLayout->addWidget(new QLabel("Workload type:"));
    workLayout->addWidget(workloadType);
    layout->addWidget(workBox);

    // Run / Stop Buttons
    runButton = new QPushButton("▶ Run Experiments", this);
    stopButton = new QPushButton("⏹ Stop", this);

    runButton->setStyleSheet(R"(
        QPushButton {
            background-color: #00BCD4;
            border-radius: 6px;
            padding: 10px 20px;
            font-size: 14px;
            color: white;
        }
        QPushButton:hover { background-color: #26C6DA; }
        QPushButton:pressed { background-color: #0097A7; }
    )");

    stopButton->setStyleSheet(R"(
        QPushButton {
            background-color: #F44336;
            border-radius: 6px;
            padding: 10px 20px;
            font-size: 14px;
            color: white;
        }
        QPushButton:hover { background-color: #E57373; }
        QPushButton:pressed { background-color: #D32F2F; }
    )");

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addStretch();
    btnLayout->addWidget(runButton);
    btnLayout->addWidget(stopButton);
    btnLayout->addStretch();
    layout->addLayout(btnLayout);

    // Progress Bar
    progressBar = new QProgressBar(this);
    progressBar->setRange(0, 100);
    progressBar->setValue(0);
    progressBar->setStyleSheet(R"(
        QProgressBar {
            background-color: #2E2E2E;
            border: 1px solid #555;
            border-radius: 6px;
            text-align: center;
            color: #E0E0E0;
        }
        QProgressBar::chunk {
            background-color: #00BCD4;
            border-radius: 6px;
        }
    )");
    layout->addWidget(progressBar);

    // Log Output
    logOutput = new QTextEdit(this);
    logOutput->setReadOnly(true);
    logOutput->setStyleSheet(R"(
        QTextEdit {
            background-color: #1E1E1E;
            color: #CCCCCC;
            border-radius: 6px;
            padding: 8px;
            font-family: 'Consolas';
            font-size: 12px;
        }
    )");
    layout->addWidget(logOutput);

    setLayout(layout);

    setStyleSheet(R"(
        QWidget {
            background-color: #2b2b2b;
        }
        QLabel {
            color: #B0BEC5;
            font: 13px 'Segoe UI';  
        }
    )");

    // Connections
    connect(runButton, &QPushButton::clicked, this, &ExperimentsWidget::runExperiments);
    connect(stopButton, &QPushButton::clicked, [this]()
            { logMessage("Stop requested (not yet implemented)"); });

    if (algoChecks.contains("RR"))
    {
        connect(algoChecks["RR"], &QCheckBox::toggled, this, &ExperimentsWidget::updateAlgoControls);
    }
    updateAlgoControls();
}

void ExperimentsWidget::logMessage(const QString &msg)
{
    QString timestamp = QTime::currentTime().toString("HH:mm:ss");
    logOutput->append("[" + timestamp + "] " + msg);
    logOutput->moveCursor(QTextCursor::End);
}

void ExperimentsWidget::updateAlgoControls()
{
    bool rrEnabled = algoChecks.contains("RR") && algoChecks["RR"]->isChecked();
    qMin->setEnabled(rrEnabled);
    qMax->setEnabled(rrEnabled);
    qStep->setEnabled(rrEnabled);
}

void ExperimentsWidget::runExperiments()
{
    if (pStep->value() <= 0 || qStep->value() <= 0)
    {
        logMessage("ERROR: Step size must be > 0");
        return;
    }
    if (pMin->value() > pMax->value() || qMin->value() > qMax->value())
    {
        logMessage("ERROR: Min must be <= Max");
        return;
    }

    QStringList algos;
    for (auto it = algoChecks.cbegin(); it != algoChecks.cend(); ++it)
    {
        if (it.value()->isChecked())
            algos << it.key();
    }
    if (algos.isEmpty())
    {
        logMessage("ERROR: No algorithm selected");
        return;
    }

    int totalRuns = 0;
    for (int p = pMin->value(); p <= pMax->value(); p += pStep->value())
    {
        for (const QString &algo : algos)
        {
            if (algo == "RR")
                for (int q = qMin->value(); q <= qMax->value(); q += qStep->value())
                    totalRuns++;
            else
                totalRuns++;
        }
    }

    int current = 0;
    for (int p = pMin->value(); p <= pMax->value(); p += pStep->value())
    {
        for (const QString &algo : algos)
        {
            if (algo == "RR")
            {
                for (int q = qMin->value(); q <= qMax->value(); q += qStep->value())
                {
                    current++;
                    QString details = QString("%1 (proc=%2, q=%3)").arg(algo).arg(p).arg(q);
                    int percent = (100 * current) / totalRuns;
                    progressBar->setValue(percent);
                    logMessage(QString("[%1/%2] Running %3").arg(current).arg(totalRuns).arg(details));
                    emit experimentsProgress(current, totalRuns, details);

                    QProcess::execute("./compare",
                                      QStringList() << "--algo" << algo
                                                    << "--procs" << QString::number(p)
                                                    << "--quantum" << QString::number(q)
                                                    << "--outdir" << "output");
                }
            }
            else
            {
                current++;
                QString details = QString("%1 (proc=%2)").arg(algo).arg(p);
                int percent = (100 * current) / totalRuns;
                progressBar->setValue(percent);
                logMessage(QString("[%1/%2] Running %3").arg(current).arg(totalRuns).arg(details));
                emit experimentsProgress(current, totalRuns, details);

                QProcess::execute("./compare",
                                  QStringList() << "--algo" << algo
                                                << "--procs" << QString::number(p)
                                                << "--outdir" << "output");
            }
        }
    }

    progressBar->setValue(100);
    logMessage("Experiments finished. Results saved in ./output/");
    emit experimentsFinished();
}
