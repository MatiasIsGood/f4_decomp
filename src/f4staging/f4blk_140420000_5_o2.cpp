// src/f4staging/f4blk_140420000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include "TESObjectREFR.h"

// @f4 0x140425040
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140425040 {
extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* FUN_140425040(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140425040
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140425130
namespace f4m_140425130 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_140425130(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140425130

// @f4 0x1404252e0
namespace f4m_1404252e0 {
extern "C" {
    void FUN_141b10d00(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint32_t unk_field_65;
};

TargetObject* FUN_1404252e0(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    FUN_141b10d00((uint8_t*)self + 0x208);
    return self;
}
}   // namespace f4m_1404252e0

// @f4 0x1404254c0
namespace f4m_1404254c0 {
class TESObjectREFR;
template <int A, int B> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle;
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* FUN_141b3d6c0(unsigned int size);
void* FUN_142936d38(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(FUN_141b3d6c0(hashSize * 8));
        FUN_142936d38(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<K, V> >, K, V>
{
public:
    NiTMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTMap@V?$BSPointerHandle@VTESObjectREFR@@V?$BSUntypedPointerHandle@$0BF@$04@@@@V1@@@6B@)
template <>
NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >>::NiTMap(unsigned int hashSize) : NiTMapBase<DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >> >, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >>(hashSize)
{
}
}   // namespace f4m_1404254c0

// @f4 0x140425520
namespace f4m_140425520 {
extern "C" void *FUN_141b3d6c0(unsigned int bytes);
extern "C" char DAT_142c892f8;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *FUN_140425520(unsigned int buckets_);
};

MapStub *MapStub::FUN_140425520(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &DAT_142c892f8;
    this->size = 0;

    void *table = FUN_141b3d6c0(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace f4m_140425520

// @f4 0x1404255e0
namespace f4m_1404255e0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Decals placed together.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSDecalGroup {
public:
    BGSDecalGroup(bool permanent, bool skinned);

    bool permanent;
    bool skinned;
    BSTArray decals;
    BSTArray geometry;
};

// src: modding community (Buffout 4 PDB)
BGSDecalGroup::BGSDecalGroup(bool permanent, bool skinned) : permanent(permanent), skinned(skinned)
{
}
}   // namespace f4m_1404255e0

// @f4 0x140425630
namespace f4m_140425630 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* __restrict m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    uint32_t m38; // +0x38
    char pad3c[0x4];
    void* m40; // +0x40
    void* m48; // +0x48
    void* __restrict m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    char m70; // +0x70
};

void FUN_141b13830(void*) throw();
void* FUN_140425630(Object* apArg1)
{
    FUN_141b13830(apArg1);
    apArg1->m8 = 0;
    (&apArg1->m18)[0] = 0;
    (&apArg1->m20)[0] = 0;
    (&apArg1->m28)[0] = 0;
    (&apArg1->m30)[0] = 0;
    (&apArg1->m38)[0] = 0;
    (&apArg1->m10)[0] = &apArg1->m8;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m70 = 0;
    return apArg1;
}
}   // namespace f4m_140425630

// @f4 0x1404256f0
namespace f4m_1404256f0 {
extern uint8_t DAT_142c89148[];
void FUN_141b965e0();

uint64_t * FUN_1404256f0(uint64_t *argument1,int64_t argument2)

{
  FUN_141b965e0();
  *argument1 = (uint64_t)DAT_142c89148;
  argument1[3] = argument2;
  if (argument2 != 0) {
        _InterlockedIncrement((long *)((int *)(argument2 + 8)));
  }
  return argument1;
}
}   // namespace f4m_1404256f0

// @f4 0x140425750
namespace f4m_140425750 {
// Initialises the base object.  src: reasoned name
extern "C" void FUN_1402f7bf0(void* aSelf, void* a2);

// The value passed by value.  src: reasoned name
struct IntRef
{
    int m_iValue;
};

// The object being initialised.  src: reasoned name
struct Self
{
    char pad000[0x10];
    int m_i10;             // 0x10
    unsigned char m_uc14;  // 0x14
};

// Initialises the object and marks it ready.
// src: reasoned name
Self* FUN_140425750(Self* self, void* a2, IntRef a3)
{
    FUN_1402f7bf0(self, a2);
    self->m_i10 = a3.m_iValue;
    self->m_uc14 = 1;
    return self;
}
}   // namespace f4m_140425750

// @f4 0x140425930
namespace f4m_140425930 {
void* FUN_141b10d00(BSTArrayBase* base);

struct RefCountedTarget_140425930
{
    char pad00[0x08];
    long refCount;      
};

struct Holder
{
    void* data;         
    void** items;       
    uint32_t count;     
    uint32_t unk14;     
    BSTArrayBase base;  
    RefCountedTarget_140425930* target;  
};

Holder* FUN_140425930(Holder* self, RefCountedTarget_140425930* target)
{
    self->data = 0;
    self->items = 0;
    self->count = 0;
    FUN_141b10d00(&self->base);
    self->target = target;
    if (target != 0)
        _InterlockedIncrement(&target->refCount);
    return self;
}
}   // namespace f4m_140425930

// @f4 0x1404259b0
namespace f4m_1404259b0 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	Member10_Object k10;
};

void FUN_1402f7b50(void*, unsigned int, unsigned int);

Object* FUN_1404259b0(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2, unsigned int auiArg3)
{
	apThis->u0 = auiArg1;
	apThis->u8 = (unsigned int)auiArg2;
	apThis->uc = (unsigned int)auiArg3;
	FUN_1402f7b50(&apThis->k10, 0, 0);
	return apThis;
}
}   // namespace f4m_1404259b0

// @f4 0x140425af0
namespace f4m_140425af0 {
// vftables bound by the shared symbol map (src: RTTI).
extern char DAT_142c893a8;
extern char DAT_142c893d8;

void FUN_1402f7b50(void* object, void* first, void* second);

// src: RTTI (GetBestAmmoFunctor vftable reference in this function).
struct GetBestAmmoFunctor {
    void* vftable;
    void* source;
    void* boundObject;
    void* handle;
    int index;
    float bestScore;

    GetBestAmmoFunctor(void* source);
};

GetBestAmmoFunctor::GetBestAmmoFunctor(void* source) {
    this->source = source;
    this->vftable = &DAT_142c893a8;
    FUN_1402f7b50(&this->boundObject, 0, 0);
    this->index = 0;
    this->vftable = &DAT_142c893d8;
    this->bestScore = -3.4028234663852886e38f;
}
}   // namespace f4m_140425af0

// @f4 0x140425b40
namespace f4m_140425b40 {
// src: PC_PDB_2019 0x140425b40 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class TBO_InstanceData;
class TESForm;

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance();

    uint8_t data[0x10];
};

class InventoryScoringFunctor
{
public:
    InventoryScoringFunctor(void* aunk08) : unk08(aunk08), unk20(0), unk24((uint32_t)0xff7fffff), m10(0, 0) {}
    virtual ~InventoryScoringFunctor();

    void* unk08;   // 08
    BGSObjectInstance m10;   // 10
    uint32_t unk20;   // 20
    uint32_t unk24;   // 24
};

enum BIPED_OBJECT {};

class GetBestArmorFunctor : public InventoryScoringFunctor
{
public:
    GetBestArmorFunctor(TESForm const*, BIPED_OBJECT, bool);

    BIPED_OBJECT eBipedObject;   // 28 BIPED_OBJECT
    bool bUseCannotWear;   // 2C
};

GetBestArmorFunctor::GetBestArmorFunctor(TESForm const* apUser, BIPED_OBJECT aeBipedObject, bool abUseCannotWear)
    : InventoryScoringFunctor((void*)apUser), eBipedObject((BIPED_OBJECT)(uint32_t)aeBipedObject), bUseCannotWear(abUseCannotWear)
{
}
}   // namespace f4m_140425b40

// @f4 0x140425bb0
namespace f4m_140425bb0 {
extern "C" void* DAT_142c893a8;
extern "C" void* DAT_142c89408;
extern "C" void FUN_1402f7b50(void* self, uint64_t a, uint64_t b);

struct FUN_140425bb0_Struct {
    void* vtable;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" FUN_140425bb0_Struct* FUN_140425bb0(FUN_140425bb0_Struct* self, void* arg)
{
    self->unk08 = arg;
    self->vtable = &DAT_142c893a8;
    FUN_1402f7b50(reinterpret_cast<uint8_t*>(self) + 0x10, 0, 0);
    self->unk20 = 0;
    self->vtable = &DAT_142c89408;
    self->unk24 = 0xFF7FFFFF;
    return self;
}
}   // namespace f4m_140425bb0

// @f4 0x140425c00
namespace f4m_140425c00 {
// InventoryScoringFunctor vftable, then GetBestWeaponFunctor vftable.
extern const unsigned char DAT_142c893a8[];
extern const unsigned char DAT_142c893c0[];
// BIPED_OBJECT values indexed by WEAPON_TYPE.
extern const int DAT_1436e5538[];

extern "C" void FUN_1402f7b50(void* pInstance, void* pArg2, void* pArg3);

struct TESForm;

struct BGSObjectInstance {
    char storage[0x10];
};

// GetBestWeaponFunctor  // src: PDB 1.10.155
struct GetBestWeaponFunctor {
    const unsigned char* __vftable;
    const TESForm* pUser;
    BGSObjectInstance BestCandidate;
    unsigned int uiBestCandidateCount;
    float fBestScore;
    int eCombatWeaponType;
    int eWeaponType;
    int eBipedObject;
};

// GetBestWeaponFunctor::GetBestWeaponFunctor  // src: PDB 1.10.155
GetBestWeaponFunctor* FUN_140425c00(GetBestWeaponFunctor* pThis,
                                    const TESForm* apUser,
                                    int aeCWType,
                                    int aeWType,
                                    bool abUseCannotWear)
{
    pThis->pUser = apUser;
    pThis->__vftable = DAT_142c893a8;
    FUN_1402f7b50(&pThis->BestCandidate, nullptr, nullptr);
    pThis->__vftable = DAT_142c893c0;
    pThis->uiBestCandidateCount = 0;
    pThis->fBestScore = -3.402823466e38f;
    pThis->eCombatWeaponType = aeCWType;
    pThis->eWeaponType = aeWType;
    pThis->eBipedObject = -1;
    if (abUseCannotWear) {
        pThis->eBipedObject = (static_cast<unsigned int>(aeWType) <= 0xB)
                                 ? DAT_1436e5538[aeWType]
                                 : 0x20;
    }
    return pThis;
}
}   // namespace f4m_140425c00

// @f4 0x140425cd0
namespace f4m_140425cd0 {
void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator);
void FUN_141b10d00(BSTArrayBase* apBase);

// The engine's dynamic array; the two parts are set up by their own out-of-line constructors.  The count part
// starts at its only member, which is how its address is taken here.
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArray()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(reinterpret_cast<BSTArrayBase*>(&size));
    }
};

class ExtraDataList;
class TESBoundObject;

class TESObjectREFR {
public:
    // Visits the inventory items that belong to an outfit.
    class HandleOutfitItemsFunctor {
    public:
        union SecondData {
            unsigned int uiStackIndex;
            void* pData;
        };
        typedef void (*SetSecondDataFunction)(ExtraDataList& arExtra, unsigned int auiIndex, SecondData& arData);

        HandleOutfitItemsFunctor(unsigned int auiOutfitID, TESObjectREFR& arInventoryOwner);
        virtual ~HandleOutfitItemsFunctor();

        static void SetSecondDataAsStackIndex(ExtraDataList& arExtra, unsigned int auiIndex, SecondData& arData);

        BSTArray<void*> m_Items;
        unsigned int m_uiItemCount;
        unsigned int m_uiOutfitID;
        TESBoundObject* m_pCurrentObject;
        TESObjectREFR* m_pInventoryOwner;
        SetSecondDataFunction m_pfnSetSecondData;
    };
};

// src: PC_PDB_2019 0x140425cd0
TESObjectREFR::HandleOutfitItemsFunctor::HandleOutfitItemsFunctor(unsigned int auiOutfitID, TESObjectREFR& arInventoryOwner)
    : m_uiItemCount(0), m_uiOutfitID(auiOutfitID), m_pCurrentObject(0), m_pInventoryOwner(&arInventoryOwner),
      m_pfnSetSecondData(SetSecondDataAsStackIndex)
{
}
}   // namespace f4m_140425cd0

