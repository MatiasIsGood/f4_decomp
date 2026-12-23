// src/f4staging/f4blk_140370000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140375030
namespace f4m_140375030 {
struct Cell {
    char field_00[0x10];
    uint32_t flags;
    bool IsLarge() const { return ((flags >> 13) & 1) != 0; }
};

struct Reference {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual void slot_33();
    virtual void slot_34();
    virtual void slot_35();
    virtual void slot_36();
    virtual void slot_37();
    virtual void slot_38();
    virtual void slot_39();
    virtual void slot_40();
    virtual void slot_41();
    virtual void slot_42();
    virtual void slot_43();
    virtual void slot_44();
    virtual void slot_45();
    virtual void slot_46();
    virtual void slot_47();
    virtual void slot_48();
    virtual void slot_49();
    virtual void slot_50();
    virtual void slot_51();
    virtual void slot_52();
    virtual void slot_53();
    virtual void slot_54();
    virtual void slot_55();
    virtual void slot_56();
    virtual void slot_57();
    virtual void slot_58();
    virtual void slot_59();
    virtual void slot_60();
    virtual void slot_61();
    virtual void slot_62();
    virtual void slot_63();
    virtual void slot_64();
    virtual void slot_65();
    virtual void slot_66();
    virtual void slot_67();
    virtual void slot_68();
    virtual void slot_69();
    virtual void slot_70();
    virtual void slot_71();
    virtual void slot_72();
    virtual void slot_73();
    virtual void slot_74();
    virtual void slot_75();
    virtual void slot_76();
    virtual void slot_77();
    virtual void slot_78();
    virtual void slot_79();
    virtual void slot_80();
    virtual void slot_81();
    virtual void slot_82();
    virtual void slot_83();
    virtual void slot_84();
    virtual bool IsDisabled();
    char field_08[0xb0];
    Cell* parentCell;
};

struct ExtraData {
    char field_00[0x18];
    char entries[8];
};

struct OwnerCellChecker {
    Reference* reference;
    bool result;
};

extern BSSpinLock DAT_1458d06f8;
ExtraData* FUN_140045ee0(Reference* reference, uint8_t type);
void FUN_1403761b0(void* entries, OwnerCellChecker* checker);

bool FUN_140375030(Reference* reference)
{
    if (reference) {
        Cell* cell = reference->parentCell;
        if (cell && cell->IsLarge() && !reference->IsDisabled()) {
            ExtraData* extra = FUN_140045ee0(reference, 0xa5);
            if (extra) {
                OwnerCellChecker checker;
                checker.reference = reference;
                checker.result = false;
                DAT_1458d06f8.Lock();
                FUN_1403761b0(extra->entries, &checker);
                DAT_1458d06f8.Unlock();
                return checker.result;
            }
            return false;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140375030

// @f4 0x140375b20
namespace f4m_140375b20 {
// Memory context id of the calling thread.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct SavedContext
{
    uint32_t value;
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& crc, unsigned int data, unsigned int seed);
}

class TESObjectCELL
{
public:
    void GetDataXandY(int& x, int& y) const;
};

class QueuedPromoteLargeReferencesTask;

struct PromoteTaskEntry
{
    unsigned int key;
    QueuedPromoteLargeReferencesTask* task;
    PromoteTaskEntry* next;
};

// BSTScatterTableKernel<..., NiPointer<QueuedPromoteLargeReferencesTask>, ...>
struct PromoteTaskKernel
{
    struct AlwaysMatchFunctor
    {
    };

    bool FUN_140376060(PromoteTaskEntry* entries, unsigned int hash, const unsigned int& key, AlwaysMatchFunctor& functor);

    bool Remove(const unsigned int& key)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        AlwaysMatchFunctor functor;
        return FUN_140376060(entries, crc, key, functor);
    }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    PromoteTaskEntry* sentinel;
    uint64_t unk18;
    PromoteTaskEntry* entries;
};

// BSTHashMap<unsigned int, NiPointer<QueuedPromoteLargeReferencesTask>, BSTDefaultScatterTable>
struct PromoteTaskMap
{
    uint64_t unk00;
    PromoteTaskKernel kernel;
};

struct OverlappingRefMap
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    void* sentinel;
    uint64_t unk20;
    void* entries;
};

class BGSLargeRefData
{
public:
    void ClearPromoteTask(TESObjectCELL* apCell);

    OverlappingRefMap CellOverlappingRefMap;
    PromoteTaskMap CellPromoteTaskMap;
};

// src: PC_PDB_2019 0x140375b20
void BGSLargeRefData::ClearPromoteTask(TESObjectCELL* apCell)
{
    SavedContext saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x68;
    if (apCell)
    {
        int icellX;
        int icellY;
        apCell->GetDataXandY(icellX, icellY);
        unsigned int uicellkey = (static_cast<short>(icellX) << 16) | static_cast<unsigned short>(icellY);
        CellPromoteTaskMap.kernel.Remove(uicellkey);
    }
    DAT_146a8c9c0 = saved.value;
}
}   // namespace f4m_140375b20

// @f4 0x140375bd0
namespace f4m_140375bd0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140375bd0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140375bd0

// @f4 0x140375c50
namespace f4m_140375c50 {
extern void* DAT_1458d08a8;

void FUN_1400f2bb0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140375c50(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_1400f2bb0(static_cast<char*>(DAT_1458d08a8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140375c50

// @f4 0x140375cd0
namespace f4m_140375cd0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140375cd0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140375cd0

// @f4 0x140375d60
namespace f4m_140375d60 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140375d60(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140375d60

// @f4 0x140375d80
namespace f4m_140375d80 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140375d80(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140375d80

// @f4 0x140375e10
namespace f4m_140375e10 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458d08a8;

void FUN_1400ee8d0(DispatchSink* sink, Record* record);

bool FUN_140375e10(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a8;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400ee8d0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140375e10

// @f4 0x140375e60
namespace f4m_140375e60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void FUN_1400ee8d0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140375e60(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee8d0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140375e60

// @f4 0x140375f00
namespace f4m_140375f00 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140375f00(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140375f00

// @f4 0x140375f50
namespace f4m_140375f50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140375f50(ManagedObject* const& object)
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
}   // namespace f4m_140375f50

// @f4 0x140375fd0
namespace f4m_140375fd0 {
struct EightByteArrayStorage {
    uint64_t* data;
    uint32_t capacity;
};
struct EightByteArray : EightByteArrayStorage {
    uint32_t size;
};
struct HeapAllocatorView {
    const void* dispatch;
    EightByteArray* array;
};
extern "C" const void* const DAT_142c4a948[];
extern "C" bool FUN_141b10f40(uint32_t* size, HeapAllocatorView* allocator,
                              uint32_t capacity, uint32_t requested, uint32_t elementSize);

extern "C" void FUN_140375fd0(EightByteArray* array, uint32_t additional)
{
    const uint32_t requested = array->size + additional;
    if (requested > array->capacity) {
        HeapAllocatorView allocator = { DAT_142c4a948, array };
        FUN_141b10f40(&array->size, &allocator, array->capacity, requested, sizeof(uint64_t));
    }
}
}   // namespace f4m_140375fd0
