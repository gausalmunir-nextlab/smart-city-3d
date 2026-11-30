#include "core/Scene.h"

#include <algorithm>
#include <cmath>

#include "core/Config.h"
#include "core/FrameState.h"
#include "core/GLHeaders.h"
#include "core/Renderer.h"
#include "environment/Props.h"
#include "systems/LightingSystem.h"

namespace {
// ----- City layout constants (world units) --------------------------------
// Park (Zone D): 25 x 20 units in the south-east block.
constexpr float PARK_X0 = 15.0f, PARK_X1 = 40.0f, PARK_Z0 = 14.0f, PARK_Z1 = 34.0f;
constexpr float PARK_CX = (PARK_X0 + PARK_X1) * 0.5f, PARK_CZ = (PARK_Z0 + PARK_Z1) * 0.5f;
// Parking lot (Zone B) in the north-east block.
constexpr float LOT_X0 = 28.0f, LOT_X1 = 56.0f, LOT_Z0 = -52.0f, LOT_Z1 = -30.0f;

constexpr float LAMP_OFFSET = 6.9f;          // lamp distance from road centre line
constexpr float STREET_TREE_OFFSET = 8.3f;   // street-tree distance from road centre line

struct Footprint {
    float x0, z0, x1, z1;
};

Footprint footprintOf(float x, float z, float w, float d, float facing) {
    const bool rotated = std::fabs(std::fabs(std::fmod(facing, 180.0f)) - 90.0f) < 1.0f;
    const float hw = (rotated ? d : w) * 0.5f, hd = (rotated ? w : d) * 0.5f;
    return {x - hw, z - hd, x + hw, z + hd};
}

std::vector<Footprint> g_footprints;   // filled while creating buildings

bool blocked(float x, float z, float margin) {
    for (const auto& f : g_footprints) {
        if (x > f.x0 - margin && x < f.x1 + margin && z > f.z0 - margin && z < f.z1 + margin) return true;
    }
    if (x > PARK_X0 - 1.0f && x < PARK_X1 + 1.0f && z > PARK_Z0 - 1.0f && z < PARK_Z1 + 1.0f) return true;
    if (x > LOT_X0 - 1.5f && x < LOT_X1 + 1.5f && z > LOT_Z0 - 1.5f && z < LOT_Z1 + 1.5f) return true;
    return false;
}
}  // namespace

void Scene::initialize() {
    createBuildings();
    createVegetation();
    createStreetLights();
    traffic_.initialize();
    createVehicles();
}

void Scene::update(float /*deltaTime*/) {
    // Static scene: all time-dependent behaviour lives in the Simulation.
}

void Scene::reset() {
    traffic_.reset();
    vehicles_.reset();
}

