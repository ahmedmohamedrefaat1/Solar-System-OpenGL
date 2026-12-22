#pragma once

#include <cmath>
#include <cstdint>
#include <cstdlib>

// ============================================================
// Solar System Exploration 3D — Core Math & Procedural Noise
// Shared between the OpenGL application and unit tests.
// ============================================================

#ifndef PI
#define PI 3.14159265358979323846f
#endif
#ifndef TWO_PI
#define TWO_PI (2.0f * PI)
#endif
#ifndef DEG2RAD
#define DEG2RAD (PI / 180.0f)
#endif
#ifndef RAD2DEG
#define RAD2DEG (180.0f / PI)
#endif

inline float clampf(float v, float minV, float maxV) {
    if (v < minV) return minV;
    if (v > maxV) return maxV;
    return v;
}

inline float lerpf(float a, float b, float t) {
    return a + (b - a) * t;
}

inline float smoothstepf(float edge0, float edge1, float x) {
    if (fabsf(edge1 - edge0) < 1e-7f) return (x >= edge1) ? 1.0f : 0.0f;
    float t = clampf((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

inline int clampI(int v, int minV, int maxV) {
    if (v < minV) return minV;
    if (v > maxV) return maxV;
    return v;
}

inline long long makeChunkKey(int cx, int cz) {
    return (static_cast<long long>(cx) << 32) ^ static_cast<unsigned int>(cz);
}

inline float noiseHash(int x, int y) {
    int n = x + y * 7927;
    n = (n << 13) ^ n;
    return 1.0f - ((n * (n * n * 15731 + 789221) + 1376312589) & 0x7fffffff) / 1073741824.0f;
}

inline float noiseHash2(int x, int y) {
    int n = x * 1619 + y * 31337;
    n = (n << 13) ^ n;
    return 1.0f - ((n * (n * n * 15731 + 789221) + 1376312589) & 0x7fffffff) / 1073741824.0f;
}

inline float smoothedNoise(float x, float y) {
    int ix = static_cast<int>(floorf(x));
    int iy = static_cast<int>(floorf(y));
    float fx = x - ix;
    float fy = y - iy;
    fx = fx * fx * (3.0f - 2.0f * fx);
    fy = fy * fy * (3.0f - 2.0f * fy);
    float v00 = noiseHash(ix, iy);
    float v10 = noiseHash(ix + 1, iy);
    float v01 = noiseHash(ix, iy + 1);
    float v11 = noiseHash(ix + 1, iy + 1);
    float i0 = v00 + fx * (v10 - v00);
    float i1 = v01 + fx * (v11 - v01);
    return i0 + fy * (i1 - i0);
}

inline float smoothedNoise2(float x, float y) {
    int ix = static_cast<int>(floorf(x));
    int iy = static_cast<int>(floorf(y));
    float fx = x - ix;
    float fy = y - iy;
    fx = fx * fx * (3.0f - 2.0f * fx);
    fy = fy * fy * (3.0f - 2.0f * fy);
    float v00 = noiseHash2(ix, iy);
    float v10 = noiseHash2(ix + 1, iy);
    float v01 = noiseHash2(ix, iy + 1);
    float v11 = noiseHash2(ix + 1, iy + 1);
    float i0 = v00 + fx * (v10 - v00);
    float i1 = v01 + fx * (v11 - v01);
    return i0 + fy * (i1 - i0);
}

inline float fbmNoise(float x, float y, int octaves, float persistence = 0.5f) {
    if (octaves <= 0) return 0.0f;
    float value = 0.0f, amplitude = 1.0f, freq = 1.0f, maxVal = 0.0f;
    for (int i = 0; i < octaves; i++) {
        value += smoothedNoise(x * freq, y * freq) * amplitude;
        maxVal += amplitude;
        amplitude *= persistence;
        freq *= 2.0f;
    }
    return (maxVal > 0.0f) ? (value / maxVal) : 0.0f;
}

inline float ridgeNoise(float x, float y, int octaves) {
    if (octaves <= 0) return 0.0f;
    float value = 0.0f, amplitude = 1.0f, freq = 1.0f, maxVal = 0.0f;
    for (int i = 0; i < octaves; i++) {
        float n = smoothedNoise(x * freq, y * freq);
        n = 1.0f - fabsf(n);
        n = n * n;
        value += n * amplitude;
        maxVal += amplitude;
        amplitude *= 0.45f;
        freq *= 2.1f;
    }
    return (maxVal > 0.0f) ? (value / maxVal) : 0.0f;
}

inline float warpedFBM(float x, float y, int octaves, float warpStr = 25.0f) {
    float wx = fbmNoise(x * 0.003f + 100.0f, y * 0.003f + 200.0f, 3) * warpStr;
    float wy = fbmNoise(x * 0.003f + 300.0f, y * 0.003f + 400.0f, 3) * warpStr;
    return fbmNoise((x + wx) * 0.005f, (y + wy) * 0.005f, octaves, 0.55f);
}

inline float plateauNoise(float x, float y, int octaves) {
    float n = fbmNoise(x, y, octaves, 0.5f);
    float steps = 5.0f;
    return floorf(n * steps + 0.5f) / steps;
}

inline float seamlessNoise(float u, float v, float scaleX, float scaleY) {
    float x1 = u * scaleX;
    float x2 = (u - 1.0f) * scaleX;
    float y = v * scaleY;
    float w = u;
    w = w * w * (3.0f - 2.0f * w);
    return fbmNoise(x1, y, 4, 0.5f) * (1.0f - w) + fbmNoise(x2, y, 4, 0.5f) * w;
}

inline float wrapAngle360(float a) {
    while (a < 0.0f) a += 360.0f;
    while (a >= 360.0f) a -= 360.0f;
    return a;
}

inline float distance3D(float x1, float y1, float z1, float x2, float y2, float z2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    float dz = z2 - z1;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

inline bool checkSphereCollision(float x1, float y1, float z1, float r1,
    float x2, float y2, float z2, float r2) {
    return distance3D(x1, y1, z1, x2, y2, z2) <= (r1 + r2);
}

inline float randRange(float minV, float maxV) {
    return minV + (maxV - minV) * (static_cast<float>(rand()) / static_cast<float>(RAND_MAX));
}

inline void normalize3(float& x, float& y, float& z) {
    float len = sqrtf(x * x + y * y + z * z);
    if (len < 0.00001f) {
        x = 0.0f; y = 1.0f; z = 0.0f;
        return;
    }
    x /= len; y /= len; z /= len;
}
