// ============================================================
// Unit Tests for Solar System Exploration 3D Core Math & Noise
// Tests math_utils.h functions: clamping, interpolation, smoothstep,
// chunk key hashing, 3D distance, sphere collision, normalization,
// angle wrapping, and procedural noise determinism/bounds.
// ============================================================
#include "math_utils.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <unordered_set>

static int gPassed = 0;
static int gFailed = 0;

#define EXPECT_TRUE(cond, msg) do { \
    if (cond) { gPassed++; } \
    else { gFailed++; fprintf(stderr, "[FAIL] %s (line %d)\n", msg, __LINE__); } \
} while (0)

#define EXPECT_NEAR(a, b, eps, msg) do { \
    float _a = (a), _b = (b); \
    if (fabsf(_a - _b) <= (eps)) { gPassed++; } \
    else { gFailed++; fprintf(stderr, "[FAIL] %s: got %.6f, expected %.6f (line %d)\n", msg, _a, _b, __LINE__); } \
} while (0)

static void testClampAndLerp() {
    EXPECT_NEAR(clampf(5.0f, 0.0f, 10.0f), 5.0f, 1e-6f, "clampf inside range");
    EXPECT_NEAR(clampf(-3.0f, 0.0f, 10.0f), 0.0f, 1e-6f, "clampf below min");
    EXPECT_NEAR(clampf(15.0f, 0.0f, 10.0f), 10.0f, 1e-6f, "clampf above max");
    EXPECT_TRUE(clampI(-5, 0, 10) == 0, "clampI below min");
    EXPECT_TRUE(clampI(12, 0, 10) == 10, "clampI above max");
    EXPECT_TRUE(clampI(4, 0, 10) == 4, "clampI inside range");

    EXPECT_NEAR(lerpf(10.0f, 20.0f, 0.0f), 10.0f, 1e-6f, "lerpf t=0");
    EXPECT_NEAR(lerpf(10.0f, 20.0f, 1.0f), 20.0f, 1e-6f, "lerpf t=1");
    EXPECT_NEAR(lerpf(10.0f, 20.0f, 0.5f), 15.0f, 1e-6f, "lerpf t=0.5");

    EXPECT_NEAR(smoothstepf(0.0f, 1.0f, -1.0f), 0.0f, 1e-6f, "smoothstepf below edge0");
    EXPECT_NEAR(smoothstepf(0.0f, 1.0f, 0.5f), 0.5f, 1e-6f, "smoothstepf midpoint");
    EXPECT_NEAR(smoothstepf(0.0f, 1.0f, 2.0f), 1.0f, 1e-6f, "smoothstepf above edge1");
    EXPECT_NEAR(smoothstepf(2.0f, 2.0f, 2.0f), 1.0f, 1e-6f, "smoothstepf degenerate equal edges");
}

static void testGeometryAndCollision() {
    EXPECT_NEAR(wrapAngle360(-90.0f), 270.0f, 1e-5f, "wrapAngle360 negative");
    EXPECT_NEAR(wrapAngle360(450.0f), 90.0f, 1e-5f, "wrapAngle360 >360");
    EXPECT_NEAR(wrapAngle360(360.0f), 0.0f, 1e-5f, "wrapAngle360 exact 360");

    EXPECT_NEAR(distance3D(0.0f, 0.0f, 0.0f, 3.0f, 4.0f, 0.0f), 5.0f, 1e-5f, "distance3D 3-4-5 triangle");
    EXPECT_TRUE(checkSphereCollision(0, 0, 0, 1.0f, 1.5f, 0, 0, 0.6f), "sphere collision overlapping");
    EXPECT_TRUE(!checkSphereCollision(0, 0, 0, 1.0f, 3.0f, 0, 0, 0.5f), "sphere collision separated");

    float nx = 3.0f, ny = 4.0f, nz = 0.0f;
    normalize3(nx, ny, nz);
    EXPECT_NEAR(nx, 0.6f, 1e-5f, "normalize3 x");
    EXPECT_NEAR(ny, 0.8f, 1e-5f, "normalize3 y");
    EXPECT_NEAR(nz, 0.0f, 1e-5f, "normalize3 z");

    float zx = 0.0f, zy = 0.0f, zz = 0.0f;
    normalize3(zx, zy, zz);
    EXPECT_NEAR(zy, 1.0f, 1e-5f, "normalize3 zero vector safe fallback to +Y");
}

static void testChunkKeys() {
    std::unordered_set<long long> keys;
    for (int cx = -25; cx <= 25; ++cx) {
        for (int cz = -25; cz <= 25; ++cz) {
            keys.insert(makeChunkKey(cx, cz));
        }
    }
    EXPECT_TRUE(keys.size() == 51 * 51, "makeChunkKey collision-free across 51x51 grid");
}

static void testNoiseDeterminismAndBounds() {
    bool inBounds = true;
    for (int i = -20; i <= 20; ++i) {
        for (int j = -20; j <= 20; ++j) {
            float h1 = noiseHash(i, j);
            float h2 = noiseHash(i, j);
            if (h1 != h2 || h1 < -1.001f || h1 > 1.001f) {
                inBounds = false;
            }
        }
    }
    EXPECT_TRUE(inBounds, "noiseHash deterministic and within [-1, 1]");

    float f1 = fbmNoise(12.34f, -56.78f, 4, 0.5f);
    float f2 = fbmNoise(12.34f, -56.78f, 4, 0.5f);
    EXPECT_NEAR(f1, f2, 1e-6f, "fbmNoise deterministic");
    EXPECT_TRUE(f1 >= -1.01f && f1 <= 1.01f, "fbmNoise within [-1, 1]");
    EXPECT_NEAR(fbmNoise(1.0f, 1.0f, 0, 0.5f), 0.0f, 1e-6f, "fbmNoise 0 octaves safe");

    float r = ridgeNoise(4.2f, 9.1f, 4);
    EXPECT_TRUE(r >= 0.0f && r <= 1.01f, "ridgeNoise within [0, 1]");

    // Seamless noise continuity across u=0 and u=1 boundary
    float s0 = seamlessNoise(0.0f, 0.5f, 10.0f, 5.0f);
    float s1 = seamlessNoise(1.0f, 0.5f, 10.0f, 5.0f);
    EXPECT_NEAR(s0, s1, 1e-5f, "seamlessNoise wraps seamlessly at u=0 and u=1");
}

int main() {
    testClampAndLerp();
    testGeometryAndCollision();
    testChunkKeys();
    testNoiseDeterminismAndBounds();

    printf("SolarMathUnitTests: %d passed, %d failed\n", gPassed, gFailed);
    return (gFailed == 0) ? 0 : 1;
}
