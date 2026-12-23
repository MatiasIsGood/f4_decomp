// src/f4staging/f4blk_1415e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"

// @f4 0x1415e4110
namespace f4m_1415e4110 {
// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hkcdStaticMeshBitStorage {
    float m_header[22];
    int m_wordBase;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hkcdStaticMeshBitStorage* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_owner;
    unsigned int* m_bits;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;

};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedIndices;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_dataRunBase;
    hkcdStaticMeshArray<unsigned int> m_dataRuns;
};

namespace hkcdStaticTree {
class DynamicStorage5;

template <class Storage>
struct Tree {
    struct Slot {
        float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {};
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

struct ShapeCastQueryBase : BaseUnaryQuery {
    unsigned int enterSubTree(const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to,
                              const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx);
};
} // namespace hknpCompressedMeshShapeInternals

// src: PC_PDB_2019 0x1415e4110
uint32_t hknpCompressedMeshShapeInternals::ShapeCastQueryBase::enterSubTree(
    const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx)
{
    if (m_mask) {
        int bit = ctx.m_index;
        
        const long long wordBase = m_mask->m_owner->m_storage->m_wordBase << 3;
        
        if (!((m_mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
            return 0;
    }
    const hknpCompressedMeshShapeTree* tree = m_tree;
    const int32_t index = static_cast<int32_t>(to - tree->m_sections.m_data);
    if (index != m_sectionIndex || m_lastIndex != index) {
        m_section = tree->m_sections.m_data + index;
        m_lastIndex = index;
        m_sectionIndex = index;
        const hkcdStaticMeshTreeBase::Section* sec = m_section;
        m_packedVertices = tree->m_packedVertices.m_data + sec->m_firstPackedVertex;
        m_dataRunBase = tree->m_dataRunBase.m_data + (sec->m_page << 16);
        m_sharedIndices = tree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
        m_dataRuns = tree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
        m_numShared = sec->m_sharedVertices & 0xff;
        m_primitives = tree->m_primitives.m_data + (sec->m_primitives >> 8);
        m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
        {
          __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                    _mm_load_ss(&sec->m_codecParms[5]));
          m_codecHigh = hi;
        }
        _mm_store_si128((__m128i*)&m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(m_codecHigh), 4), 4));
        const uint16_t* indices = m_sharedIndices;
        m_sharedIndices = indices - (unsigned char)m_section->m_sharedVertices;
    }
    return 1;
}
}   // namespace f4m_1415e4110

// @f4 0x1415e46d0
namespace f4m_1415e46d0 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x1415e46d0
template <>
unsigned char* hkArray<unsigned char, hkContainerHeapAllocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(unsigned char)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}
}   // namespace f4m_1415e46d0

// @f4 0x1415e4740
namespace f4m_1415e4740 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

// The heap allocator behind hkContainerHeapAllocator (unnamed in the symbol map).
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult {
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    T* expandBy(int n) { return this->_expandBy(Allocator::get(), n); }
};

// src: PC_PDB_2019 0x1415e4740
template unsigned int* hkArray<unsigned int, hkContainerHeapAllocator>::expandBy(int);
}   // namespace f4m_1415e4740

// @f4 0x1415e47b0
namespace f4m_1415e47b0 {
// src: placeholder name FUN_1415e47b0 (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub_1415e47b0 {
    unsigned long long *data; int size; int capacityAndFlags;
    unsigned long long *FUN_1415e47b0(int n);
};
unsigned long long *hkArrayStub_1415e47b0::FUN_1415e47b0(int n)
{
    int oldSize = size;
    int newSize = oldSize + n;
    int cap = capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int want = cap * 2;
        hkArrayUtil::_reserve(DAT_14382a4d0, this, newSize < want ? want : newSize, 8);
    }
    unsigned long long *p = data + oldSize;
    size += n;
    return p;
}
}   // namespace f4m_1415e47b0

// @f4 0x1415e4820
namespace f4m_1415e4820 {
struct IntArray_1415e4820
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t DAT_14382a4d0;

void FUN_1414d7200(void* lockBase, IntArray_1415e4820* array, uint32_t allocatorTag);

int32_t* FUN_1415e4820(IntArray_1415e4820* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 4);

