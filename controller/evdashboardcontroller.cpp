#include "evdashboardcontroller.h"
#include <QRandomGenerator>
#include <QDebug>

/**
 * @brief Constructor initializes the EV dashboard with default values and starts simulation
 * 
 * Sets up initial vehicle state:
 * - Speed: 0 km/h (vehicle stopped)
 * - Battery: 65% charged
 * - Gear: Neutral (N)
 * - Various status indicators in safe/off state
 * 
 * Starts a timer that updates the simulated data every 500ms for realistic animations
 */
EVDashboardController::EVDashboardController(QObject *parent)
    : QObject(parent)
    , m_updateTimer(new QTimer(this))
    , m_currentSpeed(0.0)
    , m_batteryLevel(65)
    , m_isCharging(false)
    , m_batteryFill("#66ffa6")
    , m_remainingRange(120.0)
    , m_averageConsumption(168.0)
    , m_fullCapacity(35.5)
    , m_currentGear("N")
    , m_handbrakeWarning(true)
    , m_absWarning(false)
    , m_lowBeamOn(false)
    , m_highBeamOn(false)
    , m_seatbeltWarning(true)
    , m_batteryWarning(false)
    , m_coolantWarning(false)
    , m_targetSpeed(0.0)
    , m_simulationStep(0)
{
    // Connect timer to update slot - updates every 500ms for smooth animations
    connect(m_updateTimer, &QTimer::timeout, this, &EVDashboardController::updateSimulatedData);
    
    // Start the simulation timer
    m_updateTimer->start(500);
    
    qDebug() << "EVDashboardController initialized with simulation active";
}

/**
 * @brief Simulates realistic vehicle behavior with changing data
 * 
 * This method implements a simple simulation that cycles through different driving scenarios:
 * 
 * Steps 0-20: Vehicle starting up and accelerating
 * - Gear changes from N -> D
 * - Speed gradually increases
 * - Battery starts discharging
 * - Handbrake warning clears
 * - Lights turn on
 * 
 * Steps 20-40: Cruising at moderate speed
 * - Speed varies around 60 km/h
 * - Battery slowly discharges
 * - Range decreases
 * - May use B (brake mode) for regenerative braking
 * 
 * Steps 40-60: Slowing down and stopping
 * - Speed decreases to 0
 * - Gear changes through B -> N
 * - Charging begins when stopped
 * - Some warnings may activate
 * 
 * Steps 60+: Reset cycle
 */
