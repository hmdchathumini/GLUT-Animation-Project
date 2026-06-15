#ifdef _WIN32
#include <windows.h>
#endif

#include <GL/glut.h>
#include <cmath>

// Global variables to control the animation state over time
float travelDist = 3500.0f; // Tracks infinite forward movement
float dayCycle = 1.5f;
float animTime = 0.0f;

// Variables for animating specific objects in the scene
float boatX = 300.0f;
float clockHand = 0.0f;
float flowerScale = 1.0f;
bool growing = true;
float treeShear = 0.0f;
bool windBlowing = true;
float fireflyY = 0.0f;
float ferrisWheel = 0.0f;
float cloudScroll = 0.0f;
float sunSpin = 0.0f;

// Helper function to draw circles using polygons
void drawCircle(float cx, float cy, float r, int segments = 50) {
    glBegin(GL_POLYGON);
    for(int i = 0; i < segments; i++) {
        float theta = i * 2.0f * 3.14159f / segments;
        glVertex2f(cx + r * cos(theta), cy + r * sin(theta));
    }
    glEnd();
}

// Applies a shear transformation along the X axis for wind effects
void applyShearX(float shearVal) {
    GLfloat shearMatrix[] = {
        1.0f, 0.0f, 0.0f, 0.0f,
        shearVal, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    };
    glMultMatrixf(shearMatrix);
}

// Draws flying birds in the sky depending on the time of day
void drawBirds() {
    float sunsetGlow = 1.0f - fabs(sin(dayCycle));
    if (sunsetGlow < 0.2f) return;

    glPushMatrix();
    float birdX = fmod(animTime * 70.0f, 2500.0f) - 500.0f;
    glTranslatef(birdX, 550, 0);

    glEnable(GL_BLEND);
    glColor4f(0.15f, 0.15f, 0.2f, sunsetGlow);
    glLineWidth(2.5f);

    for(int i = 0; i < 5; i++) {
        glPushMatrix();
        glTranslatef(-i * 30.0f, i * 15.0f, 0);
        float flap = 5.0f * sin(animTime * 10.0f - i);
        glBegin(GL_LINE_STRIP);
        glVertex2f(-10, flap); glVertex2f(0, 0); glVertex2f(10, flap);
        glEnd();
        glPopMatrix();
    }

    glDisable(GL_BLEND);
    glPopMatrix();
}

// Animates fish jumping out of the water
void drawJumpingFishes() {
    float jumpTime1 = fmod(animTime, 5.0f);
    if(jumpTime1 < 1.5f) {
        float t = jumpTime1 / 1.5f;
        float px = 200.0f + t * 120.0f;
        float py = -100.0f * (t - 0.5f) * (t - 0.5f) + 25.0f;

        if (py > 0) {
            glPushMatrix();
            glTranslatef(px, py, 0);
            float angle = atan2(-200.0f * (t - 0.5f), 120.0f) * 180.0f / 3.14159f;
            glRotatef(angle, 0, 0, 1);
            glColor3f(0.85f, 0.9f, 0.95f);
            glBegin(GL_POLYGON); glVertex2f(-10, 0); glVertex2f(0, 5); glVertex2f(12, 0); glVertex2f(0, -5); glEnd();
            glColor3f(0.7f, 0.8f, 0.9f);
            glBegin(GL_TRIANGLES); glVertex2f(-8, 0); glVertex2f(-14, 5); glVertex2f(-14, -5); glEnd();
            glPopMatrix();
        }
    }

    float jumpTime2 = fmod(animTime + 2.5f, 5.0f);
    if(jumpTime2 < 1.5f) {
        float t = jumpTime2 / 1.5f;
        float px = -220.0f + t * 100.0f;
        float py = -120.0f * (t - 0.5f) * (t - 0.5f) + 30.0f;

        if (py > 0) {
            glPushMatrix();
            glTranslatef(px, py, 0);
            float angle = atan2(-240.0f * (t - 0.5f), 100.0f) * 180.0f / 3.14159f;
            glRotatef(angle, 0, 0, 1);
            glColor3f(0.85f, 0.9f, 0.95f);
            glBegin(GL_POLYGON); glVertex2f(-10, 0); glVertex2f(0, 5); glVertex2f(12, 0); glVertex2f(0, -5); glEnd();
            glColor3f(0.7f, 0.8f, 0.9f);
            glBegin(GL_TRIANGLES); glVertex2f(-8, 0); glVertex2f(-14, 5); glVertex2f(-14, -5); glEnd();
            glPopMatrix();
        }
    }
}

