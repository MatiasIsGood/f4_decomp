// src/f4staging/f4blk_141570000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <utility>

// @f4 0x141572060
namespace f4m_141572060 {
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

    // Destroys the elements.
    // src: PC_PDB_2019 0x141572060
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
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

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdDynamicTree
{
    struct DynamicStorage16
    {
        typedef unsigned short Index;
    };

    struct DynamicStorage32
    {
        typedef unsigned int Index;
    };

    struct DynamicStoragePtr
    {
        typedef unsigned __int64 Index;
    };

    template<typename DynamicStoragePtrAGE>
    struct Tree : public DynamicStoragePtrAGE
    {
        typedef typename DynamicStoragePtrAGE::Index Index;

        // A bin of the surface-area-heuristic build.
        struct SAHBin
        {
            hkArray<Index, hkContainerHeapAllocator> m_indices;
            hkAabb                                   m_aabb;
            uint64_t                                 unk30;
            uint64_t                                 unk38;
        };
    };
}

template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin>::clear();
}   // namespace f4m_141572060

// @f4 0x141572100
namespace f4m_141572100 {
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

    // Destroys the elements.
    // src: PC_PDB_2019 0x141572100
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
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

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdDynamicTree
{
    struct DynamicStorage16
    {
        typedef unsigned short Index;
    };

    struct DynamicStorage32
    {
        typedef unsigned int Index;
    };

    struct DynamicStoragePtr
    {
        typedef unsigned __int64 Index;
    };

    template<typename DynamicStoragePtrAGE>
    struct Tree : public DynamicStoragePtrAGE
    {
        typedef typename DynamicStoragePtrAGE::Index Index;

        // A pending node of the surface-area-heuristic build.
        struct SAHTask
        {
            hkArray<Index, hkContainerHeapAllocator> m_indices;
            Index                                    unk10;
            Index                                    unk18;
        };
    };
}

template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask>::clear();
}   // namespace f4m_141572100

// @f4 0x1415721c0
namespace f4m_1415721c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415721c0)

struct hkMemoryAllocator_1415721c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415721c0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1415721c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415721c0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415721c0<Elem_1415721c0>;
}   // namespace f4m_1415721c0

// @f4 0x141572220
namespace f4m_141572220 {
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
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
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
    void clearAndDeallocate();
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
namespace hkcdStaticTree { struct Codec3Axis6 { uint8_t m_xyz[3]; uint8_t m_data; uint16_t m_pad; }; }

// src: PC_PDB_2019 0x141572220
template <>
void hkArray<hkcdStaticTree::Codec3Axis6, hkContainerHeapAllocator>::clearAndDeallocate() {
    this->clear();
    releaseMemory();
}
}   // namespace f4m_141572220

// @f4 0x141572280
namespace f4m_141572280 {
// src: PC_PDB_2019 0x140060630 (twin 0x141572280)

struct hkMemoryAllocator_141572280 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141572280 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141572280 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141572280*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141572280<Elem_141572280>;
}   // namespace f4m_141572280

// @f4 0x1415722e0
namespace f4m_1415722e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415722e0)

struct hkMemoryAllocator_1415722e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415722e0 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_1415722e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415722e0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415722e0<Elem_1415722e0>;
}   // namespace f4m_1415722e0

// @f4 0x141572340
namespace f4m_141572340 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141572340 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_141572340 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

// One 64-byte entry holding such a list.
struct Entry_141572340 {
    ItemList_141572340 items;       // 0x00
    uint8_t unk10[0x30];
};

