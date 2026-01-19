#ifndef GANTTWIDGET_HPP
#define GANTTWIDGET_HPP

#include <QWidget>
#include <vector>

class GanttWidget : public QWidget
{
    Q_OBJECT

public:
    explicit GanttWidget(QWidget *parent = nullptr);
    void setTimeline(const std::vector<int> &timeline);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    std::vector<int> timeline;
};

#endif