// Draws the fish swimming under the water surface
void drawUnderwaterFishes() {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    float fishData[4][6] = {
        {1.0f, 0.4f, 0.4f, 150.0f, 12.0f, 0.0f},
        {1.0f, 0.9f, 0.2f, 80.0f, 18.0f, 300.0f},
        {0.3f, 1.0f, 0.5f, 190.0f, 9.0f, 600.0f},
        {0.8f, 0.4f, 0.9f, 120.0f, 15.0f, 900.0f}
    };

    for(int i = 0; i < 4; i++) {
        float r = fishData[i][0]; float g = fishData[i][1]; float b = fishData[i][2];
        float y = fishData[i][3]; float speed = fishData[i][4]; float offset = fishData[i][5];

        float fx = fmod(animTime * speed + offset, 3000.0f) - 200.0f;

        glPushMatrix();
        glTranslatef(fx, y, 0);

        float depthScale = 0.4f + ((250.0f - y) / 250.0f) * 1.0f;
        float tailWave = sin(animTime * 4.0f + i);
        float bodyFlex = 1.0f - 0.15f * fabs(tailWave);

        glScalef(depthScale * bodyFlex, depthScale, 1.0f);
        float wiggle = 10.0f * tailWave;

        glColor4f(r, g, b, 1.0f);
        glBegin(GL_POLYGON); glVertex2f(-14, 0); glVertex2f(0, 6); glVertex2f(16, 0); glVertex2f(0, -6); glEnd();

        glPushMatrix();
        glTranslatef(-14, 0, 0);
        glRotatef(wiggle, 0, 0, 1);
        glBegin(GL_TRIANGLES); glVertex2f(0, 0); glVertex2f(-8, 6); glVertex2f(-8, -6); glEnd();
        glPopMatrix();

        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        drawCircle(8, 2, 1.5f, 10);
        glColor4f(0.0f, 0.0f, 0.0f, 1.0f);
        drawCircle(8.5f, 2, 0.8f, 10);

        glPopMatrix();
    }
    glDisable(GL_BLEND);
}

// Renders the rain effect when the light level is low
void drawRain(float lightLevel) {
    if (lightLevel > 0.4f) return;

    float rainAlphaBase = (0.4f - lightLevel) * 2.5f;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glPushMatrix();
    applyShearX(-0.2f);
    glLineWidth(1.0f);

    for(int x = -1000; x < 3500; x += 40) {
        float variation = 0.5f + 0.4f * sin(animTime * 6.0f + x * 0.1f);
        float currentRainAlpha = rainAlphaBase * variation * 0.35f;

        if (currentRainAlpha < 0.01f) continue;
        glColor4f(0.7f, 0.8f, 0.9f, currentRainAlpha);

        glBegin(GL_LINES);
        for(int y = 0; y < 1500; y += 75) {
            float yPosBase = fmod(y - animTime * 450.0f + (x % 50), 1000.0f);
            if(yPosBase < 0) yPosBase += 1000.0f;

            glVertex2f((float)x, yPosBase);
            glVertex2f((float)x, yPosBase + 28.0f);

            if ((y / 75) % 3 == 0) {
                 float yPos2 = yPosBase + 30.0f;
                 glVertex2f((float)x + 3.0f, yPos2);
                 glVertex2f((float)x + 3.0f, yPos2 + 18.0f);
            }
        }
        glEnd();
    }

    glPopMatrix();
    glDisable(GL_BLEND);
}

// Draws the distant background mountains seamlessly
void drawDistantMountains(float offset) {
    glColor3f(0.3f, 0.35f, 0.45f);
    glBegin(GL_TRIANGLE_STRIP);
    for(int screenX = -500; screenX <= 4000; screenX += 150) {
        float worldX = screenX + offset;
        float peak = 250.0f + 160.0f + 90.0f * sin(worldX * 0.012f) + 50.0f * cos(worldX * 0.025f);
        glVertex2f((float)screenX, peak);
        glVertex2f((float)screenX, 250.0f);
    }
    glEnd();
}

// Draws beautiful, volumetric-looking layered clouds
void drawFluffyCloud(float x, float y, float scale, float lightLevel) {
    glPushMatrix();
    glTranslatef(x, y, 0);

    float breath = 1.0f + 0.04f * sin(animTime * 1.5f + x * 0.01f);
    glScalef(scale * breath, scale * breath, 1.0f);

    // Bottom layer (Cloud shadows for 3D depth)
    glColor4f(0.75f, 0.8f, 0.85f, lightLevel * 0.8f);
    drawCircle(0, -6, 22);
    drawCircle(-16, -10, 16);
    drawCircle(18, -9, 17);
    drawCircle(10, 5, 14);

    // Top layer (Bright white fluffy tops)
    glColor4f(1.0f, 1.0f, 1.0f, lightLevel * 0.95f);
    drawCircle(0, 0, 22);
    drawCircle(-16, -4, 16);
    drawCircle(18, -3, 17);
    drawCircle(12, 10, 15);
    drawCircle(-10, 8, 13);

    glPopMatrix();
}

