// src/f4staging/f4blk_141a90000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <windows.h>

// @f4 0x141a98010
namespace f4m_141a98010 {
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

class hkxMaterial : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141a98010
template <>
hkArray<hkRefPtr<hkxMaterial>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace f4m_141a98010

// @f4 0x141a98110
namespace f4m_141a98110 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141a98110 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141a98110();
};

hkRefPtr_141a98110::~hkRefPtr_141a98110() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141a98110

// @f4 0x141a981b0
namespace f4m_141a981b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_141a981b0(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141a981b0

// @f4 0x141a981f0
namespace f4m_141a981f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141a981f0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a981f0

// @f4 0x141a98240
namespace f4m_141a98240 {
// src: PC_PDB_2019 0x141a98240

struct hkRefObj_141a98240 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr_141a98240 {
    hkRefObj_141a98240* m_pntr;
};

hkRefPtr_141a98240* target_141a98240(hkRefPtr_141a98240* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace f4m_141a98240

// @f4 0x141a982b0
namespace f4m_141a982b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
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

struct TextureStage_141a982b0
{
    ~TextureStage_141a982b0()
    {
        if (m_texture)
            m_texture->removeReference();
        m_texture = 0;
    }

    void operator delete(void* p, size_t nbytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes);
    }

    // src: PC_PDB_2019 0x141a982b0
    void* FUN_141a982b0(uint32_t flags);

    hkReferencedObject* m_texture;  // 0x00
    int m_usageHint;                // 0x08
    int m_tcoordChannel;            // 0x0c
};

void* TextureStage_141a982b0::FUN_141a982b0(uint32_t flags)
{
    this->~TextureStage_141a982b0();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_141a982b0

// @f4 0x141a98340
namespace f4m_141a98340 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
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
    hkMemoryAllocator* m_heap;   // 58
};
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t pad0c;
};
class hkxMaterial : public hkReferencedObject {
public:
    virtual ~hkxMaterial();
    uint8_t m_state[0xd0];
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSizeAndFlags == 0xffff ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
    }
    void* FUN_141a98340(unsigned int flags);   // scalar deleting destructor (unnamed)
};

// unnamed vector deleting destructor of hkxMaterial (sizeof == 0xe0)
void* hkxMaterial::FUN_141a98340(unsigned int flags) {
    this->hkxMaterial::~hkxMaterial();
    if (flags & 1)
        hkxMaterial::operator delete(this, sizeof(hkxMaterial));
    return this;
}
}   // namespace f4m_141a98340

// @f4 0x141a983a0
namespace f4m_141a983a0 {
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

void FUN_141a983a0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141a983a0

// @f4 0x141a98400
namespace f4m_141a98400 {
// src: PC_PDB_2019 0x141a98400
// hkArrayBase<hkxMaterial::TextureStage>::_clearAndDeallocate
// Destroys the elements of the array, releases its storage through the allocator
// and leaves the array empty with the "do not deallocate" flag set.

typedef unsigned int hkUint32;

// Every Havok reference counted object stores its memory size and its reference count
// in one 32-bit word: the size in the high half, the count in the low half.
class hkReferencedObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xFFFF0001) {}
    virtual ~hkReferencedObject() {}

    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;

    void removeReference() const;

protected:
    virtual void deleteThisReferencedObject() const;

private:
    mutable hkUint32 m_memSizeAndRefCount;
};

__forceinline void hkReferencedObject::removeReference() const
{
    if (((m_memSizeAndRefCount >> 16) & 0xFFFF) == 0)
    {
        return;
    }

    hkUint32 oldValue;
    hkUint32 newValue;
    do
    {
        oldValue = m_memSizeAndRefCount;
        newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
    } while ((hkUint32)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)newValue, (long)oldValue) != oldValue);

    if ((newValue & 0xFFFF) == 0)
    {
        deleteThisReferencedObject();
    }
}

// Owning pointer to a reference counted object.
template <typename T>
class hkRefPtr
{
public:
    __forceinline hkRefPtr() : m_ptr(0) {}

    __forceinline ~hkRefPtr()
    {
        removeReference();
        m_ptr = 0;
    }

private:
    __forceinline void removeReference() const
    {
        if (m_ptr)
        {
            m_ptr->removeReference();
        }
    }

