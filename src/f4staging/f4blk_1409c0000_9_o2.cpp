// src/f4staging/f4blk_1409c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x1409c9020
namespace f4m_1409c9020 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

class BGSPerk : public TESForm
{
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


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }
};

// src: PC_PDB_2019 (PerkRankData)
struct PerkRankData
{
    // src: reasoned name
    BGSPerk* pPerk;         // 00
    // src: reasoned name
    int8_t cRank;           // 08
};

// src: PC_PDB_2019 (ReferenceCountedPerk)
struct ReferenceCountedPerk
{
    // src: reasoned name
    BGSPerk* pPerk;         // 00
    // src: reasoned name
    uint32_t uiRefCount;    // 08
};

// src: PC_PDB_2019 (Perks)
class Perks
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    BSTArray<PerkRankData*>* pPerkRankA;                // 00
    BSTArray<BGSPerk*>* pPermanentPerksA;               // 08
    BSTArray<ReferenceCountedPerk>* pTemporaryPerksA;   // 10
};

// src: PC_PDB_2019 0x1409c9020
void Perks::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    {
        const uint32_t count = pPerkRankA ? pPerkRankA->size : 0;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (uint32_t i = 0; i < count; ++i) {
            PerkRankData* const& rank = (*pPerkRankA)[i];
            apSaveGameBuffer->SaveFormID(rank->pPerk, 0);
            apSaveGameBuffer->Write(rank->cRank);
        }
    }
    {
        const uint32_t count = pPermanentPerksA ? pPermanentPerksA->size : 0;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (uint32_t i = 0; i < count; ++i)
            apSaveGameBuffer->SaveFormID((*pPermanentPerksA)[i], 0);
    }
    {
        const uint32_t count = pTemporaryPerksA ? pTemporaryPerksA->size : 0;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (uint32_t i = 0; i < count; ++i) {
            const ReferenceCountedPerk& perk = (*pTemporaryPerksA)[i];
            apSaveGameBuffer->SaveFormID(perk.pPerk, 0);
            apSaveGameBuffer->Write(perk.uiRefCount);
        }
    }
}
}   // namespace f4m_1409c9020

// @f4 0x1409c9190
namespace f4m_1409c9190 {
// Loads three perk lists from a save stream: perks with a rank, plain perks, and perks with a value.

class BGSPerk : public TESForm {
};

struct PerkArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct PerkRankEntry {
    BGSPerk* perk;  // 00
    uint8_t rank;   // 08
};

struct PerkValueEntry {
    BGSPerk* perk;   // 00
    uint32_t value;  // 08
};

struct PerkLists {
    PerkArray* rankPerks;   // 00
    PerkArray* perks;       // 08
    PerkArray* valuePerks;  // 10
};

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, uint32_t* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void FUN_1409caea0(PerkArray* array, uint32_t count);
uint32_t FUN_140d06dc0(void* stream);
void FUN_140d06bc0(void* stream, uint32_t* formID);
void FUN_140d06e20(void* stream, void* dest, uint32_t size, uint32_t count);
TESForm* FUN_140152c90(uint32_t formID);

static inline void* HeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}


static inline void SetSize(PerkArray* array, uint32_t count)
{
    bool ok = true;
    if (count != array->size && count > array->capacity) {
        if (array->capacity == 0)
            ok = FUN_141b10ff0(array, count, 8);
        else
            ok = FUN_141b11070(array, count, array->size, 0, 0, 8);
    }
    if (ok)
        array->size = count;
}

static inline uint32_t ReadFormID(void* stream)
{
    uint32_t formID = 0;
    FUN_140d06bc0(stream, &formID);
    return formID;
}

static inline PerkRankEntry* NewEntry()
{
    PerkRankEntry* entry = (PerkRankEntry*)HeapAllocate(sizeof(PerkRankEntry));
    if (entry) {
        entry->perk = 0;
        entry->rank = 1;
    } else
        entry = 0;
    return entry;
}

