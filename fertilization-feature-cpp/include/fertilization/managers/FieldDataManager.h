#ifndef FERTILIZATION_FIELD_DATA_MANAGER_H
#define FERTILIZATION_FIELD_DATA_MANAGER_H

#include "models/GeoPolygon.h"
#include "models/ProtectedZone.h"
#include <string>
#include <vector>
#include <memory>

namespace fertilization {

/**
 * FieldDataManager
 *
 * Manages field boundaries, water bodies, and protected zones.
 * Loads data from GeoJSON files and calculates regulatory buffer zones.
 */
class FieldDataManager {
public:
    FieldDataManager();
    ~FieldDataManager() = default;

    // Load field data from GeoJSON files
    bool loadFieldBoundaries(const std::string& filepath);
    bool loadWaterBodies(const std::string& filepath);
    bool loadSlopeData(const std::string& filepath);

    // Calculate protected zones based on regulations
    void calculateProtectedZones();

    // Zone checking
    ZoneType checkPointZone(const GeoPoint& point) const;
    const ProtectedZone* getZoneAtPoint(const GeoPoint& point) const;

    // Get field information
    const std::vector<GeoPolygon>& getFieldBoundaries() const;
    const std::vector<GeoPolygon>& getWaterBodies() const;
    const std::vector<ProtectedZone>& getProtectedZones() const;

    // Check if point is within field boundaries
    bool isPointInField(const GeoPoint& point) const;

    // Get distance to nearest water body
    double getDistanceToNearestWater(const GeoPoint& point) const;

    // Statistics
    double getTotalFieldArea() const;
    size_t getWaterBodyCount() const;
    size_t getProtectedZoneCount() const;

    // Configuration
    void setForbiddenZoneDistance(double meters); // Default: 5m (WHG regulation)
    void setRestrictedZoneDistance(double meters); // Default: 20m
    void setWarningSlopeThreshold(double percent); // Default: 20%

private:
    std::vector<GeoPolygon> fieldBoundaries;
    std::vector<GeoPolygon> waterBodies;
    std::vector<GeoPolygon> steepSlopes;
    std::vector<ProtectedZone> protectedZones;

    // Configuration parameters
    double forbiddenZoneDistance;  // WHG: 0-5m from water
    double restrictedZoneDistance; // 5-20m from water
    double warningSlopeThreshold;  // Slope > 20%

    // Helper methods
    void createForbiddenZones();
    void createRestrictedZones();
    void createWarningZones();
    bool parseGeoJsonFile(const std::string& filepath, std::vector<GeoPolygon>& output);
};

} // namespace fertilization

#endif // FERTILIZATION_FIELD_DATA_MANAGER_H
