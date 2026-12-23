// src/f4staging/f4blk_140b80000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140b88100
namespace f4m_140b88100 {
extern void* DAT_145aa4388;
void FUN_140ea7250(void*);

void FUN_140b88100()
{
    FUN_140ea7250(DAT_145aa4388);
}
}   // namespace f4m_140b88100

// @f4 0x140b884e0
namespace f4m_140b884e0 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_140b884e0: notify the optional object, then report success.
int FUN_140b884e0(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140b884e0

// @f4 0x140b88510
namespace f4m_140b88510 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140b88510(char* arg0)
{
    if (arg0 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*)>(arg0))[6](arg0);
    }
    return 1;
}
}   // namespace f4m_140b88510

// @f4 0x140b88540
namespace f4m_140b88540 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140b88540 {
public:
    BSTEventSource_140b88540() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_145a67f98;
extern BSTEventSource_140b88540 DAT_145a67f40;
void FUN_142bce760();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140b88540* GetEventSource_140b88540()
{
    if (!(DAT_145a67f98 & 1)) {
        DAT_145a67f98 |= 1;
        DAT_145a67f40.BSTEventSource_140b88540::BSTEventSource_140b88540();
        FUN_142936bcc(FUN_142bce760);
    }
    return &DAT_145a67f40;
}
}   // namespace f4m_140b88540

// @f4 0x140b885e0
namespace f4m_140b885e0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140b885e0 {
public:
    BSTEventSource_140b885e0() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_145a67ff8;
extern BSTEventSource_140b885e0 DAT_145a67fa0;
void FUN_142bce940();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140b885e0* GetEventSource_140b885e0()
{
    if (!(DAT_145a67ff8 & 1)) {
        DAT_145a67ff8 |= 1;
        DAT_145a67fa0.BSTEventSource_140b885e0::BSTEventSource_140b885e0();
        FUN_142936bcc(FUN_142bce940);
    }
    return &DAT_145a67fa0;
}
}   // namespace f4m_140b885e0

// @f4 0x140b88680
namespace f4m_140b88680 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140b88680 {
public:
    BSTEventSource_140b88680() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_145a68058;
extern BSTEventSource_140b88680 DAT_145a68000;
void FUN_142bce850();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140b88680* GetEventSource_140b88680()
{
    if (!(DAT_145a68058 & 1)) {
        DAT_145a68058 |= 1;
        DAT_145a68000.BSTEventSource_140b88680::BSTEventSource_140b88680();
        FUN_142936bcc(FUN_142bce850);
    }
    return &DAT_145a68000;
}
}   // namespace f4m_140b88680

// @f4 0x140b88aa0
namespace f4m_140b88aa0 {
class TESForm {
public:
    virtual ~TESForm();

private:
    unsigned char formData[0x18];
};

class TESWorldSpace : public TESForm {
public:
    void AdjustMapMarkerCoord(NiPoint3& position, bool toWorld);
    bool HasOwnMapData() const { return (worldFlags & 0x40) != 0; }

private:
    unsigned char worldData[0x68];
    unsigned char worldFlags;
};

class TESObjectREFR : public TESForm {
public:
    bool GetInterior() const;
    TESWorldSpace* GetWorldspace();
    const NiPoint3& GetPosition() const { return position; }

private:
    unsigned char referenceData[0xb0];
    NiPoint3 position;
};

class PlayerCharacter : public TESObjectREFR {};
extern PlayerCharacter* DAT_145aa4388;
extern SettingT<INISettingCollection> fLocalMapLoadedAreaRadius;
extern SettingT<INISettingCollection> fLocalMapLoadedAreaRadius_Interior;
extern SettingT<INISettingCollection> fLocalCompanionMapRatio;
extern SettingT<INISettingCollection> fLocalCompanionMapLoadedAreaRadius;
extern SettingT<INISettingCollection> fLocalCompanionMapLoadedAreaRadius_Interior;

namespace nsPipboy_LocalMap {
// src: PC_PDB_2019 0x140b88aa0
void GetLoadedAreaExtents(NiPoint3& minimum, NiPoint3& maximum, bool companionMap)
{
    NiPoint3 center = DAT_145aa4388->GetPosition();
    float radius;
    if (DAT_145aa4388->GetInterior()) {
        radius = companionMap ? fLocalCompanionMapRatio.uValue.f * fLocalCompanionMapLoadedAreaRadius_Interior.uValue.f
                              : fLocalMapLoadedAreaRadius_Interior.uValue.f;
    } else {
        radius = companionMap ? fLocalCompanionMapLoadedAreaRadius.uValue.f * fLocalCompanionMapRatio.uValue.f
                              : fLocalMapLoadedAreaRadius.uValue.f;
    }
    if (DAT_145aa4388->GetWorldspace() && !DAT_145aa4388->GetWorldspace()->HasOwnMapData())
        DAT_145aa4388->GetWorldspace()->AdjustMapMarkerCoord(center, false);

    minimum.x = center.x - radius;
    minimum.y = center.y - radius;
    minimum.z = center.z - radius;
    maximum.x = center.x + radius;
    maximum.y = center.y + radius;
    maximum.z = center.z + radius;
}
}
}   // namespace f4m_140b88aa0

