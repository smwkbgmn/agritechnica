#include "models/GeoPoint.h"
#include <cmath>
#include <sstream>
#include <iomanip>

namespace fertilization {

// Earth's radius in meters
constexpr double EARTH_RADIUS = 6371000.0;

// Convert degrees to radians
inline double toRadians(double degrees) {
    return degrees * M_PI / 180.0;
}

// Convert radians to degrees
inline double toDegrees(double radians) {
    return radians * 180.0 / M_PI;
}

double GeoPoint::distanceTo(const GeoPoint& other) const {
    // Haversine formula
    double lat1Rad = toRadians(latitude);
    double lat2Rad = toRadians(other.latitude);
    double deltaLat = toRadians(other.latitude - latitude);
    double deltaLon = toRadians(other.longitude - longitude);

    double a = std::sin(deltaLat / 2) * std::sin(deltaLat / 2) +
               std::cos(lat1Rad) * std::cos(lat2Rad) *
               std::sin(deltaLon / 2) * std::sin(deltaLon / 2);

    double c = 2 * std::atan2(std::sqrt(a), std::sqrt(1 - a));

    return EARTH_RADIUS * c;
}

double GeoPoint::bearingTo(const GeoPoint& other) const {
    double lat1Rad = toRadians(latitude);
    double lat2Rad = toRadians(other.latitude);
    double deltaLon = toRadians(other.longitude - longitude);

    double y = std::sin(deltaLon) * std::cos(lat2Rad);
    double x = std::cos(lat1Rad) * std::sin(lat2Rad) -
               std::sin(lat1Rad) * std::cos(lat2Rad) * std::cos(deltaLon);

    double bearing = std::atan2(y, x);
    return std::fmod(toDegrees(bearing) + 360.0, 360.0);
}

GeoPoint GeoPoint::pointAt(double distance, double bearing) const {
    double bearingRad = toRadians(bearing);
    double lat1Rad = toRadians(latitude);
    double lon1Rad = toRadians(longitude);

    double angularDistance = distance / EARTH_RADIUS;

    double lat2Rad = std::asin(
        std::sin(lat1Rad) * std::cos(angularDistance) +
        std::cos(lat1Rad) * std::sin(angularDistance) * std::cos(bearingRad)
    );

    double lon2Rad = lon1Rad + std::atan2(
        std::sin(bearingRad) * std::sin(angularDistance) * std::cos(lat1Rad),
        std::cos(angularDistance) - std::sin(lat1Rad) * std::sin(lat2Rad)
    );

    return GeoPoint(toDegrees(lat2Rad), toDegrees(lon2Rad));
}

std::string GeoPoint::toString() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(8);
    oss << "(" << latitude << ", " << longitude << ")";
    return oss.str();
}

bool GeoPoint::operator==(const GeoPoint& other) const {
    const double epsilon = 1e-9;
    return std::abs(latitude - other.latitude) < epsilon &&
           std::abs(longitude - other.longitude) < epsilon;
}

bool GeoPoint::operator!=(const GeoPoint& other) const {
    return !(*this == other);
}

} // namespace fertilization