// Draws the main water body with moving waves and reflections
void drawWaterWithWaves() {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glColor4f(0.02f, 0.32f, 0.62f, 0.72f); glBegin(GL_QUAD_STRIP);
    for (int x = -100; x <= 3000; x += 20) {
        float waveY = 250.0f + 7.0f * sin(x * 0.025f + animTime * 2.2f) + 3.0f * cos(x * 0.06f - animTime * 1.3f);
        glVertex2f((float)x, waveY); glVertex2f((float)x, 0.0f);
    }
    glEnd();

    glColor4f(0.4f, 0.7f, 0.9f, 0.45f); glBegin(GL_LINE_STRIP); glLineWidth(2.5f);
    for (int x = -100; x <= 3000; x += 10) {
        float waveY = 250.0f + 7.0f * sin(x * 0.025f + animTime * 2.2f) + 3.0f * cos(x * 0.06f - animTime * 1.3f);
        glVertex2f((float)x, waveY);
    }
    glEnd();

    glColor4f(0.15f, 0.45f, 0.75f, 0.35f); glLineWidth(1.5f);
    for (int rowHeight = 40; rowHeight < 230; rowHeight += 50) {
        glBegin(GL_LINES);
        for (int x = -100; x <= 3000; x += 60) {
            float rippleY = rowHeight + 3.5f * sin(x * 0.04f + animTime * 2.8f + rowHeight);
            glVertex2f((float)x, rippleY); glVertex2f((float)x + 35.0f, rippleY);
        }
        glEnd();
    }
    glDisable(GL_BLEND);
}

// Draws a simple lilypad shape
void drawLilypad(float x, float y) {
    glPushMatrix(); glTranslatef(x, y, 0); glColor3f(0.2f, 0.6f, 0.2f); glScalef(1.0f, 0.3f, 1.0f); drawCircle(0, 0, 20); glPopMatrix();
}

// Draws moving reeds near the river edge
void drawRiverReeds(float x, float y) {
    glPushMatrix();
    glTranslatef(x, y, 0); glColor3f(0.15f, 0.45f, 0.15f);
    for(int i = 0; i < 6; i++) {
        glPushMatrix(); glTranslatef(i * 6.0f - 15.0f, 0, 0); applyShearX(0.25f * sin(animTime * 2.0f + i)); glRectf(-1.5f, 0, 1.5f, 20.0f + (i % 3) * 8.0f); glPopMatrix();
    }
    glPopMatrix();
}

// Draws a lamp that turns on and pulses when it gets dark
void drawStreetLamp(float x, float y, float lightLevel) {
    glPushMatrix();
    glTranslatef(x, y, 0); glColor3f(0.2f, 0.2f, 0.2f); glRectf(-2, 0, 2, 60);
    float nightGlow = 1.0f - lightLevel;
    if(nightGlow > 0.3f) {
        float lampPulse = 1.0f + 0.25f * sin(animTime * 4.0f + x * 0.05f);

        glEnable(GL_BLEND);
        glColor4f(1.0f, 0.9f, 0.3f, nightGlow * 0.4f);
        glPushMatrix();
        glTranslatef(0, 65, 0);
        glScalef(lampPulse, lampPulse, 1.0f);
        drawCircle(0, 0, 20);
        glPopMatrix();
        glDisable(GL_BLEND);

        glColor3f(1.0f, 1.0f, 0.6f); drawCircle(0, 65, 6);
    } else {
        glColor3f(0.6f, 0.7f, 0.8f); drawCircle(0, 65, 6);
    }
    glPopMatrix();
}

// Draws large bushes that react to the wind variable
void drawBigBush(float xOffset) {
    glPushMatrix();
    glTranslatef(xOffset, 250, 0);
    applyShearX(treeShear * 0.6f);

    glColor3f(0.1f, 0.4f, 0.15f);
    drawCircle(-15, 25, 30); drawCircle(15, 25, 30);

    glColor3f(0.15f, 0.5f, 0.2f);
    drawCircle(0, 35, 35); drawCircle(-25, 15, 25); drawCircle(25, 15, 25);
    glPopMatrix();
}

// Draws a large tree affected by the wind shear
void drawWindyTree(float xOffset) {
    glPushMatrix();
    glTranslatef(xOffset, 250, 0);
    applyShearX(treeShear * 1.2f);

    glColor3f(0.4f, 0.2f, 0.1f);
    glBegin(GL_POLYGON);
    glVertex2f(-10, 0); glVertex2f(10, 0); glVertex2f(6, 180); glVertex2f(-6, 180);
    glEnd();

    glTranslatef(0, 180, 0);
    glColor3f(0.05f, 0.4f, 0.1f); drawCircle(-55, 35, 75); drawCircle(55, 35, 75);
    glColor3f(0.1f, 0.5f, 0.15f); drawCircle(-40, 85, 75); drawCircle(40, 85, 75);
    glColor3f(0.15f, 0.6f, 0.2f); drawCircle(0, 130, 90);
    glPopMatrix();
}

