// src/f4staging/f4blk_140600000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <type_traits>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140602910
namespace f4m_140602910 {
enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

namespace BGSCharacterMorph
{
    struct BoneBaseScales;
    struct BONE_MODIFIER_MIN_MAX;
}

template <class TKey, class TValue>
struct BSTDefaultScatterTable
{
    unsigned int uiPad;       // 0x00
    unsigned int uiSize;      // 0x04
    unsigned int uiFree;      // 0x08
    unsigned int uiLastFree;  // 0x0c
    void* pSentinel;          // 0x10
    void* pAlloc;             // 0x18
    void* pTable;             // 0x20

    unsigned int size() const { return uiSize - uiFree; }
    bool empty() const { return size() == 0; }
};

template <class TKey, class TValue, template <class, class> class TTable>
class BSTHashMap
{
public:
    unsigned char pad00[0x8];
    TTable<TKey, TValue> Table;  // 0x08

    unsigned int size() const { return Table.size(); }
    bool empty() const { return Table.empty(); }
};

class TESRace : public TESForm
{
public:
    struct BodyMorphData
    {
        BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales*, BSTDefaultScatterTable> BoneBaseScales;         // 0x00
        BSTHashMap<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX*, BSTDefaultScatterTable> BoneModifiers;   // 0x30
    };

    unsigned char pad20[0x688];
    BodyMorphData* pBodyMorphData[2];  // 0x6a8
    unsigned char pad6b8[0x20];        // 0x6b8 (size 0x6d8 = 1752)

    // Q14: conditional slot pointer keeps the female-slot null check and subsequent dereference as two loads.
    BodyMorphData* const* GetBodyMorphDataSlot(SEX aeSex) const
    {
        return (aeSex == SEX_MALE || aeSex == SEX_FEMALE) ? &pBodyMorphData[aeSex] : 0;
    }

    BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales*, BSTDefaultScatterTable>*
    GetBoneBaseScales(SEX aeSex) const;
};

// src: PC_PDB_2019 0x140602910
BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales*, BSTDefaultScatterTable>*
TESRace::GetBoneBaseScales(SEX aeSex) const
{
    BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales*, BSTDefaultScatterTable>* pRet = 0;

    if (aeSex == SEX_FEMALE)
    {
        if (!*GetBodyMorphDataSlot(aeSex) || (*GetBodyMorphDataSlot(aeSex))->BoneBaseScales.empty())
        {
            aeSex = SEX_MALE;
        }
    }

    if (pBodyMorphData[aeSex])
    {
        pRet = &pBodyMorphData[aeSex]->BoneBaseScales;
    }

    return pRet;
}
}   // namespace f4m_140602910

// @f4 0x140602950
namespace f4m_140602950 {
// One 12-byte slot.  src: reasoned name
struct Slot {
    char unknown000[0xc];
};

// src: reasoned name
struct Object {
    char unknown000[0x188];
    Slot slots[2];

    Slot* FUN_140602950(int index);
};

Slot* FUN_1405bad50(Object* object, int index);

// One of the two built-in slots, or the general lookup for other indexes.
Slot* Object::FUN_140602950(int index)
{
    if ((uint32_t)index <= 1)
        return &slots[index];
    return FUN_1405bad50(this, index);
}
}   // namespace f4m_140602950

// @f4 0x140602970
namespace f4m_140602970 {
extern "C" {
    extern void* DAT_1459da300;
}

struct FUN_140602970_Struct {
    uint8_t unk000[0x378];
    void* unk378;
};

extern "C" void* FUN_140602970(FUN_140602970_Struct* self)
{
    void* p = self->unk378;
    void* fallback = DAT_1459da300;

    if (p != nullptr)
    {
        fallback = p;
    }

    return fallback;
}
}   // namespace f4m_140602970

// @f4 0x140602990
namespace f4m_140602990 {
// An object with a pointer-sized member at offset 0x378.
struct Object140602990 {
    uint8_t unk000[0x378];
    void* unk378;

    void FUN_140602990(void* value);
};

// Stores the given pointer in the member at 0x378.
void Object140602990::FUN_140602990(void* value)
{
    unk378 = value;
}
}   // namespace f4m_140602990

// @f4 0x1406029a0
namespace f4m_1406029a0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1406029a0(Obj* self) { return (Obj*)((char*)self + 0x380); }
}   // namespace f4m_1406029a0

// @f4 0x1406029b0
namespace f4m_1406029b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x380];
    unsigned char m8; // +0x8
};

void FUN_140055050(void*);

void FUN_1406029b0(Object* apArg1)
{
    FUN_140055050(&apArg1->m8);
}
}   // namespace f4m_1406029b0

// @f4 0x1406029d0
namespace f4m_1406029d0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arRhs);
    const char* pData;
};

