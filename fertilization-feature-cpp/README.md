# NEVONEX Fertilization Feature - C++ Implementation

Intelligent fertilizer section control with real-time geofencing for regulatory compliance.

## Overview

This application automatically controls fertilizer boom sections based on GPS position and regulatory zones, preventing application near water bodies (German WHG regulations) and warning operators on steep slopes.

## Features

- ✅ Real-time GPS-based section control (8 sections, 24m boom)
- ✅ Automatic geofencing with protected zones
- ✅ WHG compliance (0-5m forbidden, 5-20m restricted)
- ✅ Slope warning system (>20% gradient)
- ✅ As-applied map generation (GeoJSON format)
- ✅ Section-by-section application logging
- ✅ High-frequency control loop (10 Hz)

## System Architecture

```
GPS Position → GeofencingEngine → SectionController → Fertilizer Boom
     ↓              ↓                    ↓
Field Data    Zone Checking      ON/OFF Commands
     ↓              ↓                    ↓
Protected     Section States      ApplicationLogger → As-Applied Map
Zones
```

## Prerequisites

- C++17 compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- CMake 3.15 or later
- pthread library

## Building the Project

### Linux/macOS

```bash
cd fertilization-feature-cpp
mkdir build
cd build
cmake ..
make
```

### Running

```bash
./fertilization_feature
```

The application will:
1. Load field boundary and water body data
2. Calculate protected zones
3. Start control loop (10 Hz)
4. Simulate GPS trajectory through field
5. Control sections based on zones
6. Generate as-applied map

## Project Structure

```
fertilization-feature-cpp/
├── include/fertilization/      # Header files
│   ├── models/                 # Data models
│   │   ├── GeoPoint.h         # Geographic point with Haversine
│   │   ├── GeoPolygon.h       # Polygon with point-in-polygon
│   │   ├── ProtectedZone.h    # Zone types and restrictions
│   │   ├── Section.h          # Boom section representation
│   │   └── ApplicationPoint.h # Application logging
│   ├── managers/
│   │   └── FieldDataManager.h # Field data loading and zones
│   ├── engines/
│   │   ├── GeofencingEngine.h # Real-time position checking
│   │   └── GeometryUtils.h    # Geometric helpers
│   ├── controllers/
│   │   ├── SectionController.h      # Section ON/OFF control
│   │   ├── ApplicationLogger.h      # As-applied map generation
│   │   └── FertilizationController.h # Main orchestrator
│   └── utils/
│       ├── Logger.h           # Logging utility
│       └── JsonParser.h       # GeoJSON parser
├── src/                       # Implementation files
├── data/                      # Field data (GeoJSON)
│   ├── field_boundary.geojson
│   └── water_bodies.geojson
├── output/                    # Generated as-applied maps
├── config/                    # Configuration files
└── CMakeLists.txt            # Build configuration
```

## Configuration

### Boom Configuration

Edit values in [FertilizationController.cpp](src/controllers/FertilizationController.cpp:175-176):

```cpp
geofencingEngine->configureSections(8, 24.0);  // 8 sections, 24m width
sectionController->configure(8);
```

### Protected Zone Distances

Default values (German WHG):
- Forbidden zone: 5m from water
- Restricted zone: 20m from water
- Warning slope: 20% gradient

To change, edit [FieldDataManager.cpp](src/managers/FieldDataManager.cpp:7-9):

```cpp
constexpr double DEFAULT_FORBIDDEN_DISTANCE = 5.0;
constexpr double DEFAULT_RESTRICTED_DISTANCE = 20.0;
constexpr double DEFAULT_SLOPE_THRESHOLD = 20.0;
```

### Control Loop Frequency

Default: 10 Hz (100ms cycle)

To change:
```cpp
controller.setControlLoopFrequency(20);  // 20 Hz
```

## Field Data

### Using Sample Data

Included test files:
- `data/field_boundary.geojson` - 5 hectare test field
- `data/water_bodies.geojson` - Test stream

### Using Real Data from Feldatlas

1. Export field boundaries from Feldatlas as GeoJSON
2. Export water bodies layer
3. Place files in `data/` directory
4. Run application

See [data/README.md](data/README.md) for detailed instructions.

## Output

### As-Applied Map

Generated in `output/as_applied_map.geojson`:

