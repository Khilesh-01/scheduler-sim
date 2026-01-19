#pragma once

#include <QWidget>
#include <QMap>
#include <QCheckBox>
#include <QSpinBox>
#include <QComboBox>
#include <QTextEdit>
#include <QPushButton>
#include <QProgressBar>

class ExperimentsWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ExperimentsWidget(QWidget *parent = nullptr);

signals:
    void experimentsFinished();
    void experimentsProgress(int current, int total, const QString &details);

private slots:
    void runExperiments();
    void updateAlgoControls();

private:
    void logMessage(const QString &msg);

    // algorithm checkboxes by name
    QMap<QString, QCheckBox *> algoChecks;

    // quantum sweep controls
    QSpinBox *qMin;
    QSpinBox *qMax;
    QSpinBox *qStep;

    // process sweep controls
    QSpinBox *pMin;
    QSpinBox *pMax;
    QSpinBox *pStep;

    // UI
    QComboBox *workloadType;
    QPushButton *runButton;
    QPushButton *stopButton;
    QTextEdit *logOutput;
    QProgressBar *progressBar;
};
