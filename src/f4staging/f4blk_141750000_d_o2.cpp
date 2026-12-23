// src/f4staging/f4blk_141750000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <atomic>

// @f4 0x14175d180
namespace f4m_14175d180 {
struct AsciiString_14175d180 {
    char* data;      
    int32_t length;  
};

void FUN_14175d180(AsciiString_14175d180* str)
{
    for (int32_t i = 0; i < str->length - 1; ++i)
    {
        char* data = str->data;
        char c = data[i];
        data[i] = (c >= 'A' && c <= 'Z') ? c + 0x20 : c;
    }
}
}   // namespace f4m_14175d180

// @f4 0x14175d1d0
namespace f4m_14175d1d0 {
namespace hkString
{
    inline char toUpper(char c)
    {
        return static_cast<char>((c >= 'a' && c <= 'z') ? c - ('a' - 'A') : c);
    }
}

struct hkContainerTempAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, unsigned N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

class hkStringBuf
{
public:
    int getLength() const { return m_string.getSize() - 1; }

    void upperCase();

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x14175d1d0
void hkStringBuf::upperCase()
{
    for (int i = 0; i < getLength(); ++i)
    {
        m_string[i] = hkString::toUpper(m_string[i]);
    }
}
}   // namespace f4m_14175d1d0

// @f4 0x14175d220
namespace f4m_14175d220 {
// src: PC_PDB_2019 0x14175d220  hkArray<char,hkContainerTempAllocator>& hkStringBuf::getArray()
struct FUN_14175d220
{
    FUN_14175d220();
};

FUN_14175d220::FUN_14175d220()
{
}
}   // namespace f4m_14175d220

// @f4 0x14175d230
namespace f4m_14175d230 {
char FUN_14175d230(char i)
{
    return i >= 'A' && i <= 'Z' ? i + ('a' - 'A') : i;
}
}   // namespace f4m_14175d230

// @f4 0x14175d250
namespace f4m_14175d250 {
int FUN_14175d250(char c)
{
    if ((uint8_t)(c - 'a') <= 'z' - 'a')
        return c - ('a' - 'A');
    return c;
}
}   // namespace f4m_14175d250

// @f4 0x14175d270
namespace f4m_14175d270 {
int FUN_14175d270(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_14175d270

// @f4 0x14175d280
namespace f4m_14175d280 {
int FUN_14175d280(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_14175d280

// @f4 0x14175d290
namespace f4m_14175d290 {
void FUN_14175d290(uint8_t *argument1,int argument2,int64_t argument3)
{
  uint8_t *value1;
  int64_t value2;

  value2 = (int64_t)argument2;
  if (0 < argument2) {
    value1 = argument1;
    do {
      *value1 = value1[argument3 - (int64_t)argument1];
      value2 = value2 + -1;
      value1 = value1 + 1;
    } while (value2 != 0);
  }
  return;
}
}   // namespace f4m_14175d290

// @f4 0x14175d2c0
namespace f4m_14175d2c0 {
int FUN_14175d2c0(char* dst, int n, const char* src)
{
    long long i = 0;
    while (i < n)
        dst[i++] = *src;
    return (int)i;
}
}   // namespace f4m_14175d2c0

// @f4 0x14175d2f0
namespace f4m_14175d2f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkTrait
{
    template <bool B>
    struct TraitBool
    {
    };
}

void FUN_14175d2f0(const char** t, int n, const char* const& tcopy, hkTrait::TraitBool<true> __formal)
{
    for (int i = 0; i < n; ++i)
        t[i] = tcopy;
}
}   // namespace f4m_14175d2f0

// @f4 0x14175d320
namespace f4m_14175d320 {
namespace hkTrait
{
    template <bool b> struct TraitBool {};
}

struct hkArrayUtil
{
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<true>);
};

template <class T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<true>)
{
}

// src: PC_PDB_2019 0x14175d320
template void hkArrayUtil::destruct<char const*>(char const** t, int n, hkTrait::TraitBool<true>);
}   // namespace f4m_14175d320

// @f4 0x14175d330
namespace f4m_14175d330 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* FUN_14175d330(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_14175d330

// @f4 0x14175d350
namespace f4m_14175d350 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* FUN_14175d350(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_14175d350

// @f4 0x14175d370
namespace f4m_14175d370 {
// src: PC_PDB_2019 0x140060630 (twin 0x14175d370)

struct hkMemoryAllocator_14175d370 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_14175d370 {
    uint64_t f;
};

template <typename T>
struct hkArray_14175d370 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14175d370*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14175d370<Elem_14175d370>;
}   // namespace f4m_14175d370

// @f4 0x14175d3e0
namespace f4m_14175d3e0 {
// src: placeholder name FUN_14175d3e0 (the real member is an hkArray<char> assignment; shape from local disassembly)
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void *bufAlloc(int &numBytesInOut);
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub DAT_14382a4c8;
struct hkArrayStub_14175d3e0 {
    char *data; int size; int capacityAndFlags;
    hkArrayStub_14175d3e0 &FUN_14175d3e0(const hkArrayStub_14175d3e0 &other);
};
hkArrayStub_14175d3e0 &hkArrayStub_14175d3e0::FUN_14175d3e0(const hkArrayStub_14175d3e0 &other)
{
    if ((capacityAndFlags & 0x3fffffff) < other.size) {
        if (capacityAndFlags >= 0)
            static_cast<hkMemoryAllocatorStub &>(DAT_14382a4c8).bufFree(data, capacityAndFlags & 0x3fffffff);
        int bytes = other.size;
        data = (char *)static_cast<hkMemoryAllocatorStub &>(DAT_14382a4c8).bufAlloc(bytes);
        capacityAndFlags = bytes;
    }
    int n = other.size;
    size = n;
    char *dst = data;
    const char *src = other.data;
    for (int i = 0; i < n; i++)
        dst[i] = src[i];
    return *this;
}
}   // namespace f4m_14175d3e0

// @f4 0x14175d480
namespace f4m_14175d480 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator DAT_14382a4c8;   // hkContainerTempAllocator::s_alloc

struct hkContainerTempAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};

template <class T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
};

template <class T, int N, class Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    hkArray<T, Allocator>& operator=(const hkInplaceArray& a);

