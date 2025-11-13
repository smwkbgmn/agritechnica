#include "managers/FieldDataManager.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <limits>
#include <cctype>

namespace fertilization {

// German WHG (Wasserhaushaltsgesetz) regulations
constexpr double DEFAULT_FORBIDDEN_DISTANCE = 5.0;    // 0-5m from water: FORBIDDEN
constexpr double DEFAULT_RESTRICTED_DISTANCE = 20.0;  // 5-20m from water: RESTRICTED
constexpr double DEFAULT_SLOPE_THRESHOLD = 20.0;      // Slope > 20%: WARNING

FieldDataManager::FieldDataManager()
    : forbiddenZoneDistance(DEFAULT_FORBIDDEN_DISTANCE),
      restrictedZoneDistance(DEFAULT_RESTRICTED_DISTANCE),
      warningSlopeThreshold(DEFAULT_SLOPE_THRESHOLD) {}

bool FieldDataManager::loadFieldBoundaries(const std::string& filepath) {
    return parseGeoJsonFile(filepath, fieldBoundaries);
}

bool FieldDataManager::loadWaterBodies(const std::string& filepath) {
    return parseGeoJsonFile(filepath, waterBodies);
}

bool FieldDataManager::loadSlopeData(const std::string& filepath) {
    return parseGeoJsonFile(filepath, steepSlopes);
}

bool FieldDataManager::parseGeoJsonFile(const std::string& filepath,
                                        std::vector<GeoPolygon>& output) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file " << filepath << std::endl;
        return false;
    }

    // Read entire file
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string content = buffer.str();
    file.close();

    // Simple GeoJSON parser (simplified version)
    // Production code should use a proper JSON library like RapidJSON

    // Look for coordinate arrays
    size_t pos = 0;

    while ((pos = content.find("\"coordinates\"", pos)) != std::string::npos) {
        pos += 13;

        // Skip whitespace and colons after "coordinates"
        while (pos < content.length() && (std::isspace(content[pos]) || content[pos] == ':')) {
            pos++;
        }

        // Now we should be at the opening bracket
        // Count opening brackets to determine if Polygon ([[[) or LineString ([[)
        size_t bracketPos = pos;
        int openBrackets = 0;
        while (bracketPos < content.length() && (content[bracketPos] == '[' || std::isspace(content[bracketPos]))) {
            if (content[bracketPos] == '[') {
                openBrackets++;
            }
            bracketPos++;
            if (openBrackets == 3) break; // Polygon
            if (openBrackets == 2 && content[bracketPos] == '[') {
                openBrackets++;
                break; // Might still be Polygon
            }
        }

        bool isPolygon = (openBrackets >= 3);
        size_t coordStart = pos;  // Start from first [

        if (!isPolygon && openBrackets < 2) {
            pos = pos + 1;
            continue;
        }

        // Find the matching closing bracket by counting bracket depth
        int bracketDepth = 0;
        size_t coordEnd = pos;
        bool foundEnd = false;

        while (coordEnd < content.length()) {
            if (content[coordEnd] == '[') {
                bracketDepth++;
            } else if (content[coordEnd] == ']') {
                bracketDepth--;
                if (bracketDepth == 0) {
                    // Found the matching closing bracket
                    foundEnd = true;
                    break;
                }
            }
            coordEnd++;
        }

        if (!foundEnd) {
            pos = coordStart + 1;
            continue;
        }

        // Extract coordinate string (everything between the outer brackets)
        std::string coordString = content.substr(coordStart, coordEnd - coordStart + 1);

        // Parse coordinates - look for number pairs
        GeoPolygon polygon;
        size_t coordPos = 0;

        while (coordPos < coordString.length()) {
            // Look for opening bracket of a coordinate pair
            size_t pairStart = coordString.find("[", coordPos);
            if (pairStart == std::string::npos) break;

            // Count depth at this bracket
            int pairDepth = 0;
            for (size_t i = 0; i <= pairStart; i++) {
                if (coordString[i] == '[') pairDepth++;
                else if (coordString[i] == ']') pairDepth--;
            }

            // We want coordinate pairs at the deepest level (for Polygon: depth 3, for LineString: depth 2)
            int targetDepth = isPolygon ? 3 : 2;
            if (pairDepth != targetDepth) {
                coordPos = pairStart + 1;
                continue;
            }

            size_t pairEnd = coordString.find("]", pairStart);
            if (pairEnd == std::string::npos) break;

            std::string pairString = coordString.substr(pairStart + 1, pairEnd - pairStart - 1);

            // Parse lon, lat - trim whitespace
            size_t comma = pairString.find(",");
            if (comma != std::string::npos) {
                try {
                    std::string lonStr = pairString.substr(0, comma);
                    std::string latStr = pairString.substr(comma + 1);

                    // Trim whitespace
                    lonStr.erase(0, lonStr.find_first_not_of(" \t\n\r"));
                    lonStr.erase(lonStr.find_last_not_of(" \t\n\r") + 1);
                    latStr.erase(0, latStr.find_first_not_of(" \t\n\r"));
                    latStr.erase(latStr.find_last_not_of(" \t\n\r") + 1);

                    double lon = std::stod(lonStr);
                    double lat = std::stod(latStr);
                    polygon.points.push_back(GeoPoint(lat, lon));
                } catch (const std::exception& e) {
                    std::cerr << "Error parsing coordinates: " << e.what() << " in string: '" << pairString << "'" << std::endl;
                }
            }

            coordPos = pairEnd + 1;
        }

        // Polygons need at least 3 points, LineStrings need at least 2
        int minPoints = isPolygon ? 3 : 2;
        if (polygon.points.size() >= static_cast<size_t>(minPoints)) {
            output.push_back(polygon);
        }

        pos = coordEnd;
    }

    return !output.empty();
}

