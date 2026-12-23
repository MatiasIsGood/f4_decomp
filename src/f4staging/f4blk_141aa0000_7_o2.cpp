// src/f4staging/f4blk_141aa0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include <cstdint>
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x141aa7110
namespace f4m_141aa7110 {
class Object_141aaae70;

class Allocator_141aa7110 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

class FreeList_141aa7110 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk20(void* block, uint32_t size);
};

struct Item_141aa7110 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct ItemArray_141aa7110 {
    Item_141aa7110* data;   
    uint32_t size;          
    uint32_t capacity;      
};

extern Object_141aaae70 DAT_14382a4d0;
extern uint32_t DAT_145b02960;
extern void* DAT_142c175d0;

void FUN_1414b01c0(Item_141aa7110* item);

ItemArray_141aa7110* FUN_141aa7110(ItemArray_141aa7110* array, int flags)
{
    Item_141aa7110* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index)
        FUN_1414b01c0(&items[index]);

    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0) {
        Allocator_141aa7110* allocator = reinterpret_cast<Allocator_141aa7110*>(reinterpret_cast<uint8_t*>(&DAT_14382a4d0));
        allocator->unk20(array->data, (capacity & 0x3fffffff) * 40);
    }
    array->data = 0;
    array->capacity = 0x80000000;

    if (flags & 1) {
        void* tls = reinterpret_cast<void*(__stdcall*)(DWORD)>(DAT_142c175d0)((*reinterpret_cast<DWORD*>(&DAT_145b02960)));
        FreeList_141aa7110* freeList = *reinterpret_cast<FreeList_141aa7110**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
        freeList->unk20(array, 16);
    }

    return array;
}
}   // namespace f4m_141aa7110

// @f4 0x141aa71d0
namespace f4m_141aa71d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141aa0c80(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141aa71d0(void* self, uint32_t flags) {
    FUN_141aa0c80(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x98);
    }
    return self;
}
}   // namespace f4m_141aa71d0

// @f4 0x141aa7220
namespace f4m_141aa7220 {
// src: PC_PDB_2019 0x141aa7220
// hkMonitorStreamAnalyzerPrintByTypeInfo's scalar deleting destructor: runs the destructor, then (when asked) returns
// the object to the thread's Havok debug heap.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& debug() { return *m_debug; }

    uint8_t unk00[0x60];
    hkMemoryAllocator* m_debug;
};

extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
}

struct hkMonitorStreamAnalyzerPrintByTypeInfo
{
    ~hkMonitorStreamAnalyzerPrintByTypeInfo();

    void operator delete(void* p)
    {
        if (p)
            hkMemoryRouter::getInstance().debug().blockFree(p, sizeof(hkMonitorStreamAnalyzerPrintByTypeInfo));
    }

    void* FUN_141aa7220(unsigned int auiFlags);

    uint8_t unk00[0xb8];
};