    int64_t index = (int64_t)(int32_t)array->size;
    int32_t* slot = array->data + index;
    array->size = (int32_t)array->size + 1;
    return slot;
}
}   // namespace f4m_1415e4820

// @f4 0x1415e4870
namespace f4m_1415e4870 {
struct Entry_1415e4870
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

struct EntryArray_1415e4870
{
    Entry_1415e4870* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint8_t DAT_14382a4d0;

void FUN_1414d7200(void* lock, void* owner, int size);

Entry_1415e4870* FUN_1415e4870(EntryArray_1415e4870* array)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0x60);

    return array->data + array->size++;
}
}   // namespace f4m_1415e4870

// @f4 0x1415e48c0
namespace f4m_1415e48c0 {
namespace hkcdTreeQueriesStacks
{
    struct Dynamic;
}

template <class Stack, int Capacity, int Flags>
class hkcdTreeQueries
{
public:
    template <class FirstTree, class SecondTree>
    struct SlotPair;
};
struct hknpCompressedMeshShapeTree;

class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x1415e48c0
template <>
hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree>&
hkArray<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree>, hkContainerHeapAllocator>::expandOne()
{
    const int elementSize = 96;
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, elementSize);
    char* data = reinterpret_cast<char*>(m_data);
    const __int64 index = m_size;
    auto* element = reinterpret_cast<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree>*>(data + index * elementSize);
    ++m_size;
    return *element;
}
}   // namespace f4m_1415e48c0

// @f4 0x1415e4910
namespace f4m_1415e4910 {
struct IntArray_1415e4820;

struct QwordArray_1415e4910 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint32_t DAT_14382a4d0;
void FUN_1414d7200(void*, IntArray_1415e4820*, uint32_t);

uint64_t* FUN_1415e4910(QwordArray_1415e4910* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, reinterpret_cast<IntArray_1415e4820*>(array), 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_1415e4910

// @f4 0x1415e4960
namespace f4m_1415e4960 {
struct IntArray_1415e4820;

struct Object_1415e4960
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};

struct EntryArray_1415e4960
{
    Object_1415e4960* data;             
    int32_t size;                      
    uint32_t flags;                    
};

extern uint32_t DAT_14382a4d0;
void FUN_1414d7200(void*,IntArray_1415e4820*,uint32_t);

Object_1415e4960* FUN_1415e4960(EntryArray_1415e4960* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (IntArray_1415e4820*)array, 0x70);

    Object_1415e4960* entry = array->data + array->size;
    ++array->size;
    return entry;
}
}   // namespace f4m_1415e4960