struct EntryArray_141572340 {
    Entry_141572340* data;  // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

extern uint8_t DAT_14382a4d0[];

static inline MemoryAllocator_141572340* Allocator_141572340()
{
    return reinterpret_cast<MemoryAllocator_141572340*>(DAT_14382a4d0);
}

void FUN_141572340(EntryArray_141572340* array)
{
    Entry_141572340* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        Entry_141572340& entry = items[index];
        uint32_t capacity = entry.items.capacity;
        entry.items.size = 0;
        if ((int)capacity >= 0)
            Allocator_141572340()->Free(entry.items.data, (capacity & 0x3fffffff) * 8);
        entry.items.data = 0;
        entry.items.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141572340()->Free(array->data, (capacity & 0x3fffffff) * 64);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141572340

// @f4 0x141572400
namespace f4m_141572400 {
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
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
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
    void clearAndDeallocate();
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
namespace hkcdDynamicTree {
struct DynamicStoragePtr {};
template <class S> struct Tree {
    struct SAHTask { hkArray<uint64_t, hkContainerHeapAllocator> m_nodes; uint64_t m_a, m_b; };
};
}
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask DSAHTask;

// src: PC_PDB_2019 0x141572400
template <>
void hkArray<DSAHTask, hkContainerHeapAllocator>::clearAndDeallocate() {
    destruct(this->m_data, this->m_size);
    this->m_size = 0;
    releaseMemory();
}
}   // namespace f4m_141572400

// @f4 0x1415724c0
namespace f4m_1415724c0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415724c0)

struct hkMemoryAllocator_1415724c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415724c0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_1415724c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1415724c0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415724c0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415724c0<Elem_1415724c0>;
}   // namespace f4m_1415724c0

// @f4 0x141572520
namespace f4m_141572520 {
// src: PC_PDB_2019 0x140060630 (twin 0x141572520)

struct hkMemoryAllocator_141572520 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141572520 {
    uint64_t f;
};

template <typename T>
struct hkArray_141572520 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141572520*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141572520<Elem_141572520>;
}   // namespace f4m_141572520

// @f4 0x141572580
namespace f4m_141572580 {
// src: PC_PDB_2019 0x141572580

// The Havok heap allocator interface; only the block release entry (slot 4) is
// used by the shared types in this unit.
class hkMemoryAllocator
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void blockFree(void* p, int numBytes);
};

// The heap singleton the tree's arrays were allocated from.
class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator DAT_14382a4d0;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* arrayData, int elementSize);
};

// A growable array; the top two bits of the capacity word are flags.
template <typename T, typename Allocator>
class hkArray
{
public:
    void pushBack(const T& e)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
        {
            hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(T));
        }

        m_data[m_size++] = e;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

class hkAabb
{
public:
    float m_min[4];             // 0x00
    float m_max[4];             // 0x10
};

namespace hkcdStaticTree
{

// Six bytes per tree node: the top bit of byte 3 marks an internal node, the
// bits below it hold the high part of the node's data.
class DynamicStorage6
{
public:
    class Node
    {
    public:
        unsigned char m_child[3];       // 0x00
        unsigned char m_flags;          // 0x03
        unsigned short m_data;          // 0x04

        bool isLeaf() const
        {
            return (signed char)m_flags >= 0;
        }

        int getData() const
        {
            return ((m_flags & 0x7f) << 16) | m_data;
        }
    };

    const Node* m_nodes;        // 0x00
    int m_numNodes;             // 0x08
    int m_pad0c;                // 0x0c
};

namespace hkMath
{
    template <typename T>
    T max2(T a, T b)
    {
        return a > b ? a : b;
    }
}

// A static AABB tree; the leaves under an internal node are the consecutive
// indices that start at it, so a range walk collects them without recursion.
template <typename Storage>
class Tree : public Storage
{
public:
    void collectLeaves(int node, hkArray<int, hkContainerHeapAllocator>& indices) const;

    hkAabb m_domain;            // 0x10
};

template <typename Storage>
void Tree<Storage>::collectLeaves(int node, hkArray<int, hkContainerHeapAllocator>& indices) const
{
    int endNode = node;

    while (node <= endNode)
    {
        const typename Storage::Node& n = m_nodes[node];

        if (!n.isLeaf())
        {
            endNode = hkMath::max2(endNode, node + 2 * n.getData());
        }
        else
        {
            indices.pushBack(node);
        }

        ++node;
    }
}

template class Tree<DynamicStorage6>;

}
}   // namespace f4m_141572580

// @f4 0x141572630
namespace f4m_141572630 {
class hknpCompoundShapeInternalsKeyMask
{
public:
    virtual bool commitChanges();
};

// src: PC_PDB_2019 0x141572630
bool hknpCompoundShapeInternalsKeyMask::commitChanges()
{
    return false;
}
}   // namespace f4m_141572630

