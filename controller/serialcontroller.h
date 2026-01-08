#ifndef SERIALCONTROLLER_H
#define SERIALCONTROLLER_H
#include <QObject>
#include <QtSerialPort/QSerialPort>

class SerialController : public QObject {
    Q_OBJECT
public:
    explicit SerialController(QObject *parent = nullptr);
    void connectSerialPort(const QString &portName, int baudRate);
    void processDataPacket(const QByteArray &data);
signals:
    void seatbeltStatusChanged(bool isOn);
    void lowBeamStatusChanged(bool isOn);
    void highBeamStatusChanged(bool isOn);
    void coolantErrorChanged(bool isError);
    void gearPositionChanged(const QString &gear);              // truyền chuỗi "N", "D", "R", "P"
    void socStatusChanged(int soc);
private:
    QSerialPort m_serialPort;
    QByteArray m_readBuffer;
private slots:
    void handleError(QSerialPort::SerialPortError error);
    void readData();
};

#endif // SERIALCONTROLLER_H
