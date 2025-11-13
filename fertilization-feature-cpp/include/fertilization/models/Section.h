#ifndef FERTILIZATION_SECTION_H
#define FERTILIZATION_SECTION_H

#include "GeoPoint.h"
#include "ProtectedZone.h"
#include <string>

namespace fertilization {

/**
 * @brief Represents a single section of the fertilizer boom
 */
class Section {
public:
    int id;                     // Section ID (1-8 for 8-section boom)
    double width;               // Width in meters
    double offsetFromCenter;    // Offset from tractor center in meters
    bool isActive;              // Current ON/OFF state
    GeoPoint currentPosition;   // Current calculated position
    ZoneType currentZone;       // Current zone this section is in

    Section()
        : id(0), width(3.0), offsetFromCenter(0.0),
          isActive(false), currentZone(ZoneType::SAFE) {}

    Section(int sectionId, double sectionWidth, double offset)
        : id(sectionId), width(sectionWidth), offsetFromCenter(offset),
          isActive(false), currentZone(ZoneType::SAFE) {}

    /**
     * @brief Calculate section position based on tractor position and heading
     * @param tractorPos Current tractor GPS position
     * @param heading Tractor heading in degrees (0 = North, 90 = East)
     */
    void updatePosition(const GeoPoint& tractorPos, double heading);

    /**
     * @brief Determine if this section should be active based on current zone
     */
    bool shouldBeActive() const;

    /**
     * @brief Set section active state
     */
    void setActive(bool active);

    /**
     * @brief Update the zone this section is currently in
     */
    void setCurrentZone(ZoneType zone);

    std::string toString() const;
};

} // namespace fertilization

#endif // FERTILIZATION_SECTION_H
