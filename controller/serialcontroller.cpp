#define FRAME_SIZE 8
#define ID_SEATBELT 0x01
#define ID_BEAM 0x02
#define ID_COOLANT 0x03
#define ID_GEAR 0x04
#define ID_SOC 0x05

#include "serialcontroller.h"
#include <QObject>
#include <QDebug>

SerialController::SerialController(QObject *parent) : QObject(parent) {
    connect(&m_serialPort, &QSerialPort::errorOccurred, this, &SerialController::handleError);
}

void SerialController::connectSerialPort(const QString &portName, int baudRate) {
    m_serialPort.setPortName(portName);
    m_serialPort.setBaudRate(baudRate);
    m_serialPort.setDataBits(QSerialPort::Data8);
    m_serialPort.setParity(QSerialPort::NoParity);
    m_serialPort.setStopBits(QSerialPort::OneStop);

    if (m_serialPort.open(QIODevice::ReadWrite)) {
        qDebug() << "Serial Port" << portName << "opened successfully for Read/Write";
        connect(&m_serialPort, &QSerialPort::readyRead, this, &SerialController::readData);
    } else {
        qCritical() << "Error opening serial port:" << m_serialPort.errorString();
    }
}

void SerialController::readData() {
    m_readBuffer.append(m_serialPort.readAll());
    int sofIndex = m_readBuffer.indexOf((char)0xA5);
    while (sofIndex != -1) {

        // Loại bỏ dữ liệu rác trong gói trước tiên
        if (sofIndex > 0) {
            m_readBuffer.remove(0, sofIndex);
        }

        // Kiểm tra độ dài gói 8-byte
        if (m_readBuffer.length() >= FRAME_SIZE) {
            QByteArray packet = m_readBuffer.left(FRAME_SIZE);              // gói hoàn chỉnh đã nhận đc (từ 0xA5 -> 0x5A)
            if ((quint8)packet.at(FRAME_SIZE - 1) == 0x5A) {
                quint8 receivedChecksum = (quint8)packet.at(FRAME_SIZE - 2);
                quint8 calculatedChecksum = 0;
                for (int i = 0; i < FRAME_SIZE - 2; i++) {
                    calculatedChecksum ^= (quint8)packet.at(i);
                }
                if (receivedChecksum == calculatedChecksum) {
                    processDataPacket(packet);
                    m_readBuffer.remove(0, FRAME_SIZE);             // loại bỏ gói đã xử lý khỏi buffer
                } else {
                    qWarning() << "Checksum error. Dropping packet.";
                    m_readBuffer.remove(0, 1);                      // bỏ 1 byte và lấy lại SOF
                }
            } else {
                qWarning() << "EOF error. Resyncing...";
                m_readBuffer.remove(0, 1);                          // gói ko hợp lệ (lỗi EOF)
            }
        } else {
            break;                                                  // đã thấy SOF nhưng chưa đủ 8 byte -> tiếp tục chờ
        }
        sofIndex = m_readBuffer.indexOf((char)0xA5);
    }
}

void SerialController::handleError(QSerialPort::SerialPortError error) {
    if (error == QSerialPort::ResourceError) {
        qCritical() << "Critical Serial Port error:" << m_serialPort.errorString();
        m_serialPort.close();
    }
}

void SerialController::processDataPacket(const QByteArray &data) {
    quint8 id = (quint8)data.at(1);
    quint8 dataByte1 = (quint8)data.at(3);
    switch (id) {
    case ID_SEATBELT: {                     // 1 byte: 1 = ON, 2 = OFF
        bool seatbelt_warning = (dataByte1 == 1);
        emit seatbeltStatusChanged(seatbelt_warning);
        break;
    }
    case ID_BEAM: {                         // 1 byte: bit 0 = LOW, bit 1 = HIGH
        bool lowbeam_status = dataByte1 & 0x01;
        emit lowBeamStatusChanged(lowbeam_status);
        bool highbeam_status = (dataByte1 >> 1) & 0x01;
        emit highBeamStatusChanged(highbeam_status);
        break;
    }
    case ID_COOLANT: {                      // 1 byte: chứa giá trị nhiệt độ
        quint8 temp_val = dataByte1;
        bool coolant_warning = (temp_val >= 20);
        emit coolantErrorChanged(coolant_warning);
        break;
    }
    case ID_GEAR: {                         // 1 byte: chứa giá trị 1, 2, 3, 4
        QString gear_pos;
        switch (dataByte1) {
        case 1: gear_pos = "N"; break;
        case 2: gear_pos = "D"; break;
        case 3: gear_pos = "R"; break;
        case 4: gear_pos = "P"; break;
        default: gear_pos = "-";
        }
        emit gearPositionChanged(gear_pos);
        break;
    }
    case ID_SOC: {
        quint8 soc_val = dataByte1;
        emit socStatusChanged(soc_val);
        break;
    }
    default:
        qWarning() << "Received unknown message ID:" << id;
        break;
    }
}
