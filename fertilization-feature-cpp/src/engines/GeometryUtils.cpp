#include "engines/GeometryUtils.h"
#include <cmath>
#include <algorithm>
#include <limits>

namespace fertilization {

GeoPoint GeometryUtils::calculateCentroid(const GeoPolygon& polygon) {
    if (polygon.points.empty()) {
        return GeoPoint(0.0, 0.0);
    }

    double sumLat = 0.0;
    double sumLon = 0.0;

    for (const auto& point : polygon.points) {
        sumLat += point.latitude;
        sumLon += point.longitude;
    }

    return GeoPoint(sumLat / polygon.points.size(), sumLon / polygon.points.size());
}

GeometryUtils::BoundingBox GeometryUtils::calculateBoundingBox(const GeoPolygon& polygon) {
    const auto& points = polygon.points;

    BoundingBox bbox{
        std::numeric_limits<double>::max(),
        std::numeric_limits<double>::lowest(),
        std::numeric_limits<double>::max(),
        std::numeric_limits<double>::lowest()
    };

    for (const auto& point : points) {
        bbox.minLat = std::min(bbox.minLat, point.latitude);
        bbox.maxLat = std::max(bbox.maxLat, point.latitude);
        bbox.minLon = std::min(bbox.minLon, point.longitude);
        bbox.maxLon = std::max(bbox.maxLon, point.longitude);
    }

    return bbox;
}

double GeometryUtils::orientation(const GeoPoint& p, const GeoPoint& q, const GeoPoint& r) {
    // Calculate orientation of ordered triplet (p, q, r)
    // Returns: 0 -> colinear, >0 -> clockwise, <0 -> counterclockwise
    return (q.latitude - p.latitude) * (r.longitude - q.longitude) -
           (q.longitude - p.longitude) * (r.latitude - q.latitude);
}

bool GeometryUtils::doLineSegmentsIntersect(const GeoPoint& p1, const GeoPoint& p2,
                                            const GeoPoint& p3, const GeoPoint& p4) {
    double o1 = orientation(p1, p2, p3);
    double o2 = orientation(p1, p2, p4);
    double o3 = orientation(p3, p4, p1);
    double o4 = orientation(p3, p4, p2);

    // General case
    if (o1 * o2 < 0 && o3 * o4 < 0) {
        return true;
    }

    // Special cases (colinear points)
    // This is simplified; full implementation would check if points are on segments
    return false;
}

bool GeometryUtils::calculateIntersection(const GeoPoint& p1, const GeoPoint& p2,
                                         const GeoPoint& p3, const GeoPoint& p4,
                                         GeoPoint& intersection) {
    double x1 = p1.longitude, y1 = p1.latitude;
    double x2 = p2.longitude, y2 = p2.latitude;
    double x3 = p3.longitude, y3 = p3.latitude;
    double x4 = p4.longitude, y4 = p4.latitude;

    double denom = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);

    if (std::abs(denom) < 1e-10) {
        return false; // Lines are parallel
    }

    double t = ((x1 - x3) * (y3 - y4) - (y1 - y3) * (x3 - x4)) / denom;

    intersection.longitude = x1 + t * (x2 - x1);
    intersection.latitude = y1 + t * (y2 - y1);

    return true;
}

void GeometryUtils::douglasPeucker(const std::vector<GeoPoint>& points,
                                  double tolerance,
                                  std::vector<bool>& keep) {
    if (points.size() < 3) {
        return;
    }

    size_t start = 0;
    size_t end = points.size() - 1;

    // Find point with maximum distance from line
    double maxDistance = 0.0;
    size_t maxIndex = 0;

    for (size_t i = start + 1; i < end; i++) {
        double distance = distanceToLine(points[i], points[start], points[end]);
        if (distance > maxDistance) {
            maxDistance = distance;
            maxIndex = i;
        }
    }

    // If max distance is greater than tolerance, recursively simplify
    if (maxDistance > tolerance) {
        keep[maxIndex] = true;

        // Recursively simplify both segments
        std::vector<GeoPoint> leftSegment(points.begin(), points.begin() + maxIndex + 1);
        std::vector<GeoPoint> rightSegment(points.begin() + maxIndex, points.end());

        std::vector<bool> leftKeep(leftSegment.size(), false);
        std::vector<bool> rightKeep(rightSegment.size(), false);

        leftKeep[0] = leftKeep[leftSegment.size() - 1] = true;
        rightKeep[0] = rightKeep[rightSegment.size() - 1] = true;

        douglasPeucker(leftSegment, tolerance, leftKeep);
        douglasPeucker(rightSegment, tolerance, rightKeep);
    }
}

GeoPolygon GeometryUtils::simplifyPolygon(const GeoPolygon& polygon, double tolerance) {
    if (polygon.points.size() < 3) {
        return polygon;
    }

    std::vector<bool> keep(polygon.points.size(), false);
    keep[0] = keep[polygon.points.size() - 1] = true;

    douglasPeucker(polygon.points, tolerance, keep);

    GeoPolygon simplified;
    for (size_t i = 0; i < polygon.points.size(); i++) {
        if (keep[i]) {
            simplified.points.push_back(polygon.points[i]);
        }
    }

    return simplified;
}

bool GeometryUtils::isClockwise(const GeoPolygon& polygon) {
    const auto& points = polygon.points;
    if (points.size() < 3) {
        return false;
    }

    // Calculate signed area
    double sum = 0.0;
    for (size_t i = 0; i < points.size(); i++) {
        size_t next = (i + 1) % points.size();
        sum += (points[next].longitude - points[i].longitude) *
               (points[next].latitude + points[i].latitude);
    }

    return sum > 0;
}

GeoPolygon GeometryUtils::reversePolygon(const GeoPolygon& polygon) {
    GeoPolygon reversed;

    for (auto it = polygon.points.rbegin(); it != polygon.points.rend(); ++it) {
        reversed.points.push_back(*it);
    }

    return reversed;
}

double GeometryUtils::distanceToLine(const GeoPoint& point,
                                    const GeoPoint& lineStart,
                                    const GeoPoint& lineEnd) {
    // Calculate perpendicular distance from point to infinite line
    double x0 = point.longitude, y0 = point.latitude;
    double x1 = lineStart.longitude, y1 = lineStart.latitude;
    double x2 = lineEnd.longitude, y2 = lineEnd.latitude;

    double numerator = std::abs((y2 - y1) * x0 - (x2 - x1) * y0 + x2 * y1 - y2 * x1);
    double denominator = std::sqrt((y2 - y1) * (y2 - y1) + (x2 - x1) * (x2 - x1));

    if (denominator < 1e-10) {
        return point.distanceTo(lineStart);
    }

    // Convert from degrees to meters (approximation)
    const double DEG_TO_METERS = 111000.0;
    return (numerator / denominator) * DEG_TO_METERS;
}

GeoPoint GeometryUtils::interpolate(const GeoPoint& start, const GeoPoint& end, double fraction) {
    double lat = start.latitude + fraction * (end.latitude - start.latitude);
    double lon = start.longitude + fraction * (end.longitude - start.longitude);
    return GeoPoint(lat, lon);
}

} // namespace fertilization
