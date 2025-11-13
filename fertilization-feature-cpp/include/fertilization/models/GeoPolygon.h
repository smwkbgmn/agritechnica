#ifndef FERTILIZATION_GEOPOLYGON_H
#define FERTILIZATION_GEOPOLYGON_H

#include "GeoPoint.h"
#include <vector>
#include <string>

namespace fertilization {

/**
 * @brief Represents a polygon defined by a series of points
 */
class GeoPolygon {
public:
    std::vector<GeoPoint> points;
    std::string id;
    std::string name;

    GeoPolygon() = default;
    explicit GeoPolygon(const std::vector<GeoPoint>& pts) : points(pts) {}

    /**
     * @brief Check if a point is inside this polygon
     * Uses ray-casting algorithm
     */
    bool containsPoint(const GeoPoint& point) const;

    /**
     * @brief Calculate the minimum distance from a point to polygon boundary
     */
    double distanceToEdge(const GeoPoint& point) const;

    /**
     * @brief Get the centroid of the polygon
     */
    GeoPoint getCentroid() const;

    /**
     * @brief Check if polygon is valid (at least 3 points, closed)
     */
    bool isValid() const;

    /**
     * @brief Calculate area in square meters
     */
    double getArea() const;

    /**
     * @brief Create a buffered polygon (expanded by distance)
     * Simplified implementation for protected zones
     */
    GeoPolygon buffer(double distanceMeters) const;

    std::string toString() const;
};

} // namespace fertilization

#endif // FERTILIZATION_GEOPOLYGON_H
