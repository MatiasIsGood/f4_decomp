// src/f4staging/f4blk_140490000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <intrin.h>
#include <limits.h>
#include <math.h>

// @f4 0x140496060
namespace f4m_140496060 {
struct Object_140496060
{
    char pad00[0x10];
    uint32_t flags;             // 0x10
};

struct Results_140496060
{
    char pad00[0x38];
    uint32_t count;             // 0x38
};

float FUN_14040f5b0(Object_140496060* object, const void* position);
Object_140496060** FUN_14024b470(Results_140496060* results);

struct Owner_140496060
{
    char pad00[0x148];
    Object_140496060** data;    // 0x148
    uint32_t capacity;          // 0x150
    uint32_t pad154;
    uint32_t size;              // 0x158

    Object_140496060** begin() { return size == 0 ? 0 : data; }
    Object_140496060** end() { return size == 0 ? 0 : data + size; }

    int FUN_140496060(const void* position, float radius, Results_140496060* results);
};

int Owner_140496060::FUN_140496060(const void* position, float radius, Results_140496060* results)
{
    float radiusSquared = radius * radius;
    Object_140496060** it = begin();
    Object_140496060** last = end();
    for (; it != last; ++it)
    {
        Object_140496060* object = *it;
        if ((uint8_t)(object->flags >> 11) & 1)
            continue;
        if (FUN_14040f5b0(object, position) > radiusSquared)
            continue;
        Object_140496060** slot = FUN_14024b470(results);
        if (slot)
            *slot = object;
    }
    return results->count;
}
}   // namespace f4m_140496060

// @f4 0x140496120
namespace f4m_140496120 {
class TESObjectREFR;
template<int, int> class BSUntypedPointerHandle;
template<class, class> class BSPointerHandle;
template<class, class> class BSTArray;
typedef BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> >, BSTArrayHeapAllocator> MarkerArray;
class TESObjectCELL { public: void AddMapMarkersToList(MarkerArray&); };
class TESWorldSpace {
    char worldHeader[0x70];
    TESObjectCELL* cell;
    char cellData[0x12];
    unsigned char parentFlags;
    char worldData[0xfd];
    TESWorldSpace* parent;
    TESWorldSpace* mapParent() const {
        if (parent && !(parentFlags & 4)) return 0;
        return parent;
    }
public:
    void BuildMapMarkerList(MarkerArray&, bool);
};
struct WorldIterator {
    TESWorldSpace** current;
    explicit WorldIterator(TESWorldSpace** ptr) : current(ptr) {}
    TESWorldSpace* operator*() const { return *current; }
    void operator++() { ++current; }
    bool operator!=(WorldIterator other) const { return current != other.current; }
};
struct WorldArray {
    TESWorldSpace** data;
    unsigned capacity, flags, size;
    WorldIterator begin() const { if (!size) return WorldIterator(0); return WorldIterator(data); }
    WorldIterator end() const { return WorldIterator(!size ? 0 : data + size); }
};
struct DataHandler { char otherForms[0x758]; WorldArray worlds; };
extern DataHandler* DAT_1458cf080;
// src: PC_PDB_2019 0x140496120
void TESWorldSpace::BuildMapMarkerList(MarkerArray& output, bool localOnly) {
    if (mapParent() && !localOnly) {
        mapParent()->BuildMapMarkerList(output, false);
        return;
    }
    if (cell) cell->AddMapMarkersToList(output);
    if (!localOnly) {
        const WorldArray& worlds = DAT_1458cf080->worlds;
        for (WorldIterator it = worlds.begin(), end = worlds.end(); it != end; ++it) {
            TESWorldSpace* world = *it;
            if (world && world->mapParent() == this && world->cell)
                world->cell->AddMapMarkersToList(output);
        }
    }
}
}   // namespace f4m_140496120

