#ifndef FERTILIZATION_PROTECTEDZONE_H
#define FERTILIZATION_PROTECTEDZONE_H

#include "GeoPolygon.h"
#include <string>

namespace fertilization {

/**
 * @brief Zone types based on regulations
 */
enum class ZoneType {
    SAFE,           // > 20m from water, slope < 20%
    WARNING,        // Slope > 20%, requires operator attention
    RESTRICTED,     // 5-20m from water, NO fertilizer allowed
    FORBIDDEN       // 0-5m from water (WHG), STRICTLY NO fertilizer
};

/**
 * @brief Convert zone type to string
 */
std::string zoneTypeToString(ZoneType type);

/**
 * @brief Represents a protected zone where fertilizer restrictions apply
 */
class ProtectedZone {
public:
    ZoneType type;
    GeoPolygon boundary;
    std::string description;
    double bufferDistance;  // Distance from water in meters

    ProtectedZone() : type(ZoneType::SAFE), bufferDistance(0.0) {}

    ProtectedZone(ZoneType t, const GeoPolygon& poly, const std::string& desc = "")
        : type(t), boundary(poly), description(desc), bufferDistance(0.0) {}

    /**
     * @brief Check if a point is within this protected zone
     */
    bool contains(const GeoPoint& point) const;

    /**
     * @brief Get the zone type for display/logging
     */
    std::string getTypeName() const;

    /**
     * @brief Check if fertilization is allowed in this zone
     */
    bool isFertilizationAllowed() const;

    std::string toString() const;
};

} // namespace fertilization

#endif // FERTILIZATION_PROTECTEDZONE_H
