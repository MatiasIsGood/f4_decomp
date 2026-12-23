// src/f4staging/f4blk_1403d0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1403da060
namespace f4m_1403da060 {
struct RefCounted_1403da060
{
    virtual void unk00();
    virtual void unk08();

    uint32_t refCount;
    uint32_t unk0c;
};

struct Slot_1403da060
{
    RefCounted_1403da060* object;
    uint64_t unk08;
};

struct SlotArray_1403da060
{
    uint64_t unk00;
    Slot_1403da060* slots;
};

void FUN_1403da060(SlotArray_1403da060* array, uint32_t first, uint32_t count)
{
    Slot_1403da060* slot = &array->slots[first];
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCounted_1403da060* object = slot->object;
        if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
            object->unk08();
        ++slot;
    }
}
}   // namespace f4m_1403da060

// @f4 0x1403da0b0
namespace f4m_1403da0b0 {
// MSVC recognizes this name as an intrinsic; declare it explicitly so the
// translation unit builds without pulling in a platform header.
extern "C" long _InterlockedDecrement(volatile long* addend);

// Refcounted target: vtable pointer at +0, refcount at +8.
struct RefTarget {
    virtual void vfn0() = 0;
    virtual void vfn1() = 0;
    volatile long refCount;   // +8
};

struct Element {
    RefTarget* target;   // +0
    uint64_t unk08;
    uint64_t unk10;
};

struct Holder {
    Element* data;   // +0
};

// Releases the refcounted target held by each element in a range.
void FUN_1403da0b0(Holder* self, uint32_t start, uint32_t count)
{
    Element* elem = self->data + start;
    for (uint32_t i = 0; i < count; ++i) {
        RefTarget* p = elem->target;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0)
                p->vfn1();
        }
        ++elem;
    }
}
}   // namespace f4m_1403da0b0

// @f4 0x1403da120
namespace f4m_1403da120 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1403da120(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1403da120

// @f4 0x1403da170
namespace f4m_1403da170 {
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    uint32_t refCount;
};

struct TESObjectREFR
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;
};

struct RefPointerArray
{
    TESObjectREFR** data;
};

void FUN_1403da170(RefPointerArray* array, uint32_t start, uint32_t count)
{
    TESObjectREFR** entry = array->data + start;
    for (uint32_t i = 0; i < count; ++i)
    {
        TESObjectREFR* ref = entry[i];
        if (ref)
        {
            BSHandleRefObject* obj = &ref->handleRefObject;
            if ((_InterlockedDecrement((long*)&obj->refCount) & 0x3FF) == 0)
                obj->DeleteThis();
        }
    }
}
}   // namespace f4m_1403da170

