// src/f4staging/f4blk_1418c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418c60b0
namespace f4m_1418c60b0 {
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

namespace hkbSceneCharacters { struct SceneCharacterInfo; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1418c60b0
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

template void hkArrayBase<hkbSceneCharacters::SceneCharacterInfo*>::_pushBack(hkMemoryAllocator& alloc, hkbSceneCharacters::SceneCharacterInfo* const& t);
}   // namespace f4m_1418c60b0

// @f4 0x1418c6100
namespace f4m_1418c6100 {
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

class hkbWorldListener;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1418c6100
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

template void hkArrayBase<hkbWorldListener*>::_pushBack(hkMemoryAllocator& alloc, hkbWorldListener* const& t);
}   // namespace f4m_1418c6100

// @f4 0x1418c6150
namespace f4m_1418c6150 {
// src: PC_PDB_2019 0x1418c6150
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkReferencedObject
{
public:
	void* m_vtable;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void addReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old + 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
				break;
		}
	}
};

class hkbSceneModifier : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _pushBack(hkMemoryAllocator& alloc, const T& t);
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArrayBase<hkRefPtr<hkbSceneModifier>>;
}   // namespace f4m_1418c6150

// @f4 0x1418c6220
namespace f4m_1418c6220 {
struct hkReferencedObject_1418c6220 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_1418c6220 {
    const hkReferencedObject_1418c6220* m_pntr;
    ~hkRefPtr_1418c6220() {
        const hkReferencedObject_1418c6220* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase_1418c6220 {
    hkRefPtr_1418c6220* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x1418c6220
void hkArrayBase_1418c6220::clear() {
    hkRefPtr_1418c6220* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_1418c6220();
    }
    m_size = 0;
}
}   // namespace f4m_1418c6220

// @f4 0x1418c62d0
namespace f4m_1418c62d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418c62d0)

struct hkMemoryAllocator_1418c62d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418c62d0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418c62d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418c62d0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418c62d0<Elem_1418c62d0>;
}   // namespace f4m_1418c62d0

// @f4 0x1418c6330
namespace f4m_1418c6330 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418c6330)

struct hkMemoryAllocator_1418c6330 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418c6330 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418c6330 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418c6330*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418c6330<Elem_1418c6330>;
}   // namespace f4m_1418c6330

// @f4 0x1418c6390
namespace f4m_1418c6390 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418c6390)

struct hkMemoryAllocator_1418c6390 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418c6390 {
    uint64_t f[5];
};

template <typename T>
struct hkArray_1418c6390 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418c6390() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418c6390*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418c6390<Elem_1418c6390>;
}   // namespace f4m_1418c6390

// @f4 0x1418c63f0
namespace f4m_1418c63f0 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkbSceneModifier : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x1418c63f0
template <>
void hkArray<hkRefPtr<hkbSceneModifier>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkbSceneModifier>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1418c63f0

// @f4 0x1418c6620
namespace f4m_1418c6620 {
// FUN_1418c6620: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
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

    void FUN_1418c6620(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1418c6620(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1418c6620(const uint64_t& t);
}   // namespace f4m_1418c6620

// @f4 0x1418c6680
namespace f4m_1418c6680 {
// FUN_1418c6680: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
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

    void FUN_1418c6680(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1418c6680(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1418c6680(const uint64_t& t);
}   // namespace f4m_1418c6680

// @f4 0x1418c66e0
namespace f4m_1418c66e0 {
// src: PC_PDB_2019 0x1418c66e0
class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void addReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old + 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
				break;
		}
	}
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

class hkContainerTempAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator DAT_14382a4d0;
extern hkContainerTempAllocator DAT_14382a4c8;

class hkbSceneModifier : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr != 0)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void pushBack(const T& t);
};

// src: PC_PDB_2019 0x1418c66e0
template <typename T, typename A>
void hkArray<T, A>::pushBack(const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArray<hkRefPtr<hkbSceneModifier>, hkContainerHeapAllocator>;
}   // namespace f4m_1418c66e0

// @f4 0x1418c6890
namespace f4m_1418c6890 {
extern void* (__stdcall *DAT_142c175d0)(unsigned long index);   // TlsGetValue import slot
extern unsigned long DAT_145b02960;     // hkMemoryRouter TLS index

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
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)DAT_142c175d0(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }
    char pad00[0x58];
    hkMemoryAllocator* m_heap;
};

