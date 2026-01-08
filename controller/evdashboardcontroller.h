#ifndef EVDASHBOARDCONTROLLER_H
#define EVDASHBOARDCONTROLLER_H

#include <QObject>
#include <QTimer>
#include <QVector>

/**
 * @brief The EVDashboardController class manages the electric vehicle dashboard data
 * 
 * This controller simulates an EV dashboard with dynamic data updates including:
 * - Current speed and acceleration
 * - Battery level and charging status
 * - Driving range, consumption, and capacity
 * - Gear selection (N, D, R, B)
 * - Various status indicators (lights, AC, seatbelt, battery warning, etc.)
 */
class EVDashboardController : public QObject
{
    Q_OBJECT
    
    // Vehicle speed properties
    Q_PROPERTY(double currentSpeed READ currentSpeed NOTIFY currentSpeedChanged)
    
    // Battery properties
    Q_PROPERTY(int batteryLevel READ batteryLevel NOTIFY batteryLevelChanged)
    Q_PROPERTY(bool isCharging READ isCharging NOTIFY isChargingChanged)
    Q_PROPERTY(QString batteryFill READ batteryFill NOTIFY batteryFillChanged FINAL)
    
    // Driving information properties
    Q_PROPERTY(double remainingRange READ remainingRange NOTIFY remainingRangeChanged)
    Q_PROPERTY(double averageConsumption READ averageConsumption NOTIFY averageConsumptionChanged)
    Q_PROPERTY(double fullCapacity READ fullCapacity NOTIFY fullCapacityChanged)
    
    // Gear properties
    Q_PROPERTY(QString currentGear READ currentGear WRITE setCurrentGear NOTIFY currentGearChanged)
    
    // Status indicators (each as a boolean property)
    Q_PROPERTY(bool handbrakeWarning READ handbrakeWarning NOTIFY handbrakeWarningChanged)
    Q_PROPERTY(bool absWarning READ absWarning NOTIFY absWarningChanged)
    Q_PROPERTY(bool lowBeamOn READ lowBeamOn WRITE setLowBeamOn NOTIFY lowBeamOnChanged)
    Q_PROPERTY(bool highBeamOn READ highBeamOn WRITE setHighBeamOn NOTIFY highBeamOnChanged)
    Q_PROPERTY(bool seatbeltWarning READ seatbeltWarning WRITE setSeatbeltWarning NOTIFY seatbeltWarningChanged)
    Q_PROPERTY(bool batteryWarning READ batteryWarning NOTIFY batteryWarningChanged)
    Q_PROPERTY(bool coolantWarning READ coolantWarning WRITE setCoolantWarning NOTIFY coolantWarningChanged)

public:
    explicit EVDashboardController(QObject *parent = nullptr);
    
    // Getter methods for all properties
    double currentSpeed() const { return m_currentSpeed; }
    int batteryLevel() const { return m_batteryLevel; }
    bool isCharging() const { return m_isCharging; }
    QString batteryFill() const { return m_batteryFill; }
    double remainingRange() const { return m_remainingRange; }
    double averageConsumption() const { return m_averageConsumption; }
    double fullCapacity() const { return m_fullCapacity; }
    QString currentGear() const { return m_currentGear; }
    
    // Status indicator getters
    bool handbrakeWarning() const { return m_handbrakeWarning; }
    bool absWarning() const { return m_absWarning; }
    bool lowBeamOn() const { return m_lowBeamOn; }
    bool highBeamOn() const { return m_highBeamOn; }
    bool seatbeltWarning() const { return m_seatbeltWarning; }
    bool batteryWarning() const { return m_batteryWarning; }
    bool coolantWarning() const { return m_coolantWarning; }

    void setSeatbeltWarning(bool warning);
    void setLowBeamOn(bool isOn);
    void setHighBeamOn(bool isOn);
    void setCoolantWarning(bool isError);
    void setCurrentGear(const QString &gear);

    Q_INVOKABLE void updateSeatbeltWarning(bool isOn);
    
    // PERFORMANCE OPTIMIZATION: QML logic offloaded to C++
    // These Q_INVOKABLE methods reduce QML processing overhead on embedded hardware
    // by performing all icon-related calculations in compiled C++ code
    
    /**
     * @brief Get icon source path for a specific status indicator index
     * @param index Status indicator index (0-6)
     * @return QString Icon resource path
     * 
     * OPTIMIZATION: Precomputed paths avoid QML switch statements
     */
    Q_INVOKABLE QString getIconSource(int index) const;
    
