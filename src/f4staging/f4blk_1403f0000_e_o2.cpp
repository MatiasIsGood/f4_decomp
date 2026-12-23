// src/f4staging/f4blk_1403f0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <cstdint>
#include "BSSpinLock.h"

// @f4 0x1403fe040
namespace f4m_1403fe040 {
// src: RTTI
class TESForm;
// src: RTTI
class TESObject;

// src: PC_PDB_2019 0x14014eff0
class TESContainer
{
public:
    bool HasObject(TESObject* object) const;  // src: PC_PDB_2019 0x14014eff0
};

TESContainer* FUN_140154b60(TESForm*, unsigned int);

// src: PC_PDB_2019 BGSObjectInstance
class BGSObjectInstance
{
public:
    TESForm* pObject;
    void* spInstanceData;
};

// src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR
{
    char pad_0[0x20];
    TESForm* pObjectReference;
    char pad_28[8];
};

// src: PC_PDB_2019 0x1403fdfc0
class TESObjectREFR
{
public:
    unsigned int GetInventoryItemStack(const BGSObjectInstance& arObject) const;  // src: PC_PDB_2019 0x1403fdfc0
    bool HasInventoryItem(const BGSObjectInstance& arObject) const;

    char pad_0[0xc0];
    OBJ_REFR data;
    char pad_f0[8];
    void* pInventoryList;
};

inline TESContainer* GetContainer_1403fe040(TESForm* form)
{
    TESContainer* container = 0;
    if (form)
        container = FUN_140154b60(form, 'TNCC');
    return container;
}

inline bool BaseContainerHasObject_1403fe040(const TESContainer* container, const BGSObjectInstance& object)
{
    return container && !object.spInstanceData ? container->HasObject(reinterpret_cast<TESObject*>(object.pObject)) : false;
}

// src: PC_PDB_2019 0x1403fe040
bool TESObjectREFR::HasInventoryItem(const BGSObjectInstance& arObject) const
{
    TESContainer* container = GetContainer_1403fe040(data.pObjectReference);

    return pInventoryList ? GetInventoryItemStack(arObject) != 0xffffffff : BaseContainerHasObject_1403fe040(container, arObject);
}
}   // namespace f4m_1403fe040

// @f4 0x1403fe0e0
namespace f4m_1403fe0e0 {
// A 16-byte slot of the table.
struct TableSlot
{
    void* unk00;
    void* unk08;
};

// BSTArray<TableSlot, BSTArrayHeapAllocator>.
struct TableSlotArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TableSlot* items() const { return static_cast<TableSlot*>(data); }
};

// Keyed table: slots array at 0x58.
struct SlotTable
{
    uint8_t unk00[0x58];
    TableSlotArray slots;  // 0x58
};

uint32_t FUN_1401abc40(SlotTable* table, void* key);
uint32_t FUN_1401a61f0(TableSlot* slot, uint32_t value);

// Owner of a slot table at 0xf8.
struct SlotTableOwner
{
    uint8_t unk00[0xf8];
    SlotTable* table;  // 0xf8
};

// Looks up the slot for key and applies value to it; returns 0 when there is no slot.
uint32_t FUN_1403fe0e0(SlotTableOwner* owner, void* key, uint32_t value)
{
    if (owner->table) {
        uint32_t index = FUN_1401abc40(owner->table, key);
        SlotTable* table = owner->table;
        if (index < table->slots.size) {
            TableSlot* slot = &table->slots.items()[index];
            if (slot)
                return FUN_1401a61f0(slot, value);
        }
    }
    return 0;
}
}   // namespace f4m_1403fe0e0

// @f4 0x1403fe140
namespace f4m_1403fe140 {
// A lock that many readers or one writer can hold.  src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    void LockForRead() throw();
    void UnlockRead() throw();

    uint32_t unk00;
    uint32_t unk04;
};

// Holds a read lock for as long as it lives.
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* toLock) throw() : lock(toLock) { lock->LockForRead(); }
    ~BSAutoReadLock() throw()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class TESBoundObject;

// An object in an inventory with its stacks.  src: modding community
class BGSInventoryItem {
public:
    int GetInventoryValue(bool abUseStack) const throw();
    static BGSInventoryItem& GetScratchItem() throw();

