// team24 - Central Prison (Phase 1: Build the Plot)
//
// Coordinates are plot-local metres:
// x from -width/2 to +width/2, z from -depth/2 (back) to +depth/2 (street gate),
// y up from 0 to 40.

#include <algorithm>
#include <cmath>

#include <citylab/CityLab.h>

#include "AdminBuilding.h"
#include "Cellblock.h"
#include "Courtyard.h"
#include "Gatehouse.h"
#include "Perimeter.h"
#include "PrisonTypes.h"
#include "Signboard.h"
#include "Watchtower.h"

namespace team24 {

using namespace citylab;

class PrisonZone : public Zone {
public:
    void init(Context& ctx) override {
        const PlotInfo& plot = ctx.plot();
        layout_.plotWidth = plot.width;
        layout_.plotDepth = plot.depth;
        layout_.halfW = plot.width * 0.5f;
        layout_.halfD = plot.depth * 0.5f;
        layout_.gateHalfClear = plot.gateWidth * 0.5f + fence_dim::kGateClearMargin;
        layout_.fenceX = layout_.halfW - fence_dim::kPlotInset;
        layout_.fenceZ = layout_.halfD - fence_dim::kPlotInset;

        layout_.grassTexture = createGrassTexture(ctx);
        constexpr unsigned char kSignBg[3] = {24, 30, 42};
        constexpr unsigned char kSignBorder[3] = {224, 174, 42};
        constexpr unsigned char kSignText[3] = {244, 246, 250};
        layout_.gatehouseSignTexture = createSignTexture(ctx, "SECURITY GATE", kSignBg, kSignBorder, kSignText);
        layout_.adminSignTexture = createSignTexture(ctx, "ADMINISTRATION", kSignBg, kSignBorder, kSignText);
        layout_.cellblockSignTexture = createSignTexture(ctx, "CELLBLOCK", kSignBg, kSignBorder, kSignText);

        buildPerimeterLayout();
        buildWatchtowerLayout();
        buildLawnLayout();
        buildGatehouseLayout();
        buildAdminBuildingLayout();
        buildCellblockLayout();
        buildCourtyardDetailsLayout();
        registerColliders(ctx);

        if (staticDisplayList_ != 0) {
            glDeleteLists(staticDisplayList_, 1);
            staticDisplayList_ = 0;
        }
        staticDisplayList_ = glGenLists(1);
        if (staticDisplayList_ != 0) {
            glNewList(staticDisplayList_, GL_COMPILE);
            renderStaticScene();
            glEndList();
        }

        ctx.log("initialized Central Prison (all enterable buildings & signs) on plot " + plot.id);
    }

    void update(const Frame&) override {}

    void draw(const Context&) const override {
        if (staticDisplayList_ != 0) {
            glCallList(staticDisplayList_);
        } else {
            renderStaticScene();
        }
    }

    void reset() override {}
    void onKey(int) override {}

private:
    void renderStaticScene() const {
        drawGround(layout_);
        drawPerimeterFence(layout_);
        for (const WatchtowerSpec& tower : layout_.watchtowers) {
            drawWatchtower(tower);
        }
        for (const GatehouseSpec& g : layout_.gatehouses) {
            drawSecurityGatehouse(g, layout_.gatehouseSignTexture);
        }
        drawAdminBuilding(layout_.adminBuilding, layout_.adminSignTexture);
        drawCellblock(layout_.cellblock, layout_.cellblockSignTexture);
        drawCourtyardDetails(layout_);

        // Transparent see-through window glass pass rendered after all opaque walls & interiors.
        glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT | GL_CURRENT_BIT);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        for (const GatehouseSpec& g : layout_.gatehouses) {
            drawGatehouseGlass(g);
        }
        drawAdminBuildingGlass(layout_.adminBuilding);
        drawCellblockGlass(layout_.cellblock);
        glPopAttrib();
    }
    void buildPerimeterLayout() {
        const float fx = layout_.fenceX;
        const float fz = layout_.fenceZ;
        const float gateX = layout_.gateHalfClear;

        layout_.fenceSegments = {
            {-fx, -fz, fx, -fz, true, true},
            {-fx, -fz, -fx, fz, false, true},
            {fx, -fz, fx, fz, false, true},
            {-fx, fz, -gateX, fz, false, false},
            {gateX, fz, fx, fz, false, false},
        };
    }

