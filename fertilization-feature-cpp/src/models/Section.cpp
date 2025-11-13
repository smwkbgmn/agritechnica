#include "models/Section.h"
#include <cmath>
#include <sstream>
#include <iomanip>

namespace fertilization {

void Section::updatePosition(const GeoPoint& tractorPos, double heading) {
    // Calculate section position based on tractor position and heading
    // Offset is perpendicular to heading direction

    // Convert offset to latitude/longitude displacement
    // Positive offset = right side, negative offset = left side
    double perpendicularHeading = std::fmod(heading + 90.0, 360.0);

    // Calculate the position of the section center
    currentPosition = tractorPos.pointAt(std::abs(offsetFromCenter),
                                        offsetFromCenter > 0 ? perpendicularHeading : heading - 90.0);
}

bool Section::shouldBeActive() const {
    // Section should be active only in SAFE or WARNING zones
    // FORBIDDEN and RESTRICTED zones require section to be OFF

    switch (currentZone) {
        case ZoneType::SAFE:
            return true;
        case ZoneType::WARNING:
            // Allow operation but with warning
            return true;
        case ZoneType::RESTRICTED:
        case ZoneType::FORBIDDEN:
            return false;
        default:
            return false;
    }
}

void Section::setActive(bool active) {
    isActive = active;
}

void Section::setCurrentZone(ZoneType zone) {
    currentZone = zone;
}

std::string Section::toString() const {
    std::ostringstream oss;
    oss << "Section " << id << ": ";
    oss << (isActive ? "ON" : "OFF");
    oss << " | Zone: " << zoneTypeToString(currentZone);
    oss << " | Position: " << currentPosition.toString();
    return oss.str();
}

} // namespace fertilization