    T* m_ptr;
};

namespace hkxMaterial
{
    // One texture stage of a material: a reference to its texture plus usage tags.
    struct TextureStage
    {
        hkRefPtr<hkReferencedObject> m_texture;
        hkUint32 m_usage;
        hkUint32 m_padding;
    };
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}

    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    template <typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        FLAG_MASK = 0xC0000000,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    __forceinline int getCapacity() const
    {
        return m_capacityAndFlags & CAPACITY_MASK;
    }

protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    clear();

    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        int numBytes = getCapacity() * (int)sizeof(T);
        allocator.bufFree(m_data, numBytes);
    }

    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<hkxMaterial::TextureStage>::_clearAndDeallocate(hkMemoryAllocator& allocator);
}   // namespace f4m_141a98400

// @f4 0x141a984d0
namespace f4m_141a984d0 {
struct hkReferencedObject_141a984d0 {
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

struct hkRefPtr_141a984d0 {
    const hkReferencedObject_141a984d0* m_pntr;
    ~hkRefPtr_141a984d0() {
        const hkReferencedObject_141a984d0* p = m_pntr;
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

struct hkMemoryAllocator_141a984d0 {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase_141a984d0 {
    hkRefPtr_141a984d0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141a984d0& alloc);
};

// src: PC_PDB_2019 0x141a984d0
void hkArrayBase_141a984d0::_clearAndDeallocate(hkMemoryAllocator_141a984d0& alloc) {
    hkRefPtr_141a984d0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141a984d0();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr_141a984d0));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141a984d0

// @f4 0x141a985b0
namespace f4m_141a985b0 {
// src: PC_PDB_2019 0x141a985b0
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

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

namespace hkxMaterial
{
	struct TextureStage
	{
		hkReferencedObject* m_ptr;
		char m_pad[8];

