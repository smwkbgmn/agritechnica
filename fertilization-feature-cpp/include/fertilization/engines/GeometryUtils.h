#ifndef FERTILIZATION_GEOMETRY_UTILS_H
#define FERTILIZATION_GEOMETRY_UTILS_H

#include "models/GeoPoint.h"
#include "models/GeoPolygon.h"
#include <vector>

namespace fertilization {

/**
 * GeometryUtils
 *
 * Helper functions for geometric calculations.
 */
class GeometryUtils {
public:
    // Calculate the center point (centroid) of a polygon
    static GeoPoint calculateCentroid(const GeoPolygon& polygon);

    // Calculate the bounding box of a polygon
    struct BoundingBox {
        double minLat;
        double maxLat;
        double minLon;
        double maxLon;

        bool contains(const GeoPoint& point) const {
            return point.latitude >= minLat && point.latitude <= maxLat &&
                   point.longitude >= minLon && point.longitude <= maxLon;
        }
    };
    static BoundingBox calculateBoundingBox(const GeoPolygon& polygon);

    // Check if two line segments intersect
    static bool doLineSegmentsIntersect(const GeoPoint& p1, const GeoPoint& p2,
                                       const GeoPoint& p3, const GeoPoint& p4);

    // Calculate the intersection point of two lines (if they intersect)
    static bool calculateIntersection(const GeoPoint& p1, const GeoPoint& p2,
                                     const GeoPoint& p3, const GeoPoint& p4,
                                     GeoPoint& intersection);

    // Simplify polygon by reducing number of points (Douglas-Peucker algorithm)
    static GeoPolygon simplifyPolygon(const GeoPolygon& polygon, double tolerance);

    // Check if a polygon is clockwise or counter-clockwise
    static bool isClockwise(const GeoPolygon& polygon);

    // Reverse polygon direction
    static GeoPolygon reversePolygon(const GeoPolygon& polygon);

    // Calculate distance from point to line (infinite line, not segment)
    static double distanceToLine(const GeoPoint& point,
                                const GeoPoint& lineStart,
                                const GeoPoint& lineEnd);

    // Interpolate between two points
    static GeoPoint interpolate(const GeoPoint& start, const GeoPoint& end, double fraction);

private:
    // Helper for Douglas-Peucker algorithm
    static void douglasPeucker(const std::vector<GeoPoint>& points,
                              double tolerance,
                              std::vector<bool>& keep);

    // Helper for line segment orientation
    static double orientation(const GeoPoint& p, const GeoPoint& q, const GeoPoint& r);
};

} // namespace fertilization

#endif // FERTILIZATION_GEOMETRY_UTILS_H