    TESBoundObject* object;
    void* stackData;
};

// The running position in the item array.
struct ItemCursor { BGSInventoryItem* item; };

// Accumulates the value of every item it is shown.
struct InventoryValueAccumulator {
    int* value;

    void add(int itemValue) throw() { *value += itemValue; }
};

// Passed to a container visit: a scratch item and the caller's accumulator.
struct ContainerValueFunctor {
    BGSInventoryItem* ritem;
    const InventoryValueAccumulator* arFunctor;
};

// The items of an inventory, laid out as the engine's dynamic array.  src: modding community
struct InventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    BGSInventoryItem* begin() { return empty() ? 0 : static_cast<BGSInventoryItem*>(data); }
    BGSInventoryItem* end() { return empty() ? 0 : static_cast<BGSInventoryItem*>(data) + size; }
};

// An inventory: its items and the lock that guards them.  src: modding community
struct BGSInventoryList {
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
    InventoryItemArray items;  // +0x58
    uint64_t unk70;
    BSReadWriteLock lock;      // +0x78
};

class TESObjectREFR {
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
    TESBoundObject* pObjectReference;  // +0xe0
    uint64_t unkE8;
    uint64_t unkF0;
    BGSInventoryList* pInventoryList;  // +0xf8

public:
    int GetInventoryValue() const;
};

void* FUN_140154b60(const void* form, uint32_t componentId) throw();
void FUN_14041ec10(const void* container, const void* functor) throw();

// Adds up the value of the reference's inventory, or of its plain container.  // src: PC_PDB_2019 0x1403fe140
int TESObjectREFR::GetInventoryValue() const
{
    int ivalue = 0;
    InventoryValueAccumulator accumulator;
    accumulator.value = &ivalue;

    BGSInventoryList* list = pInventoryList;
    if (list != nullptr) {
        BSAutoReadLock locker(&list->lock);
        ItemCursor cursor = { list->items.begin() };
        BGSInventoryItem* last = list->items.end();
        for (; cursor.item != last; ++cursor.item) {
            accumulator.add(cursor.item->GetInventoryValue(true));
        }
    } else {
        TESBoundObject* object = pObjectReference;
        if (object != nullptr) {
            void* container = FUN_140154b60(object, 0x544e4343);
            if (container != nullptr) {
                ContainerValueFunctor functor;
                functor.ritem = &BGSInventoryItem::GetScratchItem();
                functor.arFunctor = &accumulator;
                FUN_14041ec10(container, &functor);
            }
        }
    }
    return ivalue;
}
}   // namespace f4m_1403fe140

// @f4 0x1403fe230
namespace f4m_1403fe230 {
// The event/argument record.  src: reasoned name
struct Arg
{
    uint8_t m_auGap00[0x1a];
    uint8_t m_ucType1a;            // 0x1a
    uint8_t m_auGap1b[0x2e0 - 0x1b];
    void* m_pField2e0;             // 0x2e0
};

struct Owner;

// The owner's vtable, with the value accessor at 0x460.  src: reasoned name
struct OwnerVtbl
{
    void* m_auSlots[0x460 / 8];
    void* (*GetValue)(Owner* self);   // 0x460
};

// The object handling the event.  src: reasoned name
struct Owner
{
    OwnerVtbl* m_pVtbl;    // 0x00
    uint8_t m_auGap08[0xe8];
    void* m_pFieldf0;      // 0xf0
};

// Handles the event with the resolved value.  src: reasoned name
extern "C" void FUN_1404044f0(Owner* self, Arg* arg, void* value);

// src: reasoned name — forwards the event when its type and operands match.
void FUN_1403fe230(Owner* self, Arg* arg)
{
    if (arg->m_ucType1a == 0x2b && arg->m_pField2e0 != NULL && self->m_pFieldf0 != NULL)
    {
        void* value = self->m_pVtbl->GetValue(self);
        FUN_1404044f0(self, arg, value);
    }
}
}   // namespace f4m_1403fe230

