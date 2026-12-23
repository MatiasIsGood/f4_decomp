// src/f4staging/f4blk_140320000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <string.h>

// @f4 0x1403291d0
namespace f4m_1403291d0 {
struct Arg1;

struct Arg1
{
	char pad00[0x300];
	unsigned __int64 u300;
};

extern unsigned __int64 DAT_145aa4388;
void FUN_140e3a4d0(unsigned __int64, Arg1*, unsigned int, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned char, unsigned char, unsigned char);
unsigned char FUN_140328bd0(Arg1*, unsigned __int64);
void FUN_140e39090(unsigned __int64, unsigned int);

unsigned int FUN_1403291d0(void*, Arg1* apArg1, unsigned char auiArg2, unsigned __int64 auiArg3, float afArg4)
{
	if ((unsigned char)auiArg2)
	{
	if (afArg4 > 2.0f)
	{
	FUN_140e3a4d0(apArg1->u300, apArg1, 4, 0x16, DAT_145aa4388, 0, 0, 0, 1, 0);
	return 3;
	}
	}
	unsigned char r1 = FUN_140328bd0(apArg1, auiArg3);
	if (!(unsigned char)r1)
	{
	FUN_140e3a4d0(apArg1->u300, apArg1, 4, 0x14, DAT_145aa4388, 0, (unsigned char)r1, (unsigned char)r1, 1, (unsigned char)r1);
	FUN_140e39090(apArg1->u300, 0);
	return 2;
	}
	return 0;
}
}   // namespace f4m_1403291d0

// @f4 0x1403292b0
namespace f4m_1403292b0 {
#pragma pack(push, 1)
struct Buffer_1403292b0 {
    char pad[0x1b];
    uint32_t flags;      // 0x1b (unaligned)
    bool HasFlag() const { return (flags >> 2) & 1; }
};
#pragma pack(pop)

class Sub_1403292b0 {
public:
    virtual void Sub00();
    virtual void Sub08();
    virtual void Sub10();
    virtual void Sub18();
    virtual void Sub20();
    virtual void Sub28();
    virtual void Sub30();
    virtual void Sub38();
    virtual void* GetValue();   // 0x40
};

class TESFlora;
void FUN_140152a00(TESFlora* self, Buffer_1403292b0* buffer);
void FUN_140d09b30(Buffer_1403292b0* buffer, void* value, int flag);

// src: RTTI (TESFlora, virtual slot 17)
class TESFlora {
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual void Unknown58();
    virtual void Unknown60();
    virtual void Unknown68();
    virtual void Unknown70();
    virtual void Unknown78();
    virtual void Unknown80();
    char pad[0x68 - 8];
    Sub_1403292b0 sub;   // 0x68
    void FUN_1403292b0(Buffer_1403292b0* buffer);
};

void TESFlora::FUN_1403292b0(Buffer_1403292b0* buffer)
{
    FUN_140152a00(this, buffer);
    if (buffer->HasFlag())
        FUN_140d09b30(buffer, sub.GetValue(), 0);
}
}   // namespace f4m_1403292b0

// @f4 0x140329300
namespace f4m_140329300 {
struct Arg1;
struct Localm118;
struct Object;

struct Arg1
{
	char pad00[0x40];
	unsigned int u40;
};

struct Localm118
{
	char pad00[0x110];
};

struct Member70_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x70];
	Member70_Object k70;
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140152a90();
void FUN_140d06c40(Arg1*, void*);
void FUN_1401b2e60(void*, void*);

void FUN_140329300(Object* apThis, Arg1* apArg1)
{
	Localm118 kLocalm118;
	FUN_140152a90();
	if (((unsigned char)(apArg1->u40 >> 2) & 1))
	{
	FUN_140d06c40(apArg1, &kLocalm118);
	unsigned int v0 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x62;
	FUN_1401b2e60(&apThis->k70, &kLocalm118);
	DAT_146a8c9c0 = v0;
	}
}
}   // namespace f4m_140329300