// Draws small houses with animated smoke coming from the chimney
void drawHouseWithChimney(float xOffset, int colorVariant) {
    glPushMatrix();
    glTranslatef(xOffset, 250, 0);

    glEnable(GL_BLEND);
    for(int i = 0; i < 4; i++) {
        float life = fmod(animTime + i * 1.5f, 6.0f);
        float sx = 20.0f + life * 5.0f * sin(animTime + i);
        float sy = 120.0f + life * 22.0f;
        float alpha = 1.0f - (life / 6.0f);
        float scale = 1.0f + life * 0.4f;

        glPushMatrix();
        glTranslatef(sx, sy, 0); glScalef(scale, scale, 1.0f);
        glColor4f(0.5f, 0.5f, 0.5f, alpha * 0.6f); drawCircle(0, 0, 8);
        glPopMatrix();
    }
    glDisable(GL_BLEND);

    float baseR = 0.85f, baseG = 0.75f, baseB = 0.6f;
    float roofR = 0.4f, roofG = 0.2f, roofB = 0.1f;

    if (colorVariant == 1) { baseR = 0.6f; baseG = 0.7f; baseB = 0.85f; roofR = 0.2f; roofG = 0.25f; roofB = 0.35f; }
    else if (colorVariant == 2) { baseR = 0.9f; baseG = 0.65f; baseB = 0.65f; roofR = 0.35f; roofG = 0.1f; roofB = 0.15f; }

    glColor3f(0.6f, 0.2f, 0.2f); glRectf(12, 80, 28, 130);
    glColor3f(baseR, baseG, baseB); glRectf(-45, 0, 45, 80);
    glColor3f(roofR, roofG, roofB); glBegin(GL_TRIANGLES); glVertex2f(-55, 80); glVertex2f(55, 80); glVertex2f(0, 140); glEnd();
    glColor3f(0.3f, 0.15f, 0.05f); glRectf(-12, 0, 12, 35);
    glColor3f(0.5f, 0.7f, 0.9f); glRectf(-35, 30, -20, 50); glRectf(20, 30, 35, 50);
    glPopMatrix();
}

// Animates a dog that scales to look like it is bouncing
void drawDog(float xOffset) {
    glPushMatrix();
    glTranslatef(xOffset, 250, 0);

    float bounce = 1.0f + 0.05f * sin(animTime * 10.0f);
    glScalef(1.0f, bounce, 1.0f);

    glColor3f(0.6f, 0.4f, 0.2f);
    glRectf(-10, 0, -6, 15);
    glRectf(6, 0, 10, 15);
    glRectf(-14, 12, 12, 22);
    drawCircle(14, 26, 6);

    glPushMatrix();
    glTranslatef(-14, 20, 0);
    glRotatef(25.0f * sin(animTime * 15.0f), 0, 0, 1);
    glBegin(GL_LINES); glVertex2f(0, 0); glVertex2f(-8, 10); glEnd();
    glPopMatrix();

    glPopMatrix();
}

// Draws the static city blocks in the background
void drawCitySkyline(float lightLevel) {
    glPushMatrix();
    glColor3f(0.15f, 0.15f, 0.2f);
    glRectf(1150, 250, 1220, 450); glRectf(1200, 250, 1280, 550); glRectf(1250, 250, 1350, 400); drawCircle(1300, 400, 50);
    glRectf(1400, 250, 1480, 480); glRectf(1460, 250, 1550, 600); glBegin(GL_TRIANGLES); glVertex2f(1460, 600); glVertex2f(1550, 600); glVertex2f(1505, 680); glEnd();
    glRectf(1550, 250, 1650, 420); glRectf(1620, 250, 1720, 520); drawCircle(1670, 520, 50);
    glRectf(1750, 250, 1850, 470); glRectf(1820, 250, 1900, 580); glRectf(1880, 250, 1960, 390);

    float nightGlow = 1.0f - lightLevel;
    glColor4f(1.0f, 0.9f, 0.5f, nightGlow * 0.5f);
    if(nightGlow > 0.2f) {
        glEnable(GL_BLEND);
        for(int x = 1170; x < 1900; x += 60) {
            for(int y = 300; y < 450; y += 40) { glRectf(x, y, x+8, y+12); }
        }
        glDisable(GL_BLEND);
    }
    glPopMatrix();
}