void FieldDataManager::calculateProtectedZones() {
    protectedZones.clear();

    // Create zones in order of priority (most restrictive first)
    createForbiddenZones();
    createRestrictedZones();
    createWarningZones();

    std::cout << "Protected zones calculated: " << protectedZones.size() << " zones created" << std::endl;
}

void FieldDataManager::createForbiddenZones() {
    // Create 5m buffer zones around water bodies (WHG forbidden zone)
    for (const auto& waterBody : waterBodies) {
        GeoPolygon forbiddenZone = waterBody.buffer(forbiddenZoneDistance);
        ProtectedZone zone(ZoneType::FORBIDDEN, forbiddenZone,
                          "0-5m from water body (WHG regulation)");
        zone.bufferDistance = forbiddenZoneDistance;
        protectedZones.push_back(zone);
    }
}

void FieldDataManager::createRestrictedZones() {
    // Create 20m buffer zones around water bodies (restricted zone)
    for (const auto& waterBody : waterBodies) {
        GeoPolygon restrictedZone = waterBody.buffer(restrictedZoneDistance);
        ProtectedZone zone(ZoneType::RESTRICTED, restrictedZone,
                          "5-20m from water body");
        zone.bufferDistance = restrictedZoneDistance;
        protectedZones.push_back(zone);
    }
}

void FieldDataManager::createWarningZones() {
    // Create warning zones for steep slopes
    for (const auto& slopeArea : steepSlopes) {
        ProtectedZone zone(ZoneType::WARNING, slopeArea,
                          "Steep slope > " + std::to_string(static_cast<int>(warningSlopeThreshold)) + "%");
        protectedZones.push_back(zone);
    }
}

ZoneType FieldDataManager::checkPointZone(const GeoPoint& point) const {
    // Check zones in order of priority: FORBIDDEN > RESTRICTED > WARNING > SAFE

    // Check forbidden zones first (highest priority)
    for (const auto& zone : protectedZones) {
        if (zone.type == ZoneType::FORBIDDEN && zone.contains(point)) {
            return ZoneType::FORBIDDEN;
        }
    }

    // Check restricted zones
    for (const auto& zone : protectedZones) {
        if (zone.type == ZoneType::RESTRICTED && zone.contains(point)) {
            return ZoneType::RESTRICTED;
        }
    }

    // Check warning zones
    for (const auto& zone : protectedZones) {
        if (zone.type == ZoneType::WARNING && zone.contains(point)) {
            return ZoneType::WARNING;
        }
    }

    // Default to safe zone
    return ZoneType::SAFE;
}

const ProtectedZone* FieldDataManager::getZoneAtPoint(const GeoPoint& point) const {
    // Return the most restrictive zone containing the point
    for (const auto& zone : protectedZones) {
        if (zone.contains(point)) {
            return &zone;
        }
    }
    return nullptr;
}

const std::vector<GeoPolygon>& FieldDataManager::getFieldBoundaries() const {
    return fieldBoundaries;
}

const std::vector<GeoPolygon>& FieldDataManager::getWaterBodies() const {
    return waterBodies;
}

const std::vector<ProtectedZone>& FieldDataManager::getProtectedZones() const {
    return protectedZones;
}

bool FieldDataManager::isPointInField(const GeoPoint& point) const {
    for (const auto& boundary : fieldBoundaries) {
        if (boundary.containsPoint(point)) {
            return true;
        }
    }
    return false;
}

double FieldDataManager::getDistanceToNearestWater(const GeoPoint& point) const {
    double minDistance = std::numeric_limits<double>::max();

    for (const auto& waterBody : waterBodies) {
        double distance = waterBody.distanceToEdge(point);
        minDistance = std::min(minDistance, distance);
    }

    return minDistance;
}

double FieldDataManager::getTotalFieldArea() const {
    double totalArea = 0.0;
    for (const auto& boundary : fieldBoundaries) {
        totalArea += boundary.getArea();
    }
    return totalArea;
}

size_t FieldDataManager::getWaterBodyCount() const {
    return waterBodies.size();
}

size_t FieldDataManager::getProtectedZoneCount() const {
    return protectedZones.size();
}

void FieldDataManager::setForbiddenZoneDistance(double meters) {
    forbiddenZoneDistance = meters;
}

void FieldDataManager::setRestrictedZoneDistance(double meters) {
    restrictedZoneDistance = meters;
}

void FieldDataManager::setWarningSlopeThreshold(double percent) {
    warningSlopeThreshold = percent;
}

} // namespace fertilization
