// src/f4staging/f4blk_1421e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421ed1e0
namespace f4m_1421ed1e0 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1421ed1e0(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        FUN_14210ebf0(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1421ed1e0

// @f4 0x1421ed220
namespace f4m_1421ed220 {
typedef void (*Callback1V)(uint64_t);

int64_t * FUN_1421ed220(int64_t *argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 8)))((uint64_t)(value1 + 0x10));
  }
  *argument1 = *argument2;
  return argument1;
}
}   // namespace f4m_1421ed220

// @f4 0x1421ed270
namespace f4m_1421ed270 {
// src: PC_PDB_2019 0x1421ed2a0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef int              SInt32;

class String {
protected:
    struct DataDesc {
        UPInt           Size;
        volatile SInt32 RefCount;
        char            Data[1];
    };

    enum HeapType {
        HT_Global  = 0,
        HT_Local   = 1,
        HT_Dynamic = 2,
        HT_Mask    = 3
    };

    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData        = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }

public:
    const char* ToCStr() const { return GetData()->Data; }

    static int CompareNoCase(const char* a, const char* b);

    struct NoCaseHashFunctor {
    };

    // Case-insensitive key: the string the node is compared against.
    struct NoCaseKey {
        const String* pStr;
        NoCaseKey(const String& str) : pStr(&str) {}
    };
};

// Case-insensitive comparison of a stored string with a lookup key.
inline bool operator==(const String& str, const String::NoCaseKey& strKey)
{
    return (String::CompareNoCase(str.ToCStr(), strKey.pStr->ToCStr()) == 0);
}

// A structure-local version of String.
struct Entry_1421ed270 { void* a; void* b; };

class StringLH : public String {
public:
    StringLH();
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U        Second;

    template <class K>
    bool operator==(const K& src) const { return (First == src); }
};

template <>
template <>
bool StringLH_HashNode<Entry_1421ed270, String::NoCaseHashFunctor>::operator==<String::NoCaseKey>(const String::NoCaseKey& src) const
{
    return (First == src);
}

}  // namespace Scaleform
}   // namespace f4m_1421ed270

// @f4 0x1421ed2a0
namespace f4m_1421ed2a0 {
// src: PC_PDB_2019 0x1421ed2a0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef int              SInt32;

class String {
protected:
    struct DataDesc {
        UPInt           Size;
        volatile SInt32 RefCount;
        char            Data[1];
    };

    enum HeapType {
        HT_Global  = 0,
        HT_Local   = 1,
        HT_Dynamic = 2,
        HT_Mask    = 3
    };

    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData        = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }

public:
    const char* ToCStr() const { return GetData()->Data; }

    static int CompareNoCase(const char* a, const char* b);

    struct NoCaseHashFunctor {
    };

    // Case-insensitive key: the string the node is compared against.
    struct NoCaseKey {
        const String* pStr;
        NoCaseKey(const String& str) : pStr(&str) {}
    };
};

// Case-insensitive comparison of a stored string with a lookup key.
inline bool operator==(const String& str, const String::NoCaseKey& strKey)
{
    return (String::CompareNoCase(str.ToCStr(), strKey.pStr->ToCStr()) == 0);
}

// A structure-local version of String.
class StringLH : public String {
public:
    StringLH();
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U        Second;

    template <class K>
    bool operator==(const K& src) const { return (First == src); }
};

template <>
template <>
bool StringLH_HashNode<unsigned int, String::NoCaseHashFunctor>::operator==<String::NoCaseKey>(const String::NoCaseKey& src) const
{
    return (First == src);
}

}  // namespace Scaleform
}   // namespace f4m_1421ed2a0

// @f4 0x1421ed2d0
namespace f4m_1421ed2d0 {
// src: PC_PDB_2019 0x1421ed2d0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef int              SInt32;

class String {
protected:
    struct DataDesc {
        UPInt           Size;
        volatile SInt32 RefCount;
        char            Data[1];
    };

    enum HeapType { HT_Global = 0, HT_Local = 1, HT_Dynamic = 2, HT_Mask = 3 };

    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData        = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }

public:
    const char* ToCStr() const { return GetData()->Data; }

    static int CompareNoCase(const char* a, const char* b);

    struct NoCaseHashFunctor {
    };