// Renders the rotating ferris wheel structure
void drawMegaFerrisWheel(float x, float y, float lightLevel) {
    glPushMatrix();
    glTranslatef(x, y, 0); glScalef(1.4f, 1.4f, 1.0f);
    float nightGlow = 1.0f - lightLevel;
    float winR = 0.2f + (0.8f * nightGlow); float winG = 0.2f + (0.7f * nightGlow); float winB = 0.3f + (0.1f * nightGlow);

    glColor3f(0.2f, 0.2f, 0.25f); glBegin(GL_TRIANGLES); glVertex2f(-8, -120); glVertex2f(8, -120); glVertex2f(45, -250); glVertex2f(8, -120); glVertex2f(-8, -120); glVertex2f(-45, -250); glEnd();
    glRotatef(ferrisWheel, 0, 0, 1);
    glColor3f(0.5f, 0.5f, 0.55f); for(int i = 0; i < 8; i++) { glRotatef(45, 0, 0, 1); glRectf(-3, -110, 3, 110); }

    for(int i = 0; i < 8; i++) {
        glPushMatrix(); glRotatef(i * 45, 0, 0, 1); glTranslatef(0, 110, 0); glRotatef(-ferrisWheel - (i * 45), 0, 0, 1);
        glColor3f(0.8f, 0.2f, 0.3f); glRectf(-12, -15, 12, 0); drawCircle(0, 0, 12);
        glColor3f(winR, winG, winB); glRectf(-6, -6, 6, 3); glPopMatrix();
    }
    glPopMatrix();
}

// Draws the main boat on the water
void drawBoat() {
    glPushMatrix();
    float boatBobbingY = 4.5f * sin(animTime * 1.3f);
    float windTilt = 1.8f * sin(animTime * 0.8f);
    glTranslatef(boatX, 250.0f + boatBobbingY, 0.0f);

    float depthScale = 1.0f + 0.15f * sin(animTime * 0.5f);
    glScalef(depthScale, depthScale, 1.0f);

    glRotatef(windTilt, 0.0f, 0.0f, 1.0f);
    drawJumpingFishes();

    glEnable(GL_BLEND); glPushMatrix(); glColor4f(0.0f, 0.0f, 0.0f, 0.35f); applyShearX(-1.5f * cos(dayCycle)); glScalef(1.0f, 0.2f, 1.0f);
    glBegin(GL_POLYGON); glVertex2f(-50, 0); glVertex2f(50, 0); glVertex2f(65, -25); glVertex2f(-65, -25); glEnd(); glPopMatrix(); glDisable(GL_BLEND);

    glColor3f(0.35f, 0.2f, 0.1f); glBegin(GL_POLYGON); glVertex2f(-45, 0); glVertex2f(45, 0); glVertex2f(60, 25); glVertex2f(-60, 25); glEnd();
    glColor3f(0.2f, 0.1f, 0.05f); glRectf(-3, 25, 3, 100);
    glColor3f(0.95f, 0.95f, 1.0f); glBegin(GL_TRIANGLES); glVertex2f(3, 30); glVertex2f(55, 45); glVertex2f(3, 95); glEnd();
    glPopMatrix();
}

// Generates the buildings and clock tower for the town area
void drawGrandTown(float xOffset, float lightLevel) {
    glPushMatrix();
    glTranslatef(xOffset, 250, 0);
    float nightGlow = 1.0f - lightLevel;
    float winR = 0.2f + (0.8f * nightGlow); float winG = 0.2f + (0.7f * nightGlow); float winB = 0.3f + (0.1f * nightGlow);

    for(int side = 0; side < 2; side++) {
        glPushMatrix();
        if(side == 1) glScalef(-1, 1, 1);
        glColor3f(0.35f, 0.35f, 0.4f); glRectf(30, 0, 95, 280);
        glColor3f(0.2f, 0.2f, 0.25f); glRectf(28, 0, 97, 25);
        glColor3f(winR, winG, winB); glRectf(50, 0, 75, 18);
        glColor3f(0.25f, 0.25f, 0.3f); glBegin(GL_TRIANGLES); glVertex2f(30, 280); glVertex2f(95, 280); glVertex2f(30, 340); glEnd();
        glColor3f(0.2f, 0.2f, 0.2f); glRectf(40, 320, 44, 380);
        if ((int)(dayCycle * 20) % 2 == 0) glColor3f(1.0f, 0.1f, 0.1f); else glColor3f(0.3f, 0.0f, 0.0f); drawCircle(42, 382, 4);

        glPushMatrix(); glTranslatef(60, 280, 0); glColor3f(0.7f, 0.7f, 0.7f); glRectf(-2, 0, 2, 70);
        glTranslatef(2, 40, 0); applyShearX(0.4f * sin(animTime * 4.0f + side)); glColor3f(0.8f, 0.2f, 0.2f); glRectf(0, 0, 40, 25); glPopMatrix();

        for(int yRow = 40; yRow < 260; yRow += 35) {
            for (int wx = 40; wx <= 65; wx += 25) {
                float seed = yRow * wx * (side + 1);
                bool isLit = (fmod(seed, 3.0f) > 1.2f);

                if (isLit && nightGlow > 0.3f) {
                    glColor3f(1.0f, 0.9f, 0.2f);
                    glPushMatrix();
                    glTranslatef(wx + 7.5f, yRow + 10.0f, 0);
                    float pulse = 1.0f + 0.15f * sin(animTime * 5.0f + wx * 0.1f + yRow * 0.1f);
                    glScalef(pulse, pulse, 1.0f);
                    glRectf(-7.5f, -10.0f, 7.5f, 10.0f);
                    glPopMatrix();
                }
                else if (!isLit && nightGlow > 0.3f) { glColor3f(0.15f, 0.15f, 0.2f); glRectf(wx, yRow, wx + 15, yRow + 20); }
                else { glColor3f(winR, winG, winB); glRectf(wx, yRow, wx + 15, yRow + 20); }
            }
            glColor3f(0.2f, 0.2f, 0.25f); glRectf(38, yRow - 4, 82, yRow);
        }
        glPopMatrix();
    }

    glPushMatrix();
    glColor3f(0.45f, 0.4f, 0.35f); glRectf(-30, 0, 30, 180);
    glColor3f(0.2f, 0.15f, 0.1f); glRectf(-12, 0, 12, 20); drawCircle(0, 20, 12);
    glColor3f(0.1f, 0.05f, 0.0f); glRectf(-1, 0, 1, 30);
    glColor3f(0.6f, 0.15f, 0.15f); glBegin(GL_TRIANGLES); glVertex2f(-35, 180); glVertex2f(35, 180); glVertex2f(0, 240); glEnd();
    glColor3f(1.0f, 0.8f, 0.2f); drawCircle(0, 240, 6);
    glColor3f(winR, winG, winB); glRectf(-18, 60, -6, 95); drawCircle(-12, 95, 6); glRectf(6, 60, 18, 95); drawCircle(12, 95, 6);
    glColor3f(0.3f, 0.2f, 0.15f); drawCircle(0, 140, 25); glColor3f(0.95f, 0.95f, 0.9f); drawCircle(0, 140, 22);
    glPushMatrix(); glTranslatef(0, 140, 0); glRotatef(clockHand, 0, 0, 1); glColor3f(0.1f, 0.1f, 0.1f); glRectf(-2, 0, 2, 16); drawCircle(0, 0, 4); glPopMatrix();
    glPopMatrix();
    drawStreetLamp(-140, 0, lightLevel); drawStreetLamp(140, 0, lightLevel);
    glPopMatrix();
}