    void buildWatchtowerLayout() {
        constexpr float kTowerInsetFromPlot = 4.30f;
        const float tx = layout_.halfW - kTowerInsetFromPlot;
        const float tz = layout_.halfD - kTowerInsetFromPlot;

        layout_.watchtowers = {{
            {-tx, -tz, 45.0f},
            {tx, -tz, -45.0f},
            {-tx, tz, 135.0f},
            {tx, tz, -135.0f},
        }};
    }

    void buildLawnLayout() {
        const float innerMaxX = layout_.halfW - 6.8f;  // clears watchtowers and side strips
        const float frontLawnZ = layout_.halfD - 14.5f;  // ~35.5 m

        // Front-west lawn wing (west of West Gatehouse, symmetric with Front-east lawn)
        const float frontSideStart = 15.2f;
        const float frontSideW = std::max(6.0f, innerMaxX - frontSideStart);
        layout_.lawnBeds.push_back(
            {-(frontSideStart + frontSideW * 0.5f), frontLawnZ, frontSideW, 17.5f, 2.5f, true, true});

        // Front-east lawn wing (east of East Gatehouse)
        layout_.lawnBeds.push_back(
            {frontSideStart + frontSideW * 0.5f, frontLawnZ, frontSideW, 17.5f, 2.5f, true, true});

        // Unified fenced Exercise Yard grass field on the east compound (26 x 45 m).
        layout_.lawnBeds.push_back({23.5f, 2.0f, 26.0f, 45.0f, 2.6f, true, false});

        // West courtyard lawns (inset cleanly to x in [-35.5, -14.5] so west corridor fits beside fence)
        const float westW = std::max(8.0f, layout_.halfW - 19.0f);
        const float westCx = -14.5f - westW * 0.5f;
        layout_.lawnBeds.push_back({westCx, 1.5f, westW, 10.0f, 2.5f, false, true});
        layout_.lawnBeds.push_back({westCx, -13.5f, westW, 11.5f, 2.5f, false, true});

        // Rear lawn belt behind the back patrol road (widened to enclose the twin symmetric water tower compounds)
        const float rearW = layout_.plotWidth - 18.0f;
        layout_.lawnBeds.push_back({0.0f, -44.7f, rearW, 6.2f, 2.5f, false, true});
    }

    void buildGatehouseLayout() {
        const float gz = layout_.halfD - 14.5f;
        const float bx = layout_.gateHalfClear - 0.10f;
        // Two facing security checkpoints across the full-width entrance road, both with boom barriers.
        layout_.gatehouses = {{
            {10.2f, gz, 0.0f, bx, gz, -42.0f, -82.0f},
            {-10.2f, gz, 180.0f, -bx, gz, -42.0f, -82.0f},
        }};
    }

    void buildAdminBuildingLayout() {
        layout_.adminBuilding.x = -22.0f;
        layout_.adminBuilding.z = 16.0f;
        layout_.adminBuilding.yawDeg = 90.0f;
        layout_.adminBuilding.doorAngleDeg = 82.0f;
    }

    void buildCellblockLayout() {
        layout_.cellblock.x = 0.0f;
        layout_.cellblock.z = -29.0f;
        layout_.cellblock.yawDeg = 0.0f;
        layout_.cellblock.floors = 3;
        layout_.cellblock.width = 38.0f;
        layout_.cellblock.depth = 13.0f;
        layout_.cellblock.floorHeight = 3.60f;
    }

