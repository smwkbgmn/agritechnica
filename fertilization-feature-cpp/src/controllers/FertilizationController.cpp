#include "controllers/FertilizationController.h"
#include <iostream>
#include <thread>

namespace fertilization {

FertilizationController::FertilizationController()
    : running(false),
      controlLoopHz(10),
      loggingIntervalSec(1),
      currentGPS(0.0, 0.0),
      currentHeading(0.0),
      loopCount(0),
      totalLoopTime(0.0) {

    // Create components
    fieldDataManager = std::make_shared<FieldDataManager>();
    geofencingEngine = std::make_shared<GeofencingEngine>(fieldDataManager);
    sectionController = std::make_shared<SectionController>();
    applicationLogger = std::make_shared<ApplicationLogger>();
}

FertilizationController::~FertilizationController() {
    stop();
}

bool FertilizationController::initialize(const std::string& boundaryFile,
                                        const std::string& waterFile) {
    std::cout << "Initializing FertilizationController..." << std::endl;

    // Load field data
    if (!fieldDataManager->loadFieldBoundaries(boundaryFile)) {
        std::cerr << "Error: Failed to load field boundaries" << std::endl;
        return false;
    }

    if (!fieldDataManager->loadWaterBodies(waterFile)) {
        std::cerr << "Error: Failed to load water bodies" << std::endl;
        return false;
    }

    // Calculate protected zones
    fieldDataManager->calculateProtectedZones();

    // Initialize section controller
    if (!sectionController->initialize()) {
        std::cerr << "Error: Failed to initialize section controller" << std::endl;
        return false;
    }

    // Configure sections (8 sections, 24m total width)
    geofencingEngine->configureSections(8, 24.0);
    sectionController->configure(8);

    std::cout << "FertilizationController initialized successfully" << std::endl;
    std::cout << "  Field boundaries: " << fieldDataManager->getFieldBoundaries().size() << std::endl;
    std::cout << "  Water bodies: " << fieldDataManager->getWaterBodyCount() << std::endl;
    std::cout << "  Protected zones: " << fieldDataManager->getProtectedZoneCount() << std::endl;
    std::cout << "  Sections: " << sectionController->getSectionCount() << std::endl;

    return true;
}

bool FertilizationController::start() {
    if (running) {
        std::cerr << "Warning: Controller already running" << std::endl;
        return false;
    }

    std::cout << "Starting FertilizationController..." << std::endl;

    running = true;
    startTime = std::chrono::steady_clock::now();
    lastLogTime = startTime;

    // Start control loop in separate thread
    controlThread = std::thread(&FertilizationController::controlLoop, this);

    std::cout << "FertilizationController started (frequency: " << controlLoopHz << " Hz)" << std::endl;

    return true;
}

void FertilizationController::stop() {
    if (!running) {
        return;
    }

    std::cout << "Stopping FertilizationController..." << std::endl;

    running = false;

    // Wait for control thread to finish
    if (controlThread.joinable()) {
        controlThread.join();
    }

    // Emergency stop all sections
    sectionController->stopAll();

    std::cout << "FertilizationController stopped" << std::endl;
    std::cout << "  Total loops: " << loopCount << std::endl;
    std::cout << "  Average loop time: " << (totalLoopTime / loopCount) << " ms" << std::endl;
}

bool FertilizationController::isRunning() const {
    return running;
}

bool FertilizationController::startLogging(const std::string& sessionId,
                                           const std::string& operatorName,
                                           const std::string& productName,
                                           double applicationRate) {
    return applicationLogger->startSession(sessionId, operatorName, productName, applicationRate);
}

bool FertilizationController::stopLogging(const std::string& outputPath) {
    if (!applicationLogger->endSession()) {
        return false;
    }

    // Export as-applied map
    if (!applicationLogger->exportToGeoJson(outputPath)) {
        return false;
    }

    // Also export CSV
    std::string csvPath = outputPath.substr(0, outputPath.find_last_of('.')) + ".csv";
    applicationLogger->exportToCsv(csvPath);

    return true;
}

void FertilizationController::updateGPS(const GeoPoint& position, double heading) {
    currentGPS = position;
    currentHeading = heading;
}

void FertilizationController::controlLoop() {
    auto cycleTime = std::chrono::milliseconds(1000 / controlLoopHz);

    while (running) {
        auto loopStart = std::chrono::steady_clock::now();

        // Execute control loop steps
        updatePosition();
        checkZones();
        controlSections();
        logApplication();

        loopCount++;

        auto loopEnd = std::chrono::steady_clock::now();
        auto loopDuration = std::chrono::duration_cast<std::chrono::milliseconds>(loopEnd - loopStart);
        totalLoopTime += loopDuration.count();

        // Sleep for remaining cycle time
        if (loopDuration < cycleTime) {
            std::this_thread::sleep_for(cycleTime - loopDuration);
        } else {
            std::cerr << "Warning: Control loop overrun: " << loopDuration.count()
                      << " ms (target: " << cycleTime.count() << " ms)" << std::endl;
        }
    }
}

void FertilizationController::updatePosition() {
    // Get current GPS position and heading
    currentGPS = getGPSPosition();
    currentHeading = getGPSHeading();

    // Update geofencing engine with current position
    geofencingEngine->updatePosition(currentGPS, currentHeading);

    // Calculate all section positions
    geofencingEngine->calculateSectionPositions();
}

void FertilizationController::checkZones() {
    // Geofencing engine already checked zones during calculateSectionPositions()
    // We can get the results here for monitoring

    auto zones = geofencingEngine->checkSections();

    // Check for warnings
    if (geofencingEngine->isAnyWarningActive()) {
        static auto lastWarningTime = std::chrono::steady_clock::now();
        auto now = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - lastWarningTime);

        // Warn every 5 seconds to avoid spam
        if (elapsed.count() >= 5) {
            std::cout << "⚠️  WARNING: Working on steep slope or near water body!" << std::endl;
            lastWarningTime = now;
        }
    }
}

