// src/f4staging/f4blk_1421e0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421ef900
namespace f4m_1421ef900 {
// src: PC_PDB_2019 0x1421ef900
// Scaleform HashSetBase<unsigned int>::findIndex: -1 for an empty table, otherwise hashes the key bytes and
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
struct AllocatorLH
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
__int64 HashSetBase<unsigned int, FixedSizeHash<unsigned int>, FixedSizeHash<unsigned int>, AllocatorLH<unsigned int, 2>,
                    HashsetCachedEntry<unsigned int, FixedSizeHash<unsigned int> > >::findIndex<unsigned int>(const unsigned int& key) const
{
    if (!pTable)
        return -1;
    unsigned __int64 hashValue = FixedSizeHash<unsigned int>()(key) & pTable->SizeMask;
    return findIndexCore(key, hashValue);
}
}
}   // namespace f4m_1421ef900

// @f4 0x1421ef990
namespace f4m_1421ef990 {
namespace Scaleform
{
namespace Render
{
struct ShapeMeshProvider;  // src: PC_PDB_2019 0x1421ef990
} // namespace Render

struct ShapeMeshProviderPtr  // src: PDB 1.10.155
{
    Render::ShapeMeshProvider* pObject;  // 0x00
    Render::ShapeMeshProvider** pPrev;   // 0x08
};

struct HashsetCachedNodeEntry  // src: PDB 1.10.155
{
    unsigned __int64 NextInChain;  // 0x00
    unsigned __int64 HashValue;    // 0x08
    ShapeMeshProviderPtr Value;    // 0x10
};

struct TableType  // src: PDB 1.10.155
{
    unsigned __int64 EntryCount;        // 0x00
    unsigned __int64 SizeMask;          // 0x08
    HashsetCachedNodeEntry Entries[1];  // 0x10
};

struct HashSetBase  // src: PDB 1.10.155
{
    TableType* pTable;  // 0x00
};
} // namespace Scaleform

// HashSetBase<...>::findIndexAlt  // src: PC_PDB_2019 0x1421ef990
unsigned __int64 FUN_1421ef990(Scaleform::HashSetBase* self,
                               Scaleform::Render::ShapeMeshProvider* const& key)
{
    Scaleform::TableType* pTable = self->pTable;
    if (pTable == nullptr)
        return (unsigned __int64)-1;

    const unsigned __int8* pKeyBytes = (const unsigned __int8*)&key;
    unsigned __int64 remaining = 8;
    unsigned __int64 hash = 5381;
    do
    {
        hash = hash * 65599 + pKeyBytes[--remaining];
    } while (remaining != 0);

    unsigned __int64 hashIndex = hash & pTable->SizeMask;
    unsigned __int64 index = hashIndex;
    Scaleform::HashsetCachedNodeEntry* entry = &pTable->Entries[index];
    if (entry->NextInChain == (unsigned __int64)-2 || entry->HashValue != hashIndex)
    {
        index = (unsigned __int64)-1;
    }
    else
    {
        while (entry->HashValue != hashIndex || entry->Value.pObject != key)
        {
            index = entry->NextInChain;
            if (index == (unsigned __int64)-1)
            {
                index = (unsigned __int64)-1;
                break;
            }
            entry = &pTable->Entries[index];
        }
    }
    return index;
}
}   // namespace f4m_1421ef990

