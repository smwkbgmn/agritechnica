#include "utils/JsonParser.h"
#include <fstream>
#include <sstream>
#include <algorithm>

namespace fertilization {

bool JsonParser::parseGeoJson(const std::string& filepath,
                              std::vector<GeoPolygon>& polygons) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        return false;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string content = buffer.str();
    file.close();

    return parseGeoJsonString(content, polygons);
}

bool JsonParser::parseGeoJsonString(const std::string& jsonString,
                                    std::vector<GeoPolygon>& polygons) {
    // This is a simplified parser for basic GeoJSON
    // Production code should use a proper JSON library like RapidJSON

    size_t pos = 0;
    while ((pos = jsonString.find("\"coordinates\"", pos)) != std::string::npos) {
        pos += 13;

        // Find the coordinate array
        size_t coordStart = jsonString.find("[[", pos);
        if (coordStart == std::string::npos) break;

        // Find matching closing brackets
        int bracketCount = 0;
        size_t coordEnd = coordStart;
        do {
            if (jsonString[coordEnd] == '[') bracketCount++;
            if (jsonString[coordEnd] == ']') bracketCount--;
            coordEnd++;
        } while (bracketCount > 0 && coordEnd < jsonString.length());

        if (bracketCount != 0) break;

        // Extract coordinate string
        std::string coordString = jsonString.substr(coordStart, coordEnd - coordStart);

        // Parse coordinates
        std::vector<GeoPoint> points;
        if (extractCoordinates(coordString, points)) {
            if (points.size() >= 3) {
                GeoPolygon polygon;
                polygon.points = points;
                polygons.push_back(polygon);
            }
        }

        pos = coordEnd;
    }

    return !polygons.empty();
}

bool JsonParser::extractCoordinates(const std::string& jsonString,
                                    std::vector<GeoPoint>& points) {
    size_t pos = 0;
    while (pos < jsonString.length()) {
        size_t pairStart = jsonString.find("[", pos);
        if (pairStart == std::string::npos) break;

        size_t pairEnd = jsonString.find("]", pairStart);
        if (pairEnd == std::string::npos) break;

        // Check if this is a leaf array (contains numbers, not more arrays)
        std::string pairString = jsonString.substr(pairStart + 1, pairEnd - pairStart - 1);
        if (pairString.find("[") != std::string::npos) {
            // This is a nested array, skip to next
            pos = pairStart + 1;
            continue;
        }

        // Parse lon, lat pair
        size_t comma = pairString.find(",");
        if (comma != std::string::npos) {
            try {
                std::string lonStr = trim(pairString.substr(0, comma));
                std::string latStr = trim(pairString.substr(comma + 1));

                double lon = std::stod(lonStr);
                double lat = std::stod(latStr);

                points.emplace_back(lat, lon);
            } catch (const std::exception&) {
                // Invalid coordinate, skip
            }
        }

        pos = pairEnd + 1;
    }

    return !points.empty();
}

bool JsonParser::isValidJson(const std::string& jsonString) {
    // Simple validation: check for balanced braces and brackets
    int braceCount = 0;
    int bracketCount = 0;

    for (char c : jsonString) {
        if (c == '{') braceCount++;
        if (c == '}') braceCount--;
        if (c == '[') bracketCount++;
        if (c == ']') bracketCount--;

        if (braceCount < 0 || bracketCount < 0) {
            return false;
        }
    }

    return braceCount == 0 && bracketCount == 0;
}

std::string JsonParser::extractValue(const std::string& json,
                                     const std::string& key) {
    std::string searchKey = "\"" + key + "\"";
    size_t pos = json.find(searchKey);
    if (pos == std::string::npos) {
        return "";
    }

    size_t colonPos = json.find(":", pos);
    if (colonPos == std::string::npos) {
        return "";
    }

    size_t valueStart = colonPos + 1;
    size_t valueEnd = json.find_first_of(",}", valueStart);
    if (valueEnd == std::string::npos) {
        valueEnd = json.length();
    }

    std::string value = json.substr(valueStart, valueEnd - valueStart);
    return trim(value);
}

std::vector<std::string> JsonParser::splitString(const std::string& str,
                                                 char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(str);
    std::string token;

    while (std::getline(ss, token, delimiter)) {
        tokens.push_back(trim(token));
    }

    return tokens;
}

std::string JsonParser::trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\n\r\"");
    if (first == std::string::npos) {
        return "";
    }

    size_t last = str.find_last_not_of(" \t\n\r\"");
    return str.substr(first, last - first + 1);
}

} // namespace fertilization
