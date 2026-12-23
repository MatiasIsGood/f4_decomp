// src/f4staging/f4blk_141270000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141272010
namespace f4m_141272010 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_141272010(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_141272010

// @f4 0x141272040
namespace f4m_141272040 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_141272040(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_141272040

// @f4 0x141272060
namespace f4m_141272060 {
extern uint32_t DAT_1458e2998;
extern void* DAT_145aa4388;

extern "C" void FUN_140dffd00(void* manager, void* result, uint32_t type);
extern "C" uint32_t FUN_1403fdfc0(void* manager, void* result);
extern "C" void* FUN_1403fdf70(void* manager, void* key);
extern "C" uint8_t FUN_1401a7190(void* object, uint32_t value);

struct RefCountedHandle_141272060
{
    virtual void unk00(uint32_t flags);
    long refCount;
};

struct LocalResult_141272060
{
    void* first;
    RefCountedHandle_141272060* second;
};

int FUN_141272060()
{
    LocalResult_141272060 result;
    int status = 12;

    FUN_140dffd00(DAT_145aa4388, &result, DAT_1458e2998);
    if (result.first != 0)
    {
        uint32_t key = FUN_1403fdfc0(DAT_145aa4388, &result);
        void* found = FUN_1403fdf70(DAT_145aa4388, result.first);
        if (found != 0)
            status = (int8_t)FUN_1401a7190(found, key);
    }

    RefCountedHandle_141272060* handle = result.second;
    if (handle != 0 && _InterlockedDecrement(&handle->refCount) == 0)
        handle->unk00(1);

    return status;
}
}   // namespace f4m_141272060

// @f4 0x141272120
namespace f4m_141272120 {
extern "C" char FUN_14008a700(void* self);
extern "C" void FUN_1401a3e50(void* a, void* b, uint16_t c, uint8_t d);
extern "C" void* DAT_1458d4980;

struct Cls_141272120 {
    int* unk00;
    void* unk08;
    uint16_t* unk10;
    uint8_t* unk18;
};

extern "C" bool FUN_141272120(Cls_141272120* self, void* arg)
{
    char result = FUN_14008a700(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg) + 0x18));
    int v = static_cast<int>(result);
    if (v == *self->unk00) {
        FUN_1401a3e50(DAT_1458d4980, self->unk08, *self->unk10, 0xfe);
        *self->unk18 = 1;
    }
    ++*self->unk10;
    return *self->unk18 == 0;
}
}   // namespace f4m_141272120

// @f4 0x1412721a0
namespace f4m_1412721a0 {
// src: PC_PDB_2019 0x1412721a0
// Clears the previous quickkey slot for an inventory stack and assigns a new quickkey index.

class BGSInventoryInterface
{
public:
    char GetQuickkeyIndex(const unsigned int& aHandleID, unsigned int aStackID);
    void SetQuickkeyIndex(const unsigned int& aHandleID, unsigned int aStackID, char aIndex);
};

extern BGSInventoryInterface* DAT_1458d4980;

struct QuickkeySlotArray
{
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        uint32_t* heapData;
        uint32_t localData[12];
    };

    uint32_t* Data()
    {
        return (capacityAndFlags & 0x80000000u) ? localData : heapData;
    }
};

struct FavoritesMenuData
{
    uint8_t pad00[0x1b0];
    QuickkeySlotArray quickkeySlots;
};

struct QuickkeyUpdateFunctor
{
    const unsigned int* pHandleID;
    FavoritesMenuData* pMenu;
    const char* pNewIndex;

    int FUN_1412721a0(unsigned int auiStackID) const;
};

int QuickkeyUpdateFunctor::FUN_1412721a0(unsigned int auiStackID) const
{
    unsigned int oldIndex = static_cast<unsigned int>(static_cast<int>(DAT_1458d4980->GetQuickkeyIndex(*pHandleID, auiStackID)));
    if (oldIndex <= 11)
    {
        pMenu->quickkeySlots.Data()[oldIndex] = 0xffffffffu;
    }
    DAT_1458d4980->SetQuickkeyIndex(*pHandleID, auiStackID, *pNewIndex);
    return 1;
}
}   // namespace f4m_1412721a0