// @f4 0x140496220
namespace f4m_140496220 {
class TESObjectREFR;
template<int, int> class BSUntypedPointerHandle;
template<class, class> class BSPointerHandle;
template<class> class BSScrapArray;
typedef BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > > MarkerArray;
class TESObjectCELL { public: void AddMapMarkersToList(MarkerArray&); };
class TESWorldSpace {
    char worldHeader[0x70];
    TESObjectCELL* cell;
    char cellData[0x12];
    unsigned char parentFlags;
    char worldData[0xfd];
    TESWorldSpace* parent;
    TESWorldSpace* mapParent() const {
        if (parent && !(parentFlags & 4)) return 0;
        return parent;
    }
public:
    void BuildMapMarkerList(MarkerArray&, bool);
};
struct WorldIterator {
    TESWorldSpace** current;
    explicit WorldIterator(TESWorldSpace** ptr) : current(ptr) {}
    TESWorldSpace* operator*() const { return *current; }
    void operator++() { ++current; }
    bool operator!=(WorldIterator other) const { return current != other.current; }
};
struct WorldArray {
    TESWorldSpace** data;
    unsigned capacity, flags, size;
    WorldIterator begin() const { if (!size) return WorldIterator(0); return WorldIterator(data); }
    WorldIterator end() const { return WorldIterator(!size ? 0 : data + size); }
};
struct DataHandler { char otherForms[0x758]; WorldArray worlds; };
extern DataHandler* DAT_1458cf080;
// src: PC_PDB_2019 0x140496220
void TESWorldSpace::BuildMapMarkerList(MarkerArray& output, bool localOnly) {
    if (mapParent() && !localOnly) {
        mapParent()->BuildMapMarkerList(output, false);
        return;
    }
    if (cell) cell->AddMapMarkersToList(output);
    if (!localOnly) {
        const WorldArray& worlds = DAT_1458cf080->worlds;
        for (WorldIterator it = worlds.begin(), end = worlds.end(); it != end; ++it) {
            TESWorldSpace* world = *it;
            if (world && world->mapParent() == this && world->cell)
                world->cell->AddMapMarkersToList(output);
        }
    }
}
}   // namespace f4m_140496220

// @f4 0x140496360
namespace f4m_140496360 {
// Looks up the entry for a world position's 4096-unit cell in a hash map keyed by packed cell coordinates,
// falling back to FUN_140493890 when the cell has no entry.

extern const float DAT_142c48d60;  // 1.0f

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct CellMapEntry
{
	uint32_t key;          // 00
	void* value;           // 08
	CellMapEntry* next;    // 10
};

struct CellMapOwner
{
	void* FUN_140493890();
	void* FUN_140496360(const float* a_pos);

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint32_t unk118;         // 118
	uint32_t unk11C;         // 11C
	uint32_t unk120;         // 120
	uint32_t capacity;       // 124
	uint32_t freeCount;      // 128
	uint32_t freeOffset;     // 12C
	CellMapEntry* eolPtr;    // 130
	uint64_t unk138;         // 138
	CellMapEntry* entries;   // 140
};

static inline int FloorToInt(float a_value)
{
	float truncated = (float)(int)a_value;
	if (!(a_value - truncated >= 0.0f))
		truncated -= DAT_142c48d60;
	return (int)truncated;
}

void* CellMapOwner::FUN_140496360(const float* a_pos)
{
	int cellX = FloorToInt(a_pos[0]) >> 12;
	int cellY = FloorToInt(a_pos[1]) >> 12;
	uint32_t key = (uint32_t)(cellX << 16) | (uint16_t)cellY;

	uint32_t hash;
	FUN_141b107a0(&hash, key, 0);

	CellMapEntry* result = 0;
	if (entries) {
		CellMapEntry* entry = &entries[hash & (capacity - 1)];
		if (entry && entry->next) {
			do {
				if (entry->key == key) {
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != eolPtr);
		}
	}

	void* value;
	bool found = result != 0;
	if (found)
		value = result->value;
	if (found && value)
		return value;
	return FUN_140493890();
}
}   // namespace f4m_140496360

// @f4 0x140496450
namespace f4m_140496450 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == this->m_sentinel) {
                            if (prev)
                                prev->next = this->m_sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != this->m_sentinel);
            }
        }
    }
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class BGSLocation;

typedef BSTScatterTableTraits<uint32_t, BGSLocation*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint32_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BGSLocation*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    LocationMapTraits;