void FUN_1409c9190(PerkLists* lists, void* stream)
{
    uint32_t count = FUN_140d06dc0(stream);
    if (count) {
        PerkArray* array = lists->rankPerks;
        if (!array) {
            array = (PerkArray*)HeapAllocate(sizeof(PerkArray));
            if (array) {
                FUN_141b10fd0(array);
                FUN_141b10d00(array);
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
                FUN_141b10d50(array, &functor, 0, 8);
            } else {
                array = 0;
            }
        }
        lists->rankPerks = array;
        SetSize(array, count);
        for (uint32_t i = 0; i < count; ++i) {
            PerkRankEntry** data = (PerkRankEntry**)lists->rankPerks->data;
            PerkRankEntry*& slot = data[i];
            PerkRankEntry* entry = NewEntry();
            slot = entry;
            uint32_t formID = ReadFormID(stream);
            entry->perk = dynamic_cast<BGSPerk*>(FUN_140152c90(formID));
            FUN_140d06e20(stream, &data[i]->rank, 1, 1);
        }
    }

    count = FUN_140d06dc0(stream);
    if (count) {
        PerkArray* array = lists->perks;
        if (!array) {
            array = (PerkArray*)HeapAllocate(sizeof(PerkArray));
            if (array) {
                FUN_141b10fd0(array);
                FUN_141b10d00(array);
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
                FUN_141b10d50(array, &functor, 0, 8);
            } else {
                array = 0;
            }
        }
        lists->perks = array;
        SetSize(array, count);
        for (uint32_t i = 0; i < count; ++i) {
            BGSPerk** data = (BGSPerk**)lists->perks->data;
            BGSPerk*& slot = data[i];
            uint32_t formID = ReadFormID(stream);
            slot = dynamic_cast<BGSPerk*>(FUN_140152c90(formID));
        }
    }

    count = FUN_140d06dc0(stream);
    if (count) {
        PerkArray* array = lists->valuePerks;
        if (!array) {
            array = (PerkArray*)HeapAllocate(sizeof(PerkArray));
            if (array) {
                FUN_141b10fd0(array);
                FUN_141b10d00(array);
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
                FUN_141b10d50(array, &functor, 0, 0x10);
            } else {
                array = 0;
            }
        }
        lists->valuePerks = array;
        FUN_1409caea0(array, count);
        for (uint32_t i = 0; i < count; ++i) {
            PerkValueEntry* data = (PerkValueEntry*)lists->valuePerks->data;
            PerkValueEntry& e = data[i];
            uint32_t formID = ReadFormID(stream);
            e.perk = dynamic_cast<BGSPerk*>(FUN_140152c90(formID));
            FUN_140d06e20(stream, &e.value, 4, 4);
        }
    }
}
}   // namespace f4m_1409c9190

// @f4 0x1409c95d0
namespace f4m_1409c95d0 {
// src: PC_PDB_2019 0x1409c95d0

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

static inline void* HeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { return !size ? 0 : (T*)this->data; }
    T* end() { return !size ? 0 : (T*)this->data + size; }

    uint32_t Find(const T& aItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i) {
            if (static_cast<const T*>(this->data)[i] == aItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    __forceinline void push_back(T aItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != (uint32_t)-1)
            new (&static_cast<T*>(this->data)[index]) T(aItem);
    }
};

class Actor;
class BGSPerk;

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class PerkRankData {
public:
    PerkRankData() : pPerk(0), cCurrentRank(1) {}

    BGSPerk* pPerk;
    uint8_t cCurrentRank;
};

class PerkRankVisitor {
public:
    virtual BSContainer::ForEachResult operator()(PerkRankData* apEntry) = 0;
};

class BGSPerk {
public:
    class AddPerkVisitor : public PerkRankVisitor {
    public:
        AddPerkVisitor(Actor* apActor, BGSPerk* apPerk, uint8_t acRank) : pActor(apActor), pPerk(apPerk), cRank(acRank), bFound(false) {}
        BSContainer::ForEachResult operator()(PerkRankData* apEntry);

        Actor* pActor;
        BGSPerk* pPerk;
        uint8_t cRank;
        bool bFound;
    };

    char pad00[0x5a];
    uint8_t cNumRanks;
};

class Actor {
public:
    uint8_t GetPerkRank(const BGSPerk* apPerk);
};

class TaskQueueInterface {
public:
    void QueueApplyPerk(Actor* apActor, BGSPerk* apPerk, uint8_t acOldRank, uint8_t acNewRank);
};

extern TaskQueueInterface* DAT_145ac64f0;

typedef BSTArray<PerkRankData*, BSTArrayHeapAllocator> PerkRankArray;
PerkRankArray* FUN_1409c9b70(PerkRankArray* apArray, uint32_t auiCount);

class Perks {
public:
    bool AddPerkImpl(Actor& arOwner, BGSPerk* apPerk, unsigned char acRank);

