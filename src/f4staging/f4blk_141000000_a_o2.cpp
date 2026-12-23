// src/f4staging/f4blk_141000000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x14100a060
namespace f4m_14100a060 {
// addr: 0x14100a060
// src: PC_PDB_2019 0x14100a060
// src: public symbol name, PC_PDB_2019 0x14100a060

class NiPoint3_14100a060 {
public:
    float x, y, z;
    NiPoint3_14100a060() {}
    NiPoint3_14100a060(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3_14100a060 operator-(const NiPoint3_14100a060& o) const { return NiPoint3_14100a060(x - o.x, y - o.y, z - o.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};
template <class T> struct BSTArrayLike_14100a060 { T* data; uint32_t capacity; uint32_t pad; uint32_t size; uint32_t pad2; };
class CombatCoverSearchData_14100a060 {
public:
    bool CheckSecondaryThreatDistance(const NiPoint3_14100a060& arLocation, float afDistance) const;
    uint64_t unk00[11];
    BSTArrayLike_14100a060<NiPoint3_14100a060> SecondaryThreatLocations;   // 58
    uint64_t unk70;
};
bool CombatCoverSearchData_14100a060::CheckSecondaryThreatDistance(const NiPoint3_14100a060& arLocation, float afDistance) const {
    bool bResult = true;
    for (uint32_t i = 0; i < SecondaryThreatLocations.size; ++i) {
        if (!((arLocation - SecondaryThreatLocations.data[i]).SqrLength() >= afDistance * afDistance)) {
            bResult = false;
            break;
        }
    }
    return bResult;
}
}   // namespace f4m_14100a060

// @f4 0x14100a310
namespace f4m_14100a310 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool FUN_140023740(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    FUN_140023740(handle, actor.m_pointer);
    return actor;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};

class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;

// src: symbol map (CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    static void Save(SaveBuffer* apSaveGameBuffer, T* apObject);
};

// src: PC_PDB_2019 (CombatAimController)
class CombatAimController : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// src: symbol map (NiPointer<T>)
template <class T>
struct NiPointer
{
    T* m_pObject;
};

// src: PC_PDB_2019 (CombatRange)
class CombatRange
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fMin;
    float fMax;
};

// src: symbol map (CombatFlagsT<int>)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T iFlags;
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 (CombatCoverSearchData)
class CombatCoverSearchData
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveGameBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefHandle();
    }

    ActorHandle hActor;                             // 00
    CombatFlagsT<int> Flags;                        // 04
    CombatRange OptimalRange;                       // 08
    CombatRange MaximumRange;                       // 10
    float fActorRadius;                             // 18
    float fActorHighAttackOffset;                   // 1c
    float fActorLowAttackOffset;                    // 20
    float fActorSpeed;                              // 24
    uint8_t ucActorMinCoverHeight;                  // 28
    uint8_t ucActorVeryLowCoverHeight;              // 29
    uint8_t ucActorLowCoverHeight;                  // 2a
    uint8_t ucActorLowNarrowCoverHeight;            // 2b
    uint8_t ucActorMidCoverHeight;                  // 2c
    uint8_t ucActorHighCoverHeight;                 // 2d
    uint8_t ucActorStandCoverHeight;                // 2e
    uint8_t ucActorCrouchCoverHeight;               // 2f
    NiPoint3 ActorLocation;                         // 30
    NiPoint3 ThreatLocation;                        // 3c
    NiPoint3 ThreatAimLocation;                     // 48
    BSTArray<NiPoint3> SecondaryThreatArray;        // 58
    NiPointer<CombatAimController> spAimController; // 70
};

// src: PC_PDB_2019 0x14100a310
void CombatCoverSearchData::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    SaveActor(apSaveGameBuffer, hActor);
    Flags.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fActorRadius);
    apSaveGameBuffer->Write(fActorSpeed);
    apSaveGameBuffer->Write(fActorHighAttackOffset);
    apSaveGameBuffer->Write(fActorLowAttackOffset);
    apSaveGameBuffer->Write(ucActorMinCoverHeight);
    apSaveGameBuffer->Write(ucActorVeryLowCoverHeight);
    apSaveGameBuffer->Write(ucActorStandCoverHeight);
    apSaveGameBuffer->Write(ucActorCrouchCoverHeight);
    apSaveGameBuffer->Write(ucActorLowCoverHeight);
    apSaveGameBuffer->Write(ucActorLowNarrowCoverHeight);
    apSaveGameBuffer->Write(ucActorMidCoverHeight);
    apSaveGameBuffer->Write(ucActorHighCoverHeight);
    OptimalRange.SaveGame(apSaveGameBuffer);
    MaximumRange.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(ActorLocation);
    apSaveGameBuffer->Write(ThreatLocation);
    apSaveGameBuffer->Write(ThreatAimLocation);
    const BSTArray<NiPoint3>* threats = &SecondaryThreatArray;
    const uint32_t count = threats ? SecondaryThreatArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        apSaveGameBuffer->Write((*threats)[i]);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController.m_pObject);
}
}   // namespace f4m_14100a310

