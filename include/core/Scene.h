#pragma once

#include <vector>

#include "environment/Building.h"
#include "environment/Ground.h"
#include "environment/Road.h"
#include "environment/Sky.h"
#include "environment/StreetLight.h"
#include "environment/Tree.h"
#include "traffic/TrafficController.h"
#include "vehicles/Car.h"
#include "vehicles/VehicleManager.h"

class LightingSystem;

// Creates and owns every object in the city and renders them in the order
// defined by PRD 5.4.
class Scene {
public:
    void initialize();
    void update(float deltaTime);   // scene-level (non-simulation) updates
    void render(const LightingSystem& lighting) const;
    void reset();

    void renderEnvironment(const LightingSystem& lighting) const;
    void renderBuildings() const;
    void renderVehicles() const;
    void renderTrafficLights() const;
    void renderGlowPass() const;

    TrafficController& getTrafficController() { return traffic_; }
    const TrafficController& getTrafficController() const { return traffic_; }
    VehicleManager& getVehicleManager() { return vehicles_; }
    const VehicleManager& getVehicleManager() const { return vehicles_; }

    // Bulb positions of the lamps nearest the intersection (for GL point lights).
    std::vector<Vec3> getPrimaryLampPositions(std::size_t count) const;
    std::size_t getBuildingCount() const { return buildings_.size(); }

private:
    void createBuildings();
    void createVegetation();
    void createStreetLights();
    void createVehicles();
    void renderPark() const;
    void renderRoadsideObjects() const;

    Sky sky_;
    Ground ground_;
    Road road_;
    std::vector<Building> buildings_;
    std::vector<Tree> trees_;
    std::vector<StreetLight> streetLights_;
    std::vector<Car> parkedCars_;
    TrafficController traffic_;
    VehicleManager vehicles_;
};
