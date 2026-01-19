#include "GanttWidget.hpp"
#include <QPainter>
#include <QString>

GanttWidget::GanttWidget(QWidget *parent) : QWidget(parent) {}

void GanttWidget::setTimeline(const std::vector<int> &t)
{
    timeline = t;
    update();
}

void GanttWidget::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    int x = 10, y = 20, w = 30, h = 30;

    for (size_t i = 0; i < timeline.size(); ++i)
    {
        QRect rect(x + static_cast<int>(i) * w, y, w, h);
        painter.drawRect(rect);
        if (timeline[i] > 0)
        {
            painter.drawText(rect, Qt::AlignCenter,
                             QString("P%1").arg(timeline[i]));
        }
        else
        {
            painter.drawText(rect, Qt::AlignCenter, "-");
        }
    }
}