// @f4 0x140329390
namespace f4m_140329390 {
struct Obj {
    char m_pad_0x0[0x138];
    void* m_value;
};

bool FUN_140329390(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_140329390

// @f4 0x1403293b0
namespace f4m_1403293b0 {
struct Object;
struct Value2;

void FUN_141b107a0(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	Value2* value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

__forceinline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	FUN_141b107a0(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

__forceinline bool Get(HashTable0& aTable, const unsigned int& arKey, Value2*& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Object
{
	char pad00[0x14];
	unsigned int u14;
};


struct Value2
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

extern HashTable0 DAT_1436e3e08;

void FUN_1403293b0(Object* apThis, Value2* apArg1)
{
	unsigned int v0 = apThis->u14;
	Value2* hv0;
	bool r0 = Get(DAT_1436e3e08, v0, hv0);
	if (r0)
		*apArg1 = *hv0;
}
}   // namespace f4m_1403293b0

// @f4 0x140329460
namespace f4m_140329460 {
struct Entry_140329460
{
    uint32_t key;                     // 0x00
    char pad04[4];
    struct Value_140329460* value;    // 0x08
    Entry_140329460* next;            // 0x10: null when the slot is empty
};

struct Value_140329460
{
    char pad00[8];
    float amount;                     // 0x08
};

struct Owner_140329460
{
    char pad00[0x14];
    uint32_t id;                      // 0x14

    float FUN_140329460();
};

extern Entry_140329460* DAT_1436e3e30;
extern uint32_t DAT_1436e3e14;
extern Entry_140329460* DAT_1436e3e20;

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

static Entry_140329460* Find_140329460(Entry_140329460* sentinel, uint32_t mask, Entry_140329460* table, uint32_t hash, uint32_t key)
{
    Entry_140329460* result = 0;
    if (table)
    {
        Entry_140329460* e = &table[hash & (mask - 1)];
        if (e && e->next)
        {
            do
            {
                if (e->key == key)
                {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    return result;
}

float Owner_140329460::FUN_140329460()
{
    uint32_t key = id;
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    Entry_140329460* entry = Find_140329460(DAT_1436e3e20, DAT_1436e3e14, DAT_1436e3e30, hash, key);
    bool found = entry != 0;
    float result = 0.0f;
    if (found)
        result = entry->value->amount;
    if (found)
        return result;
    return 0.0f;
}
}   // namespace f4m_140329460

// @f4 0x1403294f0
namespace f4m_1403294f0 {
struct Value_1403294f0
{
    char pad00[0xc];
    float amount;                     // 0x0c
};

struct Entry_1403294f0
{
    uint32_t key;                     // 0x00
    char pad04[4];
    Value_1403294f0* value;           // 0x08
    Entry_1403294f0* next;            // 0x10: null when the slot is empty
};

struct Table_1403294f0
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    uint32_t free;                    // 0x08
    uint32_t pad0c;
    Entry_1403294f0* sentinel;        // 0x10
    uint64_t pad18;
    Entry_1403294f0* entries;         // 0x20
};

struct Owner_1403294f0
{
    char pad00[0x14];
    uint32_t id;                      // 0x14

    float FUN_1403294f0();
};

extern Table_1403294f0 DAT_1436e3e10;
extern float DAT_142c48d60;

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

inline Entry_1403294f0* Find_1403294f0(Table_1403294f0* table, Entry_1403294f0* entries, uint32_t hash, const uint32_t* key)
{
    Entry_1403294f0* result = 0;
    if (entries)
    {
        Entry_1403294f0* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}


float Owner_1403294f0::FUN_1403294f0()
{
    uint32_t key = id;
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    Entry_1403294f0* found = Find_1403294f0(&DAT_1436e3e10, DAT_1436e3e10.entries, hash, &key);
    Value_1403294f0* value = 0;
    bool ok = found != 0;
    if (ok)
        value = found->value;
    if (ok)
        return value->amount;
    return DAT_142c48d60;
}
}   // namespace f4m_1403294f0

// @f4 0x140329590
namespace f4m_140329590 {
// A 32-bit-key bucket of the global map.  src: reasoned name
struct MapEntry
{
    uint32_t  m_uiKey;     // +0x00
    uint32_t  m_uiPad04;
    void*     m_pValue;    // +0x08
    MapEntry* m_pNext;     // +0x10
};

// The global map's bucket array, bucket count and end sentinel.  src: reasoned name
extern "C" MapEntry* DAT_1436e3e30;
extern "C" uint32_t  DAT_1436e3e14;
extern "C" MapEntry* DAT_1436e3e20;

extern "C" void FUN_141b107a0(uint32_t* pOut, uint32_t uiKey, uint32_t uiSeed);

// An object that names a row of the global map by its id at +0x14.
// src: reasoned name
struct GameObject
{
    uint8_t  m_auGap00[0x14];
    uint32_t m_uiKey;      // +0x14
};

// The value a map row points at: its enabled flag sits at +0x10.
// src: reasoned name
struct MapValue
{
    uint8_t m_auGap00[0x10];
    bool    m_bEnabled;    // +0x10
};

// Walks one bucket chain and reports the matching bucket.  src: reasoned name
static __forceinline bool FindEntry(uint32_t uiHash, uint32_t uiKey, MapEntry** ppFound)
{
    MapEntry* pEntry = DAT_1436e3e30;
    MapEntry* pMatch = 0;
    if (pEntry != 0)
    {
        pEntry += (DAT_1436e3e14 - 1) & uiHash;
        if (pEntry != 0 && pEntry->m_pNext != 0)
        {
            do
            {
                if (pEntry->m_uiKey == uiKey)
                {
                    pMatch = pEntry;
                    break;
                }
                pEntry = pEntry->m_pNext;
            } while (pEntry != 0 && pEntry != DAT_1436e3e20);
        }
    }

    bool bFound = pMatch != 0;
    if (bFound)
        *ppFound = pMatch;
    return bFound;
}

// Returns the enabled flag of the row this object names, true when absent.
// src: reasoned name
bool FUN_140329590(GameObject* self)
{
    uint32_t uiKey = self->m_uiKey;

    uint32_t uiHash;
    FUN_141b107a0(&uiHash, uiKey, 0);

    MapEntry* pFound = 0;
    if (FindEntry(uiHash, uiKey, &pFound))
        return ((MapValue*)pFound->m_pValue)->m_bEnabled;

    return true;
}
}   // namespace f4m_140329590

// @f4 0x140329620
namespace f4m_140329620 {
struct Object;
struct Value1;

void FUN_141b107a0(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	Value1* value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	FUN_141b107a0(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned int& arKey, Value1*& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Object
{
	char pad00[0x14];
	unsigned int u14;
};

struct Value1
{
	char pad00[0x11];
	unsigned char u11;
};

extern HashTable0 DAT_1436e3e08;

unsigned char FUN_140329620(Object* apThis)
{
	unsigned int v0 = apThis->u14;
	Value1* hv0;
	bool r0 = Get(DAT_1436e3e08, v0, hv0);
	if (r0)
	{
	return (unsigned char)hv0->u11;
	}
	return 0;
}
}   // namespace f4m_140329620

// @f4 0x1403296b0
namespace f4m_1403296b0 {
struct Object;
struct Value1;

void FUN_141b107a0(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	Value1* value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	FUN_141b107a0(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned int& arKey, Value1*& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Object
{
	char pad00[0x14];
	unsigned int u14;
};

struct Value1
{
	unsigned __int64 u0;
};

extern HashTable0 DAT_1436e3e08;

unsigned __int64 FUN_1403296b0(Object* apThis)
{
	unsigned int v0 = apThis->u14;
	Value1* hv0;
	bool r0 = Get(DAT_1436e3e08, v0, hv0);
	if (r0)
	{
	return hv0->u0;
	}
	return 0;
}
}   // namespace f4m_1403296b0

// @f4 0x140329740
namespace f4m_140329740 {
class BSFixedStringCS {
public:
    BSStringPool::Entry* pData;
    ~BSFixedStringCS();
};
class BGSLocalizedString {
public:
    BSFixedStringCS StringData;
};
class BGSKeyword;
class TESCondition;
namespace TESObjectACTIDefs { struct RadioReceiverData; }

extern void FUN_14032c700(const unsigned&, const BGSLocalizedString&);
extern void FUN_14032c6e0(const unsigned&, BGSKeyword* const&);

template<class K, class V> struct BSTScatterTableDefaultKVStorage { K key; V value; };
template<class K> struct BSTScatterTableDefaultHashPolicy {};
template<class K, class V, template<class,class> class Storage> struct BSTScatterTableEntry : Storage<K,V> {
    BSTScatterTableEntry* pNext;
};
template<class E> struct BSTScatterTableHeapAllocator { typedef E Entry; };
template<class K, class V, template<class,class> class Storage, class Hash, class A, int Minimum>
struct BSTScatterTableTraits { typedef typename A::Entry Entry; typedef V Value; };

class TESCondition {
public:
    ~TESCondition();
    static void operator delete(void* data) { MemoryManager::Instance().Deallocate(data, false); }
};
namespace TESObjectACTIDefs {
    struct RadioReceiverData {
        static void operator delete(void* data) { MemoryManager::Instance().Deallocate(data, false); }
    };
}
namespace BSContainer {
    template<class Key, class Value> class HashMapDeleter {
    public:
        void operator()(const Key&, Value const& value) const { delete value; }
    };
}
template<class Traits> class BSTScatterTableBase {
    typedef typename Traits::Entry Entry;
    typedef typename Traits::Value Value;
    unsigned tableState, uiSize, uiFree, uiLastFree;
    Entry* pTerminator;
    void* allocator;
    Entry* pTable;

    template<class F> void KillTable(F& aFunctor, bool abFreeMemory) {
        if (pTable) {
            Entry* entry = pTable;
            for (unsigned remaining = uiSize; remaining--; ++entry) {
                if (entry->pNext) {
                    aFunctor(entry->key, entry->value);
                    entry->pNext = 0;
                    entry->value.~Value();
                }
            }
            if (abFreeMemory) {
                Entry* storage = pTable;
                MemoryManager::Instance().Deallocate(storage, false);
                uiSize = 0;
                pTable = 0;
            }
        } else {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }
public:
    template<class F> __forceinline void Clear(F functor) { KillTable(functor, true); }
};
template<class V> struct ActivatorMap {
    typedef BSTScatterTableEntry<unsigned,V,BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned,V,BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<unsigned>,BSTScatterTableHeapAllocator<Entry>,8> > Type;
};
extern ActivatorMap<BGSLocalizedString>::Type DAT_1436e3db0;
extern ActivatorMap<BGSKeyword*>::Type DAT_1436e3de0;
extern ActivatorMap<TESObjectACTIDefs::RadioReceiverData*>::Type DAT_1436e3e10;
extern ActivatorMap<TESCondition*>::Type DAT_1436e3e40;

class TESObjectACTI {
public:
    static void ClearStaticData();
};

// src: PC_PDB_2019 0x140329740
void TESObjectACTI::ClearStaticData() {
    DAT_1436e3db0.Clear(FUN_14032c700);
    DAT_1436e3de0.Clear(FUN_14032c6e0);
    DAT_1436e3e10.Clear(BSContainer::HashMapDeleter<unsigned, TESObjectACTIDefs::RadioReceiverData*>());
    DAT_1436e3e40.Clear(BSContainer::HashMapDeleter<unsigned, TESCondition*>());
}
}   // namespace f4m_140329740

// @f4 0x140329960
namespace f4m_140329960 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140329960(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140329960

// @f4 0x140329990
namespace f4m_140329990 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140329990(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140329990

// @f4 0x1403299b0
namespace f4m_1403299b0 {
struct FormSubobjectOwner_1403299b0 {
    uint8_t unk000[0x68];
    uint8_t fltrData[0x10];     
    uint8_t smmcData[0x40];     
    uint8_t unk0b8[0x18];
    uint8_t unk0d0[0x20];
    uint8_t unk0f0[0x10];
    uint8_t unk100[0x10];
    uint8_t unk110[0x10];
};

uint8_t* FUN_1403299b0(FormSubobjectOwner_1403299b0* owner, uint32_t tag)
{
    uint8_t* result = 0;
    if (tag == 0x4e4c4643) {
        if (owner != 0)
            result = owner->fltrData;
    } else if (tag == 0x534d4d43) {
        if (owner != 0)
            result = owner->smmcData;
    } else if (tag == 0x464f4443) {
        if (owner != 0)
            result = owner->unk0b8;
    } else if (tag == 0x44574b43) {
        if (owner != 0)
            result = owner->unk0d0;
    } else if (tag == 0x53525043) {
        if (owner != 0)
            result = owner->unk0f0;
    } else if (tag == 0x524c4643) {
        if (owner != 0)
            result = owner->unk100;
    } else if (tag == 0x52544e43) {
        if (owner != 0)
            result = owner->unk110;
    }
    return result;
}
}   // namespace f4m_1403299b0

// @f4 0x140329a50
namespace f4m_140329a50 {
extern BSFixedString DAT_1458d4e68;

class NiAVObject
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v00a();
    virtual void v00b();
    virtual void v00c();
    virtual void v00d();
    virtual void v00e();
    virtual void v00f();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v01a();
    virtual void v01b();
    virtual void v01c();
    virtual void v01d();
    virtual void v01e();
    virtual void v01f();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v02a();
    virtual void v02b();
    virtual void v02c();
    virtual void v02d();
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    char pad08[0x98];
    NiPoint3 world;                     // 0xa0
};

class BGSSoundDescriptorForm;

class TESObjectREFR
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v00a();
    virtual void v00b();
    virtual void v00c();
    virtual void v00d();
    virtual void v00e();
    virtual void v00f();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v01a();
    virtual void v01b();
    virtual void v01c();
    virtual void v01d();
    virtual void v01e();
    virtual void v01f();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v02a();
    virtual void v02b();
    virtual void v02c();
    virtual void v02d();
    virtual void v02e();
    virtual void v02f();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v03a();
    virtual void v03b();
    virtual void v03c();
    virtual void v03d();
    virtual void v03e();
    virtual void v03f();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v04a();
    virtual void v04b();
    virtual void v04c();
    virtual void v04d();
    virtual void v04e();
    virtual void v04f();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v05a();
    virtual void v05b();
    virtual void v05c();
    virtual void v05d();
    virtual void v05e();
    virtual void v05f();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v06a();
    virtual void v06b();
    virtual void v06c();
    virtual void v06d();
    virtual void v06e();
    virtual void v06f();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v07a();
    virtual void v07b();
    virtual void v07c();
    virtual void v07d();
    virtual void v07e();
    virtual void v07f();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v08a();
    virtual void v08b();
    virtual NiAVObject* Get3D() const;
    char pad08[0xc8];
    NiPoint3 position;                  // 0xd0
};

namespace BGSAudio
{
    void PlayOneShot(const BGSSoundDescriptorForm* sound, uint32_t id, const NiPoint3* position, NiAVObject* object);
}

// src: PC_PDB_2019 0x140329a50
void PlaySoundAtActi(const BGSSoundDescriptorForm& arSoundForm, const TESObjectREFR& arActiRef)
{
    NiAVObject* node = arActiRef.Get3D();
    NiAVObject* found = node ? node->GetObjectByName(DAT_1458d4e68) : 0;
    node = found ? found : node;
    const NiPoint3* position = node ? &node->world : &arActiRef.position;
    BGSAudio::PlayOneShot(&arSoundForm, 0, position, node);
}
}   // namespace f4m_140329a50

// @f4 0x140329ae0
namespace f4m_140329ae0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140329ae0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140329ae0

// @f4 0x140329b60
namespace f4m_140329b60 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140329b60(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140329b60

// @f4 0x140329bf0
namespace f4m_140329bf0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140329bf0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140329bf0

// @f4 0x140329c10
namespace f4m_140329c10 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140329c10(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140329c10

// @f4 0x140329c60
namespace f4m_140329c60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140329c60(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140329c60

// @f4 0x140329cb0
namespace f4m_140329cb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140329cb0(ManagedObject* const& object)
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
}   // namespace f4m_140329cb0

// @f4 0x140329d50
namespace f4m_140329d50 {
class TESForm;
class FormEntryArray;

struct FormEntry140329d50 {
    TESForm* form;
};

struct FormTypeCollector140329d50 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry140329d50* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140329d50(FormTypeCollector140329d50* collector, const FormEntry140329d50& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140329d50

// @f4 0x140329d90
namespace f4m_140329d90 {
void FUN_1400115b0(void* apArg1);

int FUN_140329d90(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140329d90

// @f4 0x140329dd0
namespace f4m_140329dd0 {
struct Form_140329dd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140329dd0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140329dd0** form);

struct Functor_140329dd0
{
    const uint8_t* formType;
    Collector_140329dd0** collector;

    uint32_t operator()(Form_140329dd0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140329dd0(Functor_140329dd0* self, Form_140329dd0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140329dd0

// @f4 0x140329e80
namespace f4m_140329e80 {
struct ScatterTableEntry140329e80
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140329e80* next;
};

struct ScatterTable140329e80
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140329e80* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140329e80(ScatterTable140329e80* table, ScatterTableEntry140329e80* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140329e80* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140329e80* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140329e80* next = entry->next;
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
}   // namespace f4m_140329e80

// @f4 0x140329f50
namespace f4m_140329f50 {
struct Entry
{
    uint32_t key;
    void* value;
    Entry* next;
};

struct LookupTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
};

uint32_t FUN_140329f50(LookupTable* table, Entry* entries, uint32_t hash,
    const uint32_t& key, void** const& removedValue)
{
    bool removed = false;
    if (entries)
    {
        Entry* entry = &entries[size_t(table->capacity - 1) & size_t(hash)];
        if (entry->next)
        {
            const uint32_t wanted = key;
            Entry* previous = 0;
            do
            {
                if (entry->key == wanted)
                {
                    removed = true;
                    *removedValue = entry->value;
                    Entry* next = entry->next;
                    Entry* chainEnd = table->chainEnd;
                    if (next == chainEnd)
                    {
                        if (previous)
                            previous->next = chainEnd;
                        entry->next = 0;
                    }
                    else
                    {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                        next->next = 0;
                    }
                    ++table->freeCount;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->chainEnd);
        }
    }
    return removed;
}
}   // namespace f4m_140329f50