// @f4 0x1421efa20
namespace f4m_1421efa20 {
struct SFString_1422e4560
{
    struct DataDesc
    {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
        uint64_t GetSize() const { return Size & 0x7FFFFFFFFFFFFFFFull; }
    };
    union DataDescUnion
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };
    DataDescUnion u;
    DataDesc* GetData() const
    {
        DataDescUnion d;
        d.pData = u.pData;
        d.HeapTypeBits = (d.HeapTypeBits & ~(uint64_t)3);
        return d.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

struct NoCaseKey_1422e4560
{
    const SFString_1422e4560* pStr;
};

uint64_t FUN_142124630(const void* pdata, uint64_t size, uint64_t seed);

struct TableType_1422e4560
{
    uint64_t EntryCount;
    uint64_t SizeMask;
};

struct HashSet_1422e4560
{
    TableType_1422e4560* pTable;
    int64_t FUN_1421efce0(const NoCaseKey_1422e4560& key, uint64_t hashValue) const;
    int64_t FUN_1422e4560(const NoCaseKey_1422e4560& key) const;
};

inline uint64_t AltHash_1422e4560(const NoCaseKey_1422e4560& key)
{
    return FUN_142124630(key.pStr->ToCStr(), key.pStr->GetSize(), 5381);
}

int64_t HashSet_1422e4560::FUN_1422e4560(const NoCaseKey_1422e4560& key) const
{
    if (!pTable)
        return -1;
    uint64_t hashValue = AltHash_1422e4560(key) & pTable->SizeMask;
    return FUN_1421efce0(key, hashValue);
}
}   // namespace f4m_1421efa20

// @f4 0x1421efa90
namespace f4m_1421efa90 {
struct SFString_1421efa90
{
    struct DataDesc
    {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
        uint64_t GetSize() const { return Size & 0x7FFFFFFFFFFFFFFFull; }
    };
    union DataDescUnion
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };
    DataDescUnion u;
    DataDesc* GetData() const
    {
        DataDescUnion d;
        d.pData = u.pData;
        d.HeapTypeBits = (d.HeapTypeBits & ~(uint64_t)3);
        return d.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

struct NoCaseKey_1421efa90
{
    const SFString_1421efa90* pStr;
};

uint64_t FUN_142124630(const void* pdata, uint64_t size, uint64_t seed);

struct TableType_1421efa90
{
    uint64_t EntryCount;
    uint64_t SizeMask;
};

struct HashSet_1421efa90
{
    TableType_1421efa90* pTable;
    int64_t FUN_1421efd90(const NoCaseKey_1421efa90& key, uint64_t hashValue) const;
    int64_t FUN_1421efa90(const NoCaseKey_1421efa90& key) const;
};

inline uint64_t AltHash_1421efa90(const NoCaseKey_1421efa90& key)
{
    return FUN_142124630(key.pStr->ToCStr(), key.pStr->GetSize(), 5381);
}

int64_t HashSet_1421efa90::FUN_1421efa90(const NoCaseKey_1421efa90& key) const
{
    if (!pTable)
        return -1;
    uint64_t hashValue = AltHash_1421efa90(key) & pTable->SizeMask;
    return FUN_1421efd90(key, hashValue);
}
}   // namespace f4m_1421efa90

// @f4 0x1421efb00
namespace f4m_1421efb00 {
struct SFString_1421efb00
{
    struct DataDesc
    {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
        uint64_t GetSize() const { return Size & 0x7FFFFFFFFFFFFFFFull; }
    };
    union DataDescUnion
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };
    DataDescUnion u;
    DataDesc* GetData() const
    {
        DataDescUnion d;
        d.pData = u.pData;
        d.HeapTypeBits = (d.HeapTypeBits & ~(uint64_t)3);
        return d.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

struct NoCaseKey_1421efb00
{
    const SFString_1421efb00* pStr;
};

uint64_t FUN_142124630(const void* pdata, uint64_t size, uint64_t seed);

struct TableType_1421efb00
{
    uint64_t EntryCount;
    uint64_t SizeMask;
};

struct HashSet_1421efb00
{
    TableType_1421efb00* pTable;
    int64_t FUN_1421efe40(const NoCaseKey_1421efb00& key, uint64_t hashValue) const;
    int64_t FUN_1421efb00(const NoCaseKey_1421efb00& key) const;
};

inline uint64_t AltHash_1421efb00(const NoCaseKey_1421efb00& key)
{
    return FUN_142124630(key.pStr->ToCStr(), key.pStr->GetSize(), 5381);
}

int64_t HashSet_1421efb00::FUN_1421efb00(const NoCaseKey_1421efb00& key) const
{
    if (!pTable)
        return -1;
    uint64_t hashValue = AltHash_1421efb00(key) & pTable->SizeMask;
    return FUN_1421efe40(key, hashValue);
}
}   // namespace f4m_1421efb00

// @f4 0x1421efba0
namespace f4m_1421efba0 {
namespace Scaleform {

class StringLH {
public:
    void* pData;
};

template <class T>
class FixedSizeHash {
public:
    static size_t SDBM_Hash(const void* dataIn, size_t size, size_t seed = 5381)
    {
        const unsigned char* data = static_cast<const unsigned char*>(dataIn);
        size_t h = seed;
        while (size > 0) {
            --size;
            h = (h << 16) + (h << 6) - h + static_cast<size_t>(data[size]);
        }
        return h;
    }