// ---------------------------------------------------------------------------
// Construction
// ---------------------------------------------------------------------------
void Scene::createBuildings() {
    buildings_.clear();
    g_footprints.clear();

    struct Spec {
        BuildingType type;
        float x, z, w, h, d, facing;
        Color color;
        Color sign;
    };
    const Color noSign(0.8f, 0.15f, 0.15f);
    const Spec specs[] = {
        // --- Zone B: commercial (north-east) ---
        {BuildingType::OFFICE, 19.0f, -17.5f, 12.0f, 26.0f, 12.0f, 0.0f, Color(0.70f, 0.72f, 0.75f), noSign},
        {BuildingType::COMMERCIAL, 36.0f, -15.0f, 10.0f, 8.0f, 9.0f, 0.0f, Color(0.86f, 0.80f, 0.70f), Color(0.80f, 0.15f, 0.12f)},
        {BuildingType::COMMERCIAL, 50.0f, -15.0f, 9.0f, 7.0f, 9.0f, 0.0f, Color(0.74f, 0.82f, 0.86f), Color(0.10f, 0.45f, 0.75f)},
        {BuildingType::COMMERCIAL, 16.5f, -42.0f, 14.0f, 10.0f, 10.0f, -90.0f, Color(0.88f, 0.86f, 0.80f), Color(0.15f, 0.60f, 0.30f)},
        // --- Zone C: residential (north-west) ---
        {BuildingType::RESIDENTIAL, -17.0f, -17.0f, 12.0f, 18.0f, 10.0f, 0.0f, Color(0.85f, 0.72f, 0.58f), noSign},
        {BuildingType::RESIDENTIAL, -36.0f, -17.0f, 10.0f, 12.0f, 10.0f, 0.0f, Color(0.80f, 0.58f, 0.50f), noSign},
        {BuildingType::RESIDENTIAL, -52.0f, -16.0f, 8.0f, 8.5f, 8.0f, 0.0f, Color(0.92f, 0.88f, 0.76f), noSign},
        {BuildingType::RESIDENTIAL, -17.0f, -40.0f, 12.0f, 22.0f, 10.0f, 90.0f, Color(0.68f, 0.66f, 0.62f), noSign},
        // --- Zone C: residential + shops (south-west) ---
        {BuildingType::RESIDENTIAL, -17.0f, 17.0f, 12.0f, 15.0f, 10.0f, 180.0f, Color(0.78f, 0.74f, 0.66f), noSign},
        {BuildingType::COMMERCIAL, -36.0f, 15.0f, 10.0f, 7.0f, 8.0f, 180.0f, Color(0.90f, 0.84f, 0.62f), Color(0.85f, 0.45f, 0.10f)},
        {BuildingType::RESIDENTIAL, -17.0f, 40.0f, 12.0f, 20.0f, 10.0f, 90.0f, Color(0.62f, 0.70f, 0.74f), noSign},
        {BuildingType::RESIDENTIAL, -45.0f, 42.0f, 8.0f, 9.0f, 8.0f, 180.0f, Color(0.86f, 0.66f, 0.56f), noSign},
        // --- South-east, around the park ---
        {BuildingType::RESIDENTIAL, 50.0f, 18.0f, 9.0f, 11.0f, 9.0f, 180.0f, Color(0.82f, 0.78f, 0.70f), noSign},
        {BuildingType::OFFICE, 16.0f, 50.0f, 12.0f, 16.0f, 10.0f, -90.0f, Color(0.60f, 0.64f, 0.70f), noSign},
    };

    int seed = 11;
    for (const Spec& s : specs) {
        Building b(s.type, s.x, s.z, s.w, s.h, s.d, s.color, s.facing);
        b.setSeed(seed++);
        b.setSignColor(s.sign);
        buildings_.push_back(b);
        g_footprints.push_back(footprintOf(s.x, s.z, s.w, s.d, s.facing));
    }
}

void Scene::createVegetation() {
    trees_.clear();
    int seed = 1;

    // Street trees on every sidewalk arm.
    const float dists[] = {20.0f, 32.0f, 44.0f, 56.0f};
    for (float d : dists) {
        for (int side = -1; side <= 1; side += 2) {
            const float o = side * STREET_TREE_OFFSET;
            trees_.emplace_back(o, -d, 0.75f, TreeStyle::ROUND, seed++);
            trees_.emplace_back(o, d, 0.75f, TreeStyle::ROUND, seed++);
            trees_.emplace_back(-d, o, 0.75f, TreeStyle::ROUND, seed++);
            trees_.emplace_back(d, o, 0.75f, TreeStyle::ROUND, seed++);
        }
    }

    // Jittered grid of yard trees inside the blocks, avoiding buildings, park and lot.
    for (float x = -57.0f; x <= 57.0f; x += 8.0f) {
        for (float z = -57.0f; z <= 57.0f; z += 8.0f) {
            const int ix = static_cast<int>(x), iz = static_cast<int>(z);
            const float tx = x + (MathUtils::hash01(ix, iz, 1) - 0.5f) * 4.0f;
            const float tz = z + (MathUtils::hash01(ix, iz, 2) - 0.5f) * 4.0f;
            if (std::fabs(tx) < 12.5f || std::fabs(tz) < 12.5f) continue;   // keep road sides clear
            if (std::fabs(tx) > 58.0f || std::fabs(tz) > 58.0f) continue;
            if (MathUtils::hash01(ix, iz, 3) > 0.55f) continue;
            if (blocked(tx, tz, 2.2f)) continue;
            const TreeStyle style = MathUtils::hash01(ix, iz, 4) < 0.45f ? TreeStyle::CONIFER : TreeStyle::ROUND;
            trees_.emplace_back(tx, tz, 0.85f + 0.4f * MathUtils::hash01(ix, iz, 5), style, seed++);
        }
    }

    // Park trees around its edge.
    const float parkTrees[][2] = {{17.0f, 16.0f}, {38.0f, 16.0f}, {17.0f, 32.0f}, {38.0f, 32.0f},
                                  {21.0f, 16.5f}, {34.0f, 31.5f}, {16.5f, 20.0f}, {38.5f, 28.0f},
                                  {33.5f, 16.5f}, {21.5f, 31.5f}};
    int i = 0;
    for (const auto& p : parkTrees) {
        trees_.emplace_back(p[0], p[1], 1.0f + 0.15f * (i % 3), i % 4 == 0 ? TreeStyle::CONIFER : TreeStyle::ROUND, seed++);
        ++i;
    }

    // Conifers along the outer city boundary.
    for (float s = -54.0f; s <= 54.0f; s += 12.0f) {
        if (std::fabs(s) < 12.0f) continue;
        const float edge = 63.5f;
        trees_.emplace_back(s, -edge, 1.1f, TreeStyle::CONIFER, seed++);
        trees_.emplace_back(s, edge, 1.1f, TreeStyle::CONIFER, seed++);
        trees_.emplace_back(-edge, s, 1.1f, TreeStyle::CONIFER, seed++);
        trees_.emplace_back(edge, s, 1.1f, TreeStyle::CONIFER, seed++);
    }
}

