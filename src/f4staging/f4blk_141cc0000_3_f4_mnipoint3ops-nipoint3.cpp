// src/f4staging/f4blk_141cc0000_3_f4_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <new>

// @f4 0x141cc3f00
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141cc3f00 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// Gamebryo's NiMath helpers (NiMath.h).
inline float NiMin(float a, float b) { return a >= b ? b : a; }
inline float NiMax(float a, float b) { return a > b ? a : b; }

float FUN_141c94520(unsigned short ausHalf);   // BSUtilities::ConvertHalfToFloat (PC_PDB_2019; not bound in the symbol map)

// The renderer's resource interface; only the slot used here is named.
class IRendererResourceManager
{
public:
    virtual ~IRendererResourceManager();
    virtual void UnknownVirtual08() = 0; virtual void UnknownVirtual10() = 0; virtual void UnknownVirtual18() = 0;
    virtual void UnknownVirtual20() = 0; virtual void UnknownVirtual28() = 0; virtual void UnknownVirtual30() = 0;
    virtual void UnknownVirtual38() = 0; virtual void UnknownVirtual40() = 0; virtual void UnknownVirtual48() = 0;
    virtual void UnknownVirtual50() = 0; virtual void UnknownVirtual58() = 0; virtual void UnknownVirtual60() = 0;
    virtual void UnknownVirtual68() = 0; virtual void UnknownVirtual70() = 0; virtual void UnknownVirtual78() = 0;
    virtual void UnknownVirtual80() = 0; virtual void UnknownVirtual88() = 0; virtual void UnknownVirtual90() = 0;
    virtual void UnknownVirtual98() = 0; virtual void UnknownVirtualA0() = 0; virtual void UnknownVirtualA8() = 0;
    virtual void UnknownVirtualB0() = 0; virtual void UnknownVirtualB8() = 0; virtual void UnknownVirtualC0() = 0;
    virtual void UnknownVirtualC8() = 0; virtual void UnknownVirtualD0() = 0; virtual void UnknownVirtualD8() = 0;
    virtual void UnknownVirtualE0() = 0; virtual void UnknownVirtualE8() = 0; virtual void UnknownVirtualF0() = 0;
    virtual void UnknownVirtualF8() = 0; virtual void UnknownVirtual100() = 0; virtual void UnknownVirtual108() = 0;
    virtual void UnknownVirtual110() = 0; virtual void UnknownVirtual118() = 0; virtual void UnknownVirtual120() = 0;
    virtual void UnknownVirtual128() = 0; virtual void UnknownVirtual130() = 0; virtual void UnknownVirtual138() = 0;
    // Creates the buffer of the instance data (reasoned name; 0x148 releases it).
    virtual void* CreateInstanceBuffer(const unsigned int& auiSize, void* apData, unsigned int auiFlags, void* apInitData) = 0;
};

extern IRendererResourceManager* DAT_145c08f08;
extern const float DAT_142c48d68;   // FLT_MAX
extern const float DAT_142c4b1f4;   // -FLT_MAX

// src: PC_PDB_2019 (NiPoint3A: an aligned NiPoint3, 16 bytes)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

class NiObject : public NiRefObject
{
protected:
    NiObject();
};

class BSMultiBoundShape : public NiObject
{
public:
    BSMultiBoundShape();

    unsigned int uiCullResult;   // 0x10 (name is a guess)
};

class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    // @f4-second-body 0x140185860
    BSMultiBoundAABB(const NiPoint3& arCenter, const NiPoint3& arHalfExtents)
    {
        kCenter.x = arCenter.x;
        kCenter.y = arCenter.y;
        kCenter.z = arCenter.z;
        kHalfExtents.x = arHalfExtents.x;
        kHalfExtents.y = arHalfExtents.y;
        kHalfExtents.z = arHalfExtents.z;
    }
    virtual ~BSMultiBoundAABB();

    NiPoint3A kCenter;        // 0x20
    NiPoint3A kHalfExtents;   // 0x30
};

// src: PC_PDB_2019 (BSNonReentrantSpinLock, 4 bytes); the game inlines Lock and Unlock (kept copy of Lock: 0x140004c90)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        unsigned int uiSpins = 0;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0)
        {
            if (uiSpins < 10000)
            {
                ++uiSpins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    volatile long uiLock;   // PDB: unsigned int
};

namespace GroupAttachQueue
{
    // The engine's array template, cut down to the member used here.
    template <class T, class Allocator>
    class BSTArray : public Allocator, public BSTArrayBase
    {
    public:
        // src: PC_PDB_2019 0x141cc4e90 (Add<BSMultiStreamInstanceTriShape*, InstanceGroup*, BSTArray<unsigned int>*>)
        template <class A1, class A2, class A3>
        uint32_t Add(A1 a1, A2 a2, A3 a3)
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
            if (uiIndex != 0xFFFFFFFF)
                new (static_cast<T*>(this->data) + uiIndex) T(a1, a2, a3);
            return uiIndex;
        }
    };
}

class BSMultiStreamInstanceTriShape
{
public:
    // One group of instances and its bound.  src: PC_PDB_2019 (type and constructor)
    struct InstanceGroup
    {
        static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }

        // @f4-second-body 0x141cc5110
        InstanceGroup(const NiPoint3& arCenter, const NiPoint3& arHalfExtents, bool abVisible, unsigned int auiNumTriangles,
            unsigned int auiNumInstances, unsigned short* apfInstanceData, unsigned int auiFloatsPerInstance)
            : kBound(arCenter, arHalfExtents), uiNumTriangles(auiNumTriangles), uiNumInstances(auiNumInstances),
              bVisible(abVisible), bCulled(false)
        {
            unsigned int uiSize = auiNumInstances * auiFloatsPerInstance * 2;
            pInstanceBuffer = DAT_145c08f08->CreateInstanceBuffer(uiSize, apfInstanceData, 0, 0);
        }

        BSMultiBoundAABB kBound;     // 0x00
        void* pInstanceBuffer;       // 0x40
        unsigned int uiNumTriangles; // 0x48
        unsigned int uiNumInstances; // 0x4C
        bool bVisible;               // 0x50 (names of 0x50 and 0x51 are guesses)
        bool bCulled;                // 0x51
    };

    // A group waiting to be attached to its shape.  src: PC_PDB_2019 (type name)
    struct GroupAttachTask
    {
        GroupAttachTask(BSMultiStreamInstanceTriShape* apShape, InstanceGroup* apGroup, BSTArray<unsigned int, BSTArrayHeapAllocator>* apHandles)
            : pShape(apShape), pGroup(apGroup), pHandles(apHandles)
        {
        }

        BSMultiStreamInstanceTriShape* pShape;
        InstanceGroup* pGroup;
        BSTArray<unsigned int, BSTArrayHeapAllocator>* pHandles;
    };

    void AddGroupQueued(unsigned int auiInstanceCount, unsigned short* apfInstanceData, unsigned int auiFloatsPerInstance,
        BSTArray<unsigned int, BSTArrayHeapAllocator>& arHandles, float afBoundRadius);

    void* vtable;                           // 0x000 (fields up to 0x170 belong to the bases)
    unsigned int m_uiRefCount;              // 0x008
    unsigned char ucUnknown0C[0x54];        // 0x00C
    NiPoint3 kLocalTranslate;               // 0x060
    unsigned char ucUnknown6C[0x50];        // 0x06C
    float fWorldBoundRadius;                // 0x0BC
    unsigned char ucUnknownC0[0x48];        // 0x0C0
    uint64_t uiFlags;                       // 0x108
    unsigned char ucUnknown110[0x60];       // 0x110
    BSTArray<InstanceGroup*, BSTArrayHeapAllocator> GroupsA;   // 0x170
    unsigned int uiNumTrianglesPerInstance; // 0x188
    unsigned int uiMaxInstancesPerGroup;    // 0x18C
    float fMaxFar;                          // 0x190
    unsigned short* pfInstanceDataBuffer;   // 0x198
    unsigned int uiCurrentGroupInstanceCount;     // 0x1A0
    unsigned int uiCurrentGroupFloatsPerInstance; // 0x1A4
    unsigned int uiActiveGroupCount;        // 0x1A8
};

extern GroupAttachQueue::BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator> DAT_146098d30;   // the group attach queue
extern BSNonReentrantSpinLock DAT_146098d48;   // its lock

// src: PC_PDB_2019 0x141cc3f00
void BSMultiStreamInstanceTriShape::AddGroupQueued(unsigned int auiInstanceCount, unsigned short* apfInstanceData,
    unsigned int auiFloatsPerInstance, BSTArray<unsigned int, BSTArrayHeapAllocator>& arHandles, float afBoundRadius)
{
    NiPoint3 kMin(DAT_142c48d68, DAT_142c48d68, DAT_142c48d68);
    NiPoint3 kMax(DAT_142c4b1f4, DAT_142c4b1f4, DAT_142c4b1f4);

    unsigned short* pfData = apfInstanceData;
    for (unsigned int i = 0; i < auiInstanceCount; ++i)
    {
        kMin.x = NiMin(kMin.x, FUN_141c94520(*pfData) + kLocalTranslate.x);
        kMax.x = NiMax(kMax.x, FUN_141c94520(*pfData++) + kLocalTranslate.x);
        kMin.y = NiMin(kMin.y, FUN_141c94520(*pfData) + kLocalTranslate.y);
        kMax.y = NiMax(kMax.y, FUN_141c94520(*pfData++) + kLocalTranslate.y);
        kMin.z = NiMin(kMin.z, FUN_141c94520(*pfData));
        kMax.z = NiMax(kMax.z, FUN_141c94520(*pfData++));
        pfData += auiFloatsPerInstance - 3;
    }

    kMin.x -= afBoundRadius;
    kMin.y -= afBoundRadius;
    kMax.x += afBoundRadius;
    kMax.y += afBoundRadius;

    NiPoint3 kCenter = (kMax - kMin) * 0.5f + kMin;
    InstanceGroup* pGroup = new InstanceGroup(kCenter, kMax - kCenter, true, uiNumTrianglesPerInstance * auiInstanceCount,
        auiInstanceCount, apfInstanceData, auiFloatsPerInstance);

    DAT_146098d48.Lock();
    DAT_146098d30.Add(this, pGroup, &arHandles);
    uiFlags |= 0x800;
    fWorldBoundRadius = 1.0f;
    DAT_146098d48.Unlock();
}
}   // namespace f4m_141cc3f00
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