// Draws the decorative flower garden patches
void drawGarden(float xOffset) {
    glPushMatrix(); glTranslatef(xOffset, 250, 0); drawLilypad(0, 0);
    glColor3f(0.2f, 0.7f, 0.2f); glRectf(-4, 0, 4, 60); drawCircle(-25, 15, 18); drawCircle(25, 20, 18);
    glTranslatef(0, 60, 0); glScalef(flowerScale, flowerScale, 1.0f);
    glColor3f(0.8f, 0.2f, 0.5f); drawCircle(-25, 15, 20); drawCircle(25, 15, 20);
    glColor3f(1.0f, 0.5f, 0.8f); drawCircle(-15, 10, 18); drawCircle(15, 10, 18); drawCircle(0, 35, 25);
    glColor3f(1.0f, 0.9f, 0.1f); drawCircle(0, 15, 15);
    glPopMatrix();
}

// Draws groups of trees, and adds fireflies if light levels are low
void drawForest(float xOffset, float lightLevel) {
    glPushMatrix(); glTranslatef(xOffset, 250, 0);

    glEnable(GL_BLEND); glPushMatrix(); glColor4f(0.0f, 0.0f, 0.0f, 0.35f); applyShearX(-2.0f * cos(dayCycle)); glScalef(1.0f, 0.14f, 1.0f);
    glBegin(GL_TRIANGLES); glVertex2f(-56, 0); glVertex2f(56, 0); glVertex2f(0, 252); glEnd(); glPopMatrix(); glDisable(GL_BLEND);

    applyShearX(treeShear);
    glColor3f(0.4f, 0.2f, 0.1f); glBegin(GL_POLYGON); glVertex2f(-11, 0); glVertex2f(11, 0); glVertex2f(6, 210); glVertex2f(-6, 210); glEnd();
    glColor3f(0.1f, 0.5f, 0.2f);
    glBegin(GL_TRIANGLES); glVertex2f(-63, 56); glVertex2f(63, 56); glVertex2f(0, 140); glEnd();
    glBegin(GL_TRIANGLES); glVertex2f(-49, 112); glVertex2f(49, 112); glVertex2f(0, 196); glEnd();
    glBegin(GL_TRIANGLES); glVertex2f(-35, 168); glVertex2f(35, 168); glVertex2f(0, 252); glEnd();

    if(lightLevel < 0.4f) {
        glColor4f(0.8f, 1.0f, 0.2f, 1.0f - (lightLevel * 2.5f)); glPointSize(5.0f); glBegin(GL_POINTS);
        glVertex2f(-42, 70 + fireflyY); glVertex2f(35, 126 - fireflyY); glVertex2f(63, 42 + (fireflyY * 1.3f)); glVertex2f(-28, 168 - fireflyY);
        glEnd();
    }
    glPopMatrix();
}