		~TextureStage()
		{
			if (m_ptr != 0)
				m_ptr->removeReference();
			m_ptr = 0;
		}
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x141a985b0
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkxMaterial::TextureStage>;
}   // namespace f4m_141a985b0

// @f4 0x141a98660
namespace f4m_141a98660 {
struct hkReferencedObject_141a98660 {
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

struct hkRefPtr_141a98660 {
    const hkReferencedObject_141a98660* m_pntr;
    ~hkRefPtr_141a98660() {
        const hkReferencedObject_141a98660* p = m_pntr;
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

struct hkArrayBase_141a98660 {
    hkRefPtr_141a98660* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141a98660
void hkArrayBase_141a98660::clear() {
    hkRefPtr_141a98660* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141a98660();
    }
    m_size = 0;
}
}   // namespace f4m_141a98660

// @f4 0x141a98710
namespace f4m_141a98710 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a98710)

struct hkMemoryAllocator_141a98710 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a98710 {
    uint64_t f;
};

template <typename T>
struct hkArray_141a98710 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a98710*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a98710<Elem_141a98710>;
}   // namespace f4m_141a98710

// @f4 0x141a98770
namespace f4m_141a98770 {
// src: PC_PDB_2019 0x141a98770
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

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

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct Elem_141a98770
{
	hkReferencedObject* m_ref;
	char m_tail[8];

	~Elem_141a98770()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141a98770
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem_141a98770, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141a98770

// @f4 0x141a98840
namespace f4m_141a98840 {
struct hkMemoryAllocator;

struct hkMemoryAllocatorVtbl
{
    void* slots[4];
    void (*bufFree)(hkMemoryAllocator* self, void* p, int numBytes);   // 0x20
};

struct hkMemoryAllocator
{
    hkMemoryAllocatorVtbl* vtbl;
    void bufFree(void* p, int numBytes) { vtbl->bufFree(this, p, numBytes); }
};

extern hkMemoryAllocator DAT_14382a4d0;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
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

class hkxMaterial : public hkReferencedObject
{
};

struct hkRefPtr_hkxMaterial
{
    ~hkRefPtr_hkxMaterial()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    hkxMaterial* m_pntr;
};

struct hkArray_hkRefPtr_hkxMaterial
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void FUN_141a98840();

    hkRefPtr_hkxMaterial* m_data;   // 0x00
    int m_size;                     // 0x08
    int m_capacityAndFlags;         // 0x0C
};

void hkArray_hkRefPtr_hkxMaterial::FUN_141a98840()
{
    hkRefPtr_hkxMaterial* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hkRefPtr_hkxMaterial();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        DAT_14382a4d0.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr_hkxMaterial));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141a98840

// @f4 0x141a98960
namespace f4m_141a98960 {
// Empty stub: returns immediately without touching any state.
void FUN_141a98960() {
}
}   // namespace f4m_141a98960

// @f4 0x141a989a0
namespace f4m_141a989a0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141a989a0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a989a0

// @f4 0x141a989b0
namespace f4m_141a989b0 {
extern "C" void FUN_141ab4b70(void* self, int flag);
extern "C" char DAT_142e04a28;

struct hkObj
{
    void* m_vtable;
    char m_pad[0x18];
    char m_rest[0xa0];
};

// src: PC_PDB_2019 0x141a989b0
void* FUN_141a989b0()
{
    hkObj obj;
    obj.m_vtable = &DAT_142e04a28;
    FUN_141ab4b70((char*)&obj + 0x18, 0);
    return obj.m_vtable;
}
}   // namespace f4m_141a989b0

// @f4 0x141a989e0
namespace f4m_141a989e0 {
class hkStringPtr { public: ~hkStringPtr(); const char* m_stringAndFlag; };
class hkxVertexDescription {
public:
    struct ElementDecl {
        uint32_t m_byteOffset;     // 00
        uint16_t m_type;           // 04
        uint16_t m_usage;          // 06
        uint32_t m_byteStride;     // 08
        uint8_t m_numElements;     // 0c
        uint8_t unk0d;
        uint16_t unk0e;
        hkStringPtr m_channelID;   // 10
    };
};
namespace hkTrait { template <bool B> struct TraitBool {}; }
struct hkArrayUtil {
    template <typename T>
    static void destruct(T* t, int n, hkTrait::TraitBool<false>);
};

// src: PC_PDB_2019 0x141a989e0
template <>
void hkArrayUtil::destruct<hkxVertexDescription::ElementDecl>(hkxVertexDescription::ElementDecl* t, int n, hkTrait::TraitBool<false>) {
    for (int i = n - 1; i >= 0; i--)
        t[i].~ElementDecl();
}
}   // namespace f4m_141a989e0

// @f4 0x141a98a50
namespace f4m_141a98a50 {
// addr: 0x141a98a50
// src: RTTI (hkxVertexAnimation constructor)

class hkFinishLoadedObjectFlag_141a98a50 { public: int m_finishing; };

extern const void* const DAT_142e04a28[];

extern "C" void FUN_141ab4b70(void* self, hkFinishLoadedObjectFlag_141a98a50 flag);

struct hkxVertexAnimation_141a98a50
{
    const void* m_vtable;
    uint8_t m_pad[0x10];
    uint8_t m_vertData[0x88];
};

void* FUN_141a98a50(hkxVertexAnimation_141a98a50* self, hkFinishLoadedObjectFlag_141a98a50 flag)
{
    self->m_vtable = DAT_142e04a28;
    FUN_141ab4b70(&self->m_vertData, flag);
    return self;
}
}   // namespace f4m_141a98a50

// @f4 0x141a98a80
namespace f4m_141a98a80 {
// src: PC_PDB_2019 0x141a98a80
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct Elem_141a98a80
{
	char m_head[16];
	hkStringPtr m_member;

	~Elem_141a98a80() {}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141a98a80
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Elem_141a98a80, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141a98a80

// @f4 0x141a98b10
namespace f4m_141a98b10 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_141a98b10(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141a98b10

// @f4 0x141a98ba0
namespace f4m_141a98ba0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    unsigned char m28; // +0x28
    uint8_t pad29[0x67];
    unsigned char m90; // +0x90
    uint8_t pad91[0xf];
    void* ma0; // +0xa0
    int ma8; // +0xa8
    int mac; // +0xac
    void* mb0; // +0xb0
    int mb8; // +0xb8
    int mbc; // +0xbc
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_14382a4d0[];
void FUN_141a979d0(void*);
void FUN_141a98ca0(void*);

void* FUN_141a98ba0(Object* apArg1)
{
    int value = apArg1->mbc;
    apArg1->mb8 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->mb0, (value & 0x3fffffff) * 4);
    }
    apArg1->mb0 = 0;
    apArg1->mbc = 0x80000000;
    int value2 = (&apArg1->mac)[0];
    apArg1->ma8 = 0;
    if (value2 >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->ma0, (value2 & 0x3fffffff) * 4);
    }
    apArg1->ma0 = 0;
    apArg1->mac = 0x80000000;
    FUN_141a98ca0(&apArg1->m90);
    FUN_141a979d0(&apArg1->m28);
    apArg1->m18 = DAT_142c4a7c0;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141a98ba0

// @f4 0x141a98c70
namespace f4m_141a98c70 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x67];
    unsigned char m78; // +0x78
};

extern unsigned char DAT_142c4a7c0[];
void FUN_141a979d0(void*);
void FUN_141a98ca0(void*);

void* FUN_141a98c70(Object* apArg1)
{
    FUN_141a98ca0(&apArg1->m78);
    FUN_141a979d0(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141a98c70

// @f4 0x141a98ca0
namespace f4m_141a98ca0 {
// src: PC_PDB_2019 0x141a98ca0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct Elem_141a98ca0
{
	char m_head[16];
	hkStringPtr m_member;

	~Elem_141a98ca0() {}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141a98ca0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Elem_141a98ca0, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141a98ca0

// @f4 0x141a98d40
namespace f4m_141a98d40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void FUN_141a98d40(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141a98d40

// @f4 0x141a98d80
namespace f4m_141a98d80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141a98d80(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a98d80

// @f4 0x141a98dd0
namespace f4m_141a98dd0 {
extern uint32_t DAT_145b02960;

struct ThreadData_141a98dd0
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
    void* unk50;
    void* allocator;           
};

struct AllocatorVtable_141a98dd0
{
    void* unk00;
    void* unk08;
    void (*allocate)(void* object, void* data, uint32_t size);
};

void FUN_1414b01c0(void* object);

void* FUN_141a98dd0(void* object, int flags)
{
    FUN_1414b01c0((uint8_t*)object + 0x10);

    if ((flags & 1) != 0 && object != 0)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        void* allocator = ((ThreadData_141a98dd0*)tls)->allocator;
        AllocatorVtable_141a98dd0* vtable = *(AllocatorVtable_141a98dd0**)allocator;
        vtable->allocate(allocator, object, 0x18);
    }

    return object;
}
}   // namespace f4m_141a98dd0

// @f4 0x141a98e20
namespace f4m_141a98e20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141a98ba0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141a98e20(hkObj* self, uint32_t flags) {
    FUN_141a98ba0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a98e20

// @f4 0x141a98e80
namespace f4m_141a98e80 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

class hkStringPtr
{
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

struct hkxVertexDescription
{
    struct ElementDecl
    {
        uint32_t m_byteOffset;
        uint32_t m_type;
        uint32_t m_usage;
        uint32_t m_byteStride;
        hkStringPtr m_channelID;
    };
};

template <class T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

// src: PC_PDB_2019 0x141a98e80
template <>
void hkArrayBase<hkxVertexDescription::ElementDecl>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    hkxVertexDescription::ElementDecl* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].m_channelID.~hkStringPtr();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkxVertexDescription::ElementDecl));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141a98e80

// @f4 0x141a98f10
namespace f4m_141a98f10 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141a98f10)

struct hkMemoryAllocator_141a98f10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141a98f10 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_141a98f10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141a98f10& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141a98f10<Elem_141a98f10>;
}   // namespace f4m_141a98f10

// @f4 0x141a98f70
namespace f4m_141a98f70 {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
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
    // src: PC_PDB_2019 0x141a98f70
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkxVertexDescription { struct ElementDecl
{
    uint64_t unk00;
    uint64_t unk08;
    hkStringPtr m_string10;
};
} 

template void hkArrayBase<hkxVertexDescription::ElementDecl>::clear();
}   // namespace f4m_141a98f70

// @f4 0x141a98fe0
namespace f4m_141a98fe0 {
// src: PC_PDB_2019 0x141a98fe0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct Elem_141a98fe0
{
	char m_head[16];
	hkStringPtr m_member;

	~Elem_141a98fe0() {}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141a98fe0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Elem_141a98fe0, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141a98fe0
