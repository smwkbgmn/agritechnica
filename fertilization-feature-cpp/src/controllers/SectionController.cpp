#include "controllers/SectionController.h"
#include <iostream>
#include <chrono>
#include <thread>

namespace fertilization {

SectionController::SectionController()
    : connected(false),
      commandsSent(0),
      commandsFailed(0),
      numberOfSections(8) {

    // Initialize all sections to OFF
    for (int i = 1; i <= numberOfSections; i++) {
        sectionStates[i] = false;
    }
}

bool SectionController::initialize() {
    std::cout << "Initializing SectionController..." << std::endl;

    // TODO: Replace with actual NEVONEX SDK initialization
    // Example: implementProvider = getImplementProvider();
    // Example: fertilizer = implementProvider->getImplement("fertilizer_boom");

    // Simulate connection
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    connected = true;
    std::cout << "SectionController initialized successfully" << std::endl;

    return connected;
}

bool SectionController::setSection(int sectionId, bool enabled) {
    if (!connected) {
        std::cerr << "Error: Not connected to implement" << std::endl;
        commandsFailed++;
        return false;
    }

    if (sectionId < 1 || sectionId > numberOfSections) {
        std::cerr << "Error: Invalid section ID: " << sectionId << std::endl;
        commandsFailed++;
        return false;
    }

    // Check if state is already correct
    if (sectionStates[sectionId] == enabled) {
        return true; // No change needed
    }

    // Send command to implement
    bool success = sendCommandToImplement(sectionId, enabled);

    if (success) {
        sectionStates[sectionId] = enabled;
        commandsSent++;
    } else {
        commandsFailed++;
    }

    logCommand(sectionId, enabled, success);

    return success;
}

bool SectionController::setSections(const std::map<int, bool>& states) {
    if (!connected) {
        std::cerr << "Error: Not connected to implement" << std::endl;
        return false;
    }

    bool allSuccess = true;

    for (const auto& [sectionId, enabled] : states) {
        if (!setSection(sectionId, enabled)) {
            allSuccess = false;
        }
    }

    return allSuccess;
}

bool SectionController::applySectionStates(const std::vector<Section>& sections) {
    std::map<int, bool> states;

    for (const auto& section : sections) {
        // Section should be active based on its zone
        bool shouldBeActive = section.shouldBeActive();
        states[section.id] = shouldBeActive;
    }

    return setSections(states);
}

bool SectionController::stopAll() {
    std::cout << "EMERGENCY STOP: Disabling all sections" << std::endl;

    std::map<int, bool> allOff;
    for (int i = 1; i <= numberOfSections; i++) {
        allOff[i] = false;
    }

    return setSections(allOff);
}

bool SectionController::enableAll() {
    std::cout << "Enabling all sections" << std::endl;

    std::map<int, bool> allOn;
    for (int i = 1; i <= numberOfSections; i++) {
        allOn[i] = true;
    }

    return setSections(allOn);
}

std::map<int, bool> SectionController::getCurrentStates() const {
    return sectionStates;
}

int SectionController::getSectionCount() const {
    return numberOfSections;
}

bool SectionController::isConnected() const {
    return connected;
}

int SectionController::getActiveCount() const {
    int count = 0;
    for (const auto& [id, enabled] : sectionStates) {
        if (enabled) count++;
    }
    return count;
}

int SectionController::getCommandsSent() const {
    return commandsSent;
}

int SectionController::getCommandsFailed() const {
    return commandsFailed;
}

void SectionController::configure(int numSections) {
    numberOfSections = numSections;
    sectionStates.clear();

    for (int i = 1; i <= numberOfSections; i++) {
        sectionStates[i] = false;
    }

    std::cout << "SectionController configured for " << numberOfSections << " sections" << std::endl;
}

bool SectionController::sendCommandToImplement(int sectionId, bool enabled) {
    // TODO: Replace with actual NEVONEX SDK call
    // Example:
    // try {
    //     fertilizer->setSection(sectionId, enabled);
    //     return true;
    // } catch (const std::exception& e) {
    //     std::cerr << "Error sending command: " << e.what() << std::endl;
    //     return false;
    // }

    // Simulate command transmission
    std::this_thread::sleep_for(std::chrono::milliseconds(5));

    // Simulate 99% success rate
    return (rand() % 100) < 99;
}

void SectionController::logCommand(int sectionId, bool enabled, bool success) {
    if (success) {
        std::cout << "[SectionController] Section " << sectionId
                  << " set to " << (enabled ? "ON" : "OFF") << std::endl;
    } else {
        std::cerr << "[SectionController] FAILED to set Section " << sectionId
                  << " to " << (enabled ? "ON" : "OFF") << std::endl;
    }
}

} // namespace fertilization