// The compiler-generated scalar deleting destructor, written out under the placeholder name.
void* hkMonitorStreamAnalyzerPrintByTypeInfo::FUN_141aa7220(unsigned int auiFlags)
{
    this->~hkMonitorStreamAnalyzerPrintByTypeInfo();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141aa7220

// @f4 0x141aa7270
namespace f4m_141aa7270 {
void FUN_140003110(void*);
void FUN_141aa0c80(void*, int);

void* FUN_141aa7270(void* apArg1, int apArg2)
{
    FUN_141aa0c80(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141aa7270

// @f4 0x141aa72a0
namespace f4m_141aa72a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1414b01c0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141aa72a0(void* self, uint32_t flags) {
    FUN_1414b01c0(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace f4m_141aa72a0

// @f4 0x141aa7360
namespace f4m_141aa7360 {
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

void FUN_141aa7360(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141aa7360

// @f4 0x141aa73c0
namespace f4m_141aa73c0 {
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

void FUN_141aa73c0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141aa73c0

// @f4 0x141aa7420
namespace f4m_141aa7420 {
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

void FUN_141aa7420(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141aa7420

// @f4 0x141aa7480
namespace f4m_141aa7480 {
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

class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
    public:
        ~Node();

        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
        void* unk40;
        void* unk48;
        void* unk50;
        void* unk58;
        void* unk60;
        void* unk68;
        void* unk70;
        void* unk78;
        void* unk80;
        void* unk88;
        void* unk90;
    };
};

// src: PC_PDB_2019 0x141aa7480
template <>
void hkArrayBase<hkMonitorStreamAnalyzer::Node>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<hkMonitorStreamAnalyzer::Node>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141aa7480

// @f4 0x141aa7510
namespace f4m_141aa7510 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141aa7510)

struct hkMemoryAllocator_141aa7510 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141aa7510 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_141aa7510 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141aa7510& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141aa7510<Elem_141aa7510>;
}   // namespace f4m_141aa7510

// @f4 0x141aa7600
namespace f4m_141aa7600 {
// src: PC_PDB_2019 0x141aa7600
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct hkMonitorStreamFrameInfo
{
	hkStringPtr m_name;
	char m_pad[32];

	~hkMonitorStreamFrameInfo() {}
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141aa7600
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkMonitorStreamFrameInfo>;
}   // namespace f4m_141aa7600

// @f4 0x141aa7690
namespace f4m_141aa7690 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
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

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x141aa7690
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

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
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
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter
    {
        ABSOLUTE_TIME_TIMER_0 = 0,
        ABSOLUTE_TIME_TIMER_1 = 1,
        ABSOLUTE_TIME_NOT_TIMED = -1
    };

    hkStringPtr         m_heading;
    int                 m_indexOfTimer0;
    int                 m_indexOfTimer1;
    AbsoluteTimeCounter m_absoluteTimeCounter;
    float               m_timerFactor0;
    float               m_timerFactor1;
    int                 m_threadId;
    int                 m_frameStreamStart;
    int                 m_frameStreamEnd;
};

template void hkArrayBase<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator> >::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_141aa7690

// @f4 0x141aa7790
namespace f4m_141aa7790 {
class hkMemoryAllocator;

// src: reasoned name
struct hkResult
{
    hkResult() {}

    int m_enum; // src: reasoned name
};

class hkArrayUtil
{
public:
    // src: PC_PDB_2019 0x1414d7140
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

// src: reasoned name
template <class T>
class hkArrayBase
{
public:
    // src: reasoned name
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: reasoned name
    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n)
        {
            int cap2 = 2 * getCapacity();
            int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;              // src: reasoned name
    int m_size;             // src: reasoned name
    int m_capacityAndFlags; // src: reasoned name
};

class hkMonitorStreamAnalyzer
{
public:
    // src: reasoned name
    struct Node
    {
        uint64_t unk00; // src: reasoned name
        uint64_t unk08; // src: reasoned name
        uint64_t unk10; // src: reasoned name
        uint64_t unk18; // src: reasoned name
        uint64_t unk20; // src: reasoned name
        uint64_t unk28; // src: reasoned name
        uint64_t unk30; // src: reasoned name
        uint64_t unk38; // src: reasoned name
        uint64_t unk40; // src: reasoned name
        uint64_t unk48; // src: reasoned name
        uint64_t unk50; // src: reasoned name
        uint64_t unk58; // src: reasoned name
        hkArrayBase<Node*> m_children; // src: reasoned name
        uint64_t unk70; // src: reasoned name
        uint64_t unk78; // src: reasoned name
        uint64_t unk80; // src: reasoned name
        uint64_t unk88; // src: reasoned name
        uint64_t unk90; // src: reasoned name
    };
};

// src: PC_PDB_2019 0x141aa7790
template <class T>
T* hkArrayBase<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    _reserve(alloc, oldSize + n);
    T* p = m_data + m_size;
    for (int i = 0; i < n; i++)
    {
        new (p + i) T;
    }
    m_size += n;
    return m_data + oldSize;
}

template hkMonitorStreamAnalyzer::Node* hkArrayBase<hkMonitorStreamAnalyzer::Node>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_141aa7790

// @f4 0x141aa78a0
namespace f4m_141aa78a0 {
// src: PC_PDB_2019 0x141aa78a0
// hkArrayBase<hkMonitorStreamAnalyzer::Node*>::_insertAt
// Inserts one element at the given index by forwarding to the counted overload.

class hkMemoryAllocator
{
};

class hkMonitorStreamAnalyzer
{
public:
	struct Node
	{
	};
};

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const& t);
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int i, T const& t)
{
	_insertAt(alloc, i, &t, 1);
}

template void hkArrayBase<hkMonitorStreamAnalyzer::Node*>::_insertAt(hkMemoryAllocator& alloc, int i, hkMonitorStreamAnalyzer::Node* const& t);
}   // namespace f4m_141aa78a0

// @f4 0x141aa78c0
namespace f4m_141aa78c0 {
// src: PC_PDB_2019 0x141aa78c0
// hkArrayBase<hkMonitorStreamAnalyzer::Node*>::_insertAt
// Inserts count elements at the given index through the splice path.

class hkMemoryAllocator
{
};

class hkMonitorStreamAnalyzer
{
public:
	struct Node
	{
	};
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

template void hkArrayBase<hkMonitorStreamAnalyzer::Node*>::_insertAt(hkMemoryAllocator& alloc, int i, hkMonitorStreamAnalyzer::Node* const* t, int count);
}   // namespace f4m_141aa78c0

// @f4 0x141aa78e0
namespace f4m_141aa78e0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
namespace hkArrayUtilC {
template <class T> inline void construct(T* t, int n, const T& tcopy) {
    for (int i = 0; i < n; ++i)
        t[i] = tcopy;
}
}
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    void clear() { m_size = 0; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkMonitorStreamAnalyzer { public: struct Node; };

// src: PC_PDB_2019 0x141aa78e0
template <>
void hkArrayBase<hkMonitorStreamAnalyzer::Node*>::_pushBack(hkMemoryAllocator& alloc, hkMonitorStreamAnalyzer::Node* const& t) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hkMonitorStreamAnalyzer::Node*));
    hkArrayUtilC::construct(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace f4m_141aa78e0

// @f4 0x141aa7930
namespace f4m_141aa7930 {
struct SourceEntry_141aa7930
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct DestEntry_141aa7930
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct EntryArray_141aa7930
{
    DestEntry_141aa7930* data;
    int32_t size;
    uint32_t capacityBits;
};

void FUN_1414d7200(void* lock, void* owner, int size);
void FUN_1414b0180(DestEntry_141aa7930* dest, const SourceEntry_141aa7930* source);

void FUN_141aa7930(EntryArray_141aa7930* array, void* lock, const SourceEntry_141aa7930* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, array, 0x10);

    DestEntry_141aa7930* slot = array->data + array->size;
    if (slot != 0)
    {
        FUN_1414b0180(slot, entry);
        slot->unk08 = entry->unk08;
    }

    array->size++;
}
}   // namespace f4m_141aa7930

// @f4 0x141aa79a0
namespace f4m_141aa79a0 {
struct TwoQwordEntry_141aa79a0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct TwoQwordEntryArray_141aa79a0
{
    TwoQwordEntry_141aa79a0* data;
    int32_t size;
    uint32_t capacityBits;
};

void FUN_1414d7200(void* lock, void* owner, int size);

void FUN_141aa79a0(TwoQwordEntryArray_141aa79a0* array, void* lock, const TwoQwordEntry_141aa79a0* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, array, 0x10);

    TwoQwordEntry_141aa79a0* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_141aa79a0

// @f4 0x141aa7a00
namespace f4m_141aa7a00 {
struct HashSlot_141aa7a00
{
    uint32_t value;
};

struct HashTable_141aa7a00
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_141aa7a00* slot, void* key, HashTable_141aa7a00* table, int capacity, int mode);

HashSlot_141aa7a00* FUN_141aa7a00(HashTable_141aa7a00* table, HashSlot_141aa7a00* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141aa7a00

// @f4 0x141aa7a50
namespace f4m_141aa7a50 {
struct HashSlot_141aa7a00;
struct HashTable_141aa7a00;

struct HashSlot_141aa7a50
{
    uint32_t value;
};

struct HashTable_141aa7a50
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141aa7a00*,void*,HashTable_141aa7a00*,int,int);

HashSlot_141aa7a50* FUN_141aa7a50(HashTable_141aa7a50* table, HashSlot_141aa7a50* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141aa7a00*)slot, key, (HashTable_141aa7a00*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141aa7a50

// @f4 0x141aa7aa0
namespace f4m_141aa7aa0 {
struct HashSlot_141aa7a00;
struct HashTable_141aa7a00;

struct HashSlot_141aa7aa0
{
    uint32_t value;
};

struct HashTable_141aa7aa0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141aa7a00*,void*,HashTable_141aa7a00*,int,int);

HashSlot_141aa7aa0* FUN_141aa7aa0(HashTable_141aa7aa0* table, HashSlot_141aa7aa0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141aa7a00*)slot, key, (HashTable_141aa7a00*)table, capacity, 0x98);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141aa7aa0

// @f4 0x141aa7af0
namespace f4m_141aa7af0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141aa7af0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141aa7af0
template <>
hkResult hkArrayBase<Elem_141aa7af0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141aa7af0)));
    }
    return hkResult(0);
}
}   // namespace f4m_141aa7af0

// @f4 0x141aa7b40
namespace f4m_141aa7b40 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141aa7b40 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141aa7b40
template <>
hkResult hkArrayBase<Elem_141aa7b40>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141aa7b40)));
    }
    return hkResult(0);
}
}   // namespace f4m_141aa7b40