void Scene::createStreetLights() {
    streetLights_.clear();
    // Nearest lamps first so that the primary (GL-lit) lamps are the first four.
    const float plusSide[] = {14.0f, 38.0f};
    const float minusSide[] = {26.0f, 50.0f};
    for (float d : plusSide) {
        streetLights_.emplace_back(LAMP_OFFSET, -d, -90.0f);    // north arm, east side
        streetLights_.emplace_back(-LAMP_OFFSET, d, 90.0f);     // south arm, west side
        streetLights_.emplace_back(d, LAMP_OFFSET, 0.0f);       // east arm, south side
        streetLights_.emplace_back(-d, -LAMP_OFFSET, 180.0f);   // west arm, north side
    }
    for (float d : minusSide) {
        streetLights_.emplace_back(-LAMP_OFFSET, -d, 90.0f);
        streetLights_.emplace_back(LAMP_OFFSET, d, -90.0f);
        streetLights_.emplace_back(d, -LAMP_OFFSET, 180.0f);
        streetLights_.emplace_back(-d, LAMP_OFFSET, 0.0f);
    }
}

void Scene::createVehicles() {
    vehicles_.clear();
    parkedCars_.clear();

    const float E = Config::ROUTE_EXTENT;
    const float L = Config::LANE_OFFSET;
    const float H = Config::ROAD_HALF_WIDTH;
    const float R = H - L;   // right-turn radius (3)

    auto straight = [](Waypoint a, Waypoint b) { return VehicleRoute({a, b}); };
    auto rightTurn = [&](Waypoint start, Waypoint entry, float cx, float cz, float a0, float a1, Waypoint end) {
        std::vector<Waypoint> pts{start, entry};
        VehicleRoute::appendArc(pts, cx, cz, R, a0, a1, 8);
        pts.push_back(end);
        return VehicleRoute(pts);
    };

    // Right-hand traffic lanes:
    //   southbound x = -3, northbound x = +3, eastbound z = +3, westbound z = -3
    const VehicleRoute sbStraight = straight({-L, -E}, {-L, E});
    const VehicleRoute nbStraight = straight({L, E}, {L, -E});
    const VehicleRoute ebStraight = straight({-E, L}, {E, L});
    const VehicleRoute wbStraight = straight({E, -L}, {-E, -L});
    const VehicleRoute sbRight = rightTurn({-L, -E}, {-L, -H}, -H, -H, 0.0f, 90.0f, {-E, -L});
    const VehicleRoute nbRight = rightTurn({L, E}, {L, H}, H, H, 180.0f, 270.0f, {E, L});
    const VehicleRoute ebRight = rightTurn({-E, L}, {-H, L}, -H, H, -90.0f, 0.0f, {-L, E});
    const VehicleRoute wbRight = rightTurn({E, -L}, {H, -L}, H, -H, 90.0f, 180.0f, {L, -E});

    struct CarSpec {
        const VehicleRoute* route;
        float speed, start;
        Color color;
        bool taxi;
    };
    const CarSpec cars[] = {
        {&sbStraight, 9.0f, 20.0f, Color(0.78f, 0.08f, 0.08f), false},   // red
        {&sbRight, 8.5f, 45.0f, Color(0.92f, 0.92f, 0.90f), false},      // white
        {&sbStraight, 9.0f, 70.0f, Color(0.40f, 0.18f, 0.55f), false},   // purple
        {&nbStraight, 9.5f, 25.0f, Color(0.10f, 0.25f, 0.70f), false},   // blue
        {&nbRight, 8.0f, 50.0f, Color(0.98f, 0.78f, 0.10f), true},       // taxi
        {&nbStraight, 9.0f, 5.0f, Color(0.05f, 0.50f, 0.50f), false},    // teal
        {&ebStraight, 9.0f, 30.0f, Color(0.10f, 0.50f, 0.20f), false},   // green
        {&ebRight, 8.5f, 55.0f, Color(0.70f, 0.72f, 0.75f), false},      // silver
        {&wbStraight, 9.2f, 35.0f, Color(0.90f, 0.42f, 0.08f), false},   // orange
        {&wbRight, 8.8f, 10.0f, Color(0.15f, 0.15f, 0.17f), false},      // black
    };
    for (const CarSpec& c : cars) {
        auto car = std::make_unique<Car>(*c.route, c.speed, c.start, c.color);
        car->setTaxi(c.taxi);
        vehicles_.addVehicle(std::move(car));
    }

    // Parked cars in the commercial parking lot (static).
    const Color parkedColors[] = {Color(0.55f, 0.06f, 0.08f), Color(0.85f, 0.85f, 0.83f), Color(0.12f, 0.2f, 0.4f),
                                  Color(0.3f, 0.3f, 0.32f), Color(0.6f, 0.55f, 0.4f), Color(0.1f, 0.35f, 0.25f),
                                  Color(0.9f, 0.9f, 0.9f)};
    const int row1[] = {0, 2, 3, 6};
    const int row2[] = {1, 4, 7};
    int ci = 0;
    for (int k : row1) {
        Car car;
        car.setColor(parkedColors[ci].r, parkedColors[ci].g, parkedColors[ci].b);
        car.setParked(LOT_X0 + 1.9f + 2.8f * k, LOT_Z0 + 2.8f, 0.0f);
        parkedCars_.push_back(car);
        ci = (ci + 1) % 7;
    }
    for (int k : row2) {
        Car car;
        car.setColor(parkedColors[ci].r, parkedColors[ci].g, parkedColors[ci].b);
        car.setParked(LOT_X0 + 1.9f + 2.8f * k, LOT_Z1 - 2.8f, 180.0f);
        parkedCars_.push_back(car);
        ci = (ci + 1) % 7;
    }
}