    void ForEachPerkRank(PerkRankVisitor& arVisitor)
    {
        if (pPerkRanks) {
            for (PerkRankData* pEntry : *pPerkRanks) {
                if (arVisitor(pEntry) != BSContainer::kContinue)
                    break;
            }
        }
    }

    PerkRankArray* pPerkRanks;
    void* pad08;
    void* pad10;
};

bool Perks::AddPerkImpl(Actor& arOwner, BGSPerk* apPerk, unsigned char acRank)
{
    if (apPerk) {
        if (!acRank)
            acRank = arOwner.GetPerkRank(apPerk) + 1;
        if (apPerk->cNumRanks >= acRank) {
            BGSPerk::AddPerkVisitor visitor(&arOwner, apPerk, acRank);
    ForEachPerkRank(visitor);
    if (visitor.bFound)
        return false;
    PerkRankData* pData = new (HeapAllocate(sizeof(PerkRankData))) PerkRankData();
    pData->pPerk = apPerk;
    uint8_t cMax = apPerk->cNumRanks;
        pData->cCurrentRank = acRank < cMax ? acRank : cMax;
    if (!pPerkRanks || pPerkRanks->Find(pData) == (uint32_t)-1) {
        pPerkRanks = FUN_1409c9b70(pPerkRanks, 4);
        pPerkRanks->push_back(pData);
    }
    DAT_145ac64f0->QueueApplyPerk(&arOwner, apPerk, 0, acRank);
    return true;
        }
    }
    return false;
}
}   // namespace f4m_1409c95d0

// @f4 0x1409c97f0
namespace f4m_1409c97f0 {
class Actor;
struct PerkRankData;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(T* apEntry) : pEntry(apEntry) {}
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? static_cast<T*>(0) : static_cast<T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? static_cast<T*>(0) : static_cast<T*>(data) + size); }
};

// Visits the perk rank entries of an actor.
class PerkRankVisitor
{
public:
    virtual BSContainer::ForEachResult operator()(PerkRankData* apRankData) = 0;
};

inline void VisitPerkRanks(const BSTArray<PerkRankData*>& arRanks, PerkRankVisitor& arVisitor)
{
    for (PerkRankData* pRankData : arRanks)
    {
        if (arVisitor(pRankData) != BSContainer::kContinue)
            break;
    }
}

class BGSPerk
{
public:
    // Finds the rank entry that belongs to one perk.
    class FindPerkInRanksVisitor : public PerkRankVisitor
    {
    public:
        explicit FindPerkInRanksVisitor(BGSPerk* apPerk) : pPerk(apPerk), pFound(0) {}

        virtual BSContainer::ForEachResult operator()(PerkRankData* apRankData);

        BGSPerk* pPerk;
        PerkRankData* pFound;
    };

    void RemovePerk(Actor* apActor);
};

class Actor
{
public:
    void ResetCachedValuesForPerk();
};

void FUN_1409ca1b0(BSTArray<PerkRankData*>& arArray, PerkRankData* const& arValue);

class Perks
{
public:
    void RemovePerkImpl(Actor& arOwner, BGSPerk* apPerk);

    BSTArray<PerkRankData*>* pPerkRankA;
    void* pPermanentPerksA;
    void* pTemporaryPerksA;
};

// src: PC_PDB_2019 0x1409c97f0
void Perks::RemovePerkImpl(Actor& arOwner, BGSPerk* apPerk)
{
    if (apPerk && pPerkRankA)
    {
        BGSPerk::FindPerkInRanksVisitor kFinder(apPerk);
        VisitPerkRanks(*pPerkRankA, kFinder);
        PerkRankData* pRankData = kFinder.pFound;
        if (pRankData)
        {
            apPerk->RemovePerk(&arOwner);
            FUN_1409ca1b0(*pPerkRankA, pRankData);
            arOwner.ResetCachedValuesForPerk();
        }
    }
}
}   // namespace f4m_1409c97f0

// @f4 0x1409c98c0
namespace f4m_1409c98c0 {
bool FUN_1409c98c0(void** slot, void* value)
{
    return *slot == value;
}
}   // namespace f4m_1409c98c0