// @f4 0x141aa7b90
namespace f4m_141aa7b90 {
// src: placeholder name FUN_141aa7b90 (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub_141aa7b90 {
    void *data; int size; int capacityAndFlags;
    hkResult FUN_141aa7b90(hkMemoryAllocator &allocator, int numElem);
};
hkResult hkArrayStub_141aa7b90::FUN_141aa7b90(hkMemoryAllocator &allocator, int numElem)
{
    if ((capacityAndFlags & 0x3fffffff) < numElem)
        return hkArrayUtil::_reserve(allocator, this, numElem, 8);
    return hkResult(0);
}
}   // namespace f4m_141aa7b90

// @f4 0x141aa7c00
namespace f4m_141aa7c00 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141aa7c00 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141aa7c00
template <>
void hkArrayBase<Elem_141aa7c00>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141aa7c00)));
    }
    m_size = n;
}
}   // namespace f4m_141aa7c00

// @f4 0x141aa7c60
namespace f4m_141aa7c60 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141aa7c60 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141aa7c60
template <>
void hkArrayBase<Elem_141aa7c60>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141aa7c60)));
    }
    m_size = n;
}
}   // namespace f4m_141aa7c60

// @f4 0x141aa7cc0
namespace f4m_141aa7cc0 {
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
    // src: PC_PDB_2019 0x141aa7cc0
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

class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter
    {
        ABSOLUTE_TIME_TIMER_0 = 0,
        ABSOLUTE_TIME_TIMER_1 = 1,
        ABSOLUTE_TIME_NOT_TIMED = -1
    };