// @f4 0x141572640
namespace f4m_141572640 {
struct hknpStaticCompoundShapeTree;
namespace hkcdStaticTree
{
template <int Mode> struct Filtering
{
    template <typename Tree> static bool computeFilter(const Tree& tree, unsigned int* words);
};
}
struct hknpShapeKeyMask
{
    virtual ~hknpShapeKeyMask();
    virtual void setShapeKeyEnabled(unsigned int key, bool enabled);
    virtual bool isShapeKeyEnabled(unsigned int key) const;
    virtual bool commitChanges();
};
struct hknpStaticCompoundShape;
struct hknpStaticCompoundShapeKeyMask : public hknpShapeKeyMask
{
    const hknpStaticCompoundShape* m_shape;
    hkArrayBase<hknpShapeKeyMask*> m_childMasks;
    unsigned int* m_filterWords;
    virtual bool commitChanges();
};

// src: PC_PDB_2019 0x141572640
bool hknpStaticCompoundShapeKeyMask::commitChanges()
{
    for (int i = 0; i < m_childMasks.getSize(); ++i)
    {
        hknpShapeKeyMask* child = m_childMasks[i];
        if (child)
        {
            unsigned int* words = m_filterWords;
            const char* instances = *reinterpret_cast<const char* const*>(reinterpret_cast<const char*>(m_shape) + 96);
            int leafIndex = *reinterpret_cast<const int*>(instances + static_cast<short>(i) * 128 + 60) & 0xc0ffffff;
            int enabled = child->commitChanges() != 0;
            const int wordIndex = leafIndex / 32;
            const int bitIndex = leafIndex % 32;
            words[wordIndex] = (words[wordIndex] & ~(1 << bitIndex)) | (enabled << bitIndex);
        }
    }
    const char* tree = *reinterpret_cast<const char* const*>(reinterpret_cast<const char*>(m_shape) + 192);
    return hkcdStaticTree::Filtering<1>::computeFilter(*reinterpret_cast<const hknpStaticCompoundShapeTree*>(tree + 16), m_filterWords);
}
}   // namespace f4m_141572640

// @f4 0x141572720
namespace f4m_141572720 {
// Node stored in the dynamic tree; 64 bytes per slot.
struct CodecRawUlong  // src: PDB 1.10.155
{
	unsigned __int64 m_aabbMin;
	unsigned __int64 m_aabbMax;
	unsigned __int64 m_child[2];
	unsigned __int64 m_pad[4];
};

struct hkArrayRawUlong  // src: PDB 1.10.155
{
	CodecRawUlong* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>
struct DynamicTree  // src: PDB 1.10.155
{
	hkArrayRawUlong m_nodes;
	unsigned __int64 m_firstFree;
	unsigned int m_numLeaves;
	unsigned int m_path;
	unsigned __int64 m_root;