// @f4 0x14100a6d0
namespace f4m_14100a6d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
    uint8_t pad5[0x3];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x3];
    unsigned char m1c; // +0x1c
    uint8_t pad1d[0x3];
    unsigned char m20; // +0x20
    uint8_t pad21[0x3];
    unsigned char m24; // +0x24
    uint8_t pad25[0x3];
    unsigned char m28; // +0x28
    unsigned char m29; // +0x29
    unsigned char m2a; // +0x2a
    unsigned char m2b; // +0x2b
    unsigned char m2c; // +0x2c
    unsigned char m2d; // +0x2d
    unsigned char m2e; // +0x2e
    unsigned char m2f; // +0x2f
    unsigned char m30; // +0x30
    uint8_t pad31[0xb];
    unsigned char m3c; // +0x3c
    uint8_t pad3d[0xb];
    unsigned char m48; // +0x48
    uint8_t pad49[0xf];
    void* m58; // +0x58
    uint8_t pad60[0x10];
    Object3* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual Object2* vf1();
    int m8; // +0x8
};


void* FUN_14001de60(void*, void*);
void* FUN_1402709b0(void*, int);
void* FUN_1408aaae0(void*, void*);
void* FUN_1408ab020(void*, void*);
int FUN_140d06dc0(void*);
void* FUN_140d06e20(void*, void*, int, int);
Object2* FUN_14108b190(void*);

Object2* FUN_14100a6d0(Object* apArg1, void* apArg2)
{
    FUN_14001de60(apArg2, apArg1);
    FUN_1408ab020(&apArg1->m4, apArg2);
    FUN_140d06e20(apArg2, &apArg1->m18, 4, 4);
    FUN_140d06e20(apArg2, &apArg1->m24, 4, 4);
    FUN_140d06e20(apArg2, &apArg1->m1c, 4, 4);
    FUN_140d06e20(apArg2, &apArg1->m20, 4, 4);
    FUN_140d06e20(apArg2, &apArg1->m28, 1, 1);
    FUN_140d06e20(apArg2, &apArg1->m29, 1, 1);
    FUN_140d06e20(apArg2, &apArg1->m2e, 1, 1);
    FUN_140d06e20(apArg2, &apArg1->m2f, 1, 1);
    FUN_140d06e20(apArg2, &apArg1->m2a, 1, 1);
    FUN_140d06e20(apArg2, &apArg1->m2b, 1, 1);
    FUN_140d06e20(apArg2, &apArg1->m2c, 1, 1);
    FUN_140d06e20(apArg2, &apArg1->m2d, 1, 1);
    FUN_1408aaae0(&apArg1->m8, apArg2);
    FUN_1408aaae0(&apArg1->m10, apArg2);
    FUN_140d06e20(apArg2, &apArg1->m30, 4 + 8, 4);
    FUN_140d06e20(apArg2, &apArg1->m3c, 4 + 8, 4);
    FUN_140d06e20(apArg2, &apArg1->m48, 4 + 8, 4);
    int result20 = FUN_140d06dc0(apArg2);
    FUN_1402709b0(&apArg1->m58, result20);
    unsigned __int64 value25 = result20;
    if (result20 != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)result20;
        do
        {
            FUN_140d06e20(apArg2, (uint8_t*)apArg1->m58 + cur, 4 + 8, 4);
            cur = cur + 0xc;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
        value25 = cur2;
    }
    Object2* result23 = (Object2*)FUN_14108b190(apArg2);
    if ((void*)apArg1->m70 != (void*)result23)
    {
        Object3* value28 = apArg1->m70;
        if (result23 != 0)
        {
            void* value27 = apArg1->m70;
            _InterlockedIncrement((long*)&result23->m8);
            value28 = (Object3*)value27;
        }
        apArg1->m70 = (Object3*)result23;
        if (value28 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value28->m8);
            if (count0 == 0)
            {
                return value28->vf1();
            }
        }
    }
    return result23;
}
}   // namespace f4m_14100a6d0

