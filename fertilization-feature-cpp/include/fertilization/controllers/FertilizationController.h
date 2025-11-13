#ifndef FERTILIZATION_FERTILIZATION_CONTROLLER_H
#define FERTILIZATION_FERTILIZATION_CONTROLLER_H

#include "managers/FieldDataManager.h"
#include "engines/GeofencingEngine.h"
#include "controllers/SectionController.h"
#include "controllers/ApplicationLogger.h"
#include <thread>
#include <atomic>
#include <memory>
#include <chrono>

namespace fertilization {

/**
 * FertilizationController
 *
 * Main orchestrator for the fertilization feature.
 * Runs the control loop that monitors GPS, checks zones,
 * controls sections, and logs application.
 */
class FertilizationController {
public:
    FertilizationController();
    ~FertilizationController();

    // Initialize all components
    bool initialize(const std::string& boundaryFile,
                   const std::string& waterFile);

    // Start the control loop
    bool start();

    // Stop the control loop
    void stop();

    // Check if running
    bool isRunning() const;

    // Start logging session
    bool startLogging(const std::string& sessionId,
                     const std::string& operatorName,
                     const std::string& productName,
                     double applicationRate);

    // Stop logging and export map
    bool stopLogging(const std::string& outputPath);

    // Manual GPS update (for testing/simulation)
    void updateGPS(const GeoPoint& position, double heading);

    // Configuration
    void setControlLoopFrequency(int hz); // Default: 10 Hz (100ms)
    void setLoggingInterval(int seconds);  // Default: 1 second

    // Get components (for monitoring/debugging)
    std::shared_ptr<FieldDataManager> getFieldDataManager() const;
    std::shared_ptr<GeofencingEngine> getGeofencingEngine() const;
    std::shared_ptr<SectionController> getSectionController() const;
    std::shared_ptr<ApplicationLogger> getApplicationLogger() const;

    // Statistics
    uint64_t getLoopCount() const;
    double getAverageLoopTime() const;
    std::chrono::steady_clock::time_point getStartTime() const;

private:
    // Core components
    std::shared_ptr<FieldDataManager> fieldDataManager;
    std::shared_ptr<GeofencingEngine> geofencingEngine;
    std::shared_ptr<SectionController> sectionController;
    std::shared_ptr<ApplicationLogger> applicationLogger;

    // Control loop
    std::thread controlThread;
    std::atomic<bool> running;

    // Configuration
    int controlLoopHz;        // Control loop frequency
    int loggingIntervalSec;   // How often to log application points

    // State
    GeoPoint currentGPS;
    double currentHeading;
    std::chrono::steady_clock::time_point lastLogTime;
    std::chrono::steady_clock::time_point startTime;

    // Statistics
    uint64_t loopCount;
    double totalLoopTime;

    // Main control loop
    void controlLoop();

    // Control loop steps
    void updatePosition();
    void checkZones();
    void controlSections();
    void logApplication();

    // Get current GPS (from NEVONEX SDK or simulation)
    GeoPoint getGPSPosition();
    double getGPSHeading();
};

} // namespace fertilization

#endif // FERTILIZATION_FERTILIZATION_CONTROLLER_H