namespace Movement {
struct MaxSpeeds { float fSpeeds[28]; };
struct TypeData
{
    BSFixedString sTypeName;
    MaxSpeeds kSpeeds;
    float fRotateWhileMoving;
    float fFloatHeight;
};
}

class BGSMovementType
{
public:
    char pad0[0x20];
    BSFixedString sTypeName;
    char pad28[0x98 - 0x28];
    float fRotateWhileMoving;
    float fFloatHeight;
};

class TESRace
{
public:
    bool GetMovementTypeDataForMovementType(const BGSMovementType* apMoveType, Movement::TypeData& arRetTypeData) const;
    bool GetMaxSpeedsForMovementType(const BGSMovementType* apMoveType, Movement::MaxSpeeds& arRetSpeeds) const;
};

// src: PC_PDB_2019 0x1406029d0
bool TESRace::GetMovementTypeDataForMovementType(const BGSMovementType* apMoveType, Movement::TypeData& arRetTypeData) const
{
    bool bResult = apMoveType != 0;
    if (bResult)
    {
        arRetTypeData.sTypeName = apMoveType->sTypeName;
        arRetTypeData.fRotateWhileMoving = apMoveType->fRotateWhileMoving;
        arRetTypeData.fFloatHeight = apMoveType->fFloatHeight;
        bResult = GetMaxSpeedsForMovementType(apMoveType, arRetTypeData.kSpeeds);
    }
    return bResult;
}
}   // namespace f4m_1406029d0

// @f4 0x140602a40
namespace f4m_140602a40 {
namespace Movement {
struct MaxSpeeds {
    float speed[7][4];

    MaxSpeeds& operator=(const MaxSpeeds& other) {
        for (unsigned direction = 0; direction < 7; ++direction)
            for (unsigned gait = 0; gait < 4; ++gait)
                speed[direction][gait] = other.speed[direction][gait];
        return *this;
    }
};
}

class BGSMovementType {
public:
    uint8_t formFields[0x28];
    Movement::MaxSpeeds defaultMaxSpeeds;
};

class TESRace {
    bool GetMovementTypeSpeedOverrides(const BGSMovementType* type, Movement::MaxSpeeds& speeds) const;
public:
    bool GetMaxSpeedsForMovementType(const BGSMovementType* type, Movement::MaxSpeeds& speeds) const;
};

// src: PC_PDB_2019 0x140602a40
bool TESRace::GetMaxSpeedsForMovementType(const BGSMovementType* type, Movement::MaxSpeeds& speeds) const {
    const bool found = type != nullptr;
    if (found && !GetMovementTypeSpeedOverrides(type, speeds))
        speeds = type->defaultMaxSpeeds;
    return found;
}
}   // namespace f4m_140602a40

// @f4 0x140602ac0
namespace f4m_140602ac0 {
void* FUN_14056cfe0(int32_t index); // creates the entry

// Reasoned: the cached entry i (table at 0x678), created on demand.
struct FUN_140602ac0_Cache
{
    void* FUN_140602ac0(int32_t index);

    uint8_t unk000[0x678];
    void*   entries[1]; // 0x678
};

void* FUN_140602ac0_Cache::FUN_140602ac0(int32_t index)
{
    void* entry = entries[index];
    if (entry)
        return entry;
    return FUN_14056cfe0(index);
}
}   // namespace f4m_140602ac0

// @f4 0x140602ae0
namespace f4m_140602ae0 {
extern "C" void* FUN_1405a1540(uint32_t id);

extern "C" void FUN_140602ae0(void* self, int32_t index, void* value)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    if (value == nullptr) {
        void* result = FUN_1405a1540(static_cast<uint32_t>(index));
        *reinterpret_cast<void**>(base + 0x368 + static_cast<int64_t>(index) * 8) = result;
    } else {
        *reinterpret_cast<void**>(base + 0x368 + static_cast<int64_t>(index) * 8) = value;
    }
}
}   // namespace f4m_140602ae0

// @f4 0x140602bf0
namespace f4m_140602bf0 {
struct Entry
{
    std::aligned_storage<0x74, 4>::type entryState;
    uint32_t identifier;
};

struct EntryArray
{
    Entry** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    bool Get(uint32_t index, Entry*& entry) const
    {
        if (index >= count)
            return false;
        entry = entries[index];
        return true;
    }
};

struct EntryGroup
{
    std::aligned_storage<0x30, 8>::type groupState;
    EntryArray* array;
};

struct GroupCollection
{
    std::aligned_storage<0x698, 8>::type collectionState;
    EntryGroup* groups[1];

    Entry* FUN_140602bf0(int32_t groupIndex, uint32_t identifier) const;
};

Entry* GroupCollection::FUN_140602bf0(int32_t groupIndex, uint32_t identifier) const
{
    Entry* found = 0;
    EntryGroup* group = groups[groupIndex];
    if (group && group->array)
    {
        EntryArray* array = group->array;
        Entry* entry;
        uint32_t index = 0;
        while (!found && array->Get(index, entry))
        {
            if (entry->identifier == identifier)
                found = entry;
            ++index;
        }
    }
    return found;
}
}   // namespace f4m_140602bf0

