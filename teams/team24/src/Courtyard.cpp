#include "Courtyard.h"

#include <algorithm>
#include <cmath>

#include <citylab/CityLab.h>

namespace team24 {
namespace {

using namespace citylab;

void drawLineQuad(float cx, float y, float cz, float w, float d) {
    glPushMatrix();
    glTranslatef(cx, y, cz);
    shapes::plane(w, d);
    glPopMatrix();
}

void emitTriBar(float x, float y0, float y1, float halfW) {
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(x - halfW, y0, halfW);
    glVertex3f(x + halfW, y0, halfW);
    glVertex3f(x + halfW, y1, halfW);
    glVertex3f(x - halfW, y1, halfW);

    glNormal3f(0.86f, 0.0f, -0.5f);
    glVertex3f(x + halfW, y0, halfW);
    glVertex3f(x, y0, -halfW);
    glVertex3f(x, y1, -halfW);
    glVertex3f(x + halfW, y1, halfW);

    glNormal3f(-0.86f, 0.0f, -0.5f);
    glVertex3f(x, y0, -halfW);
    glVertex3f(x - halfW, y0, halfW);
    glVertex3f(x - halfW, y1, halfW);
    glVertex3f(x, y1, -halfW);
}

// Draws a 3.2 m interior yard security fence run between (x0, z0) and (x1, z1).
void drawYardFenceRun(float x0, float z0, float x1, float z1, float picketSpacing = 2.00f) {
    const float dx = x1 - x0;
    const float dz = z1 - z0;
    const float len = std::sqrt(dx * dx + dz * dz);
    if (len < 0.2f) return;
    const float yawDeg = std::atan2(-dz, dx) * (180.0f / kPi);

    glPushMatrix();
    glTranslatef(x0, 0.0f, z0);
    glRotatef(yawDeg, 0.0f, 1.0f, 0.0f);

    // Concrete footing curb.
    glColor3fv(palette::kConcrete);
    glPushMatrix();
    glTranslatef(len * 0.5f, 0.12f, 0.0f);
    glScalef(len, 0.24f, 0.24f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // 3 horizontal steel rails.
    glColor3fv(palette::kSteelDark);
    for (const float ry : {0.32f, 1.75f, 3.16f}) {
        glPushMatrix();
        glTranslatef(len * 0.5f, ry, 0.0f);
        glScalef(len, 0.06f, 0.07f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // Steel fence posts every ~6.5 m.
    const int postCount = std::max(1, static_cast<int>(std::round(len / 6.5f)));
    const float postStep = len / static_cast<float>(postCount);
    for (int i = 0; i <= postCount; ++i) {
        glPushMatrix();
        glTranslatef(static_cast<float>(i) * postStep, 1.60f, 0.0f);
        glScalef(0.11f, 3.20f, 0.11f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // Slim 3-sided vertical iron pickets.
    glColor3fv(palette::kIronPicket);
    const int picketCount = std::max(2, static_cast<int>(std::floor(len / picketSpacing)));
    const float picketStep = len / static_cast<float>(picketCount);
    glBegin(GL_QUADS);
    for (int i = 1; i < picketCount; ++i) {
        emitTriBar(static_cast<float>(i) * picketStep, 0.24f, 3.18f, 0.016f);
    }
    glEnd();

    glPopMatrix();
}

// Draws a fenced + top-caged Prisoner Visitation Corridor connecting Cellblock's west door
// (-13.8..-11.6, -22.5) around the west lawn edge into Admin Building's inmate door (-27.5, +8.95..+10.75).
void drawPrisonerVisitationCorridor() {
    // 1. Continuous paved concrete walkway surface for all 3 corridor segments.
    glColor3fv(palette::kWalkwayConcrete);
    drawLineQuad(-12.70f, 0.045f, -21.25f, 2.20f, 2.40f);  // Cellblock south exit bay
    drawLineQuad(-25.90f, 0.045f, -21.05f, 24.40f, 1.90f); // North corridor behind West lawn
    drawLineQuad(-37.10f, 0.045f, -5.60f, 1.80f, 32.70f);  // West corridor inside perimeter fence
    drawLineQuad(-32.25f, 0.045f, 9.85f, 9.50f, 1.80f);    // East spur into Admin Building inmate door

    // Stepped intermediate concrete thresholds (0.26 m at Cellblock, 0.30 m at Admin) so players walk smoothly both ways!
    glColor3fv(palette::kConcrete);
    glPushMatrix();
    glTranslatef(-12.70f, 0.13f, -21.725f);
    glScalef(1.90f, 0.26f, 1.35f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-28.15f, 0.15f, 9.85f);
    glScalef(1.30f, 0.30f, 1.60f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // 2. Two parallel 3.2 m caged fence lines (outer/west-north edge & inner/east-south edge).
    drawYardFenceRun(-13.80f, -22.50f, -13.80f, -22.00f, 1.80f);
    drawYardFenceRun(-13.80f, -22.00f, -38.00f, -22.00f, 2.30f);
    drawYardFenceRun(-38.00f, -22.00f, -38.00f, 10.75f, 2.30f);
    drawYardFenceRun(-38.00f, 10.75f, -27.50f, 10.75f, 2.30f);

    drawYardFenceRun(-11.60f, -22.50f, -11.60f, -20.10f, 1.80f);
    drawYardFenceRun(-11.60f, -20.10f, -36.20f, -20.10f, 2.30f);
    drawYardFenceRun(-36.20f, -20.10f, -36.20f, 8.95f, 2.30f);
    drawYardFenceRun(-36.20f, 8.95f, -27.50f, 8.95f, 2.30f);

    // 3. Overhead security cage cross-ribs (y = 3.20 m) keeping inmates inside a fully secured tunnel.
    glColor3fv(palette::kSteelDark);
    for (float x = -14.2f; x >= -37.2f; x -= 2.8f) {
        glPushMatrix();
        glTranslatef(x, 3.20f, -21.05f);
        glScalef(0.07f, 0.07f, 1.95f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
    for (float z = -19.2f; z <= 9.4f; z += 2.8f) {
        glPushMatrix();
        glTranslatef(-37.10f, 3.20f, z);
        glScalef(1.85f, 0.07f, 0.07f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
    for (float x = -35.0f; x <= -28.0f; x += 2.3f) {
        glPushMatrix();
        glTranslatef(x, 3.20f, 9.85f);
        glScalef(0.07f, 0.07f, 1.85f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
}

// Draws a tall standing prison payphone stall (local +z faces user).
void drawYardPayphone() {
    // Steel stanchion pedestal.
    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(0.0f, 0.62f, 0.0f);
    glScalef(0.14f, 1.24f, 0.14f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Brushed acoustic privacy hood (back wall, top cap, and left/right wings).
    glColor3fv(palette::kConcreteLight);
    glPushMatrix();
    glTranslatef(0.0f, 1.56f, -0.14f);
    glScalef(0.62f, 0.72f, 0.05f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 1.92f, 0.04f);
    glScalef(0.64f, 0.06f, 0.42f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    for (const float sx : {-0.29f, 0.29f}) {
        glPushMatrix();
        glTranslatef(sx, 1.56f, 0.04f);
        glScalef(0.05f, 0.72f, 0.38f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // Payphone chassis + chrome dial face + corded handset.
    glColor3fv(palette::kIronPicket);
    glPushMatrix();
    glTranslatef(0.0f, 1.48f, -0.05f);
    glScalef(0.28f, 0.44f, 0.14f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kBarbedWire);
    glPushMatrix();
    glTranslatef(0.0f, 1.54f, 0.03f);
    glScalef(0.18f, 0.20f, 0.02f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(-0.14f, 1.50f, 0.02f);
    glScalef(0.05f, 0.26f, 0.06f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

// Draws the fenced Exercise Yard perimeter + Protected Caged Corridor from Cellblock prisoner door.
void drawYardFenceAndCorridor() {
    // Yard bounds: x in [+10.5, +36.5], z in [-20.5, +24.5].
    // North fence leaves open corridor doorway x in [+11.6, +13.8] at z = -20.5.
    drawYardFenceRun(10.5f, -20.5f, 11.6f, -20.5f);
    drawYardFenceRun(13.8f, -20.5f, 36.5f, -20.5f);
    drawYardFenceRun(36.5f, -20.5f, 36.5f, 24.5f);
    drawYardFenceRun(10.5f, 24.5f, 36.5f, 24.5f);
    drawYardFenceRun(10.5f, -20.5f, 10.5f, 24.5f);

    // Protected Inmate Corridor from Cellblock prisoner doorway (z = -22.5) to Yard entrance (z = -20.5).
    drawYardFenceRun(11.6f, -22.5f, 11.6f, -20.5f);
    drawYardFenceRun(13.8f, -22.5f, 13.8f, -20.5f);

    // Paved protected corridor walkway + 0.26 m intermediate concrete step so walking both ways is effortless.
    glColor3fv(palette::kWalkwayConcrete);
    drawLineQuad(12.70f, 0.045f, -20.5f, 2.15f, 4.40f);

    glColor3fv(palette::kConcrete);
    glPushMatrix();
    glTranslatef(12.70f, 0.13f, -21.725f);
    glScalef(1.90f, 0.26f, 1.35f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Overhead security cage bars spanning across the top of the Protected Corridor (y = 3.20 m).
    glColor3fv(palette::kSteelDark);
    for (int i = 0; i < 4; ++i) {
        const float rz = -22.25f + static_cast<float>(i) * 0.58f;
        glPushMatrix();
        glTranslatef(12.70f, 3.20f, rz);
        glScalef(2.26f, 0.07f, 0.07f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
    for (const float rx : {12.15f, 12.70f, 13.25f}) {
        glPushMatrix();
        glTranslatef(rx, 3.24f, -21.50f);
        glScalef(0.05f, 0.05f, 2.10f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
}

void drawPullupStation() {
    glColor3fv(palette::kSteelDark);
    // 4 vertical steel posts at corners (span 2.8 m x 1.2 m) + 3 chin-up bars at varied heights.
    const float heights[2] = {2.15f, 2.45f};
    for (int i = 0; i < 3; ++i) {
        const float px = -1.40f + static_cast<float>(i) * 1.40f;
        const float h = heights[i % 2];
        glPushMatrix();
        glTranslatef(px, h * 0.5f, 0.0f);
        glScalef(0.10f, h, 0.10f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
    glColor3fv(palette::kBarbedWire);
    for (int b = 0; b < 2; ++b) {
        const float bx = -0.70f + static_cast<float>(b) * 1.40f;
        const float by = (b == 0) ? 2.10f : 2.38f;
        glPushMatrix();
        glTranslatef(bx, by, 0.0f);
        glScalef(1.40f, 0.05f, 0.05f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // Parallel dip bars on the +z side.
    glColor3fv(palette::kSteelDark);
    for (const float sz : {0.85f, 1.45f}) {
        for (const float sx : {-0.75f, 0.75f}) {
            glPushMatrix();
            glTranslatef(sx, 0.65f, sz);
            glScalef(0.08f, 1.30f, 0.08f);
            shapes::box(1.0f, 1.0f, 1.0f);
            glPopMatrix();
        }
        glColor3fv(palette::kHoopOrange);
        glPushMatrix();
        glTranslatef(0.0f, 1.30f, sz);
        glScalef(1.65f, 0.06f, 0.06f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
        glColor3fv(palette::kSteelDark);
    }
}

void drawWeightBench() {
    // Bench frame + padded cushion.
    glColor3fv(palette::kSteelDark);
    for (const float sz : {-0.48f, 0.48f}) {
        glPushMatrix();
        glTranslatef(0.0f, 0.22f, sz);
        glScalef(0.42f, 0.44f, 0.10f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
    glColor3fv(palette::kIronPicket);
    glPushMatrix();
    glTranslatef(0.0f, 0.46f, 0.0f);
    glScalef(0.38f, 0.09f, 1.30f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Upright rack stanchions at head (-z).
    glColor3fv(palette::kSteelDark);
    for (const float sx : {-0.52f, 0.52f}) {
        glPushMatrix();
        glTranslatef(sx, 0.62f, -0.58f);
        glScalef(0.08f, 1.24f, 0.08f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // Steel barbell + heavy iron weight plates on both ends.
    glColor3fv(palette::kBarbedWire);
    glPushMatrix();
    glTranslatef(0.0f, 1.15f, -0.58f);
    glScalef(1.90f, 0.045f, 0.045f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kIronPicket);
    for (const float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(side * 0.78f, 1.15f, -0.58f);
        glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
        shapes::cylinder(0.22f, 0.10f, 8, true);
        glPopMatrix();
    }
}

void drawDumbbellRack() {
    glColor3fv(palette::kSteelDark);
    for (const float sx : {-0.85f, 0.85f}) {
        glPushMatrix();
        glTranslatef(sx, 0.45f, 0.0f);
        glScalef(0.10f, 0.90f, 0.46f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
    for (const float sy : {0.42f, 0.80f}) {
        glPushMatrix();
        glTranslatef(0.0f, sy, 0.0f);
        glScalef(1.80f, 0.07f, 0.36f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();

        // 3 dumbbell pairs resting on each shelf.
        glColor3fv(palette::kIronPicket);
        for (int d = -1; d <= 1; ++d) {
            glPushMatrix();
            glTranslatef(static_cast<float>(d) * 0.48f, sy + 0.08f, 0.0f);
            glScalef(0.16f, 0.14f, 0.28f);
            shapes::box(1.0f, 1.0f, 1.0f);
            glPopMatrix();
        }
        glColor3fv(palette::kSteelDark);
    }
}

void drawOutdoorGym(float centerX, float centerZ) {
    // Concrete workout pad inside the fenced grass yard.
    glColor3fv(palette::kWalkwayConcrete);
    drawLineQuad(centerX, 0.042f, centerZ, 9.5f, 11.0f);

    glPushMatrix();
    glTranslatef(centerX - 2.0f, 0.042f, centerZ + 3.0f);
    drawPullupStation();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(centerX - 2.2f, 0.042f, centerZ - 2.6f);
    drawWeightBench();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(centerX + 1.8f, 0.042f, centerZ - 2.6f);
    drawWeightBench();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(centerX + 2.2f, 0.042f, centerZ + 2.4f);
    glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
    drawDumbbellRack();
    glPopMatrix();
}

void drawHoopRim(float radius, float halfThick) {
    constexpr int kSegments = 8;
    const float rIn = radius - halfThick;
    const float rOut = radius + halfThick;

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    for (int i = 0; i < kSegments; ++i) {
        const float a0 = 2.0f * kPi * static_cast<float>(i) / static_cast<float>(kSegments);
        const float a1 = 2.0f * kPi * static_cast<float>(i + 1) / static_cast<float>(kSegments);
        const float c0 = std::cos(a0), s0 = std::sin(a0);
        const float c1 = std::cos(a1), s1 = std::sin(a1);

        glVertex3f(rIn * c0, halfThick, -rIn * s0);
        glVertex3f(rOut * c0, halfThick, -rOut * s0);
        glVertex3f(rOut * c1, halfThick, -rOut * s1);
        glVertex3f(rIn * c1, halfThick, -rIn * s1);

        glVertex3f(rOut * c0, -halfThick, -rOut * s0);
        glVertex3f(rOut * c1, -halfThick, -rOut * s1);
        glVertex3f(rOut * c1, halfThick, -rOut * s1);
        glVertex3f(rOut * c0, halfThick, -rOut * s0);
    }
    glEnd();
}

}  // namespace

void drawBasketballHoop() {
    glColor3fv(palette::kConcreteDark);
    glPushMatrix();
    glTranslatef(0.0f, 0.08f, 0.0f);
    glScalef(0.80f, 0.16f, 0.80f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(0.0f, 1.78f, 0.0f);
    glScalef(0.18f, 3.40f, 0.18f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 3.25f, 0.0f);
    glRotatef(68.0f, 1.0f, 0.0f, 0.0f);
    glTranslatef(0.0f, 0.55f, 0.0f);
    glScalef(0.14f, 1.15f, 0.14f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    constexpr float kBoardY = 3.55f;
    constexpr float kBoardZ = 1.10f;
    glColor3fv(palette::kCourtPaint);
    glPushMatrix();
    glTranslatef(0.0f, kBoardY, kBoardZ);
    glScalef(1.80f, 1.10f, 0.06f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kHoopOrange);
    glPushMatrix();
    glTranslatef(0.0f, kBoardY - 0.14f, kBoardZ + 0.036f);
    glScalef(0.60f, 0.45f, 0.02f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    constexpr float kRimY = 3.05f;
    constexpr float kRimZ = kBoardZ + 0.32f;
    glColor3fv(palette::kHoopOrange);
    glPushMatrix();
    glTranslatef(0.0f, kRimY, kRimZ);
    drawHoopRim(0.24f, 0.022f);
    glPopMatrix();

    glColor3fv(palette::kBarrierWhite);
    glPushMatrix();
    glTranslatef(0.0f, kRimY, kRimZ);
    glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
    shapes::cone(0.21f, 0.38f, 8, false);
    glPopMatrix();
}

void drawWoodenBleachers(float length) {
    // 3 stepped wooden seat tiers supported by steel side frames (facing +z).
    glColor3fv(palette::kSteelDark);
    for (const float sx : {-length * 0.40f, 0.0f, length * 0.40f}) {
        for (int tier = 0; tier < 3; ++tier) {
            const float h = 0.44f + static_cast<float>(tier) * 0.38f;
            const float z = 0.55f - static_cast<float>(tier) * 0.55f;
            glPushMatrix();
            glTranslatef(sx, h * 0.5f, z);
            glScalef(0.10f, h, 0.34f);
            shapes::box(1.0f, 1.0f, 1.0f);
            glPopMatrix();
        }
    }

    glColor3fv(palette::kDeskWood);
    for (int tier = 0; tier < 3; ++tier) {
        const float y = 0.46f + static_cast<float>(tier) * 0.38f;
        const float z = 0.55f - static_cast<float>(tier) * 0.55f;
        glPushMatrix();
        glTranslatef(0.0f, y, z);
        glScalef(length, 0.08f, 0.42f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
}

void drawExerciseYard(float courtCenterX, float courtCenterZ) {
    constexpr float kApronW = 15.8f;
    constexpr float kApronD = 23.6f;
    constexpr float kCourtW = 14.0f;
    constexpr float kCourtD = 22.0f;
    constexpr float kLineY = 0.072f;

    // 1. Fenced perimeter & protected inmate corridor from Cellblock.
    drawYardFenceAndCorridor();

    // 2. Concrete border apron and terracotta basketball court on the north-east side of the grass yard.
    glColor3fv(palette::kWalkwayConcrete);
    drawLineQuad(courtCenterX, 0.042f, courtCenterZ, kApronW, kApronD);

    glColor3fv(palette::kCourtSurface);
    glPushMatrix();
    glTranslatef(courtCenterX, 0.058f, courtCenterZ);
    shapes::plane(kCourtW, kCourtD);
    glPopMatrix();

    // 3. White painted court markings & 2 basketball hoops.
    glPushMatrix();
    glTranslatef(courtCenterX, 0.0f, courtCenterZ);
    glColor3fv(palette::kCourtPaint);

    const float hw = kCourtW * 0.5f - 0.40f;
    const float hd = kCourtD * 0.5f - 0.40f;
    drawLineQuad(0.0f, kLineY, -hd, hw * 2.0f + 0.12f, 0.12f);
    drawLineQuad(0.0f, kLineY, hd, hw * 2.0f + 0.12f, 0.12f);
    drawLineQuad(0.0f, kLineY, 0.0f, hw * 2.0f, 0.12f);
    drawLineQuad(-hw, kLineY, 0.0f, 0.12f, hd * 2.0f);
    drawLineQuad(hw, kLineY, 0.0f, 0.12f, hd * 2.0f);

    for (const float sz : {-1.0f, 1.0f}) {
        const float keyTopZ = sz * (hd - 4.40f);
        const float keyMidZ = sz * (hd - 2.20f);
        drawLineQuad(0.0f, kLineY, keyTopZ, 4.40f, 0.12f);
        for (const float sx : {-2.14f, 2.14f}) {
            drawLineQuad(sx, kLineY, keyMidZ, 0.12f, 4.40f);
        }
    }

    constexpr int kRingSegs = 12;
    constexpr float kRIn = 1.65f;
    constexpr float kROut = 1.77f;
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    for (int i = 0; i < kRingSegs; ++i) {
        const float a0 = 2.0f * kPi * static_cast<float>(i) / static_cast<float>(kRingSegs);
        const float a1 = 2.0f * kPi * static_cast<float>(i + 1) / static_cast<float>(kRingSegs);
        glVertex3f(kRIn * std::cos(a0), kLineY, -kRIn * std::sin(a0));
        glVertex3f(kROut * std::cos(a0), kLineY, -kROut * std::sin(a0));
        glVertex3f(kROut * std::cos(a1), kLineY, -kROut * std::sin(a1));
        glVertex3f(kRIn * std::cos(a1), kLineY, -kRIn * std::sin(a1));
    }
    glEnd();

    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -hd - 1.15f);
    drawBasketballHoop();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 0.0f, hd + 1.15f);
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
    drawBasketballHoop();
    glPopMatrix();

    glPopMatrix();

    // 4. Multi-tier wooden bleachers around the grass & basketball yard.
    glPushMatrix();
    glTranslatef(16.2f, 0.032f, -12.0f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    drawWoodenBleachers(5.6f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(16.2f, 0.032f, -1.5f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    drawWoodenBleachers(5.6f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(16.5f, 0.032f, 20.5f);
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
    drawWoodenBleachers(6.4f);
    glPopMatrix();

    // 5. Outdoor weightlifting & calisthenics workout area on the south-east side of the grass yard.
    drawOutdoorGym(29.8f, 15.0f);

    // 6. Bank of 4 standing prison payphones along the west exercise yard fence (z = 7.0..12.4).
    glColor3fv(palette::kWalkwayConcrete);
    drawLineQuad(11.60f, 0.042f, 9.70f, 2.10f, 7.60f);
    for (int i = 0; i < 4; ++i) {
        glPushMatrix();
        glTranslatef(11.35f, 0.042f, 7.00f + static_cast<float>(i) * 1.80f);
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        drawYardPayphone();
        glPopMatrix();
    }
}

void drawPrisonTree(float scale, int variant) {
    glPushMatrix();
    glScalef(scale, scale, scale);

    // Tapered wooden trunk + root flare.
    glColor3fv(palette::kTreeTrunk);
    shapes::cylinder(0.22f, 2.20f, 6, true);

    if (variant == 0) {
        // Broadleaf shade tree: two angled side limbs + 3 overlapping spherical foliage clusters.
        for (const float side : {-1.0f, 1.0f}) {
            glPushMatrix();
            glTranslatef(0.0f, 1.65f, 0.0f);
            glRotatef(side * 36.0f, 0.0f, 0.0f, 1.0f);
            shapes::cylinder(0.09f, 1.10f, 6, true);
            glPopMatrix();
        }
        glColor3fv(palette::kLeafDark);
        glPushMatrix();
        glTranslatef(-0.70f, 2.85f, 0.25f);
        shapes::sphere(1.15f, 6, 4);
        glPopMatrix();

        glColor3fv(palette::kLeafMid);
        glPushMatrix();
        glTranslatef(0.75f, 2.95f, -0.25f);
        shapes::sphere(1.05f, 6, 4);
        glPopMatrix();

        glColor3fv(palette::kLeafLight);
        glPushMatrix();
        glTranslatef(0.0f, 3.65f, 0.0f);
        shapes::sphere(1.30f, 6, 4);
        glPopMatrix();
    } else {
        // Tiered conifer / cypress tree: 3 stacked conical foliage tiers.
        glColor3fv(palette::kLeafDark);
        glPushMatrix();
        glTranslatef(0.0f, 1.55f, 0.0f);
        shapes::cone(1.55f, 2.10f, 6, true);
        glPopMatrix();

        glColor3fv(palette::kLeafMid);
        glPushMatrix();
        glTranslatef(0.0f, 2.75f, 0.0f);
        shapes::cone(1.20f, 1.90f, 6, true);
        glPopMatrix();

        glColor3fv(palette::kLeafLight);
        glPushMatrix();
        glTranslatef(0.0f, 3.85f, 0.0f);
        shapes::cone(0.80f, 1.55f, 6, true);
        glPopMatrix();
    }

    glPopMatrix();
}

void drawSecurityLampPost(float heightScale) {
    const float poleH = 6.20f * heightScale;

    glColor3fv(palette::kConcreteDark);
    glPushMatrix();
    glTranslatef(0.0f, 0.25f, 0.0f);
    glScalef(0.40f, 0.50f, 0.40f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(0.0f, 0.50f + poleH * 0.5f, 0.0f);
    glScalef(0.13f, poleH, 0.13f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    const float topY = 0.50f + poleH;
    glPushMatrix();
    glTranslatef(0.0f, topY - 0.10f, 0.0f);
    glRotatef(62.0f, 1.0f, 0.0f, 0.0f);
    glTranslatef(0.0f, 0.72f, 0.0f);
    glScalef(0.09f, 1.44f, 0.09f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    const float headY = topY + 1.44f * std::cos(62.0f * kPi / 180.0f) - 0.12f;
    const float headZ = 1.44f * std::sin(62.0f * kPi / 180.0f);
    glColor3fv(palette::kIronPicket);
    glPushMatrix();
    glTranslatef(0.0f, headY, headZ);
    glScalef(0.38f, 0.14f, 0.72f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kSearchlightLens);
    glPushMatrix();
    glTranslatef(0.0f, headY - 0.075f, headZ);
    glScalef(0.30f, 0.03f, 0.60f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

void drawCourtyardDetails(const PrisonLayout& layout) {
    // 1. Fenced Exercise Yard with Basketball Court on NE side + Bleachers + Outdoor Gym + Payphones.
    drawExerciseYard(27.8f, -6.5f);

    // 2. Protected Prisoner Visitation Corridor linking Cellblock west door to Admin Building inmate room.
    drawPrisonerVisitationCorridor();

    // 2. Varied custom trees placed asymmetrically across the non-prisoner lawn areas.
    for (const TreeSpec& t : layout.trees) {
        glPushMatrix();
        glTranslatef(t.x, 0.0f, t.z);
        glRotatef(t.yawDeg, 0.0f, 1.0f, 0.0f);
        drawPrisonTree(t.scale, t.variant);
        glPopMatrix();
    }

    // 3. Reusable compound security floodlight poles (12 instances).
    for (const SecurityLampSpec& l : layout.securityLamps) {
        glPushMatrix();
        glTranslatef(l.x, 0.0f, l.z);
        glRotatef(l.yawDeg, 0.0f, 1.0f, 0.0f);
        drawSecurityLampPost(l.heightScale);
        glPopMatrix();
    }
}

}  // namespace team24
