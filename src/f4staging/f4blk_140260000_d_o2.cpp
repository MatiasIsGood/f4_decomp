// src/f4staging/f4blk_140260000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14026d0e0
namespace f4m_14026d0e0 {
// BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c67f28[];
extern const void* DAT_142c496c8[];

namespace NVFlex {

// The block of a pinned array.  src: PC_PDB_2019 NVFlex::PinnedArrayAllocator
class PinnedArrayAllocator {
public:
    void* pBuffer;
    uint32_t uiAllocSize;
};

}

// A BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator>, its vtable set by hand.
struct Unknown14026d0e0Functor {
    const void* const* vtable;
    NVFlex::PinnedArrayAllocator* allocator;
};

// How a force field pushes.  src: PC_PDB_2019 FlexForceExtMode
enum FlexForceExtMode {
    eFlexExtModeForce = 0,
    eFlexExtModeImpulse = 1,
    eFlexExtModeVelocityChange = 2
};

// A force field as the solver takes it.  src: PC_PDB_2019 FlexExtForceField
struct FlexExtForceField {
    float mPosition[3];
    float mRadius;
    float mStrengthMin;
    float mStrengthMax;
    float mBias[3];
    FlexForceExtMode mMode;
    bool mLinearFalloff;
};

// The engine's dynamic array of trivial items.  src: PC_PDB_2019 (BSTArray layout)
template <class T, class Allocator>
class Unknown14026d0e0Array {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(allocator.pBuffer)[index]; }

    void Clear()
    {
        if (allocator.pBuffer) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.pBuffer, index, index + 1, base.size - index - 1, sizeof(T));
            --base.size;
        }
    }

    void Add(const T& item)
    {
        Unknown14026d0e0Functor functor;
        functor.vtable = DAT_142c67f28;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiAllocSize, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(allocator.pBuffer) + index) T(item);
        }
    }

    Allocator allocator;
    BSTArrayBase base;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
class Unknown14026d0e0HeapArray {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(allocator.data)[index]; }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(T));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace NVFlex {

// src: PC_PDB_2019 NVFlex::Simulation
class Simulation {
public:
    // A push from an explosion that fades over its lifetime.  src: PC_PDB_2019 NVFlex::Simulation::Explosion
    struct Explosion {
        float age;
        float lifetime;
        NiPoint3 position;
        float radius;
        float strengthMin;
        float strengthMax;
        float bias;
    };

private:
    void updateForceFields(float dt);

public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    Unknown14026d0e0HeapArray<Explosion> explosions;
    Unknown14026d0e0Array<FlexExtForceField, PinnedArrayAllocator> forceFields;
};

// Turns the live explosions into force fields and ages them, dropping those past their lifetime.
// src: PC_PDB_2019 0x14026d0e0
void Simulation::updateForceFields(float dt)
{
    forceFields.Clear();
    for (uint32_t i = 0; i < explosions.base.size;) {
        const Explosion& explosion = explosions[i];
        FlexExtForceField field;
        field.mPosition[0] = explosion.position.x;
        field.mPosition[1] = explosion.position.y;
        field.mPosition[2] = explosion.position.z;
        field.mRadius = explosion.radius;
        field.mBias[0] = 0.0f;
        field.mBias[1] = 0.0f;
        field.mBias[2] = explosion.bias;
        field.mStrengthMin = explosion.strengthMin;
        field.mStrengthMax = explosion.strengthMax;
        field.mLinearFalloff = true;
        field.mMode = eFlexExtModeImpulse;
        forceFields.Add(field);
        explosions[i].age += dt;
        if (!(explosions[i].lifetime >= explosions[i].age)) {
            explosions.RemoveAt(i);
        } else {
            ++i;
        }
    }
}

}
}   // namespace f4m_14026d0e0