// @f4 0x140b88bf0
namespace f4m_140b88bf0 {
void FUN_140b88aa0(void*, void*, int);

void FUN_140b88bf0(void* apArg1, void* apArg2)
{
    FUN_140b88aa0(apArg1, apArg2, 0);
}
}   // namespace f4m_140b88bf0

// @f4 0x140b88c00
namespace f4m_140b88c00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x1a0];
    unsigned char m1a0;
};

struct Object2
{
    float m0;
    float m4;
    float m8;
};

struct Object3
{
    uint8_t pad0[0xd0];
    float md0;
    float md4;
    float md8;
};

struct Object4
{
    uint8_t pad0[0x88];
    unsigned char m88;
    uint8_t pad89[0x2f];
    void* mb8;
};

extern "C" {
    extern int DAT_1438cce00;
    extern unsigned char DAT_1438cc980[];
    extern void* DAT_145aa4388;
    extern float DAT_1437813a8;
    extern float DAT_143781408;
    extern float DAT_143781390;
    extern float DAT_1437813f0;
    extern float DAT_143781378;
}
extern unsigned char DAT_142c49190[];

extern "C" void FUN_141b0f450(void*, void*);
extern "C" void* FUN_141b0efd0(void*, int, int, int);
extern "C" void* FUN_1401dcde0(void*, bool);
extern "C" bool FUN_14040f230(void*);
extern "C" void* FUN_14040f290(void*);
extern "C" void FUN_1404936d0(void*, void*, bool);
extern "C" void FUN_1401dcb30(void*, Object2*);
extern "C" void FUN_1401dcda0(void*, float, float);
extern "C" void FUN_140b88aa0(Object2*, Object2*, int);
extern "C" void FUN_1401dcd60(void*, Object2*, Object2*);
extern "C" float FUN_1403c0960(void*);
extern "C" void FUN_1401dcba0(void*, float);

Object* FUN_140b88c00(bool abIsCompanion)
{
    Object* renderer;
    Object2 playerLoc;
    Object2 minExtent;
    Object2 maxExtent;
    float minFrustum;

    if (2 != DAT_1438cce00)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x2b0, 0, 0);
    if (mem != 0)
    {
        renderer = (Object*)FUN_1401dcde0(mem, abIsCompanion);
    }
    else
    {
        renderer = 0;
    }
    if (FUN_14040f230(DAT_145aa4388))
    {
        if (abIsCompanion)
        {
            minFrustum = DAT_143781408 * DAT_1437813a8;
        }
        else
        {
            minFrustum = DAT_143781390;
        }
    }
    else
    {
        if (abIsCompanion)
        {
            minFrustum = DAT_1437813f0 * DAT_1437813a8;
        }
        else
        {
            minFrustum = DAT_143781378;
        }
    }
    Object3* player = (Object3*)DAT_145aa4388;
    playerLoc.m0 = player->md0;
    playerLoc.m4 = player->md4;
    playerLoc.m8 = player->md8;
    void* worldspace = FUN_14040f290(DAT_145aa4388);
    if (worldspace != 0)
    {
        if ((((Object4*)FUN_14040f290(DAT_145aa4388))->m88 & 0x40) == 0)
        {
            FUN_1404936d0(FUN_14040f290(DAT_145aa4388), &playerLoc, false);
        }
    }
    auto t1 = (uint8_t*)renderer;
    FUN_1401dcb30(t1 + 0x1a0, &playerLoc);
    FUN_1401dcda0((uint8_t*)renderer + 0x1a0, minFrustum, minFrustum * 0.5625f);
    FUN_140b88aa0(&minExtent, &maxExtent, abIsCompanion);
    FUN_1401dcd60((uint8_t*)renderer + 0x1a0, &maxExtent, &minExtent);
    Object4* __restrict playerObj = (Object4*)DAT_145aa4388;
    if (playerObj->mb8 != 0)
    {
        float rot = FUN_1403c0960(playerObj->mb8);
        FUN_1401dcba0((uint8_t*)renderer + 0x1a0, -rot);
    }
    return renderer;
}
}   // namespace f4m_140b88c00

