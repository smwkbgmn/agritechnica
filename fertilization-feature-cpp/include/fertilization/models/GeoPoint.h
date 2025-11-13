#ifndef FERTILIZATION_GEOPOINT_H
#define FERTILIZATION_GEOPOINT_H

#include <cmath>
#include <string>

namespace fertilization {

/**
 * @brief Represents a geographic point with latitude and longitude
 */
class GeoPoint {
public:
    double latitude;
    double longitude;

    GeoPoint() : latitude(0.0), longitude(0.0) {}
    GeoPoint(double lat, double lon) : latitude(lat), longitude(lon) {}

    /**
     * @brief Calculate distance to another point in meters
     * Uses Haversine formula
     */
    double distanceTo(const GeoPoint& other) const;

    /**
     * @brief Calculate bearing to another point in degrees
     */
    double bearingTo(const GeoPoint& other) const;

    /**
     * @brief Calculate a new point at given distance and bearing
     * @param distance Distance in meters
     * @param bearing Bearing in degrees (0 = North, 90 = East)
     */
    GeoPoint pointAt(double distance, double bearing) const;

    /**
     * @brief Convert to string for logging
     */
    std::string toString() const;

    // Operators
    bool operator==(const GeoPoint& other) const;
    bool operator!=(const GeoPoint& other) const;
};

} // namespace fertilization

#endif // FERTILIZATION_GEOPOINT_H