// @f4 0x140425dd0
namespace f4m_140425dd0 {
struct Object;

struct Member10_Object
{
	char data[0x10];
};

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	Member10_Object k10;
	unsigned int u20;
	unsigned int u24;
};

extern void* DAT_142c893a8[];
void FUN_1402f7b50(void*, unsigned int, unsigned int);

Object* FUN_140425dd0(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = auiArg1;
	apThis->pVtable = DAT_142c893a8;
	FUN_1402f7b50(&apThis->k10, 0, 0);
	apThis->u20 = 0;
	apThis->u24 = 0xff7fffff;
	return apThis;
}
}   // namespace f4m_140425dd0

// @f4 0x140425e50
namespace f4m_140425e50 {
// NonActorMagicCaster's constructor: builds the BSExtraData base, installs both vtables, records the
// reference that owns the caster and clears the following state word.
// src: RTTI (??_7NonActorMagicCaster@@6B@)

class TESObjectREFR;
class BSExtraData;

void FUN_1400c4b50(BSExtraData* caster);   // BSExtraData's constructor

class __declspec(novtable) BSExtraData {
public:
    BSExtraData() { FUN_1400c4b50(this); }
    virtual ~BSExtraData();

    void* next;      // +0x08
    uint16_t unk10;
    uint8_t type;
};

class __declspec(novtable) MagicCaster {
public:
    virtual ~MagicCaster();

