// src/f4staging/f4blk_140f50000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140f591c0
namespace f4m_140f591c0 {
// src: PC_PDB_2019 0x140f591c0
// SpectatorPackage::SpectatorPackage (Game/Ai/CustomPackages/SpectatorPackage.cpp)

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arSrc) : x(arSrc.x), y(arSrc.y), z(arSrc.z) {}

    float x;
    float y;
    float z;
};

extern const NiPoint3 DAT_145c08da0;   // NiPoint3::ZERO

class NiAVObject;

// src: PC_PDB_2019 (NiPointer<T>, reduced)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : pObject(apObject) {}

    T* pObject;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve
void FUN_141b10fd0(void* apAllocator);
void FUN_141b10d00(BSTArrayBase* apBase);
bool FUN_141b10d50(BSTArrayBase* apBase, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCount,
                   uint32_t auiItemSize);

// The allocator and count bases with their (out-of-line) constructors.
template <class Allocator>
struct BSTArrayAllocatorPart : Allocator
{
    BSTArrayAllocatorPart() { FUN_141b10fd0(this); }
};

struct BSTArrayBasePart : BSTArrayBase
{
    BSTArrayBasePart() { FUN_141b10d00(this); }

    bool InitialReserve(const IAllocatorFunctor& arAllocator, uint32_t auiCount, uint32_t auiItemSize)
    {
        return FUN_141b10d50(this, arAllocator, auiCount, auiItemSize);
    }
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public BSTArrayAllocatorPart<Allocator>, public BSTArrayBasePart
{
public:
    BSTArray(uint32_t auiReserve)
    {
        size = 0;
        InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserve, sizeof(T));
    }
};

// src: PC_PDB_2019 (SpectatorThreatInfo, reduced to its size)
struct SpectatorThreatInfo
{
    char data[0x40];
};

// src: PC_PDB_2019 (PTYPE)
enum PTYPE
{
    PTYPE_SPECTATOR = 0x18
};

// src: PC_PDB_2019 (TESPackage, reduced)
class TESPackage
{
public:
    virtual ~TESPackage();

    void SetPackType(PTYPE aeType);

protected:
    TESPackage();

public:
    char unk08[0xc0 - 0x08];
    int iPackageType;           // c0
};

// src: PC_PDB_2019 (SpectatorPackage)
class SpectatorPackage : public TESPackage
{
public:
    SpectatorPackage() throw();
    virtual ~SpectatorPackage();

    unsigned __int64 iLastPathRequestTime;                          // c8
    float fTimer;                                                   // d0
    float fConversationTimer;                                       // d4
    float fEventRadius;                                             // d8
    bool bFlagCompleted;                                            // dc
    NiPoint3 EventCenter;                                           // e0
    BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator> ThreatInfoList;   // f0
    NiPointer<NiAVObject> spDebugGeometry;                          // 108
};

SpectatorPackage::SpectatorPackage() throw() :
    EventCenter(DAT_145c08da0),
    ThreatInfoList(32),
    spDebugGeometry(0)
{
    SetPackType(PTYPE_SPECTATOR);
    iLastPathRequestTime = 0;
    fConversationTimer = 0.0f;
    fEventRadius = 0.0f;
    bFlagCompleted = false;
    iPackageType = 14;
}
}   // namespace f4m_140f591c0

// @f4 0x140f592b0
namespace f4m_140f592b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    uint8_t pad8[0xe8];
    unsigned char mf0;
    uint8_t padf1[0xf];
    unsigned char m100;
    uint8_t pad101[0x7];
    Object2* m108;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8;
    uint8_t padc[0x1c];
    Object3* m28;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61(Object2*);
};

extern unsigned char DAT_142d4aef8[];
void FUN_140717890(Object*);
void FUN_140f5b550(void*, unsigned char);
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);

