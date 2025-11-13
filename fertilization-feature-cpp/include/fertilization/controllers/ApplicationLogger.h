#ifndef FERTILIZATION_APPLICATION_LOGGER_H
#define FERTILIZATION_APPLICATION_LOGGER_H

#include "models/ApplicationPoint.h"
#include "models/Section.h"
#include <vector>
#include <string>
#include <fstream>

namespace fertilization {

/**
 * ApplicationLogger
 *
 * Records actual fertilizer application for as-applied maps.
 * Generates GeoJSON output for compliance documentation.
 */
class ApplicationLogger {
public:
    ApplicationLogger();
    ~ApplicationLogger();

    // Start new logging session
    bool startSession(const std::string& sessionId,
                     const std::string& operatorName,
                     const std::string& productName,
                     double applicationRate);

    // Log a single application point
    void logApplication(const GeoPoint& position,
                       const std::vector<Section>& sections);

    // End current logging session
    bool endSession();

    // Generate as-applied map in GeoJSON format
    std::string generateAsAppliedMap() const;

    // Export to file
    bool exportToGeoJson(const std::string& filepath) const;
    bool exportToCsv(const std::string& filepath) const;

    // Upload to cloud (NEVONEX API)
    bool uploadToCloud() const;

    // Get statistics
    size_t getPointCount() const;
    double getTotalArea() const;
    double getAverageApplicationRate() const;

    // Clear logged data
    void clear();

    // Session info
    bool isSessionActive() const;
    std::string getSessionId() const;

private:
    std::vector<ApplicationPoint> applicationPoints;

    // Session metadata
    std::string sessionId;
    std::string operatorName;
    std::string productName;
    double nominalRate;  // kg/ha
    bool sessionActive;

    std::time_t sessionStartTime;
    std::time_t sessionEndTime;

    // Helper methods
    std::vector<int> getActiveSectionIds(const std::vector<Section>& sections) const;
    std::string getCurrentTimestamp() const;
};

} // namespace fertilization

#endif // FERTILIZATION_APPLICATION_LOGGER_H