// src: PC_PDB_2019 (BSTHashMap<uint32_t, BGSLocation*, BSTDefaultScatterTable>; layout from the code)
struct LocationHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<LocationMapTraits> m_table;     // 08
};

// src: PC_PDB_2019
class TESWorldSpace
{
public:
    void SetLocationForCellKey(uint32_t auiKey, BGSLocation* apLoc);

    uint8_t pad000[0x118];
    LocationHashMap LocationMap;                    // 118
};

// src: PC_PDB_2019 0x140496450
void TESWorldSpace::SetLocationForCellKey(uint32_t auiKey, BGSLocation* apLoc)
{
    FormTypeScope scope(0x68);
    if (apLoc)
        LocationMap.m_table.SetAt(auiKey, apLoc);
    else
        LocationMap.m_table.Remove(auiKey);
    scope.Restore();
}
}   // namespace f4m_140496450

// @f4 0x1404965f0
namespace f4m_1404965f0 {
class BGSLocation;
class TESForm;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;

class ExtraDataList {
public:
    TESForm* GetStartingWorldOrCell() throw();
    void SetStartingWorldOrCellForRef(TESObjectREFR* apRef) throw();
};

class TESObjectCELL {
public:
    char form[64];
    unsigned short cCellFlags;
    char pad42[2];
    unsigned char cCellState;
    char pad45[131];
    TESWorldSpace* pWorldSpace;
    bool IsInterior() const { return (cCellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : pWorldSpace; }
    void RemoveReference(TESObjectREFR* apRef) throw();
    void AddReference(TESObjectREFR* apRef, bool abOnTop) throw();
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount() {
        if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0) DeleteThis();
    }
    long uiRefCount;
};

struct ReferenceMethods {
    void* formOperations[13];
    bool (*AddChange)(TESObjectREFR*, unsigned);
    void* refOperations[176];
    TESObjectCELL* (*GetSaveParentCell)(TESObjectREFR*);
};

class TESObjectREFR {
public:
    ReferenceMethods* methods;
    char pad08[18];
    unsigned char formType;
    char pad1b[5];
    BSHandleRefObject handleRef;
    char pad30[136];
    TESObjectCELL* parentCell;
    char data[48];
    void* loadedData;
    void* inventoryList;
    ExtraDataList* extraList;

    void IncRefCount() { handleRef.IncRefCount(); }
    void DecRefCount() { handleRef.DecRefCount(); }
    BGSLocation* GetCurrentLocation() const throw();
    void EnsureStartingPosition() throw();
    TESWorldSpace* GetWorldspace() throw();
    void RegisterWithPrecomputedVisibility() const throw();
};

extern bool FUN_1403f4da0(const TESObjectREFR* self) throw();

class BGSLargeRefData {
public:
    static bool IsLargeRef(TESObjectREFR* apRef) throw();
};

template <class T> class NiPointer {
public:
    NiPointer(T* apObject) : m_pObject(apObject) {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject) m_pObject->DecRefCount();
    }
    T* m_pObject;
};

namespace TESObjectREFR_Events {
void SendActorLocationChange(const NiPointer<TESObjectREFR>& ahRef, BGSLocation* apOldLoc, BGSLocation* apNewLoc) throw();
}

