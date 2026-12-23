// src/f4staging/f4blk_140cf0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include <windows.h>
#include "BSTArray.h"

// @f4 0x140cf4260
namespace f4m_140cf4260 {
struct _140cf4260_Loc {
    uint8_t pad0[0x50];
    _140cf4260_Loc* parent;
};

extern "C" {
_140cf4260_Loc* FUN_1403af4d0(void* pCell);
void FUN_141b10830(uint32_t* pOutHash, uint64_t ullKey, uint32_t uiSeed);
void FUN_140cfb840(void* pBase);
}

struct _140cf4260_Entry {
    _140cf4260_Loc* key;
    _140cf4260_Entry* next;
    __forceinline _140cf4260_Entry(_140cf4260_Loc* k, _140cf4260_Entry* n) : key(k), next(n) {}
};

struct _140cf4260_Table {
    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIdx;
    _140cf4260_Entry* sentinel;
    uint64_t pad20;
    _140cf4260_Entry* entries;

    static __forceinline uint32_t Hash(_140cf4260_Loc* k) {
        uint32_t uiHash;
        FUN_141b10830(&uiHash, (uint64_t)k, 0);
        return uiHash;
    }

    __forceinline _140cf4260_Entry* GetFreeEntry(_140cf4260_Entry* pEntries) {
        _140cf4260_Entry* pSpare = 0;
        if (freeCount) {
            uint32_t uiMask = capacity - 1;
            do {
                freeIdx = (freeIdx - 1) & uiMask;
                _140cf4260_Entry* pCand = &pEntries[freeIdx];
                if (!pCand->next) {
                    pSpare = pCand;
                }
            } while (!pSpare);
            --freeCount;
        }
        return pSpare;
    }

    __forceinline int SetAtIfNotPresent(_140cf4260_Entry* pEntries, uint32_t uiHash, _140cf4260_Loc* k) {
        int result = 0;
        if (pEntries) {
            _140cf4260_Entry* pSlot = &pEntries[(capacity - 1) & uiHash];
            if (!pSlot->next) {
                new (pSlot) _140cf4260_Entry(k, sentinel);
                --freeCount;
                result = 1;
            } else {
                _140cf4260_Entry* pCur = pSlot;
                bool bFound = false;
                do {
                    if (pCur->key == k) {
                        bFound = true;
                        break;
                    }
                    pCur = pCur->next;
                } while (pCur != sentinel);
                if (bFound) {
                    result = -1;
                } else {
                    _140cf4260_Entry* pSpare = GetFreeEntry(pEntries);
                    if (pSpare) {
                        uint32_t uiHomeHash = Hash(pSlot->key);
                        _140cf4260_Entry* pHome = &pEntries[(capacity - 1) & uiHomeHash];
                        if (pSlot == pHome) {
                            new (pSpare) _140cf4260_Entry(k, pSlot->next);
                            pSlot->next = pSpare;
                        } else {
                            _140cf4260_Entry* pPrev = pHome;
                            while (pPrev->next != pSlot) {
                                pPrev = pPrev->next;
                            }
                            memcpy_s(pSpare, sizeof(_140cf4260_Entry), pSlot, sizeof(_140cf4260_Entry));
                            pPrev->next = pSpare;
                            new (pSlot) _140cf4260_Entry(k, sentinel);
                        }
                        result = 1;
                    }
                }
            }
        }
        return result;
    }

    __forceinline void Insert(_140cf4260_Loc* k) {
        uint32_t uiHash = Hash(k);
        while (!SetAtIfNotPresent(entries, uiHash, k)) {
            FUN_140cfb840(&pad08);
        }
    }
};

struct _140cf4260_Ctx {
    _140cf4260_Table* table;
};

// Inserts a cell's location and all parent locations into the location scatter set.
// src: PC_PDB_2019 0x140cf4260
uint32_t CollectLocations_140cf4260(_140cf4260_Ctx* pCtx, void* pCell) {
    _140cf4260_Loc* pLoc = FUN_1403af4d0(pCell);
    while (pLoc) {
        pCtx->table->Insert(pLoc);
        pLoc = pLoc->parent;
    }
    return 1;
}
}   // namespace f4m_140cf4260

