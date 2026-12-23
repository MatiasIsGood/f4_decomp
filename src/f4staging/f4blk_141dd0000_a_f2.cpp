// src/f4staging/f4blk_141dd0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x141ddad80
namespace f4m_141ddad80 {
// Havok cloth instance: copies the simulation settings into its own small settings block
// (allocated on first use), masks the optional flags by what the cloth setup supports and
// derives the per-step damping factor.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;

class BlockAllocator {
public:
    virtual ~BlockAllocator();
    virtual void* BlockAlloc(int size);
    virtual void BlockFree(void* p, int size);
};

struct ThreadMemory {
    uint8_t unk00[0x58];
    BlockAllocator* allocator;  // +0x58
};

struct hkBool {
    char value;
    hkBool(bool b) { value = (char)b; }
    operator bool() const { return value != 0; }
};

struct SimSettings {
    __m128 gravity;           // +0x00
    float damping;            // +0x10
    float stepScale;          // +0x14
    int32_t iterations;       // +0x18
    hkBool collide;           // +0x1c
    hkBool selfCollide;       // +0x1d
    hkBool landscape;         // +0x1e
    uint8_t unk1f;
};

struct ClothSetup {
    uint8_t unk00[0x2c];
    char canCollide;          // +0x2c
    char canSelfCollide;      // +0x2d
    char canLandscape;        // +0x2e
    uint8_t unk2f[0x111];
    char collisionEnabled;    // +0x140
};

struct ClothCollider {
    uint8_t unk00[0x80];
    char enabled;             // +0x80
};

SimSettings* FUN_141ec2b20(void* mem);

struct hclSimClothInstance {
    uint8_t unk00[0x10];
    ClothSetup* setup;        // +0x10
    uint8_t unk18[0xd8];
    ClothCollider* collider;  // +0xf0
    uint8_t unkF8[0x10];
    float timeStep;           // +0x108
    float dampingFactor;      // +0x10c
    uint8_t unk110[0xc8];
    SimSettings* settings;    // +0x1d8
};

void FUN_141ddad80(hclSimClothInstance* self, const SimSettings* src)
{
    if (!self->settings) {
        ThreadMemory* tm = (ThreadMemory*)TlsGetValue(DAT_145b02960);
        void* mem = tm->allocator->BlockAlloc(0x20);
        self->settings = mem ? FUN_141ec2b20(mem) : 0;
    }
    self->settings->gravity = src->gravity;
    self->settings->stepScale = src->stepScale;
    self->settings->damping = src->damping;
    self->settings->iterations = src->iterations;
    self->settings->selfCollide = !self->setup->canSelfCollide ? hkBool(false) : src->selfCollide;
    self->settings->collide = !self->setup->canCollide ? hkBool(false) : src->collide;
    self->settings->landscape = !self->setup->canLandscape ? hkBool(false) : src->landscape;
    if (self->collider)
        self->collider->enabled = (self->setup->collisionEnabled != 0) & (self->settings->collide.value != 0);
    if (self->timeStep != 0.0f) {
        float d = self->settings->damping;
        if (d >= 1.0f)
            self->dampingFactor = 0.0f;
        else if (d == 0.0f)
            self->dampingFactor = 1.0f;
        else
            self->dampingFactor = powf(1.0f - d, self->timeStep);
    }
}
}   // namespace f4m_141ddad80

// @f4 0x141ddaf50
namespace f4m_141ddaf50 {
// Havok cloth instance: drops its own settings block and falls back to the cloth setup's values.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;

class BlockAllocator {
public:
    virtual ~BlockAllocator();
    virtual void* BlockAlloc(int size);
    virtual void BlockFree(void* p, int size);
};

struct ThreadMemory {
    uint8_t unk00[0x58];
    BlockAllocator* allocator;  // +0x58
};

struct hkBool {
    char value;
    hkBool(bool b) { value = (char)b; }
    operator bool() const { return value != 0; }
};

struct SimSettings {
    __m128 gravity;           // +0x00
    float damping;            // +0x10
    float stepScale;          // +0x14
    int32_t iterations;       // +0x18
    hkBool collide;           // +0x1c
    hkBool selfCollide;       // +0x1d
    hkBool landscape;         // +0x1e
    uint8_t unk1f;
};

struct ClothSetup {
    uint8_t unk00[0x20];
    float damping;            // +0x20
    uint8_t unk24[0x8];
    char canCollide;          // +0x2c
    char canSelfCollide;      // +0x2d
    char canLandscape;        // +0x2e
    uint8_t unk2f[0x111];
    char collisionEnabled;    // +0x140
};

struct ClothCollider {
    uint8_t unk00[0x80];
    char enabled;             // +0x80
};

SimSettings* FUN_141ec2b20(void* mem);

struct hclSimClothInstance {
    uint8_t unk00[0x10];
    ClothSetup* setup;        // +0x10
    uint8_t unk18[0xd8];
    ClothCollider* collider;  // +0xf0
    uint8_t unkF8[0x10];
    float timeStep;           // +0x108
    float dampingFactor;      // +0x10c
    uint8_t unk110[0xc8];
    SimSettings* settings;    // +0x1d8
};

void FUN_141ddaf50(hclSimClothInstance* self)
{
    SimSettings* s = self->settings;
    if (s) {
        ThreadMemory* tm = (ThreadMemory*)TlsGetValue(DAT_145b02960);
        tm->allocator->BlockFree(s, 0x20);
        self->settings = 0;
        if (self->collider)
            self->collider->enabled = (self->setup->collisionEnabled != 0) & (self->setup->canCollide != 0);
        if (self->timeStep != 0.0f) {
            float d = self->setup->damping;
            if (d >= 1.0f)
                self->dampingFactor = 0.0f;
            else if (d == 0.0f)
                self->dampingFactor = 1.0f;
            else
                self->dampingFactor = powf(1.0f - d, self->timeStep);
        }
    }
}
}   // namespace f4m_141ddaf50