void FUN_140f592b0(Object* apArg1)
{
    Object2* spDebugGeometry = apArg1->m108;
    apArg1->m0 = DAT_142d4aef8;
    if (spDebugGeometry != 0)
    {
        if (spDebugGeometry->m28 != 0)
        {
            spDebugGeometry->m28->vf61(spDebugGeometry);
        }
        if (apArg1->m108 != 0)
        {
            Object2* value = apArg1->m108;
            apArg1->m108 = 0;
            long count0 = _InterlockedDecrement((long*)&value->m8);
            if (count0 == 0)
            {
                value->vf1();
            }
        }
    }
    if (apArg1->m108 != 0)
    {
        Object2* value = apArg1->m108;
        if (_InterlockedDecrement((long*)&value->m8) == 0)
        {
            value->vf1();
        }
    }
    FUN_140f5b550(&apArg1->mf0, 1);
    FUN_141b10fc0(&apArg1->m100);
    FUN_141b11250(&apArg1->mf0);
    FUN_140717890(apArg1);
}
}   // namespace f4m_140f592b0

// @f4 0x140f59360
namespace f4m_140f59360 {
// src: PC_PDB_2019 0x140f59360

class TESForm {
public:
    virtual ~TESForm();
    virtual void Copy(TESForm* apCopy);
};

class TESPackage : public TESForm {
public:
    uint8_t unk08[0xC8 - 0x08];
};

class SpectatorThreatInfo {
public:
    uint8_t data[0x40];
    SpectatorThreatInfo& operator=(const SpectatorThreatInfo& rhs);
};

class BSTArrayHeapAllocator;

template <class T, class Allocator>
class BSTArray {
public:
    bool SetSize(uint32_t auiSize);
    T& operator[](uint32_t auiIndex) { return pData[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return pData[auiIndex]; }
    T* pData;
    uint32_t uiCapacity;
    uint32_t pad0C;
    uint32_t uiSize;
};

class SpectatorPackage : public TESPackage {
public:
    virtual void Copy(TESForm* apCopy);

    uint64_t iLastPathRequestTime; // +0xC8
    float fTimer; // +0xD0
    float fConversationTimer; // +0xD4
    float fEventRadius; // +0xD8
    bool bFlagCompleted; // +0xDC
    NiPoint3 EventCenter; // +0xE0
    uint32_t padEC;
    BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator> ThreatInfoList; // +0xF0
    void* spDebugGeometry; // +0x108
};

// src: PC_PDB_2019 0x140f59360
void SpectatorPackage::Copy(TESForm* apCopy)
{
    TESForm::Copy(apCopy);
    SpectatorPackage* pOther = dynamic_cast<SpectatorPackage*>(apCopy);
    if (pOther) {
        iLastPathRequestTime = pOther->iLastPathRequestTime;
        fTimer = pOther->fTimer;
        fConversationTimer = pOther->fConversationTimer;
        fEventRadius = pOther->fEventRadius;
        EventCenter = pOther->EventCenter;
        bFlagCompleted = pOther->bFlagCompleted;
        int count = pOther->ThreatInfoList.uiSize;
        ThreatInfoList.SetSize(count);
        for (int i = 0; i < count; ++i) {
            ThreatInfoList[i] = (*pOther).ThreatInfoList[i];
        }
    }
}
}   // namespace f4m_140f59360

// @f4 0x140f59470
namespace f4m_140f59470 {
struct FUN_140f59470_Struct
{
    uint8_t unk00[0xdc];
    uint8_t flag;
    uint8_t unkdd[0x23];
    uint32_t unk100;
};

extern "C" bool FUN_140f59470(FUN_140f59470_Struct* self)
{
    if (self->unk100 != 0)
    {
        if (self->flag == 0)
        {
            return false;
        }
    }

    return true;
}
}   // namespace f4m_140f59470

// @f4 0x140f59c70
namespace f4m_140f59c70 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    volatile long refCount;
};

class TESObjectREFR;

class Actor
{
public:
    char pad00[0x1a];
    uint8_t baseType;
    char pad1b[5];
    BSHandleRefObject refObject;
    char pad30[0x2d0];
    class AIProcess* pCurrentProcess;
};

class AIProcess
{
public:
    void SetActionHeadTrackTarget(Actor* apActor, TESObjectREFR* apTarget);
    void ClearActionHeadTrackTarget(Actor* apActor, bool abSkipDelay);
};

struct ActorHandle
{
    uint32_t index;
};

struct NiPointerActor
{
    Actor* object;
};

__declspec(noalias) bool FUN_140023870(const ActorHandle& handle, NiPointerActor& out) throw();

struct SpectatorThreatInfo
{
    uint32_t pad0;
    ActorHandle hActor;
    char pad08[0x18];
};