// @f4 0x141272250
namespace f4m_141272250 {
namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t data, uint32_t seed); // src: PC_PDB_2019 0x141b10830
}

// src: PC_PDB_2019, PipboyObject::GetPrimitiveMember key type
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const char* data;
};

extern BSFixedString DAT_145a69358;

// src: RTTI and the PipboyObject::GetPrimitiveMember<uint32_t> specialization
class PipboyValue {
public:
    virtual ~PipboyValue();

private:
    uintptr_t reserved0;
    uintptr_t reserved1;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T value;
};

// src: reasoned names from the member lookup's bucket and collision chain
struct PipboyMember {
    BSFixedString key;
    PipboyValue* value;
};

struct PipboyMemberBucket {
    PipboyMember member;
    const PipboyMemberBucket* next;
};

struct PipboyMemberTable {
    struct Iterator {
        explicit Iterator(const PipboyMemberBucket* bucket = nullptr) : entry(bucket) {}

        bool operator!=(const Iterator& other) const { return entry != other.entry; }
        const PipboyMember* operator->() const { return &entry->member; }

        const PipboyMemberBucket* entry;
    };

    Iterator Find(const BSFixedString& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.data), 0);

        const PipboyMemberBucket* entry = buckets;
        if (!entry)
            return Iterator();

        // Q14: Widen the hash before applying the bucket mask.
        const size_t index = static_cast<size_t>(hash) & (bucketCount - 1);
        entry += index;
        if (!entry || !entry->next)
            return Iterator();

        Iterator found;
        do {
            if (entry->member.key == key) {
                found = Iterator(entry);
                break;
            }
        } while ((entry = entry->next) && entry != end);

        return found;
    }

    uintptr_t reserved0;
    uint32_t reserved1;
    uint32_t bucketCount;
    uint32_t freeCount;
    uint32_t freeOffset;
    const PipboyMemberBucket* end;
    uintptr_t allocatorState;
    const PipboyMemberBucket* buckets;
};

// src: RTTI
class PipboyObject : public PipboyValue {
public:
    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& key) const
    {
        const PipboyMemberTable::Iterator member = members.Find(key);
        if (member != PipboyMemberTable::Iterator())
            return static_cast<const PipboyPrimitiveValue<T>*>(member->value);
        return nullptr;
    }

private:
    PipboyMemberTable members;
};

// src: reasoned names from the ID comparison and the result assignment
struct FavoriteLookup {
    const uint32_t& itemId;
    const PipboyObject*& result;
};

// src: PC_PDB_2019 0x141272250
bool FUN_141272250(const FavoriteLookup& capture, const PipboyObject* apEntry)
{
    const PipboyPrimitiveValue<uint32_t>* value = apEntry->GetPrimitiveMember<uint32_t>(DAT_145a69358);
    if (value && value->value == capture.itemId)
        capture.result = apEntry;
    return capture.result == nullptr;
}
}   // namespace f4m_141272250

