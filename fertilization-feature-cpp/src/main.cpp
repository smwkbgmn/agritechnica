#include "controllers/FertilizationController.h"
#include "utils/Logger.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <cmath>

using namespace fertilization;

// Simulate GPS trajectory through a field
void simulateFieldTraversal(FertilizationController& controller) {
    std::cout << "\n=== Starting Field Traversal Simulation ===" << std::endl;

    // Define a test field with a simulated water body
    // Field center: approximately (51.5, 7.5) - example coordinates in Germany
    double startLat = 51.500;
    double startLon = 7.500;

    // Simulate tractor moving in straight lines (typical field pattern)
    double heading = 0.0; // North
    double speed = 5.0;   // m/s (typical tractor speed)
    double deltaLat = (speed / 111000.0); // Convert m/s to degrees/s (approx)
    double deltaLon = deltaLat / std::cos(startLat * M_PI / 180.0);

    int steps = 100;
    int passCount = 0;

    for (int pass = 0; pass < 5; pass++) {
        passCount++;
        std::cout << "\nPass " << passCount << " - Heading: " << heading << "°" << std::endl;

        double currentLat = startLat + (pass * 0.0003); // Offset each pass by ~30m
        double currentLon = startLon;

        for (int step = 0; step < steps; step++) {
            // Update position
            currentLon += deltaLon * std::cos(heading * M_PI / 180.0);
            currentLat += deltaLat * std::sin(heading * M_PI / 180.0);

            GeoPoint position(currentLat, currentLon);
            controller.updateGPS(position, heading);

            // Print status every 20 steps
            if (step % 20 == 0) {
                auto geofencing = controller.getGeofencingEngine();
                auto sectionController = controller.getSectionController();

                std::cout << "  Step " << step << ": "
                          << position.toString()
                          << " | Active sections: " << sectionController->getActiveCount() << "/8"
                          << std::endl;

                // Show section states
                for (const auto& section : geofencing->getSections()) {
                    if (!section.isActive && section.currentZone != ZoneType::SAFE) {
                        std::cout << "    ⚠️  Section " << section.id
                                  << " OFF - Zone: " << zoneTypeToString(section.currentZone)
                                  << std::endl;
                    }
                }
            }

            // Simulate control loop timing (10 Hz)
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }

        // Reverse heading for next pass
        heading = (heading + 180.0);
        if (heading >= 360.0) heading -= 360.0;
    }

    std::cout << "\n=== Field Traversal Complete ===" << std::endl;
}

int main(int argc, char* argv[]) {
    std::cout << R"(
    ╔═══════════════════════════════════════════════════════════╗
    ║   NEVONEX Fertilization Feature - C++ Implementation     ║
    ║   Intelligent Section Control with Geofencing            ║
    ╚═══════════════════════════════════════════════════════════╝
    )" << std::endl;

    // Initialize logger
    std::cout << "Initializing logger..." << std::endl;
    Logger::getInstance().initialize("fertilization.log", Logger::Level::INFO);
    std::cout << "Logger initialized" << std::endl;
    LOG_INFO("Application started");
    std::cout << "Creating controller..." << std::endl;

    // Create controller
    FertilizationController controller;
    std::cout << "Controller created" << std::endl;

    // Paths to field data (relative to build directory)
    std::string boundaryFile = "../data/field_boundary.geojson";
    std::string waterFile = "../data/water_bodies.geojson";

    // Check if data files exist
    std::cout << "Loading field data..." << std::endl;
    if (!controller.initialize(boundaryFile, waterFile)) {
        std::cerr << "\n⚠️  Error: Could not load field data files!" << std::endl;
        std::cerr << "Expected files:" << std::endl;
        std::cerr << "  - " << boundaryFile << std::endl;
        std::cerr << "  - " << waterFile << std::endl;
        std::cerr << "\nPlease create sample data files or provide field data from Feldatlas." << std::endl;
        std::cerr << "See data/README.md for instructions." << std::endl;

        LOG_ERROR("Failed to initialize controller - missing data files");
        return 1;
    }

    // Start application logging
    std::string sessionId = "test_session_001";
    std::string operatorName = "Test Operator";
    std::string productName = "NPK Fertilizer";
    double applicationRate = 150.0; // kg/ha

    controller.startLogging(sessionId, operatorName, productName, applicationRate);

    // Start controller
    if (!controller.start()) {
        std::cerr << "Error: Failed to start controller" << std::endl;
        LOG_ERROR("Failed to start controller");
        return 1;
    }

    std::cout << "\n✓ Controller started successfully" << std::endl;
    std::cout << "  Control loop frequency: 10 Hz" << std::endl;
    std::cout << "  Logging interval: 1 second" << std::endl;

    // Run simulation
    std::cout << "\nStarting simulation mode..." << std::endl;
    std::cout << "(In production, GPS data would come from NEVONEX GPS provider)" << std::endl;

    // Simulate field work
    simulateFieldTraversal(controller);

    // Stop controller and logging
    std::cout << "\nStopping controller..." << std::endl;
    controller.stop();

    // Export as-applied map
    std::string outputPath = "../output/as_applied_map.geojson";
    std::cout << "\nExporting as-applied map..." << std::endl;
    if (controller.stopLogging(outputPath)) {
        std::cout << "✓ As-applied map exported to: " << outputPath << std::endl;
    } else {
        std::cerr << "⚠️  Warning: Could not export as-applied map" << std::endl;
    }

    // Print statistics
    auto logger = controller.getApplicationLogger();
    std::cout << "\n=== Session Statistics ===" << std::endl;
    std::cout << "  Session ID: " << sessionId << std::endl;
    std::cout << "  Points logged: " << logger->getPointCount() << std::endl;
    std::cout << "  Total area: " << logger->getTotalArea() << " ha" << std::endl;
    std::cout << "  Control loops executed: " << controller.getLoopCount() << std::endl;
    std::cout << "  Average loop time: " << controller.getAverageLoopTime() << " ms" << std::endl;

    LOG_INFO("Application completed successfully");
    Logger::getInstance().close();

    std::cout << "\n✓ Application completed successfully" << std::endl;

    return 0;
}
