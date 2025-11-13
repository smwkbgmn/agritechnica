#include "engines/GeofencingEngine.h"
#include <iostream>
#include <algorithm>

namespace fertilization {

GeofencingEngine::GeofencingEngine(std::shared_ptr<FieldDataManager> fieldData)
    : fieldDataManager(fieldData),
      currentPosition(0.0, 0.0),
      currentHeading(0.0),
      numberOfSections(8),
      boomWidth(24.0) {

    initializeSections();
}

void GeofencingEngine::configureSections(int numSections, double totalWidth) {
    numberOfSections = numSections;
    boomWidth = totalWidth;
    initializeSections();
}

void GeofencingEngine::initializeSections() {
    sections.clear();

    double sectionWidth = boomWidth / numberOfSections;
    double halfWidth = boomWidth / 2.0;

    // Create sections from left to right
    // Section 1 is leftmost, Section 8 is rightmost
    for (int i = 1; i <= numberOfSections; i++) {
        double offset = -halfWidth + (i - 0.5) * sectionWidth;
        sections.emplace_back(i, sectionWidth, offset);
    }

    std::cout << "Initialized " << numberOfSections << " sections, "
              << "boom width: " << boomWidth << "m, "
              << "section width: " << sectionWidth << "m" << std::endl;
}

void GeofencingEngine::updatePosition(const GeoPoint& position, double heading) {
    currentPosition = position;
    currentHeading = heading;
}

void GeofencingEngine::calculateSectionPositions() {
    // Update each section's position based on current tractor position and heading
    for (auto& section : sections) {
        section.updatePosition(currentPosition, currentHeading);

        // Check zone for this section
        ZoneType zone = determineZoneForPoint(section.currentPosition);
        section.setCurrentZone(zone);
    }
}

std::map<int, ZoneType> GeofencingEngine::checkSections() const {
    std::map<int, ZoneType> zoneMap;

    for (const auto& section : sections) {
        zoneMap[section.id] = section.currentZone;
    }

    return zoneMap;
}

std::map<int, bool> GeofencingEngine::decideSectionStates() const {
    std::map<int, bool> stateMap;

    for (const auto& section : sections) {
        // Section should be active if zone allows it
        bool shouldBeActive = section.shouldBeActive();
        stateMap[section.id] = shouldBeActive;
    }

    return stateMap;
}

const std::vector<Section>& GeofencingEngine::getSections() const {
    return sections;
}

std::vector<Section>& GeofencingEngine::getSections() {
    return sections;
}

GeoPoint GeofencingEngine::getCurrentPosition() const {
    return currentPosition;
}

double GeofencingEngine::getCurrentHeading() const {
    return currentHeading;
}

int GeofencingEngine::getActiveSectionCount() const {
    return std::count_if(sections.begin(), sections.end(),
                        [](const Section& s) { return s.isActive; });
}

int GeofencingEngine::getSectionInZoneCount(ZoneType zone) const {
    return std::count_if(sections.begin(), sections.end(),
                        [zone](const Section& s) { return s.currentZone == zone; });
}

bool GeofencingEngine::isAnyWarningActive() const {
    return std::any_of(sections.begin(), sections.end(),
                      [](const Section& s) { return s.currentZone == ZoneType::WARNING && s.isActive; });
}

Section* GeofencingEngine::getSectionById(int id) {
    for (auto& section : sections) {
        if (section.id == id) {
            return &section;
        }
    }
    return nullptr;
}

const Section* GeofencingEngine::getSectionById(int id) const {
    for (const auto& section : sections) {
        if (section.id == id) {
            return &section;
        }
    }
    return nullptr;
}

ZoneType GeofencingEngine::determineZoneForPoint(const GeoPoint& point) const {
    if (!fieldDataManager) {
        return ZoneType::SAFE;
    }

    // Check if point is within field boundaries
    if (!fieldDataManager->isPointInField(point)) {
        // Outside field boundary - treat as safe but log warning
        return ZoneType::SAFE;
    }

    // Check against protected zones
    return fieldDataManager->checkPointZone(point);
}

} // namespace fertilization
