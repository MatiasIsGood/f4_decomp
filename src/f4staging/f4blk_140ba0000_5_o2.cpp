// src/f4staging/f4blk_140ba0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include <cstdint>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140ba50d0
namespace f4m_140ba50d0 {
struct Form_140ba50d0
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

// A temporary built and destroyed around the call.
struct Temp_140ba50d0
{
    uint8_t unk00[0x10];
};

void FUN_1401a5eb0(Temp_140ba50d0* temp); // constructor
void FUN_1401a5f50(Temp_140ba50d0* temp); // destructor
void FUN_1403fb9f0(void* manager, Temp_140ba50d0* temp);

extern void* DAT_145aa4388;

struct Object_140ba50d0
{
    int FUN_140ba50d0(Form_140ba50d0** form);
};

int Object_140ba50d0::FUN_140ba50d0(Form_140ba50d0** form)
{
    if ((*form)->formType == 0x1d)
    {
        Temp_140ba50d0 temp;
        FUN_1401a5eb0(&temp);
        FUN_1403fb9f0(DAT_145aa4388, &temp);
        FUN_1401a5f50(&temp);
    }
    return 1;
}
}   // namespace f4m_140ba50d0

// @f4 0x140ba5120
namespace f4m_140ba5120 {
// The object being inspected.
struct Object
{
    unsigned char pad1a[0x1a];
    uint8_t type;             // 0x1a
};

// The owner.
struct Self
{
    Object* field0;           // 0x00
};

// The temporary reference pair.
struct Temp
{
    void* object;             // 0x00
    void* ref;                // 0x08
};

extern "C" void* DAT_145aa4388;
extern "C" void FUN_1401a5eb0(Temp* temp, Self* self);
extern "C" void FUN_1401a5f50(Temp* temp);
extern "C" void FUN_1403fb9f0(void* owner, Temp* temp);

// Reports the object when it is the expected type.
extern "C" int32_t FUN_140ba5120(Self* self)
{
    Object* object = self->field0;
    if (object->type == 0x1d)
    {
        Temp temp;
        FUN_1401a5eb0(&temp, self);
        FUN_1403fb9f0(DAT_145aa4388, &temp);
        FUN_1401a5f50(&temp);
    }
    return 1;
}
}   // namespace f4m_140ba5120

// @f4 0x140ba5190
namespace f4m_140ba5190 {
uint8_t FUN_14008b240(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140ba5190(char* arg0, char* arg1, uint32_t arg2)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x18));
    uint8_t result2 = FUN_14008b240(value1);
    if (result2 == 0) {
        char* value3 = *reinterpret_cast<char**>(arg0);
        *reinterpret_cast<uint32_t*>(value3) = arg2;
    }
    char* value5 = *reinterpret_cast<char**>(arg0);
    uint32_t value6 = *reinterpret_cast<uint32_t*>(value5);
    bool value7 = value6 == 0xFFFFFFFF;
    return value7;
}
}   // namespace f4m_140ba5190

