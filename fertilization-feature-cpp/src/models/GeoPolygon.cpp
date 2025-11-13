#include "models/GeoPolygon.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <sstream>
#include <iomanip>

namespace fertilization {

bool GeoPolygon::containsPoint(const GeoPoint& point) const {
    if (points.size() < 3) return false;

    // Ray-casting algorithm
    bool inside = false;
    size_t j = points.size() - 1;

    for (size_t i = 0; i < points.size(); i++) {
        double xi = points[i].longitude;
        double yi = points[i].latitude;
        double xj = points[j].longitude;
        double yj = points[j].latitude;

        bool intersect = ((yi > point.latitude) != (yj > point.latitude)) &&
                        (point.longitude < (xj - xi) * (point.latitude - yi) / (yj - yi) + xi);

        if (intersect) inside = !inside;
        j = i;
    }

    return inside;
}

// Helper method for distance to line segment
static double distanceToLineSegment(const GeoPoint& point,
                                   const GeoPoint& lineStart,
                                   const GeoPoint& lineEnd) {
    double d1 = point.distanceTo(lineStart);
    double d2 = point.distanceTo(lineEnd);
    double lineLength = lineStart.distanceTo(lineEnd);

    if (lineLength < 0.001) return d1;

    double t = ((point.latitude - lineStart.latitude) * (lineEnd.latitude - lineStart.latitude) +
                (point.longitude - lineStart.longitude) * (lineEnd.longitude - lineStart.longitude)) /
               (lineLength * lineLength);

    if (t < 0.0) return d1;
    if (t > 1.0) return d2;

    GeoPoint projection(
        lineStart.latitude + t * (lineEnd.latitude - lineStart.latitude),
        lineStart.longitude + t * (lineEnd.longitude - lineStart.longitude)
    );

    return point.distanceTo(projection);
}

double GeoPolygon::distanceToEdge(const GeoPoint& point) const {
    if (points.empty()) return std::numeric_limits<double>::max();

    double minDistance = std::numeric_limits<double>::max();

    for (size_t i = 0; i < points.size(); i++) {
        size_t next = (i + 1) % points.size();
        double distance = distanceToLineSegment(point, points[i], points[next]);
        minDistance = std::min(minDistance, distance);
    }

    return minDistance;
}

GeoPoint GeoPolygon::getCentroid() const {
    if (points.empty()) {
        return GeoPoint(0.0, 0.0);
    }

    double sumLat = 0.0;
    double sumLon = 0.0;

    for (const auto& point : points) {
        sumLat += point.latitude;
        sumLon += point.longitude;
    }

    return GeoPoint(sumLat / points.size(), sumLon / points.size());
}

bool GeoPolygon::isValid() const {
    if (points.size() < 3) return false;

    // Check if polygon is closed (first and last points should be same or very close)
    if (points.size() > 0) {
        double distance = points.front().distanceTo(points.back());
        if (distance > 1.0) { // More than 1 meter apart
            return false;
        }
    }

    return true;
}

double GeoPolygon::getArea() const {
    if (points.size() < 3) return 0.0;

    // Shoelace formula for polygon area
    double area = 0.0;
    size_t j = points.size() - 1;

    for (size_t i = 0; i < points.size(); i++) {
        area += (points[j].longitude + points[i].longitude) *
                (points[j].latitude - points[i].latitude);
        j = i;
    }

    area = std::abs(area / 2.0);

    // Convert from degrees squared to square meters
    const double DEG_TO_METERS = 111000.0;
    return area * DEG_TO_METERS * DEG_TO_METERS;
}

GeoPolygon GeoPolygon::buffer(double distanceMeters) const {
    // Simple buffer implementation - expand polygon outward by distance
    if (points.size() < 3) return GeoPolygon();

    GeoPolygon buffered;
    GeoPoint centroid = getCentroid();

    // Push each point outward from centroid
    for (const auto& p : points) {
        double bearing = centroid.bearingTo(p);
        double currentDistance = centroid.distanceTo(p);
        GeoPoint bufferedPoint = centroid.pointAt(currentDistance + distanceMeters, bearing);
        buffered.points.push_back(bufferedPoint);
    }

    return buffered;
}

std::string GeoPolygon::toString() const {
    std::ostringstream oss;
    oss << "GeoPolygon[" << points.size() << " points]: ";
    if (!id.empty()) {
        oss << "id=" << id << " ";
    }
    if (!name.empty()) {
        oss << "name=" << name;
    }
    return oss.str();
}

} // namespace fertilization