// @f4 0x14100a900
namespace f4m_14100a900 {
// src: PC_PDB_2019 0x14100a900

extern long DAT_145c08e70;              // live-object counter of the reference-counted base
extern const uint8_t DAT_1436d13e4;     // empty scatter table, 32-bit keys
extern const uint8_t DAT_1436cfe80;     // empty scatter table, 64-bit keys

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// Reference-counted base of every engine object: vtable, then the count.
class NiRefObject
{
public:
    NiRefObject() throw()
    {
        refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
    }

    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile uint32_t refCount;
};

class CombatObject : public NiRefObject
{
};

// BSTArray<T, BSTArrayHeapAllocator>: allocator, then the element count.
template <class T>
class CoverArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;

    CoverArray() throw()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(&base);
    }
};

// BSTSet<T, BSTScatterTableDefaultHashPolicy>: a scatter table that starts out empty.
#pragma pack(push, 4)
class CoverSet
{
public:
    CoverSet(const void* emptyTable) throw()
        : unk0c(0), unk14(0), empty(emptyTable), unk28(0)
    {
    }

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint64_t unk0c;
    uint32_t unk14;
    const void* empty;
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
};
#pragma pack(pop)

// BSSpinLock, spelled out: the owning thread and the (volatile) lock count.
struct CoverLock
{
    CoverLock() throw()
    {
        owningThread = 0;
        lockCount = 0;
    }

    uint32_t owningThread;
    volatile uint32_t lockCount;
};

struct CombatCoverEdge
{
    uint32_t unk00;
};

struct CombatCoverEdgeSegment
{
    uint32_t unk00;
};

struct CombatCoverEdgeLocation
{
    uint32_t unk00;
};

// The search's working data: three pointers, the edge list it walks, and a zeroed key.
class CombatCoverSearchData
{
public:
    CombatCoverSearchData() throw()
        : first(0), next(0), last(0), edges(), unk70(0)
    {
    }

    void* first;                 // 0x00
    void* next;                  // 0x08
    void* last;                  // 0x10
    uint8_t unk18[0x40];         // 0x18
    CoverArray<CombatCoverEdge> edges;   // 0x58
    uint64_t unk70;              // 0x70
};

enum COVER_RESULT
{
    kCoverResult_None = 0
};

class CombatCoverSearch : public CombatObject
{
public:
    CombatCoverSearch();

    CombatCoverSearchData SearchData;                 // 0x10
    CoverArray<CombatCoverEdge> CoverEdgeArray;        // 0x88
    CoverArray<CombatCoverEdgeSegment> CoverEdgeSegmentArray;   // 0xa0
    CoverArray<CombatCoverEdgeLocation> CoverEdgeLocationArray; // 0xb8
    CoverSet CoverKeySet;                              // 0xd0
    CoverSet CoverLocationKeySet;                      // 0x100
    void* pCoverSearchResult;                          // 0x130
    const void* pRequest;                              // 0x138
    void* spSearchArea;                                // 0x140
    COVER_RESULT eResult;                              // 0x148
    float CoverLocation[3];                            // 0x14c
    float CurrentLocation[3];                          // 0x158
    float fCurrentDistance;                            // 0x164
    float fCurrentCoverOffset;                         // 0x168
    CoverLock ResultLock;                              // 0x16c
};

CombatCoverSearch::CombatCoverSearch()
    : SearchData()
    , CoverEdgeArray()
    , CoverEdgeSegmentArray()
    , CoverEdgeLocationArray()
    , CoverKeySet(&DAT_1436d13e4)
    , CoverLocationKeySet(&DAT_1436cfe80)
    , spSearchArea(0)
    , ResultLock()
{
}
}   // namespace f4m_14100a900