// @f4 0x140b88dc0
namespace f4m_140b88dc0 {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void FUN_1400244d0(BSSpinLock* lock, const char* id);

// nsPipboy_LocalMap::InitRenderer  // src: PDB 1.10.155
extern void* FUN_140b88c00(bool enabled);

// nsPipboy_LocalMap statics  // src: PDB 1.10.155
extern int DAT_1437812f8;
extern void* DAT_145a67eb8;
extern BSSpinLock DAT_145a67ee8;

// nsPipboy_LocalMap::CreateCompanionMapRenderer  // src: PDB 1.10.155
void FUN_140b88dc0()
{
    FUN_1400244d0(&DAT_145a67ee8, nullptr);

    if (DAT_145a67eb8 == nullptr && DAT_1437812f8 == -1)
        DAT_145a67eb8 = FUN_140b88c00(true);

    long lockCount = DAT_145a67ee8.lockCount;
    if (lockCount - 1 == 0) {
        DAT_145a67ee8.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_145a67ee8.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&DAT_145a67ee8.lockCount);
    }
}
}   // namespace f4m_140b88dc0

// @f4 0x140b88eb0
namespace f4m_140b88eb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_145a67ee8;
extern long DAT_145a67eec;
extern void* DAT_145a67eb0;
void FUN_1400244d0(void*, int);
void FUN_1401dcf80(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140b88eb0()
{
    FUN_1400244d0(&DAT_145a67ee8, 0);
    void* obj = DAT_145a67eb0;
    if (obj != nullptr)
    {
        FUN_1401dcf80(obj);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
    }
    long count = DAT_145a67eec;
    DAT_145a67eb0 = nullptr;
    if (count - 1 == 0)
    {
        DAT_145a67ee8 = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145a67eec, 0, count);
    }
    else
    {
        _InterlockedDecrement(&DAT_145a67eec);
    }
}
}   // namespace f4m_140b88eb0

// @f4 0x140b88f50
namespace f4m_140b88f50 {
struct FixedString_140b88f50
{
    void* unk00;                       
};

struct Object_140b88f50
{
    uint8_t unk00[0x10];               
    FixedString_140b88f50 name;        
};

struct Manager_140b88f50
{
    uint8_t unk00;                     
};

struct CallbackTarget_140b88f50
{
    uint8_t unk00;                     
};

extern "C" uint32_t DAT_145a67ee8;
extern "C" uint32_t DAT_145a67eec;
extern "C" void* DAT_145a67eb0;
extern "C" uint32_t DAT_145a68068;
extern "C" FixedString_140b88f50 DAT_145a68060;
extern "C" const char DAT_142c5fd90[];
extern "C" CallbackTarget_140b88f50 DAT_142bcecb0;
extern "C" Manager_140b88f50* DAT_145a67ec0;
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;

extern "C" void FUN_1400244d0(void* lock, uint32_t mode);
extern "C" Object_140b88f50* FUN_1401dd040(void* source, bool flag);
extern "C" void FUN_141b41d40(FixedString_140b88f50* self, const char* text);
extern "C" void FUN_142936bcc(CallbackTarget_140b88f50* target);
extern "C" void FUN_141b41ed0(FixedString_140b88f50* dest, FixedString_140b88f50* src);
extern "C" void FUN_141b0f450(void* allocator, int* lockState);
extern "C" Manager_140b88f50* FUN_142114320(void* storage);
extern "C" void FUN_142114450(Manager_140b88f50* manager, Object_140b88f50* object);

void FUN_140b88f50()
{
    FUN_1400244d0(&DAT_145a67ee8, 0);

    void* source = DAT_145a67eb0;
    if (source != 0) {
        Object_140b88f50* object = FUN_1401dd040(source, true);
        if (object != 0) {
            if ((DAT_145a68068 & 1) == 0) {
                DAT_145a68068 |= 1;
                FUN_141b41d40(&DAT_145a68060, DAT_142c5fd90);
                FUN_142936bcc(&DAT_142bcecb0);
            }
            FUN_141b41ed0(&object->name, &DAT_145a68060);

            Manager_140b88f50* manager = DAT_145a67ec0;
            if (manager == 0) {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                void* storage = DAT_1438cc980.Allocate(0x18, 0, false);
                if (storage != 0)
                    manager = FUN_142114320(storage);
                else
                    manager = 0;
                DAT_145a67ec0 = manager;
            }
            FUN_142114450(manager, object);
        }
    }

    const uint32_t count = DAT_145a67eec;
    const uint32_t remaining = count - 1;
    if (remaining == 0) {
        DAT_145a67ee8 = remaining;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_145a67eec, static_cast<long>(remaining), static_cast<long>(count));
    } else {
        _InterlockedDecrement((long*)&DAT_145a67eec);
    }
}
}   // namespace f4m_140b88f50