// @f4 0x1403fe290
namespace f4m_1403fe290 {
extern "C" void FUN_140404600(void* self, void* a, void* b);

struct Cls_1403fe290_arg2 {
    uint8_t unk00[0x1a];
    uint8_t b1a;
    uint8_t unk1b[0x2e0 - 0x1b];
    void* p2e0;
};

struct Cls_1403fe290 {
    uint8_t unk00[0xf0];
    void* p0f0;
};

extern "C" void FUN_1403fe290(Cls_1403fe290* self, Cls_1403fe290_arg2* arg)
{
    if (arg->b1a == 0x2b && arg->p2e0 != nullptr && self->p0f0 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(self);
        typedef void* (*Fn)(Cls_1403fe290*);
        void* result = reinterpret_cast<Fn>(vtbl[0x460 / 8])(self);
        FUN_140404600(self, arg, result);
    }
}
}   // namespace f4m_1403fe290

// @f4 0x1403fe4f0
namespace f4m_1403fe4f0 {
// A 32-bit index passed by value.
struct Index_1403fe4f0
{
    uint32_t value;
};

// A 16-byte entry.
struct Entry_1403fe4f0
{
    void* object;
    void* unk08;
};

struct Data_1403fe4f0
{
    uint8_t          unk000[0x5d8];
    Entry_1403fe4f0* entries; // 0x5d8
    uint8_t          unk5E0[8];
    uint32_t         count;   // 0x5e8
};

struct Object_1403fe4f0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk2A();
    virtual void unk2B();
    virtual void unk2C();
    virtual void unk2D();
    virtual void unk2E();
    virtual void unk2F();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void unk39();
    virtual void unk3A();
    virtual void unk3B();
    virtual void unk3C();
    virtual void unk3D();
    virtual void unk3E();
    virtual void unk3F();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void unk43();
    virtual void unk44();
    virtual void unk45();
    virtual void unk46();
    virtual void unk47();
    virtual void unk48();
    virtual void unk49();
    virtual void unk4A();
    virtual void unk4B();
    virtual void unk4C();
    virtual void unk4D();
    virtual void unk4E();
    virtual void unk4F();
    virtual void unk50();
    virtual void unk51();
    virtual void unk52();
    virtual void unk53();
    virtual void unk54();
    virtual void unk55();
    virtual void unk56();
    virtual void unk57();
    virtual void unk58();
    virtual void unk59();
    virtual void unk5A();
    virtual void unk5B();
    virtual void unk5C();
    virtual void unk5D();
    virtual void unk5E();
    virtual void unk5F();
    virtual void unk60();
    virtual void unk61();
    virtual void unk62();
    virtual void unk63();
    virtual void unk64();
    virtual void unk65();
    virtual void unk66();
    virtual void unk67();
    virtual void unk68();
    virtual void unk69();
    virtual void unk6A();
    virtual void unk6B();
    virtual void unk6C();
    virtual void unk6D();
    virtual void unk6E();
    virtual void unk6F();
    virtual void unk70();
    virtual void unk71();
    virtual void unk72();
    virtual void unk73();
    virtual void unk74();
    virtual void unk75();
    virtual void unk76();
    virtual void unk77();
    virtual void unk78();
    virtual void unk79();
    virtual void unk7A();
    virtual void unk7B();
    virtual void unk7C();
    virtual void unk7D();
    virtual void unk7E();
    virtual void unk7F();
    virtual void unk80();
    virtual void unk81();
    virtual void unk82();
    virtual void unk83();
    virtual void unk84();
    virtual void unk85();
    virtual void unk86();
    virtual void unk87();
    virtual void unk88();
    virtual void unk89();
    virtual void unk8A();
    virtual void unk8B();
    virtual void unk8C();
    virtual void unk8D();
    virtual void unk8E();
    virtual void unk8F();
    virtual void unk90();
    virtual Data_1403fe4f0* GetData(); // slot 145

    void* FUN_1403fe4f0(Index_1403fe4f0 index);
};

void* Object_1403fe4f0::FUN_1403fe4f0(Index_1403fe4f0 index)
{
    Data_1403fe4f0* data = GetData();
    if (data && index.value < data->count)
    {
        return data->entries[index.value].object;
    }
    return NULL;
}
}   // namespace f4m_1403fe4f0

