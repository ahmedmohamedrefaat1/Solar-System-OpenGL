// ============================================================
// Procedural Texture Asset Generator for Solar System Exploration 3D
// Synthesizes seamless equirectangular planetary maps, deep-space
// skybox faces, asteroid rock, and meteor plasma textures as 24-bit BMPs
// (compatible with stb_image and converted to JPG/PNG if desired).
// ============================================================
#include "../src/math_utils.h"
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

static bool writeBMP(const std::string& path, int w, int h, const std::vector<unsigned char>& rgb) {
    FILE* f = fopen(path.c_str(), "wb");
    if (!f) {
        fprintf(stderr, "Failed to open %s for writing\n", path.c_str());
        return false;
    }
    int rowStride = (w * 3 + 3) & ~3;
    int imgSize = rowStride * h;
    int fileSize = 54 + imgSize;

    unsigned char header[54] = {};
    header[0] = 'B'; header[1] = 'M';
    header[2] = (unsigned char)(fileSize & 0xFF);
    header[3] = (unsigned char)((fileSize >> 8) & 0xFF);
    header[4] = (unsigned char)((fileSize >> 16) & 0xFF);
    header[5] = (unsigned char)((fileSize >> 24) & 0xFF);
    header[10] = 54;
    header[14] = 40;
    header[18] = (unsigned char)(w & 0xFF);
    header[19] = (unsigned char)((w >> 8) & 0xFF);
    header[20] = (unsigned char)((w >> 16) & 0xFF);
    header[21] = (unsigned char)((w >> 24) & 0xFF);
    header[22] = (unsigned char)(h & 0xFF);
    header[23] = (unsigned char)((h >> 8) & 0xFF);
    header[24] = (unsigned char)((h >> 16) & 0xFF);
    header[25] = (unsigned char)((h >> 24) & 0xFF);
    header[26] = 1;
    header[28] = 24;
    header[34] = (unsigned char)(imgSize & 0xFF);
    header[35] = (unsigned char)((imgSize >> 8) & 0xFF);
    header[36] = (unsigned char)((imgSize >> 16) & 0xFF);
    header[37] = (unsigned char)((imgSize >> 24) & 0xFF);

    fwrite(header, 1, 54, f);
    std::vector<unsigned char> row(rowStride, 0);
    for (int y = h - 1; y >= 0; --y) {
        for (int x = 0; x < w; ++x) {
            int idx = (y * w + x) * 3;
            row[x * 3 + 0] = rgb[idx + 2]; // B
            row[x * 3 + 1] = rgb[idx + 1]; // G
            row[x * 3 + 2] = rgb[idx + 0]; // R
        }
        fwrite(row.data(), 1, rowStride, f);
    }
    fclose(f);
    return true;
}

static void setPixel(std::vector<unsigned char>& rgb, int w, int x, int y, float r, float g, float b) {
    int idx = (y * w + x) * 3;
    rgb[idx + 0] = (unsigned char)(clampf(r, 0.0f, 1.0f) * 255.0f);
    rgb[idx + 1] = (unsigned char)(clampf(g, 0.0f, 1.0f) * 255.0f);
    rgb[idx + 2] = (unsigned char)(clampf(b, 0.0f, 1.0f) * 255.0f);
}

