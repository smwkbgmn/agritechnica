#include "models/ProtectedZone.h"

namespace fertilization {

std::string zoneTypeToString(ZoneType type) {
    switch (type) {
        case ZoneType::SAFE:
            return "SAFE";
        case ZoneType::WARNING:
            return "WARNING";
        case ZoneType::RESTRICTED:
            return "RESTRICTED";
        case ZoneType::FORBIDDEN:
            return "FORBIDDEN";
        default:
            return "UNKNOWN";
    }
}

bool ProtectedZone::contains(const GeoPoint& point) const {
    return boundary.containsPoint(point);
}

std::string ProtectedZone::getTypeName() const {
    return zoneTypeToString(type);
}

bool ProtectedZone::isFertilizationAllowed() const {
    // Fertilizer application is NOT allowed in FORBIDDEN and RESTRICTED zones
    return (type == ZoneType::SAFE || type == ZoneType::WARNING);
}

std::string ProtectedZone::toString() const {
    std::string result = "ProtectedZone: ";
    result += getTypeName();
    if (!description.empty()) {
        result += " - " + description;
    }
    if (bufferDistance > 0) {
        result += " (buffer: " + std::to_string(bufferDistance) + "m)";
    }
    return result;
}

} // namespace fertilization