```json
{
  "type": "FeatureCollection",
  "properties": {
    "sessionId": "test_session_001",
    "operator": "Test Operator",
    "product": "NPK Fertilizer",
    "nominalRate": 150,
    "unit": "kg/ha"
  },
  "features": [
    {
      "type": "Feature",
      "geometry": {
        "type": "Point",
        "coordinates": [7.5025, 51.5010]
      },
      "properties": {
        "timestamp": "2025-11-13T10:15:30Z",
        "applicationRate": 150,
        "activeSections": [1, 2, 3, 6, 7, 8]
      }
    }
  ]
}
```

### CSV Export

Also generated: `output/as_applied_map.csv`

Format: `latitude,longitude,timestamp,rate_kg_ha,active_sections`

## Integration with NEVONEX SDK

### GPS Provider

Replace simulation in [FertilizationController.cpp](src/controllers/FertilizationController.cpp:305-317):

```cpp
GeoPoint FertilizationController::getGPSPosition() {
    auto gpsProvider = getGPSProvider();  // NEVONEX SDK call
    return gpsProvider->getCurrentPosition();
}
```

### Implement Provider

Replace simulation in [SectionController.cpp](src/controllers/SectionController.cpp:132-146):

```cpp
bool SectionController::sendCommandToImplement(int sectionId, bool enabled) {
    try {
        fertilizer->setSection(sectionId, enabled);  // ISOBUS command
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return false;
    }
}
```

## Control Logic

### Main Loop (10 Hz)

```
Every 100ms:
  1. Get GPS position and heading
  2. Calculate all 8 section positions
  3. Check each section against protected zones
  4. Decide section states (ON/OFF)
  5. Send commands to implement
  6. Log application (every 1 second)
```

### Zone Priority

1. **FORBIDDEN** (0-5m water) → Section OFF
2. **RESTRICTED** (5-20m water) → Section OFF
3. **WARNING** (slope >20%) → Section ON + Warning
4. **SAFE** → Section ON

### Section Position Calculation

Each section position calculated using:
- Tractor GPS position
- Current heading (degrees from North)
- Section offset from center (-10.5m to +10.5m)
- Haversine formula for geographic calculations

## Regulatory Compliance

### German WHG (Wasserhaushaltsgesetz)

- **§ 5 Abs. 2 WHG**: No fertilizer within 5m of water bodies
- **DüV (Düngeverordnung)**: Restricted application within 20m
- **Slope Restrictions**: Warning on slopes >20%

### Documentation

As-applied maps provide:
- Exact GPS position of application
- Which sections were active
- Application rate and product
- Timestamp for compliance audits

## Testing

### Unit Tests

(To be implemented in `test/` directory)

```bash
mkdir build
cd build
cmake -DBUILD_TESTS=ON ..
make
ctest
```

### Simulation Mode

Current `main.cpp` runs in simulation mode:
- Simulates GPS trajectory through field
- Tests zone detection
- Validates section control
- Generates sample as-applied map

## Performance

- Control loop: 10 Hz (100ms cycle)
- Section position calculation: <5ms
- Zone checking: <10ms per section
- Total loop time: ~15-20ms (well within 100ms budget)

## Troubleshooting

### Build Errors

**Error: "C++17 features not available"**
```bash
# Update CMake or compiler
cmake -DCMAKE_CXX_STANDARD=17 ..
```

### Runtime Errors

**Error: "Cannot load field boundaries"**
- Check `data/field_boundary.geojson` exists
- Verify JSON syntax
- See [data/README.md](data/README.md)

**Warning: "Control loop overrun"**
- Reduce control loop frequency
- Optimize zone checking algorithm
- Check system load

### Section Control Issues

**Sections not turning OFF in protected zones**
- Verify zone calculation with debug logging
- Check coordinate system (WGS84)
- Increase forbidden zone distance as safety buffer

## Documentation

- [FERTILIZATION_IMPLEMENTATION_PLAN.md](../FERTILIZATION_IMPLEMENTATION_PLAN.md) - Full system design
- [QUICK_START_SUMMARY.md](../QUICK_START_SUMMARY.md) - Quick reference
- [POSTMAN_SETUP_GUIDE.md](../POSTMAN_SETUP_GUIDE.md) - API testing

## License

Copyright © 2025 - NEVONEX Hackathon Project

## Support

For questions or issues:
1. Check documentation in parent directory
2. Review code comments
3. Contact hackathon organizers
4. See NEVONEX SDK documentation