// @f4 0x140602c50
namespace f4m_140602c50 {
bool IsSelectedValue(int32_t value);

struct Slotted {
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
    uint32_t unk70;
    int32_t slotType;
};

struct SlottedList : BSTArrayHeapAllocator, BSTArrayBase {
};

struct SlotGroup {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    SlottedList* items;
};

struct SlotOwner;
inline SlotGroup* GetGroup(SlotOwner* owner, int32_t slot) {
    return reinterpret_cast<SlotGroup**>(reinterpret_cast<char*>(owner) + 0x698)[slot];
}

void FUN_1406030a0(SlotOwner* owner, int32_t slot);
bool FUN_140602d10(SlotOwner* owner, int32_t slot, Slotted* item);

// Clears slot first when item's type is selected and the slot already holds an item of that type, then equips.
bool FUN_140602c50(SlotOwner* owner, int32_t slot, Slotted* item) {
    if (item) {
    if (IsSelectedValue(item->slotType)) {
        SlotGroup* group = GetGroup(owner, slot);
        Slotted* found = 0;
        int32_t type = item->slotType;
        if (group && group->items) {
            SlottedList* items = group->items;
            for (uint32_t i = 0; !found && i < items->size; ++i) {
                Slotted* candidate = static_cast<Slotted**>(items->data)[i];
                if (candidate->slotType == type) {
                    found = candidate;
                }
            }
            if (found) {
                FUN_1406030a0(owner, slot);
            }
        }
    }
    return FUN_140602d10(owner, slot, item);
    }
    return false;
}
}   // namespace f4m_140602c50

// @f4 0x140602eb0
namespace f4m_140602eb0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline void* Unknown140602eb0Allocate(size_t size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(size, 0, false);
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140602eb0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The array part that can change its allocation size.
struct Unknown140602eb0ArrayBase : BSTArrayBase {
    bool FUN_141b10f40(const Unknown140602eb0Functor& functor, uint32_t allocSize, uint32_t newAllocSize, uint32_t elemSize);
};
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

class Unknown140602eb0Item;

// A BSTArray of pointers on the heap allocator.
struct Unknown140602eb0Array : BSTArrayHeapAllocator, Unknown140602eb0ArrayBase {
    Unknown140602eb0Item** Data() const { return static_cast<Unknown140602eb0Item**>(data); }

    void Reserve(uint32_t count)
    {
        Unknown140602eb0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        FUN_141b10f40(functor, capacity, count, sizeof(Unknown140602eb0Item*));
        functor.vtable = DAT_142c496c8;
    }

    void AddNull()
    {
        Unknown140602eb0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(Unknown140602eb0Item*));
        functor.vtable = DAT_142c496c8;
        Unknown140602eb0Item** slot = Data() + index;
        if (slot) {
            *slot = nullptr;
        }
    }

    void Add(Unknown140602eb0Item* item)
    {
        Unknown140602eb0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(Unknown140602eb0Item*));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown140602eb0Item** slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

};

// The 0x68-byte record that holds the array.
struct Unknown140602eb0Record {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Unknown140602eb0Array* items;
};

Unknown140602eb0Record* FUN_14060c450(void* block);

// The owner of one record per slot.
struct Unknown140602eb0 {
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
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    Unknown140602eb0Record* records[1]; // indexed by slot
};

// Stores item at index in the item array of the record for slot, creating the record and the array when missing and
// growing the array when it is too short.
void FUN_140602eb0(Unknown140602eb0* owner, int32_t slot, uint32_t index, Unknown140602eb0Item* item)
{
    if (item) {
        Unknown140602eb0Record*& entry = owner->records[slot];
        Unknown140602eb0Record* record = entry;
        if (!record) {
            void* block = Unknown140602eb0Allocate(0x68);
            if (block) {
                record = FUN_14060c450(block);
            } else {
                record = nullptr;
            }
            entry = record;
        }
        if (!record->items) {
            Unknown140602eb0Array* array = static_cast<Unknown140602eb0Array*>(Unknown140602eb0Allocate(sizeof(Unknown140602eb0Array)));
            if (array) {
                FUN_141b10fd0(array);
                FUN_141b10d00(static_cast<BSTArrayBase*>(array));
            } else {
                array = nullptr;
            }
            record->items = array;
        }
        Unknown140602eb0Array* array = record->items;
        uint32_t size = array->size;
        if (size <= index) {
            record->items->Reserve(index + 1);
            for (uint32_t i = size + 1; i < index - 1; ++i) {
                record->items->AddNull();
            }
            record->items->Add(item);
        } else {
            array->Data()[index] = item;
        }
    }
}
}   // namespace f4m_140602eb0
