#include "models/ApplicationPoint.h"
#include <sstream>
#include <iomanip>
#include <ctime>

namespace fertilization {

std::string ApplicationPoint::toGeoJson() const {
    std::ostringstream json;

    json << "{\n";
    json << "  \"type\": \"Feature\",\n";
    json << "  \"geometry\": {\n";
    json << "    \"type\": \"Point\",\n";
    json << "    \"coordinates\": [";
    json << std::fixed << std::setprecision(8);
    json << position.longitude << ", " << position.latitude;
    json << "]\n";
    json << "  },\n";
    json << "  \"properties\": {\n";

    // Convert timestamp to ISO 8601 format
    char timeBuffer[80];
    std::tm* timeinfo = std::gmtime(&timestamp);
    std::strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%dT%H:%M:%SZ", timeinfo);
    json << "    \"timestamp\": \"" << timeBuffer << "\",\n";

    json << "    \"applicationRate\": " << applicationRate << ",\n";
    json << "    \"unit\": \"kg/ha\",\n";
    json << "    \"activeSections\": [";

    for (size_t i = 0; i < activeSections.size(); i++) {
        json << activeSections[i];
        if (i < activeSections.size() - 1) {
            json << ", ";
        }
    }

    json << "],\n";
    json << "    \"sectionsCount\": " << activeSections.size() << "\n";
    json << "  }\n";
    json << "}";

    return json.str();
}

std::string ApplicationPoint::getTimestampString() const {
    char timeBuffer[80];
    std::tm* timeinfo = std::gmtime(&timestamp);
    std::strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%dT%H:%M:%SZ", timeinfo);
    return std::string(timeBuffer);
}

std::string ApplicationPoint::toString() const {
    std::ostringstream oss;
    oss << "ApplicationPoint[" << position.toString() << ", "
        << "rate=" << applicationRate << " kg/ha, "
        << "sections=" << activeSections.size() << "]";
    return oss.str();
}

} // namespace fertilization