static void genPlanet(const std::string& outDir, const std::string& name, int id) {
    const int w = 512, h = 256;
    std::vector<unsigned char> rgb(w * h * 3);

    for (int y = 0; y < h; ++y) {
        float v = (float)y / (float)h;
        float lat = (v - 0.5f) * 2.0f; // -1 to 1
        float polar = smoothstepf(0.75f, 0.96f, fabsf(lat));
        for (int x = 0; x < w; ++x) {
            float u = (float)x / (float)w;
            float n1 = seamlessNoise(u, v, 10.0f, 5.0f);
            float n2 = seamlessNoise(u + 0.37f, v + 0.19f, 24.0f, 12.0f);
            float n3 = seamlessNoise(u + 0.71f, v + 0.43f, 48.0f, 24.0f);
            float r = 0.5f, g = 0.5f, b = 0.5f;

            switch (id) {
            case 0: { // Sun
                float plasma = 0.5f + 0.5f * sinf((n1 * 6.0f + n2 * 3.0f) * PI);
                r = lerpf(0.92f, 1.00f, plasma);
                g = lerpf(0.32f, 0.86f, plasma * 0.85f + n3 * 0.15f);
                b = lerpf(0.03f, 0.30f, plasma * plasma);
                break;
            }
            case 1: { // Mercury
                float crater = smoothstepf(0.18f, 0.52f, fabsf(n2));
                float base = 0.42f + n1 * 0.16f + n3 * 0.08f;
                base *= lerpf(0.72f, 1.08f, crater);
                r = base * 1.04f; g = base * 0.99f; b = base * 0.93f;
                break;
            }
            case 2: { // Venus
                float swirl = sinf(lat * 9.0f + n1 * 4.5f + n2 * 1.8f) * 0.5f + 0.5f;
                r = lerpf(0.76f, 0.96f, swirl);
                g = lerpf(0.52f, 0.79f, swirl);
                b = lerpf(0.22f, 0.46f, swirl * 0.7f + n3 * 0.3f);
                break;
            }
            case 3: { // Earth
                float continent = n1 * 0.72f + n2 * 0.28f;
                if (continent > 0.06f) {
                    float elev = smoothstepf(0.06f, 0.45f, continent);
                    r = lerpf(0.14f, 0.56f, elev);
                    g = lerpf(0.46f, 0.48f, elev);
                    b = lerpf(0.14f, 0.28f, elev);
                } else {
                    float depth = smoothstepf(-0.45f, 0.06f, continent);
                    r = lerpf(0.03f, 0.08f, depth);
                    g = lerpf(0.12f, 0.34f, depth);
                    b = lerpf(0.36f, 0.68f, depth);
                }
                // Polar ice caps
                r = lerpf(r, 0.94f, polar);
                g = lerpf(g, 0.97f, polar);
                b = lerpf(b, 1.00f, polar);
                // Cloud wisps
                float clouds = smoothstepf(0.24f, 0.58f, n2 * 0.6f + n3 * 0.4f);
                r = lerpf(r, 0.96f, clouds * 0.55f);
                g = lerpf(g, 0.98f, clouds * 0.55f);
                b = lerpf(b, 1.00f, clouds * 0.55f);
                break;
            }
            case 4: { // Mars
                float rust = 0.5f + 0.5f * (n1 * 0.65f + n2 * 0.35f);
                r = lerpf(0.52f, 0.86f, rust);
                g = lerpf(0.20f, 0.42f, rust);
                b = lerpf(0.10f, 0.22f, rust);
                r = lerpf(r, 0.92f, polar * 0.85f);
                g = lerpf(g, 0.90f, polar * 0.85f);
                b = lerpf(b, 0.88f, polar * 0.85f);
                break;
            }
            case 5: { // Jupiter
                float band = sinf(lat * 18.0f + n1 * 2.2f + n2 * 0.8f) * 0.5f + 0.5f;
                r = lerpf(0.68f, 0.93f, band);
                g = lerpf(0.45f, 0.82f, band);
                b = lerpf(0.28f, 0.66f, band);
                // Great Red Spot
                float du = (u - 0.62f) * 3.8f;
                float dv = (lat + 0.28f) * 6.5f;
                float spot = 1.0f - smoothstepf(0.15f, 0.55f, sqrtf(du * du + dv * dv) + n2 * 0.08f);
                r = lerpf(r, 0.88f, spot * 0.85f);
                g = lerpf(g, 0.28f, spot * 0.85f);
                b = lerpf(b, 0.16f, spot * 0.85f);
                break;
            }
            case 6: { // Saturn
                float band = sinf(lat * 14.0f + n1 * 1.1f) * 0.5f + 0.5f;
                r = lerpf(0.76f, 0.93f, band);
                g = lerpf(0.66f, 0.85f, band);
                b = lerpf(0.46f, 0.66f, band);
                break;
            }
            case 7: { // Uranus
                float band = sinf(lat * 7.0f + n1 * 0.6f) * 0.5f + 0.5f;
                r = lerpf(0.44f, 0.62f, band);
                g = lerpf(0.76f, 0.90f, band);
                b = lerpf(0.84f, 0.96f, band);
                break;
            }
            case 8: { // Neptune
                float band = sinf(lat * 11.0f + n1 * 1.8f + n2 * 0.7f) * 0.5f + 0.5f;
                r = lerpf(0.08f, 0.24f, band);
                g = lerpf(0.18f, 0.46f, band);
                b = lerpf(0.62f, 0.94f, band);
                break;
            }
            }
            setPixel(rgb, w, x, y, r, g, b);
        }
    }
    writeBMP(outDir + "/" + name, w, h, rgb);
}