std::vector<Vec3> Scene::getPrimaryLampPositions(std::size_t count) const {
    std::vector<Vec3> out;
    for (std::size_t i = 0; i < streetLights_.size() && i < count; ++i) out.push_back(streetLights_[i].getLampPosition());
    return out;
}

// ---------------------------------------------------------------------------
// Rendering (PRD 5.4 order)
// ---------------------------------------------------------------------------
void Scene::render(const LightingSystem& lighting) const {
    renderEnvironment(lighting);    // sky, ground, roads, sidewalks
    renderBuildings();
    for (const auto& t : trees_) t.render();
    renderPark();
    for (const auto& s : streetLights_) s.render();
    renderRoadsideObjects();
    renderTrafficLights();
    renderVehicles();
    renderGlowPass();
}

void Scene::renderEnvironment(const LightingSystem& lighting) const {
    sky_.render(lighting.getSkyTopColor(), lighting.getSkyHorizonColor(), lighting.getNightFactor());
    ground_.render();
    road_.render();
    Props::drawParkingLot(LOT_X0, LOT_Z0, LOT_X1, LOT_Z1);
}

void Scene::renderBuildings() const {
    for (const auto& b : buildings_) b.render();
}

void Scene::renderVehicles() const {
    vehicles_.render();
    for (const auto& c : parkedCars_) c.render();
}

void Scene::renderTrafficLights() const { traffic_.render(); }