    T m_storage[N];
};

// src: PC_PDB_2019 0x14175d480

template <>
hkArray<char, hkContainerTempAllocator>& hkInplaceArray<char, 128, hkContainerTempAllocator>::operator=(const hkInplaceArray& a)
{
    if ((this->m_capacityAndFlags & hkArrayBase<char>::CAPACITY_MASK) < a.m_size)
    {
        if (this->m_capacityAndFlags >= 0)
            hkContainerTempAllocator::get().bufFree(this->m_data, this->m_capacityAndFlags & hkArrayBase<char>::CAPACITY_MASK);
        int numBytes = a.m_size;
        this->m_data = (char*)hkContainerTempAllocator::get().bufAlloc(numBytes);
        this->m_capacityAndFlags = numBytes;
    }
    int n = a.m_size;
    this->m_size = n;
    char* dst = this->m_data;
    const char* src = a.m_data;
    for (int i = 0; i < n; i++)
        dst[i] = src[i];
    return *this;
}
}   // namespace f4m_14175d480

// @f4 0x14175d530
namespace f4m_14175d530 {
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

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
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

    // src: PC_PDB_2019 0x14175d530
    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert)
    {
        const int newsize = m_size + numtoinsert;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkArrayUtil::copy<T>(m_data + m_size, a, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<char>::_append(hkMemoryAllocator& alloc, const char* a, int numtoinsert);
}   // namespace f4m_14175d530

// @f4 0x14175d5d0
namespace f4m_14175d5d0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_14175d5d0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14175d5d0

// @f4 0x14175d630
namespace f4m_14175d630 {
// src: PC_PDB_2019 0x14175d630
// hkArrayBase<char>::_insertAt
// Inserts count elements at the given index through the splice path.

class hkMemoryAllocator
{
};

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
	void _spliceInto(hkMemoryAllocator& alloc, int i, int front, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count)
{
	_spliceInto(alloc, i, 0, t, count);
}

template void hkArrayBase<char>::_insertAt(hkMemoryAllocator& alloc, int i, char const* t, int count);
}   // namespace f4m_14175d630

// @f4 0x14175d650
namespace f4m_14175d650 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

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

    // src: PC_PDB_2019 0x14175d650
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<char>::_pushBack(hkMemoryAllocator& alloc, char const& t);
}   // namespace f4m_14175d650

// @f4 0x14175d6a0
namespace f4m_14175d6a0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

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

    // src: PC_PDB_2019 0x14175d6a0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<const char*>::_pushBack(hkMemoryAllocator& alloc, const char* const& t);
}   // namespace f4m_14175d6a0

