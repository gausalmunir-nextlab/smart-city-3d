#pragma once

// Small reusable roadside / park objects (Zone D and Zone E).
// Each function draws one object at (x, z) rotated by rotDeg about +Y.
namespace Props {

enum class SignType {
    STOP,
    SPEED_LIMIT,
    PEDESTRIAN
};

void drawBench(float x, float z, float rotDeg);
void drawTrashBin(float x, float z);
void drawHydrant(float x, float z);
void drawRoadSign(float x, float z, float rotDeg, SignType type);
void drawBusStop(float x, float z, float rotDeg);
void drawFountain(float x, float z, float time);
// Parking lot: asphalt rectangle with painted bays along its long side.
void drawParkingLot(float x0, float z0, float x1, float z1);

}  // namespace Props
