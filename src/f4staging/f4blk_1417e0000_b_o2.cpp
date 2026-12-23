// src/f4staging/f4blk_1417e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417eb030
namespace f4m_1417eb030 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4c8;
struct Alloc_1417eb030 {
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};
struct Elem_1417eb030 {
    uint8_t unk00[24];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1417eb030
template <>
hkResult hkArray<Elem_1417eb030, Alloc_1417eb030>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1417eb030::get(), this, newCap, static_cast<int>(sizeof(Elem_1417eb030)));
    }
    return hkResult(0);
}
}   // namespace f4m_1417eb030

// @f4 0x1417eb0a0
namespace f4m_1417eb0a0 {
void FUN_1417eb0d0(void* owner, uint32_t* result, void* arg, int32_t capacity);

void FUN_1417eb0a0(void* owner, void* arg, int32_t count)
{
    int32_t doubled = count + count;
    int32_t capacity = 8;
    while (capacity < doubled)
        capacity += capacity;

    uint32_t result;
    FUN_1417eb0d0(owner, &result, arg, capacity);
}
}   // namespace f4m_1417eb0a0

// @f4 0x1417ebea0
namespace f4m_1417ebea0 {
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
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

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

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerTempAllocator::s_alloc
extern hkContainerTempAllocator::Allocator DAT_14382a4c8;

inline hkMemoryAllocator& hkContainerTempAllocator::get(const void*)
{
    return DAT_14382a4c8;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1417ebea0
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<unsigned char, hkContainerTempAllocator>::setSize(int n, unsigned char const& fill);
}   // namespace f4m_1417ebea0

// @f4 0x1417ebf70
namespace f4m_1417ebf70 {
// src: PC_PDB_2019 0x1417ebf70
extern "C" hkContainerHeapAllocator::Allocator DAT_14382a4c8;
namespace {
class Writer { public: class MemberWriteFlags : public hkArray<unsigned char> {
public: void toBytes(unsigned char* out); }; };
static __forceinline void zfill(unsigned char* d, int n) {
    for (int k = 0; k < n; ++k) d[k] = 0;
}
void Writer::MemberWriteFlags::toBytes(unsigned char* out)
{
    const int numFlags = m_size;
    const int numPadded = (numFlags + 7) & ~7;
    if (getCapacity() < numPadded) {
        int cap2 = getCapacity() + getCapacity();
        int newSize = (numPadded < cap2) ? cap2 : numPadded;
        hkArrayUtil::_reserve(DAT_14382a4c8, this, newSize, 1);
    }
    int extra = numPadded - m_size;
    zfill(m_data + m_size, extra);
    m_size = numPadded;
    for (int i = 0; i < m_size; i += 8) {
        unsigned char* d = m_data + i;
        unsigned char packed = d[7];
        packed = (unsigned char)((packed << 1) | d[6]);
        packed = (unsigned char)((packed << 1) | d[5]);
        packed = (unsigned char)((packed << 1) | d[4]);
        packed = (unsigned char)((packed << 1) | d[3]);
        packed = (unsigned char)((packed << 1) | d[2]);
        packed = (unsigned char)((packed << 1) | d[1]);
        packed = (unsigned char)((packed << 1) | d[0]);
        *out++ = packed;
    }
    if (getCapacity() < numFlags) {
        int cap2 = getCapacity() + getCapacity();
        int newSize = (numFlags < cap2) ? cap2 : numFlags;
        hkArrayUtil::_reserve(DAT_14382a4c8, this, newSize, 1);
    }
    m_size = numFlags;
}
}
}   // namespace f4m_1417ebf70