// @f4 0x14175d6f0
namespace f4m_14175d6f0 {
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

namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}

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

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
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

    // Replaces numdel elements at index with numtoinsert elements copied from p (POD).
    // src: PC_PDB_2019 0x14175d6f0
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        int newsize = m_size - numdel + numtoinsert;
        int numToMove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numToMove * static_cast<int>(sizeof(T)));
        hkArrayUtil::copy<T>(m_data + index, p, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


template void hkArrayBase<char>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, char const* p, int numtoinsert);
}   // namespace f4m_14175d6f0

// @f4 0x14175d800
namespace f4m_14175d800 {
// src: PC_PDB_2019 0x140060630 (twin 0x14175d800)

struct hkMemoryAllocator_14175d800 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_14175d800 {
    uint64_t f;
};

template <typename T>
struct hkArray_14175d800 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14175d800*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14175d800<Elem_14175d800>;
}   // namespace f4m_14175d800

// @f4 0x14175d890
namespace f4m_14175d890 {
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

// src: PC_PDB_2019 0x14175d890
template <>
hkArrayBase<char>& hkArrayBase<char>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>)
{
    if (getCapacity() < a.m_size)
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<char>(m_data, getCapacity());
        int n = a.m_size;
        m_data = alloc._bufAlloc<char>(n);
        m_capacityAndFlags = n;
    }
    m_size = a.m_size;
    hkArrayUtil::copy<char>(m_data, a.m_data, m_size);
    return *this;
}
}   // namespace f4m_14175d890

// @f4 0x14175d950
namespace f4m_14175d950 {
// src: PC_PDB_2019 0x14175d950
// hkArray<char, hkContainerTempAllocator>::insertAt
// Inserts count elements at the given index through the array base's splice path.

class hkMemoryAllocator
{
};

struct hkContainerHeapAllocator
{
};

struct hkContainerTempAllocator
{
};

// The engine's allocator instances.
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T, class ALLOC>
class hkArray : public hkArrayBase<T>
{
public:
	void insertAt(int i, T const* t, int count);
};

template <class T, class ALLOC>
void hkArray<T, ALLOC>::insertAt(int i, T const* t, int count)
{
	_insertAt(DAT_14382a4c8, i, t, count);
}

template void hkArray<char, hkContainerTempAllocator>::insertAt(int i, char const* t, int count);
}   // namespace f4m_14175d950

// @f4 0x14175d990
namespace f4m_14175d990 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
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


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x14175d990
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

template void hkArray<char, hkContainerTempAllocator>::pushBack(char const& e);
}   // namespace f4m_14175d990

// @f4 0x14175d9e0
namespace f4m_14175d9e0 {
// FUN_14175d9e0: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4c8;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4c8;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_14175d9e0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_14175d9e0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_14175d9e0(const uint64_t& t);
}   // namespace f4m_14175d9e0

// @f4 0x14175dab0
namespace f4m_14175dab0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object2
{
    void* m0;
    int m8;
    uint8_t padc[0xc];
    unsigned char m18;
    unsigned char m19;
};

void FUN_14175dfb0(Object2*, Object*, unsigned char);

void FUN_14175dab0(Object2* apArg1, Object* apArg2, unsigned char apArg3)
{
    void* value = apArg2->m8;
    apArg1->m8 = 0;
    apArg1->m0 = value;
    (&apArg1->m18)[0] = 0;
    apArg1->m19 = apArg3;
    FUN_14175dfb0(apArg1, apArg2, apArg3);
}
}   // namespace f4m_14175dab0