    void buildCourtyardDetailsLayout() {
        // All 7 trees use our recursive L-system fractal generator placed asymmetrically across the
        // non-prisoner front & west lawns (rear lawn hosts the two symmetric fenced water towers).
        layout_.trees = {
            {-27.2f, 37.5f, 25.0f, 1.12f},   // Front-west lawn (back-left)
            {-18.8f, 31.2f, 140.0f, 0.88f},  // Front-west lawn (front-right smaller)
            {29.0f, 31.8f, -55.0f, 1.04f},   // Front-east lawn (front-right)
            {20.5f, 40.5f, 80.0f, 1.18f},    // Front-east lawn (back-left taller)
            {-28.5f, 1.8f, 15.0f, 1.02f},    // West garden south bed
            {-19.8f, -15.0f, -110.0f, 1.06f},// West garden north bed (inner)
            {-30.2f, -10.8f, 45.0f, 0.86f},  // West garden north bed (outer smaller)
        };

        // 12 compound security lamps along entry driveway, central plaza, exercise yard, and rear patrol road.
        layout_.securityLamps = {
            {-5.8f, 41.0f, 90.0f, 1.00f},
            {-5.8f, 26.0f, 90.0f, 1.00f},
            {5.8f, 26.0f, -90.0f, 1.00f},
            {-9.5f, 19.5f, 90.0f, 0.92f},
            {9.2f, 19.5f, -90.0f, 0.92f},
            {-9.5f, -2.0f, 90.0f, 1.08f},
            {9.2f, -2.0f, -90.0f, 1.08f},
            {35.8f, -14.0f, -90.0f, 1.12f},
            {35.8f, 6.0f, -90.0f, 1.12f},
            {-9.5f, -19.0f, 90.0f, 0.95f},
            {9.2f, -19.0f, -90.0f, 0.95f},
            {0.0f, -41.5f, 180.0f, 0.90f},
        };
    }