// @f4 0x141272320
namespace f4m_141272320 {
// Game/Interface/Menus/FavoritesMenu.cpp
// FavoritesManager::DoesItemProvideComponentForFavoritedItem, local lambda body.

// src: PC_PDB_2019 0x141272320
// <lambda_298f7e052164680504a7b8cc5a141b62>::operator()
// (TESBoundObject const*, unsigned __int64)

struct TESBoundObject;

void FUN_141b10830(unsigned int* apuiCrc, unsigned __int64 aKey, unsigned int auiSeed);

// Key/value storage plus overflow chain of a scatter-table entry. // src: PDB 1.10.155
struct FavoriteComponentEntry
{
    const TESBoundObject* apForm;   // 0x00
    unsigned int uiCount;           // 0x08
    FavoriteComponentEntry* pNext;  // 0x10
};

// Scatter table of favorited components keyed by form. // src: PDB 1.10.155
struct FavoriteComponentTable
{
    char Reserved[0xC];
    unsigned int uiSize;                  // 0x0C
    unsigned int uiFree;                  // 0x10
    unsigned int uiLastFree;              // 0x14
    FavoriteComponentEntry* pTerminator;  // 0x18
    char Gap20[8];
    FavoriteComponentEntry* pTable;  // 0x28
};

// Favorites manager up to its favorited component table. // src: PDB 1.10.155
struct FavoriteComponentManager
{
    char Reserved[0x180];
    FavoriteComponentTable FavoritedComponents;  // 0x180
};

// Captured variables of the lambda. // src: PDB 1.10.155
struct DoesItemProvideComponentFunctor
{
    const FavoriteComponentManager* apManager;  // 0x00
    unsigned int* puiComponentFavCount;         // 0x08
    bool* pFoundComponent;                      // 0x10
};

int FUN_141272320(const DoesItemProvideComponentFunctor* apFunctor, const TESBoundObject* apComponent, unsigned __int64 aValue)
{
    unsigned int* puiFavCount = apFunctor->puiComponentFavCount;
    const FavoriteComponentTable* pTable = &apFunctor->apManager->FavoritedComponents;

    unsigned int uiHash;
    FUN_141b10830(&uiHash, (unsigned __int64)apComponent, 0);

    FavoriteComponentEntry* pFound = nullptr;
    if (pTable->pTable != nullptr)
    {
        FavoriteComponentEntry* pEntry = &pTable->pTable[uiHash & (unsigned __int64)(pTable->uiSize - 1)];
        if (pEntry != nullptr && pEntry->pNext != nullptr)
        {
        scan:
            if (pEntry->apForm == apComponent)
            {
                pFound = pEntry;
            }
            else
            {
                pEntry = pEntry->pNext;
                if (pEntry != nullptr && pEntry != pTable->pTerminator)
                    goto scan;
            }
        }
    }

    const bool bFound = pFound != nullptr;
    if (bFound)
    {
        *puiFavCount = pFound->uiCount;
        *apFunctor->pFoundComponent = bFound ? true : false;
    }

    return !*apFunctor->pFoundComponent;
}
}   // namespace f4m_141272320

// @f4 0x1412723f0
namespace f4m_1412723f0 {
void FUN_140d09aa0(char*, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1412723f0(char* p0, void* p1)
{
    char* v1 = *reinterpret_cast<char**>(p0);
    char* v2 = *reinterpret_cast<char**>(v1);
    FUN_140d09aa0(v2, p1, 0);
    return 1;
}
}   // namespace f4m_1412723f0

// @f4 0x141272430
namespace f4m_141272430 {
// A growable byte buffer whose element cursor is a byte offset.  src: reasoned name
struct ByteBuffer {
    char pad00[0x08];
    char* data;         // +0x08
    uint32_t capacity;  // +0x10
    uint32_t count;     // +0x14
};

// The object holding the buffer pointer.  src: reasoned name
struct BufferOwner {
    ByteBuffer* buffer;   // +0x00
};

// The chunk appended before the value.  src: reasoned name
struct Chunk;

void FUN_140d09aa0(ByteBuffer* buffer, Chunk* chunk, bool flag);
void FUN_140d0a110(ByteBuffer* buffer, uint32_t count);

// Appends the chunk and a 32-bit value.  src: reasoned name
int FUN_141272430(BufferOwner** self, Chunk** chunk, uint32_t* value)
{
    FUN_140d09aa0((*self)->buffer, *chunk, false);

    uint32_t entry = *value;
    ByteBuffer* buffer = (*self)->buffer;

    uint32_t newCount = buffer->count + 4;
    if (newCount > buffer->capacity)
        FUN_140d0a110(buffer, newCount);

    *(uint32_t*)(buffer->data + buffer->count) = entry;
    buffer->count = newCount;

    return 1;
}
}   // namespace f4m_141272430

// @f4 0x1412724c0
namespace f4m_1412724c0 {
struct TableId;
void TableId_Lookup(TableId* id);   // src: symbol map (name as bound by the checker)

struct Holder_1412724c0
{
    int value;
};

struct Source_1412724c0
{
    uint64_t handle;    // 0x00
};

extern uint32_t DAT_145aa4390;
extern void* DAT_1458d4980;

uint32_t FUN_1401a7c40(Source_1412724c0* source);
int8_t FUN_1401a7190(Source_1412724c0* source, uint32_t index);
Holder_1412724c0* FUN_1401a33e0(Holder_1412724c0* out, uint32_t* key, uint64_t handle);
void FUN_1401a3e50(void* manager, Holder_1412724c0* holder, uint32_t index, uint8_t flag);

struct Slots_1412724c0
{
    char pad00[0x90];
    uint64_t slot[12];      // 0x90
};

struct Equipper_1412724c0
{
    uint32_t* usedMask;         // 0x00
    Slots_1412724c0* slots;     // 0x08