class TESWorldSpace {
public:
    char form[112];
    TESObjectCELL* pPersistentCell;
    TESObjectCELL* GetSkyCell() throw();
    void AddPersistentRef(TESObjectREFR* apRef) throw();
    void AddToSky(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x1404965f0
void TESWorldSpace::AddToSky(TESObjectREFR* apRef) {
    if (!apRef) return;
    TESObjectCELL* pSkyCell = GetSkyCell();
    if (!pSkyCell) return;

    TESObjectREFR* pActor = apRef->formType == 0x41 ? apRef : 0;
    BGSLocation* pOldLoc = pActor ? pActor->GetCurrentLocation() : 0;

    apRef->EnsureStartingPosition();
    if (!apRef->extraList->GetStartingWorldOrCell())
        apRef->extraList->SetStartingWorldOrCellForRef(apRef);

    bool bPersistent = FUN_1403f4da0(apRef);
    TESWorldSpace* pOldWorld = 0;
    if (bPersistent) {
        TESObjectCELL* pCell = apRef->methods->GetSaveParentCell(apRef);
        if (pCell) pOldWorld = pCell->GetWorldSpace();
    }
    if (!pOldWorld) pOldWorld = apRef->GetWorldspace();

    if (bPersistent && pOldWorld && pOldWorld != this && pOldWorld->pPersistentCell)
        pOldWorld->pPersistentCell->RemoveReference(apRef);

    TESObjectCELL* pParentCell = apRef->parentCell;
    pSkyCell->AddReference(apRef, false);
    if (!pParentCell || pParentCell->cCellState != 8)
        apRef->RegisterWithPrecomputedVisibility();

    if (!BGSLargeRefData::IsLargeRef(apRef))
        apRef->methods->AddChange(apRef, 8);

    if (bPersistent && pOldWorld != this && pOldWorld)
        AddPersistentRef(apRef);

    if (pActor) {
        BGSLocation* pNewLoc = pActor->GetCurrentLocation();
        if (pNewLoc != pOldLoc) {
            NiPointer<TESObjectREFR> spref(apRef);
            TESObjectREFR_Events::SendActorLocationChange(spref, pOldLoc, pNewLoc);
        }
    }
}
}   // namespace f4m_1404965f0

// @f4 0x1404967c0
namespace f4m_1404967c0 {
class Counted_1404967c0
{
public:
    virtual void v00();
    virtual void Destroy() throw();
    volatile long refCount;     // 0x08 (0x28 in the form)
};

struct Form_1404967c0
{
    char pad00[0x1a];
    uint8_t type;               // 0x1a
    char pad1b[5];
    Counted_1404967c0 counted;  // 0x20 (refCount lands at 0x28)
};

struct Obj_1404967c0;
struct Self_1404967c0;

Obj_1404967c0* FUN_1404968a0(Self_1404967c0* self) throw();
void FUN_1403b6420(Obj_1404967c0* obj, Form_1404967c0* form) throw();
void FUN_14040d170(Form_1404967c0* form, int flags, Self_1404967c0* self) throw();
void* FUN_14040eff0(Form_1404967c0* form) throw();
void FUN_140d74b70(Form_1404967c0* form) throw();

struct FormPtr_1404967c0
{
    explicit FormPtr_1404967c0(Form_1404967c0* f) throw() : form(f)
    {
        if (form)
            _InterlockedIncrement(&form->counted.refCount);
    }
    ~FormPtr_1404967c0() throw()
    {
        Form_1404967c0* f = form;
        if (f)
        {
            Counted_1404967c0* c = &f->counted;
            if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
                c->Destroy();
        }
    }

    Form_1404967c0* form;
};

void FUN_140434c70(FormPtr_1404967c0* ptr, void* from, void* to) throw();

void FUN_1404967c0(Self_1404967c0* self, Form_1404967c0* form)
{
    if (!form)
        return;
    Obj_1404967c0* obj = FUN_1404968a0(self);
    if (!obj)
        return;
    Form_1404967c0* typed = 0;
    if (form->type == 0x41)
        typed = form;
    void* before = 0;
    if (typed)
        before = FUN_14040eff0(typed);
    FUN_1403b6420(obj, form);
    FUN_14040d170(form, 0, self);
    if (typed)
    {
        FUN_140d74b70(typed);
        void* after = FUN_14040eff0(typed);
        if (after != before)
        {
            FormPtr_1404967c0 ptr(form);
            FUN_140434c70(&ptr, before, after);
        }
    }
}
}   // namespace f4m_1404967c0

// @f4 0x1404969b0
namespace f4m_1404969b0 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A cell.  src: RTTI
class TESObjectCELL {
public:
    // TESObjectCELL::AssignPersistentRefsToCell  // src: modding community (Buffout 4 PDB)
    void FUN_1403ba0d0(TESObjectCELL* cell);
};

// A worldspace.  src: RTTI
class TESWorldSpace {
public:
    // TESWorldSpace::GetSkyCell  // src: modding community (Buffout 4 PDB)
    TESObjectCELL* FUN_1404968a0();
    // TESWorldSpace::PutAllFullLODRefsInSky  // src: modding community (Buffout 4 PDB)
    static void PutAllFullLODRefsInSky();