// @f4 0x140ba51f0
namespace f4m_140ba51f0 {
// addr: 0x140ba51f0
// src: public symbol name, PC_PDB_2019 0x140ba51f0 (Game/Interface/Menus/PowerArmorModMenu.cpp)
// Lambda operator for each inventory handle: when the handle's item is the captured item, walks its stacks
// with a second lambda, then advances the captured index and keeps going while no entry has been selected.

struct BGSInventoryItem_140ba51f0;
struct BGSInventoryInterface_140ba51f0;

// BGSInventoryInterface::RequestInventoryItem
const BGSInventoryItem_140ba51f0* FUN_1401a3650(const BGSInventoryInterface_140ba51f0* apThis, const uint32_t& auiHandleID);

extern BGSInventoryInterface_140ba51f0* DAT_1458d4980;   // BGSInventoryInterface singleton

enum ForEachResult_140ba51f0
{
    kStop_140ba51f0 = 0,
    kContinue_140ba51f0 = 1
};

// the outer lambda's captures, all by reference
struct ModEntryCaptures_140ba51f0
{
    const BGSInventoryItem_140ba51f0** ppItem;   // 00
    void* pEntries;                              // 08
    int* piSelectedIndex;                        // 10
    int* piCurrentIndex;                         // 18
};

// the stack lambda's view of the outer captures
struct ModEntryContext_140ba51f0
{
    void* pEntries;          // 00
    int* piSelectedIndex;    // 08
    int* piCurrentIndex;     // 10
};

// the captures of the lambda passed to ForEachStack, all by reference
struct StackCaptures_140ba51f0
{
    const uint32_t* pHandleID;                  // 00
    uint32_t* puiStackIndex;                    // 08
    uint32_t* puiStackCount;                    // 10
    ModEntryContext_140ba51f0* pContext;        // 18
};

// BGSInventoryItem::ForEachStack with the stack lambda (template instance)
void FUN_140ba6f50(const BGSInventoryItem_140ba51f0* apItem, StackCaptures_140ba51f0& arFunctor);

ForEachResult_140ba51f0 FUN_140ba51f0(const ModEntryCaptures_140ba51f0* apCaptures, const uint32_t* apEntry)
{
    const uint32_t& arEntry = *apEntry;
    if (FUN_1401a3650(DAT_1458d4980, arEntry) == *apCaptures->ppItem)
    {
        ModEntryContext_140ba51f0 context = { apCaptures->pEntries, apCaptures->piSelectedIndex, apCaptures->piCurrentIndex };
        const BGSInventoryItem_140ba51f0* pItem = FUN_1401a3650(DAT_1458d4980, arEntry);
        if (pItem)
        {
            uint32_t uiStackIndex = 0;
            uint32_t uiStackCount = 0;
            StackCaptures_140ba51f0 functor = { &arEntry, &uiStackIndex, &uiStackCount, &context };
            FUN_140ba6f50(pItem, functor);
        }
    }
    ++*apCaptures->piCurrentIndex;
    return *apCaptures->piSelectedIndex == -1 ? kContinue_140ba51f0 : kStop_140ba51f0;
}
}   // namespace f4m_140ba51f0

// @f4 0x140ba52d0
namespace f4m_140ba52d0 {
bool FUN_1400828d0(void* a, void* b);

struct Item_140ba52d0
{
    uint8_t unk00[0x18];
    void*   key; // 0x18
};

// A search functor: copies the fallback into the result unless the item matches; stops once the result is set.
struct Finder_140ba52d0
{
    int FUN_140ba52d0(Item_140ba52d0* item);

    void**   target;   // 0x00
    int32_t* result;   // 0x08
    int32_t* fallback; // 0x10
};

int Finder_140ba52d0::FUN_140ba52d0(Item_140ba52d0* item)
{
    void* t = *target;
    if (!FUN_1400828d0(item->key, t))
    {
        *result = *fallback;
    }
    return *result == -1;
}
}   // namespace f4m_140ba52d0