    size_t operator()(const T& data) const
    {
        return SDBM_Hash(&data, sizeof(T));
    }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    struct NodeHashF {
        template <class K>
        size_t operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    struct NodeAltHashF {
        template <class K>
        size_t operator()(const K& data) const
        {
            return HashF()(data);
        }
    };
};

template <class T, int SID>
struct AllocatorLH {
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    intptr_t NextInChain;
    size_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    size_t GetCachedHash(size_t) const { return HashValue; }
};

namespace GFx {

class ResourceId {
public:
    unsigned long Id;

    bool operator==(const ResourceId& other) const
    {
        return Id == other.Id;
    }
};

}

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
    };

    TableType* pTable;

    const Entry& E(size_t index) const
    {
        return reinterpret_cast<const Entry*>(pTable + 1)[index];
    }

private:
    template <class K>
    __int64 findIndexAlt(const K& key) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
__int64 HashSetBase<C, HashF, AltHashF, Allocator, Entry>::findIndexAlt(const K& key) const
{
    if (pTable == 0)
        return -1;

    size_t hashValue = AltHashF()(key) & pTable->SizeMask;
    __int64 index = static_cast<__int64>(hashValue);
    const Entry* e = &E(static_cast<size_t>(index));
    if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != hashValue)
        return -1;

    for (;;) {
        if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value.First == key)
            return index;

        index = e->NextInChain;
        if (index == -1)
            break;

        e = &E(static_cast<size_t>(index));
    }

    return -1;
}

typedef HashNode<GFx::ResourceId, StringLH, FixedSizeHash<GFx::ResourceId> > ResourceIdNode;
typedef HashSetBase<
    ResourceIdNode,
    ResourceIdNode::NodeHashF,
    ResourceIdNode::NodeAltHashF,
    AllocatorLH<GFx::ResourceId, 2>,
    HashsetCachedNodeEntry<ResourceIdNode, ResourceIdNode::NodeHashF>
> ResourceIdHashSetBase;

// src: PC_PDB_2019 0x1421efba0
template <>
template <>
__int64 ResourceIdHashSetBase::findIndexAlt<GFx::ResourceId>(const GFx::ResourceId& key) const
{
    if (pTable == 0)
        return -1;

    size_t hashValue = ResourceIdNode::NodeAltHashF()(key) & pTable->SizeMask;
    __int64 index = static_cast<__int64>(hashValue);
    const HashsetCachedNodeEntry<ResourceIdNode, ResourceIdNode::NodeHashF>* e = &E(static_cast<size_t>(index));
    if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != hashValue) {
        index = -1;
    } else {
        for (;;) {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value.First == key)
                break;

            index = e->NextInChain;
            if (index == -1) {
                index = -1;
                break;
            }

            e = &E(static_cast<size_t>(index));
        }
    }

    return index;
}

}
}   // namespace f4m_1421efba0

// @f4 0x1421efc30
namespace f4m_1421efc30 {
struct Node_1421efc30 {
    int64_t next;     
    uint64_t key;     
    uint32_t value;   
    uint32_t unk14;
};

int64_t FUN_1421efc30(void** containerPtr, uint32_t* keyPtr, uint64_t index)
{
    uint64_t* entries = (uint64_t*)*containerPtr;
    int64_t result = index;

    Node_1421efc30* node = (Node_1421efc30*)&entries[(index + 1) * 3 - 1];
    if (node->next != -2 && node->key == index)
    {
        for (;;)
        {
            if (node->key == index && node->value == *keyPtr)
                return result;

            int64_t next = node->next;
            if (next == -1)
                break;

            result = next;
            node = (Node_1421efc30*)&entries[(next + 1) * 3 - 1];
        }
    }

    return -1;
}
}   // namespace f4m_1421efc30

