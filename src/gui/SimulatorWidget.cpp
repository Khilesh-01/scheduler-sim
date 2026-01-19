#include "SimulatorWidget.hpp"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QHeaderView>
#include <QTextEdit>
#include <QGroupBox>
#include <QSpinBox>
#include <QDateTime>
#include <QDebug>
#include <QSet>
#include <QMessageBox>
#include <QTime>
#include <QComboBox>
#include <QProgressBar>

// SimulationWorker defined here (private helper)
class SimulationWorker : public QObject
{
    Q_OBJECT
public:
    SimulationWorker(const std::vector<Process> &procs,
                     Policy policy,
                     int quantum)
        : procs_(procs), policy_(policy), quantum_(quantum) {}

public slots:
    void process()
    {
        // Call your existing Simulator API in background thread
        try
        {
            Simulator sim;
            SimulatorResult res = sim.run(procs_, policy_, quantum_, false);
            emit finished(res);
        }
        catch (const std::exception &ex)
        {
            qWarning() << "Simulation worker exception:" << ex.what();
            // emit an empty result with makespan=0 (or you can emit error signal)
            SimulatorResult dummy;
            dummy.makespan = 0;
            emit finished(dummy);
        }
    }

signals:
    void finished(const SimulatorResult &res);

private:
    std::vector<Process> procs_;
    Policy policy_;
    int quantum_;
};

// ---------------- SimulatorWidget implementation ----------------

SimulatorWidget::SimulatorWidget(QWidget *parent)
    : QWidget(parent),
      workerThread(nullptr), worker(nullptr),
      playbackTimer(nullptr), playbackIndex(0),
      playbackSpeedMs(200), isPlaying(false)
{
    setupUi();
    applyDarkStyle();

    // create playback timer
    playbackTimer = new QTimer(this);
    connect(playbackTimer, &QTimer::timeout, this, &SimulatorWidget::onPlaybackStep);

    // initial values
    speedSlider->setRange(10, 1000);
    speedSlider->setValue(200);
    connect(speedSlider, &QSlider::valueChanged, this, &SimulatorWidget::onSpeedChanged);
    onSpeedChanged(speedSlider->value());
}

SimulatorWidget::~SimulatorWidget()
{
    // Ensure worker thread is stopped and cleaned up
    if (workerThread)
    {
        // request the thread to quit and wait a short time
        workerThread->quit();
        workerThread->wait(2000);
        // If still running, force terminate (last resort)
        if (workerThread->isRunning())
        {
            workerThread->terminate();
            workerThread->wait();
        }
        // worker and thread will be deleted by connected deleteLaters or we delete here
        workerThread = nullptr;
        worker = nullptr;
    }
}