// @f4 0x1403fe540
namespace f4m_1403fe540 {
class BGSEquipSlot {
public:
    const BGSEquipSlot* GetBaseSlot(uint32_t idx) const;
};

struct EquipSlotEntry {
    const BGSEquipSlot* slot;
    uint64_t pad08;
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
};

struct RaceObj {
    uint8_t pad00[0x5D8];
    BSTArray<EquipSlotEntry> slots;
};

class ActorObj {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0A(); virtual void V0B();
    virtual void V0C(); virtual void V0D(); virtual void V0E(); virtual void V0F();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1A(); virtual void V1B();
    virtual void V1C(); virtual void V1D(); virtual void V1E(); virtual void V1F();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V2A(); virtual void V2B();
    virtual void V2C(); virtual void V2D(); virtual void V2E(); virtual void V2F();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V3A(); virtual void V3B();
    virtual void V3C(); virtual void V3D(); virtual void V3E(); virtual void V3F();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V4A(); virtual void V4B();
    virtual void V4C(); virtual void V4D(); virtual void V4E(); virtual void V4F();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53();
    virtual void V54(); virtual void V55(); virtual void V56(); virtual void V57();
    virtual void V58(); virtual void V59(); virtual void V5A(); virtual void V5B();
    virtual void V5C(); virtual void V5D(); virtual void V5E(); virtual void V5F();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67();
    virtual void V68(); virtual void V69(); virtual void V6A(); virtual void V6B();
    virtual void V6C(); virtual void V6D(); virtual void V6E(); virtual void V6F();
    virtual void V70(); virtual void V71(); virtual void V72(); virtual void V73();
    virtual void V74(); virtual void V75(); virtual void V76(); virtual void V77();
    virtual void V78(); virtual void V79(); virtual void V7A(); virtual void V7B();
    virtual void V7C(); virtual void V7D(); virtual void V7E(); virtual void V7F();
    virtual void V80(); virtual void V81(); virtual void V82(); virtual void V83();
    virtual void V84(); virtual void V85(); virtual void V86(); virtual void V87();
    virtual void V88(); virtual void V89(); virtual void V8A(); virtual void V8B();
    virtual void V8C(); virtual void V8D(); virtual void V8E(); virtual void V8F();
    virtual void V90();
    virtual RaceObj* GetRace() const; // 0x91 * 8 = 0x488
};

struct EquipIndex {
    uint32_t idx;
    EquipIndex() {}
    EquipIndex(uint32_t i) : idx(i) {}
    EquipIndex(const EquipIndex& o) : idx(o.idx) {}
};

extern "C" EquipIndex DAT_1458e2998;

static __forceinline EquipIndex FindSlot(const RaceObj* race, const BGSEquipSlot* slot) {
    const BGSEquipSlot* base = slot->GetBaseSlot(0);
    uint32_t found = 0xFFFFFFFFu;
    uint32_t n = race->slots.size;
    for (uint32_t i = 0; i < n && found == 0xFFFFFFFFu; ++i) {
        if (race->slots[i].slot == base) {
            found = i;
        }
    }
    return EquipIndex(found);
}

extern "C" EquipIndex* FUN_1403fe540(const ActorObj* self, EquipIndex* out, const BGSEquipSlot* slot) {
    *out = DAT_1458e2998;
    if (slot) {
        const RaceObj* race = self->GetRace();
        *out = race ? FindSlot(race, slot) : DAT_1458e2998;
    }
    return out;
}
}   // namespace f4m_1403fe540

// @f4 0x1403fe5f0
namespace f4m_1403fe5f0 {
struct Object;

struct Object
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
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
};


void FUN_1403fe5f0(Object* apArg1)
{
    apArg1->vf196();
}
}   // namespace f4m_1403fe5f0

// @f4 0x1403fe6b0
namespace f4m_1403fe6b0 {
// Stand-in for the form half of the reference. The virtual entries are listed in
// the order the game's TESForm base vtable holds them, so that AddChange sits at
// slot 13 (byte offset 0x68 of the primary vtable).
class BaseFormComponent;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void CopyComponent(BaseFormComponent* component, void* owner);
};

class TESForm : public BaseFormComponent {
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(void* file);
    virtual bool LoadPartial(void* file);
    virtual bool LoadEdit(void* file);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, void* copies);
    virtual bool AddChange(uint32_t changeFlags);
};