// Layer behind the main landmass updated to be exactly 2200 units wide for smooth looping
void drawBackgroundScenery() {
    glColor3f(0.23f, 0.23f, 0.33f); glBegin(GL_TRIANGLES);
    glVertex2f(-200, 250); glVertex2f(300, 250); glVertex2f(50, 500);
    glVertex2f(150, 250);  glVertex2f(800, 250); glVertex2f(475, 650);
    glVertex2f(600, 250);  glVertex2f(1200, 250); glVertex2f(900, 450);
    glVertex2f(1000, 250); glVertex2f(1600, 250); glVertex2f(1300, 550);
    glVertex2f(1400, 250); glVertex2f(2100, 250); glVertex2f(1750, 400);
    glEnd();

    glColor3f(0.13f, 0.38f, 0.18f);
    drawCircle(200, 250, 300); drawCircle(700, 250, 200);
    drawCircle(1200, 250, 350); drawCircle(1700, 250, 250);
    drawCircle(2100, 250, 200);
}

// Places all the main items (trees, houses, town) spanning exactly 4500 units wide for loop
void drawMainLand(float lightLevel) {
    drawBigBush(-150); drawWindyTree(-50); drawBigBush(50);
    drawGarden(400); drawLilypad(450, 250); drawGarden(550);
    drawRiverReeds(620, 250); drawLilypad(700, 250); drawRiverReeds(850, 250); drawGarden(750);

    drawCitySkyline(lightLevel);
    drawMegaFerrisWheel(1550, 480, lightLevel);

    drawGrandTown(1250, lightLevel);
    drawGrandTown(1850, lightLevel);

    drawForest(2200, lightLevel); drawForest(2400, lightLevel); drawForest(2600, lightLevel); drawForest(2800, lightLevel); drawForest(3000, lightLevel);

    drawHouseWithChimney(3250, 0); drawHouseWithChimney(3500, 1); drawHouseWithChimney(3750, 2);
    drawDog(3950);
}

// Main rendering function containing the infinite loop logic using modulo mapping
void drawEntireWorld(float zR, float zG, float zB, float mR, float mG, float mB, float hR, float hG, float hB, float lightLevel) {

    // NEW 3-TIER BEAUTIFUL SKY GRADIENT
    glBegin(GL_QUADS);
        // Zenith (Top) fading to Mid-Sky
        glColor3f(zR, zG, zB); glVertex2f(-2000, 1000); glVertex2f(3000, 1000);
        glColor3f(mR, mG, mB); glVertex2f(3000, 600); glVertex2f(-2000, 600);

        // Mid-Sky fading to Horizon Glow
        glColor3f(mR, mG, mB); glVertex2f(-2000, 600); glVertex2f(3000, 600);
        glColor3f(hR, hG, hB); glVertex2f(3000, 250); glVertex2f(-2000, 250);
    glEnd();

    // Stars at night
    if(lightLevel < 0.5f) {
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f - (lightLevel * 2.0f)); glPointSize(2.0f); glBegin(GL_POINTS);
        glVertex2f(100, 520); glVertex2f(350, 470); glVertex2f(500, 580); glVertex2f(700, 490); glVertex2f(900, 620); glVertex2f(150, 410); glVertex2f(280, 600); glVertex2f(640, 530); glVertex2f(820, 440);
        glEnd();
    }

    // Anchored sun and moon cycle
    glPushMatrix();
    glTranslatef(500, 250, 0);
    glRotatef(dayCycle * 57.29f, 0, 0, 1);

    glPushMatrix();
    glTranslatef(0, 450, 0);
    glPushMatrix(); glRotatef(sunSpin, 0, 0, 1); glColor3f(1.0f, 0.6f, 0.1f);
    for(int i = 0; i < 8; i++) { glRotatef(45, 0, 0, 1); glBegin(GL_TRIANGLES); glVertex2f(-12, 40); glVertex2f(12, 40); glVertex2f(0, 75); glEnd(); }
    glPopMatrix();
    glColor3f(1.0f, 0.9f, 0.2f); drawCircle(0, 0, 45);
    glPopMatrix();

    glPushMatrix(); glTranslatef(0, -450, 0); glColor3f(0.9f, 0.95f, 1.0f); drawCircle(0, 0, 40); glColor3f(0.7f, 0.75f, 0.85f); drawCircle(-12, 10, 8); drawCircle(15, -5, 12); drawCircle(0, -15, 6);
    glPopMatrix();
    glPopMatrix();

    drawBirds();

    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glPushMatrix(); float cloudX = (float)fmod((double)cloudScroll, 2000.0); if(cloudX < 0) cloudX += 2000.0f;
    drawFluffyCloud(cloudX - 200, 550, 1.4f, lightLevel);
    drawFluffyCloud(cloudX + 400, 650, 1.0f, lightLevel);
    drawFluffyCloud(cloudX + 900, 520, 1.8f, lightLevel);
    glPopMatrix(); glDisable(GL_BLEND);

    // Far Mountains
    drawDistantMountains(travelDist * 0.05f);

    // Repeating Background Hills (Every 2200 units)
    float bgOffset = fmod(travelDist * 0.3f, 2200.0f);
    glPushMatrix();
    glTranslatef(-bgOffset, 0, 0);
    drawBackgroundScenery();
    glTranslatef(2200.0f, 0, 0);
    drawBackgroundScenery();
    glTranslatef(2200.0f, 0, 0);
    drawBackgroundScenery();
    glPopMatrix();

    // Infinite Solid Ground Color Base
    glColor3f(0.15f, 0.5f, 0.15f);
    glRectf(-1000, -500, 4000, 260);

    // Repeating Foreground Elements (Every 4500 units)
    float mainOffset = fmod(travelDist, 4500.0f);
    glPushMatrix();
    glTranslatef(-mainOffset, 0, 0);
    drawMainLand(lightLevel);
    glTranslatef(4500.0f, 0, 0);
    drawMainLand(lightLevel);
    glPopMatrix();

    drawBoat();
    drawRain(lightLevel);
}