    // Case-insensitive key: the string the node is compared against.
    struct NoCaseKey {
        const String* pStr;
        NoCaseKey(const String& str) : pStr(&str) {}
    };
};

// Case-insensitive comparison of a stored string with a lookup key.
inline bool operator==(const String& str, const String::NoCaseKey& strKey)
{
    return (String::CompareNoCase(str.ToCStr(), strKey.pStr->ToCStr()) == 0);
}

// A structure-local version of String.
class StringLH : public String {
public:
    StringLH();
};

namespace GFx {

// A reference-counted handle to a resource the movie definition owns.
class ResourceHandle {
public:
    void* pResource;  // +0x00
    void* pManager;   // +0x08
};

}  // namespace GFx

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U        Second;

    template <class K>
    bool operator==(const K& src) const { return (First == src); }
};

template <>
template <>
bool StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor>::operator==<String::NoCaseKey>(const String::NoCaseKey& src) const
{
    return (First == src);
}

}  // namespace Scaleform
}   // namespace f4m_1421ed2d0

// @f4 0x1421ed6c0
namespace f4m_1421ed6c0 {
extern uint64_t FUN_142124630(uint64_t, uint64_t, uint64_t);
extern void FUN_1421ee810(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1421ed6c0(uint64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint64_t value1;

  value1 = FUN_142124630((uint64_t)((int64_t)(*argument3 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument3 & 0xfffffffffffffffc) & 0x7fffffffffffffff), (uint64_t)(0x1505));
  FUN_1421ee810((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(value1));
  return;
}
}   // namespace f4m_1421ed6c0

// @f4 0x1421ed720
namespace f4m_1421ed720 {
extern uint64_t FUN_142124630(uint64_t, uint64_t, uint64_t);
extern void FUN_1421ee960(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1421ed720(uint64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint64_t value1;

  value1 = FUN_142124630((uint64_t)((int64_t)(*argument3 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument3 & 0xfffffffffffffffc) & 0x7fffffffffffffff), (uint64_t)(0x1505));
  FUN_1421ee960((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(value1));
  return;
}
}   // namespace f4m_1421ed720

// @f4 0x1421ed780
namespace f4m_1421ed780 {
extern uint64_t FUN_142124630(uint64_t, uint64_t, uint64_t);
extern void FUN_1421eeab0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1421ed780(uint64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint64_t value1;

  value1 = FUN_142124630((uint64_t)((int64_t)(*argument3 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument3 & 0xfffffffffffffffc) & 0x7fffffffffffffff), (uint64_t)(0x1505));
  FUN_1421eeab0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(value1));
  return;
}
}   // namespace f4m_1421ed780

// @f4 0x1421ed820
namespace f4m_1421ed820 {
// src: PC_PDB_2019 0x1421ed820 (declaration types; members are read and written at byte offsets)
// Scaleform::HashSet<HashNode<String,bool,String::NoCaseHashFunctor>, ...>::Add<NodeRef>(const NodeRef&) (symbols file)

// Scaleform::String::BernsteinHashFunctionCIS
uint64_t FUN_142124630(const void* pdata, uint64_t size, uint64_t seed);

// Scaleform::String::DataDesc
struct StringData1421ed820
{
    enum { Flag_LengthIsSizeShift = 63 };
    uint64_t Size;
    int32_t RefCount;
    char Data[1];

    uint64_t GetSize() const { return Size & ~((uint64_t)1 << Flag_LengthIsSizeShift); }
};

// Scaleform::String
struct String1421ed820
{
    enum { HT_Mask = 3 };
    union DataDescUnion
    {
        StringData1421ed820* pData;
        uint64_t HeapTypeBits;
    };
    union
    {
        StringData1421ed820* pData;
        uint64_t HeapTypeBits;
    };

    StringData1421ed820* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(uint64_t)HT_Mask);
        return u.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

// String::NoCaseHashFunctor
struct NoCaseHashFunctor1421ed820
{
    uint64_t operator()(const String1421ed820& data) const
    {
        uint64_t size = data.GetSize();
        const char* pdata = data.ToCStr();
        return FUN_142124630(pdata, size, 5381);
    }
};

// HashNode<String,bool,NoCaseHashFunctor>::NodeRef
struct NodeRef1421ed820
{
    const String1421ed820* pFirst;
    const bool* pSecond;

    uint64_t GetHash() const { return NoCaseHashFunctor1421ed820()(*pFirst); }
};

// HashNode::NodeHashF
struct NodeHashF1421ed820
{
    template<class K>
    uint64_t operator()(const K& data) const { return data.GetHash(); }
};

class HashSet1421ed820
{
public:
    void* pTable;

    // HashSetBase::add
    void FUN_1421ef180(void* pmemAddr, const NodeRef1421ed820& key, uint64_t hashValue);

    void FUN_1421ed820(const NodeRef1421ed820& key);
};

void HashSet1421ed820::FUN_1421ed820(const NodeRef1421ed820& key)
{
    const uint64_t hashValue = NodeHashF1421ed820()(key);
    FUN_1421ef180(this, key, hashValue);
}
}   // namespace f4m_1421ed820

// @f4 0x1421ed880
namespace f4m_1421ed880 {
namespace Scaleform
{
	typedef size_t UPInt;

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
		struct NodeRef
		{
			const C* pFirst;
			const U* pSecond;
		};

		struct NodeHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};

		struct NodeAltHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};
	};

	template <class C, class HashF> class HashsetCachedNodeEntry
	{
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry> class HashSetBase
	{
	public:
		struct TableType;

		template <class CRef> void Add(void* pmemAddr, const CRef& key)
		{
			const UPInt hashValue = HashF()(key);
			add(pmemAddr, key, hashValue);
		}

	private:
		template <class CRef> void add(void* pmemAddr, const CRef& key, UPInt hashValue);

		TableType* pTable;
	};

	typedef HashNode<String, bool, String::NoCaseHashFunctor> NodeT;

	// src: PC_PDB_2019 0x1421ed880 (Scaleform 4 GFx_MovieDef.cpp)
	template void HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorGH<bool, 2>,
		HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> >::Add<NodeT::NodeRef>(void* pmemAddr, const NodeT::NodeRef& key);
}
}   // namespace f4m_1421ed880

// @f4 0x1421ed8f0
namespace f4m_1421ed8f0 {
// src: PC_PDB_2019 0x1421ed8f0 (declaration types; members are read and written at byte offsets)
// Scaleform::HashSet<StringLH_HashNode<unsigned int,String::NoCaseHashFunctor>, ...>::Add<NodeRef>(const NodeRef&) (symbols file)

// Scaleform::String::BernsteinHashFunctionCIS
uint64_t FUN_142124630(const void* pdata, uint64_t size, uint64_t seed);

// Scaleform::String::DataDesc
struct StringData1421ed8f0
{
    enum { Flag_LengthIsSizeShift = 63 };
    uint64_t Size;
    int32_t RefCount;
    char Data[1];