// UI construction
void SimulatorWidget::setupUi()
{
    QVBoxLayout *root = new QVBoxLayout(this);

    // Header
    headerLabel = new QLabel("Processes Scheduling simulator");
    headerLabel->setAlignment(Qt::AlignCenter);
    headerLabel->setStyleSheet("font-weight: bold; font-size: 16px; padding:8px;");
    root->addWidget(headerLabel);

    // Main area: left (jobs+ready) center (placeholder) right (tabs)
    QHBoxLayout *mainH = new QHBoxLayout();

    // Left column: Jobs and Devices (we'll just implement Jobs)
    QVBoxLayout *leftCol = new QVBoxLayout();
    QGroupBox *jobsBox = new QGroupBox("Jobs");
    QVBoxLayout *jobsBoxLayout = new QVBoxLayout(jobsBox);

    jobsTable = new QTableWidget(0, 7);
    QStringList jobHeaders = {"PID", "Arrival-time", "Priority", "Bursts", "Tickets", "Deadline", "Period"};
    jobsTable->setHorizontalHeaderLabels(jobHeaders);
    jobsTable->horizontalHeader()->setStretchLastSection(true);
    jobsTable->verticalHeader()->setVisible(false);
    jobsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    jobsTable->setEditTriggers(QAbstractItemView::DoubleClicked |
                               QAbstractItemView::SelectedClicked |
                               QAbstractItemView::EditKeyPressed);

    jobsTable->setStyleSheet("QTableWidget { background: #3b3b3b; color: #e8e8e8; }");

    jobsBoxLayout->addWidget(jobsTable);

    // Buttons under jobs
    QHBoxLayout *jobsBtnLayout = new QHBoxLayout();
    addProcBtn = new QPushButton("Add Process");
    delProcBtn = new QPushButton("Delete Selected");
    jobsBtnLayout->addWidget(addProcBtn);
    jobsBtnLayout->addWidget(delProcBtn);
    jobsBoxLayout->addLayout(jobsBtnLayout);

    leftCol->addWidget(jobsBox);

    // Policy / Quantum / Run controls
    QHBoxLayout *ctrlRow = new QHBoxLayout();
    policyCombo = new QComboBox();
    policyCombo->addItems({"FCFS", "SJF", "SRTF", "RR", "PRIORITY", "MLFQ", "LOTTERY", "STRIDE", "EDF", "RMS"});
    quantumSpin = new QSpinBox();
    quantumSpin->setRange(1, 100);
    quantumSpin->setValue(2);

    runBtn = new QPushButton("Run Simulation");
    stopBtn = new QPushButton("Stop");

    ctrlRow->addWidget(new QLabel("Policy:"));
    ctrlRow->addWidget(policyCombo);
    ctrlRow->addWidget(new QLabel("Quantum:"));
    ctrlRow->addWidget(quantumSpin);
    ctrlRow->addWidget(runBtn);
    ctrlRow->addWidget(stopBtn);

    leftCol->addLayout(ctrlRow);

    mainH->addLayout(leftCol, 55);

    // Middle column: Ready Queue
    QVBoxLayout *midCol = new QVBoxLayout();
    QGroupBox *readyBox = new QGroupBox("Ready Queue");
    QVBoxLayout *readyBoxLayout = new QVBoxLayout(readyBox);

    readyTable = new QTableWidget(0, 2);
    readyTable->setHorizontalHeaderLabels(QStringList() << "Process ID" << "Progress");
    readyTable->horizontalHeader()->setStretchLastSection(true);
    readyTable->verticalHeader()->setVisible(false);
    readyTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    readyTable->setStyleSheet("QTableWidget { background: #3b3b3b; color: #e8e8e8; }");

    readyBoxLayout->addWidget(readyTable);
    midCol->addWidget(readyBox);
    mainH->addLayout(midCol, 40);

    // Right column: tabs (Log / Changes)
    rightTabs = new QTabWidget();
    logBox = new QTextEdit();
    logBox->setReadOnly(true);
    changesBox = new QTextEdit();
    changesBox->setReadOnly(true);
    rightTabs->addTab(logBox, "Log");
    rightTabs->addTab(changesBox, "Changes");
    rightTabs->setFixedWidth(360);
    mainH->addWidget(rightTabs, 35);

    root->addLayout(mainH);

    // Bottom Running Process area & Status
    QGroupBox *runningBox = new QGroupBox();
    QHBoxLayout *runLayout = new QHBoxLayout(runningBox);

    // Left side running info
    QVBoxLayout *runLeft = new QVBoxLayout();
    runningLabel = new QLabel("Running Process: NULL");
    runningLabel->setStyleSheet("font-weight:bold; font-size:14px;");
    runLeft->addWidget(runningLabel);

    totalProgressBar = new QProgressBar();
    totalProgressBar->setTextVisible(false);
    totalProgressBar->setRange(0, 100);
    runLeft->addWidget(new QLabel("Total"));
    runLeft->addWidget(totalProgressBar);

    burstProgressBar = new QProgressBar();
    burstProgressBar->setTextVisible(false);
    burstProgressBar->setRange(0, 100);
    runLeft->addWidget(new QLabel("Current Burst"));
    runLeft->addWidget(burstProgressBar);

    runLayout->addLayout(runLeft, 80);

    // Right side: speed slider & system time
    QVBoxLayout *runRight = new QVBoxLayout();
    runRight->addWidget(new QLabel("Speed"));
    speedSlider = new QSlider(Qt::Horizontal);
    speedSlider->setRange(10, 1000); // ms per tick
    runRight->addWidget(speedSlider);

    systemTimeLabel = new QLabel("System time: NaN");
    systemTimeLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    runRight->addWidget(systemTimeLabel);

    runLayout->addLayout(runRight, 20);

    root->addWidget(runningBox);

    // Status Panel
    statusPanel = new QWidget(this);
    statusPanel->setFixedHeight(200);
    statusPanel->setStyleSheet(
        "background:#3a3a3a; border-radius:8px; color:#e8e8e8; padding:10px;");

    QVBoxLayout *st = new QVBoxLayout(statusPanel);
    QLabel *stTitle = new QLabel("STATUS");
    stTitle->setStyleSheet("font-weight:bold; font-size:14px;");
    st->addWidget(stTitle);

    cpuLabel = new QLabel("CPU utilization: 0.00");
    throughputLabel = new QLabel("Throughput: 0");
    turnLabel = new QLabel("Turnaround time: 0");
    waitLabel = new QLabel("Waiting time: 0");

    st->addWidget(cpuLabel);
    st->addWidget(throughputLabel);
    st->addWidget(turnLabel);
    st->addWidget(waitLabel);

    // place status panel overlapping center bottom – just add to layout for now
    root->addWidget(statusPanel);

    // wire buttons (use UniqueConnection to avoid double connects)
    connect(addProcBtn, &QPushButton::clicked, this, &SimulatorWidget::onAddProcess, Qt::UniqueConnection);
    connect(delProcBtn, &QPushButton::clicked, this, &SimulatorWidget::onDeleteSelected, Qt::UniqueConnection);
    connect(runBtn, &QPushButton::clicked, this, &SimulatorWidget::onRunSimulation, Qt::UniqueConnection);
    connect(stopBtn, &QPushButton::clicked, this, &SimulatorWidget::onStopPlayback, Qt::UniqueConnection);
    connect(jobsTable, &QTableWidget::itemChanged, this, &SimulatorWidget::onJobItemChanged);
}

