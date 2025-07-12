#ifndef CLIMATEMODEL_H
#define CLIMATEMODEL_H

#include <QObject>

class ClimateModel : public QObject
{
    Q_OBJECT
public:
    explicit ClimateModel(QObject *parent = nullptr);

signals:
};

#endif // CLIMATEMODEL_H