    uint64_t GetSize() const { return Size & ~((uint64_t)1 << Flag_LengthIsSizeShift); }
};

// Scaleform::String
struct String1421ed8f0
{
    enum { HT_Mask = 3 };
    union DataDescUnion
    {
        StringData1421ed8f0* pData;
        uint64_t HeapTypeBits;
    };
    union
    {
        StringData1421ed8f0* pData;
        uint64_t HeapTypeBits;
    };

    StringData1421ed8f0* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(uint64_t)HT_Mask);
        return u.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

// String::NoCaseHashFunctor
struct NoCaseHashFunctor1421ed8f0
{
    uint64_t operator()(const String1421ed8f0& data) const
    {
        uint64_t size = data.GetSize();
        const char* pdata = data.ToCStr();
        return FUN_142124630(pdata, size, 5381);
    }
};

// StringLH_HashNode<unsigned int,NoCaseHashFunctor>::NodeRef
struct NodeRef1421ed8f0
{
    const String1421ed8f0* pFirst;
    const uint32_t* pSecond;

    uint64_t GetHash() const { return NoCaseHashFunctor1421ed8f0()(*pFirst); }
};

// StringLH_HashNode::NodeHashF
struct NodeHashF1421ed8f0
{
    template<class K>
    uint64_t operator()(const K& data) const { return data.GetHash(); }
};

class HashSet1421ed8f0
{
public:
    void* pTable;

    // HashSetBase::add
    void FUN_1421ef310(void* pmemAddr, const NodeRef1421ed8f0& key, uint64_t hashValue);

