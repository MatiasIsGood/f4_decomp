// src/f4staging/f4blk_1405c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1405c00e0
namespace f4m_1405c00e0 {
struct Releaseable0e0_1405c00e0 {
    virtual void unk00(int flags) = 0;
};

extern Releaseable0e0_1405c00e0* DAT_1459dacd0;

void FUN_1405c00e0()
{
    if (DAT_1459dacd0 != 0) {
        DAT_1459dacd0->unk00(1);
        DAT_1459dacd0 = 0;
    }
}
}   // namespace f4m_1405c00e0

// @f4 0x1405c0110
namespace f4m_1405c0110 {
class BGSHeadPart;
class TESRace;
class TESNPC;

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class Key, class Value> class BSTDefaultScatterTable {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* terminator;
    void* allocator;
    Entry* entries;

public:
    const Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        const Entry* found = 0;
        if (entries) {
            const Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return found;
    }

    bool GetAt(const Key& key, Value& value) const
    {
        const Entry* entry = Find(key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }
};

class TESActorBase {
protected:
    virtual ~TESActorBase();
    unsigned char opaqueFormData[0xc];
    uint32_t formID;
    unsigned char opaqueActorData[0x198];
};

class TESRaceForm {
protected:
    virtual ~TESRaceForm();
    TESRace* pRace;
};

class TESNPC : public TESActorBase, public TESRaceForm {
    unsigned char opaqueNPCData[0xa8];
    TESRace* pOriginalRace;

public:
    bool QUsingAlternateHeadPartList() const;
};

class Actor {
public:
    TESNPC* GetNPC() const;
};

class PlayerCharacter : public Actor {
    unsigned char opaquePlayerData[0xd10];

public:
    TESRace* pCharacterGenRace;
};

extern PlayerCharacter* DAT_145aa4388;
extern BSTDefaultScatterTable<const TESNPC*, BSTArray<BGSHeadPart*>*> DAT_143715308;

// src: PC_PDB_2019 0x1405c0110
bool TESNPC::QUsingAlternateHeadPartList() const
{
    if (formID == 7 && DAT_145aa4388) {
        BSTArray<BGSHeadPart*>* headParts = 0;
        DAT_143715308.GetAt(DAT_145aa4388->GetNPC(), headParts);
        const TESRace* race = DAT_145aa4388->pCharacterGenRace;
        return race && race != pRace && headParts;
    }
    return pOriginalRace && pOriginalRace != pRace;
}
}   // namespace f4m_1405c0110

// @f4 0x1405c0230
namespace f4m_1405c0230 {
struct Target {
    void* first;
    uint32_t pad08;
    uint32_t pad0c;
    uint32_t active;
};

struct Entry {
    void* key;
    Target* value;
    Entry* next;
};

extern Entry* DAT_143715328;
extern uint32_t DAT_14371530c;
extern Entry* DAT_143715318;

void FUN_141b10830(uint32_t* out, void* key, uint32_t seed);

void* FUN_1405c0230(void* key)
{
    void* result = 0;
    if (key) {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry* table = DAT_143715328;
        if (table) {
            Entry* e = table + ((DAT_14371530c - 1) & (uint64_t)hash);
            if (e && e->next) {
                Entry* sentinel = DAT_143715318;
                Entry* found = 0;
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
                Target* t = 0;
                if (found) t = found->value;
                {
                    if (t && t->active)
                        result = t->first;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1405c0230

// @f4 0x1405c02e0
namespace f4m_1405c02e0 {
void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);  // CRC32 of the key

struct FormInfo
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint32_t id;     // 10
};

struct MapEntry
{
	void*     key;    // 00
	FormInfo* value;  // 08
	MapEntry* next;   // 10
};

struct MapIterator
{
	MapIterator(MapEntry* a_entry) : entry(a_entry) {}
	MapIterator(const MapIterator& a_rhs) : entry(a_rhs.entry) {}

	MapEntry* entry;
};

struct FormInfoMap
{
	MapIterator find(void* a_key) const { return MapIterator(Find(a_key)); }

	MapEntry* Find(void* a_key) const
	{
		uint32_t hash;
		FUN_141b10830(&hash, a_key, 0);
		if (!entries)
			return 0;
		MapEntry* probe = &entries[hash & (capacity - 1)];
		if (!probe || !probe->next)
			return 0;
		do {
			if (probe->key == a_key)
				return probe;
			probe = probe->next;
		} while (probe && probe != sentinel);
		return 0;
	}

	uint64_t  unk00;     // 00
	uint32_t  unk08;     // 08
	uint32_t  capacity;  // 0C
	uint32_t  unk10;     // 10
	uint32_t  unk14;     // 14
	MapEntry* sentinel;  // 18
	uint64_t  unk20;     // 20
	MapEntry* entries;   // 28
};

extern FormInfoMap DAT_143715300;  // the global info map

// src: reasoned - id registered for a_key in the global map, or 0.
uint32_t FUN_1405c02e0(void* a_key)
{
	uint32_t result = 0;
	if (a_key) {
		MapIterator it = DAT_143715300.find(a_key);
		if (it.entry && it.entry->value)
			result = it.entry->value->id;
	}
	return result;
}
}   // namespace f4m_1405c02e0

// @f4 0x1405c0690
namespace f4m_1405c0690 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* DAT_1459dacd8;

struct Node_1405c0690 {
    Node_1405c0690* next;
};

extern "C" void FUN_1405c0690()
{
    Node_1405c0690* node = static_cast<Node_1405c0690*>(DAT_1459dacd8);
    if (node != nullptr) {
        do {
            Node_1405c0690* cur = node;
            node = node->next;
            DAT_1459dacd8 = node;
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, cur, false);
            node = static_cast<Node_1405c0690*>(DAT_1459dacd8);
        } while (node != nullptr);
    }
}
}   // namespace f4m_1405c0690

// @f4 0x1405c0700
namespace f4m_1405c0700 {
// src: PC_PDB_2019 0x1405c0700 (declaration types; members are read and written at byte offsets)

void FUN_1405c6650(uint8_t*, uint8_t*);
void FUN_141ba3be0(uint8_t*, uint8_t*);

void FUN_1405c0700(uint8_t* self, uint8_t* a1, uint64_t a2, uint64_t a3)
{
    uint8_t* a2_in = (uint8_t*)a2;
    uint8_t* a3_in = (uint8_t*)a3;
    uint64_t l48[3];
    uint64_t l30[5];
    if (((uint64_t)a1 != (uint64_t)0)) {
        a3 = (uint64_t)a3_in;
        a2 = (uint64_t)a2_in;
        *(uint64_t*)((uint8_t*)l30 + 0x8) = (uint64_t)0;
        *(uint64_t*)((uint8_t*)l30 + 0x10) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)l30 + 0x18) = 0;
        *(float*)((uint8_t*)l30) = 0.0f;
        FUN_141ba3be0(a1, ((uint8_t*)l30));
        FUN_141ba3be0((uint8_t*)a2, ((uint8_t*)l30));
        *(uint64_t*)((uint8_t*)l48) = (uint64_t)(uint8_t*)&a2;
        *(uint64_t*)((uint8_t*)l48 + 0x10) = (uint64_t)(uint8_t*)&a3;
        *(uint64_t*)((uint8_t*)l48 + 0x8) = (uint64_t)self;
        FUN_1405c6650(a1, ((uint8_t*)l48));
        return;
    } else {
        return;
    }
}
}   // namespace f4m_1405c0700

// @f4 0x1405c07a0
namespace f4m_1405c07a0 {
struct Obj {
    char m_pad_0x0[0x258];
    void* m_value;
};

void FUN_1405c07a0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1405c07a0

// @f4 0x1405c07b0
namespace f4m_1405c07b0 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D(int);
};

extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern __int64 DAT_1458cf080;
extern __int64 DAT_1459dacd0;
__int64 FUN_140112760(__int64, unsigned char, int);
void FUN_140153f00(__int64);
__int64 FUN_1405ae800(__int64);
__int64 FUN_141b0efd0(__int64, int, int, int);
void FUN_141b0f450(__int64, __int64);

__int64 FUN_1405c07b0(void)
{
    __int64 value;
    __int64 value2;
    __int64 value3;
    __int64 ptr;
    __int64 result = DAT_1459dacd0;
    if (result == 0) {
        if (*(int*)DAT_1438cce00 != 2) {
            FUN_141b0f450((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
        }
        value = FUN_141b0efd0((__int64)DAT_1438cc980, 776, 0, 0);
        if (value != 0) {
            value = FUN_1405ae800(value);
        }
        value2 = value;
        DAT_1459dacd0 = value;
        FUN_140153f00(value2);
        *(__int64*)((char*)DAT_1459dacd0 + 0x1b8) = FUN_140112760(DAT_1458cf080, 17, 0);
        value3 = FUN_140112760(DAT_1458cf080, 13, 0);
        ptr = DAT_1459dacd0;
        *(__int64*)((char*)ptr + 0x240) = value3;
        ((VObject*)ptr)->Unk_0D(1024);
        result = DAT_1459dacd0;
    }
    return result;
}
}   // namespace f4m_1405c07b0

// @f4 0x1405c0950
namespace f4m_1405c0950 {
extern "C" void* FUN_140153690(void* self, int32_t id);
extern "C" void* FUN_1401549f0(void* out, void* arg);
extern "C" void* FUN_140152c90(uint32_t id);

extern "C" void FUN_1405c0950(void* self, void** out, void* arg)
{
    if (*out == nullptr || arg == nullptr) {
        return;
    }
    uint32_t id = *reinterpret_cast<uint32_t*>(out);
    int32_t local = static_cast<int32_t>(id);
    void* a = FUN_140153690(self, -1);
    FUN_1401549f0(&local, a);
    void* result = FUN_140152c90(static_cast<uint32_t>(local));
    if (result != nullptr && *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(result) + 0x1A) == 0x5E) {
        *out = result;
        return;
    }
    *out = nullptr;
}
}   // namespace f4m_1405c0950

// @f4 0x1405c0ef0
namespace f4m_1405c0ef0 {
struct ItemArray_1405c0ef0 : BSTArrayHeapAllocator {
    BSTArrayBase items;
};

struct Object_1405c0ef0 {
    uint8_t unk00[0x68];
    void* unk68;
    uint32_t flags;
    uint8_t unk74[0x21c];
    ItemArray_1405c0ef0* array;
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b10fc0(void* base);
void FUN_141b11250(void* allocator);
void FUN_140149720(void* target, uint32_t size, uint32_t count, bool flag);

void FUN_1405c0ef0(Object_1405c0ef0* object, ItemArray_1405c0ef0* newArray)
{
    uint32_t flags = object->flags;
    if (((uint8_t)(flags >> 8) & 1) != 0) {
        ItemArray_1405c0ef0* array = object->array;
        if (array) {
            if (array->data) {
                array->Deallocate();
                array->items.size = 0;
            }
            FUN_141b10fc0(&array->items);
            FUN_141b11250(array);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            ((MemoryManager*)&DAT_1438cc980)->Deallocate(array, false);
        }
        FUN_140149720(&object->unk68, 0x100, 0, true);
        object->array = newArray;
        return;
    }
    object->array = newArray;
}
}   // namespace f4m_1405c0ef0