class hkCriticalSection
{
public:
    hkCriticalSection(int spinCount) throw();
    static void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes); }
    static void operator delete(void*) {}
    char data[0x28];
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    void addReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkbPhysicsInterface : public hkReferencedObject
{
public:
    char pad[0x10];
};

class hkbAttachmentManager
{
public:
    hkbAttachmentManager(hkbPhysicsInterface* physicsInterface);

    void* m_data;                       // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0c
    hkbPhysicsInterface* m_physicsInterface;   // 0x10
    hkCriticalSection* m_criticalSection;      // 0x18
};

// src: PC_PDB_2019 0x1418c6890
hkbAttachmentManager::hkbAttachmentManager(hkbPhysicsInterface* physicsInterface)
{
    m_data = 0;
    m_size = 0;
    m_capacityAndFlags = 0x80000000;
    if (physicsInterface)
        physicsInterface->addReference();
    m_physicsInterface = physicsInterface;
    m_criticalSection = new hkCriticalSection(0);
}
}   // namespace f4m_1418c6890

// @f4 0x1418c6930
namespace f4m_1418c6930 {
extern uint32_t DAT_145b02960;

void FUN_1418c6b40(void* owner, int mode, bool present);

class TlsAllocator_1418c6930 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void Free(void* block, uint32_t size);
};

class GlobalAllocator_1418c6930 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

extern uint8_t DAT_14382a4d0[];

struct TlsData_1418c6930 {
    uint8_t pad0[0x58];
    TlsAllocator_1418c6930* allocator;
};

union TokenState_1418c6930 {
    long value;
    struct Parts_1418c6930 {
        uint16_t count;
        uint16_t flag;
    } parts;
};

struct Token_1418c6930 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void release();
    TokenState_1418c6930 state;
};

struct hkbAttachmentManager {
    void** data;
    uint32_t size;
    uint32_t capacity;
    Token_1418c6930* token;
    CRITICAL_SECTION* criticalSection;

    ~hkbAttachmentManager();
};

// src: PC_PDB_2019 0x1418c6930
hkbAttachmentManager::~hkbAttachmentManager()
{
    for (int index = (int)size - 1; index >= 0; --index) {
        FUN_1418c6b40(this, 0, data[index] != 0);
    }

    CRITICAL_SECTION* critical = criticalSection;
    if (critical != 0) {
        DeleteCriticalSection(critical);
        TlsData_1418c6930* tls = (TlsData_1418c6930*)TlsGetValue(DAT_145b02960);
        tls->allocator->Free(critical, 0x28);
    }

    Token_1418c6930* tok = token;
    if (tok != 0) {
        if (tok->state.parts.flag != 0) {
            long current;
            long next;
            do {
                current = tok->state.value;
                next = current ^ (((current - 1) ^ current) & 0xFFFF);
            } while (_InterlockedCompareExchange(&tok->state.value, next, current) != current);
            if ((uint16_t)next == 0)
                tok->release();
        }
    }
    (&token)[0] = 0;

    int cap = (int)capacity;
    (&size)[0] = 0;
    if (cap >= 0)
        reinterpret_cast<GlobalAllocator_1418c6930*>(DAT_14382a4d0)->Free(data, (cap & 0x3fffffff) * 8);
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1418c6930

// @f4 0x1418c6b40
namespace f4m_1418c6b40 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

struct hkbRefCounted {
  void **methods;
  union {
    volatile long count;
    struct {
      unsigned short refs, allocationFlags;
    };
  };
  __forceinline void Release() {
    if (!allocationFlags)
      return;
    long expected;
    long updated;
    do {
      expected = count;
      updated = expected ^ (((expected - 1) ^ expected) & 0xffff);
    } while (_InterlockedCompareExchange(&count, updated, expected) != expected);
    if ((updated & 0xffff) == 0) {
      typedef void (*Destroy)(hkbRefCounted *);
      reinterpret_cast<Destroy>(methods[3])(this);
    }
  }
};
class hkbAttachmentSetup;
struct hkbAttachmentInstance {
  hkbAttachmentSetup *m_setup;
};
extern void *FUN_1418c8b60(hkbAttachmentInstance *self, unsigned int flags);
class hkbPhysicsInterface;
class hkbAttachmentManager {
public:
  unsigned int detach(hkbAttachmentInstance *attachment, bool deleteAttachment);
  hkArray<hkbAttachmentInstance *> m_attachments;
  hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
  void *m_criticalSection;

private:
  void removeConstraint(hkbAttachmentInstance *attachment);
};

// src: PC_PDB_2019 0x1418c6b40
unsigned int hkbAttachmentManager::detach(hkbAttachmentInstance *attachment, bool deleteAttachment) {
  EnterCriticalSection(m_criticalSection);
  int index = m_attachments.indexOf(attachment);
  if (index >= 0) {
    removeConstraint(attachment);
    m_attachments.removeAtAndCopy(index);
    reinterpret_cast<hkbRefCounted *>(attachment->m_setup)->Release();
  }
  if (deleteAttachment && attachment) {
    FUN_1418c8b60(attachment, 1);
  }
  LeaveCriticalSection(m_criticalSection);
  return index >= 0;
}
}   // namespace f4m_1418c6b40