// @f4 0x14100ac40
namespace f4m_14100ac40 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x60];
    void* m68; // +0x68
    uint8_t pad70[0x8];
    int m78; // +0x78
    uint8_t pad7c[0x4];
    Object3* m80; // +0x80
    void* m88; // +0x88
    uint8_t pad90[0x8];
    int m98; // +0x98
    uint8_t pad9c[0x4];
    void* ma0; // +0xa0
    uint8_t pada8[0x8];
    int mb0; // +0xb0
    uint8_t padb4[0x4];
    void* mb8; // +0xb8
    uint8_t padc0[0x8];
    int mc8; // +0xc8
    uint8_t padcc[0xc];
    unsigned char md8; // +0xd8
    uint8_t padd9[0x2f];
    unsigned char m108; // +0x108
    uint8_t pad109[0x37];
    Object2* m140; // +0x140
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142d5a3f8[];
void* FUN_1400767c0(void*);
void* FUN_1400ab2d0(void*);
void FUN_14108a530(void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);

void FUN_14100ac40(Object* apArg1)
{
    apArg1->m0 = DAT_142d5a3f8;
    if (apArg1->m140 != 0)
    {
        Object2* value = apArg1->m140;
        long count0 = _InterlockedDecrement((long*)&apArg1->m140->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    FUN_1400767c0(&apArg1->m108);
    FUN_1400ab2d0(&apArg1->md8);
    if (apArg1->mb8 != 0)
    {
        FUN_141b111f0(&apArg1->mb8);
        apArg1->mc8 = 0;
    }
    FUN_141b10fc0(&apArg1->mc8);
    FUN_141b11250(&apArg1->mb8);
    if (apArg1->ma0 != 0)
    {
        FUN_141b111f0(&apArg1->ma0);
        apArg1->mb0 = 0;
    }
    FUN_141b10fc0(&apArg1->mb0);
    FUN_141b11250(&apArg1->ma0);
    if (apArg1->m88 != 0)
    {
        FUN_141b111f0(&apArg1->m88);
        apArg1->m98 = 0;
    }
    FUN_141b10fc0(&apArg1->m98);
    FUN_141b11250(&apArg1->m88);
    if (apArg1->m80 != 0)
    {
        Object3* value14 = apArg1->m80;
        if (_InterlockedDecrement((long*)&apArg1->m80->m8) == 0)
        {
            value14->vf1();
        }
    }
    if (apArg1->m68 != 0)
    {
        FUN_141b111f0(&apArg1->m68);
        apArg1->m78 = 0;
    }
    FUN_141b10fc0(&apArg1->m78);
    FUN_141b11250(&apArg1->m68);
    FUN_14108a530(apArg1);
}
}   // namespace f4m_14100ac40

// @f4 0x14100ad90
namespace f4m_14100ad90 {
class DispatchInterface14100ad90_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_14100ad90(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x130);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    if (value2 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(value1 + 0x18) = 0;
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        return;
    }
    reinterpret_cast<DispatchInterface14100ad90_26*>(value2)->Invoke();
    return;
}
}   // namespace f4m_14100ad90

// @f4 0x14100add0
namespace f4m_14100add0 {
// Does nothing (an empty override or callback).
void FUN_14100add0()
{
}
}   // namespace f4m_14100add0

// @f4 0x14100ade0
namespace f4m_14100ade0 {
class RefCounted_14100ade0 {
public:
    virtual void Unk_00();
    virtual void DeleteThis();

    volatile long refCount;   // +0x08
};

class CombatCoverSearch {
public:
    void FinishedPath();

    uint8_t unk000[0x80];
    RefCounted_14100ade0* held;     // +0x80
    uint8_t unk088[0x130 - 0x88];
    uint64_t unk130;                // +0x130
    uint64_t unk138;                // +0x138
    uint8_t unk140[0x16c - 0x140];
    BSSpinLock lock;                // +0x16c
};

// src: PC_PDB_2019 0x14100ade0
// Clears the current result under the search's lock, then drops the path held at +0x80 and clears +0x138.
void CombatCoverSearch::FinishedPath()
{
    {
        BSAutoLock<BSSpinLock> guard(lock);
        unk130 = 0;
    }
    RefCounted_14100ade0* old = this->held;
    if (old) {
        this->held = 0;
        const long count = _InterlockedDecrement(&old->refCount);
        if (count == 0) {
            old->DeleteThis();
        }
    }
    unk138 = 0;
}
}   // namespace f4m_14100ade0

// @f4 0x14100af60
namespace f4m_14100af60 {
// Does nothing (an empty override or callback).
void FUN_14100af60()
{
}
}   // namespace f4m_14100af60
