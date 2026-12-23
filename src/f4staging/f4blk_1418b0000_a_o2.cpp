// src/f4staging/f4blk_1418b0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418ba0c0
namespace f4m_1418ba0c0 {
// src: PC_PDB_2019 0x1418ba0c0

// The reference-counted base, the smart pointer and the array are not part of the shared headers,
// so only the shapes this function touches are declared here.

class hkReferencedObject
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void OnZeroReferences();

    // Drops one reference; the last one lets the object destroy itself.
    void removeReference()
    {
        if (m_lockCount != 0)
        {
            long current;
            long updated;
            do
            {
                current = m_referenceCount;
                updated = (current & ~0xffffL) | ((current - 1) & 0xffffL);
            } while (_InterlockedCompareExchange(&m_referenceCount, updated, current) != current);

            if ((updated & 0xffff) == 0)
                OnZeroReferences();
        }
    }

    union
    {
        long m_referenceCount;  // 0x08
        struct
        {
            unsigned short m_count;      // 0x08
            unsigned short m_lockCount;  // 0x0a
        };
    };
};

class hkaAnimation : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
    hkRefPtr& operator=(T* p)
    {
        if (m_pObject)
            m_pObject->removeReference();
        m_pObject = p;
        return *this;
    }

    T* m_pObject;  // 0x00
};

template <typename T>
class hkArrayBase
{
public:
    void clear()
    {
        T* pElement = m_data;
        for (int i = m_size - 1; i >= 0; --i)
            pElement[i] = 0;
        m_size = 0;
    }

    T* m_data;               // 0x00
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c
};

template class hkArrayBase<hkRefPtr<hkaAnimation>>;
}   // namespace f4m_1418ba0c0