void EVDashboardController::updateSimulatedData()
{
    m_simulationStep++;
    
    // === SPEED SIMULATION ===
    // Create realistic acceleration/deceleration patterns
    if (m_simulationStep < 20) {
        // Accelerating phase: 0 -> 60 km/h
        m_targetSpeed = m_simulationStep * 3.0; // Gradual acceleration
    } else if (m_simulationStep < 40) {
        // Cruising phase: maintain ~60 km/h with small variations
        m_targetSpeed = 60.0 + QRandomGenerator::global()->bounded(-5, 5);
    } else if (m_simulationStep < 60) {
        // Decelerating phase: 60 -> 0 km/h
        m_targetSpeed = 60.0 - (m_simulationStep - 40) * 3.0;
        if (m_targetSpeed < 0) m_targetSpeed = 0;
    } else {
        // Reset simulation cycle
        m_simulationStep = 0;
        m_targetSpeed = 0;
    }
    
    // Smooth speed transition (simulates realistic acceleration)
    if (m_currentSpeed < m_targetSpeed) {
        m_currentSpeed += 2.0; // Accelerate
    } else if (m_currentSpeed > m_targetSpeed) {
        m_currentSpeed -= 2.0; // Decelerate
    }
    
    // Clamp speed to valid range
    if (m_currentSpeed < 0) m_currentSpeed = 0;
    if (m_currentSpeed > 120) m_currentSpeed = 120;
    
    emit currentSpeedChanged();
    
    // === GEAR SIMULATION ===
    // Automatically shift gears based on speed and driving state
    // N = Neutral (stopped), D = Drive (moving forward), 
    // R = Reverse (not used in this simulation), B = Brake/regenerative mode
    QString newGear = m_currentGear;
    
    if (m_currentSpeed == 0 && m_simulationStep > 50) {
        newGear = "N"; // Neutral when stopped at end of cycle
    } else if (m_currentSpeed == 0 && m_simulationStep < 10) {
        newGear = "N"; // Neutral at start
    } else if (m_currentSpeed > 0 && m_simulationStep < 40) {
        newGear = "D"; // Drive when moving forward in acceleration/cruising phase
    } else if (m_simulationStep >= 40 && m_currentSpeed > 10) {
        newGear = "B"; // Brake/regenerative mode when slowing down
    } else if (m_currentSpeed <= 10 && m_currentSpeed > 0) {
        newGear = "N"; // Neutral when almost stopped
    }
    
    if (newGear != m_currentGear) {
        m_currentGear = newGear;
        emit currentGearChanged();
    }
    
    // === BATTERY SIMULATION ===
    // Battery drains when driving, charges when stopped in neutral
    if (m_currentSpeed > 0) {
        // Discharge battery while driving (slower discharge at lower speeds)
        // In B (brake) mode, simulate regenerative braking with slower discharge
        int dischargeRate = (m_currentGear == "B") ? 6 : 4; // B mode discharges slower
        if (m_simulationStep % dischargeRate == 0 && m_batteryLevel > 0) {
            m_batteryLevel--;
            emit batteryLevelChanged();
        }
        m_isCharging = false;
    } else if (m_currentGear == "N" && m_simulationStep > 50) {
        // Charge battery when stopped in neutral
        if (m_batteryLevel < 100) {
            m_batteryLevel++;
            emit batteryLevelChanged();
        }
        m_isCharging = true;
    } else {
        m_isCharging = false;
    }
    
    emit isChargingChanged();
    
    // === BATTERY FILL COLOR UPDATE ===
    // Update battery bar fill color based on battery level
    // Critical: < 20% -> Red (#ff8a80)
    // Low: 20-49% -> Yellow (#fff176)
    // Normal: >= 50% -> Green (#66ffa6)
    QString newBatteryFill;
    if (m_batteryLevel < 20) {
        newBatteryFill = "#ff8a80";  // Red for critical battery
    } else if (m_batteryLevel < 50) {
        newBatteryFill = "#fff176";  // Yellow for low battery
    } else {
        newBatteryFill = "#66ffa6";  // Green for normal battery
    }
    
    // Only emit signal if color actually changed
    if (newBatteryFill != m_batteryFill) {
        m_batteryFill = newBatteryFill;
        emit batteryFillChanged();
    }
    
    // === DRIVING RANGE SIMULATION ===
    // Calculate remaining range based on battery level and average consumption
    // Formula: Range (km) = Battery (kWh) * 100 / Consumption (Wh/km)
    m_remainingRange = (m_fullCapacity * m_batteryLevel / 100.0) * 1000.0 / m_averageConsumption;
    emit remainingRangeChanged();
    
    // Simulate slight variations in consumption based on driving style
    if (m_currentSpeed > 60) {
        // Higher consumption at higher speeds
        m_averageConsumption = 180.0 + QRandomGenerator::global()->bounded(-5, 5);
    } else if (m_currentSpeed > 30) {
        // Moderate consumption
        m_averageConsumption = 168.0 + QRandomGenerator::global()->bounded(-3, 3);
    } else if (m_currentSpeed > 0) {
        // Lower consumption at low speeds
        m_averageConsumption = 150.0 + QRandomGenerator::global()->bounded(-5, 5);
    }
    emit averageConsumptionChanged();
    
    // === STATUS INDICATORS SIMULATION ===
    // Handbrake warning: ON when stopped in Neutral, OFF when driving
    bool newHandbrake = (m_currentGear == "N" && m_currentSpeed == 0);
    if (newHandbrake != m_handbrakeWarning) {
        m_handbrakeWarning = newHandbrake;
        emit handbrakeWarningChanged();
    }
    
    // Seatbelt warning: ON at start, OFF after a few seconds
    if (m_simulationStep == 5 && m_seatbeltWarning) {
        m_seatbeltWarning = false;
        emit seatbeltWarningChanged();
    } else if (m_simulationStep == 0) {
        m_seatbeltWarning = true;
        emit seatbeltWarningChanged();
    }
    
    // Low beam lights: ON when driving, OFF when parked
    bool newLowBeam = (m_currentSpeed > 0);
    if (newLowBeam != m_lowBeamOn) {
        m_lowBeamOn = newLowBeam;
        emit lowBeamOnChanged();
    }
    
    // High beam lights: ON at high speeds (simulating highway driving)
    bool newHighBeam = (m_currentSpeed > 70);
    if (newHighBeam != m_highBeamOn) {
        m_highBeamOn = newHighBeam;
        emit highBeamOnChanged();
    }
    
    // Battery warning: ON when battery is critically low (< 15%)
    bool newBatteryWarning = (m_batteryLevel < 15);
    if (newBatteryWarning != m_batteryWarning) {
        m_batteryWarning = newBatteryWarning;
        emit batteryWarningChanged();
    }
    
    // ABS warning: Randomly activate during hard braking (simulated)
    if (m_currentSpeed > m_targetSpeed + 10) {
        // Hard braking detected
        if (!m_absWarning) {
            m_absWarning = true;
            emit absWarningChanged();
        }
    } else {
        if (m_absWarning) {
            m_absWarning = false;
            emit absWarningChanged();
        }
    }
    
    // Coolant warning: Randomly activate (rare event simulation)
    if (m_simulationStep % 100 == 50) {
        m_coolantWarning = !m_coolantWarning;
        emit coolantWarningChanged();
    }
}