static void genSkyboxFace(const std::string& outDir, const std::string& name, int seed) {
    const int w = 512, h = 512;
    std::vector<unsigned char> rgb(w * h * 3);
    for (int y = 0; y < h; ++y) {
        float v = (float)y / (float)h;
        for (int x = 0; x < w; ++x) {
            float u = (float)x / (float)w;
            float neb1 = fbmNoise(u * 4.5f + seed * 13.1f, v * 4.5f + seed * 7.7f, 4);
            float neb2 = fbmNoise(u * 8.0f + seed * 29.3f, v * 8.0f + seed * 17.9f, 3);
            float nMask = smoothstepf(0.10f, 0.72f, neb1);
            float r = 0.008f + nMask * 0.045f + fmaxf(0.0f, neb2) * 0.02f;
            float g = 0.010f + nMask * 0.032f + fmaxf(0.0f, neb2) * 0.025f;
            float b = 0.024f + nMask * 0.095f + fmaxf(0.0f, neb2) * 0.04f;

            // Crisp procedural starfield
            float hVal = noiseHash(x + seed * 4099, y + seed * 8191);
            if (hVal > 0.9935f) {
                float bright = smoothstepf(0.9935f, 0.9998f, hVal);
                float tint = noiseHash2(x * 3 + seed, y * 5 + seed);
                r += bright * (tint > 0.2f ? 1.0f : 0.78f);
                g += bright * (tint > -0.2f ? 0.95f : 0.85f);
                b += bright * (tint < 0.0f ? 1.0f : 0.82f);
            }
            setPixel(rgb, w, x, y, r, g, b);
        }
    }
    writeBMP(outDir + "/" + name, w, h, rgb);
}

static void genRockAndFire(const std::string& outDir) {
    const int w = 256, h = 256;
    std::vector<unsigned char> rgb(w * h * 3);
    // Asteroid rock
    for (int y = 0; y < h; ++y) {
        float v = (float)y / (float)h;
        for (int x = 0; x < w; ++x) {
            float u = (float)x / (float)w;
            float n = seamlessNoise(u, v, 12.0f, 12.0f) * 0.6f + seamlessNoise(u + 0.3f, v + 0.5f, 28.0f, 28.0f) * 0.4f;
            float gVal = 0.34f + n * 0.22f;
            setPixel(rgb, w, x, y, gVal * 1.06f, gVal * 0.98f, gVal * 0.90f);
        }
    }
    writeBMP(outDir + "/asteroid.bmp", w, h, rgb);

    // Meteor fire plasma
    for (int y = 0; y < h; ++y) {
        float v = (float)y / (float)h;
        for (int x = 0; x < w; ++x) {
            float u = (float)x / (float)w;
            float n = 0.5f + 0.5f * seamlessNoise(u, v, 14.0f, 14.0f);
            setPixel(rgb, w, x, y, lerpf(0.85f, 1.0f, n), lerpf(0.22f, 0.82f, n), lerpf(0.02f, 0.25f, n * n));
        }
    }
    writeBMP(outDir + "/meteor1.bmp", w, h, rgb);
}

int main(int argc, char** argv) {
    std::string outDir = (argc > 1) ? argv[1] : "assets/textures";
    genPlanet(outDir, "sun.bmp", 0);
    genPlanet(outDir, "mercury.bmp", 1);
    genPlanet(outDir, "venus.bmp", 2);
    genPlanet(outDir, "earth.bmp", 3);
    genPlanet(outDir, "mars.bmp", 4);
    genPlanet(outDir, "jupiter.bmp", 5);
    genPlanet(outDir, "saturn.bmp", 6);
    genPlanet(outDir, "uranus.bmp", 7);
    genPlanet(outDir, "neptune.bmp", 8);
    for (int i = 1; i <= 6; ++i) {
        genSkyboxFace(outDir, "skybox" + std::to_string(i) + ".bmp", i);
    }
    genRockAndFire(outDir);
    printf("Generated all 17 procedural textures in %s\n", outDir.c_str());
    return 0;
}