// @f4 0x140cf4410
namespace f4m_140cf4410 {
void FUN_14037f800(void*, void*);

int FUN_140cf4410(void* apArg1, void* apArg2)
{
    FUN_14037f800(apArg2, apArg2);
    return 1;
}
}   // namespace f4m_140cf4410

// @f4 0x140cf4430
namespace f4m_140cf4430 {
void FUN_14037f800();

int FUN_140cf4430()
{
    FUN_14037f800();
    return 1;
}
}   // namespace f4m_140cf4430

// @f4 0x140cf4460
namespace f4m_140cf4460 {
// src: PC_PDB_2019 0x140cf4460 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_140093a10(uint8_t*);

struct Flags140cf4460
{
    uint8_t pad0[0x20];
    volatile uint8_t flags;
};

static inline bool TestBit140cf4460(const uint8_t& v, int n) { return ((v >> n) & 1) != 0; }
static inline bool TestBitU140cf4460(const uint32_t& v, int n) { return ((v >> n) & 1) != 0; }

uint32_t FUN_140cf4460(uint64_t a0, uint8_t* a1)
{
    uint8_t* v0;
    uint64_t t0;
    uint8_t* r1;
    if (((uint64_t)a1 != (uint64_t)0)) {
        if ((*(uint64_t*)(a1 + 0xf0) != (uint64_t)0)) {
            bool set = (((Flags140cf4460*)((uint8_t*)*(uint64_t*)(a1 + 0xf0)))->flags & 1) != 0;
            if (set) {
                t0 = *(uint64_t*)(a1 + 0x100);
                r1 = FUN_140093a10((uint8_t*)t0);
                if (((uint64_t)r1 != (uint64_t)0)) {
                    if ((*(uint64_t*)(a1 + 0xe0) != (uint64_t)0)) {
                        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1 + 0xe0) + 0x1a) == (uint8_t)0x1b)) {
                            ((void (*)(uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x420))(a1, 0);
                            ((void (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x428))(a1);
                        }
                    }
                }
            }
        }
        v0 = a1;
    } else {
        v0 = 0;
    }
    return 1;
}
}   // namespace f4m_140cf4460

// @f4 0x140cf44d0
namespace f4m_140cf44d0 {
// src: PC_PDB_2019 0x140cf44d0 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_140093a10(uint8_t*);

struct Flags140cf44d0
{
    uint8_t pad0[0x20];
    volatile uint8_t flags;
};

uint32_t FUN_140cf44d0(uint8_t* a0)
{
    uint8_t* v0;
    uint64_t t0;
    uint8_t* r1;
    if (((uint64_t)a0 != (uint64_t)0)) {
        if ((*(uint64_t*)(a0 + 0xf0) != (uint64_t)0)) {
            bool set = (((Flags140cf44d0*)((uint8_t*)*(uint64_t*)(a0 + 0xf0)))->flags & 1) != 0;
            if (set) {
                t0 = *(uint64_t*)(a0 + 0x100);
                r1 = FUN_140093a10((uint8_t*)t0);
                if (((uint64_t)r1 != (uint64_t)0)) {
                    if ((*(uint64_t*)(a0 + 0xe0) != (uint64_t)0)) {
                        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0xe0) + 0x1a) == (uint8_t)0x1b)) {
                            ((void (*)(uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(a0) + 0x420))(a0, 0);
                            ((void (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(a0) + 0x428))(a0);
                        }
                    }
                }
            }
        }
        v0 = a0;
    } else {
        v0 = 0;
    }
    return 1;
}
}   // namespace f4m_140cf44d0

// @f4 0x140cf48b0
namespace f4m_140cf48b0 {
struct TimeHolder {
    uint8_t unknown000[0x50];
    FILETIME time;
};

int FUN_140cf48b0(TimeHolder* object, TimeHolder* other)
{
    FILETIME firstTime = object->time;
    FILETIME secondTime = other->time;
    return CompareFileTime(&firstTime, &secondTime);
}
}   // namespace f4m_140cf48b0

