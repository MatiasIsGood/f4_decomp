// src/f4staging/f4blk_141ab0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141abc160
namespace f4m_141abc160 {
class hkMemoryAllocator { public: virtual void v0(); };

struct hkResult { int r; hkResult() : r(0) {} ~hkResult() throw() {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int sz); };

template <class T> struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    uint32_t m_memSizeAndRefCount;
};

class hkStreamWriter : public hkReferencedObject
{
public:
    virtual ~hkStreamWriter();
};

class hkArrayStreamWriter : public hkStreamWriter
{
public:
    enum ArrayOwnership { ARRAY_BORROW, ARRAY_TAKE };

    hkArrayStreamWriter(hkArrayBase<char>* arr, hkMemoryAllocator& allocator, ArrayOwnership o);
    virtual ~hkArrayStreamWriter();

    hkArrayBase<char>* m_arr;
    hkMemoryAllocator& m_allocator;
    int m_offset;
    ArrayOwnership m_ownerShip;
};

// src: PC_PDB_2019 0x141abc160
hkArrayStreamWriter::hkArrayStreamWriter(hkArrayBase<char>* arr, hkMemoryAllocator& allocator, ArrayOwnership o)
    : m_arr(arr), m_allocator(allocator), m_offset(arr->m_size), m_ownerShip(o)
{
    int n = m_arr->m_size + 1;
    int cap = m_arr->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int grown = cap * 2;
        hkResult r = hkArrayUtil::_reserve(m_allocator, m_arr, n < grown ? grown : n, 1);
    }
    m_arr->m_data[m_arr->m_size] = 0;
}
}   // namespace f4m_141abc160

// @f4 0x141abc6b0
namespace f4m_141abc6b0 {
// Havok 2014.1 hkSubString.h
struct hkSubString
{
	inline int length() const { return int(m_end - m_start); }

	const char* m_start;
	const char* m_end;
};

// Havok 2014.1 hkTrackerTypeTreeNode.h
class hkTrackerTypeTreeNode
{
	public:
		enum Type
		{
			TYPE_UNKNOWN,
			TYPE_POINTER,
			TYPE_REFERENCE,
			TYPE_CLASS_TEMPLATE,
			TYPE_INT8,
			TYPE_INT16,
			TYPE_INT32,
			TYPE_INT64,
			TYPE_UINT8,
			TYPE_UINT16,
			TYPE_UINT32,
			TYPE_UINT64,
			TYPE_FLOAT32,
			TYPE_FLOAT64,
			TYPE_BOOL,
			TYPE_VOID,
			TYPE_NAMED,
			TYPE_ENUM,
			TYPE_CLASS,
			TYPE_ARRAY,
			TYPE_INT_VALUE,
			TYPE_END,
		};
};

// Havok 2014.1 hkTrackerTypeTreeCache.h
class hkTrackerTypeTreeCache : public hkReferencedObject
{
	public:
		typedef hkTrackerTypeTreeNode Node;
		typedef hkTrackerTypeTreeNode::Type Type;

		const Node* newNamedNode(Type type, const hkSubString& name, hkBool allocName = true);
		const Node* newNamedNode(Type type, const char* name, hkBool allocName = true);
};

// Havok 2014.1 hkLocalBuffer.h
template <typename T>
class hkFixedArray
{
	public:
		__forceinline T& operator[] (int i) { return m_data[i]; }
		__forceinline T* begin() { return m_data; }

	protected:
		__forceinline hkFixedArray() {}

		hkPadSpu<T*> m_data;
		hkPadSpu<int> m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
	public:
		__forceinline hkLocalBuffer(int capacity, const char* what = 0)
		{
			this->m_data = hkAllocateStack<T>(capacity);
			this->m_size = capacity;
		}

		__forceinline ~hkLocalBuffer()
		{
			hkDeallocateStack(this->m_data.val(), this->m_size);
		}
};

// src: PC_PDB_2019 0x141abc6b0
const hkTrackerTypeTreeCache::Node* hkTrackerTypeTreeCache::newNamedNode(Type type, const hkSubString& name, hkBool allocName)
{
	const int len = name.length();
	hkLocalBuffer<char> buffer(len + 1);
	hkString::strNcpy(buffer.begin(), name.m_start, len);
	buffer[len] = 0;
	return newNamedNode(type, buffer.begin());
}
}   // namespace f4m_141abc6b0

// @f4 0x141abce10
namespace f4m_141abce10 {
struct hkResult
{
    hkResult() {}
    int m_enum;
};

class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void bufFree(void* p, int numBytes);    // 0x20
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

namespace hkArrayUtil
{
    hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int capacity, int sizeElem);   // hkArrayUtil::_reserve
}

namespace hkString
{
    void FUN_1416550a0(void* dst, const void* src, int n);     // memCpy
}

struct hkStringMapOperations;

template <class Ops, class Allocator>
class hkCachedHashMap
{
public:
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 def) const;
};

struct hkSubString
{
    const char* m_start;
    const char* m_end;
};

class hkTrackerLayoutHandler;

struct hkLocalCharArray
{
    explicit hkLocalCharArray(int n) throw()
    {
        m_data = m_storage;
        m_size = 0;
        m_capacityAndFlags = 0x80000080;
        setSize(n);
    }
    ~hkLocalCharArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator::get().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
    void setSize(int n)
    {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n)
        {
            int cap2 = 2 * cap;
            int newCap = (n < cap2) ? cap2 : n;
            hkArrayUtil::FUN_1414d7140(hkContainerHeapAllocator::get(), this, newCap, 1);
        }
        m_size = n;
    }

    char* m_data;
    int m_size;
    int m_capacityAndFlags;
    char m_storage[128];
};

class hkTrackerLayoutCalculator
{
public:
    hkTrackerLayoutHandler* getHandler(const hkSubString& name) const;

    char pad00[0x38];
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_handlers;    // 0x38
};

// src: PC_PDB_2019 0x141abce10
hkTrackerLayoutHandler* hkTrackerLayoutCalculator::getHandler(const hkSubString& name) const
{
    int len = (int)(name.m_end - name.m_start);
    hkLocalCharArray buffer(len + 1);
    hkString::FUN_1416550a0(buffer.m_data, name.m_start, len);
    buffer.m_data[len] = 0;
    return (hkTrackerLayoutHandler*)m_handlers.getWithDefault((unsigned __int64)buffer.m_data, 0);
}
}   // namespace f4m_141abce10