    /**
     * @brief Get icon color for a specific status indicator when enabled
     * @param index Status indicator index (0-6)
     * @return QString Color code (hex format)
     * 
     * OPTIMIZATION: Precomputed colors reduce QML property evaluation overhead
     */
    Q_INVOKABLE QString getIconColor(int index) const;
    
    /**
     * @brief Get icon opacity for a specific status indicator
     * @param index Status indicator index (0-6)
     * @return qreal Opacity value (0.3 for disabled, 1.0 for enabled)
     * 
     * OPTIMIZATION: Direct C++ calculation is faster than QML ternary operations
     */
    Q_INVOKABLE qreal getIconOpacity(int index) const;
    
    /**
     * @brief Check if icon is enabled/visible for a specific status indicator
     * @param index Status indicator index (0-6)
     * @return bool True if icon should be visible/enabled
     * 
     * OPTIMIZATION: Boolean lookup in C++ is more efficient than QML switch
     */
    Q_INVOKABLE bool isIconEnabled(int index) const;
    
    /**
     * @brief Check if circle highlight should be shown for a specific icon
     * @param index Status indicator index (0-6)
     * @return bool True if circle highlight should be visible
     * 
     * OPTIMIZATION: Reduces QML conditional logic for embedded performance
     */
    Q_INVOKABLE bool showCircleHighlight(int index) const;
    
    /**
     * @brief Get circle highlight color for a specific icon
     * @param index Status indicator index (0-6)
     * @return QString Circle fill color (semi-transparent hex format)
     * 
     * OPTIMIZATION: Precomputed colors for circle highlights
     */
    Q_INVOKABLE QString getCircleColor(int index) const;
    
    /**
     * @brief Get circle highlight border color for a specific icon
     * @param index Status indicator index (0-6)
     * @return QString Circle border color (hex format)
     * 
     * OPTIMIZATION: Precomputed border colors eliminate QML calculations
     */
    Q_INVOKABLE QString getCircleBorderColor(int index) const;

    Q_INVOKABLE void updateLowBeam(bool isOn);
    Q_INVOKABLE void updateHighBeam(bool isOn);
    Q_INVOKABLE void updateCoolantError(bool isError);
    Q_INVOKABLE void updateCurrentGear(const QString &gear);
    Q_INVOKABLE void updateBatteryLevel(int soc);

signals:
    // Signals emitted when properties change
    void currentSpeedChanged();
    void batteryLevelChanged();
    void isChargingChanged();
    void batteryFillChanged();
    void remainingRangeChanged();
    void averageConsumptionChanged();
    void fullCapacityChanged();
    void currentGearChanged();
    
    // Status indicator signals
    void handbrakeWarningChanged();
    void absWarningChanged();
    void lowBeamOnChanged();
    void highBeamOnChanged();
    void seatbeltWarningChanged();
    void batteryWarningChanged();
    void coolantWarningChanged();

private slots:
    /**
     * @brief Updates the simulated vehicle data periodically
     * 
     * This slot is called by m_updateTimer to simulate realistic changes in:
     * - Speed variations (acceleration/deceleration)
     * - Battery level changes (discharge during driving, charge when stopped)
     * - Driving range calculations based on battery and consumption
     * - Random status indicator changes for demonstration
     */
    void updateSimulatedData();

private:
    // Timer for periodic data updates
    QTimer *m_updateTimer;
    
    // Vehicle state variables
    double m_currentSpeed;           // Current speed in km/h
    int m_batteryLevel;              // Battery percentage (0-100)
    bool m_isCharging;               // Charging status
    QString m_batteryFill;           // Battery bar fill color based on level
    double m_remainingRange;         // Remaining range in km
    double m_averageConsumption;     // Average consumption in Wh/km
    double m_fullCapacity;           // Full battery capacity in kWh
    QString m_currentGear;           // Current gear: "N", "D", "R", or "B"
    
    // Status indicator states
    bool m_handbrakeWarning;         // Handbrake engaged warning
    bool m_absWarning;               // ABS system warning
    bool m_lowBeamOn;                // Low beam lights status
    bool m_highBeamOn;               // High beam lights status
    bool m_seatbeltWarning;          // Seatbelt not fastened warning
    bool m_batteryWarning;           // Battery system warning
    bool m_coolantWarning;           // Coolant temperature warning
    
    // Helper variables for simulation
    double m_targetSpeed;            // Target speed for smooth acceleration
    int m_simulationStep;            // Counter for simulation steps
};

#endif // EVDASHBOARDCONTROLLER_H