    int FUN_1412724c0(Source_1412724c0* source);
};

int Equipper_1412724c0::FUN_1412724c0(Source_1412724c0* source)
{
    uint32_t count = FUN_1401a7c40(source);
    for (uint32_t i = 0; i < count; ++i)
    {
        int slot = FUN_1401a7190(source, i);
        if (slot == -1 || slot == -2)
            continue;
        uint32_t bit = 1u << slot;
        if (*usedMask & bit)
        {
            uint32_t key = DAT_145aa4390;
            Holder_1412724c0 tmp;
            FUN_1401a3e50(DAT_1458d4980, FUN_1401a33e0(&tmp, &key, source->handle), i, 0xfe);
            TableId_Lookup((TableId*)&tmp);
        }
        else
        {
            *usedMask |= bit;
            uint64_t handle = source->handle;
            Slots_1412724c0* table = slots;
            for (int k = 0; k < 12; ++k)
                if (table->slot[k] == handle)
                    table->slot[k] = 0;
            if ((uint32_t)slot <= 11)
                table->slot[slot] = handle;
        }
    }
    return 1;
}
}   // namespace f4m_1412724c0

// @f4 0x141272a80
namespace f4m_141272a80 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141272a80(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141272a80

// @f4 0x141272b00
namespace f4m_141272b00 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141272b00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141272b00

// @f4 0x141272b80
namespace f4m_141272b80 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141272b80(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141272b80

// @f4 0x141272c10
namespace f4m_141272c10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141272c10(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141272c10

// @f4 0x141272c60
namespace f4m_141272c60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141272c60(ManagedObject* const& object)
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
}   // namespace f4m_141272c60

// @f4 0x141272ce0
namespace f4m_141272ce0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141272ce0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141272ce0

// @f4 0x141272d00
namespace f4m_141272d00 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_141272d00(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141272d00

// @f4 0x141272d50
namespace f4m_141272d50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141272d50(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141272d50

// @f4 0x141272da0
namespace f4m_141272da0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141272da0(ManagedObject* const& object)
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
}   // namespace f4m_141272da0

// @f4 0x141272e20
namespace f4m_141272e20 {
struct EntryFilter141272e20 { const uint8_t* acceptedType; void** receiver; };
void FUN_140011500(void* receiver, const void* const* entry);

int FUN_141272e20(const EntryFilter141272e20* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        FUN_140011500(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_141272e20

// @f4 0x141272e60
namespace f4m_141272e60 {
void FUN_1400115b0(void* apArg1);

int FUN_141272e60(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_141272e60

// @f4 0x141272f50
namespace f4m_141272f50 {
struct Form_141272f50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141272f50
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_141272f50** form);

struct Functor_141272f50
{
    const uint8_t* formType;
    Collector_141272f50** collector;

    uint32_t operator()(Form_141272f50** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_141272f50(Functor_141272f50* self, Form_141272f50** form)
{
    return (*self)(form);
}
}   // namespace f4m_141272f50

// @f4 0x141272f80
namespace f4m_141272f80 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_141272f80: hash a 64-bit value with the supplied seed.
uint32_t FUN_141272f80(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141272f80

// @f4 0x141272fa0
namespace f4m_141272fa0 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t FUN_141272fa0(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_141272fa0

// @f4 0x141272fc0
namespace f4m_141272fc0 {
struct ScatterTableEntry141272fc0
{
    uint64_t key;
    ScatterTableEntry141272fc0* next;
};

struct ScatterTable141272fc0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141272fc0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_141272fc0(ScatterTable141272fc0* table, ScatterTableEntry141272fc0* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141272fc0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141272fc0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry141272fc0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141272fc0