// apply a simple dark style to the widget
void SimulatorWidget::applyDarkStyle()
{
    QString s = R"(
        QWidget { background: #2b2b2b; color: #e6e6e6; }
        QGroupBox { border: 1px solid #444; border-radius:6px; margin-top:8px; padding:6px; }
        QHeaderView::section { background: #3a3a3a; padding:4px; border: none; }
        QTableWidget { background: #efefef; color: #222; } /* keep tables light for contrast */
        QPushButton { background: #4a4a4a; padding:6px; border-radius:6px; }
    )";
    setStyleSheet(s);
}

// --- actions ---
void SimulatorWidget::onAddProcess()
{
    // show a simple dialog to add a process - minimal: create a default process with next pid
    int nextPid = editableProcesses.size() + 1;
    Process p(nextPid, 0, 1);
    p.bursts.emplace_back(true, 5);
    editableProcesses.append(p);

    int r = jobsTable->rowCount();
    jobsTable->insertRow(r);
    jobsTable->setItem(r, 0, new QTableWidgetItem(QString::number(p.pid)));
    // field names: adjust to your Process members (arrivalTime, priority, etc.)
    jobsTable->setItem(r, 1, new QTableWidgetItem(QString::number(p.arrivalTime)));
    jobsTable->setItem(r, 2, new QTableWidgetItem(QString::number(p.priority)));

    // pick correct member for burst length: many projects use .duration or .timeNeeded; adjust if necessary
    int burstLen = p.bursts.empty() ? 0 : p.bursts[0].timeNeeded;
    jobsTable->setItem(r, 3, new QTableWidgetItem(QString("C:%1").arg(burstLen)));

    jobsTable->setItem(r, 4, new QTableWidgetItem(QString::number(p.tickets)));
    jobsTable->setItem(r, 5, new QTableWidgetItem(QString::number(p.deadline)));
    jobsTable->setItem(r, 6, new QTableWidgetItem(QString::number(p.period)));
    jobsTable->blockSignals(false);
    jobRowMap.insert(p.pid, r);
}

void SimulatorWidget::onDeleteSelected()
{
    QModelIndexList sel = jobsTable->selectionModel()->selectedRows();
    if (sel.isEmpty())
        return;
    int row = sel.first().row();
    QVariant v = jobsTable->item(row, 0)->text();
    int pid = v.toInt();
    jobsTable->removeRow(row);
    jobRowMap.remove(pid);
    // update editableProcesses (simple: remove last matching pid)
    for (int i = 0; i < editableProcesses.size(); ++i)
    {
        if (editableProcesses[i].pid == pid)
        {
            editableProcesses.removeAt(i);
            break;
        }
    }
}

// run simulation: start worker thread
void SimulatorWidget::onRunSimulation()
{
    // Prevent starting if a worker is already running
    if (workerThread && workerThread->isRunning())
    {
        QMessageBox::warning(this, "Simulation running", "A simulation is already running. Please wait or stop it first.");
        return;
    }

    if (isPlaying)
    {
        logBox->append("Playback already running.");
        return;
    }

    // Assemble processes from editableProcesses vector into std::vector<Process>
    std::vector<Process> procs;
    for (const Process &p : editableProcesses)
        procs.push_back(p);

    // If no processes, use default sample
    if (procs.empty())
    {
        Process p1(1, 0, 1);
        p1.bursts.emplace_back(true, 5);
        p1.bursts.emplace_back(false, 3);
        p1.bursts.emplace_back(true, 4);
        Process p2(2, 2, 2);
        p2.bursts.emplace_back(true, 3);
        p2.bursts.emplace_back(false, 2);
        p2.bursts.emplace_back(true, 2);
        procs = {p1, p2};
    }

    // policy
    QString pol = policyCombo->currentText().toUpper();
    Policy policy = Policy::FCFS;
    if (pol == "SJF")
        policy = Policy::SJF;
    else if (pol == "SRTF")
        policy = Policy::SRTF;
    else if (pol == "RR")
        policy = Policy::RR;
    else if (pol == "PRIORITY")
        policy = Policy::PRIORITY;
    else if (pol == "MLFQ")
        policy = Policy::MLFQ;
    else if (pol == "LOTTERY")
        policy = Policy::LOTTERY;
    else if (pol == "STRIDE")
        policy = Policy::STRIDE;
    else if (pol == "EDF")
        policy = Policy::EDF;
    else if (pol == "RMS")
        policy = Policy::RMS;

    int quantum = quantumSpin->value();

    // If an old thread object exists but is not running, ensure it's cleaned up
    if (workerThread)
    {
        if (workerThread->isRunning())
        {
            // should not happen due to earlier guard, but be defensive
            workerThread->quit();
            workerThread->wait(1000);
        }
        // workerThread will be deleted later by its finished handler (we don't delete it here)
        workerThread = nullptr;
        worker = nullptr;
    }

    // disable run button while running
    runBtn->setEnabled(false);
    stopBtn->setEnabled(true);

    // Create fresh thread & worker
    workerThread = new QThread();
    worker = new SimulationWorker(procs, policy, quantum);
    worker->moveToThread(workerThread);

    // Important: register the meta type if not already (main.cpp should have done this)
    // qRegisterMetaType<SimulatorResult>("SimulatorResult");

    // Connect signals
    connect(workerThread, &QThread::started, worker, &SimulationWorker::process);
    connect(worker, &SimulationWorker::finished, this, &SimulatorWidget::onWorkerFinished, Qt::QueuedConnection);

    // When worker finished -> ask thread to quit
    connect(worker, &SimulationWorker::finished, workerThread, &QThread::quit, Qt::QueuedConnection);

    // clean up worker when thread finishes
    connect(workerThread, &QThread::finished, worker, &QObject::deleteLater, Qt::QueuedConnection);
    connect(workerThread, &QThread::finished, workerThread, &QObject::deleteLater, Qt::QueuedConnection);

    // ensure we null out pointers when thread finishes (avoid dangling)
    connect(workerThread, &QThread::finished, this, [this]()
            {
                // small sleep not needed; just null out pointers so next run starts fresh
                this->worker = nullptr;
                this->workerThread = nullptr;
                // re-enable run button only after playback finishes (onWorkerFinished will handle)
            },
            Qt::QueuedConnection);

    logBox->append(QString("[%1] Starting simulation...").arg(QTime::currentTime().toString("HH:mm:ss")));
    workerThread->start();
}

// worker finished - receive result and start playback
void SimulatorWidget::onWorkerFinished(const SimulatorResult &result)
{
    // stash result
    lastResult = result;
    // copy timeline out
    timeline.clear();
    timeline.reserve(result.timeline.size());
    for (auto pid : result.timeline)
        timeline.push_back(pid);

    // reset playback state and start timer
    resetPlaybackState();
    isPlaying = true;
    playbackIndex = 0;
    int interval = playbackSpeedMs;
    playbackTimer->start(interval);
    logBox->append(QString("[%1] Simulation complete (makespan=%2). Playing back timeline.")
                       .arg(QTime::currentTime().toString("HH:mm:ss"))
                       .arg(result.makespan));
    updateStatusPane(result);

    // Re-enable run after starting playback; user may start another after playback ends.
    runBtn->setEnabled(false); // keep disabled during playback
    stopBtn->setEnabled(true);
}

// playback step
void SimulatorWidget::onPlaybackStep()
{
    QMutexLocker locker(&stateMutex);
    if (!isPlaying)
        return;
    if (playbackIndex >= (int)timeline.size())
    {
        playbackTimer->stop();
        isPlaying = false;
        logBox->append(QString("[%1] Playback finished.").arg(QTime::currentTime().toString("HH:mm:ss")));
        totalProgressBar->setValue(100);
        burstProgressBar->setValue(100);
        runBtn->setEnabled(true);
        stopBtn->setEnabled(false);
        return;
    }

    int pid = timeline[playbackIndex];
    // update running label and progress bars
    runningLabel->setText(QString("Running Process ID: %1").arg(pid));
    // compute percent of completion for total timeline for that pid (simple heuristic)
    int totalLen = lastResult.makespan > 0 ? lastResult.makespan : (int)timeline.size();
    int percentTotal = ((playbackIndex + 1) * 100) / (totalLen);
    totalProgressBar->setValue(qBound(0, percentTotal, 100));

    // current burst progress can't be known precisely from timeline alone, so we fake a small animation
    int burstPercent = ((playbackIndex % 10) * 10); // pseudo
    burstProgressBar->setValue(burstPercent);

    // push to ready table as demonstration (we'll show a simple list of pids in ready)
    readyTable->setRowCount(0);
    QSet<int> readySet;
    // show next few processes as ready
    for (int k = playbackIndex + 1; k < playbackIndex + 6 && k < (int)timeline.size(); ++k)
    {
        readySet.insert(timeline[k]);
    }
    int row = 0;
    for (int rpid : readySet)
    {
        readyTable->insertRow(row);
        readyTable->setItem(row, 0, new QTableWidgetItem(QString("Process [%1]").arg(rpid)));
        QProgressBar *pb = new QProgressBar();
        pb->setRange(0, 100);
        pb->setValue(((rpid * 37) % 100)); // deterministic pseudo progress
        readyTable->setCellWidget(row, 1, pb);
        row++;
    }

    // append log line occasionally
    if (playbackIndex % 5 == 0)
    {
        logBox->append(QString("[%1] t=%2 running pid=%3").arg(QTime::currentTime().toString("HH:mm:ss")).arg(playbackIndex).arg(pid));
    }

    systemTimeLabel->setText(QString("System time: %1").arg(playbackIndex));
    playbackIndex++;
}

// user stops playback
void SimulatorWidget::onStopPlayback()
{
    // If playback is running, stop it
    if (isPlaying)
    {
        playbackTimer->stop();
        isPlaying = false;
        logBox->append(QString("[%1] Playback stopped by user.").arg(QTime::currentTime().toString("HH:mm:ss")));
        runBtn->setEnabled(true);
        stopBtn->setEnabled(false);
        return;
    }

    // If simulation worker is running, request thread to quit
    if (workerThread && workerThread->isRunning())
    {
        logBox->append(QString("[%1] Requesting simulation stop...").arg(QTime::currentTime().toString("HH:mm:ss")));
        workerThread->quit();
        // Wait briefly for thread to exit
        if (!workerThread->wait(1000))
        {
            qWarning() << "Worker thread did not exit quickly, forcing termination.";
            workerThread->terminate();
            workerThread->wait();
        }
        runBtn->setEnabled(true);
        stopBtn->setEnabled(false);
        return;
    }

    logBox->append(QString("[%1] Nothing to stop.").arg(QTime::currentTime().toString("HH:mm:ss")));
}

// slider changed -> adjust playback speed
void SimulatorWidget::onSpeedChanged(int v)
{
    // slider value is ms per tick, store it
    playbackSpeedMs = v;
    if (playbackTimer->isActive())
    {
        playbackTimer->setInterval(playbackSpeedMs);
    }
}

// reset maps & UI before playback
void SimulatorWidget::resetPlaybackState()
{
    playbackIndex = 0;
    readyTable->setRowCount(0);
    totalProgressBar->setValue(0);
    burstProgressBar->setValue(0);
    runningLabel->setText("Running Process: NULL");
    logBox->clear();
}

void SimulatorWidget::onJobItemChanged(QTableWidgetItem *item)
{
    int row = item->row();
    if (row < 0 || row >= jobsTable->rowCount())
        return;

    int pid = jobsTable->item(row, 0)->text().toInt();
    for (Process &p : editableProcesses)
    {
        if (p.pid == pid)
        {
            switch (item->column())
            {
            case 1:
                p.arrivalTime = item->text().toInt();
                break;
            case 2:
                p.priority = item->text().toInt();
                break;
            case 3:
            {
                QString txt = item->text();
                p.bursts.clear();
                for (QString seg : txt.split(";", Qt::SkipEmptyParts))
                {
                    seg = seg.trimmed();
                    if (seg.startsWith("C:"))
                        p.bursts.emplace_back(true, seg.mid(2).toInt());
                    else if (seg.startsWith("I:"))
                        p.bursts.emplace_back(false, seg.mid(2).toInt());
                }
                break;
            }
            case 4:
                p.tickets = item->text().toInt();
                break;
            case 5:
                p.deadline = item->text().toInt();
                break;
            case 6:
                p.period = item->text().toInt();
                break;
            default:
                break;
            }
            break;
        }
    }
}

// update status panel using simulator result
void SimulatorWidget::updateStatusPane(const SimulatorResult &r)
{
    cpuLabel->setText(QString("CPU utilization: %1").arg(r.cpuUtilization));
    throughputLabel->setText(QString("Throughput: %1").arg(r.throughput));
    turnLabel->setText(QString("Turnaround time: %1").arg(r.avgTurnaround));
    waitLabel->setText(QString("Waiting time: %1").arg(r.avgWaiting));
}

#include "SimulatorWidget.moc"
