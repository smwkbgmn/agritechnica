#ifndef FERTILIZATION_JSON_PARSER_H
#define FERTILIZATION_JSON_PARSER_H

#include "models/GeoPolygon.h"
#include <string>
#include <vector>

namespace fertilization {

/**
 * JsonParser
 *
 * Simple JSON parser for GeoJSON files.
 * NOTE: This is a simplified parser. Production code should use RapidJSON.
 */
class JsonParser {
public:
    // Parse GeoJSON file and extract polygons
    static bool parseGeoJson(const std::string& filepath,
                            std::vector<GeoPolygon>& polygons);

    // Parse GeoJSON string
    static bool parseGeoJsonString(const std::string& jsonString,
                                   std::vector<GeoPolygon>& polygons);

    // Extract coordinates from GeoJSON feature
    static bool extractCoordinates(const std::string& jsonString,
                                   std::vector<GeoPoint>& points);

    // Check if string is valid JSON
    static bool isValidJson(const std::string& jsonString);

private:
    // Helper methods for simple parsing
    static std::string extractValue(const std::string& json,
                                    const std::string& key);

    static std::vector<std::string> splitString(const std::string& str,
                                                char delimiter);

    static std::string trim(const std::string& str);
};

} // namespace fertilization

#endif // FERTILIZATION_JSON_PARSER_H