struct SpectatorThreatArray
{
    SpectatorThreatInfo* data;
    uint32_t capacity;
    uint32_t pad10;
    uint32_t size;
};

class TESPackage
{
public:
    virtual ~TESPackage();
    char pad08[0xc8 - 8];
};

class SpectatorPackage : public TESPackage
{
public:
    void LookAtCombatants(Actor* apActor, bool bflag);

    char pad_c8[0xf0 - 0xc8];
    SpectatorThreatArray ThreatInfoList;
};

// src: PC_PDB_2019 0x140f59c70
void SpectatorPackage::LookAtCombatants(Actor* apActor, bool bflag)
{
    NiPointerActor sptarget;
    Actor* target = 0;
    Actor* valid = 0;
    if (bflag && ThreatInfoList.size > 0)
    {
        ActorHandle handle;
        handle.index = ThreatInfoList.data[0].hActor.index;
        sptarget.object = valid;
        FUN_140023870(handle, sptarget);
        target = sptarget.object;
        valid = target;
        if (valid)
        {
            valid = target->baseType == 0x41 ? target : 0;
            if (valid)
            {
                apActor->pCurrentProcess->SetActionHeadTrackTarget(apActor, (TESObjectREFR*)valid);
                BSHandleRefObject* ref = &target->refObject;
                long oldRef = _InterlockedExchangeAdd(&ref->refCount, -1);
                if (((oldRef - 1) & 0x3ff) == 0)
                    ref->DeleteThis();
                return;
            }
            BSHandleRefObject* ref = &target->refObject;
            long oldRef = _InterlockedExchangeAdd(&ref->refCount, -1);
            if (((oldRef - 1) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
    apActor->pCurrentProcess->ClearActionHeadTrackTarget(apActor, true);
}
}   // namespace f4m_140f59c70

// @f4 0x140f59d60
namespace f4m_140f59d60 {
class TESObjectREFR;

struct PositionedObject
{
    uint8_t unknown000[0xe0];
    float x;
    float y;
    float z;
};

float FUN_14040f5b0(TESObjectREFR* refr, const NiPoint3& point);

extern float DAT_14371aaf0;
extern float DAT_142c4b1b4;

bool FUN_140f59d60(PositionedObject* object, TESObjectREFR* refr)
{
    NiPoint3 point;
    point.x = object->x;
    point.y = object->y;
    point.z = object->z;

    float radius = DAT_14371aaf0;
    float distanceSq = FUN_14040f5b0(refr, point);
    return radius * radius * DAT_142c4b1b4 > distanceSq;
}
}   // namespace f4m_140f59d60

// @f4 0x140f59fe0
namespace f4m_140f59fe0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xf0];
    void* mf0; // +0xf0
    uint8_t padf8[0x8];
    int m100; // +0x100
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    float m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    uint8_t m34;
    uint8_t m34_hi; // +0x34
};

struct Object3
{
    uint8_t pad0[0xd0];
    int md0; // +0xd0
    int md4; // +0xd4
    int md8; // +0xd8
};

extern float DAT_14371b408;
extern int DAT_1438cce04;
void FUN_140f5a890(Object*);
void FUN_140f5b9a0(void*, int);
extern "C" __declspec(dllimport) void* __stdcall GetTickCount64();

void FUN_140f59fe0(Object* apArg1, Object3* apArg2)
{
    int value = apArg1->m100;
    FUN_140f5b9a0(&apArg1->mf0, apArg1->m100 + 1);
    Object2* sub = (Object2*)((uint8_t*)apArg1->mf0 + (((unsigned __int64)(unsigned int)value) << 6));
    sub->m0 = DAT_1438cce04;
    (&sub->m4)[0] = DAT_1438cce04;
    sub->m34 = 0x0; sub->m34_hi = 0x1;
    (&sub->m10)[0] = GetTickCount64();
    sub->m28 = apArg2->md0;
    sub->m2c = apArg2->md4;
    sub->m30 = apArg2->md8;
    sub->m1c = apArg2->md0;
    sub->m20 = apArg2->md4;
    sub->m24 = apArg2->md8;
    (&sub->m8)[0] = 3;
    sub->m18 = DAT_14371b408;
    FUN_140f5a890(apArg1);
}
}   // namespace f4m_140f59fe0
