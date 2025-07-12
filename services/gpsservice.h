#ifndef GPSSERVICE_H
#define GPSSERVICE_H

#include <QObject>

class GpsService : public QObject
{
    Q_OBJECT
public:
    explicit GpsService(QObject *parent = nullptr);

signals:
};

#endif // GPSSERVICE_H