void Scene::renderPark() const {
    const float y = 0.03f;
    Renderer::setSpecular(0.0f, 1.0f);
    // Lush park lawn
    Renderer::setColor(0.30f, 0.58f, 0.24f);
    Renderer::drawQuadXZ(PARK_X0, PARK_Z0, PARK_X1, PARK_Z1, y);

    // Walking paths: a cross and a ring around the fountain.
    Renderer::setColor(0.78f, 0.72f, 0.58f);
    Renderer::drawQuadXZ(PARK_X0, PARK_CZ - 1.0f, PARK_X1, PARK_CZ + 1.0f, y + 0.01f);
    Renderer::drawQuadXZ(PARK_CX - 1.0f, PARK_Z0, PARK_CX + 1.0f, PARK_Z1, y + 0.01f);
    glPushMatrix();
    glTranslatef(PARK_CX, y + 0.02f, PARK_CZ);
    Renderer::drawDiskXZ(0.0f, 5.4f, 40);
    glPopMatrix();
    // Flower beds
    Renderer::setColor(0.75f, 0.25f, 0.35f);
    glPushMatrix(); glTranslatef(PARK_CX - 7.5f, y + 0.01f, PARK_CZ - 5.0f); Renderer::drawDiskXZ(0.0f, 1.4f, 20); glPopMatrix();
    Renderer::setColor(0.92f, 0.75f, 0.2f);
    glPushMatrix(); glTranslatef(PARK_CX + 7.5f, y + 0.01f, PARK_CZ + 5.0f); Renderer::drawDiskXZ(0.0f, 1.4f, 20); glPopMatrix();

    Props::drawFountain(PARK_CX, PARK_CZ, FrameState::get().simTime);

    // Benches facing the fountain ring
    Props::drawBench(PARK_CX, PARK_CZ - 7.0f, 0.0f);
    Props::drawBench(PARK_CX, PARK_CZ + 7.0f, 180.0f);
    Props::drawBench(PARK_CX - 7.5f, PARK_CZ + 2.2f, 180.0f);
    Props::drawBench(PARK_CX + 7.5f, PARK_CZ - 2.2f, 0.0f);

    // Low hedges around the park with gaps for the path entrances.
    Renderer::setColor(0.18f, 0.40f, 0.17f);
    auto hedge = [](float x0, float z0, float x1, float z1) {
        glPushMatrix();
        glTranslatef((x0 + x1) * 0.5f, 0.0f, (z0 + z1) * 0.5f);
        Renderer::drawCube(x1 - x0, 0.8f, z1 - z0);
        glPopMatrix();
    };
    hedge(PARK_X0, PARK_Z0 - 0.3f, PARK_CX - 1.4f, PARK_Z0 + 0.3f);
    hedge(PARK_CX + 1.4f, PARK_Z0 - 0.3f, PARK_X1, PARK_Z0 + 0.3f);
    hedge(PARK_X0, PARK_Z1 - 0.3f, PARK_CX - 1.4f, PARK_Z1 + 0.3f);
    hedge(PARK_CX + 1.4f, PARK_Z1 - 0.3f, PARK_X1, PARK_Z1 + 0.3f);
    hedge(PARK_X0 - 0.3f, PARK_Z0, PARK_X0 + 0.3f, PARK_CZ - 1.4f);
    hedge(PARK_X0 - 0.3f, PARK_CZ + 1.4f, PARK_X0 + 0.3f, PARK_Z1);
    hedge(PARK_X1 - 0.3f, PARK_Z0, PARK_X1 + 0.3f, PARK_CZ - 1.4f);
    hedge(PARK_X1 - 0.3f, PARK_CZ + 1.4f, PARK_X1 + 0.3f, PARK_Z1);

    Props::drawTrashBin(PARK_CX + 2.0f, PARK_Z0 - 0.0f + 1.2f);
}

void Scene::renderRoadsideObjects() const {
    // Speed-limit signs facing incoming traffic on each approach.
    Props::drawRoadSign(-8.4f, -24.0f, 180.0f, Props::SignType::SPEED_LIMIT);
    Props::drawRoadSign(8.4f, 24.0f, 0.0f, Props::SignType::SPEED_LIMIT);
    Props::drawRoadSign(24.0f, -8.4f, 90.0f, Props::SignType::SPEED_LIMIT);
    Props::drawRoadSign(-24.0f, 8.4f, -90.0f, Props::SignType::SPEED_LIMIT);
    // Pedestrian crossing signs on the exit side of each crosswalk.
    Props::drawRoadSign(8.4f, -13.0f, 180.0f, Props::SignType::PEDESTRIAN);
    Props::drawRoadSign(-8.4f, 13.0f, 0.0f, Props::SignType::PEDESTRIAN);
    Props::drawRoadSign(13.0f, 8.4f, 90.0f, Props::SignType::PEDESTRIAN);
    Props::drawRoadSign(-13.0f, -8.4f, -90.0f, Props::SignType::PEDESTRIAN);
    // A stop sign at the parking lot exit.
    Props::drawRoadSign(LOT_X0 - 0.8f, LOT_Z1 + 1.0f, -90.0f, Props::SignType::STOP);

    Props::drawBusStop(38.0f, -7.9f, 0.0f);
    Props::drawTrashBin(35.5f, -8.4f);
    Props::drawTrashBin(-8.2f, 30.0f);
    Props::drawHydrant(8.0f, -29.0f);
    Props::drawHydrant(-8.0f, 35.0f);
    Props::drawHydrant(29.0f, 8.0f);
    Props::drawHydrant(-41.0f, -8.0f);
}

void Scene::renderGlowPass() const {
    if (FrameState::get().nightFactor <= 0.05f) return;
    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_FOG);
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE);   // additive light
    glDepthMask(GL_FALSE);
    for (const auto& s : streetLights_) s.renderGlow();
    vehicles_.renderGlow();
    glPopAttrib();
}
