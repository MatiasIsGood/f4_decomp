// src/f4staging/f4blk_141ad0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141ad0a40
namespace f4m_141ad0a40 {
struct Object;
struct Arg2;
struct Arg1;
struct Arg3;
struct Value4;

void FUN_141b107a0(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	Value4* value;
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

inline bool Get(HashTable0& aTable, const unsigned int& arKey, Value4*& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

#pragma pack(push, 1)
struct Object
{
	char pad00[0x28];
	HashTable0 k28;
};
#pragma pack(pop)

struct Arg2
{
	unsigned __int64 u0;
};

struct Arg1
{
	char pad00[0x38];
	unsigned int u38;
};

struct Arg3
{
	unsigned int u0;
};

struct Value4
{
	char pad00[0x98];
	unsigned int u98;
};

void FUN_141aef240(unsigned __int64, Arg1*);

unsigned char FUN_141ad0a40(Object* apThis, Arg1* apArg1, Arg2* apArg2, Arg3* apArg3)
{
	apArg3->u0 = 0;
	unsigned int v0 = apArg1->u38;
	Value4* hv0;
	bool r0 = Get(apThis->k28, v0, hv0);
	if (r0)
	{
	apArg2->u0 = (unsigned __int64)hv0;
	unsigned int v1 = hv0->u98 >> 4;
	if (((unsigned char)(v1) & 1))
	{
	return 0;
	}
	apArg3->u0 = 1;
	FUN_141aef240(apArg2->u0, apArg1);
	}
	return 1;
}
}   // namespace f4m_141ad0a40