// @f4 0x1421efc80
namespace f4m_1421efc80 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ShapeMeshProvider;

struct HashNode
{
    intptr_t next;
    uintptr_t hash;
    ShapeMeshProvider* value;
    uint8_t unknown018[0x8];
};

struct HashTable
{
    uint8_t unknown000[0x10];
    HashNode entries[1];
};

class HashSetBase
{
public:
    int64_t FUN_1421efc80(ShapeMeshProvider* const& key, uintptr_t hash) const;
    HashTable* table;
};

int64_t HashSetBase::FUN_1421efc80(ShapeMeshProvider* const& key, uintptr_t hash) const
{
    HashTable* table = this->table;
    HashNode* entry = &table->entries[hash];
    uintptr_t index = hash;
    if (entry->next == -2 || entry->hash != hash)
        return -1;
    while (true)
    {
        if (entry->hash == hash && entry->value == key)
            return index;
        index = entry->next;
        if (index == -1)
            return -1;
        entry = &table->entries[index];
    }
}
}   // namespace f4m_1421efc80

// @f4 0x1421efce0
namespace f4m_1421efce0 {
namespace Scaleform
{
	typedef size_t UPInt;
	typedef __int64 SPInt;

	template <class T, int SID> struct AllocatorGH
	{
	};

	// src: Scaleform 4 SDK (SF_String.h)
	class String
	{
	public:
		enum
		{
			HeapTypeMask = 3
		};

		struct DataDesc
		{
			enum
			{
				Size_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1)
			};

			UPInt GetSize() const { return Size & ~((UPInt)1 << Size_LengthIsSizeShift); }

			UPInt Size;
			volatile int RefCount;
			char Data[1];
		};

		union DataDescUnion
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};

		DataDesc* GetData() const
		{
			DataDescUnion u;
			u.pData = pData;
			u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HeapTypeMask);
			return u.pData;
		}
		UPInt GetSize() const { return GetData()->GetSize(); }
		const char* ToCStr() const { return GetData()->Data; }

		static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);
		static int CompareNoCase(const char* a, const char* b);

		struct NoCaseKey
		{
			const String* pStr;
		};

		bool operator==(const NoCaseKey& strKey) const { return CompareNoCase(ToCStr(), strKey.pStr->ToCStr()) == 0; }

		struct NoCaseHashFunctor
		{
			UPInt operator()(const String& data) const
			{
				UPInt size = data.GetSize();
				const char* chars = data.ToCStr();
				return BernsteinHashFunctionCIS(chars, size);
			}
		};

		union
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};
	};

	// src: Scaleform 4 SDK (SF_Hash.h)
	template <class C, class U, class HashF> struct HashNode
	{
		C First;
		U Second;

		template <class K> bool operator==(const K& data) const { return First == data; }

		struct NodeHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};

		struct NodeAltHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};
	};

	// src: Scaleform 4 SDK (SF_Hash.h)
	template <class C, class HashF> class HashsetCachedNodeEntry
	{
	public:
		bool IsEmpty() const { return NextInChain == -2; }
		UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }

		SPInt NextInChain;
		UPInt HashValue;
		C Value;
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry> class HashSetBase
	{
	public:
		struct TableType
		{
			UPInt EntryCount;
			UPInt SizeMask;
		};

		template <class K> SPInt findIndexCore(const K& key, UPInt hashValue) const
		{
			UPInt index = hashValue;
			const Entry* e = &E(index);

			if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
				return -1;

			while (1)
			{
				if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
				{
					return index;
				}

				index = e->NextInChain;
				if (index == (UPInt)-1)
					break;

				e = &E(index);
			}
			return -1;
		}

	private:
		const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

		TableType* pTable;
	};

	typedef HashNode<String, bool, String::NoCaseHashFunctor> NodeT;

	// src: PC_PDB_2019 0x1421efce0 (Scaleform 4 GFx_MovieDef.cpp)
	template SPInt HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorGH<bool, 2>,
		HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> >::findIndexCore<String::NoCaseKey>(const String::NoCaseKey& key, UPInt hashValue) const;
}
}   // namespace f4m_1421efce0

