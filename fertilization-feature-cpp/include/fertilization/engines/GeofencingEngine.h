#ifndef FERTILIZATION_GEOFENCING_ENGINE_H
#define FERTILIZATION_GEOFENCING_ENGINE_H

#include "models/GeoPoint.h"
#include "models/Section.h"
#include "models/ProtectedZone.h"
#include "managers/FieldDataManager.h"
#include <vector>
#include <map>
#include <memory>

namespace fertilization {

/**
 * GeofencingEngine
 *
 * Real-time position monitoring and zone checking.
 * Calculates section positions and determines which sections should be active.
 */
class GeofencingEngine {
public:
    GeofencingEngine(std::shared_ptr<FieldDataManager> fieldData);
    ~GeofencingEngine() = default;

    // Initialize sections configuration
    void configureSections(int numSections, double totalWidth);

    // Update current GPS position and heading
    void updatePosition(const GeoPoint& position, double heading);

    // Calculate all section positions based on current tractor position
    void calculateSectionPositions();

    // Check each section against protected zones
    std::map<int, ZoneType> checkSections() const;

    // Decide which sections should be active (ON/OFF)
    std::map<int, bool> decideSectionStates() const;

    // Get sections
    const std::vector<Section>& getSections() const;
    std::vector<Section>& getSections();

    // Get current position and heading
    GeoPoint getCurrentPosition() const;
    double getCurrentHeading() const;

    // Statistics and monitoring
    int getActiveSectionCount() const;
    int getSectionInZoneCount(ZoneType zone) const;
    bool isAnyWarningActive() const;

    // Get section by ID
    Section* getSectionById(int id);
    const Section* getSectionById(int id) const;

private:
    std::shared_ptr<FieldDataManager> fieldDataManager;
    std::vector<Section> sections;

    GeoPoint currentPosition;
    double currentHeading; // Degrees from North

    // Configuration
    int numberOfSections;
    double boomWidth;

    // Helper methods
    void initializeSections();
    ZoneType determineZoneForPoint(const GeoPoint& point) const;
};

} // namespace fertilization

#endif // FERTILIZATION_GEOFENCING_ENGINE_H