// @f4 0x1409c98d0
namespace f4m_1409c98d0 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& FUN_1409c98d0(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::FUN_1409c98d0(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_1409c98d0

// @f4 0x1409c98e0
namespace f4m_1409c98e0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409c98e0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409c98e0

// @f4 0x1409c9960
namespace f4m_1409c9960 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409c9960(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409c9960

// @f4 0x1409c99f0
namespace f4m_1409c99f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1409c99f0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409c99f0

// @f4 0x1409c9a10
namespace f4m_1409c9a10 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409c9a10(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409c9a10

// @f4 0x1409c9a60
namespace f4m_1409c9a60 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409c9a60 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409c9a60 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409c9a60* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1409c9a60* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1409c9a60(void* context, Entry1409c9a60** item)
{
    EntryManager1409c9a60* manager = DAT_1438ccfd0;
    Entry1409c9a60* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409c9a60

// @f4 0x1409c9ab0
namespace f4m_1409c9ab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409c9ab0(ManagedObject* const& object)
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
}   // namespace f4m_1409c9ab0

// @f4 0x1409c9b10
namespace f4m_1409c9b10 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
};



unsigned int FUN_1409c9b10(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = auiArg1;
	v1->u8 = 1;
	}
	}
	return r0;
}
}   // namespace f4m_1409c9b10

// @f4 0x1409c9b70
namespace f4m_1409c9b70 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_1409ca250(unsigned __int64, unsigned int);

unsigned __int64 FUN_1409c9b70(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	if (!auiArg0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x18, 0, false);
	if (r1)
	{
	return FUN_1409ca250(r1, (unsigned int)auiArg1);

	}
	return r1;
	}
	return auiArg0;
}
}   // namespace f4m_1409c9b70

// @f4 0x1409c9be0
namespace f4m_1409c9be0 {
// Global registry object and its initialization flag (named from the call pattern).
extern char DAT_1438cc980;
extern int  DAT_1438cce00;

extern void  FUN_141b0f450(void* registry, int* flag);
extern void* FUN_141b0efd0(void* registry, uint32_t size, int a, int b);
extern void* FUN_1409ca2b0(void* object, int value);

// src: reasoned name — return the given object, or look one up in the global registry.
void* GetOrCreateTypeHandler(void* existing, int value) {
    if (!existing) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* found = FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, 0);
        if (found)
            return FUN_1409ca2b0(found, value);
        return nullptr;
    }
    return existing;
}
}   // namespace f4m_1409c9be0

// @f4 0x1409c9c50
namespace f4m_1409c9c50 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_1409ca310(unsigned __int64, unsigned int);

unsigned __int64 FUN_1409c9c50(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	if (!auiArg0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x18, 0, false);
	if (r1)
	{
	return FUN_1409ca310(r1, (unsigned int)auiArg1);

	}
	return r1;
	}
	return auiArg0;
}
}   // namespace f4m_1409c9c50

// @f4 0x1409c9d50
namespace f4m_1409c9d50 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_1409c9d50(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1409c9d50

// @f4 0x1409c9da0
namespace f4m_1409c9da0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_1409c9da0(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1409c9da0

// @f4 0x1409c9df0
namespace f4m_1409c9df0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_1409c9df0(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1409c9df0

// @f4 0x1409c9e40
namespace f4m_1409c9e40 {
struct KeyedEntry
{
    const void* key;
    void* value;
};

struct KeyedArray
{
    const KeyedEntry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

typedef bool (*EntryMatches)(const KeyedEntry* entry, const void* key);

uint32_t FUN_1409c9e40(const KeyedArray* array, const void* const& key, uint32_t start, EntryMatches matches)
{
    uint32_t found = UINT32_MAX;
    const uint32_t count = array->count;
    for (uint32_t index = start; index < count && found == UINT32_MAX; ++index)
    {
        if (matches(&array->entries[index], key))
        {
            found = index;
        }
    }
    return found;
}
}   // namespace f4m_1409c9e40

// @f4 0x1409c9f10
namespace f4m_1409c9f10 {
struct VisitEntry;

struct EntryVisitor {
    virtual int Visit(VisitEntry* entry);
};

struct VisitArray {
    VisitEntry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

int FUN_1409c9f10(const VisitArray* array, EntryVisitor* visitor)
{
    VisitEntry** end = 0;
    VisitEntry** entry = end;
    if (array->count)
        entry = array->entries;
    if (array->count)
        end = array->entries + array->count;

    int result = 1;
    for (; entry != end; ++entry) {
        const int status = visitor->Visit(*entry);
        result = status;
        if (status != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409c9f10

// @f4 0x1409c9ff0
namespace f4m_1409c9ff0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_1409c9ff0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1409c9ff0
