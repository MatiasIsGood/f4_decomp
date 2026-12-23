// src/f4staging/f4blk_140c20000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140c252d0
namespace f4m_140c252d0 {
void FUN_1403badd0(void*, void*);

int FUN_140c252d0(void* apArg1, void* apArg2)
{
    FUN_1403badd0(apArg2, *(void**)apArg1);
    return 1;
}
}   // namespace f4m_140c252d0

// @f4 0x140c25300
namespace f4m_140c25300 {
class TESObjectREFR;
class PipboyObject;
class PipboyArray;
class BGSInstancedQuestObjective;
class PipboyThrottleManager;
struct BSTDefaultScatterTable;
struct BSTScatterTableDefaultHashPolicy;
template <int A, int B> class BSUntypedPointerHandle;
template <class T, class H> class BSPointerHandle;
template <class K, class V, class S> class BSTHashMap;
template <class K, class P> class BSTSet;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace MapMarker
{
    enum MARKER_SCOPE
    {
    };
}

// The per-value change test vtables.
extern "C" char DAT_142d2bac8[];
extern "C" char DAT_142d2bb08[];
extern "C" char DAT_142d2bb48[];

struct FuncImplBase
{
    virtual void Copy() = 0;
    virtual void Move() = 0;
    virtual void DoCall() = 0;
    virtual void TargetType() = 0;
    virtual void DeleteThis(bool bDeallocate) = 0;
};

// The change test callback: a small callable is constructed in place in the storage.
struct ThrottleCompare
{
    union
    {
        void* Pfn[3];
        void* pObj;
    } Space;
    FuncImplBase* pImpl;

    ThrottleCompare() { Reset(); }
    bool Local() const { return (void*)pImpl == (void*)&Space; }
    void Set(FuncImplBase* pPtr) { pImpl = pPtr; }
    void Reset() { Set(0); }
    void Tidy()
    {
        if (pImpl != 0)
        {
            pImpl->DeleteThis(!Local());
            pImpl = 0;
        }
    }
    void Clear()
    {
        Tidy();
        Reset();
    }
    void Assign(void* pVTable)
    {
        Tidy();
        void* pVptr = &Space;
        *(void**)pVptr = pVTable;
        Set((FuncImplBase*)pVptr);
    }
};

template <class T>
struct PipboyThrottleSettings
{
    float fThreshold;
    ThrottleCompare Compare;

    PipboyThrottleSettings() { fThreshold = -1.0f; Compare.Clear(); }
};

class PipboyMapData
{
public:
    class UpdateQuestTargetFunctor
    {
    public:
        UpdateQuestTargetFunctor(
            BSTHashMap<ObjectRefHandle, PipboyObject*, BSTDefaultScatterTable>& arQuestMarkerMap,
            PipboyArray& arQuestMarkers,
            const BGSInstancedQuestObjective& arObjective,
            BSTSet<ObjectRefHandle, BSTScatterTableDefaultHashPolicy>& arActiveMarkerHandles,
            MapMarker::MARKER_SCOPE aeScope,
            float afHeightReference,
            PipboyThrottleManager& arThrottleManager);