// @f4 0x1403da640
namespace f4m_1403da640 {
// FUN_1403da640: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1403da640
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1403d0540(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner_1403da640
{
	void*           vtbl;   // 00
	Table_1403da640 table;  // 08

	void FUN_1403da640(const uint32_t& a_key, void* a_value);
};
void Owner_1403da640::FUN_1403da640(const uint32_t& a_key, void* a_value)
{
	Table_1403da640* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	t->FUN_1403d0540(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1403da640

// @f4 0x1403da6a0
namespace f4m_1403da6a0 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_1403d0400(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_1403d0400(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_1403da6a0(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1403da6a0

// @f4 0x1403da7a0
namespace f4m_1403da7a0 {
// FUN_1403da7a0: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1403da7a0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1403d04a0(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner_1403da7a0
{
	void*           vtbl;   // 00
	Table_1403da7a0 table;  // 08

	void FUN_1403da7a0(const uint32_t& a_key, void* a_value);
};
void Owner_1403da7a0::FUN_1403da7a0(const uint32_t& a_key, void* a_value)
{
	Table_1403da7a0* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	t->FUN_1403d04a0(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1403da7a0

// @f4 0x1403da800
namespace f4m_1403da800 {
// One slot of a hash table keyed by a 32-bit id.
struct IDHashEntry {
    uint32_t key;
    void* value;
    IDHashEntry* next;
};

// The header of that hash table.
struct IDHashTable {
    uint32_t pad;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    IDHashEntry* sentinel;
};

// src: reasoned name: finds the entry for key in the chain its hash selects
IDHashEntry* IDHashTableFind(IDHashTable* table, IDHashEntry* entries, uint32_t hash, const uint32_t* key)
{
    IDHashEntry* result = 0;
    if (entries) {
        IDHashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1403da800

// @f4 0x1403da860
namespace f4m_1403da860 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1403da860(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1403da860(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1403da860

// @f4 0x1403da8c0
namespace f4m_1403da8c0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1403da8c0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1403da8c0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1403da8c0

// @f4 0x1403da920
namespace f4m_1403da920 {
struct FUN_1403da920_Entry {
    uint64_t key;
    uint64_t value;
    FUN_1403da920_Entry* next;
};

struct FUN_1403da920_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint64_t pad;
    FUN_1403da920_Entry* sentinel;
};

// Finds the entry holding the key in the hash chain selected by the hash, or null.
FUN_1403da920_Entry* FUN_1403da920(FUN_1403da920_Table* table, FUN_1403da920_Entry* entries, uint32_t hash, const uint64_t* key)
{
    FUN_1403da920_Entry* result = 0;
    if (entries) {
        FUN_1403da920_Entry* entry = &entries[(table->capacity - 1) & hash];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1403da920

// @f4 0x1403da980
namespace f4m_1403da980 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1403da980(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1403da980(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1403da980

// @f4 0x1403da9e0
namespace f4m_1403da9e0 {
class CollectedObjectData;

struct Entry_1403da9e0
{
	unsigned int key;
	CollectedObjectData* value;
};

struct Node_1403da9e0
{
	Entry_1403da9e0 entries[10];
	Node_1403da9e0* children[11];
	unsigned int count;
};

struct ExtractValueFunctor_1403da9e0
{
	CollectedObjectData** pValue;

	void operator()(const Entry_1403da9e0& e) { *pValue = e.value; }
};

// src: PC_PDB_2019 0x1403da9e0
class CollectedTree_1403da9e0
{
public:
	static bool Search(const Node_1403da9e0* apNode, const unsigned int& arKey, ExtractValueFunctor_1403da9e0& arFunctor)
	{
		bool bFound = false;
		do
		{
			unsigned int count = apNode->count;
			unsigned int lo = 0;
			unsigned int hi = count;
			if (count != 0)
			{
				unsigned int key = arKey;
				do
				{
					unsigned int mid = (lo + hi) >> 1;
					if (key <= apNode->entries[mid].key)
						hi = mid;
					else
						lo = mid + 1;
				} while (lo < hi);
				if (hi < count && apNode->entries[hi].key == key)
				{
					bFound = true;
					arFunctor(apNode->entries[hi]);
					break;
				}
			}
			apNode = apNode->children[hi];
		} while (apNode);
		return bFound;
	}

	bool FUN_1403da9e0(const unsigned int& arKey, CollectedObjectData*& arValue) const;

	void* unk00;
	void* unk08;
	Node_1403da9e0* root;
};

bool CollectedTree_1403da9e0::FUN_1403da9e0(const unsigned int& arKey, CollectedObjectData*& arValue) const
{
		ExtractValueFunctor_1403da9e0 functor = { &arValue };
		bool bFound = false;
		if (root)
			bFound = Search(root, arKey, functor);
		return bFound;
}
}   // namespace f4m_1403da9e0

// @f4 0x1403daab0
namespace f4m_1403daab0 {
// FUN_1403daab0: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1403daab0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1403d0540(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void FUN_1403daab0(const uint32_t& a_key, void* a_value);
};

void Table_1403daab0::FUN_1403daab0(const uint32_t& a_key, void* a_value)
{
	Table_1403daab0* t = this;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	t->FUN_1403d0540(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1403daab0

// @f4 0x1403dab00
namespace f4m_1403dab00 {
// FUN_1403dab00: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1403dab00
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1403d0400(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void FUN_1403dab00(void* const& a_key, void* a_value);
};

void Table_1403dab00::FUN_1403dab00(void* const& a_key, void* a_value)
{
	Table_1403dab00* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	t->FUN_1403d0400(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1403dab00

// @f4 0x1403dab60
namespace f4m_1403dab60 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_1403dab60(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_1403dab60

// @f4 0x1403dac00
namespace f4m_1403dac00 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1403dac00
{
    uint64_t key;
    uint64_t value;
    HashEntry_1403dac00* next;
};

struct HashMap_1403dac00
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1403dac00* sentinel;
    uint64_t unk18;
    HashEntry_1403dac00* entries;
};

bool FUN_1403dac00(HashMap_1403dac00* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_1403dac00* found = nullptr;
    if (map->entries) {
        HashEntry_1403dac00* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_1403dac00

// @f4 0x1403dad20
namespace f4m_1403dad20 {
// FUN_1403dad20: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1403dad20
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1403d04a0(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void FUN_1403dad20(const uint32_t& a_key, void* a_value);
};

void Table_1403dad20::FUN_1403dad20(const uint32_t& a_key, void* a_value)
{
	Table_1403dad20* t = this;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	t->FUN_1403d04a0(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1403dad20

// @f4 0x1403dad90
namespace f4m_1403dad90 {
// FUN_1403dad90: looks a_key up in the map at +0x08 and writes the found value to a_value.

struct HashCode
{
    unsigned int value;
};

void FUN_141b10830(HashCode* a_out, void* a_key, int a_unk);

struct PointerMap
{
    bool FUN_1403d0400(void* a_entries, unsigned int a_hash, void** a_key, void** a_value);

    unsigned char pad00[0x20];
    void* entries;
};

struct MapOwner
{
    bool FUN_1403dad90(void* a_key, void** a_value);

    void* unk00;
    PointerMap map;
};

bool MapOwner::FUN_1403dad90(void* a_key, void** a_value)
{
    PointerMap* table = &map;
    HashCode hash;
    FUN_141b10830(&hash, a_key, 0);
    return table->FUN_1403d0400(table->entries, hash.value, &a_key, a_value);
}
}   // namespace f4m_1403dad90

// @f4 0x1403daee0
namespace f4m_1403daee0 {
struct FUN_1403daee0_Data
{
    uint8_t  unk00[0x18];
    uint32_t flags; // 0x18
};

struct FUN_1403daee0_Object;
FUN_1403daee0_Data* FUN_141cadef0(FUN_1403daee0_Object* object);

// Reasoned: the object's data flags under the mask, 0 without data.
struct FUN_1403daee0_Object
{
    uint32_t FUN_1403daee0(uint32_t mask);
};

uint32_t FUN_1403daee0_Object::FUN_1403daee0(uint32_t mask)
{
    FUN_1403daee0_Data* data = FUN_141cadef0(this);
    if (data)
        return data->flags & mask;
    return 0;
}
}   // namespace f4m_1403daee0

// @f4 0x1403daf20
namespace f4m_1403daf20 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectCELL factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectCELLFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x3f);
}
}   // namespace f4m_1403daf20

// @f4 0x1403daf30
namespace f4m_1403daf30 {
class TESObjectCELLFactory
{
public:
    virtual ~TESObjectCELLFactory();
    virtual const char* FUN_1403daf30() const;

private:
    const char* formName;
};

const char* TESObjectCELLFactory::FUN_1403daf30() const
{
    return formName;
}
}   // namespace f4m_1403daf30

// @f4 0x1403daf40
namespace f4m_1403daf40 {
// Flags of the object: the low bit marks the state this accessor reports.
struct FlagBits_1403daf40
{
    uint8_t unkbit0 : 1;            // bit 0
    uint8_t unkRest : 7;            // bits 1-7
};

// Stand-in for the object whose flag byte at 0x40 is tested.
struct FlagByte_1403daf40
{
    uint8_t unk00[0x40];
    FlagBits_1403daf40 unk40;       // 0x40
};

// Reports whether the low flag bit is set.
uint8_t FUN_1403daf40(const FlagByte_1403daf40* self)
{
    return self->unk40.unkbit0;
}
}   // namespace f4m_1403daf40

// @f4 0x1403daf50
namespace f4m_1403daf50 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1403daf50 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1403daf50(Owner_1403daf50* p) { return p->value; }
}   // namespace f4m_1403daf50

// @f4 0x1403daf60
namespace f4m_1403daf60 {
struct Record_1403daf60
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char FUN_1403daf60(const Record_1403daf60* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 6);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1403daf60

// @f4 0x1403daf70
namespace f4m_1403daf70 {
int64_t FUN_1403daf70(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_1403daf70

// @f4 0x1403daf80
namespace f4m_1403daf80 {
typedef uint8_t Entry[16];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count10ByteEntriesFrom8To0(const Entry* const* start, const Entry* const* finish) {
    return finish[0] - start[1];
}
}   // namespace f4m_1403daf80

// @f4 0x1403daf90
namespace f4m_1403daf90 {
typedef uint8_t Entry[4];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count4ByteEntriesFrom0To0(const Entry* const* start, const Entry* const* finish) {
    return finish[0] - start[0];
}
}   // namespace f4m_1403daf90

// @f4 0x1403dafa0
namespace f4m_1403dafa0 {
int64_t FUN_1403dafa0(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_1403dafa0

// @f4 0x1403dafb0
namespace f4m_1403dafb0 {
void FUN_1403dbb40();

void FUN_1403dafb0(void)
{
    FUN_1403dbb40();
    return;
}
}   // namespace f4m_1403dafb0

// @f4 0x1403dafc0
namespace f4m_1403dafc0 {
float FUN_1403dafc0(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x194);
}
}   // namespace f4m_1403dafc0

// @f4 0x1403dafd0
namespace f4m_1403dafd0 {
struct Obj {
    char m_pad_0x0[0x110];
    void* m_value;
};

void* FUN_1403dafd0(Obj* self) { return self->m_value; }
}   // namespace f4m_1403dafd0

// @f4 0x1403dafe0
namespace f4m_1403dafe0 {
struct Obj {
    char m_pad_0x0[0xd0];
    void* m_value;
};

void* FUN_1403dafe0(Obj* self) { return self->m_value; }
}   // namespace f4m_1403dafe0

// @f4 0x1403daff0
namespace f4m_1403daff0 {
typedef uint64_t code_t(...);

extern uint64_t DAT_145a05fd0;
void FUN_141b10930(uint64_t);
void FUN_141b10bf0(uint64_t);

int64_t * FUN_1403daff0(int64_t *a1,int64_t *a2,unsigned int a3)
{
  int64_t *pl2;
  uint32_t u4;

  FUN_141b10930((uint64_t)(&DAT_145a05fd0));
  u4 = 0;
  if (*(uint32_t *)(a1 + 2) != 0) {
    int64_t l1;
    pl2 = (int64_t *)*a1;
    do {
      if (*(int *)(*pl2 + 0x14) == a3) {
        l1 = ((int64_t *)*a1)[u4];
        *a2 = l1;
        if (l1 != 0) {
          _InterlockedIncrement((long *)((uint8_t *)l1 + 0x30));
        }
        {
          FUN_141b10bf0((uint64_t)(&DAT_145a05fd0));
    return a2;
        }
      }
      ++u4;
      pl2 = pl2 + 1;
    } while (u4 < *(uint32_t *)(a1 + 2));
  }
  *a2 = 0;
FUN_141b10bf0((uint64_t)(&DAT_145a05fd0));
  return a2;
}
}   // namespace f4m_1403daff0