// @f4 0x140ba5380
namespace f4m_140ba5380 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ba5380(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba5380

// @f4 0x140ba5400
namespace f4m_140ba5400 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ba5400(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba5400

// @f4 0x140ba5480
namespace f4m_140ba5480 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ba5480(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba5480

// @f4 0x140ba5500
namespace f4m_140ba5500 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ba5500(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba5500

// @f4 0x140ba5580
namespace f4m_140ba5580 {
struct Manager_140ba5580
{
    uint8_t unk000[0x200];
    uint8_t queue[1]; // 0x200
};

extern Manager_140ba5580* DAT_1438ccfd8;

void FUN_140006840(void* queue, void* item, uint32_t id);

struct Visitor_140ba5580
{
    bool FUN_140ba5580(void* const& item);

    uint32_t id; // 0x00
};

// Queues the item under this visitor's id, when there is one; always asks to continue.
bool Visitor_140ba5580::FUN_140ba5580(void* const& item)
{
    if (item)
    {
        FUN_140006840(DAT_1438ccfd8->queue, item, id);
    }
    return false;
}
}   // namespace f4m_140ba5580

// @f4 0x140ba5610
namespace f4m_140ba5610 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140ba5610 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140ba5610 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140ba5610* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140ba5610* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140ba5610(void* context, Entry140ba5610** item)
{
    EntryManager140ba5610* manager = DAT_1438ccfd0;
    Entry140ba5610* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140ba5610

// @f4 0x140ba5660
namespace f4m_140ba5660 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ba5660(ManagedObject* const& object)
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
}   // namespace f4m_140ba5660

// @f4 0x140ba56c0
namespace f4m_140ba56c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ba56c0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ba56c0

// @f4 0x140ba5710
namespace f4m_140ba5710 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ba5710(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ba5710

// @f4 0x140ba5770
namespace f4m_140ba5770 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140ba5770(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140ba5770

// @f4 0x140ba5790
namespace f4m_140ba5790 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void FUN_1400ee6d0(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140ba5790(EventSink* sink)
{
    FUN_1400ee6d0(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140ba5790

// @f4 0x140ba57c0
namespace f4m_140ba57c0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140ba57c0(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140ba57c0

// @f4 0x140ba57e0
namespace f4m_140ba57e0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void FUN_140109b50(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140ba57e0(EventSink* sink)
{
    FUN_140109b50(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140ba57e0

// @f4 0x140ba5830
namespace f4m_140ba5830 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140ba5830(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ba5830

// @f4 0x140ba5850
namespace f4m_140ba5850 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140ba5850(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140ba5850

// @f4 0x140ba59e0
namespace f4m_140ba59e0 {
class BGSKeyword {
public:
    enum KeywordType {
        kTypeAttachPoint = 2
    };
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType type, uint16_t index);
};

namespace BGSMod {
namespace Attachment {
class Mod {
public:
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
    uint16_t attachPointIndex;
};
}
}

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t data, uint32_t seed);
}

template <class T, class Allocator> class BSTArray;
template <class T, class Allocator> uint32_t AddUnique(BSTArray<T, Allocator>& array, T const& item);

struct BSTScatterTableDefaultKVStorage {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {
    static uint32_t ComputeHash(Key const& key) {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, (uint64_t)key, 0);
        return crc;
    }
};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};
template <class Entry> class BSTScatterTableScrapAllocator {};
template <class Key, class Value, class Storage, class Hash, class Alloc, int N> struct BSTScatterTableTraits {};

template <class Traits> struct BSTScatterTableKernel {
    struct NoOpPreviousValueFunctor {};
    template <class Functor>
    bool SetAt(BSTScatterTableEntry<BGSKeyword*, uint32_t, BSTScatterTableDefaultKVStorage>* entries, uint32_t hash,
               BGSKeyword* const& key, const uint32_t& value, Functor& functor);
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
private:
    void Rehash();
public:
    typedef BSTScatterTableEntry<BGSKeyword*, uint32_t, BSTScatterTableDefaultKVStorage> Entry;
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeIndex;
    uint32_t freeCount;
    Entry* endSentinel;
    uint64_t unk18;
    Entry* entries;

    Entry* FindEntry(BGSKeyword* const& key) const {
        uint32_t h = BSTScatterTableDefaultHashPolicy<BGSKeyword*>::ComputeHash(key);
        Entry* e = 0;
        if (entries) {
            Entry* p = &entries[h & (capacity - 1)];
            if (p && p->next) {
                do {
                    if (p->key == key) {
                        e = p;
                        break;
                    }
                    p = p->next;
                } while (p && p != endSentinel);
            }
        }
        return e;
    }

    bool GetAt(BGSKeyword* const& key, uint32_t& out) const {
        Entry* e = FindEntry(key);
        bool found = (e != 0);
        if (found) {
            out = e->value;
        }
        return found;
    }

    __forceinline void Insert(BGSKeyword* key, BGSKeyword* const& keyRef, uint32_t const& value) {
        uint32_t h = BSTScatterTableDefaultHashPolicy<BGSKeyword*>::ComputeHash(key);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor f;
        if (!SetAt(entries, h, keyRef, value, f)) {
            do {
                Rehash();
            } while (!SetAt(entries, h, keyRef, value, f));
        }
    }
};

typedef BSTScatterTableTraits<BGSKeyword*, uint32_t, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BGSKeyword*>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword*, uint32_t, BSTScatterTableDefaultKVStorage> >, 8> KeywordTraits;

struct PowerArmorModOwner {
    void* vftable;
    BSTScatterTableBase<KeywordTraits> attachPointMap;
};

struct PowerArmorModFilter {
    PowerArmorModOwner* owner;
    uint32_t* currentValue;
    uint32_t* result;
    BSTArray<BGSMod::Attachment::Mod*, BSScrapArrayAllocator>** mods;

    // src: PC_PDB_2019 0x140ba59e0
    uint32_t operator()(BGSMod::Attachment::Mod* const& arInst) const;
};

uint32_t PowerArmorModFilter::operator()(BGSMod::Attachment::Mod* const& arInst) const {
    if (arInst) {
        bool shouldAdd = true;
        BGSKeyword* pkeyword = BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kTypeAttachPoint, arInst->attachPointIndex);
        BGSKeyword* keyRef = pkeyword;
        if (pkeyword) {
            uint32_t existingValue;
            if (owner->attachPointMap.GetAt(pkeyword, existingValue)) {
                shouldAdd = (existingValue == 0xFFFFFFFFu || existingValue == *currentValue);
            } else {
                owner->attachPointMap.Insert(pkeyword, keyRef, *currentValue);
            }
        }
        if (shouldAdd) {
            AddUnique(**mods, arInst);
            *result = 1;
        }
    }
    return *result;
}
}   // namespace f4m_140ba59e0

// @f4 0x140ba5c00
namespace f4m_140ba5c00 {
struct Object_140ba5c00;
struct Object2_140ba5c00;
struct Object3_140ba5c00;
struct Object4_140ba5c00;
struct Object5_140ba5c00;

struct Object_140ba5c00
{
    Object3_140ba5c00* m0; // +0x0
};

struct Object2_140ba5c00
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object3_140ba5c00
{
    Object5_140ba5c00* m0; // +0x0
    Object4_140ba5c00* m8; // +0x8
};

struct Object4_140ba5c00
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object5_140ba5c00
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

extern void* DAT_145aa4388;
void* FUN_1401a5eb0(void*, void*, void*);
void* FUN_1401a5f50(void*);
void* FUN_1403fb9f0(void*, void*);

int FUN_140ba5c00(Object_140ba5c00* apArg1, Object2_140ba5c00* apArg2)
{
    unsigned char tmp[16];
    if (apArg2 != 0)
    {
        Object3_140ba5c00* value = apArg1->m0;
        int value2 = apArg2->m0;
        apArg1->m0->m0 = (Object5_140ba5c00*)apArg2->m8;
        if (value->m8 != 0)
        {
            value->m8->m20 = ((unsigned int)value2 < 1 ? 1 : value2);
        }
        if (apArg1->m0->m0->m1a == 0x1d)
        {
            FUN_1401a5eb0(tmp, apArg1->m0, value);
            FUN_1403fb9f0(DAT_145aa4388, tmp);
            FUN_1401a5f50(tmp);
        }
    }
    return 1;
}
}   // namespace f4m_140ba5c00

// @f4 0x140ba5ca0
namespace f4m_140ba5ca0 {
uint32_t HasNonpositiveType25Value(void* extraList);

struct SmallU16Arr {
    uint8_t pad00[0x08];
    uint32_t capacity;
    uint32_t pad0C;
    union {
        uint16_t* ptr;
        uint16_t inlineData[4];
    };
    uint32_t size;

    const uint16_t* GetData() const {
        return (capacity & 0x80000000u) ? inlineData : ptr;
    }
};

struct StackNode {
    uint8_t pad00[0x18];
    void* extraList;
};

struct VisitorCtx {
    const SmallU16Arr* indices;
    uint32_t* arrIdx;
    uint32_t* stackIdx;
    uint32_t** outStackIdx;
};

extern "C" uint32_t FUN_140ba5ca0(VisitorCtx* self, const StackNode* stack) {
    uint32_t cont = 1;
    const uint16_t* data = self->indices->GetData();
    uint32_t curStack = *self->stackIdx;
    if (data[*self->arrIdx] == curStack) {
        uint32_t** outPtr = self->outStackIdx;
        if (!static_cast<uint8_t>(HasNonpositiveType25Value(stack->extraList))) {
            **outPtr = curStack;
        }
        cont = (**outPtr == 0xFFFFFFFFu) ? 1u : 0u;
        ++(*self->arrIdx);
        if (cont == 1 && *self->arrIdx == self->indices->size) {
            cont = 0;
        }
    }
    ++(*self->stackIdx);
    return cont;
}
}   // namespace f4m_140ba5ca0

// @f4 0x140ba5d70
namespace f4m_140ba5d70 {
extern "C" bool FUN_1400828d0(void* a, void* b);

struct Cls_140ba5d70 {
    uint8_t* unk00;
    uint32_t* unk08;
    uint32_t* unk10;
    uint8_t* unk18;
};

struct Inner_140ba5d70 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t flags;
    uint16_t* data;
};

extern "C" uint32_t FUN_140ba5d70(Cls_140ba5d70* self, void* arg)
{
    uint32_t r8d = 1;
    Inner_140ba5d70* inner = reinterpret_cast<Inner_140ba5d70*>(self->unk00);
    uint16_t* r9;
    if (inner->flags & 0x80000000U) {
        r9 = reinterpret_cast<uint16_t*>(&inner->data);
    } else {
        r9 = inner->data;
    }
    uint32_t ecx = *self->unk08;
    uint32_t* rax = self->unk10;
    uint16_t edx = r9[ecx];
    if (edx == *rax) {
        uint8_t* rcx = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(arg) + 0x18);
        uint8_t* rdi = self->unk18;
        uint8_t* rax2 = *reinterpret_cast<uint8_t**>(rdi);
        uint8_t* rdx = *reinterpret_cast<uint8_t**>(rax2);
        bool al = FUN_1400828d0(rcx, rdx);
        if (!al) {
            uint32_t* rax3 = *reinterpret_cast<uint32_t**>(rdi + 0x10);
            uint32_t* rcx2 = *reinterpret_cast<uint32_t**>(rdi + 8);
            *rcx2 = *rax3;
        }
        uint32_t* rax4 = *reinterpret_cast<uint32_t**>(rdi + 8);
        uint32_t r9d = 0;
        r8d = (*rax4 == 0xFFFFFFFFU) ? 1 : 0;
        uint32_t* rax5 = self->unk08;
        ++(*rax5);
        if (r8d == 1) {
            uint8_t* rcx3 = self->unk00;
            uint32_t* rdx2 = self->unk08;
            uint32_t ecx2 = *reinterpret_cast<uint32_t*>(rcx3 + 0x18);
            if (*rdx2 == ecx2) {
                r8d = r9d;
            }
        }
    }
    uint32_t* rcx4 = self->unk10;
    uint32_t eax = r8d;
    ++(*rcx4);
    return eax;
}
}   // namespace f4m_140ba5d70

// @f4 0x140ba5ea0
namespace f4m_140ba5ea0 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t FUN_140ba5ea0(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace f4m_140ba5ea0

// @f4 0x140ba5f50
namespace f4m_140ba5f50 {
int32_t FUN_140ba5f50(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_140ba5f50

// @f4 0x140ba5fa0
namespace f4m_140ba5fa0 {
int32_t FUN_140ba5fa0(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_140ba5fa0

// @f4 0x140ba5ff0
namespace f4m_140ba5ff0 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int FUN_140ba5ff0(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_140ba5ff0