void FertilizationController::controlSections() {
    // Apply section states based on zones
    sectionController->applySectionStates(geofencingEngine->getSections());

    // Update section active states from controller
    auto states = sectionController->getCurrentStates();
    for (auto& section : geofencingEngine->getSections()) {
        section.isActive = states[section.id];
    }
}

void FertilizationController::logApplication() {
    // Log application at specified interval
    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - lastLogTime);

    if (elapsed.count() >= loggingIntervalSec) {
        applicationLogger->logApplication(currentGPS, geofencingEngine->getSections());
        lastLogTime = now;
    }
}

GeoPoint FertilizationController::getGPSPosition() {
    // TODO: Replace with actual NEVONEX GPS provider
    // Example:
    // auto gpsProvider = getGPSProvider();
    // return gpsProvider->getCurrentPosition();

    // For now, return the manually set position (for simulation)
    return currentGPS;
}

double FertilizationController::getGPSHeading() {
    // TODO: Replace with actual NEVONEX GPS provider
    // Example:
    // auto gpsProvider = getGPSProvider();
    // return gpsProvider->getCurrentHeading();

    // For now, return the manually set heading (for simulation)
    return currentHeading;
}

void FertilizationController::setControlLoopFrequency(int hz) {
    controlLoopHz = hz;
}

void FertilizationController::setLoggingInterval(int seconds) {
    loggingIntervalSec = seconds;
}

std::shared_ptr<FieldDataManager> FertilizationController::getFieldDataManager() const {
    return fieldDataManager;
}

std::shared_ptr<GeofencingEngine> FertilizationController::getGeofencingEngine() const {
    return geofencingEngine;
}

std::shared_ptr<SectionController> FertilizationController::getSectionController() const {
    return sectionController;
}

std::shared_ptr<ApplicationLogger> FertilizationController::getApplicationLogger() const {
    return applicationLogger;
}

uint64_t FertilizationController::getLoopCount() const {
    return loopCount;
}

double FertilizationController::getAverageLoopTime() const {
    return loopCount > 0 ? totalLoopTime / loopCount : 0.0;
}

std::chrono::steady_clock::time_point FertilizationController::getStartTime() const {
    return startTime;
}

} // namespace fertilization