// @f4 0x1421efd90
namespace f4m_1421efd90 {
namespace Scaleform
{
	typedef size_t UPInt;
	typedef __int64 SPInt;

	template <class T, int SID> struct AllocatorLH
	{
	};

	// src: Scaleform 4 SDK (SF_String.h)
	class String
	{
	public:
		enum
		{
			HeapTypeMask = 3
		};

		struct DataDesc
		{
			enum
			{
				Size_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1)
			};

			UPInt GetSize() const { return Size & ~((UPInt)1 << Size_LengthIsSizeShift); }

			UPInt Size;
			volatile int RefCount;
			char Data[1];
		};

		union DataDescUnion
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};

		DataDesc* GetData() const
		{
			DataDescUnion u;
			u.pData = pData;
			u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HeapTypeMask);
			return u.pData;
		}
		UPInt GetSize() const { return GetData()->GetSize(); }
		const char* ToCStr() const { return GetData()->Data; }

		static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);
		static int CompareNoCase(const char* a, const char* b);

		struct NoCaseKey
		{
			const String* pStr;
		};

		struct NoCaseHashFunctor
		{
			UPInt operator()(const String& data) const
			{
				UPInt size = data.GetSize();
				const char* chars = data.ToCStr();
				return BernsteinHashFunctionCIS(chars, size);
			}
		};

		union
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};
	};

	// src: Scaleform 4 SDK (SF_StringHash.h)
	template <class U, class HashF> struct StringLH_HashNode
	{
		String First;
		U Second;

		template <class K> bool operator==(const K& key) const
		{
			return String::CompareNoCase(First.ToCStr(), key.pStr->ToCStr()) == 0;
		}

		struct NodeHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};

		struct NodeAltHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};
	};

	// src: Scaleform 4 SDK (SF_Hash.h)
	template <class C, class HashF> class HashsetCachedNodeEntry
	{
	public:
		bool IsEmpty() const { return NextInChain == -2; }
		UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }

		SPInt NextInChain;
		UPInt HashValue;
		C Value;
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry> class HashSetBase
	{
	public:
		struct TableType
		{
			UPInt EntryCount;
			UPInt SizeMask;
		};

		template <class K> SPInt findIndexCore(const K& key, UPInt hashValue) const
		{
			UPInt index = hashValue;
			const Entry* e = &E(index);

			if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
				return -1;

			while (1)
			{
				if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
				{
					return index;
				}

				index = e->NextInChain;
				if (index == (UPInt)-1)
					break;

				e = &E(index);
			}
			return -1;
		}

	private:
		const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

		TableType* pTable;
	};

	typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> NodeT;

	// src: PC_PDB_2019 0x1421efd90 (Scaleform 4 GFx_MovieDef.cpp)
	template SPInt HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<unsigned int, 2>,
		HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> >::findIndexCore<String::NoCaseKey>(const String::NoCaseKey& key, UPInt hashValue) const;
}
}   // namespace f4m_1421efd90

// @f4 0x1421efe40
namespace f4m_1421efe40 {
// src: PC_PDB_2019 0x1421efe40 (function name, class names)
// src: PDB 1.10.155 (member, parameter, helper and template names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, DataDesc with its Data member (the bytes before it are not read), NoCaseKey with its pStr member, DataDescUnion, the
    // members pData and HeapTypeBits, CompareNoCase, operator==, ToCStr, GetData): a counted string whose data
    // pointer carries the heap type in its low bits
    class String
    {
    public:
        struct DataDesc
        {
            unsigned char unknown000[0xc];
            char Data[1];
        };

        struct NoCaseKey
        {
            const String* pStr;
        };

        static int CompareNoCase(const char* str1, const char* str2);

        bool operator==(const NoCaseKey& strKey) const
        {
            return CompareNoCase(ToCStr(), strKey.pStr->ToCStr()) == 0;
        }

        // the low two bits carry the heap type and are cleared to reach the data
        DataDesc* GetData() const
        {
            DataDescUnion parts;
            parts.pData = pData;
            parts.HeapTypeBits = (parts.HeapTypeBits & ~static_cast<unsigned __int64>(3));
            return parts.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }

        struct NoCaseHashFunctor
        {
        };

