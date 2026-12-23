// src/f4staging/f4blk_140d10000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x140d1b0e0
namespace f4m_140d1b0e0 {
// Under the object's spin lock (+0x18), raises (up to 2) or lowers (down to 0) the level at +0x24. Real names
// unknown.

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();   // BSSpinLock::Lock

// BSSpinLock::Unlock, inlined.  src: modding community
inline void Unlock140d1b0e0(BSSpinLock& lock)
{
    uint32_t count = lock.lockCount;
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

struct LeveledObject140d1b0e0
{
    void AdjustLevel(bool increase);

    char unk00[0x18];
    BSSpinLock lock;   // 18
    char unk20[0x24 - 0x20];
    int32_t level;     // 24
};

void LeveledObject140d1b0e0::AdjustLevel(bool increase)
{
    FUN_1400244d0(&lock, 0);
    if (increase) {
        if (level < 2)
            ++level;
    } else {
        if (level > 0)
            --level;
    }
    Unlock140d1b0e0(lock);
}
}   // namespace f4m_140d1b0e0

// @f4 0x140d1b160
namespace f4m_140d1b160 {
// Acquires the lock.  src: reasoned name
extern "C" void FUN_1400244d0(BSSpinLock* aLock, uint32_t aUnused);

// The locked value.  src: reasoned name
struct LockedValue
{
    char pad0[0x18];
    BSSpinLock m_lock;  // +0x18
    unsigned int m_uiField20;  // +0x20
    int m_iField24;            // +0x24
};

// Releases the lock, taking the owning-thread field with the last count.
// src: reasoned name
static __forceinline void Unlock(BSSpinLock* lock)
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Reads the value under the lock.  src: reasoned name
int FUN_140d1b160(LockedValue* self)
{
    FUN_1400244d0(&self->m_lock, 0);
    int value = self->m_iField24;
    Unlock(&self->m_lock);
    return value;
}
}   // namespace f4m_140d1b160

// @f4 0x140d1b1c0
namespace f4m_140d1b1c0 {
struct Obj {
    virtual void vf0(); virtual void vf8(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70(); virtual void vf78();
    virtual void vf80(); virtual void vf88(); virtual void vf90(); virtual void vf98();
    virtual void vfa0(); virtual void vfa8(); virtual void vfb0(); virtual void vfb8();
    virtual void vfc0(); virtual void vfc8(); virtual void vfd0(); virtual void vfd8();
    virtual void vfe0(); virtual void vfe8(); virtual void vff0(); virtual void vff8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1a0(); virtual void vf1a8(); virtual void vf1b0(); virtual void vf1b8();
    virtual void vf1c0(); virtual void vf1c8();
    virtual const char* vf1d0();
};

struct Entry {
    const char* s1;
    const char* s2;
    const char* s3;
    const char* s4;
};

struct Tracker {
    Entry* entries;
    unsigned char unk8[0x8];
    unsigned int cap;
    unsigned char unk14[4];
    BSSpinLock lock;
    unsigned int idx;
    int maxLevel;
    unsigned char enabled;
    unsigned char dirty;

    void Add(Obj* a, Obj* b, Obj* c, Obj* d, int level);
};

extern const char* DAT_14378a7a8;
extern const char* FUN_141b41fe0(void* p);

void Tracker::Add(Obj* a, Obj* b, Obj* c, Obj* d, int level) {
    lock.Lock();
    if (enabled && maxLevel >= level) {
        const char* s1 = a ? a->vf1d0() : DAT_14378a7a8;
        const char* s2 = b ? FUN_141b41fe0((char*)b + 0x60) : DAT_14378a7a8;
        const char* s3 = c ? c->vf1d0() : DAT_14378a7a8;
        const char* s4 = d ? d->vf1d0() : DAT_14378a7a8;
        const char* def = DAT_14378a7a8;
        if (!s1) s1 = def;
        if (!s2) s2 = def;
        if (!s3) s3 = def;
        if (!s4) s4 = def;
        entries[idx].s1 = s1;
        entries[idx].s2 = s2;
        entries[idx].s3 = s3;
        entries[idx].s4 = s4;
        ++idx;
        if (idx >= cap) {
            idx = 0;
        }
        dirty = 1;
    }
    lock.Unlock();
}
}   // namespace f4m_140d1b1c0

// @f4 0x140d1b360
namespace f4m_140d1b360 {
namespace BGSImpactManager {

// One tracked impact: a material pair and the impact data names they produced.  src: PDB 1.10.155
struct BGSImpactManagerDebugDatum {
    const char* pMaterial1;
    const char* pMaterial2;
    const char* pImpactDataSet;
    const char* pImpactData;
};

// Receives the tracked data one datum at a time.  src: PDB 1.10.155
class IBGSImpactHarvester {
public:
    virtual void operator()(const BGSImpactManagerDebugDatum* apDatum) = 0;
};

}

// The engine's dynamic array over an allocator holding the block.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

