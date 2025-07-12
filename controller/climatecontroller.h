#ifndef CLIMATECONTROLLER_H
#define CLIMATECONTROLLER_H

#include <QObject>

class ClimateController : public QObject
{
    Q_OBJECT
public:
    explicit ClimateController(QObject *parent = nullptr);

signals:
};

#endif // CLIMATECONTROLLER_H