    hkStringPtr         m_heading;
    int                 m_indexOfTimer0;
    int                 m_indexOfTimer1;
    AbsoluteTimeCounter m_absoluteTimeCounter;
    float               m_timerFactor0;
    float               m_timerFactor1;
    int                 m_threadId;
    int                 m_frameStreamStart;
    int                 m_frameStreamEnd;
};

template void hkArrayBase<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator> >::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_141aa7cc0

// @f4 0x141aa7e00
namespace f4m_141aa7e00 {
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
    // src: PC_PDB_2019 0x141aa7e00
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

namespace hkMonitorStreamAnalyzer { 
struct Node;
} 

template void hkArrayBase<hkMonitorStreamAnalyzer::Node*>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, hkMonitorStreamAnalyzer::Node* const* p, int numtoinsert);
}   // namespace f4m_141aa7e00

// @f4 0x141aa7f40
namespace f4m_141aa7f40 {
class hkMonitorStreamAnalyzer
{
public:
	struct Node
	{
		~Node();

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
	};
};

template <class T>
class hkArrayBase
{
public:
	void clear();

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141aa7f40
template <>
void hkArrayBase<hkMonitorStreamAnalyzer::Node>::clear()
{
	hkMonitorStreamAnalyzer::Node* data = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		data[i].~Node();
	m_size = 0;
}
}   // namespace f4m_141aa7f40

// @f4 0x141aa7fb0
namespace f4m_141aa7fb0 {
struct hkMonitorStreamAnalyzer { struct Node { char unk00[0xb0]; ~Node() throw(); }; };
struct TimerCollector { hkMonitorStreamAnalyzer::Node node; };
struct hkArrayBaseTimerCollector
{
    TimerCollector* m_data;
    int m_size;
    int m_capacityAndFlags;
    void FUN_141aa7fb0();
};
// src: PC_PDB_2019 0x141aa7fb0
void hkArrayBaseTimerCollector::FUN_141aa7fb0()
{
    TimerCollector* d = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        d[i].~TimerCollector();
    m_size = 0;
}
}   // namespace f4m_141aa7fb0
