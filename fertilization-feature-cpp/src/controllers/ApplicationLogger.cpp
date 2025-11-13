#include "controllers/ApplicationLogger.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <ctime>

namespace fertilization {

ApplicationLogger::ApplicationLogger()
    : nominalRate(0.0),
      sessionActive(false),
      sessionStartTime(0),
      sessionEndTime(0) {}

ApplicationLogger::~ApplicationLogger() {
    if (sessionActive) {
        endSession();
    }
}

bool ApplicationLogger::startSession(const std::string& id,
                                     const std::string& opName,
                                     const std::string& prodName,
                                     double rate) {
    if (sessionActive) {
        std::cerr << "Warning: Session already active. Ending previous session." << std::endl;
        endSession();
    }

    sessionId = id;
    operatorName = opName;
    productName = prodName;
    nominalRate = rate;
    sessionActive = true;
    sessionStartTime = std::time(nullptr);

    applicationPoints.clear();

    std::cout << "Application logging session started:" << std::endl;
    std::cout << "  Session ID: " << sessionId << std::endl;
    std::cout << "  Operator: " << operatorName << std::endl;
    std::cout << "  Product: " << productName << std::endl;
    std::cout << "  Rate: " << nominalRate << " kg/ha" << std::endl;

    return true;
}

void ApplicationLogger::logApplication(const GeoPoint& position,
                                       const std::vector<Section>& sections) {
    if (!sessionActive) {
        std::cerr << "Warning: Cannot log application - no active session" << std::endl;
        return;
    }

    // Get active sections
    std::vector<int> activeSections = getActiveSectionIds(sections);

    // Only log if at least one section is active
    if (!activeSections.empty()) {
        ApplicationPoint point(position, nominalRate, activeSections);
        point.timestamp = std::time(nullptr);
        applicationPoints.push_back(point);
    }
}

bool ApplicationLogger::endSession() {
    if (!sessionActive) {
        std::cerr << "Warning: No active session to end" << std::endl;
        return false;
    }

    sessionEndTime = std::time(nullptr);
    sessionActive = false;

    std::cout << "Application logging session ended:" << std::endl;
    std::cout << "  Session ID: " << sessionId << std::endl;
    std::cout << "  Points logged: " << applicationPoints.size() << std::endl;
    std::cout << "  Duration: " << (sessionEndTime - sessionStartTime) << " seconds" << std::endl;

    return true;
}

std::string ApplicationLogger::generateAsAppliedMap() const {
    std::ostringstream json;

    json << "{\n";
    json << "  \"type\": \"FeatureCollection\",\n";
    json << "  \"properties\": {\n";
    json << "    \"sessionId\": \"" << sessionId << "\",\n";
    json << "    \"operator\": \"" << operatorName << "\",\n";
    json << "    \"product\": \"" << productName << "\",\n";
    json << "    \"nominalRate\": " << nominalRate << ",\n";
    json << "    \"unit\": \"kg/ha\",\n";

    // Format timestamps
    char startBuffer[80], endBuffer[80];
    std::tm* startTime = std::gmtime(&sessionStartTime);
    std::tm* endTime = std::gmtime(&sessionEndTime);
    std::strftime(startBuffer, sizeof(startBuffer), "%Y-%m-%dT%H:%M:%SZ", startTime);
    std::strftime(endBuffer, sizeof(endBuffer), "%Y-%m-%dT%H:%M:%SZ", endTime);

    json << "    \"startTime\": \"" << startBuffer << "\",\n";
    json << "    \"endTime\": \"" << endBuffer << "\",\n";
    json << "    \"pointCount\": " << applicationPoints.size() << "\n";
    json << "  },\n";
    json << "  \"features\": [\n";

    // Add all application points
    for (size_t i = 0; i < applicationPoints.size(); i++) {
        json << "    " << applicationPoints[i].toGeoJson();
        if (i < applicationPoints.size() - 1) {
            json << ",";
        }
        json << "\n";
    }

    json << "  ]\n";
    json << "}\n";

    return json.str();
}

bool ApplicationLogger::exportToGeoJson(const std::string& filepath) const {
    std::ofstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file for writing: " << filepath << std::endl;
        return false;
    }

    file << generateAsAppliedMap();
    file.close();

    std::cout << "As-applied map exported to: " << filepath << std::endl;
    return true;
}

bool ApplicationLogger::exportToCsv(const std::string& filepath) const {
    std::ofstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file for writing: " << filepath << std::endl;
        return false;
    }

    // Write header
    file << "latitude,longitude,timestamp,rate_kg_ha,active_sections\n";

    // Write data
    for (const auto& point : applicationPoints) {
        file << point.position.latitude << "," << point.position.longitude << ","
             << point.timestamp << "," << point.applicationRate << ",";

        for (size_t i = 0; i < point.activeSections.size(); i++) {
            file << point.activeSections[i];
            if (i < point.activeSections.size() - 1) file << ";";
        }
        file << "\n";
    }

    file.close();

    std::cout << "Application data exported to CSV: " << filepath << std::endl;
    return true;
}

bool ApplicationLogger::uploadToCloud() const {
    // TODO: Implement NEVONEX Cloud API upload
    // Example:
    // std::string geoJson = generateAsAppliedMap();
    // CloudAPI api;
    // return api.uploadFile("as_applied_map.geojson", geoJson);

    std::cout << "Cloud upload not yet implemented (placeholder)" << std::endl;
    std::cout << "Would upload " << applicationPoints.size() << " points to NEVONEX Cloud" << std::endl;

    return true;
}

size_t ApplicationLogger::getPointCount() const {
    return applicationPoints.size();
}

double ApplicationLogger::getTotalArea() const {
    // Simplified area calculation
    // Proper implementation would calculate covered area from section widths and positions
    const double SECTION_WIDTH = 3.0; // meters
    const double POINT_INTERVAL = 1.0; // assume 1 second = ~5m at typical speed

    double totalArea = 0.0;
    for (const auto& point : applicationPoints) {
        double width = point.activeSections.size() * SECTION_WIDTH;
        totalArea += width * POINT_INTERVAL; // square meters
    }

    return totalArea / 10000.0; // Convert to hectares
}

double ApplicationLogger::getAverageApplicationRate() const {
    return nominalRate; // Simplified; could calculate actual rate from section activity
}

void ApplicationLogger::clear() {
    applicationPoints.clear();
    sessionActive = false;
    sessionId.clear();
    operatorName.clear();
    productName.clear();
    nominalRate = 0.0;
}

bool ApplicationLogger::isSessionActive() const {
    return sessionActive;
}

std::string ApplicationLogger::getSessionId() const {
    return sessionId;
}

std::vector<int> ApplicationLogger::getActiveSectionIds(const std::vector<Section>& sections) const {
    std::vector<int> activeIds;

    for (const auto& section : sections) {
        if (section.isActive) {
            activeIds.push_back(section.id);
        }
    }

    return activeIds;
}

std::string ApplicationLogger::getCurrentTimestamp() const {
    std::time_t now = std::time(nullptr);
    char buffer[80];
    std::tm* timeinfo = std::gmtime(&now);
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%dT%H:%M:%SZ", timeinfo);
    return std::string(buffer);
}

} // namespace fertilization