// @f4 0x140cf4900
namespace f4m_140cf4900 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140cf4900(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140cf4900

// @f4 0x140cf4980
namespace f4m_140cf4980 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cf4980(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cf4980

// @f4 0x140cf4a00
namespace f4m_140cf4a00 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cf4a00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cf4a00

// @f4 0x140cf4a80
namespace f4m_140cf4a80 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cf4a80(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cf4a80

// @f4 0x140cf4b00
namespace f4m_140cf4b00 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cf4b00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cf4b00

// @f4 0x140cf4b90
namespace f4m_140cf4b90 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140cf4b90(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140cf4b90

// @f4 0x140cf4bb0
namespace f4m_140cf4bb0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140cf4bb0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140cf4bb0

// @f4 0x140cf4c00
namespace f4m_140cf4c00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140cf4c00(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140cf4c00

// @f4 0x140cf4c50
namespace f4m_140cf4c50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140cf4c50(ManagedObject* const& object)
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
}   // namespace f4m_140cf4c50

// @f4 0x140cf4cb0
namespace f4m_140cf4cb0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140cf4cb0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140cf4cb0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140cf4cb0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140cf4cb0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140cf4cb0(void* context, Entry140cf4cb0** item)
{
    EntryManager140cf4cb0* manager = DAT_1458cd0a0;
    Entry140cf4cb0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140cf4cb0

// @f4 0x140cf4d00
namespace f4m_140cf4d00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140cf4d00(ManagedObject* const& object)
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
}   // namespace f4m_140cf4d00

// @f4 0x140cf4d60
namespace f4m_140cf4d60 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140cf4d60(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140cf4d60

// @f4 0x140cf4d80
namespace f4m_140cf4d80 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_140cf4d80(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_140cf4d80

// @f4 0x140cf4db0
namespace f4m_140cf4db0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140cf4db0(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140cf4db0

// @f4 0x140cf4dd0
namespace f4m_140cf4dd0 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* apManager, void* apArg);

bool FUN_140cf4dd0(void* apArg)
{
	FUN_140109b50(DAT_1458cf070, apArg);
	return true;
}
}   // namespace f4m_140cf4dd0

// @f4 0x140cf4ed0
namespace f4m_140cf4ed0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140cf4ed0: hash a 64-bit value with the supplied seed.
uint32_t FUN_140cf4ed0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140cf4ed0

// @f4 0x140cf4ef0
namespace f4m_140cf4ef0 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_140cf4ef0(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_140cf4ef0

// @f4 0x140cf4f10
namespace f4m_140cf4f10 {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_140cda780(Element* element);
void FUN_141b0f450(char* heap, int* state);
void FUN_141b0f2e0(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void FUN_140cf4f10(ElementList* list, bool freeStorage)
{
    for (Element* element : *list) {
        if (element) {
            FUN_140cda780(element);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, element, false);
        }
    }
    if (list->allocator.data) {
        if (freeStorage)
            list->allocator.Deallocate();
        list->base.size = 0;
    }
}
}   // namespace f4m_140cf4f10

// @f4 0x140cf4fe0
namespace f4m_140cf4fe0 {
extern void* FUN_141b41ed0(void* dst, const void* src);
extern void FUN_141b41e60(void* str);

struct FixedStr_140cf4fe0 {
    uint64_t data;
    __forceinline FixedStr_140cf4fe0& operator=(const FixedStr_140cf4fe0& o) {
        FUN_141b41ed0(this, &o);
        return *this;
    }
    __forceinline ~FixedStr_140cf4fe0() {
        FUN_141b41e60(this);
    }
};

struct ScatterEntry_140cf4fe0 {
    uint64_t key;
    FixedStr_140cf4fe0 value;
    ScatterEntry_140cf4fe0* next;

    __forceinline ~ScatterEntry_140cf4fe0() {
        next = 0;
    }
};

struct ExtractFunctor_140cf4fe0 {
    FixedStr_140cf4fe0* outValue;
};

struct ScatterTable_140cf4fe0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140cf4fe0* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_140cf4fe0* entries, uint32_t hash, const uint64_t* key, ExtractFunctor_140cf4fe0* pred);
};

// src: PC_PDB_2019 0x140cf4fe0
bool ScatterTable_140cf4fe0::ConditionalRemoveAt(ScatterEntry_140cf4fe0* entries, uint32_t hash, const uint64_t* key, ExtractFunctor_140cf4fe0* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_140cf4fe0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_140cf4fe0* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry_140cf4fe0* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_140cf4fe0();
                    } else {
                        cur->~ScatterEntry_140cf4fe0();
                        memcpy_s(cur, sizeof(ScatterEntry_140cf4fe0), next, sizeof(ScatterEntry_140cf4fe0));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140cf4fe0
