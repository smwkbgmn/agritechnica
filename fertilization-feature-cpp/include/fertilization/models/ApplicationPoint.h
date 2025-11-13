#ifndef FERTILIZATION_APPLICATIONPOINT_H
#define FERTILIZATION_APPLICATIONPOINT_H

#include "GeoPoint.h"
#include <string>
#include <ctime>
#include <vector>

namespace fertilization {

/**
 * @brief Represents a single point of fertilizer application for documentation
 */
class ApplicationPoint {
public:
    GeoPoint position;
    std::time_t timestamp;
    double applicationRate;      // kg/ha
    std::vector<int> activeSections;  // List of active section IDs
    double speed;                // km/h
    double heading;              // degrees

    ApplicationPoint()
        : timestamp(std::time(nullptr)),
          applicationRate(0.0),
          speed(0.0),
          heading(0.0) {}

    ApplicationPoint(const GeoPoint& pos, double rate, const std::vector<int>& sections)
        : position(pos),
          timestamp(std::time(nullptr)),
          applicationRate(rate),
          activeSections(sections),
          speed(0.0),
          heading(0.0) {}

    /**
     * @brief Convert to GeoJSON feature format
     */
    std::string toGeoJson() const;

    /**
     * @brief Get timestamp as ISO8601 string
     */
    std::string getTimestampString() const;

    std::string toString() const;
};

} // namespace fertilization

#endif // FERTILIZATION_APPLICATIONPOINT_H