        BSTHashMap<ObjectRefHandle, PipboyObject*, BSTDefaultScatterTable>& rQuestMarkerMap;
        PipboyArray& rQuestMarkers;
        BSTSet<ObjectRefHandle, BSTScatterTableDefaultHashPolicy>& rActiveMarkerHandles;
        const BGSInstancedQuestObjective& rObjective;
        MapMarker::MARKER_SCOPE eScope;
        const float fHeightReference;
        PipboyThrottleManager& rThrottleManager;
        PipboyThrottleSettings<float> LocalPositionThrottleSettings;
        PipboyThrottleSettings<float> WorldPositionThrottleSettings;
        PipboyThrottleSettings<unsigned char> HeightThrottleSettings;
        PipboyThrottleSettings<bool> SharedFlagThrottleSettings;
    };
};

// src: PC_PDB_2019 0x140c25300
PipboyMapData::UpdateQuestTargetFunctor::UpdateQuestTargetFunctor(
    BSTHashMap<ObjectRefHandle, PipboyObject*, BSTDefaultScatterTable>& arQuestMarkerMap,
    PipboyArray& arQuestMarkers,
    const BGSInstancedQuestObjective& arObjective,
    BSTSet<ObjectRefHandle, BSTScatterTableDefaultHashPolicy>& arActiveMarkerHandles,
    MapMarker::MARKER_SCOPE aeScope,
    float afHeightReference,
    PipboyThrottleManager& arThrottleManager)
    : rQuestMarkerMap(arQuestMarkerMap),
      rQuestMarkers(arQuestMarkers),
      rActiveMarkerHandles(arActiveMarkerHandles),
      rObjective(arObjective),
      eScope(aeScope),
      fHeightReference(afHeightReference),
      rThrottleManager(arThrottleManager)
{
    LocalPositionThrottleSettings.Compare.Assign(DAT_142d2bac8);
    LocalPositionThrottleSettings.fThreshold = 500.0f;
    WorldPositionThrottleSettings.Compare.Assign(DAT_142d2bb08);
    WorldPositionThrottleSettings.fThreshold = 500.0f;
    HeightThrottleSettings.fThreshold = 500.0f;
    SharedFlagThrottleSettings.Compare.Assign(DAT_142d2bb48);
}
}   // namespace f4m_140c25300

// @f4 0x140c25560
namespace f4m_140c25560 {
// Builds a node under parent and attaches three weighted children to it.

struct Impl;
struct ImplVtbl { void* pad[4]; void (*Destroy)(Impl*, bool heap); };
struct Impl { const ImplVtbl* vtbl; };

struct Weighted {               // a weight plus a small-buffer callable (40 bytes)
    float weight;               // +0x00
    char pad4[4];
    const void* storage[3];     // +0x08: the callable lives here
    Impl* impl;                 // +0x20: points at storage when set
};
struct Frame { Weighted a; Weighted b; };

struct Owner { char pad[136]; __int64 world; };   // +0x88

extern unsigned char g_142d2ba48[];
extern unsigned char g_142d2ba88[];
extern float g_142d2bb8c;
extern unsigned char g_1438cc980[];
extern int g_1438cce00;
extern unsigned char g_145a69698[];
extern unsigned char g_145a696d8[];
extern unsigned char g_145a696e0[];
extern unsigned char g_145a696f0[];
__int64 FUN_140c2c0d0(void*, __int64, float, __int64, Weighted*);
__int64 FUN_140c312d0(void*, __int64);
void FUN_140c31a60(__int64, const void*, __int64);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, int*);

static inline void* Allocate(int size)
{
    if (g_1438cce00 != 2)
        FUN_141b0f450(g_1438cc980, &g_1438cce00);
    return FUN_141b0efd0(g_1438cc980, size, 0, 0);
}

static inline void Destroy(Weighted* w)
{
    Impl* impl = w->impl;
    if (impl)
        impl->vtbl->Destroy(impl, impl != (Impl*)w->storage);
}

__int64 FUN_140c25560(Owner* self, __int64 parent, float value)
{
    Frame f;
    void* mem = Allocate(152);
    __int64 node = mem ? FUN_140c312d0(mem, parent) : 0;
    FUN_140c31a60(parent, g_145a69698, node);

    __int64 world = self->world;
    float v = value;
    f.a.weight = g_142d2bb8c;
    f.a.storage[0] = g_142d2ba48;
    *(unsigned int*)&f.a.storage[1] = *(unsigned int*)&v;
    f.a.impl = (Impl*)f.a.storage;
    __int64 child = (__int64)Allocate(112);
    if (child)
        child = FUN_140c2c0d0((void*)child, world, 0.0f, node, &f.a);
    FUN_140c31a60(node, g_145a696d8, child);

    world = self->world;
    child = (__int64)Allocate(112);
    if (child)
        child = FUN_140c2c0d0((void*)child, world, 0.0f, node, &f.a);
    FUN_140c31a60(node, g_145a696e0, child);

    world = self->world;
    f.b.weight = g_142d2bb8c;
    f.b.storage[0] = g_142d2ba88;
    f.b.impl = (Impl*)f.b.storage;
    child = (__int64)Allocate(112);
    if (child)
        child = FUN_140c2c0d0((void*)child, world, 0.0f, node, &f.b);
    FUN_140c31a60(node, g_145a696f0, child);

    if (f.b.impl) {
        Destroy(&f.b);
        f.b.impl = 0;
    }
    Destroy(&f.a);
    return node;
}
}   // namespace f4m_140c25560