    private:
        union DataDescUnion
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };

        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (class and its base)
    class StringLH : public String
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class and its layout); not read here
        class ResourceHandle
        {
        public:
            unsigned char unknown000[0x10];
        };
    }

    // src: PDB 1.10.155 (struct, members First and Second, the key-equality template, NodeHashF, NodeAltHashF)
    template <class T, class Hashing>
    struct StringLH_HashNode
    {
        template <class Probe>
        bool operator==(const Probe& other) const { return First == other; }

        struct NodeHashF
        {
        };

        struct NodeAltHashF
        {
        };

        StringLH First;
        T Second;
    };

    // src: PDB 1.10.155 (struct)
    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members NextInChain, HashValue and Value, IsEmpty, GetCachedHash)
    template <class Item, class Hashing>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        Item Value;
    };

    // src: PDB 1.10.155 (members pTable, TableType with EntryCount and SizeMask, E, findIndexCore)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        TableType* pTable;

    private:
        // the entries follow the table's header
        const EntryType& E(unsigned __int64 index) const { return reinterpret_cast<const EntryType*>(pTable + 1)[index]; }

        template <class Probe>
        __int64 findIndexCore(const Probe& key, unsigned __int64 hashValue) const;
    };

    typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> ResourceNode;

    template <>
    template <>
    __int64 HashSetBase<ResourceNode, ResourceNode::NodeHashF, ResourceNode::NodeAltHashF,
                        AllocatorLH<GFx::ResourceHandle, 2>,
                        HashsetCachedNodeEntry<ResourceNode, ResourceNode::NodeHashF> >
        ::findIndexCore<String::NoCaseKey>(const String::NoCaseKey& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const HashsetCachedNodeEntry<ResourceNode, ResourceNode::NodeHashF>* entry = &E(index);

        // an empty slot, or one taken by another chain, means the key is not there
        if (entry->IsEmpty() || entry->GetCachedHash(pTable->SizeMask) != index)
        {
            return -1;
        }

        for (;;)
        {
            if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
            {
                return index;
            }

            index = entry->NextInChain;
            if (index == static_cast<unsigned __int64>(-1))
            {
                break;
            }

            entry = &E(index);
        }
        return -1;
    }
}
}   // namespace f4m_1421efe40

// @f4 0x1421effb0
namespace f4m_1421effb0 {
namespace Scaleform
{
namespace GFx
{
class Resource;
class ResourceLib;

class ResourceId
{
public:
    class HashOp
    {
    public:
        size_t operator()(const ResourceId& key) const
        {
            const size_t id = key.Id;
            return (id >> 8) ^ id;
        }
    };

    bool operator==(const ResourceId& key) const { return Id == key.Id; }

private:
    unsigned long Id;
};

class ResourceHandle
{
    Resource* pResource;
    ResourceLib* pLibrary;
};
}

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class T, int Stat>
struct AllocatorLH;

template <class Node, class Hash>
class HashsetNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    size_t GetCachedHash(size_t mask) const { return Hash()(Value) & mask; }

    intptr_t NextInChain;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
private:
    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t hashValue) const;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef HashNode<GFx::ResourceId, GFx::ResourceHandle, GFx::ResourceId::HashOp> ResourceNode;
typedef HashsetNodeEntry<ResourceNode, ResourceNode::NodeHashF> ResourceEntry;
typedef HashSetBase<ResourceNode, ResourceNode::NodeHashF, ResourceNode::NodeAltHashF,
                    AllocatorLH<GFx::ResourceId, 2>, ResourceEntry> ResourceHashSet;

// src: PC_PDB_2019 0x1421effb0
template <>
template <>
intptr_t ResourceHashSet::findIndexCore<GFx::ResourceId>(const GFx::ResourceId& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const ResourceEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != ResourceEntry::Empty &&
        entry->GetCachedHash(table->SizeMask) == hashValue)
    {
        for (;;)
        {
            if (entry->GetCachedHash(table->SizeMask) == hashValue && entry->Value.First == key)
                return index;

            index = entry->NextInChain;
            if (index == ResourceEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return ResourceEntry::EndOfChain;
}
}
}   // namespace f4m_1421effb0