// @f4 0x1415e49b0
namespace f4m_1415e49b0 {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

extern unsigned char DAT_14382a4d0[];

void FUN_1414d7200(void* source, Array* array, int entrySize);

Entry* FUN_1415e49b0(Array* array)
{
    if (array->count == (array->capacity & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4d0, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace f4m_1415e49b0

// @f4 0x1415e4a00
namespace f4m_1415e4a00 {
struct IntArray_1415e4820;

struct IntArray_1415e4a00
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t DAT_14382a4d0;
void FUN_1414d7200(void*,IntArray_1415e4820*,uint32_t);

int32_t* FUN_1415e4a00(IntArray_1415e4a00* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (IntArray_1415e4820*)array, 4);

    int64_t index = (int64_t)(int32_t)array->size;
    int32_t* slot = array->data + index;
    array->size = (int32_t)array->size + 1;
    return slot;
}
}   // namespace f4m_1415e4a00

// @f4 0x1415e4a50
namespace f4m_1415e4a50 {
// addr: 0x1414b88f0
// src: reasoned

struct Elem12_1414b88f0
{
    float v[3];
};

struct Array_1414b88f0
{
    Elem12_1414b88f0* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern uint8_t DAT_14382a4d0;

void FUN_1414d7200(uint8_t& alloc, void* array, int sizeElem);

Elem12_1414b88f0* FUN_1415e4a50(Array_1414b88f0* array)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4d0, array, sizeof(Elem12_1414b88f0));
    return &array->m_data[array->m_size++];
}
}   // namespace f4m_1415e4a50

// @f4 0x1415e4aa0
namespace f4m_1415e4aa0 {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

extern unsigned char DAT_14382a4d0[];

void FUN_1414d7200(void* source, Array* array, int entrySize);

Entry* FUN_1415e4aa0(Array* array)
{
    if (array->count == (array->capacity & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4d0, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace f4m_1415e4aa0

// @f4 0x1415e4af0
namespace f4m_1415e4af0 {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

extern unsigned char DAT_14382a4d0[];

void FUN_1414d7200(void* source, Array* array, int entrySize);

Entry* FUN_1415e4af0(Array* array)
{
    if (array->count == (array->capacity & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4d0, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace f4m_1415e4af0

// @f4 0x1415e4b40
namespace f4m_1415e4b40 {
struct IntArray_1415e4b40
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t DAT_14382a4d0;

void FUN_1414d7200(void* lockBase, IntArray_1415e4b40* array, uint32_t allocatorTag);

int32_t* FUN_1415e4b40(IntArray_1415e4b40* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 4);

    int64_t index = (int64_t)(int32_t)array->size;
    int32_t* slot = array->data + index;
    array->size = (int32_t)array->size + 1;
    return slot;
}
}   // namespace f4m_1415e4b40

// @f4 0x1415e4b90
namespace f4m_1415e4b90 {
struct IntArray_1415e4820;

struct QwordArray_1415e4b90 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint32_t DAT_14382a4d0;
void FUN_1414d7200(void*,IntArray_1415e4820*,uint32_t);

uint64_t* FUN_1415e4b90(QwordArray_1415e4b90* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (IntArray_1415e4820*)array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_1415e4b90

// @f4 0x1415e4cb0
#pragma push_macro("g_vectorfConstants")
namespace f4m_1415e4cb0 {
#define g_vectorfConstants DAT_143828450

extern const __m128i DAT_143830df0;

namespace hkcdStaticTree
{
struct Codec3Axis4
{
    hkUint32 m_packed;

    int getRightChildOffset() const { return reinterpret_cast<const hkUint8*>(&m_packed)[3] & 0xfe; }

    static void unpack(const hkAabb& parent, const Codec3Axis4& left, const Codec3Axis4& right,
                       hkAabb& leftBounds, hkAabb& rightBounds);
};

class DynamicStorage4
{
protected:
    hkArray<Codec3Axis4> m_nodes;
    hkAabb m_domain;
};

template <class Storage>
class Tree : public Storage
{
public:
    struct NodeContext
    {
        hkAabb m_aabb;
        int m_index;
        __declspec(align(16)) const Codec3Axis4* m_node;
    };

    void fetchChildren(const NodeContext& parent, NodeContext* children, bool useParentBounds) const;
};

inline void Codec3Axis4::unpack(const hkAabb& parent, const Codec3Axis4& leftNode, const Codec3Axis4& rightNode,
                              hkAabb& leftBounds, hkAabb& rightBounds)
{
    hkVector4f scale;
    scale.setSub(parent.m_max, parent.m_min);
    scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

    hkIntVector leftAxes, rightAxes;
    leftAxes.loadNotAligned<1>(&leftNode.m_packed);
    leftAxes.setSplit8To32(leftAxes);
    rightAxes.loadNotAligned<1>(&rightNode.m_packed);
    rightAxes.setSplit8To32(rightAxes);

    hkIntVector nibbleMask;
    nibbleMask.m_quad = DAT_143830df0;
    hkIntVector highNibbles, lowNibbles;
    hkVector4f leftLower, leftUpper, rightLower, rightUpper;

    highNibbles.setShiftRight32<4>(leftAxes);
    lowNibbles.setAnd(leftAxes, nibbleMask);
    highNibbles.convertS32ToF32(leftLower);
    lowNibbles.convertS32ToF32(leftUpper);
    leftLower.mul(leftLower);
    leftUpper.mul(leftUpper);
    leftLower.mul(scale);
    leftUpper.mul(scale);

    highNibbles.setShiftRight32<4>(rightAxes);
    lowNibbles.setAnd(rightAxes, nibbleMask);
    highNibbles.convertS32ToF32(rightLower);
    lowNibbles.convertS32ToF32(rightUpper);
    rightLower.mul(rightLower);
    rightUpper.mul(rightUpper);
    rightLower.mul(scale);
    rightUpper.mul(scale);

    leftBounds.m_min.setAdd(parent.m_min, leftLower);
    leftBounds.m_max.setSub(parent.m_max, leftUpper);
    rightBounds.m_min.setAdd(parent.m_min, rightLower);
    rightBounds.m_max.setSub(parent.m_max, rightUpper);
}

// src: PC_PDB_2019 0x1415e4cb0
template <>
void Tree<DynamicStorage4>::fetchChildren(const NodeContext& parent, NodeContext* children, bool) const
{
    children[0].m_index = parent.m_index + 1;
    children[1].m_index = parent.m_node->getRightChildOffset() + parent.m_index;
    children[0].m_node = &m_nodes[children[0].m_index];
    children[1].m_node = &m_nodes[children[1].m_index];
    Codec3Axis4::unpack(parent.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
}
}
}   // namespace f4m_1415e4cb0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1415e4db0
namespace f4m_1415e4db0 {
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::fetchChildren(const NodeContext&, NodeContext*, bool) const
// src: PC_PDB_2019 0x1415e4db0 (function and parameter names)
// src: PDB 1.10.155 (hkcdStaticTree::Tree, DynamicStorage5, Codec3Axis, Codec3Axis5, Slot and NodeContext: their members and
//      layouts; the unpack and getDelta bodies are read from the game's code, no header of them is shipped)

// v_mask (Codec3Axis::v_mask, the 4-bit mask) has no name in the symbol map: its address is the placeholder below.
extern const hkIntVector DAT_143830df0;

namespace hkcdStaticTree
{
    // src: PDB 1.10.155 (Codec3Axis: m_xyz, the static unpack)
    struct Codec3Axis
    {
        hkUint8 m_xyz[3];

        /// the children's boxes: A takes the high nibbles of its three bytes, B the same of its own; the squared nibble
        /// scales the parent's extent
        static void unpack(const hkAabb& parent, const Codec3Axis& a, const Codec3Axis& b, hkAabb& aabbA, hkAabb& aabbB)
        {
            hkVector4 extent;
            extent.setSub(parent.m_max, parent.m_min);
            extent.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());

            hkIntVector bitsA;
            hkIntVector bitsB;
            {
                hkIntVector bytes;
                bytes.load<1>((const hkUint32*)&a);
                bitsA.setSplit8To32(bytes);
                bytes.load<1>((const hkUint32*)&b);
                bitsB.setSplit8To32(bytes);
            }

            hkIntVector iminA, imaxA, iminB, imaxB;
            iminA.setShiftRight32<4>(bitsA);
            imaxA.setAnd(bitsA, DAT_143830df0);
            iminB.setShiftRight32<4>(bitsB);
            imaxB.setAnd(bitsB, DAT_143830df0);

            hkVector4 minA, maxA, minB, maxB;
            iminA.convertS32ToF32(minA);
            imaxA.convertS32ToF32(maxA);
            iminB.convertS32ToF32(minB);
            imaxB.convertS32ToF32(maxB);
            minA.mul(minA);
            maxA.mul(maxA);
            minB.mul(minB);
            maxB.mul(maxB);

            aabbA.m_min.setAddMul(parent.m_min, minA, extent);
            aabbA.m_max.setSubMul(parent.m_max, maxA, extent);
            aabbB.m_min.setAddMul(parent.m_min, minB, extent);
            aabbB.m_max.setSubMul(parent.m_max, maxB, extent);
        }
    };

    struct Codec3Axis5 : public Codec3Axis
    {
        hkUint8 m_hiData;
        hkUint8 m_loData;

        int getDelta() const { return ((m_hiData & 0x7f) << 8) | m_loData; }
    };

    struct DynamicStorage5Base
    {
        const Codec3Axis5* getNode(int index, bool) const { return &m_nodes[index]; }

        hkArray<Codec3Axis5, hkContainerHeapAllocator> m_nodes;
    };

    class DynamicStorage5 : public DynamicStorage5Base
    {
    };

    template <typename StorageType>
    class Tree : public StorageType
    {
    public:
        struct Slot
        {
            hkAabb m_aabb;
            hkPadSpu<int> m_index;
        };

        struct NodeContext : public Slot
        {
            const Codec3Axis5* m_node;
        };

        void fetchChildren(const NodeContext& context, NodeContext* children, bool useCache) const;

        hkAabb m_domain;
    };
}

template <>
void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::fetchChildren(const NodeContext& context, NodeContext* children, bool useCache) const
{
    children[0].m_index = context.m_index + 1;
    children[1].m_index = context.m_index + 2 * context.m_node->getDelta();
    children[0].m_node = getNode(children[0].m_index, useCache);
    children[1].m_node = getNode(children[1].m_index, useCache);
    hkcdStaticTree::Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
}
}   // namespace f4m_1415e4db0

// @f4 0x1415e4eb0
namespace f4m_1415e4eb0 {
struct Object
{
    uint8_t unknown000[0x90];
    uint32_t unknown090;
};

struct Target
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual bool unknown020(uint32_t value) = 0;
};

bool FUN_1415e4eb0(Object* object, Target* target, uint32_t value)
{
    return target == NULL || target->unknown020(value << object->unknown090);
}
}   // namespace f4m_1415e4eb0

// @f4 0x1415e4ef0
namespace f4m_1415e4ef0 {
struct Checker_1415e4ef0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual bool unk20(uint32_t value) = 0;
};

struct Object_1415e4ef0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint32_t shift;
};

bool FUN_1415e4ef0(const Object_1415e4ef0* config, Checker_1415e4ef0* checker, uint32_t value)
{
    if (checker == 0 || checker->unk20(value << config->shift))
        return true;
    return false;
}
}   // namespace f4m_1415e4ef0

// @f4 0x1415e4f30
namespace f4m_1415e4f30 {
class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

struct hknpShapeKeyMask : public hkBaseObject
{
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool isShapeKeyEnabled(uint32_t key) const;     // slot 4
};

namespace hknpCompressedMeshShapeInternals
{
    struct BaseBinaryQuery
    {
        bool filterPrimitiveKeyInB(const hknpShapeKeyMask* mask, unsigned int key) const;

        char pad00[0x124];
        int m_bitsShiftB;       // 0x124
    };
}

// src: PC_PDB_2019 0x1415e4f30
bool hknpCompressedMeshShapeInternals::BaseBinaryQuery::filterPrimitiveKeyInB(const hknpShapeKeyMask* mask, unsigned int key) const
{
    if (mask && !mask->isShapeKeyEnabled(key << m_bitsShiftB))
        return false;
    return true;
}
}   // namespace f4m_1415e4f30

// @f4 0x1415e4f90
namespace f4m_1415e4f90 {
struct RecordArray_1415e4f90
{
    uint8_t* data;      
    int count;          
};

int FUN_1415e4f90(const RecordArray_1415e4f90* array, uint32_t value)
{
    int64_t count = array->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0) {
        const uint8_t* record = array->data + 3;
        do {
            uint8_t flags = *record;
            if ((flags & 1) == 0 && value == (flags >> 1))
                return index;
            ++i;
            ++index;
            record += 4;
        } while (i < count);
    }
    return -1;
}
}   // namespace f4m_1415e4f90

// @f4 0x1415e4fd0
namespace f4m_1415e4fd0 {
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum e) : m_enum(e) {}
    bool operator==(hkResultEnum e) const { return m_enum == e; }
    hkResultEnum m_enum;
};

class hkContainerHeapAllocator {};
template <typename K> struct hkMapOperations {};

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    hkResult get(K key, V* out) const;

    void* m_elem;
    unsigned int m_numElems;
    unsigned int m_hashMod;
};

template <typename K, typename V, typename Ops, typename A>
class hkMap : public hkMapBase<K, V, Ops>
{
};

template <typename K, typename V, typename A>
class hkPointerMap
{
public:
    hkResult get(K key, V* out) const;

    hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, A> m_map;
};

// src: PC_PDB_2019 0x1415e4fd0
template <>
hkResult hkPointerMap<int, int, hkContainerHeapAllocator>::get(int key, int* out) const
{
    unsigned __int64 tmp;
    if (m_map.get((unsigned __int64)(__int64)key, &tmp) == HK_SUCCESS)
    {
        *out = (int)tmp;
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}
}   // namespace f4m_1415e4fd0
