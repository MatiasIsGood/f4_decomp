// src/f4staging/f4blk_141da0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141da3020
namespace f4m_141da3020 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void FUN_141b114b0(Object*);

void FUN_141da3020(Object* apArg1, unsigned char apArg2)
{
    Object2* value7 = (Object2*)apArg1->m8;
    if (apArg1->m8 != 0)
    {
        Object2* value6 = (Object2*)apArg1->m8;
        if (apArg1->m18 != 0)
        {
            void* value = apArg1->m8;
            int value2 = apArg1->m18;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object3* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        if (apArg2 != 0)
        {
            FUN_141b114b0(apArg1);
        }
        apArg1->m18 = 0;
        value7 = value6;
    }
}
}   // namespace f4m_141da3020

// @f4 0x141da3d80
namespace f4m_141da3d80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141da3d80(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_141da3d80

// @f4 0x141da3e00
namespace f4m_141da3e00 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();  // 08
	void DecRefCount()
	{
		if (_InterlockedDecrement(&m_uiRefCount) == 0)
			DeleteThis();
	}
	long m_uiRefCount;  // 08
};

template <class T> class NiPointer
{
public:
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}
	T* m_pObject;
};

class bhkNPCollisionObject : public NiRefObject {};

class BSScrapArrayAllocator
{
public:
	void* pScrapHeap;  // 00
	void* pData;       // 08
	uint32_t uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
	void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
	uint32_t uiSize;
};

// src: PC_PDB_2019 0x141da3e00
template <>
void BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
	NiPointer<bhkNPCollisionObject>* pItem = static_cast<NiPointer<bhkNPCollisionObject>*>(pData) + aiStartIndex;
	if (aiCount) {
		size_t i = aiCount;
		do {
			pItem->~NiPointer<bhkNPCollisionObject>();
			++pItem;
		} while (--i);
	}
}
}   // namespace f4m_141da3e00

// @f4 0x141da3ed0
namespace f4m_141da3ed0 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_141da3ed0(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_141da3ed0

// @f4 0x141da3f50
namespace f4m_141da3f50 {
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

bool FUN_141da3f50(HashTable *table, const void **key, uint64_t *out)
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
}   // namespace f4m_141da3f50
