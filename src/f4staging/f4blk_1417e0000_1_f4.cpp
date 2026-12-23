// src/f4staging/f4blk_1417e0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x1417e1560
namespace f4m_1417e1560 {
// Havok 2014.1 hkStructureLayout.h
class hkStructureLayout
{
public:
	struct LayoutRules
	{
		hkUint8 m_bytesInPointer;
		hkUint8 m_littleEndian;
		hkUint8 m_reusePaddingOptimization;
		hkUint8 m_emptyBaseClassOptimization;
	};

	const LayoutRules& getRules() const { return m_rules; }

protected:
	LayoutRules m_rules;
};

// hkStructureLayout::HostLayoutRules
extern "C" const hkStructureLayout::LayoutRules DAT_143830bfc;

// Havok 2014.1 hkObjectCopier.h
class hkObjectCopier : public hkReferencedObject
{
public:
	enum ObjectCopierFlagBits
	{
		FLAG_NONE = 0x0,
		FLAG_APPLY_DEFAULT_IF_SERIALIZE_IGNORED = 0x1,
		FLAG_RESPECT_SERIALIZE_IGNORED = 0x2
	};
	typedef hkFlags<ObjectCopierFlagBits, hkUint32> ObjectCopierFlags;
};

// Havok 2014.1 hkObjectWriter.h
class hkObjectWriter : public hkReferencedObject
{
};

// Havok 2014.1 hkPlatformObjectWriter.h
class hkPlatformObjectWriter : public hkObjectWriter
{
public:
	class Cache;

	hkPlatformObjectWriter(const hkStructureLayout& layout, Cache* cache = nullptr, hkObjectCopier::ObjectCopierFlags flags = hkObjectCopier::FLAG_RESPECT_SERIALIZE_IGNORED);

protected:
	hkObjectCopier* m_copier;
	Cache* m_cache;
};

// Havok 2014.1 hkStringMap.h
struct hkStringMapOperations
{
};

// Havok 2014.1 hkCachedHashMap.h
template <typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
	hkCachedHashMap(Operations ops = Operations());

protected:
	struct Elem
	{
		hkUlong hash;
		hkUlong key;
		hkUlong value;
	};

	Elem* m_elem;
	int m_numElems;
	int m_hashMod;
	Operations m_ops;
};

// Havok 2014.1 hkPackfileWriter.h
class hkPackfileWriter : public hkReferencedObject
{
public:
	struct Options
	{
		hkUint32 m_userTag;
		hkStructureLayout m_layout;
		hkBool m_writeMetaInfo;
		hkBool m_writeSerializedFalse;
		const char* m_contentsVersion;
		hkArray<hkUint16> m_truePredicates;
	};
};

// Havok 2014.1 hkBinaryPackfileWriter.h
class hkBinaryPackfileWriter : public hkPackfileWriter
{
private:
	struct SaveContext;
};

// hkBinaryPackfileWriter.cpp (layout reasoned from the constructor)
struct hkBinaryPackfileWriter::SaveContext
{
	SaveContext(const Options& opts);

	const Options& options;
	hkArray<int> sectionStarts;
	hkArray<int> sectionEnds;
	hkStreamWriter* stream;
	hkPlatformObjectWriter writer;
	hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> classNameToOffset;
	hkArray<int> deferredWrites;
	hkBool byteSwap;
};

// src: PC_PDB_2019 0x1417e1560
hkBinaryPackfileWriter::SaveContext::SaveContext(const Options& opts)
	: options(opts),
	  writer(opts.m_layout, nullptr, hkObjectCopier::FLAG_RESPECT_SERIALIZE_IGNORED),
	  byteSwap(DAT_143830bfc.m_littleEndian != opts.m_layout.getRules().m_littleEndian)
{
}
}   // namespace f4m_1417e1560

// @f4 0x1417e1f50
namespace f4m_1417e1f50 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x1417e1f50
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

// An unnamed memset wrapper (count passed as 32 bits).
void FUN_1416550c0(void* dst, int value, int count);

class hkPackfileSectionHeader
{
public:
    hkPackfileSectionHeader()
    {
        FUN_1416550c0(m_sectionTag, 0, 8);
    }

    char m_sectionTag[19];
    char m_nullByte;
    int  m_absoluteDataStart;
    int  m_localFixupsOffset;
    int  m_globalFixupsOffset;
    int  m_virtualFixupsOffset;
    int  m_exportsOffset;
    int  m_importsOffset;
    int  m_endOffset;
    int  m_pad[4];
};

template void hkArrayBase<hkPackfileSectionHeader>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_1417e1f50