// @f4 0x14175dae0
namespace f4m_14175dae0 {
extern void FUN_14175db30(void);
extern void FUN_14175dfb0(uint64_t, uint64_t);

void FUN_14175dae0(int64_t argument1,uint64_t argument2)
{
  if (*(int *)(argument1 + 0x28) != 0) {
    if (((*(int *)(argument1 + 8) == 0) && (*(int *)(argument1 + 0x28) == 1)) &&
       (*(char *)(argument1 + 0x18) == '\0')) {
      return;
    }
    FUN_14175db30();
  }
  FUN_14175dfb0((uint64_t)(argument1), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_14175dae0

// @f4 0x14175db30
namespace f4m_14175db30 {
struct hkBlockStreamBase
{
    struct Block;
    class Stream;
};

class hkThreadLocalBlockStreamAllocator
{
public:
    void blockFreeBatch(hkBlockStreamBase::Block** blocks, int numBlocks);
};

class hkBlockStreamBase::Stream
{
public:
    void clear(hkThreadLocalBlockStreamAllocator* tlAllocator);

    char pad00[8];
    int m_numTotalElements;             // 0x08
    char pad0c[0x18 - 0x0c];
    bool m_partiallyFreed;              // 0x18
    char pad19[0x20 - 0x19];
    Block** m_blocksData;               // 0x20
    int m_blocksSize;                   // 0x28
};

// src: PC_PDB_2019 0x14175db30
void hkBlockStreamBase::Stream::clear(hkThreadLocalBlockStreamAllocator* tlAllocator)
{
    int numBlocks = m_blocksSize;
    if (m_partiallyFreed)
    {
        Block** src = m_blocksData;
        Block** dst = m_blocksData;
        for (int i = 0; i < numBlocks; i++, src++)
        {
            if (*src)
                *dst++ = *src;
        }
        m_partiallyFreed = false;
        numBlocks = (int)(dst - m_blocksData);
    }
    if (numBlocks != 0)
        tlAllocator->blockFreeBatch(m_blocksData, numBlocks);
    m_blocksSize = 0;
    m_numTotalElements = 0;
}
}   // namespace f4m_14175db30

// @f4 0x14175dba0
namespace f4m_14175dba0 {
extern "C" {
    extern unsigned char DAT_14382a4d0[];
    void FUN_14175db30(void*, void*);
    void FUN_14175dfb0(void*, void*);
    void FUN_14175e160(void*, void*, int, void*, int);
    void FUN_141764e00(void*, void*, void*);
}

struct StreamBlock
{
    uint8_t pad0[0x4];
    int m_index;
    void* m_next;
};

struct Stream
{
    uint8_t pad0[0x8];
    int m_numTotalElements;
    uint8_t padc[0x14];
    void** m_blocks;
    int m_blocksSize;

    void FUN_14175dba0(void* __restrict tlAllocator, Stream* inStream);
};

void Stream::FUN_14175dba0(void* __restrict tlAllocator, Stream* inStream)
{
    if (inStream->m_numTotalElements == 0)
    {
        if (m_blocksSize == 0)
            FUN_14175dfb0(this, tlAllocator);

        FUN_14175db30(inStream, tlAllocator);
        return;
    }

    int blockIndex = m_blocksSize;
    if (blockIndex != 0)
    {
        if (m_numTotalElements == 0)
        {
            FUN_141764e00(tlAllocator, m_blocks[0], inStream);
            m_blocksSize = 0;
        }
        else
        {
            ((StreamBlock*)m_blocks[blockIndex - 1])->m_next = inStream->m_blocks[0];
        }
    }

    int oldSize = m_blocksSize;
    FUN_14175e160(&m_blocks, DAT_14382a4d0, oldSize, inStream->m_blocks, inStream->m_blocksSize);
    inStream->m_blocksSize = 0;

    for (int i = oldSize; i < m_blocksSize; ++i)
        ((StreamBlock*)m_blocks[i])->m_index = i;

    int numElements = inStream->m_numTotalElements;
    m_numTotalElements += numElements;
    inStream->m_numTotalElements = 0;
}
}   // namespace f4m_14175dba0

// @f4 0x14175dca0
namespace f4m_14175dca0 {
__declspec(noalias) void FUN_14175dfb0(__int64, __int64, __int64, __int64);

void FUN_14175dca0(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    unsigned int v1006;
    __int64 v1007;
    int v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    unsigned int v1014;
    __int64 v1015;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    v1004 = (__int64)((__int64)(a1));
    v1005 = (__int64)((__int64)(a0));
    if ((unsigned char)*(unsigned char*)((char*)((__int64)(a0)) + 24) != (unsigned char)0) {
        v1006 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 40));
        v1007 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 32));
        std::atomic_signal_fence(std::memory_order_seq_cst); v1008 = (unsigned int)((unsigned int)0);
        v1009 = (unsigned int)((unsigned int)0);
        v1010 = (unsigned int)((unsigned int)0);
        v1011 = (__int64)(v1007);
        if ((int)(v1006) > (int)0) {
            v1012 = (unsigned int)(v1006);
            do {
                v1013 = (__int64)(*(__int64*)((char*)(v1007)));
                if (v1013 != (__int64)0) {
                    if (v1010 != (__int64)0) {
                        *(__int64*)((char*)(v1010) + 8) = (__int64)(v1013);
                    }
                    *(__int64*)((char*)(v1011)) = (__int64)(v1013);
                    v1014 = (unsigned int)(*(unsigned short*)((char*)(v1013)));
                    v1011 = (__int64)(v1011 + (__int64)8);
                    ((int*)((char*)(v1013) + 4))[0] = (int)(v1008);
                    v1010 = (__int64)(v1013);
                    v1009 = (unsigned int)(v1009 + v1014);
                    v1008 = (unsigned int)(v1008 + (unsigned int)1);
                }
                v1007 = (__int64)(v1007 + (__int64)8);
                v1012 = (__int64)(v1012 - (__int64)1);
            } while (v1012 != (__int64)0);
            if (v1010 != (__int64)0) {
                *(__int64*)((char*)(v1010) + 8) = (__int64)(v1012);
            }
        }
        v1015 = (__int64)(v1011 - (__int64)*(__int64*)((char*)(v1005) + 32));
        *(int*)((char*)(v1005) + 8) = (int)(v1009);
        v1017 = (__int64)(v1015 >> (unsigned char)3);
        *(int*)((char*)(v1005) + 40) = (int)((unsigned int)(v1017));
        if ((unsigned int)(v1017) == (unsigned int)0) {
            v1018 = (__int64)(v1004);
            v1019 = (__int64)(v1005);
            FUN_14175dfb0((__int64)(v1019), (__int64)(v1018), (__int64)(v1017), (__int64)(v1007));
        }
        *(unsigned char*)((char*)(v1005) + 24) = (unsigned char)((unsigned char)0);
    }
    return;
}
}   // namespace f4m_14175dca0