// @f4 0x14026df40
namespace f4m_14026df40 {
struct Simulation;
struct GlobalData;
struct GlobalData
{
    uint8_t pad0[0x700];
    float m700;
    float m704;
    float m708;
};

struct Simulation
{
    void* m0;
    void* m8;
    uint8_t pad10[0x184];
    float m194;
    uint8_t pad198[0x48];
    void* m1e0;
    uint8_t pad1e8[0x10];
    void* m1f8;
    uint8_t pad200[0x10];
    void* m210;
    uint8_t pad218[0x8];
    int m220;
    uint8_t pad224[0x4];
    void* m228;
    uint8_t pad230[0x28];
    void* m258;
    uint8_t pad260[0x10];
    void* m270;
    uint8_t pad278[0x90];
    void* m308;
    uint8_t pad310[0x8];
    int m318;
    uint8_t pad31c[0x14];
    int m330;
    uint8_t pad334[0xc];
    void* m340;
    void* m348;
    void* m350;
    void* m358;
    int m360;
    uint8_t pad364[0x21c];
    unsigned char m580;
    uint8_t pad581[0x1b7];
    NiPoint3* simLower;
    NiPoint3* simUpper;
};

extern void* DAT_145aa4388;
extern float DAT_1458e1224;
void FUN_1402570b0(void*);
void FUN_140259cd0(void*, const char*);
void FUN_14025a620(void*);
extern "C" {
void flexSetParticles(void*, void*, int, int);
void flexSetVelocities(void*, void*, int, int);
void flexSetPhases(void*, void*, int, int);
void flexSetActive(void*, void*, int, int);
void flexSetRigids(void*, void*, void*, void*, void*, void*, void*, void*, int, int);
void flexExtSetForceFields(void*, void*, int, int);
void flexUpdateSolver(void*, float, int, int);
void flexGetParticles(void*, void*, int, int);
void flexGetVelocities(void*, void*, int, int);
void flexGetBounds(void*, void*, void*, int);
void flexGetRigidTransforms(void*, void*, void*, int);
void flexSetFence();
void flexWaitFence();
}

void FUN_14026df40(Simulation* apThis, float dt)
{
    unsigned char t[24];
    unsigned char t2[24];
    FUN_140259cd0(t, "tick");
    flexSetParticles(apThis->m0, apThis->m340, apThis->m360, 2);
    flexSetVelocities(apThis->m0, apThis->m350, apThis->m360, 2);
    flexSetPhases(apThis->m0, apThis->m348, apThis->m360, 2);
    flexSetActive(apThis->m0, apThis->m358, apThis->m360, 2);
    if (apThis->m220) {
        flexSetRigids(apThis->m0, apThis->m1e0, apThis->m1f8, apThis->m228, nullptr, apThis->m210, apThis->m258, apThis->m270, apThis->m220, 2);
    } else {
        flexSetRigids(apThis->m0, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0, 2);
    }
    if (apThis->m318) {
        flexExtSetForceFields(apThis->m8, apThis->m308, apThis->m318, 2);
    } else {
        flexExtSetForceFields(apThis->m8, nullptr, 0, 2);
    }
    flexUpdateSolver(apThis->m0, dt, 2, 0);
    flexGetParticles(apThis->m0, apThis->m340, apThis->m360, 2);
    flexGetVelocities(apThis->m0, apThis->m350, apThis->m360, 2);
    flexGetBounds(apThis->m0, apThis->simLower, apThis->simUpper, 2);
    if (apThis->m330) {
        flexGetRigidTransforms(apThis->m0, apThis->m258, apThis->m270, 2);
    }
    FUN_140259cd0(t2, "waitTime");
    flexSetFence();
    flexWaitFence();
    FUN_1402570b0(&apThis->m580);
    FUN_14025a620(t2);
    if (apThis->m360 == 0) {
        GlobalData* g = (GlobalData*)DAT_145aa4388;
        NiPoint3* u = apThis->simUpper;
        u->x = g->m700;
        u->y = g->m704;
        u->z = g->m708;
        NiPoint3* l = apThis->simLower;
        l->x = u->x;
        l->y = u->y;
        l->z = u->z;
    }
    NiPoint3* l = apThis->simLower;
    float margin = DAT_1458e1224 * apThis->m194;
    l->x -= margin;
    l->y -= margin;
    l->z -= margin;
    NiPoint3* u = apThis->simUpper;
    u->x = margin + u->x;
    u->y = margin + u->y;
    u->z = margin + u->z;
    FUN_14025a620(t);
}
}   // namespace f4m_14026df40