    void FUN_1421ed8f0(const NodeRef1421ed8f0& key);
};

void HashSet1421ed8f0::FUN_1421ed8f0(const NodeRef1421ed8f0& key)
{
    const uint64_t hashValue = NodeHashF1421ed8f0()(key);
    FUN_1421ef310(this, key, hashValue);
}
}   // namespace f4m_1421ed8f0

// @f4 0x1421ed950
namespace f4m_1421ed950 {
namespace Scaleform
{
	typedef size_t UPInt;

	template <class T, int SID> struct AllocatorLH
	{
	};

	namespace GFx
	{
		class ResourceHandle;
	}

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
		struct NodeRef
		{
			const String* pFirst;
			const U* pSecond;
		};

		struct NodeHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};

		struct NodeAltHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};
	};

	template <class C, class HashF> class HashsetCachedNodeEntry
	{
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry> class HashSetBase
	{
	public:
		struct TableType;

		template <class CRef> void Add(void* pmemAddr, const CRef& key)
		{
			const UPInt hashValue = HashF()(key);
			add(pmemAddr, key, hashValue);
		}

	private:
		template <class CRef> void add(void* pmemAddr, const CRef& key, UPInt hashValue);

		TableType* pTable;
	};

	typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> NodeT;

	// src: PC_PDB_2019 0x1421ed950 (Scaleform 4 GFx_MovieDef.cpp)
	template void HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<unsigned int, 2>,
		HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> >::Add<NodeT::NodeRef>(void* pmemAddr, const NodeT::NodeRef& key);
}
}   // namespace f4m_1421ed950

// @f4 0x1421ed9c0
namespace f4m_1421ed9c0 {
// src: PC_PDB_2019 0x1421ed9c0 (declaration types; members are read and written at byte offsets)
// Scaleform::HashSet<StringLH_HashNode<GFx::ResourceHandle,String::NoCaseHashFunctor>, ...>::Add<NodeRef>(const NodeRef&) (symbols file)

// Scaleform::String::BernsteinHashFunctionCIS
uint64_t FUN_142124630(const void* pdata, uint64_t size, uint64_t seed);

// Scaleform::String::DataDesc
struct StringData1421ed9c0
{
    enum { Flag_LengthIsSizeShift = 63 };
    uint64_t Size;
    int32_t RefCount;
    char Data[1];

    uint64_t GetSize() const { return Size & ~((uint64_t)1 << Flag_LengthIsSizeShift); }
};

// Scaleform::String
struct String1421ed9c0
{
    enum { HT_Mask = 3 };
    union DataDescUnion
    {
        StringData1421ed9c0* pData;
        uint64_t HeapTypeBits;
    };
    union
    {
        StringData1421ed9c0* pData;
        uint64_t HeapTypeBits;
    };

    StringData1421ed9c0* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(uint64_t)HT_Mask);
        return u.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

// String::NoCaseHashFunctor
struct NoCaseHashFunctor1421ed9c0
{
    uint64_t operator()(const String1421ed9c0& data) const
    {
        uint64_t size = data.GetSize();
        const char* pdata = data.ToCStr();
        return FUN_142124630(pdata, size, 5381);
    }
};

// StringLH_HashNode<ResourceHandle,NoCaseHashFunctor>::NodeRef
struct NodeRef1421ed9c0
{
    const String1421ed9c0* pFirst;
    const void* pSecond;   // const ResourceHandle*

    uint64_t GetHash() const { return NoCaseHashFunctor1421ed9c0()(*pFirst); }
};

// StringLH_HashNode::NodeHashF
struct NodeHashF1421ed9c0
{
    template<class K>
    uint64_t operator()(const K& data) const { return data.GetHash(); }
};

class HashSet1421ed9c0
{
public:
    void* pTable;

    // HashSetBase::add
    void FUN_1421ef4a0(void* pmemAddr, const NodeRef1421ed9c0& key, uint64_t hashValue);

    void FUN_1421ed9c0(const NodeRef1421ed9c0& key);
};

void HashSet1421ed9c0::FUN_1421ed9c0(const NodeRef1421ed9c0& key)
{
    const uint64_t hashValue = NodeHashF1421ed9c0()(key);
    FUN_1421ef4a0(this, key, hashValue);
}
}   // namespace f4m_1421ed9c0