    uint32_t size;
};

// Hands every element of the array to the harvester:
// BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>::ForEach<BGSImpactManager::IBGSImpactHarvester>
// src: PC_PDB_2019 0x140d1c360
void FUN_140d1c360(BSTArray<BGSImpactManager::BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>& arArray,
                   BGSImpactManager::IBGSImpactHarvester& arHarvester);

namespace BGSImpactManager {

class ImpactDebugDataManager {
public:
    // src: PC_PDB_2019 0x140d1b360
    void Harvest(BGSImpactManager::IBGSImpactHarvester& arHarvester);

    BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator> DebugData;  // 0x00
    BSSpinLock DebugDataLock;                                               // 0x18
    uint32_t uiTrackerIndex;                                                // 0x20
    int32_t eCurrentLogLevel;                                               // 0x24
    bool bDebugEnabled;                                                     // 0x28
    bool bDataChanged;                                                      // 0x29
};

// src: PC_PDB_2019 0x140d1b360
void BGSImpactManager::ImpactDebugDataManager::Harvest(BGSImpactManager::IBGSImpactHarvester& arHarvester)
{
    DebugDataLock.Lock();

    if (bDebugEnabled && bDataChanged) {
        // Drop what the tracker slot held and let the harvester rebuild it.
        BGSImpactManagerDebugDatum emptyDatum = { 0, 0, 0, 0 };
        DebugData[uiTrackerIndex] = emptyDatum;
        FUN_140d1c360(DebugData, arHarvester);
        bDataChanged = false;
    }

    DebugDataLock.Unlock();
}

}
}   // namespace f4m_140d1b360

// @f4 0x140d1b400
namespace f4m_140d1b400 {
// addr: 0x140d1b400
// src: PC_PDB_2019 0x140d1b400
// src: reasoned list search through a lazily allocated sentinel list
extern unsigned int DAT_14378a7f8;

struct CollisionSoundItem140d1b400
{
    unsigned int hA;
    unsigned int hB;
    unsigned long long uiTime;