// @f4 0x1418ba170
namespace f4m_1418ba170 {
struct hkReferencedObject_1418ba170 {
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

struct hkRefPtr_1418ba170 {
    const hkReferencedObject_1418ba170* m_pntr;
    ~hkRefPtr_1418ba170() {
        const hkReferencedObject_1418ba170* p = m_pntr;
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

struct hkArrayBase_1418ba170 {
    hkRefPtr_1418ba170* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x1418ba170
void hkArrayBase_1418ba170::clear() {
    hkRefPtr_1418ba170* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_1418ba170();
    }
    m_size = 0;
}
}   // namespace f4m_1418ba170

// @f4 0x1418ba220
namespace f4m_1418ba220 {
struct hkReferencedObject_1418ba220 {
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

struct hkRefPtr_1418ba220 {
    const hkReferencedObject_1418ba220* m_pntr;
    ~hkRefPtr_1418ba220() {
        const hkReferencedObject_1418ba220* p = m_pntr;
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

struct hkArrayBase_1418ba220 {
    hkRefPtr_1418ba220* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x1418ba220
void hkArrayBase_1418ba220::clear() {
    hkRefPtr_1418ba220* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_1418ba220();
    }
    m_size = 0;
}
}   // namespace f4m_1418ba220

// @f4 0x1418ba2d0
namespace f4m_1418ba2d0 {
struct hkReferencedObject_1418ba2d0 {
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

struct hkRefPtr_1418ba2d0 {
    const hkReferencedObject_1418ba2d0* m_pntr;
    ~hkRefPtr_1418ba2d0() {
        const hkReferencedObject_1418ba2d0* p = m_pntr;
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

struct hkArrayBase_1418ba2d0 {
    hkRefPtr_1418ba2d0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x1418ba2d0
void hkArrayBase_1418ba2d0::clear() {
    hkRefPtr_1418ba2d0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_1418ba2d0();
    }
    m_size = 0;
}
}   // namespace f4m_1418ba2d0

// @f4 0x1418ba380
namespace f4m_1418ba380 {
struct hkReferencedObject_1418ba380 {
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

struct hkRefPtr_1418ba380 {
    const hkReferencedObject_1418ba380* m_pntr;
    ~hkRefPtr_1418ba380() {
        const hkReferencedObject_1418ba380* p = m_pntr;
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

struct hkArrayBase_1418ba380 {
    hkRefPtr_1418ba380* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x1418ba380
void hkArrayBase_1418ba380::clear() {
    hkRefPtr_1418ba380* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_1418ba380();
    }
    m_size = 0;
}
}   // namespace f4m_1418ba380

// @f4 0x1418ba430
namespace f4m_1418ba430 {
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

class hkaAnimation : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x1418ba430
template <>
void hkArray<hkRefPtr<hkaAnimation>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkaAnimation>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1418ba430

// @f4 0x1418ba500
namespace f4m_1418ba500 {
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

class hkaAnimationBinding : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x1418ba500
template <>
void hkArray<hkRefPtr<hkaAnimationBinding>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkaAnimationBinding>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1418ba500

// @f4 0x1418ba5d0
namespace f4m_1418ba5d0 {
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

class hkaBoneAttachment : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x1418ba5d0
template <>
void hkArray<hkRefPtr<hkaBoneAttachment>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkaBoneAttachment>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1418ba5d0

// @f4 0x1418ba6a0
namespace f4m_1418ba6a0 {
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

class hkaMeshBinding : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x1418ba6a0
template <>
void hkArray<hkRefPtr<hkaMeshBinding>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkaMeshBinding>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1418ba6a0

// @f4 0x1418ba770
namespace f4m_1418ba770 {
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

class hkaSkeleton : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x1418ba770
template <>
void hkArray<hkRefPtr<hkaSkeleton>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkaSkeleton>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1418ba770

// @f4 0x1418ba8a0
namespace f4m_1418ba8a0 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t FUN_1419888f0(uint64_t);

extern unsigned char DAT_142dcc230[];

void FUN_1418ba8a0(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142dcc230);
        FUN_1419888f0((arg1 + 16));
    }
}
}   // namespace f4m_1418ba8a0

// @f4 0x1418ba8d0
namespace f4m_1418ba8d0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1418ba8d0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418ba8d0

// @f4 0x1418ba8e0
namespace f4m_1418ba8e0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hkaSkeletonMapper
{
    void* m_vtable;
    __int64 m_pad;
    unsigned __int64 m_base[21];
};

extern "C" char DAT_142dcc230;
extern "C" void FUN_1419888f0(void*, hkFinishLoadedObjectFlag);

// src: PC_PDB_2019 0x1418ba8e0
void* getVtablehkaSkeletonMapper()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkaSkeletonMapper u;
    u.m_vtable = &DAT_142dcc230;
    FUN_1419888f0(u.m_base, flag);
    return u.m_vtable;
}
}   // namespace f4m_1418ba8e0

// @f4 0x1418ba960
namespace f4m_1418ba960 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141743270(void* apThis);

void FUN_1418ba960(void* apThis)
{
	if (apThis)
		FUN_141743270(apThis);
}
}   // namespace f4m_1418ba960

// @f4 0x1418ba980
namespace f4m_1418ba980 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1418ba980(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418ba980

// @f4 0x1418ba990
namespace f4m_1418ba990 {
void FUN_141743270(void* pObject, int flag);

void* FUN_1418ba990()
{
    char object[0x1b0];
    FUN_141743270(object, 0);
    return *(void**)object;
}
}   // namespace f4m_1418ba990

// @f4 0x1418ba9d0
namespace f4m_1418ba9d0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_14198dbc0(void* apThis);

void FUN_1418ba9d0(void* apThis)
{
	if (apThis)
		FUN_14198dbc0(apThis);
}
}   // namespace f4m_1418ba9d0

// @f4 0x1418ba9f0
namespace f4m_1418ba9f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1418ba9f0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418ba9f0

// @f4 0x1418baa00
namespace f4m_1418baa00 {
void FUN_14198dbc0(void* buffer, uint32_t flags);

void* FUN_1418baa00()
{
    uint8_t buffer[0xF0];
    FUN_14198dbc0(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_1418baa00

// @f4 0x1418baa30
namespace f4m_1418baa30 {
extern unsigned char DAT_145b07570[];

void* FUN_1418baa30()
{
    return DAT_145b07570;
}
}   // namespace f4m_1418baa30

// @f4 0x1418baa40
namespace f4m_1418baa40 {
void FUN_1418db250(void* object);

void FUN_1418baa40(void* object)
{
    if (object != 0)
        FUN_1418db250(object);
}
}   // namespace f4m_1418baa40

// @f4 0x1418baa60
namespace f4m_1418baa60 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_1418baa60(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418baa60

// @f4 0x1418baa70
namespace f4m_1418baa70 {
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(int f = 0) : m_finishing(f) {}
    int m_finishing;
};

class hknpRagdollData
{
public:
    hknpRagdollData(hkFinishLoadedObjectFlag f);
    virtual void v0();
    char pad[0x80];
};

// src: PC_PDB_2019 0x1418baa70
const void* getVtablehknpRagdollData()
{
    hknpRagdollData u(hkFinishLoadedObjectFlag(0));
    return *(const void**)&u;
}
}   // namespace f4m_1418baa70

// @f4 0x1418bab60
namespace f4m_1418bab60 {
struct TargetObject_1418bab60
{
    void** vtable;  
};

void FUN_1418bab60(void* arg, TargetObject_1418bab60* target)
{
    ((void (*)(TargetObject_1418bab60*, void*))target->vtable[0])(target, arg);
}
}   // namespace f4m_1418bab60

// @f4 0x1418bab80
namespace f4m_1418bab80 {
class hkbBehaviorGraph;
class hkbBindable;
struct hkbSyncVariableSetup {
  char m_data[0x50];
};

class hkbVariableBindingSet : public hkReferencedObject {
public:
  struct Binding {
    char m_data[0x28];
  };
  __forceinline hkBool32 hasOutputBinding() { return m_hasOutputBinding; }
  __forceinline void initMemberOffsets(hkbBindable *bindable) {
    if (!m_initializedOffsets) {
      const int count = m_bindings.getSize();
      for (int i = 0; i < count; i++) {
        initMemberOffsetsInternal(m_bindings[i], bindable);
      }
      m_initializedOffsets = true;
    }
  }
  void copyVariablesToMembers(hkbSyncVariableSetup &syncVariableSetup,
                              bool reverse, hkbBindable *bindable,
                              hkbBehaviorGraph *rootBehavior);

private:
  void initMemberOffsetsInternal(Binding &binding, hkbBindable *bindable);
public:
  hkArray<Binding> m_bindings;
  hkInt32 m_indexOfBindingToEnable;
  hkBool m_hasOutputBinding;
  hkBool m_initializedOffsets;
};

class hkbBindable : public hkReferencedObject {
public:
  virtual void collectBindables(void *collector);
  virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup &setup,
                                          hkbBehaviorGraph &graph,
                                          bool reverse);
  virtual void copyVariableToEnable(hkbSyncVariableSetup &setup,
                                    hkbBehaviorGraph &graph);
private:
  void cacheBindables();
public:
  static __forceinline hkBool32
  copyVariablesToMembersInternal(hkbBindable *bindable,
                                 hkbSyncVariableSetup &syncVariableSetup,
                                 hkbVariableBindingSet &variableBindingSet,
                                 hkbBehaviorGraph &rootBehavior, bool reverse) {
    variableBindingSet.initMemberOffsets(bindable);
    hkBool32 hasOutputBindings = variableBindingSet.hasOutputBinding();
    if (!reverse || hasOutputBindings) {
      variableBindingSet.copyVariablesToMembers(syncVariableSetup, reverse,
                                                bindable, &rootBehavior);
    }
    return hasOutputBindings;
  }

  hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
  hkArray<hkbBindable *> m_cachedBindables;
  hkBool m_areBindablesCached;
  hkBool m_hasEnableChanged;
};


// src: PC_PDB_2019 0x1418bab80
hkBool32 hkbBindable::copyVariablesToMembers(hkbSyncVariableSetup &syncVariableSetup,
                                             hkbBehaviorGraph &rootBehavior,
                                             bool reverse) {
  if (!m_areBindablesCached) {
    cacheBindables();
  }
  hkBool32 hasOutputBindings = false;
  if (m_variableBindingSet) {
    hasOutputBindings = copyVariablesToMembersInternal(
        this, syncVariableSetup, *m_variableBindingSet, rootBehavior, reverse);
  }
  const int count = m_cachedBindables.getSize();
  for (int i = 0; i < count; i++) {
    hkbBindable *bindable = m_cachedBindables[i];
    hasOutputBindings |= copyVariablesToMembersInternal(
        bindable, syncVariableSetup, *bindable->m_variableBindingSet, rootBehavior, reverse);
  }
  return hasOutputBindings;
}
}   // namespace f4m_1418bab80

// @f4 0x1418bad00
namespace f4m_1418bad00 {
class hkbBindable;
class hkbBehaviorGraph;
struct hkbSyncVariableSetup;

// src: PC_PDB_2019 (hkbVariableBindingSet, the members used here)
class hkbVariableBindingSet : public hkReferencedObject
{
public:
    struct Binding
    {
        char m_data[0x28];
    };

    int getEnableIndex() const { return m_indexOfBindingToEnable; }

    __forceinline void initMemberOffsets(hkbBindable* bindable)
    {
        if (!m_initializedOffsets)
        {
            const int numBindings = m_bindings.getSize();
            for (int i = 0; i < numBindings; i++)
            {
                initMemberOffsetsInternal(m_bindings[i], bindable);
            }
            m_initializedOffsets = true;
        }
    }

    void copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBindable* bindable, hkbBehaviorGraph* rootBehavior);

private:
    void initMemberOffsetsInternal(Binding& binding, hkbBindable* bindable);

public:
    hkArray<Binding> m_bindings;        // 10
    int m_indexOfBindingToEnable;       // 20
    hkBool m_hasOutputBinding;          // 24
    hkBool m_initializedOffsets;        // 25
};

// src: PC_PDB_2019 (hkbBindable)
class hkbBindable : public hkReferencedObject
{
public:
    virtual void copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBehaviorGraph& rootBehavior);

private:
    void cacheBindables();

public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;   // 10
    hkArray<hkbBindable*> m_cachedBindables;                // 18
    hkBool m_areBindablesCached;                            // 28
    hkBool m_hasEnableChanged;                              // 29
};

// src: PC_PDB_2019 0x1418bad00
void hkbBindable::copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBehaviorGraph& rootBehavior)
{
    if (!m_areBindablesCached)
    {
        cacheBindables();
    }

    hkbVariableBindingSet* bindingSet = m_variableBindingSet;
    if (bindingSet != 0 && bindingSet->getEnableIndex() != -1)
    {
        bindingSet->initMemberOffsets(this);
        bindingSet->copyVariableToEnable(syncVariableSetup, this, &rootBehavior);
    }

    const int numCachedBindables = m_cachedBindables.getSize();
    for (int i = 0; i < numCachedBindables; i++)
    {
        hkbBindable* bindable = m_cachedBindables[i];
        hkbVariableBindingSet* bs = bindable->m_variableBindingSet;
        if (bs->getEnableIndex() != -1)
        {
            bs->initMemberOffsets(bindable);
            bs->copyVariableToEnable(syncVariableSetup, bindable, &rootBehavior);
        }
    }
}
}   // namespace f4m_1418bad00

// @f4 0x1418bae30
namespace f4m_1418bae30 {
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class __declspec(novtable) hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld + 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
        }
    }
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable long m_refCountWord;
        struct { uint16_t m_referenceCount; uint16_t m_memSizeAndFlags; };
    };
};
template <class T>
class hkRefPtr {
public:
    __forceinline hkRefPtr& operator=(T* e) {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    T* m_pntr;
};
class hkbVariableBindingSet : public hkReferencedObject {};
class hkbBindable {
public:
    void setVariableBindings(hkbVariableBindingSet* bindings);
    uint64_t unk00;
    uint64_t unk08;
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;   // 10
};

// src: PC_PDB_2019 0x1418bae30
void hkbBindable::setVariableBindings(hkbVariableBindingSet* bindings) {
    m_variableBindingSet = bindings;
}
}   // namespace f4m_1418bae30

// @f4 0x1418baec0
namespace f4m_1418baec0 {
class hkbBindable;
class hkbVariableBindingSet;

class hkbBindableCollector
{
public:
    virtual void collectBindable(hkbBindable* bindable) = 0;
};

class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);

private:
    class CacheBindablesCollector : public hkbBindableCollector
    {
    public:
        virtual void collectBindable(hkbBindable* bindable);
        hkbBindable* m_bindable;
    };