// Display callback handling frame clearing and rendering layers
void display() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    float lightLevel = 0.5f * (sin(dayCycle) + 1.0f);
    float sunsetGlow = (1.0f - fabs(sin(dayCycle)));

    // NEW: 3 distinct color tiers for a gorgeous sky gradient
    // Zenith (High up)
    float zR = 0.05f * lightLevel;
    float zG = 0.25f * lightLevel;
    float zB = 0.75f * lightLevel + 0.05f;

    // Mid-Sky (Transitional)
    float mR = 0.20f * lightLevel + 0.5f * sunsetGlow;
    float mG = 0.50f * lightLevel + 0.3f * sunsetGlow;
    float mB = 0.90f * lightLevel + 0.1f;

    // Horizon (Warm, bright atmospheric scattering)
    float hR = 0.55f * lightLevel + 0.85f * sunsetGlow;
    float hG = 0.85f * lightLevel + 0.45f * sunsetGlow + 0.05f;
    float hB = 1.00f * lightLevel + 0.15f;

    double clipReflect[] = {0.0, -1.0, 0.0, 250.0};
    glClipPlane(GL_CLIP_PLANE0, clipReflect); glEnable(GL_CLIP_PLANE0);
    glPushMatrix();
        glTranslatef(0, 250, 0); applyShearX(0.06f * sin(animTime)); glScalef(1.0f, -1.0f, 1.0f); glTranslatef(0, -250, 0);
        drawEntireWorld(zR, zG, zB, mR, mG, mB, hR, hG, hB, lightLevel);
    glPopMatrix(); glDisable(GL_CLIP_PLANE0);

    double clipNormal[] = {0.0, 1.0, 0.0, -250.0};
    glClipPlane(GL_CLIP_PLANE0, clipNormal); glEnable(GL_CLIP_PLANE0);
    glPushMatrix();
        drawEntireWorld(zR, zG, zB, mR, mG, mB, hR, hG, hB, lightLevel);
    glPopMatrix(); glDisable(GL_CLIP_PLANE0);

    drawUnderwaterFishes();
    drawWaterWithWaves();

    glutSwapBuffers();
}

// Timer function to update physics and animation states per frame
void update(int value) {
    travelDist += 2.2f;
    dayCycle += 0.003f;
    animTime += 0.05f;

    boatX = 300.0f + 14.0f * sin(animTime * 0.4f);
    clockHand -= 2.5f;

    if(growing) { flowerScale += 0.005f; if(flowerScale > 1.25f) growing = false; }
    else { flowerScale -= 0.005f; if(flowerScale < 0.95f) growing = true; }

    if(windBlowing) { treeShear += 0.002f; if(treeShear > 0.12f) windBlowing = false; }
    else { treeShear -= 0.002f; if(treeShear < -0.08f) windBlowing = true; }

    fireflyY = 12.0f * sin(dayCycle * 25.0f);
    ferrisWheel += 0.8f;
    cloudScroll -= 0.5f;
    sunSpin -= 1.5f;

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

// Window resize handler to maintain aspect ratio and fill the screen
void reshape(int w, int h) {
    if (h == 0) h = 1;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    float aspect = (float)w / (float)h;
    float expandedWidth = 700.0f * aspect;

    gluOrtho2D(0, expandedWidth, 0, 700.0f);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void init() {
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1000, 700);
    glutCreateWindow("The Masterpiece River Adventure - The Big City!");

    init();

    glutReshapeFunc(reshape);
    glutDisplayFunc(display);
    glutTimerFunc(0, update, 0);
    glutMainLoop();
    return 0;
}