// @f4 0x14175dd50
namespace f4m_14175dd50 {
class hkThreadLocalBlockStreamAllocator;

struct hkBlockStreamBase
{
    struct Block
    {
        int m_unused;
        int m_numElements;      // 0x04
    };

    class Range
    {
    public:
        Block* m_startBlock;                // 0x00
    };

    class Stream
    {
    public:
        void freeAllBlocksBeforeRange(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, const Range* range);
        void fixupConsumedBlocks(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);

    protected:
        void freeBlockWithIndex(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, Block* __restrict block, int blockIndex);

    public:
        char pad00[0x20];
        Block** m_blocks;                   // 0x20
    };
};

// src: PC_PDB_2019 0x14175dd50
void hkBlockStreamBase::Stream::freeAllBlocksBeforeRange(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, const Range* range)
{
    for (int i = 0; i < range->m_startBlock->m_numElements; ++i)
        freeBlockWithIndex(tlAllocator, m_blocks[i], i);
    fixupConsumedBlocks(tlAllocator);
}
}   // namespace f4m_14175dd50

// @f4 0x14175dfb0
namespace f4m_14175dfb0 {
extern const __m128 DAT_143828470;

class hkBlockStreamAllocator;
class hkThreadLocalBlockStreamAllocator;

namespace hkBlockStreamBase
{
    struct Block
    {
        unsigned int m_numElementsAndBytesUsed;
        int m_blockIndexInStream;
        Block* m_next;
        hkBlockStreamAllocator* m_allocator;
        class Stream* m_blockStream;
        unsigned char m_data[4064];
    };

    class Stream
    {
    public:
        Block* blockAlloc(hkThreadLocalBlockStreamAllocator* tlAllocator);

        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };
}

class hkThreadLocalBlockStreamAllocator
{
public:
    hkBlockStreamBase::Block* blockAlloc();
};

// src: PC_PDB_2019 0x14175dfb0
hkBlockStreamBase::Block* hkBlockStreamBase::Stream::blockAlloc(hkThreadLocalBlockStreamAllocator* tlAllocator)
{
    Block* block = tlAllocator->blockAlloc();
    if (m_zeroNewBlocks)
    {
        hkString::memClear128(block, sizeof(Block));
    }
    else
    {
        __m128 zero = DAT_143828470;
        reinterpret_cast<__m128*>(block)[0] = zero;
        reinterpret_cast<__m128*>(block)[1] = zero;
    }
    hkBlockStreamAllocator* alloc = m_allocator;
    int idx = m_blocks.getSize();
    block->m_allocator = alloc;
    block->m_blockIndexInStream = idx;
    m_blocks.pushBack(block);
    return block;
}
}   // namespace f4m_14175dfb0