// @f4 0x140c25a50
namespace f4m_140c25a50 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t);
typedef void (*StoredCallback3)(uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t);
typedef void (*StoredCallback5)(uint64_t);
extern uint8_t DAT_142c4bb83[];
extern uint8_t DAT_145a69670[];
extern uint8_t DAT_145a69678[];
extern uint8_t DAT_145a69680[];
extern uint64_t DAT_145aa4388;
uint64_t FUN_140841230();
uint64_t FUN_141b42740(uint64_t, uint64_t);
uint64_t FUN_140c17150(uint64_t, uint64_t);
void FUN_141b42850(uint64_t, uint64_t);
void FUN_141b427e0(uint64_t);
uint64_t FUN_140493690(uint64_t);
uint64_t FUN_140b992a0(uint64_t, uint64_t);

void FUN_140c25a50(int64_t argument1)

{
  int64_t value1;
  uint64_t value2;
  int64_t *value3;
  int64_t *value4;
  uint8_t *value5;
  uint8_t *value6;
  uint8_t auStackX_10 [8];
  
  value1 = FUN_140841230();
  if (value1 != 0) {
    value2 = (*reinterpret_cast<const StoredCallback1*>((*(int64_t *)(value1 + 0x20) + 0x40)))((uint64_t)(value1 + 0x20));
    value3 = (int64_t *)FUN_141b42740((uint64_t)(auStackX_10),(uint64_t)(value2));
    value4 = (int64_t *)FUN_140c17150((uint64_t)(*(uint64_t *)(argument1 + 0xe8)),(uint64_t)(reinterpret_cast<uintptr_t>(DAT_145a69670)));
    if (value4[3] != *value3) {
      FUN_141b42850((uint64_t)(value4 + 3),(uint64_t)(value3));
      (*reinterpret_cast<const StoredCallback2*>((*value4 + 0x28)))((uint64_t)(value4));
    }
    FUN_141b427e0((uint64_t)(value3));
    value5 = (uint8_t *)FUN_140493690((uint64_t)(value1));
    value6 = DAT_142c4bb83;
    if (value5 != (uint8_t *)0x0) {
      value6 = value5;
    }
    value3 = (int64_t *)FUN_141b42740((uint64_t)(auStackX_10),(uint64_t)(value6));
    value4 = (int64_t *)FUN_140b992a0((uint64_t)(*(uint64_t *)(argument1 + 0xe8)),(uint64_t)(reinterpret_cast<uintptr_t>(DAT_145a69680)));
    if (value4[3] != *value3) {
      FUN_141b42850((uint64_t)(value4 + 3),(uint64_t)(value3));
      (*reinterpret_cast<const StoredCallback3*>((*value4 + 0x28)))((uint64_t)(value4));
    }
    FUN_141b427e0((uint64_t)(value3));
  }
  value1 = *(int64_t *)(DAT_145aa4388 + 0xb8);
  if (value1 != 0) {
    value2 = (*reinterpret_cast<const StoredCallback4*>((*(int64_t *)(value1 + 0x20) + 0x40)))((uint64_t)(value1 + 0x20));
    value3 = (int64_t *)FUN_141b42740((uint64_t)(auStackX_10),(uint64_t)(value2));
    value4 = (int64_t *)FUN_140c17150((uint64_t)(*(uint64_t *)(argument1 + 0xe8)),(uint64_t)(reinterpret_cast<uintptr_t>(DAT_145a69678)));
    if (value4[3] != *value3) {
      FUN_141b42850((uint64_t)(value4 + 3),(uint64_t)(value3));
      (*reinterpret_cast<const StoredCallback5*>((*value4 + 0x28)))((uint64_t)(value4));
    }
    FUN_141b427e0((uint64_t)(value3));
  }
  return;
}
}   // namespace f4m_140c25a50