    void cacheBindables();

    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

// src: PC_PDB_2019 0x1418baec0
void hkbBindable::cacheBindables()
{
    CacheBindablesCollector collector;
    collector.m_bindable = this;
    collectBindables(collector);
    m_cachedBindables.optimizeCapacity(0, true);
    m_areBindablesCached = true;
}
}   // namespace f4m_1418baec0

// @f4 0x1418baf20
namespace f4m_1418baf20 {
extern uint8_t DAT_14382a4d0[];
extern void FUN_1414d7200(uint64_t, uint64_t, uint64_t);

void FUN_1418baf20(int64_t argument1,int64_t argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 8);
  if ((argument2 != value1) && (*(int64_t *)(argument2 + 0x10) != 0)) {
    if (*(uint32_t *)(value1 + 0x20) == (*(uint32_t *)(value1 + 0x24) & 0x3fffffff)) {
      FUN_1414d7200((uint64_t)(DAT_14382a4d0), (uint64_t)(value1 + 0x18), (uint64_t)(8));
    }
    *(int64_t *)(*(int64_t *)(value1 + 0x18) + (int64_t)*(int *)(value1 + 0x20) * 8) = argument2;
    *(int *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1;
  }
  return;
}
}   // namespace f4m_1418baf20

// @f4 0x1418baff0
namespace f4m_1418baff0 {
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

void FUN_1418baff0(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1418baff0
