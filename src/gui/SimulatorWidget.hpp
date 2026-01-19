#pragma once

#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QLabel>
#include <QSlider>
#include <QProgressBar>
#include <QTabWidget>
#include <QThread>
#include <QMutex>
#include <QTimer>
#include <QMap>
#include <QTextEdit>
#include <QSpinBox>
#include <QComboBox>

#include "../../include/Simulator.hpp" // adjust path if necessary

// Forward
class SimulationWorker;

class SimulatorWidget : public QWidget
{
    Q_OBJECT
public:
    explicit SimulatorWidget(QWidget *parent = nullptr);
    ~SimulatorWidget();

signals:
    // none for now

private slots:
    void onAddProcess();
    void onDeleteSelected();
    void onRunSimulation();
    void onStopPlayback();
    void onWorkerFinished(const SimulatorResult &result); // <-- adjust namespace/type if needed
    void onPlaybackStep();
    void onSpeedChanged(int v);
    void onJobItemChanged(QTableWidgetItem *item);

private:
    void setupUi();
    void applyDarkStyle();
    void populateJobTableFromProcesses(const std::vector<Process> &procs);
    void resetPlaybackState();
    void updateStatusPane(const SimulatorResult &r);

    // UI elements
    QLabel *headerLabel;
    QTableWidget *jobsTable;
    QTableWidget *readyTable;
    QTabWidget *rightTabs; // log / changes
    QTextEdit *logBox;
    QTextEdit *changesBox;
    QPushButton *addProcBtn;
    QPushButton *delProcBtn;
    QComboBox *policyCombo;
    QSpinBox *quantumSpin;
    QPushButton *runBtn;
    QPushButton *stopBtn;

    // bottom running process
    QLabel *runningLabel;
    QProgressBar *totalProgressBar;
    QProgressBar *burstProgressBar;
    QSlider *speedSlider;
    QLabel *systemTimeLabel;

    // status popup
    QWidget *statusPanel;
    QLabel *cpuLabel;
    QLabel *throughputLabel;
    QLabel *turnLabel;
    QLabel *waitLabel;

    // Worker & playback
    QThread *workerThread;
    SimulationWorker *worker;
    QTimer *playbackTimer;
    SimulatorResult lastResult; // store after worker finishes
    std::vector<int> timeline;             // timeline timeline[t] = pid (as stored in result)
    int playbackIndex;
    int playbackSpeedMs; // ms per time-step (derived from speed slider)
    QMutex stateMutex;

    // Auxiliary maps for shown processes (pid -> row indices)
    QMap<int, int> jobRowMap;         // pid -> row in jobsTable
    QMap<int, int> readyRowMap;       // pid -> row in readyTable
    QList<Process> editableProcesses; // list of processes user created for simulation
    bool isPlaying;
};
