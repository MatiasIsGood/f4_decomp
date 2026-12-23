// src/f4staging/f4blk_142420000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>

// @f4 0x142424390
namespace f4m_142424390 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        const uint8_t* p = reinterpret_cast<const uint8_t*>(&data);
        uint64_t h = 5381;
        uint64_t n = sizeof(T);
        while (n > 0) {
            h = h * 65599 + p[--n];
        }
        return h;
    }
};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        const C* pFirst;
        const U* pSecond;
    };

    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void CheckExpand(void* pmemAddr);

private:
    void setRawCapacity(void* pheapAddr, uint64_t newSize);

    __forceinline void checkExpandInline(void* pmemAddr) {
        if (pTable == 0) {
            setRawCapacity(pmemAddr, 8);
        } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);
};

typedef uint16_t ValT;
typedef FixedSizeHash<uint16_t> HashT;
typedef HashsetCachedEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorGH<ValT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x142424390
template <>
template <>
void TargetHashSet::add<uint16_t >(void* pmemAddr, const uint16_t& key, uint64_t hashValue)
{
    checkExpandInline(pmemAddr);

    hashValue &= pTable->SizeMask;
    uint64_t index = hashValue;
    pTable->EntryCount++;

    EntryT* naturalEntry = &E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) EntryT(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryT* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;) {
                EntryT* e = &E(collidedIndex);
                if (e->NextInChain == static_cast<int64_t>(index)) {
                    new (blankEntry) EntryT(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}
}   // namespace f4m_142424390

// @f4 0x1424244e0
namespace f4m_1424244e0 {
// Open-addressed hash set with cached hash values (the Scaleform HashSetBase layout): a table header of entry count
// and size mask; the 32-byte entries follow the header. NextInChain is -2 for an empty slot and -1 for the end of a chain.
struct HashValue_1424244e0
{
	unsigned long long m_first;
	unsigned long long m_second;
};

struct HashEntry_1424244e0
{
	long long m_nextInChain;
	unsigned long long m_hashValue;
	HashValue_1424244e0 m_value;

	HashEntry_1424244e0(const HashValue_1424244e0& a_value, long long a_next) :
		m_nextInChain(a_next), m_value(a_value) {}
	HashEntry_1424244e0(const HashEntry_1424244e0& a_other) :
		m_nextInChain(a_other.m_nextInChain), m_hashValue(a_other.m_hashValue), m_value(a_other.m_value) {}

	bool IsEmpty() const { return m_nextInChain == -2; }
	unsigned long long GetCachedHash() const { return m_hashValue; }
	void SetCachedHash(unsigned long long a_hash) { m_hashValue = a_hash; }
};

struct HashTable_1424244e0
{
	unsigned long long m_entryCount;
	unsigned long long m_sizeMask;
};

struct HashSet_1424244e0
{
	HashTable_1424244e0* m_table;

	HashEntry_1424244e0& E(unsigned long long a_index) { return reinterpret_cast<HashEntry_1424244e0*>(m_table + 1)[a_index]; }

	void FUN_14242a410(void* a_heap, unsigned long long a_newSize);

	void CheckExpand(void* a_heap)
	{
		if (m_table == 0)
			FUN_14242a410(a_heap, 8);
		else if (m_table->m_entryCount * 5 > (m_table->m_sizeMask + 1) * 4)
			FUN_14242a410(a_heap, (m_table->m_sizeMask + 1) * 2);
	}

	void FUN_1424244e0(void* a_heap, const HashValue_1424244e0& a_key, unsigned long long a_hashValue);
};

void HashSet_1424244e0::FUN_1424244e0(void* a_heap, const HashValue_1424244e0& a_key, unsigned long long a_hashValue)
{
	CheckExpand(a_heap);

	a_hashValue &= m_table->m_sizeMask;
	m_table->m_entryCount++;

	long long index = a_hashValue;
	HashEntry_1424244e0* naturalEntry = &E(index);

	if (naturalEntry->IsEmpty())
	{
		::new (naturalEntry) HashEntry_1424244e0(a_key, -1);
	}
	else
	{
		long long blankIndex = index;
		do
		{
			blankIndex = (blankIndex + 1) & m_table->m_sizeMask;
		} while (!E(blankIndex).IsEmpty());

		HashEntry_1424244e0* blankEntry = &E(blankIndex);

		if (naturalEntry->GetCachedHash() == (unsigned long long)index)
		{
			::new (blankEntry) HashEntry_1424244e0(*naturalEntry);
			naturalEntry->m_value = a_key;
			naturalEntry->m_nextInChain = blankIndex;
		}
		else
		{
			long long collidedIndex = naturalEntry->GetCachedHash();
			for (;;)
			{
				HashEntry_1424244e0* e = &E(collidedIndex);
				if (e->m_nextInChain == index)
				{
					::new (blankEntry) HashEntry_1424244e0(*naturalEntry);
					e->m_nextInChain = blankIndex;
					break;
				}
				collidedIndex = e->m_nextInChain;
			}
			naturalEntry->m_value = a_key;
			naturalEntry->m_nextInChain = -1;
		}
	}

	naturalEntry->SetCachedHash(a_hashValue);
}
}   // namespace f4m_1424244e0

// @f4 0x142424660
namespace f4m_142424660 {
// Open-addressed hash set with cached hash values (the Scaleform HashSetBase layout): a table header of entry count
// and size mask; the 32-byte entries follow the header. NextInChain is -2 for an empty slot and -1 for the end of a chain.
struct HashValue_142424660
{
	unsigned long long m_first;
	unsigned long long m_second;
};

struct HashEntry_142424660
{
	long long m_nextInChain;
	unsigned long long m_hashValue;
	HashValue_142424660 m_value;

	HashEntry_142424660(const HashValue_142424660& a_value, long long a_next) :
		m_nextInChain(a_next), m_value(a_value) {}
	HashEntry_142424660(const HashEntry_142424660& a_other) :
		m_nextInChain(a_other.m_nextInChain), m_hashValue(a_other.m_hashValue), m_value(a_other.m_value) {}

	bool IsEmpty() const { return m_nextInChain == -2; }
	unsigned long long GetCachedHash() const { return m_hashValue; }
	void SetCachedHash(unsigned long long a_hash) { m_hashValue = a_hash; }
};

struct HashTable_142424660
{
	unsigned long long m_entryCount;
	unsigned long long m_sizeMask;
};

struct HashSet_142424660
{
	HashTable_142424660* m_table;

	HashEntry_142424660& E(unsigned long long a_index) { return reinterpret_cast<HashEntry_142424660*>(m_table + 1)[a_index]; }

	void FUN_14242a540(void* a_heap, unsigned long long a_newSize);

	void CheckExpand(void* a_heap)
	{
		if (m_table == 0)
			FUN_14242a540(a_heap, 8);
		else if (m_table->m_entryCount * 5 > (m_table->m_sizeMask + 1) * 4)
			FUN_14242a540(a_heap, (m_table->m_sizeMask + 1) * 2);
	}

	void FUN_142424660(void* a_heap, const HashValue_142424660& a_key, unsigned long long a_hashValue);
};

void HashSet_142424660::FUN_142424660(void* a_heap, const HashValue_142424660& a_key, unsigned long long a_hashValue)
{
	CheckExpand(a_heap);

	a_hashValue &= m_table->m_sizeMask;
	m_table->m_entryCount++;

	long long index = a_hashValue;
	HashEntry_142424660* naturalEntry = &E(index);

	if (naturalEntry->IsEmpty())
	{
		::new (naturalEntry) HashEntry_142424660(a_key, -1);
	}
	else
	{
		long long blankIndex = index;
		do
		{
			blankIndex = (blankIndex + 1) & m_table->m_sizeMask;
		} while (!E(blankIndex).IsEmpty());

		HashEntry_142424660* blankEntry = &E(blankIndex);

		if (naturalEntry->GetCachedHash() == (unsigned long long)index)
		{
			::new (blankEntry) HashEntry_142424660(*naturalEntry);
			naturalEntry->m_value = a_key;
			naturalEntry->m_nextInChain = blankIndex;
		}
		else
		{
			long long collidedIndex = naturalEntry->GetCachedHash();
			for (;;)
			{
				HashEntry_142424660* e = &E(collidedIndex);
				if (e->m_nextInChain == index)
				{
					::new (blankEntry) HashEntry_142424660(*naturalEntry);
					e->m_nextInChain = blankIndex;
					break;
				}
				collidedIndex = e->m_nextInChain;
			}
			naturalEntry->m_value = a_key;
			naturalEntry->m_nextInChain = -1;
		}
	}

	naturalEntry->SetCachedHash(a_hashValue);
}
}   // namespace f4m_142424660

// @f4 0x1424247e0
namespace f4m_1424247e0 {
// src: PC_PDB_2019 0x1424247e0
// Scaleform HashSetBase<unsigned short>::findIndex: -1 for an empty table, otherwise hashes the key bytes and
// returns the index of the matching entry in its bucket chain, or -1.

namespace Scaleform
{
template <class C>
class FixedSizeHash
{
public:
    unsigned __int64 operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        unsigned __int64 size = sizeof(C);
        unsigned __int64 h = 5381;
        while (size > 0)
        {
            size--;
            h = ((h << 16) + (h << 6) - h) + (unsigned __int64)p[size];
        }
        return h;
    }
};

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return data.GetHash();
        }
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    bool operator==(const C& key) const { return First == key; }
    unsigned __int64 GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndex(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = HashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        for (;;)
        {
            if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
                return index;
            index = e->NextInChain;
            if (index == (unsigned __int64)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType* pTable;
};

template <>
template <>
__int64 HashSetBase<unsigned short, FixedSizeHash<unsigned short>, FixedSizeHash<unsigned short>, AllocatorGH<unsigned short, 2>,
                    HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> > >::findIndex<unsigned short>(const unsigned short& key) const
{
    if (!pTable)
        return -1;
    unsigned __int64 hashValue = FixedSizeHash<unsigned short>()(key) & pTable->SizeMask;
    return findIndexCore(key, hashValue);
}
}
}   // namespace f4m_1424247e0

// @f4 0x142424870
namespace f4m_142424870 {
struct Holder
{
    uint8_t unknown000[0x8];
    uint64_t mask;
};

struct Argument
{
    uint8_t unknown000[0x8];
    uint32_t value;
};

struct Object
{
    Holder* holder;
};

int64_t FUN_142424900(Object* object, Argument* argument, uint64_t masked);

int64_t FUN_142424870(Object* object, Argument* argument)
{
    Holder* holder = object->holder;
    if (holder == 0)
        return -1;
    uint64_t masked = argument->value & holder->mask;
    return FUN_142424900(object, argument, masked);
}
}   // namespace f4m_142424870

// @f4 0x142424890
namespace f4m_142424890 {
struct Holder
{
    uint8_t unknown000[0x8];
    uint64_t mask;
};

struct Argument
{
    uint8_t unknown000[0x8];
    uint32_t value;
};

struct Object
{
    Holder* holder;
};

int64_t FUN_1424249a0(Object* object, Argument* argument, uint64_t masked);

int64_t FUN_142424890(Object* object, Argument* argument)
{
    Holder* holder = object->holder;
    if (holder == 0)
        return -1;
    uint64_t masked = argument->value & holder->mask;
    return FUN_1424249a0(object, argument, masked);
}
}   // namespace f4m_142424890

// @f4 0x1424248b0
namespace f4m_1424248b0 {
// src: reasoned - chained hash lookup returning the entry index.

struct Node
{
    long long m_link;
    long long m_hash;
    unsigned short m_value;
    char m_pad[6];
};

struct Table
{
    char m_header[0x10];
    Node m_nodes[1];
};

struct Self
{
    Table* m_table;
};

long long FUN_1424248b0(Self* self, const unsigned short* key, long long hash)
{
    Table* table = self->m_table;
    long long previous = hash;
    Node* node = &table->m_nodes[hash];

    if (node->m_link == -2)
        goto fail;
    if (node->m_hash != hash)
        goto fail;

    for (;;)
    {
        if (node->m_hash == hash && node->m_value == *key)
            return previous;

        previous = node->m_link;
        if (previous == -1)
            goto fail;

        node = &table->m_nodes[previous];
    }

fail:
    return -1;
}
}   // namespace f4m_1424248b0

// @f4 0x142424900
namespace f4m_142424900 {
// FUN_142424900: finds the index of a key in a chained hash set, starting at the slot of the given hash value. An
// empty slot (next index -2) or a slot that holds another chain's entry answers -1; otherwise the chain is followed
// (next index -1 ends it) until an entry with the same hash value and an equal key (FUN_142426c30 compares the two
// texts with their lengths) is found, whose index is the answer. The set, its entries and the key are private
// stand-ins in own words.

bool FUN_142426c30(const char* text, uint32_t length, const char* otherText, uint32_t otherLength);

struct TextKey
{
    const char* text;
    uint8_t unknown008[0x4];
    uint32_t length;
};

inline bool operator==(const TextKey& key, const TextKey& other)
{
    return FUN_142426c30(key.text, key.length, other.text, other.length);
}

struct HashEntry
{
    bool IsEmpty() const { return next == -2; }

    intptr_t next;   // the next entry of the chain, -1 at its end, -2 when the slot is empty
    uintptr_t hash;
    TextKey value;
};

struct HashTable
{
    uint8_t unknown000[0x10];
    HashEntry entries[1];
};

class HashSet
{
public:
    intptr_t FUN_142424900(const TextKey& key, uintptr_t hash) const;

    HashTable* table;
};

intptr_t HashSet::FUN_142424900(const TextKey& key, uintptr_t hash) const
{
    intptr_t index = hash;
    const HashEntry* entry = &table->entries[index];
    if (entry->IsEmpty() || entry->hash != static_cast<uintptr_t>(index))
        return -1;
    for (;;)
    {
        if (entry->hash == hash && entry->value == key)
            return index;
        index = entry->next;
        if (index == -1)
            break;
        entry = &table->entries[index];
    }
    return -1;
}
}   // namespace f4m_142424900

// @f4 0x1424249a0
namespace f4m_1424249a0 {
// src: PDB 1.10.155
// Scaleform::HashSetBase<Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::AllocatorGH<Scaleform::GFx::FontCompactor::ContourKeyType,261>,Scaleform::HashsetCachedEntry<Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType> >::findIndexCore<Scaleform::GFx::FontCompactor::GlyphKeyType>

struct FUN_1424249a0_TableType
{
	unsigned __int64 EntryCount;
	unsigned __int64 SizeMask;
};

struct FUN_1424249a0_HashSetBase
{
	FUN_1424249a0_TableType* pTable;
};

struct FUN_1424249a0_GlyphKeyType
{
	void* pFont;
	unsigned int pad8;
	unsigned int DataStart;
};

extern "C" bool FUN_1424269a0(void* fontCompactor, unsigned int glyphIndex, void* pFont, unsigned int dataStart);

unsigned __int64 FUN_1424249a0(FUN_1424249a0_HashSetBase* thisPtr, const FUN_1424249a0_GlyphKeyType* key, unsigned __int64 hashValue)
{
	FUN_1424249a0_TableType* entry = &thisPtr->pTable[2 * hashValue + 1];
	unsigned __int64 entryCount = hashValue;

	if (entry->EntryCount == (unsigned __int64)-2 || entry->SizeMask != hashValue)
	{
		return (unsigned __int64)-1;
	}

	while (entry->SizeMask != hashValue ||
		!FUN_1424269a0((void*)entry[1].EntryCount, ((unsigned int*)&entry[1].SizeMask)[1], key->pFont, key->DataStart))
	{
		entryCount = entry->EntryCount;
		if (entry->EntryCount == (unsigned __int64)-1)
		{
			return (unsigned __int64)-1;
		}
		entry = &thisPtr->pTable[2 * entryCount + 1];
	}

	return entryCount;
}
}   // namespace f4m_1424249a0

// @f4 0x142424cc0
namespace f4m_142424cc0 {
// src: PC_PDB_2019 0x142424cc0
//
// Scaleform::GFx::FontCompactor::FontCompactor: builds a font compactor around
// the path data array the caller owns. The encoder and the decoder both work on
// that array; every table the compactor keeps starts out empty.

// The compactor's virtual table in the game image.
extern void* DAT_142f1ae58;

namespace Scaleform {

// Array whose elements are grouped in pages of PageSize, allocated on demand.
template <class T, int PageShift, int PageSize, int Stat>
class ArrayPagedPOD
{
public:
    ArrayPagedPOD() : Size(0), PageCount(0), Reserved(0), pPages(0) {}

private:
    void*    pAllocator;   // 0x00
    uint64_t Size;         // 0x08
    uint64_t PageCount;    // 0x10
    uint64_t Reserved;     // 0x18
    T**      pPages;       // 0x20
};

// Paged array the compacted path data is written to.
template <class T, int PageShift, int PageSize, int Stat>
class ArrayPagedLH_POD
{
public:
    void Clear() { Size = 0; }

private:
    void*    pAllocator;   // 0x00
    uint64_t Size;         // 0x08
};

// Writes path data into the array it is bound to.
template <class Array>
class PathDataEncoder
{
public:
    PathDataEncoder(Array* data) : pData(data) {}

private:
    Array* pData;          // 0x00
};

// Reads path data back from the array it is bound to.
template <class Array>
class PathDataDecoder
{
public:
    PathDataDecoder(Array* data) : pData(data) {}

private:
    Array* pData;          // 0x00
};

// A hash set of one table; a set with no table is empty.
class HashSet
{
public:
    HashSet() : pTable(0) {}

private:
    void* pTable;          // 0x00
};

namespace GFx {

struct VertexType { short x; short y; };
struct ContourType { unsigned int DataStart; unsigned int DataSize; };
struct GlyphInfoType { unsigned int Data[4]; };
struct KerningPairType { unsigned short First; unsigned short Second; short Adjust; };

// The reference-counted base of game objects: the object's virtual table
// pointer followed by its reference count.
template <class C, int Stat>
class RefCountBaseNTS
{
public:
    explicit RefCountBaseNTS(void* vtable) : RefCount(1) { pVTable = vtable; }

protected:
    void* pVTable;           // 0x00
private:
    unsigned int RefCount;   // 0x08
};

class FontCompactor : public RefCountBaseNTS<FontCompactor, 261>
{
public:
    FontCompactor(ArrayPagedLH_POD<unsigned char, 12, 256, 261>& data);

private:
    PathDataEncoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > Encoder;   // 0x10
    PathDataDecoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > Decoder;   // 0x18
    HashSet ContourHash;                                          // 0x20
    HashSet GlyphHash;                                            // 0x28
    ArrayPagedPOD<VertexType, 5, 64, 261>      TmpVertices;       // 0x30
    ArrayPagedPOD<ContourType, 5, 64, 261>     TmpContours;       // 0x58
    ArrayPagedPOD<VertexType, 5, 64, 261>      TmpContour;        // 0x80
    HashSet GlyphCodes;                                           // 0xa8
    ArrayPagedPOD<GlyphInfoType, 5, 64, 261>   GlyphInfoTable;    // 0xb0
    ArrayPagedPOD<KerningPairType, 5, 64, 261> KerningTable;      // 0xd8
    unsigned int FontMetricsPos;       // 0x100
    unsigned int FontNumGlyphs;        // 0x104
    unsigned int FontTotalGlyphBytes;  // 0x108
    unsigned int FontStartGlyphs;      // 0x10c
};

FontCompactor::FontCompactor(ArrayPagedLH_POD<unsigned char, 12, 256, 261>& data)
    : RefCountBaseNTS<FontCompactor, 261>(&DAT_142f1ae58), Encoder(&data), Decoder(&data)
{
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142424cc0

// @f4 0x142424d70
namespace f4m_142424d70 {
// A record of a pointer and two 32-bit values.
struct PointerAndPair_142424d70
{
	void* m_pointer;        // 00
	unsigned int m_first;   // 08
	unsigned int m_second;  // 0C

	PointerAndPair_142424d70* FUN_142424d70(void* a_pointer, unsigned int a_first, unsigned int a_second);
};

// Sets the pointer and both values; returns this record.
PointerAndPair_142424d70* PointerAndPair_142424d70::FUN_142424d70(void* a_pointer, unsigned int a_first, unsigned int a_second)
{
	m_pointer = a_pointer;
	m_first = a_first;
	m_second = a_second;
	return this;
}
}   // namespace f4m_142424d70

// @f4 0x142424d80
namespace f4m_142424d80 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_142424d80(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_142424d80

// @f4 0x142424d90
namespace f4m_142424d90 {
void FUN_142425c30();

void FUN_142424d90(void)
{
    FUN_142425c30();
    return;
}
}   // namespace f4m_142424d90

// @f4 0x142424da0
namespace f4m_142424da0 {
void FUN_142425cb0();

void FUN_142424da0(void)
{
    FUN_142425cb0();
    return;
}
}   // namespace f4m_142424da0

// @f4 0x142424db0
namespace f4m_142424db0 {
void FUN_142425d30();

void FUN_142424db0(void)
{
    FUN_142425d30();
    return;
}
}   // namespace f4m_142424db0

// @f4 0x142424dc0
namespace f4m_142424dc0 {
void FUN_142425db0();

void FUN_142424dc0(void)
{
    FUN_142425db0();
    return;
}
}   // namespace f4m_142424dc0

// @f4 0x142424dd0
namespace f4m_142424dd0 {
void FUN_142425c30();

void FUN_142424dd0(void)
{
    FUN_142425c30();
    return;
}
}   // namespace f4m_142424dd0

// @f4 0x142424de0
namespace f4m_142424de0 {
void FUN_142425cb0();

void FUN_142424de0(void)
{
    FUN_142425cb0();
    return;
}
}   // namespace f4m_142424de0

// @f4 0x142424df0
namespace f4m_142424df0 {
void FUN_142425d30();

void FUN_142424df0(void)
{
    FUN_142425d30();
    return;
}
}   // namespace f4m_142424df0

// @f4 0x142424e00
namespace f4m_142424e00 {
void FUN_142425db0();

void FUN_142424e00(void)
{
    FUN_142425db0();
    return;
}
}   // namespace f4m_142424e00

// @f4 0x142424e10
namespace f4m_142424e10 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_142424e10(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            DAT_146577eb0->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_142424e10

// @f4 0x142424e70
namespace f4m_142424e70 {
extern "C" {
extern void* DAT_146577eb0;
}

struct AllocVtbl {
    void* reserved[12];
    void (*deallocate)(void*, void*);
};

struct Allocator {
    AllocVtbl* vtbl;
};

struct Element {
    int64_t index;
    int64_t unk08;
    int64_t unk10;
    int64_t unk18;
};

struct Block {
    void* unk00;
    uint64_t count;
    Element elements[1];
};

struct Target {
    Block* data;
};

void FUN_142424e70(Target* self)
{
    if (self->data) {
        uint64_t n = self->data->count;
        for (uint64_t i = 0; i <= n; ++i) {
            if (self->data->elements[i].index != -2) {
                self->data->elements[i].index = -2;
            }
        }
        if (self->data) {
            Allocator* alloc = (Allocator*)DAT_146577eb0;
            alloc->vtbl->deallocate(alloc, self->data);
        }
        self->data = nullptr;
    }
}
}   // namespace f4m_142424e70

// @f4 0x142424ed0
namespace f4m_142424ed0 {
// Clears every slot of an open-addressed table (marks it empty) and frees the table block.

class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct WideTableEntry_142424ed0
{
    unsigned long long key;
    void* value;
    void* extra;
    void* next;
};

struct TableData_1420691b0_142424ed0
{
    void* reserved;
    unsigned long long lastIndex;
    WideTableEntry_142424ed0 entries[1];
};

struct WideTableOwner_142424ed0
{
    TableData_1420691b0_142424ed0* data;
};

void FUN_142424ed0(WideTableOwner_142424ed0* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        if (owner->data != 0)
        {
            DAT_146577eb0->Deallocate(owner->data);
        }
        owner->data = 0;
    }
}
}   // namespace f4m_142424ed0

// @f4 0x142424f30
namespace f4m_142424f30 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_142424f30(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            DAT_146577eb0->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_142424f30

// @f4 0x142424f90
namespace f4m_142424f90 {
// Clears every slot of an open-addressed table (marks it empty) and frees the table block.

class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct WideTableEntry_142424f90
{
    unsigned long long key;
    void* value;
    void* extra;
    void* next;
};

struct TableData_1420691b0_142424f90
{
    void* reserved;
    unsigned long long lastIndex;
    WideTableEntry_142424f90 entries[1];
};

struct WideTableOwner_142424f90
{
    TableData_1420691b0_142424f90* data;
};

void FUN_142424f90(WideTableOwner_142424f90* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        if (owner->data != 0)
        {
            DAT_146577eb0->Deallocate(owner->data);
        }
        owner->data = 0;
    }
}
}   // namespace f4m_142424f90

// @f4 0x142424ff0
namespace f4m_142424ff0 {
struct ResourceHeap;
struct ResourceHeapDispatch
{
    void* allocationMethods[12];
    void (*free)(ResourceHeap* heap, void* memory);
};

struct ResourceHeap
{
    const ResourceHeapDispatch* dispatch;
    void Free(void* memory) { dispatch->free(this, memory); }
};

extern ResourceHeap* DAT_146577eb0;

struct ResourceHashEntry
{
    static const intptr_t Empty = -2;
    intptr_t next;
    size_t hash;
    const void* key;
    void* value;

    void Clear()
    {
        if (next != Empty)
            next = Empty;
    }
};

struct ResourceHashStorage
{
    size_t count;
    size_t bucketMask;
    ResourceHashEntry entries[1];
};

struct ResourceHash
{
    ResourceHashStorage* storage;

    void FUN_142424ff0();
};

void ResourceHash::FUN_142424ff0()
{
    if (storage)
    {
        const size_t mask = storage->bucketMask;
        for (size_t index = 0; index <= mask; ++index)
            storage->entries[index].Clear();

        ResourceHashStorage* allocation = storage;
        if (allocation)
            DAT_146577eb0->Free(allocation);
        storage = 0;
    }
}
}   // namespace f4m_142424ff0