void FUN_1403fe6b0(TESForm* form)
{
    form->AddChange(0x20);
}
}   // namespace f4m_1403fe6b0

// @f4 0x1403fe6d0
namespace f4m_1403fe6d0 {
enum ITEM_REMOVE_REASON : int {};
struct TESObjectREFR;
struct Item;
struct Object;
struct Removal;

struct ObjectMethods {
    void* prior[29];
    bool (*canRemove)(Object*, void*);
};
struct Object {
    ObjectMethods* methods;
    char formHeader[18];
    unsigned char type;
};
struct Item {
    Object* object;
    void* stacks;
};
struct WriteLock { uint32_t state[2]; };
void FUN_141b109b0(WriteLock*);
void FUN_141b10c00(WriteLock*);
struct ScopedWrite {
    WriteLock* held;
    void Enter(WriteLock& lock) { held = &lock; FUN_141b109b0(held); }
    void Leave() { if (held) FUN_141b10c00(held); }
};
struct Inventory {
    char eventSource[0x58];
    Item* entries;
    uint64_t capacity;
    uint32_t count;
    char metadata[12];
    WriteLock lock;
};
struct RefMethods {
    void* formMethods[109];
    void (*remove)(TESObjectREFR*, uint32_t*, Removal*);
    void* inventoryMethods[57];
    void (*populate)(TESObjectREFR*, void*);
};
struct TESObjectREFR {
    void RemoveAllItems(TESObjectREFR* destination, ITEM_REMOVE_REASON reason);
    RefMethods* methods;
    char formAndTransform[0xd8];
    Object* base;
    char loadedState[16];
    Inventory* inventory;
};
extern TESObjectREFR* DAT_1459d6fd0;
void* FUN_140154b60(Object*, uint32_t);
void* FUN_1401a61f0(Item*, uint32_t);
bool FUN_1401a6390(Item*, uint32_t);
void FUN_1401aba60(Inventory*);
void FUN_141b10d00(BSTArrayBase*);
void FUN_141b10fc0(BSTArrayBase*);
struct StackSelection {
    unsigned capacity : 31;
    unsigned local : 1;
    union { void* external; uint32_t internal[4]; };
    BSTArrayBase array;
};
void FUN_141b11be0(StackSelection*);
struct Removal {
    StackSelection selection;
    Object* item;
    int count;
    int reason;
    TESObjectREFR* destination;
    void* position;
    void* rotation;
    Removal(Object* object, int why, TESObjectREFR* other) {
        selection.capacity = 0;
        selection.local = 1;
        FUN_141b10d00(&selection.array);
        item = object;
        count = 0x7fffffff;
        reason = why;
        destination = other;
        position = 0;
        rotation = 0;
    }
};

// src: PC_PDB_2019 0x1403fe6d0
void TESObjectREFR::RemoveAllItems(TESObjectREFR* destination, ITEM_REMOVE_REASON reason)
{
    TESObjectREFR* source = this;
    if (source == destination) return;
    if (!source->inventory && source->base) {
        void* container = FUN_140154b60(source->base, 'TNCC');
        if (container) source->methods->populate(source, container);
    }
    Inventory* inventory = source->inventory;
    if (!inventory) return;
    if (!destination && reason != 3) {
        FUN_1401aba60(inventory);
        return;
    }
    ScopedWrite guard;
    guard.Enter(inventory->lock);
    uint32_t index = 0;
    for (;;) {
        Item* entry = index < source->inventory->count ? source->inventory->entries + index : 0;
        if (!entry) break;
        Object* form = entry->object;
        if (!form->methods->canRemove(form, FUN_1401a61f0(entry, 0)) ||
            (source == DAT_1459d6fd0 && (FUN_1401a6390(entry, 0) || entry->object->type == 47))) {
            ++index;
            continue;
        }
        Removal rem(entry->object, reason, destination);
        uint32_t removed;
        source->methods->remove(source, &removed, &rem);
        if (rem.selection.local || rem.selection.external) {
            FUN_141b11be0(&rem.selection);
            rem.selection.array.size = 0;
        }
        FUN_141b10fc0(&rem.selection.array);
    }
    guard.Leave();
}
}   // namespace f4m_1403fe6d0