	void FUN_141572720();
};

extern "C" unsigned __int64 DAT_14382a4d0;

extern void FUN_14154bad0(DynamicTree* aSource, DynamicTree* aDest);
extern void FUN_141577f50(hkArrayRawUlong* aFirst, hkArrayRawUlong* aSecond);

// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::compactIndices  // src: PDB 1.10.155
void DynamicTree::FUN_141572720()
{
	if (m_root != 0)
	{
		DynamicTree copy;
		copy.m_nodes.m_size = 0;
		copy.m_nodes.m_data = nullptr;
		copy.m_firstFree = 0;
		copy.m_root = 0;
		copy.m_numLeaves = 0;
		copy.m_path = 0;
		copy.m_nodes.m_capacityAndFlags = 0x80000000;

		FUN_14154bad0(this, &copy);
		FUN_141577f50(&copy.m_nodes, &m_nodes);

		int capacityAndFlags = copy.m_nodes.m_capacityAndFlags;
		std::swap(copy.m_firstFree, m_firstFree);
		copy.m_nodes.m_size = 0;
		m_root = 1;
		if (capacityAndFlags >= 0)
		{
			typedef void (*BufFree)(void* aAllocator, void* aBlock, unsigned int aSize);
			((BufFree)((unsigned __int64*)DAT_14382a4d0)[4])(
				&DAT_14382a4d0, copy.m_nodes.m_data, (unsigned int)((capacityAndFlags & 0x3fffffff) * 64));
		}
	}
}
}   // namespace f4m_141572720

// @f4 0x141572800
namespace f4m_141572800 {
// Reference: FNV hkserverprocesshandler.cpp copyFromArray; target has 8-byte elements and returns this.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void* AllocBytes(int*);virtual void Free(void*,int);};
struct Array {unsigned __int64* data;int count,capacity;Array& FUN_141572800(Allocator&,const Array&);};
Array& Array::FUN_141572800(Allocator& allocator,const Array& other){if((capacity&0x3fffffff)<other.count){if(capacity>=0)allocator.Free(data,(capacity&0x3fffffff)*8);int bytes=other.count*8;data=(unsigned __int64*)allocator.AllocBytes(&bytes);capacity=bytes/8;}int n=other.count;count=n;unsigned __int64* d=data;const unsigned __int64* source=other.data;for(int i=0;i<n;++i)d[i]=source[i];return *this;}
}   // namespace f4m_141572800

// @f4 0x1415729c0
namespace f4m_1415729c0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void FUN_141577f50();

void FUN_1415729c0(Object* apThis, Arg1* apArg1)
{
	FUN_141577f50();
	unsigned __int64 v0 = apArg1->u10;
	unsigned __int64 v1 = apThis->u10;
	apThis->u10 = v0;
	apArg1->u10 = v1;
}
}   // namespace f4m_1415729c0

// @f4 0x1415729f0
namespace f4m_1415729f0 {
// The static member hkContainerHeapAllocator::s_alloc, declared as a placeholder global because the checker binds only placeholders.

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1415729f0 (struct hkcdDynamicTree::CodecRawUlong * hkArray<struct hkcdDynamicTree::CodecRawUlong,struct hkContainerHeapAllocator>::expandBy(int)); 0x1414d7140 (hkArrayUtil::_reserve)

class hkcdDynamicTree
{
public:
    struct CodecRawUlong
    {
        uint8_t unknown000[0x40];
    };
};

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
    const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    
        return HK_SUCCESS;
    }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
T* hkArrayBase<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldsize = m_size;
    _reserve(alloc, m_size + n);
    m_size += n;
    return m_data + oldsize;
}

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    T* expandBy(int n);
};

template <typename T, typename Allocator>
T* hkArray<T, Allocator>::expandBy(int n)
{
    return hkArrayBase<T>::_expandBy(AllocatorType().get(this), n);
}

template hkcdDynamicTree::CodecRawUlong* hkArray<hkcdDynamicTree::CodecRawUlong, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace f4m_1415729f0

// @f4 0x141572a60
namespace f4m_141572a60 {
struct hkArray_141572a60 {
    char* data;                  // 0x00
    int32_t size;                // 0x08
    uint32_t capacityAndFlags;   // 0x0c
};

extern char DAT_14382a4d0;
void FUN_1414d7140(uint32_t* result, void* info, hkArray_141572a60* self, int newCapacity, int elemSize);

char* FUN_141572a60(hkArray_141572a60* self, int count)
{
    int oldSize = self->size;
    int needed = oldSize + count;
    int capacity = self->capacityAndFlags & 0x3fffffff;
    if (capacity < needed)
    {
        int grown = capacity * 2;
        int newCapacity = needed < grown ? grown : needed;
        uint32_t result;
        FUN_1414d7140(&result, &DAT_14382a4d0, self, newCapacity, 0x40);
    }
    self->size += count;
    return self->data + (int64_t)oldSize * 0x40;
}
}   // namespace f4m_141572a60

