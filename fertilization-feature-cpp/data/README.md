# Field Data Files

This directory contains GeoJSON files for field boundaries and water bodies.

## Sample Data

The included sample files are for testing purposes only:
- `field_boundary.geojson` - Test field polygon (~5 hectares)
- `water_bodies.geojson` - Test stream/creek

## Using Real Field Data from Feldatlas

### Step 1: Access Feldatlas
1. Go to https://feldatlas.de (or your organization's Feldatlas instance)
2. Log in with your credentials
3. Select the field you want to work with

### Step 2: Export Field Boundary
1. Click on the field boundary
2. Select "Export" or "Download"
3. Choose format: **GeoJSON** or **Shapefile**
4. Save as `field_boundary.geojson`

### Step 3: Export Water Bodies
1. Enable the water bodies layer
2. Select water bodies near your field
3. Export as GeoJSON
4. Save as `water_bodies.geojson`

### Step 4: (Optional) Export Slope Data
1. Enable terrain/slope layer
2. Export areas with slope > 20%
3. Save as `slope_data.geojson`

## GeoJSON Format

### Field Boundary Format
```json
{
  "type": "FeatureCollection",
  "features": [
    {
      "type": "Feature",
      "geometry": {
        "type": "Polygon",
        "coordinates": [
          [[lon1, lat1], [lon2, lat2], ...]
        ]
      },
      "properties": {
        "fieldId": "unique_id",
        "fieldName": "Field Name",
        "area": 5.2
      }
    }
  ]
}
```

### Water Bodies Format
```json
{
  "type": "FeatureCollection",
  "features": [
    {
      "type": "Feature",
      "geometry": {
        "type": "LineString",
        "coordinates": [[lon1, lat1], [lon2, lat2], ...]
      },
      "properties": {
        "type": "stream",
        "name": "Creek Name"
      }
    }
  ]
}
```

## Coordinate System

- Use **WGS84** (EPSG:4326)
- Coordinates: [longitude, latitude]
- Example: [7.5025, 51.5000] = 7.5025°E, 51.5000°N

## File Naming

The application expects these specific filenames:
- `field_boundary.geojson` - Main field boundary
- `water_bodies.geojson` - Rivers, streams, ponds
- `slope_data.geojson` - (Optional) Steep slope areas

## Testing with Custom Coordinates

To test with your own location:
1. Find coordinates on Google Maps (right-click → coordinates)
2. Create a simple polygon around your test area
3. Add a water body feature nearby
4. Update the GeoJSON files with your coordinates

## Protected Zones

The application automatically calculates:
- **Forbidden Zone**: 0-5m from water (WHG regulation)
- **Restricted Zone**: 5-20m from water
- **Warning Zone**: Slopes > 20%

## Troubleshooting

**Error: "Cannot load field boundaries"**
- Check file exists in `data/` directory
- Verify JSON syntax is valid
- Ensure coordinates are in [lon, lat] order

**Error: "No protected zones calculated"**
- Check water bodies file contains valid features
- Verify coordinates overlap with field boundary
- Check coordinate system is WGS84

## Need Help?

See main project documentation:
- [FERTILIZATION_IMPLEMENTATION_PLAN.md](../../FERTILIZATION_IMPLEMENTATION_PLAN.md)
- [QUICK_START_SUMMARY.md](../../QUICK_START_SUMMARY.md)