    bool operator==(const CollisionSoundItem140d1b400& o) const
    {
        return (hA == o.hA && hB == o.hB) || (hA == o.hB && hB == o.hA);
    }
};

struct ListNode140d1b400
{
    ListNode140d1b400* pNext;
    ListNode140d1b400* pPrev;
    CollisionSoundItem140d1b400 item;
};

struct ListIter140d1b400
{
    ListNode140d1b400* p;
    ListIter140d1b400() : p(0) {}
    ListIter140d1b400(ListNode140d1b400* n) : p(n) {}
    ~ListIter140d1b400() {}
    bool operator!=(const ListIter140d1b400& o) const { return p != o.p; }
    bool operator==(const ListIter140d1b400& o) const { return p == o.p; }
    ListIter140d1b400& operator++() { p = p->pNext; return *this; }
    CollisionSoundItem140d1b400& operator*() const { return p->item; }
};

struct ItemList140d1b400
{
    ListNode140d1b400* pHead;
};

struct BGSImpactManager140d1b400
{
    char pad[0x20];
    ItemList140d1b400 list;
    bool FUN_140d1b400(const CollisionSoundItem140d1b400& arSearchItem, unsigned long long auiCurrentTime);
};

bool BGSImpactManager140d1b400::FUN_140d1b400(const CollisionSoundItem140d1b400& arSearchItem, unsigned long long auiCurrentTime)
{
    ListIter140d1b400 it(list.pHead ? ListIter140d1b400(list.pHead->pNext).p : 0);
    ListIter140d1b400 res(list.pHead);
    ListIter140d1b400 end(list.pHead);
    for (; it != end && res == end; ++it)
    {
        if (*it == arSearchItem)
            res = it;
    }
    if (res != ListIter140d1b400(list.pHead))
    {
        if (auiCurrentTime - (*res).uiTime <= DAT_14378a7f8)
            return true;
    }
    return false;
}
}   // namespace f4m_140d1b400

// @f4 0x140d1b9b0
namespace f4m_140d1b9b0 {
extern unsigned char DAT_145a73ae0[];
extern uint32_t DAT_145a73b10;

void FUN_141b10470(void*, void*, uint32_t, int);
void* FUN_141b41fe0(void*);

uint32_t FUN_140d1b9b0()
{
    if (DAT_145a73b10 == 0) {
        FUN_141b10470(&DAT_145a73b10, FUN_141b41fe0(DAT_145a73ae0), 1, 0);
    }
    return DAT_145a73b10;
}
}   // namespace f4m_140d1b9b0

// @f4 0x140d1ba00
namespace f4m_140d1ba00 {
extern float DAT_142c4b1a0;

extern "C" bool FUN_140e23070(const void* actorState, uint32_t bits);
extern "C" bool FUN_1424cb880(const void* movementState, float& walkPercent, float& runPercent);

struct ActorStateMovement_140d1ba00 {
    uint8_t pad00[0xc];
    uint32_t uiFlags;
};

struct ActorMovement_140d1ba00 {
    uint8_t pad00[0x128];
    void* vtable;
};

struct MovementStateVtable_140d1ba00 {
    uint8_t pad00[0xf8];
    bool (*IsRunning)(const void* movementState);
};

// src: PC_PDB_2019 0x140d1ba00
unsigned int DetermineMovementMode(const ActorMovement_140d1ba00& arActor)
{
    unsigned int result = 0;
    if (FUN_140e23070((const uint8_t*)&arActor + 0x128, 0x400))
        return result + 4;
    if ((((const ActorStateMovement_140d1ba00*)((const uint8_t*)&arActor + 0x128))->uiFlags & 0x3800) == 0x800)
        return 3;
    MovementStateVtable_140d1ba00* vtable = *(MovementStateVtable_140d1ba00**)&arActor.vtable;
    if (vtable->IsRunning((const uint8_t*)&arActor + 0x128))
        return 2;
    float frunPercent;
    float fwalkPercent;
    if (FUN_1424cb880((const uint8_t*)&arActor + 0x128, fwalkPercent, frunPercent))
        result = frunPercent >= DAT_142c4b1a0;
    return result;
}
}   // namespace f4m_140d1ba00

// @f4 0x140d1bae0
namespace f4m_140d1bae0 {
struct CellState_140d1bae0;
struct WorldSpaceState_140d1bae0;
struct DataHandlerState_140d1bae0;
struct LandState_140d1bae0;
struct LandTextureState_140d1bae0;
struct WaterChainB_140d1bae0;
struct WaterChainC_140d1bae0;

struct LocationState_140d1bae0 {
    float x; 
    float y; 
    float z; 
};

struct WaterChainA_140d1bae0 {
    uint8_t unk00[0x10]; 
    WaterChainB_140d1bae0* unk10; 
};

struct WaterChainB_140d1bae0 {
    uint8_t unk00[0xa0]; 
    WaterChainC_140d1bae0* unkA0; 
};

struct WaterChainC_140d1bae0 {
    uint8_t unk00[0x68]; 
    uint32_t unk68; 
};

struct Object_140d1bae0 {
    uint8_t unk00[0xb8]; 
    CellState_140d1bae0* unkB8; 
    uint8_t unkC0[0x30]; 
    WaterChainA_140d1bae0* unkF0; 
};

struct WorldSpaceSourceState_140d1bae0 {
    uint8_t unk00[0x58]; 
    CellState_140d1bae0* unk58; 
};

struct CharControllerState_140d1bae0 {
    uint8_t unk00[0x41c]; 
    uint32_t unk41c; 
};

struct CoordData_140d1bae0 {
    uint8_t unk00[0x18]; 
    uint8_t unk18; 
    uint8_t unk19[0x23]; 
    uint16_t unk3c; 
    uint64_t unk40; 
    uint64_t unk48; 
};

struct FixedStringState_140d1bae0 {
    uint64_t unk00; 
};

extern WorldSpaceSourceState_140d1bae0* DAT_145aa4288;
extern DataHandlerState_140d1bae0* DAT_1458cf080;
extern uint32_t DAT_145a73b10;
extern FixedStringState_140d1bae0 DAT_145a73ae0;

WorldSpaceState_140d1bae0* FUN_1400f7a80(WorldSpaceSourceState_140d1bae0* source);
CellState_140d1bae0* FUN_140113420(DataHandlerState_140d1bae0* handler, float x, float y, WorldSpaceState_140d1bae0* world, bool useCached);
float FUN_140d86f30(Object_140d1bae0* actor, LocationState_140d1bae0* location, CellState_140d1bae0* cell, void* handle);
const char* FUN_141b41fe0(FixedStringState_140d1bae0* string);
uint32_t FUN_141b10470(uint32_t& crc, const char* __restrict text, uint32_t mode, uint32_t initial);
CharControllerState_140d1bae0* FUN_140d73a00(Object_140d1bae0* actor);
LandState_140d1bae0* FUN_1403b1530(CellState_140d1bae0* cell);
bool FUN_1403a2390(LandState_140d1bae0* land, CoordData_140d1bae0* data, LocationState_140d1bae0* location, uint32_t flags);
LandTextureState_140d1bae0* FUN_14039d7b0(LandState_140d1bae0* land, uint8_t surface, uint16_t texture);
uint32_t FUN_1403ab690(LandTextureState_140d1bae0* texture);
bool FUN_1403b4b60(CellState_140d1bae0* cell, LocationState_140d1bae0* location, float& height);

static inline uint32_t GetWaterMaterial_140d1bae0(Object_140d1bae0* actor)
{
    WaterChainA_140d1bae0* chainA = actor->unkF0;
    if (chainA)
    {
        WaterChainB_140d1bae0* chainB = chainA->unk10;
        if (chainB)
        {
            WaterChainC_140d1bae0* chainC = chainB->unkA0;
            if (chainC)
                return chainC->unk68;
        }
    }
    if (DAT_145a73b10 == 0)
    {
        const char* name = FUN_141b41fe0(&DAT_145a73ae0);
        FUN_141b10470(DAT_145a73b10, name, 1u, 0u);
    }
    return DAT_145a73b10;
}

void FUN_140d1bae0(Object_140d1bae0* actor, uint32_t* material, LocationState_140d1bae0* location)
{
    WorldSpaceSourceState_140d1bae0* source = DAT_145aa4288;
    CellState_140d1bae0* cell = source->unk58;
    bool haveCell = cell != 0;

    if (!haveCell)
    {
        DataHandlerState_140d1bae0* handler = DAT_1458cf080;
        WorldSpaceState_140d1bae0* world = FUN_1400f7a80(source);
        cell = FUN_140113420(handler, location->x, location->y, world, haveCell);
    }

    *material = 0;
    if (!cell)
        return;

    float depth = FUN_140d86f30(actor, location, actor->unkB8, 0);
    uint32_t value;
    if (depth > 0.0f)
    {
        value = GetWaterMaterial_140d1bae0(actor);
    }
    else
    {
        CharControllerState_140d1bae0* controller = FUN_140d73a00(actor);
        if (!controller)
            goto afterMaterial140d1bae0;
        value = controller->unk41c;
    }
    *material = value;

afterMaterial140d1bae0:
    if (*material != 0)
        return;
    if (haveCell)
        return;

    LandState_140d1bae0* land = FUN_1403b1530(cell);
    if (!land)
        return;

    CoordData_140d1bae0 coord;
    FUN_1403a2390(land, &coord, location, 1u);
    LandTextureState_140d1bae0* texture = FUN_14039d7b0(land, coord.unk18, coord.unk3c);
    if (texture)
        *material = FUN_1403ab690(texture);

    float height = 0.0f;
    if (FUN_1403b4b60(cell, location, height))
        location->z = height;
}
}   // namespace f4m_140d1bae0

// @f4 0x140d1bc80
namespace f4m_140d1bc80 {
// `anonymous namespace'::PlayCollisionSound
// src: PC_PDB_2019 0x140d1bc80
struct Owner_1404acde0;
void* ScatterTableFindValue_1404acde0(Owner_1404acde0* apOwner, unsigned __int64 auiKey); // BGSImpactDataSet::GetImpactData (bound name)

class BGSImpactData
{
public:
    char pad[0x80];
    void* pSound1; // +0x80
};

class BGSImpactDataSet
{
public:
    BGSImpactData* GetImpactData(const void* apMaterial) const
    {
        return (BGSImpactData*)ScatterTableFindValue_1404acde0((Owner_1404acde0*)this, (unsigned __int64)apMaterial);
    }
};

class BGSMaterialType
{
public:
    char pad[0x58];
    BGSImpactDataSet* pHavokImpactDataSet; // +0x58
};

struct BGSCollisionSoundEvent
{
    void* pRef;
    NiPoint3 kPos;     // +0x08
    float fVelocity;   // +0x14
};

class BGSImpactManager
{
public:
    struct SoundHandlePool;
    struct ImpactSoundData
    {
        BGSImpactData* pImpactData;
        const NiPoint3* pLocation;
        void* pObject;
        void* pSound1;
        void* pSound2;
        bool bPlaySound1;
        bool bPlaySound2;
        bool bFlag;
        SoundHandlePool* pPool;
    };
    struct ImpactSoundDebugData
    {
        void* pData;
    };
    bool PlayImpactDataSounds(ImpactSoundData& arData, const ImpactSoundDebugData& arDebug);
};

extern BGSImpactManager* DAT_1459da120; // BGSImpactManager::pinstanceS
extern BGSImpactManager::SoundHandlePool DAT_145a73ac8; // CollisionPool
extern float DAT_14378a810; // 200.0f

namespace {
bool FUN_140d1bc80(const BGSMaterialType& arMType1, BGSMaterialType& arMType2, const BGSCollisionSoundEvent& arEvt)
{
    BGSImpactDataSet* pSet = arMType1.pHavokImpactDataSet;
    if (pSet)
    {
        BGSImpactData* pData = pSet->GetImpactData(&arMType2);
        if (pData)
        {
            bool bLoud = pData->pSound1 && !(DAT_14378a810 > arEvt.fVelocity);
            BGSImpactManager::ImpactSoundData soundData;
            soundData.pImpactData = pData;
            soundData.pLocation = &arEvt.kPos;
            soundData.pObject = 0;
            soundData.pSound1 = 0;
            soundData.pSound2 = 0;
            soundData.bPlaySound1 = !bLoud;
            soundData.bPlaySound2 = bLoud;
            soundData.bFlag = true;
            soundData.pPool = &DAT_145a73ac8;
            BGSImpactManager::ImpactSoundDebugData debugData;
            return DAT_1459da120->PlayImpactDataSounds(soundData, debugData);
        }
    }
    return false;
}
}

bool (*keep_140d1bc80)(const BGSMaterialType&, BGSMaterialType&, const BGSCollisionSoundEvent&) = &FUN_140d1bc80;
}   // namespace f4m_140d1bc80

// @f4 0x140d1bdc0
namespace f4m_140d1bdc0 {
extern void* DAT_145aa4388;

float FUN_14040f5b0(void* source, void* target);

bool FUN_140d1bdc0(void* object, float distance)
{
    return FUN_14040f5b0(DAT_145aa4388, object) <= distance * distance;
}
}   // namespace f4m_140d1bdc0

// @f4 0x140d1be10
namespace f4m_140d1be10 {
extern "C" void FUN_140d1c0d0(void* self, void* out);

struct FUN_140d1be10_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
};

extern "C" bool FUN_140d1be10(void** self, void* param_rdx, FUN_140d1be10_Struct* param_r8)
{
    FUN_140d1be10_Struct* ptr = reinterpret_cast<FUN_140d1be10_Struct*>(param_r8->unk18);
    if (ptr != nullptr) {
        FUN_140d1be10_Struct* inner = reinterpret_cast<FUN_140d1be10_Struct*>(ptr->unk208);
        if (inner != nullptr) {
            void* arg = inner;
            FUN_140d1c0d0(*self, &arg);
        }
    }
    return true;
}
}   // namespace f4m_140d1be10

// @f4 0x140d1be60
namespace f4m_140d1be60 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d1be60(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d1be60

// @f4 0x140d1bee0
namespace f4m_140d1bee0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d1bee0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d1bee0

// @f4 0x140d1bf70
namespace f4m_140d1bf70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d1bf70(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d1bf70

// @f4 0x140d1bfc0
namespace f4m_140d1bfc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d1bfc0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d1bfc0