    void registerColliders(Context& ctx) const {
        const float fx = layout_.fenceX;
        const float fz = layout_.fenceZ;
        const float gateX = layout_.gateHalfClear;
        constexpr float kFenceColHalf = 0.35f;
        constexpr float kFenceColTop = 4.50f;

        // Perimeter fence colliders (gate opening [-gateX, +gateX] remains clear).
        ctx.addCollider({-fx - kFenceColHalf, 0.0f, -fz - kFenceColHalf},
                        {fx + kFenceColHalf, kFenceColTop, -fz + kFenceColHalf});
        ctx.addCollider({-fx - kFenceColHalf, 0.0f, -fz},
                        {-fx + kFenceColHalf, kFenceColTop, fz + kFenceColHalf});
        ctx.addCollider({fx - kFenceColHalf, 0.0f, -fz},
                        {fx + kFenceColHalf, kFenceColTop, fz + kFenceColHalf});
        ctx.addCollider({-fx, 0.0f, fz - kFenceColHalf},
                        {-gateX + 0.35f, kFenceColTop, fz + kFenceColHalf});
        ctx.addCollider({gateX - 0.35f, 0.0f, fz - kFenceColHalf},
                        {fx, kFenceColTop, fz + kFenceColHalf});

        // 4 corner watchtower colliders.
        constexpr float kTowerColHalf = 2.25f;
        constexpr float kTowerColTop = 14.50f;
        for (const WatchtowerSpec& t : layout_.watchtowers) {
            ctx.addCollider({t.x - kTowerColHalf, 0.0f, t.z - kTowerColHalf},
                            {t.x + kTowerColHalf, kTowerColTop, t.z + kTowerColHalf});
        }

        // Twin facing Gatehouse booths (open doorways, furnished interiors, canopies, and dual boom barriers).
        for (const GatehouseSpec& g : layout_.gatehouses) {
            auto addGateBox = [&](float x0, float y0, float z0, float x1, float y1, float z1) {
                const float rad = g.yawDeg * (kPi / 180.0f);
                const float co = std::cos(rad), si = std::sin(rad);
                auto xf = [&](float lx, float lz) {
                    return glm::vec2{g.x + lx * co + lz * si, g.z - lx * si + lz * co};
                };
                const glm::vec2 p0 = xf(x0, z0), p1 = xf(x1, z1), p2 = xf(x0, z1), p3 = xf(x1, z0);
                ctx.addCollider({std::min({p0.x, p1.x, p2.x, p3.x}), y0, std::min({p0.y, p1.y, p2.y, p3.y})},
                                {std::max({p0.x, p1.x, p2.x, p3.x}), y1, std::max({p0.y, p1.y, p2.y, p3.y})});
            };
            addGateBox(-2.65f, 0.0f, -2.35f, 2.65f, 0.28f, 2.35f);
            addGateBox(-2.60f, 0.28f, -2.30f, 2.60f, 4.5f, -2.08f);
            addGateBox(-2.60f, 0.28f, 2.08f, 2.60f, 4.5f, 2.30f);
            addGateBox(2.38f, 0.28f, -2.30f, 2.60f, 4.5f, 2.30f);
            addGateBox(-2.60f, 0.28f, -2.30f, -2.38f, 4.5f, 0.65f);
            addGateBox(-2.60f, 0.28f, 2.00f, -2.38f, 4.5f, 2.30f);
            // Open inward-swung booth entry door (hinged at (-2.60, 0.28, 2.00), swung -82 deg inward).
            addGateBox(-2.60f, 0.28f, 1.76f, -1.25f, 2.48f, 2.05f);
            addGateBox(-1.55f, 0.28f, -2.00f, -0.70f, 1.5f, -0.15f);
            addGateBox(1.85f, 0.28f, -1.30f, 2.35f, 2.5f, 1.35f);
            addGateBox(-4.65f, 0.0f, -2.85f, -4.45f, 3.8f, -2.30f);
            addGateBox(-4.65f, 0.0f, 2.30f, -4.45f, 3.8f, 2.85f);
            ctx.addCollider({g.barrierX - 0.35f, 0.0f, g.barrierZ - 0.35f},
                            {g.barrierX + 0.35f, 1.5f, g.barrierZ + 0.35f});
        }

        // Admin & Visitation Building walkable colliders (local-to-plot rotated around y by spec.yawDeg).
        const AdminBuildingSpec& a = layout_.adminBuilding;
        auto addAdminBox = [&](float x0, float y0, float z0, float x1, float y1, float z1) {
            const float rad = a.yawDeg * (kPi / 180.0f);
            const float c = std::cos(rad), s = std::sin(rad);
            auto xform = [&](float lx, float lz) {
                return glm::vec2{a.x + lx * c + lz * s, a.z - lx * s + lz * c};
            };
            const glm::vec2 p0 = xform(x0, z0);
            const glm::vec2 p1 = xform(x1, z1);
            const glm::vec2 p2 = xform(x0, z1);
            const glm::vec2 p3 = xform(x1, z0);
            const float minX = std::min({p0.x, p1.x, p2.x, p3.x});
            const float maxX = std::max({p0.x, p1.x, p2.x, p3.x});
            const float minZ = std::min({p0.y, p1.y, p2.y, p3.y});
            const float maxZ = std::max({p0.y, p1.y, p2.y, p3.y});
            ctx.addCollider({minX, y0, minZ}, {maxX, y1, maxZ});
        };

        // Ground plinth + 4 front porch steps (each 0.15 m high -> steppable).
        addAdminBox(-8.15f, 0.0f, -5.65f, 8.15f, 0.60f, 5.65f);
        addAdminBox(-2.40f, 0.0f, 5.50f, 2.40f, 0.60f, 7.48f);  // top landing + 4th step tread
        for (int i = 0; i < 3; ++i) {
            const float topY = static_cast<float>(i + 1) * 0.15f;
            const float zF = 8.62f - static_cast<float>(i) * 0.38f;
            addAdminBox(-2.40f, 0.0f, zF - 0.38f, 2.40f, topY, zF);
        }
        // Exterior walls (front doorway [-0.85, +0.85] & back prisoner visitation doorway [5.25, 7.05] open).
        addAdminBox(-8.00f, 0.60f, -5.50f, 5.25f, 4.10f, -5.24f);   // back-west ground
        addAdminBox(7.05f, 0.60f, -5.50f, 8.00f, 4.10f, -5.24f);    // back-east ground
        addAdminBox(-8.00f, 3.10f, -5.50f, 8.00f, 8.20f, -5.24f);   // back 2nd floor + lintel
        addAdminBox(-8.00f, 0.60f, -5.50f, -7.74f, 8.20f, 5.50f);   // left wall
        addAdminBox(7.74f, 0.60f, -5.50f, 8.00f, 8.20f, 5.50f);     // right wall
        addAdminBox(-8.00f, 0.60f, 5.24f, -0.85f, 4.10f, 5.50f);    // front-left ground
        addAdminBox(0.85f, 0.60f, 5.24f, 8.00f, 4.10f, 5.50f);      // front-right ground
        addAdminBox(-8.00f, 3.06f, 5.24f, 8.00f, 8.20f, 5.50f);     // front 2nd floor + lintel
        // Open front entrance door (outward onto porch) & open prisoner visitation door (inward).
        addAdminBox(-0.84f, 0.60f, 5.50f, -0.54f, 2.96f, 7.12f);
        addAdminBox(6.66f, 0.60f, -5.24f, 7.04f, 3.05f, -3.77f);
        // Portico columns + interior divider wall (archway z in [-1.30, +1.30] open).
        addAdminBox(-2.22f, 0.60f, 6.64f, -1.88f, 4.10f, 6.96f);
        addAdminBox(1.88f, 0.60f, 6.64f, 2.22f, 4.10f, 6.96f);
        addAdminBox(1.30f, 0.60f, -5.20f, 1.50f, 4.10f, -1.30f);
        addAdminBox(1.30f, 0.60f, 1.30f, 1.50f, 4.10f, 5.20f);
        // Interior furniture + wall-to-wall, floor-to-ceiling sealed Visitation barrier.
        addAdminBox(-2.60f, 0.60f, -2.05f, -0.20f, 1.50f, -1.15f);
        addAdminBox(4.05f, 0.60f, -5.24f, 5.15f, 4.10f, 5.24f);
        addAdminBox(3.70f, 4.38f, -2.90f, 5.90f, 5.40f, -2.10f);
        addAdminBox(-1.80f, 4.38f, -0.45f, 0.80f, 5.40f, 0.85f);
        // Interior 13-step walkable staircase + 2nd floor slabs leaving stairwell opening clear.
        for (int i = 0; i < 13; ++i) {
            const float stepTopY = 0.60f + static_cast<float>(i + 1) * ((4.38f - 0.60f) / 13.0f);
            const float z0 = 1.80f - static_cast<float>(i + 1) * (5.60f / 13.0f);
            const float z1 = 1.80f - static_cast<float>(i) * (5.60f / 13.0f);
            addAdminBox(-6.70f, 0.60f, z0, -4.90f, stepTopY, z1);
        }
        addAdminBox(-8.00f, 4.10f, -5.50f, -6.80f, 4.38f, 5.50f);
        addAdminBox(-4.80f, 4.10f, -5.50f, 8.00f, 4.38f, 5.50f);
        addAdminBox(-6.80f, 4.10f, -5.50f, -4.80f, 4.38f, -3.80f);
        addAdminBox(-6.80f, 4.10f, 1.80f, -4.80f, 4.38f, 5.50f);
        // Stairwell 2nd-floor safety guardrails.
        addAdminBox(-4.80f, 4.38f, -3.80f, -4.70f, 5.40f, 1.84f);
        addAdminBox(-6.80f, 4.38f, 1.78f, -4.70f, 5.40f, 1.90f);

        // Main 3-story enterable Cellblock colliders (with open entrance, 18 cells, balconies, and stairs).
        const CellblockSpec& c = layout_.cellblock;
        auto addCellBox = [&](float x0, float y0, float z0, float x1, float y1, float z1) {
            const float rad = c.yawDeg * (kPi / 180.0f);
            const float co = std::cos(rad), si = std::sin(rad);
            auto xf = [&](float lx, float lz) {
                return glm::vec2{c.x + lx * co + lz * si, c.z - lx * si + lz * co};
            };
            const glm::vec2 p0 = xf(x0, z0), p1 = xf(x1, z1), p2 = xf(x0, z1), p3 = xf(x1, z0);
            ctx.addCollider({std::min({p0.x, p1.x, p2.x, p3.x}), y0, std::min({p0.y, p1.y, p2.y, p3.y})},
                            {std::max({p0.x, p1.x, p2.x, p3.x}), y1, std::max({p0.y, p1.y, p2.y, p3.y})});
        };

        const float chw = c.width * 0.5f;   // 19.0
        const float chd = c.depth * 0.5f;   // 6.5
        // Steppable entrance pad (y = 0.28) + main ground plinth (y = 0.50).
        addCellBox(-3.40f, 0.0f, chd, 3.40f, 0.28f, chd + 2.30f);
        addCellBox(-chw - 0.3f, 0.0f, -chd - 0.3f, chw + 0.3f, 0.50f, chd + 0.3f);
        // Exterior walls (main [-1.42,+1.42], yard [+11.6,+13.8], and visitation [-13.8,-11.6] doorways open).
        addCellBox(-chw, 0.50f, -chd, chw, 12.2f, -chd + 0.28f);
        addCellBox(-chw, 0.50f, -chd, -chw + 0.28f, 12.2f, chd);
        addCellBox(chw - 0.28f, 0.50f, -chd, chw, 12.2f, chd);
        addCellBox(-chw, 0.50f, chd - 0.28f, -13.80f, 4.10f, chd);
        addCellBox(-11.60f, 0.50f, chd - 0.28f, -1.42f, 4.10f, chd);
        addCellBox(1.42f, 0.50f, chd - 0.28f, 11.60f, 4.10f, chd);
        addCellBox(13.80f, 0.50f, chd - 0.28f, chw, 4.10f, chd);
        addCellBox(-chw, 3.10f, chd - 0.28f, chw, 12.2f, chd);
        // Entrance vestibule side cheek walls + open double steel blast doors.
        addCellBox(-2.90f, 0.28f, chd, -1.42f, 4.10f, chd + 1.70f);
        addCellBox(1.42f, 0.28f, chd, 2.90f, 4.10f, chd + 1.70f);
        addCellBox(-1.44f, 0.28f, 8.10f, -1.16f, 2.82f, 9.42f);
        addCellBox(1.16f, 0.28f, 8.10f, 1.44f, 2.82f, 9.42f);
        // Ground-floor dayroom tables.
        addCellBox(-8.70f, 0.50f, 3.10f, -6.30f, 1.35f, 4.10f);
        addCellBox(4.30f, 0.50f, 3.10f, 6.70f, 1.35f, 4.10f);
        // Per-floor cell dividers, front cell walls (full 6.24 m spacing), and unobstructed balcony slabs.
        constexpr float kCellCenters[6] = {-15.60f, -9.36f, -3.12f, 3.12f, 9.36f, 15.60f};
        for (int f = 0; f < c.floors; ++f) {
            const float fy = 0.50f + static_cast<float>(f) * c.floorHeight;
            const float fTop = fy + c.floorHeight - 0.28f;
            if (f > 0) {
                addCellBox(-chw + 0.1f, fy - 0.28f, -chd + 0.1f, chw - 0.1f, fy, 1.75f);
                if (f == 1) {
                    addCellBox(10.80f, fy - 0.28f, 1.75f, 12.50f, fy, 3.75f);
                    // Landing safety guardrails (west edge x = 10.80 & south edge z = 3.75).
                    addCellBox(10.75f, fy, 1.75f, 10.90f, fy + 1.05f, 3.75f);
                    addCellBox(10.80f, fy, 3.65f, 12.50f, fy + 1.05f, 3.78f);
                    // Balcony guardrails leaving Flight 1 [-16.6, -14.6] & Flight 2 [+10.8, +12.5] clear.
                    addCellBox(-18.60f, fy, 1.68f, -16.60f, fy + 1.05f, 1.78f);
                    addCellBox(-14.60f, fy, 1.68f, 10.80f, fy + 1.05f, 1.78f);
                    addCellBox(12.50f, fy, 1.68f, 18.60f, fy + 1.05f, 1.78f);
                } else {
                    addCellBox(16.90f, fy - 0.28f, 1.75f, 18.70f, fy, 3.75f);
                    // Floor 2 landing south guardrail + balcony guardrail.
                    addCellBox(16.90f, fy, 3.65f, 18.70f, fy + 1.05f, 3.78f);
                    addCellBox(-18.60f, fy, 1.68f, 16.90f, fy + 1.05f, 1.78f);
                }
            }
            for (const float divX : {-12.48f, -6.24f, 0.0f, 6.24f, 12.48f}) {
                addCellBox(divX - 0.09f, fy, -chd + 0.28f, divX + 0.09f, fTop, -0.45f);
            }
            for (const float cx : kCellCenters) {
                addCellBox(cx - 3.12f, fy, -0.53f, cx - 0.725f, fTop, -0.37f);
                addCellBox(cx + 0.725f, fy, -0.53f, cx + 3.12f, fTop, -0.37f);
                // Open inward-swung iron cell door (hinged at x = cx - 0.70, z = -0.53, 78 deg inward).
                addCellBox(cx - 0.72f, fy, -1.91f, cx - 0.40f, fy + 2.25f, -0.53f);
                addCellBox(cx - 2.10f, fy, -4.95f, cx - 0.20f, fy + 0.75f, -4.05f);
            }
        }
        // Walkable interior staircases + stair side-rail colliders:
        // Flight 1 (x = -15.60, z: +4.85 -> +1.75) and Flight 2 (z = +2.75, x: +12.5 -> +16.9).
        for (int i = 0; i < 12; ++i) {
            const float stepTopY = 0.50f + static_cast<float>(i + 1) * (c.floorHeight / 12.0f);
            const float z1 = 4.85f - static_cast<float>(i) * (3.10f / 12.0f);
            const float z0 = 4.85f - static_cast<float>(i + 1) * (3.10f / 12.0f);
            addCellBox(-16.60f, 0.50f, z0, -14.60f, stepTopY, z1);

            const float stepTopY2 = 0.50f + c.floorHeight + static_cast<float>(i + 1) * (c.floorHeight / 12.0f);
            const float x0 = 12.50f + static_cast<float>(i) * (4.40f / 12.0f);
            const float x1 = 12.50f + static_cast<float>(i + 1) * (4.40f / 12.0f);
            addCellBox(x0, 0.50f + c.floorHeight, 1.80f, x1, stepTopY2, 3.70f);
        }
        // Flight 1 & Flight 2 side-rail colliders so the player cannot walk through rails or fall off stairs.
        addCellBox(-16.62f, 0.50f, 1.75f, -16.48f, 0.50f + c.floorHeight + 0.90f, 4.85f);
        addCellBox(-14.72f, 0.50f, 1.75f, -14.58f, 0.50f + c.floorHeight + 0.90f, 4.85f);
        addCellBox(12.50f, 0.50f + c.floorHeight, 1.75f, 16.90f, 0.50f + 2.0f * c.floorHeight + 0.90f, 1.85f);
        addCellBox(12.50f, 0.50f + c.floorHeight, 3.65f, 16.90f, 0.50f + 2.0f * c.floorHeight + 0.90f, 3.75f);

        // Exercise Yard fenced perimeter + Protected Inmate Corridor (opening at x in [11.6, 13.8]).
        ctx.addCollider({10.35f, 0.0f, -20.65f}, {11.60f, 3.4f, -20.35f});
        ctx.addCollider({13.80f, 0.0f, -20.65f}, {36.65f, 3.4f, -20.35f});
        ctx.addCollider({36.35f, 0.0f, -20.50f}, {36.65f, 3.4f, 24.65f});
        ctx.addCollider({10.35f, 0.0f, 24.35f}, {36.65f, 3.4f, 24.65f});
        ctx.addCollider({10.35f, 0.0f, -20.50f}, {10.65f, 3.4f, 24.50f});
        // Protected corridor side fences from Cellblock (z = -22.5) to Yard (z = -20.5) + steppable 0.26 m threshold.
        ctx.addCollider({11.45f, 0.0f, -22.50f}, {11.75f, 3.4f, -20.50f});
        ctx.addCollider({13.65f, 0.0f, -22.50f}, {13.95f, 3.4f, -20.50f});
        ctx.addCollider({11.75f, 0.0f, -22.40f}, {13.65f, 0.26f, -21.05f});

        // Prisoner Visitation Caged Corridor (Cellblock [-13.8,-11.6,-22.5] -> West edge -> Admin [-27.5,+8.95..+10.75]).
        ctx.addCollider({-13.95f, 0.0f, -22.50f}, {-13.65f, 3.4f, -21.85f});
        ctx.addCollider({-38.15f, 0.0f, -22.15f}, {-13.65f, 3.4f, -21.85f});
        ctx.addCollider({-38.15f, 0.0f, -22.15f}, {-37.85f, 3.4f, 10.90f});
        ctx.addCollider({-38.15f, 0.0f, 10.60f}, {-27.50f, 3.4f, 10.90f});
        ctx.addCollider({-11.75f, 0.0f, -22.50f}, {-11.45f, 3.4f, -19.95f});
        ctx.addCollider({-36.35f, 0.0f, -20.25f}, {-11.45f, 3.4f, -19.95f});
        ctx.addCollider({-36.35f, 0.0f, -20.25f}, {-36.05f, 3.4f, 9.10f});
        ctx.addCollider({-36.35f, 0.0f, 8.80f}, {-27.50f, 3.4f, 9.10f});
        // Steppable intermediate thresholds at Cellblock visitation exit (0.26 m) & Admin inmate entry (0.30 m).
        ctx.addCollider({-13.65f, 0.0f, -22.40f}, {-11.75f, 0.26f, -21.05f});
        ctx.addCollider({-28.80f, 0.0f, 9.05f}, {-27.50f, 0.30f, 10.65f});

        // Basketball hoop stanchions + 3 wooden bleachers + outdoor gym + yard payphone colliders.
        ctx.addCollider({27.3f, 0.0f, -18.8f}, {28.3f, 4.0f, -17.8f});
        ctx.addCollider({27.3f, 0.0f, 4.8f}, {28.3f, 4.0f, 5.8f});
        ctx.addCollider({15.4f, 0.0f, -14.8f}, {17.0f, 1.5f, -9.2f});
        ctx.addCollider({15.4f, 0.0f, -4.3f}, {17.0f, 1.5f, 1.3f});
        ctx.addCollider({13.3f, 0.0f, 19.7f}, {19.7f, 1.5f, 21.3f});
        ctx.addCollider({26.2f, 0.0f, 17.5f}, {29.4f, 2.6f, 19.6f});   // pull-up & dip station
        ctx.addCollider({26.9f, 0.0f, 11.6f}, {28.3f, 1.5f, 13.2f});   // weight bench 1
        ctx.addCollider({30.9f, 0.0f, 11.6f}, {32.3f, 1.5f, 13.2f});   // weight bench 2
        ctx.addCollider({31.5f, 0.0f, 16.5f}, {32.5f, 1.2f, 18.4f});   // dumbbell rack
        ctx.addCollider({11.00f, 0.0f, 6.40f}, {11.80f, 2.05f, 13.00f});  // 4 yard payphone stalls

        // Twin symmetric fenced Water Tower Compounds (open 1.5 m south entrance gates at z = -42.0).
        for (const float wtx : {-22.5f, 22.5f}) {
            constexpr float kWtz = -44.7f;
            // Outer fence walls around [wtx - 3.0, wtx + 3.0] x [-47.4, -42.0].
            ctx.addCollider({wtx - 3.12f, 0.0f, kWtz - 2.82f}, {wtx + 3.12f, 3.4f, kWtz - 2.58f});
            ctx.addCollider({wtx - 3.12f, 0.0f, kWtz - 2.70f}, {wtx - 2.88f, 3.4f, kWtz + 2.70f});
            ctx.addCollider({wtx + 2.88f, 0.0f, kWtz - 2.70f}, {wtx + 3.12f, 3.4f, kWtz + 2.70f});
            ctx.addCollider({wtx - 3.12f, 0.0f, kWtz + 2.58f}, {wtx - 0.75f, 3.4f, kWtz + 2.82f});
            ctx.addCollider({wtx + 0.75f, 0.0f, kWtz + 2.58f}, {wtx + 3.12f, 3.4f, kWtz + 2.82f});
            // Swung-open service gate door leaf collider & central water tower leg/plinth collider.
            ctx.addCollider({wtx - 0.85f, 0.0f, kWtz + 1.25f}, {wtx - 0.55f, 3.0f, kWtz + 2.70f});
            ctx.addCollider({wtx - 1.90f, 0.0f, kWtz - 1.90f}, {wtx + 1.90f, 14.0f, kWtz + 1.90f});
        }
        // Sheared Security Waiting Shelter collider.
        ctx.addCollider({-13.7f, 0.0f, 22.2f}, {-11.5f, 2.8f, 25.8f});

        // Tree trunk colliders + security lamp pole colliders.
        for (const TreeSpec& t : layout_.trees) {
            ctx.addCollider({t.x - 0.30f * t.scale, 0.0f, t.z - 0.30f * t.scale},
                            {t.x + 0.30f * t.scale, 3.0f * t.scale, t.z + 0.30f * t.scale});
        }
        for (const SecurityLampSpec& l : layout_.securityLamps) {
            ctx.addCollider({l.x - 0.25f, 0.0f, l.z - 0.25f}, {l.x + 0.25f, 7.0f, l.z + 0.25f});
        }
    }

    PrisonLayout layout_;
    GLuint staticDisplayList_ = 0;
};

}  // namespace team24

CITYLAB_REGISTER_ZONE(team24::PrisonZone);