// @f4 0x141572b40
namespace f4m_141572b40 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7200(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t d[8]; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* FUN_141572b40(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        FUN_1414d7200(DAT_14382a4d0, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace f4m_141572b40

// @f4 0x141572b90
namespace f4m_141572b90 {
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

Entry* FUN_141572b90(Array* array)
{
    if (array->count == (array->capacity & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4d0, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace f4m_141572b90

// @f4 0x141572be0
namespace f4m_141572be0 {
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::fetchChildren(const NodeContext&, NodeContext*, bool) const
// src: PC_PDB_2019 0x141572be0 (function and parameter names)
// src: PDB 1.10.155 (hkcdStaticTree::Tree, DynamicStorage6, Codec3Axis, Codec3Axis6, Slot and NodeContext: their members and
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

    struct Codec3Axis6 : public Codec3Axis
    {
        hkUint8 m_hiData;
        hkUint16 m_loData;

        int getDelta() const { return ((m_hiData & 0x7f) << 16) | m_loData; }
    };

    struct DynamicStorage6Base
    {
        const Codec3Axis6* getNode(int index, bool) const { return &m_nodes[index]; }

        hkArray<Codec3Axis6, hkContainerHeapAllocator> m_nodes;
    };

    class DynamicStorage6 : public DynamicStorage6Base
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
            const Codec3Axis6* m_node;
        };

        void fetchChildren(const NodeContext& context, NodeContext* children, bool useCache) const;

        hkAabb m_domain;
    };
}

template <>
void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::fetchChildren(const NodeContext& context, NodeContext* children, bool useCache) const
{
    children[0].m_index = context.m_index + 1;
    children[1].m_index = context.m_index + 2 * context.m_node->getDelta();
    children[0].m_node = getNode(children[0].m_index, useCache);
    children[1].m_node = getNode(children[1].m_index, useCache);
    hkcdStaticTree::Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
}
}   // namespace f4m_141572be0

// @f4 0x141572ed0
namespace f4m_141572ed0 {
// FUN_141572ed0: calls virtual function 6 of the object held at +0x48.
// src: reasoned (name unknown)
class Inner_141572ed0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();  // 30
};

struct Object_141572ed0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_141572ed0* inner;  // 48

    void FUN_141572ed0();
};

void Object_141572ed0::FUN_141572ed0()
{
    inner->Unk06();
}
}   // namespace f4m_141572ed0

// @f4 0x141572ee0
namespace f4m_141572ee0 {
// One 0x40-byte entry of the array below (its contents are not known here).
struct ArrayEntry_141572ee0
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
};

// An array whose entries start at the pointer at +0x0.
struct EntryArray_141572ee0
{
	ArrayEntry_141572ee0* m_entries;  // 00

	__int64 FUN_141572ee0(const ArrayEntry_141572ee0* a_entry) const;
};

// Index of an entry from its address.
__int64 EntryArray_141572ee0::FUN_141572ee0(const ArrayEntry_141572ee0* a_entry) const
{
	return a_entry - m_entries;
}
}   // namespace f4m_141572ee0

// @f4 0x141572ef0
namespace f4m_141572ef0 {
// src: reasoned; a 128-byte entry
struct Entry_141572ef0 {
    char data[0x80];
};

// src: reasoned layout: the entry array pointer at +0x60
struct Table_141572ef0 {
    char unk00[0x60];
    Entry_141572ef0* entries;  // 60
};

struct Handle_141572ef0 {
    Table_141572ef0* table;  // 00
};

// src: reasoned; address of entry i (a 16-bit index) of the held table. Name unknown.
Entry_141572ef0* FUN_141572ef0(const Handle_141572ef0* handle, short i)
{
    return &handle->table->entries[i];
}
}   // namespace f4m_141572ef0

// @f4 0x141572f00
namespace f4m_141572f00 {
// src: reasoned; a 128-byte entry
struct Entry_141572f00 {
    char data[0x80];
};

// src: reasoned layout: the entry array pointer at +0x60
struct Table_141572f00 {
    char unk00[0x60];
    Entry_141572f00* entries;  // 60
};

struct Handle_141572f00 {
    Table_141572f00* table;  // 00
};

// src: reasoned; address of entry i (a 16-bit index) of the held table (a second accessor). Name unknown.
Entry_141572f00* FUN_141572f00(const Handle_141572f00* handle, short i)
{
    return &handle->table->entries[i];
}
}   // namespace f4m_141572f00

// @f4 0x141572f10
namespace f4m_141572f10 {
// src: reasoned layout: a pointer array at +0x10
struct List_141572f10 {
    void* unk00;    // 00
    void* unk08;    // 08
    void** items;   // 10
};

struct Owner_141572f10 {
    void* unk00;           // 00
    List_141572f10* list;  // 08
};

// src: reasoned; item i of the owned list, or null without a list. Name unknown.
void* FUN_141572f10(const Owner_141572f10* owner, int i)
{
    List_141572f10* list = owner->list;
    if (list) {
        return list->items[i];
    }
    return 0;
}
}   // namespace f4m_141572f10

// @f4 0x141572f30
namespace f4m_141572f30 {
int FUN_141572f30()
{
    return 0;
}
}   // namespace f4m_141572f30

// @f4 0x141572f40
namespace f4m_141572f40 {
struct Entry6 {
    uint8_t bytes[6];
};

struct Holder {
    Entry6* entries;
};

// Returns the entry at `index` from the holder's contiguous entry array.
Entry6* FUN_141572f40(Holder* holder, int index) {
    return holder->entries + index;
}
}   // namespace f4m_141572f40

// @f4 0x141572f50
namespace f4m_141572f50 {
// src: reasoned; a 6-byte entry of three 16-bit values
struct Entry_141572f50 {
    unsigned short a;
    unsigned short b;
    unsigned short c;
};

struct Table_141572f50 {
    Entry_141572f50* entries;  // 00
};

// src: reasoned; address of entry i. Name unknown.
Entry_141572f50* FUN_141572f50(const Table_141572f50* table, int i)
{
    return &table->entries[i];
}
}   // namespace f4m_141572f50

// @f4 0x141572f60
namespace f4m_141572f60 {
struct Item_141572f60
{
    uint8_t unk00[0x40];
};

struct Object_141572f60
{
    Item_141572f60* FUN_141572f60(uint64_t index) const;

    Item_141572f60* items; // 0x00
};

// The address of the item at the index.
Item_141572f60* Object_141572f60::FUN_141572f60(uint64_t index) const
{
    return &items[index];
}
}   // namespace f4m_141572f60

// @f4 0x141572f70
namespace f4m_141572f70 {
struct Item_141572f70
{
    uint8_t unk00[0x40];
};

struct Object_141572f70
{
    Item_141572f70* FUN_141572f70(uint64_t index) const;

    Item_141572f70* items; // 0x00
};

// The address of the item at the index.
Item_141572f70* Object_141572f70::FUN_141572f70(uint64_t index) const
{
    return &items[index];
}
}   // namespace f4m_141572f70

// @f4 0x141572f80
namespace f4m_141572f80 {
namespace hkcdStaticTree {
struct Codec3Axis {
    hkUint8 m_bounds[3];
    hkUint8 m_deltaHigh;
    hkUint16 m_deltaLow;
    int getDelta() const { return ((m_deltaHigh & 0x7f) << 16) | m_deltaLow; }
    static void unpack(const hkAabb& parent, const Codec3Axis& packed, hkAabb& aabb);
};
class DynamicStorage6 {
public:
    hkArray<Codec3Axis> m_nodes;
};
template <class Storage> class Tree : public Storage {
public:
    hkAabb m_domain;
    void getNodeAabb(int node, hkAabb& aabb) const;
};

// src: PC_PDB_2019 0x141572f80
template <>
void Tree<DynamicStorage6>::getNodeAabb(int node, hkAabb& aabb) const {
    hkAabb currentAabb = m_domain;
    int currentNode = 0;
    if (node != 0) {
        do {
            const Codec3Axis* nodes = m_nodes.begin();
            const Codec3Axis& packed = nodes[currentNode];
            int childrenIndex[2];
            childrenIndex[0] = currentNode + 1;
            childrenIndex[1] = currentNode + packed.getDelta() * 2;
            hkLong chooseRight = node >= childrenIndex[1];
            hkAabb childAabb;
            Codec3Axis::unpack(currentAabb, nodes[childrenIndex[chooseRight]], childAabb);
            currentAabb = childAabb;
            currentNode = childrenIndex[chooseRight];
        } while (currentNode != node);
    }
    aabb = currentAabb;
}
}
}   // namespace f4m_141572f80