    uint8_t pad000[0x1a];
    uint8_t formType;  // src: modding community (TESForm, +0x1a)
    uint8_t pad01b[0x55];
    TESObjectCELL* persistentCell;  // src: reasoned (+0x70)
};

// Holds every form the game loaded.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TESDataHandler {
    uint8_t pad000[0x758];  // src: reasoned (the worldspaces start at +0x758)
    PointerArray<TESWorldSpace> worldSpaces;
};

// The data handler.  src: reasoned
extern TESDataHandler* DAT_1458cf080;

// Moves the persistent references of every worldspace into its sky cell.
void TESWorldSpace::PutAllFullLODRefsInSky()
{
    for (TESWorldSpace* worldSpace : DAT_1458cf080->worldSpaces) {
        if (worldSpace && worldSpace->formType == 0x4a) {
            TESObjectCELL* cell = worldSpace->persistentCell;
            if (cell) {
                cell->FUN_1403ba0d0(worldSpace->FUN_1404968a0());
            }
        }
    }
}
}   // namespace f4m_1404969b0

// @f4 0x140496df0
namespace f4m_140496df0 {
struct TESWorldSpace;
struct TESRegion {
  char formHeader[0x10];
  unsigned flags;
  char regionState[0x30 - 0x14];
  TESWorldSpace *worldSpace;
  bool flag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
  float FUN_14028b890() const;
  float FUN_14028b950() const;
  float FUN_14028b8f0() const;
  float FUN_14028b9b0() const;
};
struct RegionLink {
  TESRegion *region;
  RegionLink *next;
};
struct TESRegionList : RegionLink {
  virtual ~TESRegionList();
};
struct TESDataHandler {
  char loadedForms[0xf50];
  TESRegionList *regions;
};
extern TESDataHandler *DAT_1458cf080;
static int cellCoordinate(float world) {
  float whole = float(int(world));
  if (!(world - whole >= 0))
    whole -= 1.0f;
  return int(whole) >> 12;
}
struct NiPoint2 {
  float x, y;
};
struct TESWorldSpace {
  char worldData[0x1d8];
  NiPoint2 minimumCoords, maximumCoords;
  void FUN_140496df0(short &, short &, short &, short &, bool, int) const;
};
void TESWorldSpace::FUN_140496df0(short &minX, short &minY, short &maxX,
                                  short &maxY, bool useRegions,
                                  int requested) const {
  minX = short(cellCoordinate(minimumCoords.x));
  minY = short(cellCoordinate(minimumCoords.y));
  maxX = short(cellCoordinate(maximumCoords.x));
  maxY = short(cellCoordinate(maximumCoords.y));
  if (useRegions) {
    int margin = 10;
    if (requested != INT_MAX)
      margin = requested;
    bool first = true;
    TESRegionList *entry = DAT_1458cf080->regions;
    while (entry) {
      TESRegion *region = entry->region;
      RegionLink *const &link = entry->next;
      if (!region)
        break;
      TESRegionList *next;
      if (link)
        next = static_cast<TESRegionList *>(link);
      else
        next = 0;
      entry = next;
      if (region->flag(6) && !region->flag(5) && region->worldSpace == this) {
        if (first) {
          minX = short(cellCoordinate(region->FUN_14028b890()) - margin);
          minY = short(cellCoordinate(region->FUN_14028b950()) - margin);
          maxX = short(cellCoordinate(region->FUN_14028b8f0()) + margin);
          maxY = short(cellCoordinate(region->FUN_14028b9b0()) + margin);
          first = false;
        } else {
          int x0 = cellCoordinate(region->FUN_14028b890()) - margin;
          minX = short(minX < x0 ? minX : x0);
          int y0 = cellCoordinate(region->FUN_14028b950()) - margin;
          minY = short(minY < y0 ? minY : y0);
          int x1 = cellCoordinate(region->FUN_14028b8f0()) + margin;
          maxX = short(maxX > x1 ? maxX : x1);
          int y1 = cellCoordinate(region->FUN_14028b9b0()) + margin;
          maxY = short(maxY > y1 ? maxY : y1);
        }
      }
    }
  }
}
}   // namespace f4m_140496df0