// @f4 0x1418c6e70
namespace f4m_1418c6e70 {
// src: PC_PDB_2019 0x1418c6e70
// hkbAttachmentManager::update: advance every attachment and drive the physics side of it.

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
};

template <typename ENUM, typename STORAGE>
struct hkEnum
{
    STORAGE m_storage;

    operator ENUM() const { return static_cast<ENUM>(m_storage); }
};

struct hkbAttachmentSetup
{
    enum AttachmentType
    {
        ATTACHMENT_TYPE_KEYFRAME_RIGID_BODY = 0,
        ATTACHMENT_TYPE_BALL_SOCKET_CONSTRAINT = 1,
        ATTACHMENT_TYPE_RAGDOLL_CONSTRAINT = 2,
        ATTACHMENT_TYPE_SET_WORLD_FROM_MODEL = 3,
        ATTACHMENT_TYPE_NONE = 4
    };

    char m_header[0x2c];
    hkEnum<AttachmentType, signed char> m_attachmentType;
};

struct hkbAttachmentInstance
{
    hkbAttachmentSetup* m_setup;
    char m_handles[0x60];
    float m_timeElapsed;
};

struct hkbSceneCharacters;
struct hkbPhysicsInterface;
struct hkCriticalSection;

class hkbAttachmentManager
{
public:
    void update(float timestep, hkbSceneCharacters& sceneCharacters, bool fixup);

private:
    void updateKeyframeRigidBody(float timestep, hkbAttachmentInstance* attachment, hkbSceneCharacters& sceneCharacters);
    void updateSetWorldFromModel(float timestep, hkbAttachmentInstance* attachment, hkbSceneCharacters& sceneCharacters, bool fixup);

    hkArray<hkbAttachmentInstance*> m_attachments;
    hkbPhysicsInterface* m_physicsInterface;
    hkCriticalSection* m_criticalSection;
};

void hkbAttachmentManager::update(float timestep, hkbSceneCharacters& sceneCharacters, bool fixup)
{
    const int numAttachments = m_attachments.getSize();
    for (int i = 0; i < numAttachments; i++)
    {
        hkbAttachmentInstance* attachment = m_attachments[i];

        if (!fixup)
        {
            attachment->m_timeElapsed += timestep;
        }

        switch (attachment->m_setup->m_attachmentType)
        {
        case hkbAttachmentSetup::ATTACHMENT_TYPE_KEYFRAME_RIGID_BODY:
            if (timestep > 0.0f && !fixup)
            {
                updateKeyframeRigidBody(timestep, attachment, sceneCharacters);
            }
            break;
        case hkbAttachmentSetup::ATTACHMENT_TYPE_SET_WORLD_FROM_MODEL:
            if (timestep > 0.0f || fixup)
            {
                updateSetWorldFromModel(timestep, attachment, sceneCharacters, fixup);
            }
            break;
        }
    }
}
}   // namespace f4m_1418c6e70

// @f4 0x1418c6f50
namespace f4m_1418c6f50 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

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
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbPhysicsInterface : public hkReferencedObject
{
};

class hkbAttachmentManager : public hkReferencedObject
{
public:
    void setPhysicsInterface(hkbPhysicsInterface* physicsInterface);


    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
};

// src: PC_PDB_2019 0x1418c6f50
void hkbAttachmentManager::setPhysicsInterface(hkbPhysicsInterface* physicsInterface)
{
    m_physicsInterface = physicsInterface;
}
}   // namespace f4m_1418c6f50
