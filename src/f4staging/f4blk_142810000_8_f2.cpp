// src/f4staging/f4blk_142810000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x142818b80
namespace f4m_142818b80 {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3 operator+(const NiPoint3& o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
    float Dot(const NiPoint3& o) const { return x * o.x + y * o.y + z * o.z; }
    float Length() const { return sqrtf(Dot(*this)); }
    float Unitize() {
        float length = Length();
        if (length > 1.0e-6f) {
            float inverse = 1.0f / length;
            x *= inverse;
            y *= inverse;
            z *= inverse;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return length;
    }
};

struct NiColorA {
    float r, g, b, a;
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
};

struct NiPoint4 {
    float x, y, z, w;
};

struct NiTransform {
    NiPoint4 rotate[3];
    NiPoint3 translate;
    float scale;
};

class NiCamera {
public:
    char pad[0x70];
    NiTransform world;
    bool WorldPtToScreenPt3(const NiPoint3& kPt, float& fBx, float& fBy, float& fBz, float fZeroTolerance) const;
};

class NiLight {
public:
    char pad[0x70];
    NiTransform world;
    char pad2[0x138 - 0xb0];
    float radius;
};

struct BSLensFlareRenderData {
    float radius;
};

class BSLight {
public:
    char pad[0xb8];
    NiLight* spLight;
    char pad2[0x164 - 0xc0];
    unsigned LensFlareLastFrame;
    unsigned LensFlareFrameCount;
    unsigned LensFlareIndex;
    char pad3[0x188 - 0x170];
    BSLensFlareRenderData* pLensFlare;
};

template <class T>
struct BSTArrayIterator {
    T* p;
    BSTArrayIterator(T* q) : p(q) {}
    T operator*() const { return *p; }
    void operator++() { ++p; }
    bool operator!=(const BSTArrayIterator& o) const { return p != o.p; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() const {
        T* first = static_cast<T*>(this->data);
        if (!size)
            first = 0;
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end() const { return BSTArrayIterator<T>(!size ? 0 : static_cast<T*>(this->data) + size); }
};

extern void* DAT_146722bd0;
extern unsigned DAT_146722bd8;
extern unsigned DAT_146722bdc;
extern unsigned DAT_146722be0;
extern unsigned DAT_146722be4;
extern BSTArray<BSLight*, BSTArrayHeapAllocator> DAT_146722bf0;
extern NiPoint3 DAT_146722c08;
extern NiColorA DAT_146722c20[16];
extern float DAT_146722d2c;
extern unsigned DAT_146541f88;
extern NiColorA DAT_143848cb0;
extern float DAT_1438c7b40;

class BSImagespaceShaderLensFlare {
public:
    static void SetupVisLightData(const NiCamera& arCamera);
};

// src: PC_PDB_2019 0x142818b80
void BSImagespaceShaderLensFlare::SetupVisLightData(const NiCamera& arCamera) {
    BSLight* pneedsfreeindex[16];
    NiColorA needsfreeindexcolor[16];
    bool usedIndex[16] = {};
    unsigned needsFreeIndexCount = 0;

    DAT_146722bd8 = 0;
    if (DAT_146722bd0) {
        NiPoint3 lensFlareOrigin;
        lensFlareOrigin = DAT_146722c08 + arCamera.world.translate;
        NiColorA col = DAT_143848cb0;
        if (DAT_146722d2c > 0.0f && arCamera.WorldPtToScreenPt3(lensFlareOrigin, col.r, col.g, col.b, 1.0e-5f)) {
            NiPoint3 camDir(arCamera.world.rotate[0].x, arCamera.world.rotate[0].y, arCamera.world.rotate[0].z);
            camDir.Unitize();
            NiPoint3 sunDir = DAT_146722c08;
            sunDir.Unitize();
            if (camDir.Dot(sunDir) > 0.0f) {
                col.b = 1.0f;
                col.g = 1.0f - col.g;
                if (DAT_146541f88 == DAT_146722be0 + 1) {
                    ++DAT_146722bdc;
                    usedIndex[DAT_146722be4] = true;
                    DAT_146722c20[DAT_146722be4] = col;
                } else {
                    DAT_146722bdc = 1;
                    pneedsfreeindex[needsFreeIndexCount] = 0;
                    needsfreeindexcolor[needsFreeIndexCount] = col;
                    ++needsFreeIndexCount;
                }
                DAT_146722be0 = DAT_146541f88;
                ++DAT_146722bd8;
            }
        }
    }

    for (BSLight* light : DAT_146722bf0) {
        if (needsFreeIndexCount < 15) {
            NiLight* nl = light->spLight;
            BSLensFlareRenderData* flare = light->pLensFlare;
            NiPoint3 lensFlareOrigin = nl->world.translate;
            NiColorA col = DAT_143848cb0;
            if (arCamera.WorldPtToScreenPt3(lensFlareOrigin, col.r, col.g, col.b, 1.0e-5f)) {
                NiPoint3 camDir(arCamera.world.rotate[0].x, arCamera.world.rotate[0].y, arCamera.world.rotate[0].z);
                camDir.Unitize();
                NiPoint3 toLight = lensFlareOrigin - arCamera.world.translate;
                float distance = toLight.Length();
                float t = (distance - nl->radius * flare->radius);
                if (!(t > 0.0f))
                    t = 0.0f;
                t = t / DAT_1438c7b40;
                if (!(t < 1.0f))
                    t = 1.0f;
                float fade = 1.0f - t;
                toLight.Unitize();
                if (camDir.Dot(toLight) > 0.0f && fade > 0.0f) {
                    col.g = 1.0f - col.g;
                    if (DAT_146541f88 == light->LensFlareLastFrame + 1) {
                        ++light->LensFlareFrameCount;
                        usedIndex[light->LensFlareIndex] = true;
                        DAT_146722c20[light->LensFlareIndex] = col;
                    } else {
                        light->LensFlareFrameCount = 1;
                        needsfreeindexcolor[needsFreeIndexCount] = col;
                        pneedsfreeindex[needsFreeIndexCount] = light;
                        ++needsFreeIndexCount;
                    }
                    light->LensFlareLastFrame = DAT_146541f88;
                    if (++DAT_146722bd8 > 16)
                        break;
                }
            }
        }
    }

    unsigned freeIndex = 0;
    for (unsigned i = 0; i < needsFreeIndexCount; ++i) {
        unsigned slot;
        do {
            slot = freeIndex++;
        } while (usedIndex[slot] && freeIndex < 16);
        if (freeIndex < 16) {
            BSLight* light = pneedsfreeindex[i];
            if (light) {
                light->LensFlareIndex = freeIndex - 1;
                DAT_146722c20[freeIndex - 1] = needsfreeindexcolor[i];
            } else {
                DAT_146722be4 = freeIndex - 1;
                DAT_146722c20[freeIndex - 1] = needsfreeindexcolor[i];
            }
        } else {
            BSLight* light = pneedsfreeindex[i];
            if (light) {
                light->LensFlareFrameCount = 1;
                light->LensFlareLastFrame = DAT_146541f88 - 10;
            } else {
                DAT_146722bdc = 1;
                DAT_146722be0 = DAT_146541f88 - 10;
            }
        }
    }
}
}   // namespace f4m_142818b80