    uint8_t unk08[0x48 - 0x8];
};

struct CasterState140425e50 {
    CasterState140425e50() : value(0) {}

    uint32_t value;
};

class NonActorMagicCaster : public BSExtraData, public MagicCaster {
public:
    NonActorMagicCaster(TESObjectREFR* ref);
    virtual ~NonActorMagicCaster();

    TESObjectREFR* ref;   // +0x60
    CasterState140425e50 unk68;   // +0x68
};

NonActorMagicCaster::NonActorMagicCaster(TESObjectREFR* ref) : ref(ref)
{
}
}   // namespace f4m_140425e50

// @f4 0x140425ef0
namespace f4m_140425ef0 {
class NiAVObject
{
public:
    virtual void v0();
    volatile long refCount;     // 0x08
};

template <class T> class NiPointer
{
public:
    NiPointer(T* p) : m_pObject(p) { if (m_pObject) _InterlockedIncrement(&m_pObject->refCount); }
    T* m_pObject;
};

class TESEffectShader;
class BGSArtObject;

extern uint32_t DAT_1438cce04;
void FUN_14000a8a0(uint32_t* out, TESObjectREFR* ref) throw();

class ReferenceEffectController
{
public:
    virtual void v0();
};

class OwnedController : public ReferenceEffectController
{
public:
    OwnedController(TESObjectREFR* apTarget, TESEffectShader* apShader, TESObjectREFR* apFacingTarget, NiAVObject* apAttachRootOverride);
    virtual void v0();
    void FUN_140c7d550(TESObjectREFR* apTarget) throw();
    void FUN_140c7d460() throw();

    TESEffectShader* pShader;           // 0x08
    BGSArtObject* pArt;                 // 0x10
    NiPointer<NiAVObject> spAttachRootOverride;   // 0x18
    uint32_t hTarget;                   // 0x20
    uint32_t hFacingTarget;             // 0x24
};

// src: PC_PDB_2019 0x140425ef0
OwnedController::OwnedController(TESObjectREFR* apTarget, TESEffectShader* apShader, TESObjectREFR* apFacingTarget, NiAVObject* apAttachRootOverride)
    : pShader(apShader), pArt(0), spAttachRootOverride(apAttachRootOverride), hTarget(0), hFacingTarget(0)
{
    if (apFacingTarget && (apFacingTarget->m_uiRefCount & 0x3ff) == 0)
        hFacingTarget = DAT_1438cce04;
    else {
        uint32_t out;
        FUN_14000a8a0(&out, apFacingTarget);
        hFacingTarget = out;
    }
    FUN_140c7d550(apTarget);
    FUN_140c7d460();
}
}   // namespace f4m_140425ef0
