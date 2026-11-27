#include "BuildingShared.h"

#include <algorithm>
#include <cmath>

#include <citylab/CityLab.h>

#include "PrisonTypes.h"

namespace team24 {
namespace {

using namespace citylab;

// Emits 3 visible side faces of a slim steel bar (front, left, right) inside glBegin(GL_QUADS).
void emitTriPrismBar(float x0, float y0, float z0, float x1, float y1, float z1) {
    const float xm = 0.5f * (x0 + x1);
    const float ym = 0.5f * (y0 + y1);

    if ((x1 - x0) < (y1 - y0)) {
        // Vertical bar: front face + two angled back sides forming a crisp 3-sided prism.
        glNormal3f(0.0f, 0.0f, 1.0f);
        glVertex3f(x0, y0, z1);
        glVertex3f(x1, y0, z1);
        glVertex3f(x1, y1, z1);
        glVertex3f(x0, y1, z1);

        glNormal3f(-0.7f, 0.0f, -0.7f);
        glVertex3f(xm, y0, z0);
        glVertex3f(x0, y0, z1);
        glVertex3f(x0, y1, z1);
        glVertex3f(xm, y1, z0);

        glNormal3f(0.7f, 0.0f, -0.7f);
        glVertex3f(x1, y0, z1);
        glVertex3f(xm, y0, z0);
        glVertex3f(xm, y1, z0);
        glVertex3f(x1, y1, z1);
    } else {
        // Horizontal bar: front face + top & bottom angled sides.
        glNormal3f(0.0f, 0.0f, 1.0f);
        glVertex3f(x0, y0, z1);
        glVertex3f(x1, y0, z1);
        glVertex3f(x1, y1, z1);
        glVertex3f(x0, y1, z1);

        glNormal3f(0.0f, 0.7f, -0.7f);
        glVertex3f(x0, y1, z1);
        glVertex3f(x1, y1, z1);
        glVertex3f(x1, ym, z0);
        glVertex3f(x0, ym, z0);

        glNormal3f(0.0f, -0.7f, -0.7f);
        glVertex3f(x0, ym, z0);
        glVertex3f(x1, ym, z0);
        glVertex3f(x1, y0, z1);
        glVertex3f(x0, y0, z1);
    }
}

void drawWallBlock(float x0, float x1, float y0, float y1, float thickness) {
    const float w = x1 - x0;
    const float h = y1 - y0;
    if (w < 0.01f || h < 0.01f) return;
    glPushMatrix();
    glTranslatef(0.5f * (x0 + x1), 0.5f * (y0 + y1), 0.0f);
    glScalef(w, h, thickness);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

}  // namespace

void drawWallWithOpenings(float width, float y0, float y1, float thickness, const std::vector<WallOpening>& openings,
                          const float wallColor[3]) {
    glColor3fv(wallColor);
    const float xStart = -width * 0.5f;
    const float xEnd = width * 0.5f;
    float cursor = xStart;

    for (const WallOpening& op : openings) {
        const float ox0 = std::clamp(op.xMin, xStart, xEnd);
        const float ox1 = std::clamp(op.xMax, ox0, xEnd);
        const float oy0 = std::clamp(op.yMin, y0, y1);
        const float oy1 = std::clamp(op.yMax, oy0, y1);

        if (ox0 > cursor + 0.01f) {
            drawWallBlock(cursor, ox0, y0, y1, thickness);
        }
        if (oy0 > y0 + 0.01f) {
            drawWallBlock(ox0, ox1, y0, oy0, thickness);
        }
        if (oy1 < y1 - 0.01f) {
            drawWallBlock(ox0, ox1, oy1, y1, thickness);
        }
        cursor = ox1;
    }

    if (cursor < xEnd - 0.01f) {
        drawWallBlock(cursor, xEnd, y0, y1, thickness);
    }
}

void drawBarredWindowFrame(float width, float height, int verticalBars, bool horizontalBar) {
    constexpr float kFrameThick = 0.075f;
    constexpr float kBarHalf = 0.018f;
    const float hw = width * 0.5f;
    const float hh = height * 0.5f;
    const float innerW = width - 2.0f * kFrameThick;
    const float innerH = height - 2.0f * kFrameThick;

    // 1. Concrete sill projecting slightly outward.
    glColor3fv(palette::kConcreteDark);
    glPushMatrix();
    glTranslatef(0.0f, -hh - 0.04f, 0.03f);
    glScalef(width + 0.14f, 0.08f, 0.38f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // 2. Slim 4-sided steel perimeter frame + jail bars.
    glColor3fv(palette::kSteelDark);
    glBegin(GL_QUADS);
    emitTriPrismBar(-hw, hh - kFrameThick, -0.06f, hw, hh, 0.08f);
    emitTriPrismBar(-hw, -hh, -0.06f, hw, -hh + kFrameThick, 0.08f);
    emitTriPrismBar(-hw, -hh + kFrameThick, -0.06f, -hw + kFrameThick, hh - kFrameThick, 0.08f);
    emitTriPrismBar(hw - kFrameThick, -hh + kFrameThick, -0.06f, hw, hh - kFrameThick, 0.08f);
    glEnd();

    glColor3fv(palette::kIronPicket);
    glBegin(GL_QUADS);
    for (int i = 1; i <= verticalBars; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(verticalBars + 1);
        const float bx = -innerW * 0.5f + t * innerW;
        emitTriPrismBar(bx - kBarHalf, -innerH * 0.5f, -0.02f, bx + kBarHalf, innerH * 0.5f, 0.05f);
    }
    if (horizontalBar) {
        emitTriPrismBar(-innerW * 0.5f, -kBarHalf, -0.015f, innerW * 0.5f, kBarHalf, 0.045f);
    }
    glEnd();
}

void drawWindowGlassPane(float width, float height) {
    const float hw = (width - 0.12f) * 0.5f;
    const float hh = (height - 0.12f) * 0.5f;
    glColor4f(0.45f, 0.70f, 0.85f, 0.25f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-hw, -hh, 0.0f);
    glVertex3f(hw, -hh, 0.0f);
    glVertex3f(hw, hh, 0.0f);
    glVertex3f(-hw, hh, 0.0f);
    glEnd();
}

void drawOfficeDeskSet(float deskWidth) {
    // Desk top + two side pedestals.
    glColor3fv(palette::kDeskWood);
    glPushMatrix();
    glTranslatef(0.0f, 0.74f, 0.0f);
    glScalef(deskWidth, 0.06f, 0.80f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kSteelDark);
    for (const float sx : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(sx * (deskWidth * 0.5f - 0.20f), 0.36f, 0.0f);
        glScalef(0.32f, 0.72f, 0.72f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // Monitor screen tilted slightly back + stand.
    glColor3fv(palette::kIronPicket);
    glPushMatrix();
    glTranslatef(0.0f, 0.86f, -0.15f);
    glScalef(0.10f, 0.20f, 0.10f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 1.04f, -0.14f);
    glRotatef(-8.0f, 1.0f, 0.0f, 0.0f);
    glScalef(0.56f, 0.34f, 0.04f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Office chair behind desk (-z side).
    glColor3fv(palette::kChairFabric);
    glPushMatrix();
    glTranslatef(0.0f, 0.45f, -0.70f);
    glScalef(0.48f, 0.08f, 0.48f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 0.78f, -0.91f);
    glScalef(0.46f, 0.58f, 0.07f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(0.0f, 0.22f, -0.70f);
    glScalef(0.10f, 0.44f, 0.10f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

void drawPrisonCellFurniture() {
    // 1. Steel prison bunk bed against the left/back corner (-x, -z).
    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(-1.15f, 0.42f, -0.95f);
    glScalef(1.90f, 0.12f, 0.88f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kMattressBlue);
    glPushMatrix();
    glTranslatef(-1.15f, 0.54f, -0.95f);
    glScalef(1.82f, 0.14f, 0.80f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Pillow on bunk.
    glColor3fv(palette::kBarrierWhite);
    glPushMatrix();
    glTranslatef(-1.82f, 0.65f, -0.95f);
    glScalef(0.38f, 0.10f, 0.58f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // 2. Wall-mounted metal toilet/sink fixture in the back-right corner (+x, -z).
    glColor3fv(palette::kConcreteLight);
    glPushMatrix();
    glTranslatef(1.45f, 0.24f, -1.05f);
    glScalef(0.44f, 0.48f, 0.56f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // 3. Small metal cell desk & stool.
    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(0.45f, 0.72f, -1.10f);
    glScalef(0.92f, 0.06f, 0.52f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.45f, 0.36f, -0.60f);
    glScalef(0.32f, 0.44f, 0.32f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

void drawInteriorStaircase(float width, float yStart, float zStart, float yEnd, float zEnd, int steps,
                           bool bothRails) {
    if (steps <= 0) return;
    const float rise = (yEnd - yStart) / static_cast<float>(steps);
    const float run = (zEnd - zStart) / static_cast<float>(steps);
    const float absRun = std::abs(run);

    // Solid overlapping concrete steps ending flush with yEnd at zEnd (no gaps underneath).
    glColor3fv(palette::kConcreteDark);
    for (int i = 0; i < steps; ++i) {
        const float yTop = yStart + static_cast<float>(i + 1) * rise;
        const float yBot = (i == 0) ? yStart : (yStart + static_cast<float>(i) * rise - 0.14f);
        const float stepH = yTop - yBot;
        const float zCenter = zStart + (static_cast<float>(i) + 0.5f) * run;
        glPushMatrix();
        glTranslatef(0.0f, 0.5f * (yBot + yTop), zCenter);
        glScalef(width, stepH, absRun + 0.02f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // Steel handrails with bottom, mid, and top stanchion posts.
    const float totalDz = zEnd - zStart;
    const float totalDy = yEnd - yStart;
    const float railLen = std::sqrt(totalDy * totalDy + totalDz * totalDz);
    const float slopeDeg = std::atan2(totalDy, totalDz) * (180.0f / kPi);
    const float railOffset = width * 0.5f - 0.05f;
    constexpr float kPostH = 0.90f;

    auto drawSideRail = [&](float railX) {
        glColor3fv(palette::kSteelDark);
        glPushMatrix();
        glTranslatef(railX, yStart + kPostH * 0.5f, zStart + 0.15f * run);
        glScalef(0.05f, kPostH, 0.05f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(railX, 0.5f * (yStart + yEnd) + kPostH * 0.5f, 0.5f * (zStart + zEnd));
        glScalef(0.05f, kPostH, 0.05f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(railX, yEnd + kPostH * 0.5f, zEnd - 0.15f * run);
        glScalef(0.05f, kPostH, 0.05f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(railX, 0.5f * (yStart + yEnd) + kPostH, 0.5f * (zStart + zEnd));
        glRotatef(-slopeDeg, 1.0f, 0.0f, 0.0f);
        glScalef(0.05f, 0.05f, railLen);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    };

    drawSideRail(railOffset);
    if (bothRails) {
        drawSideRail(-railOffset);
    }
}

}  // namespace team24
