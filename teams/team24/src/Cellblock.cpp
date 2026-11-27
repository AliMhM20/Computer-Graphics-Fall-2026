#include "Cellblock.h"

#include <citylab/CityLab.h>

#include "BuildingShared.h"
#include "Signboard.h"

namespace team24 {
namespace {

using namespace citylab;

constexpr float kPlinthH = 0.50f;
constexpr float kSlabH = 0.28f;
constexpr float kWallThick = 0.28f;
constexpr float kCellBackZ = -0.45f;
constexpr float kBalconyFrontZ = 1.75f;

// 6 cells evenly divide the full 37.44 m interior width (from -18.72 m to +18.72 m),
// eliminating any gap between the outer cells and the exterior side walls.
constexpr float kCellWidth = 6.24f;
constexpr float kBackCellX[6] = {-15.60f, -9.36f, -3.12f, 3.12f, 9.36f, 15.60f};
constexpr float kFrontWinX[6] = {-15.0f, -9.0f, -5.2f, 5.2f, 9.0f, 15.0f};

// Draws an open steel barred cell door swung inward into the cell.
void drawOpenCellDoor(float openAngleDeg) {
    constexpr float kDoorW = 1.40f;
    constexpr float kDoorH = 2.25f;
    constexpr float px = -kDoorW * 0.5f;

    glPushMatrix();
    glTranslatef(px, 0.0f, 0.0f);                  // T(p)
    glRotatef(openAngleDeg, 0.0f, 1.0f, 0.0f);     // R
    glTranslatef(-px, 0.0f, 0.0f);                 // T(-p)

    glColor3fv(palette::kSteelDark);
    for (const float sy : {0.06f, kDoorH - 0.06f}) {
        glPushMatrix();
        glTranslatef(0.0f, sy, 0.0f);
        glScalef(kDoorW, 0.09f, 0.06f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
    for (const float sx : {-kDoorW * 0.5f + 0.04f, kDoorW * 0.5f - 0.04f}) {
        glPushMatrix();
        glTranslatef(sx, kDoorH * 0.5f, 0.0f);
        glScalef(0.08f, kDoorH, 0.06f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    glColor3fv(palette::kIronPicket);
    for (int b = -1; b <= 1; ++b) {
        glPushMatrix();
        glTranslatef(static_cast<float>(b) * 0.34f, kDoorH * 0.5f, 0.0f);
        glScalef(0.032f, kDoorH - 0.16f, 0.032f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    glPopMatrix();
}

// Draws the open sally-port entrance vestibule with wide-open double steel blast doors.
void drawCentralEntrancePortal(float halfDepth) {
    glColor3fv(palette::kConcrete);
    glPushMatrix();
    glTranslatef(0.0f, 0.14f, halfDepth + 1.15f);
    glScalef(6.80f, 0.28f, 2.30f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kConcreteDark);
    for (const float sx : {-2.15f, 2.15f}) {
        glPushMatrix();
        glTranslatef(sx, kPlinthH + 1.55f, halfDepth + 0.85f);
        glScalef(1.50f, 3.10f, 1.70f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    glPushMatrix();
    glTranslatef(0.0f, kPlinthH + 2.85f, halfDepth + 0.85f);
    glScalef(2.80f, 0.50f, 1.70f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kTowerRoof);
    glPushMatrix();
    glTranslatef(0.0f, kPlinthH + 3.25f, halfDepth + 1.05f);
    glScalef(6.40f, 0.30f, 2.15f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Double steel blast doors swung wide open (+/-82 degrees).
    const float doorZ = halfDepth + 1.62f;
    for (const float side : {-1.0f, 1.0f}) {
        const float hingeX = side * 1.38f;
        glPushMatrix();
        glTranslatef(hingeX, 0.28f, doorZ);
        glRotatef(side * 82.0f, 0.0f, 1.0f, 0.0f);
        glColor3fv(palette::kSteelDark);
        glPushMatrix();
        glTranslatef(-side * 0.65f, 1.28f, 0.0f);
        glScalef(1.26f, 2.52f, 0.08f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();

        glColor3fv(palette::kTowerGlass);
        glPushMatrix();
        glTranslatef(-side * 0.65f, 1.70f, 0.0f);
        glScalef(0.30f, 0.62f, 0.10f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
        glPopMatrix();
    }
}

void drawCellblockRoof(const CellblockSpec& spec, float roofBaseY, unsigned int signTexture) {
    const float hw = spec.width * 0.5f;
    const float hd = spec.depth * 0.5f;

    // Overhanging roof cornice slab proudly outside corner buttresses (no z-fighting).
    glColor3fv(palette::kConcreteDark);
    glPushMatrix();
    glTranslatef(0.0f, roofBaseY + 0.16f, 0.0f);
    glScalef(spec.width + 0.64f, 0.32f, spec.depth + 0.64f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Rooftop perimeter parapet walls.
    constexpr float kParapetH = 0.65f;
    const float paraY = roofBaseY + 0.32f + kParapetH * 0.5f;
    glColor3fv(palette::kTowerCabinWall);
    for (const float sz : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(0.0f, paraY, sz * (hd - 0.12f));
        glScalef(spec.width + 0.10f, kParapetH, 0.30f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
    for (const float sx : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(sx * (hw - 0.12f), paraY, 0.0f);
        glScalef(0.30f, kParapetH, spec.depth - 0.36f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // Central raised clerestory skylight monitor.
    const float roofTopY = roofBaseY + 0.32f;
    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(0.0f, roofTopY + 0.62f, 0.0f);
    glScalef(22.0f, 1.24f, 4.20f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kTowerGlass);
    glPushMatrix();
    glTranslatef(0.0f, roofTopY + 0.66f, 0.0f);
    glScalef(21.4f, 0.72f, 4.30f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kTowerRoof);
    glPushMatrix();
    glTranslatef(0.0f, roofTopY + 1.36f, 0.0f);
    glScalef(22.6f, 0.24f, 4.70f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kConcreteLight);
    for (const float hx : {-14.5f, 14.5f}) {
        glPushMatrix();
        glTranslatef(hx, roofTopY + 0.45f, 0.0f);
        glScalef(2.60f, 0.90f, 2.20f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // Large rooftop CELLBLOCK signboard.
    glPushMatrix();
    glTranslatef(0.0f, roofTopY + kParapetH, hd - 0.14f);
    drawRooftopSign(signTexture, 11.50f, 2.10f, 0.55f);
    glPopMatrix();
}

void drawExteriorWallCutouts(const CellblockSpec& spec, int floorIndex, float wallH) {
    const float hw = spec.width * 0.5f;
    const float hd = spec.depth * 0.5f;
    const float winMinY = 0.95f;
    const float winMaxY = 2.40f;

    // Front (+z) wall: 6 wing windows + central entry + prisoner yard door [+11.6, +13.8] + visitation door [-13.8, -11.6].
    std::vector<WallOpening> frontOpenings = {
        {-15.775f, -14.225f, winMinY, winMaxY},
    };
    if (floorIndex == 0) {
        frontOpenings.push_back({-13.80f, -11.60f, 0.0f, 2.60f});
    }
    frontOpenings.push_back({-9.775f, -8.225f, winMinY, winMaxY});
    frontOpenings.push_back({-5.975f, -4.425f, winMinY, winMaxY});
    frontOpenings.push_back((floorIndex == 0) ? WallOpening{-1.42f, 1.42f, 0.0f, 2.65f}
                                              : WallOpening{-1.60f, 1.60f, 0.90f, 2.45f});
    frontOpenings.push_back({4.425f, 5.975f, winMinY, winMaxY});
    frontOpenings.push_back({8.225f, 9.775f, winMinY, winMaxY});
    if (floorIndex == 0) {
        frontOpenings.push_back({11.60f, 13.80f, 0.0f, 2.60f});
    }
    frontOpenings.push_back({14.225f, 15.775f, winMinY, winMaxY});

    glPushMatrix();
    glTranslatef(0.0f, 0.0f, hd - kWallThick * 0.5f);
    drawWallWithOpenings(spec.width, 0.0f, wallH, kWallThick, frontOpenings, palette::kTowerCabinWall);
    glPopMatrix();

    // Back (-z) wall: 6 cell windows centered cleanly inside the 6 interior cells.
    std::vector<WallOpening> backOpenings;
    for (int i = 0; i < 6; ++i) {
        const float cx = kBackCellX[i];
        backOpenings.push_back({cx - 0.775f, cx + 0.775f, winMinY, winMaxY});
    }
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -hd + kWallThick * 0.5f);
    drawWallWithOpenings(spec.width, 0.0f, wallH, kWallThick, backOpenings, palette::kTowerCabinWall);
    glPopMatrix();

    // Side (+x and -x) walls: 2 corridor/stairwell windows per side.
    const std::vector<WallOpening> sideOpenings = {
        {-3.70f, -1.90f, winMinY, winMaxY},
        {1.90f, 3.70f, winMinY, winMaxY},
    };
    for (const float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(side * (hw - kWallThick * 0.5f), 0.0f, 0.0f);
        glRotatef(side * 90.0f, 0.0f, 1.0f, 0.0f);
        drawWallWithOpenings(spec.depth - 2.0f * kWallThick, 0.0f, wallH, kWallThick, sideOpenings,
                             palette::kTowerCabinWall);
        glPopMatrix();
    }
}

void drawFloorCellsAndBalcony(const CellblockSpec& spec, int floorIndex, float wallH) {
    const float hd = spec.depth * 0.5f;

    // 1. Floor / Balcony Structural Slab with completely unobstructed staircase bays!
    if (floorIndex == 0) {
        glColor3fv(palette::kInteriorFloor);
        glPushMatrix();
        glTranslatef(0.0f, 0.01f, 0.0f);
        shapes::plane(spec.width - 0.56f, spec.depth - 0.56f);
        glPopMatrix();
    } else {
        // Upper floor slab under cells (z in [-hd, kCellBackZ]) + catwalk balcony (z in [kCellBackZ, kBalconyFrontZ]).
        glColor3fv(palette::kConcreteDark);
        glPushMatrix();
        glTranslatef(0.0f, -kSlabH * 0.5f, 0.5f * (-hd + kBalconyFrontZ));
        glScalef(spec.width - 0.2f, kSlabH, (hd + kBalconyFrontZ) - 0.1f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();

        if (floorIndex == 1) {
            // Small Floor 1 landing pad at x in [+10.8, +12.5], z in [+1.75, +3.75] leading onto Flight 2.
            glPushMatrix();
            glTranslatef(11.65f, -kSlabH * 0.5f, 2.75f);
            glScalef(1.70f, kSlabH, 2.00f);
            shapes::box(1.0f, 1.0f, 1.0f);
            glPopMatrix();

            // Safety guardrails around Floor 1 departure landing (west edge x = 10.8 & south edge z = 3.75).
            glColor3fv(palette::kSteelDark);
            for (const float ry : {0.50f, 1.00f}) {
                glPushMatrix();
                glTranslatef(10.82f, ry, 2.75f);
                glScalef(0.05f, 0.05f, 2.00f);
                shapes::box(1.0f, 1.0f, 1.0f);
                glPopMatrix();

                glPushMatrix();
                glTranslatef(11.65f, ry, 3.72f);
                glScalef(1.70f, 0.05f, 0.05f);
                shapes::box(1.0f, 1.0f, 1.0f);
                glPopMatrix();
            }
            for (const float px : {10.82f, 12.48f}) {
                glPushMatrix();
                glTranslatef(px, 0.50f, 3.72f);
                glScalef(0.06f, 1.00f, 0.06f);
                shapes::box(1.0f, 1.0f, 1.0f);
                glPopMatrix();
            }
        } else {
            // Floor 2 East landing pad at x in [+16.9, +18.7], z in [+1.75, +3.75] receiving Flight 2.
            glPushMatrix();
            glTranslatef(17.80f, -kSlabH * 0.5f, 2.75f);
            glScalef(1.80f, kSlabH, 2.00f);
            shapes::box(1.0f, 1.0f, 1.0f);
            glPopMatrix();

            // Safety guardrail along south open edge of Floor 2 landing (z = 3.75).
            glColor3fv(palette::kSteelDark);
            for (const float ry : {0.50f, 1.00f}) {
                glPushMatrix();
                glTranslatef(17.80f, ry, 3.72f);
                glScalef(1.80f, 0.05f, 0.05f);
                shapes::box(1.0f, 1.0f, 1.0f);
                glPopMatrix();
            }
            for (const float px : {16.92f, 18.65f}) {
                glPushMatrix();
                glTranslatef(px, 0.50f, 3.72f);
                glScalef(0.06f, 1.00f, 0.06f);
                shapes::box(1.0f, 1.0f, 1.0f);
                glPopMatrix();
            }
        }

        // Catwalk safety guardrails along the open atrium edge (leaving stair entry gaps open!).
        glColor3fv(palette::kSteelDark);
        auto drawRailSpan = [&](float rx0, float rx1) {
            const float len = rx1 - rx0;
            if (len < 0.2f) return;
            for (const float ry : {0.50f, 1.00f}) {
                glPushMatrix();
                glTranslatef(0.5f * (rx0 + rx1), ry, kBalconyFrontZ - 0.04f);
                glScalef(len, 0.05f, 0.05f);
                shapes::box(1.0f, 1.0f, 1.0f);
                glPopMatrix();
            }
            for (float px = rx0; px <= rx1 + 0.01f; px += 3.25f) {
                glPushMatrix();
                glTranslatef(px, 0.50f, kBalconyFrontZ - 0.04f);
                glScalef(0.06f, 1.00f, 0.06f);
                shapes::box(1.0f, 1.0f, 1.0f);
                glPopMatrix();
            }
        };

        if (floorIndex == 1) {
            // Open stair arrival at [-16.6, -14.6] & departure at [+10.8, +12.5].
            drawRailSpan(-18.6f, -16.6f);
            drawRailSpan(-14.6f, 10.8f);
            drawRailSpan(12.5f, 18.6f);
        } else {
            // Open arrival at right [+16.9, +18.7].
            drawRailSpan(-18.6f, 16.9f);
        }
    }

    // 2. Five interior concrete dividing walls separating the 6 full-width cells.
    glColor3fv(palette::kInteriorWall);
    const float cellDepth = (hd - 0.28f) + kCellBackZ;
    const float cellCenterZ = 0.5f * (-hd + 0.28f + kCellBackZ);
    for (const float divX : {-12.48f, -6.24f, 0.0f, 6.24f, 12.48f}) {
        glPushMatrix();
        glTranslatef(divX, wallH * 0.5f, cellCenterZ);
        glScalef(0.18f, wallH, cellDepth);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // 3. Front cell walls spanning the full 6.24 m per cell (0 gap to exterior side walls) + open doors + furniture.
    for (int i = 0; i < 6; ++i) {
        const float cx = kBackCellX[i];
        const std::vector<WallOpening> cellDoorOpening = {{-0.725f, 0.725f, 0.0f, 2.28f}};
        glPushMatrix();
        glTranslatef(cx, 0.0f, kCellBackZ);
        drawWallWithOpenings(kCellWidth, 0.0f, wallH, 0.16f, cellDoorOpening, palette::kInteriorWall);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(cx, 0.0f, kCellBackZ - 0.08f);
        drawOpenCellDoor(78.0f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(cx, 0.0f, -3.55f);
        drawPrisonCellFurniture();
        glPopMatrix();
    }

    // 4. Ground floor dayroom tables in front atrium hall (clear of stairs and prisoner yard exit).
    if (floorIndex == 0) {
        for (const float tx : {-7.5f, 5.5f}) {
            glColor3fv(palette::kConcreteLight);
            glPushMatrix();
            glTranslatef(tx, 0.74f, 3.60f);
            glScalef(2.40f, 0.10f, 1.00f);
            shapes::box(1.0f, 1.0f, 1.0f);
            glPopMatrix();
            glColor3fv(palette::kSteelDark);
            for (const float lx : {-0.85f, 0.85f}) {
                glPushMatrix();
                glTranslatef(tx + lx, 0.36f, 3.60f);
                glScalef(0.14f, 0.72f, 0.70f);
                shapes::box(1.0f, 1.0f, 1.0f);
                glPopMatrix();
            }
        }
    }
}

}  // namespace

void drawCellblockFloor(const CellblockSpec& spec, int floorIndex) {
    const float wallH = spec.floorHeight - kSlabH;
    const float hw = spec.width * 0.5f;
    const float hd = spec.depth * 0.5f;

    // 1. Cutout exterior masonry shell (full floorHeight seals any horizontal seam between tiers).
    drawExteriorWallCutouts(spec, floorIndex, spec.floorHeight);

    glColor3fv(palette::kConcreteDark);
    for (const float sz : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(0.0f, wallH + kSlabH * 0.5f, sz * (hd + 0.14f));
        glScalef(spec.width + 0.56f, kSlabH, 0.24f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
    for (const float sx : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(sx * (hw + 0.14f), wallH + kSlabH * 0.5f, 0.0f);
        glScalef(0.24f, kSlabH, spec.depth + 0.56f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // 2. Interior cell rows, open cell doors, balconies, and furniture.
    drawFloorCellsAndBalcony(spec, floorIndex, wallH);

    // 3. Level 3 (Leaf nodes): Opaque barred window frames placed in this floor's local frame.
    const float winMidY = 0.5f * (0.95f + 2.40f);
    const float winH = 2.40f - 0.95f;
    const float frontZ = hd - kWallThick * 0.5f;
    const float sideX = hw - kWallThick * 0.5f;

    for (const float wx : kFrontWinX) {
        glPushMatrix();
        glTranslatef(wx, winMidY, frontZ);
        drawBarredWindowFrame(1.55f, winH, 2, true);
        glPopMatrix();
    }
    if (floorIndex > 0) {
        glPushMatrix();
        glTranslatef(0.0f, winMidY, frontZ);
        drawBarredWindowFrame(3.20f, 1.55f, 4, true);
        glPopMatrix();
    }

    for (const float wx : kBackCellX) {
        glPushMatrix();
        glTranslatef(wx, winMidY, -frontZ);
        glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
        drawBarredWindowFrame(1.55f, winH, 2, true);
        glPopMatrix();
    }

    for (const float side : {-1.0f, 1.0f}) {
        for (const float wz : {-2.8f, 2.8f}) {
            glPushMatrix();
            glTranslatef(side * sideX, winMidY, wz);
            glRotatef(side * 90.0f, 0.0f, 1.0f, 0.0f);
            drawBarredWindowFrame(1.80f, winH, 2, true);
            glPopMatrix();
        }
    }
}

void drawCellblock(const CellblockSpec& spec, unsigned int signTexture) {
    // Level 1 (Root): Cellblock local coordinate frame.
    glPushMatrix();
    glTranslatef(spec.x, 0.0f, spec.z);
    glRotatef(spec.yawDeg, 0.0f, 1.0f, 0.0f);

    const float hw = spec.width * 0.5f;
    const float hd = spec.depth * 0.5f;
    const float totalStoriesH = static_cast<float>(spec.floors) * spec.floorHeight;

    // 1. Concrete foundation plinth.
    glColor3fv(palette::kConcreteDark);
    glPushMatrix();
    glTranslatef(0.0f, kPlinthH * 0.5f, 0.0f);
    glScalef(spec.width + 0.60f, kPlinthH, spec.depth + 0.60f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // 2. Four full-height reinforced concrete corner buttresses.
    glColor3fv(palette::kConcrete);
    for (const float sx : {-1.0f, 1.0f}) {
        for (const float sz : {-1.0f, 1.0f}) {
            glPushMatrix();
            glTranslatef(sx * (hw - 0.25f), kPlinthH + totalStoriesH * 0.5f, sz * (hd - 0.25f));
            glScalef(0.90f, totalStoriesH, 0.90f);
            shapes::box(1.0f, 1.0f, 1.0f);
            glPopMatrix();
        }
    }

    // 3. Level 2 (Child nodes): 3 stacked tiers positioned strictly relative to the Cellblock frame.
    for (int f = 0; f < spec.floors; ++f) {
        glPushMatrix();
        glTranslatef(0.0f, kPlinthH + static_cast<float>(f) * spec.floorHeight, 0.0f);
        drawCellblockFloor(spec, f);
        glPopMatrix();
    }

    // 4. Walkable interior staircases with both-side handrails and roomy wall clearance:
    // Flight 1 (Floor 0->1): Centered at x = -15.60 (well away from west wall), z = +4.85 to +1.75.
    glPushMatrix();
    glTranslatef(-15.60f, 0.0f, 0.0f);
    drawInteriorStaircase(2.00f, kPlinthH, 4.85f, kPlinthH + spec.floorHeight, 1.75f, 12, true);
    glPopMatrix();

    // Flight 2 (Floor 1->2): Right end z = +2.75, climbs along +x from x = +12.50 to Floor 2 landing x = +16.90.
    glPushMatrix();
    glTranslatef(12.50f, 0.0f, 2.75f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    drawInteriorStaircase(1.90f, kPlinthH + spec.floorHeight, 0.0f, kPlinthH + 2.0f * spec.floorHeight, 4.40f, 12,
                          true);
    glPopMatrix();

    // 5. Open sally-port security entrance vestibule and rooftop structure with CELLBLOCK sign.
    drawCentralEntrancePortal(hd);
    drawCellblockRoof(spec, kPlinthH + totalStoriesH, signTexture);

    glPopMatrix();
}

void drawCellblockGlass(const CellblockSpec& spec) {
    const float hw = spec.width * 0.5f;
    const float hd = spec.depth * 0.5f;
    const float frontZ = hd - kWallThick * 0.5f;
    const float sideX = hw - kWallThick * 0.5f;
    const float winMidY = 0.5f * (0.95f + 2.40f);
    const float winH = 2.40f - 0.95f;

    glPushMatrix();
    glTranslatef(spec.x, 0.0f, spec.z);
    glRotatef(spec.yawDeg, 0.0f, 1.0f, 0.0f);

    for (int f = 0; f < spec.floors; ++f) {
        const float floorY = kPlinthH + static_cast<float>(f) * spec.floorHeight;
        glPushMatrix();
        glTranslatef(0.0f, floorY, 0.0f);

        for (const float wx : kFrontWinX) {
            glPushMatrix();
            glTranslatef(wx, winMidY, frontZ);
            drawWindowGlassPane(1.55f, winH);
            glPopMatrix();
        }
        if (f > 0) {
            glPushMatrix();
            glTranslatef(0.0f, winMidY, frontZ);
            drawWindowGlassPane(3.20f, 1.55f);
            glPopMatrix();
        }
        for (const float wx : kBackCellX) {
            glPushMatrix();
            glTranslatef(wx, winMidY, -frontZ);
            glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
            drawWindowGlassPane(1.55f, winH);
            glPopMatrix();
        }
        for (const float side : {-1.0f, 1.0f}) {
            for (const float wz : {-2.8f, 2.8f}) {
                glPushMatrix();
                glTranslatef(side * sideX, winMidY, wz);
                glRotatef(side * 90.0f, 0.0f, 1.0f, 0.0f);
                drawWindowGlassPane(1.80f, winH);
                glPopMatrix();
            }
        }

        glPopMatrix();
    }

    glPopMatrix();
}

}  // namespace team24
