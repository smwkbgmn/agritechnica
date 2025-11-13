#ifndef FERTILIZATION_SECTION_CONTROLLER_H
#define FERTILIZATION_SECTION_CONTROLLER_H

#include "models/Section.h"
#include <vector>
#include <map>
#include <memory>

namespace fertilization {

/**
 * SectionController
 *
 * Controls fertilizer boom sections (ON/OFF commands).
 * Interfaces with the implement provider (ISOBUS communication).
 */
class SectionController {
public:
    SectionController();
    ~SectionController() = default;

    // Initialize connection to implement
    bool initialize();

    // Control individual section
    bool setSection(int sectionId, bool enabled);

    // Batch control multiple sections
    bool setSections(const std::map<int, bool>& states);

    // Apply states from section objects
    bool applySectionStates(const std::vector<Section>& sections);

    // Emergency stop - turn off all sections
    bool stopAll();

    // Enable all sections
    bool enableAll();

    // Get current section states
    std::map<int, bool> getCurrentStates() const;

    // Get section count
    int getSectionCount() const;

    // Check if implement is connected
    bool isConnected() const;

    // Statistics
    int getActiveCount() const;
    int getCommandsSent() const;
    int getCommandsFailed() const;

    // Set number of sections
    void configure(int numSections);

private:
    // Current states of all sections
    std::map<int, bool> sectionStates;

    // Connection status
    bool connected;

    // Statistics
    int commandsSent;
    int commandsFailed;

    // Configuration
    int numberOfSections;

    // Simulate implement communication (replace with actual NEVONEX SDK calls)
    bool sendCommandToImplement(int sectionId, bool enabled);

    // Logging
    void logCommand(int sectionId, bool enabled, bool success);
};

} // namespace fertilization

#endif // FERTILIZATION_SECTION_CONTROLLER_H