// @f4 0x1421eda20
namespace f4m_1421eda20 {
namespace Scaleform
{
	typedef size_t UPInt;

	template <class T, int SID> struct AllocatorLH
	{
	};

	namespace GFx
	{
		class ResourceHandle;
	}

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
		struct NodeRef
		{
			const String* pFirst;
			const U* pSecond;
		};

		struct NodeHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};

		struct NodeAltHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};
	};

	template <class C, class HashF> class HashsetCachedNodeEntry
	{
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry> class HashSetBase
	{
	public:
		struct TableType;

		template <class CRef> void Add(void* pmemAddr, const CRef& key)
		{
			const UPInt hashValue = HashF()(key);
			add(pmemAddr, key, hashValue);
		}

	private:
		template <class CRef> void add(void* pmemAddr, const CRef& key, UPInt hashValue);

		TableType* pTable;
	};

	typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> NodeT;

	// src: PC_PDB_2019 0x1421eda20 (Scaleform 4 GFx_MovieDef.cpp)
	template void HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<GFx::ResourceHandle, 2>,
		HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> >::Add<NodeT::NodeRef>(void* pmemAddr, const NodeT::NodeRef& key);
}
}   // namespace f4m_1421eda20

// @f4 0x1421eda90
namespace f4m_1421eda90 {
extern uint64_t FUN_142124630(uint64_t, uint64_t, uint64_t);
extern void FUN_1421ef630(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1421eda90(uint64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint64_t value1;

  value1 = FUN_142124630((uint64_t)((int64_t)(*argument3 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument3 & 0xfffffffffffffffc) & 0x7fffffffffffffff), (uint64_t)(0x1505));
  FUN_1421ef630((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(value1));
  return;
}
}   // namespace f4m_1421eda90

// @f4 0x1421edc00
namespace f4m_1421edc00 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* FUN_1421efa20(void*, void*, void*);

void* FUN_1421edc00(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = FUN_1421efa20(apArg1, apArg3, apArg3);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1421edc00

// @f4 0x1421edc50
namespace f4m_1421edc50 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* FUN_1421efa20(void*, void*, void*);

void* FUN_1421edc50(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = FUN_1421efa20(apArg1, apArg3, apArg3);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1421edc50

// @f4 0x1421edca0
namespace f4m_1421edca0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* FUN_1421efa90(void*, void*, void*);

void* FUN_1421edca0(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = FUN_1421efa90(apArg1, apArg3, apArg3);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1421edca0

// @f4 0x1421edcf0
namespace f4m_1421edcf0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* FUN_1421efb00(void*, void*, void*);

void* FUN_1421edcf0(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = FUN_1421efb00(apArg1, apArg3, apArg3);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1421edcf0

// @f4 0x1421edd40
namespace f4m_1421edd40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* FUN_1421efa90(void*, void*, void*);

void* FUN_1421edd40(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = FUN_1421efa90(apArg1, apArg3, apArg3);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1421edd40

// @f4 0x1421edd90
namespace f4m_1421edd90 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* FUN_1421efb00(void*, void*, void*);

void* FUN_1421edd90(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = FUN_1421efb00(apArg1, apArg3, apArg3);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1421edd90

// @f4 0x1421edde0
namespace f4m_1421edde0 {
struct Table_1421edde0
{
    void* unk00;
    uint64_t mask;
};

struct Container_1421edde0
{
    Table_1421edde0* table;
};

struct Result_1421edde0
{
    Container_1421edde0* owner;
    int64_t index;
};

int64_t FUN_1421effb0(Container_1421edde0* container, uint32_t* key, uint64_t hash);

Result_1421edde0* FUN_1421edde0(Container_1421edde0* container, Result_1421edde0* result, uint32_t* key)
{
    Table_1421edde0* table = container->table;
    if (table != 0)
    {
        uint64_t hash = ((uint64_t)*key >> 8) ^ *key;
        hash &= table->mask;
        int64_t index = FUN_1421effb0(container, key, hash);
        if (index >= 0)
        {
            result->index = index;
            result->owner = container;
            return result;
        }
    }
    result->owner = 0;
    result->index = 0;
    return result;
}
}   // namespace f4m_1421edde0

// @f4 0x1421ede50
namespace f4m_1421ede50 {
struct Container_1421edde0;

struct Inner_1421ede50 {
    uint64_t unk00;                  
    uint64_t mask;                   
};

struct Context_1421ede50 {
    Inner_1421ede50* inner;          
};

struct LookupResult_1421ede50 {
    Context_1421ede50* owner;        
    intptr_t item;                   
};
int64_t FUN_1421effb0(Container_1421edde0*,uint32_t*,uint64_t);

LookupResult_1421ede50* FUN_1421ede50(Context_1421ede50* context, LookupResult_1421ede50* result, uint32_t* value)
{
    Inner_1421ede50* inner = context->inner;
    Context_1421ede50* owner = context;
    intptr_t found = -1;
    if (inner != 0) {
        uint32_t number = *value;
        uint64_t key = ((uint64_t)number >> 8) ^ number;
        key &= inner->mask;
        found = FUN_1421effb0((Container_1421edde0*)context, value, key);
    }
    if (found < 0) {
        owner = 0;
        found = 0;
    }
    result->owner = owner;
    result->item = found;
    return result;
}
}   // namespace f4m_1421ede50

// @f4 0x1421edeb0
namespace f4m_1421edeb0 {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Data
{
    uint8_t unknown000[0x20];
    Element unknown020[1];
};

struct Object
{
    Data* unknown000;
};

int64_t FUN_1421ef900();

void* FUN_1421edeb0(Object* object)
{
    int64_t index = FUN_1421ef900();
    if (index >= 0)
        return &object->unknown000->unknown020[index];
    return nullptr;
}
}   // namespace f4m_1421edeb0

// @f4 0x1421edee0
namespace f4m_1421edee0 {
struct Element
{
    uint8_t unknown000[0x20];
};

struct Object
{
    Element* unknown000;
};

int64_t FUN_1421ef990(Object* object);

Element* FUN_1421edee0(Object* object)
{
    int64_t index = FUN_1421ef990(object);
    if (index >= 0)
        return &object->unknown000[index + 1];
    return nullptr;
}
}   // namespace f4m_1421edee0

// @f4 0x1421edf10
namespace f4m_1421edf10 {
struct Element
{
    uint8_t unknown000[0x20];
};

struct Object
{
    Element* unknown000;
};

int64_t FUN_1421efa90(Object* object);

Element* FUN_1421edf10(Object* object)
{
    int64_t index = FUN_1421efa90(object);
    if (index >= 0)
        return &object->unknown000[index + 1];
    return nullptr;
}
}   // namespace f4m_1421edf10

// @f4 0x1421edf40
namespace f4m_1421edf40 {
struct Container_1421edf40 {
    uint8_t* data; 
};

int64_t FUN_1421efb00(Container_1421edf40* self);

void* FUN_1421edf40(Container_1421edf40* self)
{
    int64_t index = FUN_1421efb00(self);
    if (index >= 0)
        return self->data + (index * 5) * 8 + 0x20;
    return 0;
}
}   // namespace f4m_1421edf40

// @f4 0x1421edf70
namespace f4m_1421edf70 {
// The key passed to the alternate-hash lookup: one pointer to a string.
struct NoCaseKey_1421edf70
{
    const void* m_string;  // 00
};

// A hash node, 32 bytes: the value at +8.
struct HashNode_1421edf70
{
    uint64_t m_unk00;       // 00
    unsigned int m_value;   // 08
    unsigned int m_unk0c;   // 0C
    uint64_t m_unk10;       // 10
    uint64_t m_unk18;       // 18
};

// The hash set stores its nodes in an array pointed to by its first field.
struct StringHash_1421edf70
{
    HashNode_1421edf70* m_nodes;  // 00

    bool FUN_1421edf70(const NoCaseKey_1421edf70& a_key, unsigned int* a_value) const;
};

// findIndexAlt: returns the node index, or a negative value if not found.
int64_t FUN_1421efa90(const void* a_set, const NoCaseKey_1421edf70& a_key);

// src: PC_PDB_2019 0x1421edf70
bool StringHash_1421edf70::FUN_1421edf70(const NoCaseKey_1421edf70& a_key, unsigned int* a_value) const
{
    int64_t index = FUN_1421efa90(this, a_key);
    if (index >= 0) {
        HashNode_1421edf70* node = m_nodes + (index + 1);
        if (node != 0) {
            if (a_value != 0) {
                *a_value = node->m_value;
            }
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1421edf70
