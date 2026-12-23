// src/f4staging/f4blk_1418f0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1418f59a0
namespace f4m_1418f59a0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };

    ~hkArray() { releaseMemory(); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void releaseMemory() {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, getCapacity() * int(sizeof(T)));
        }
    }

    void clearAndDeallocate() {
        m_size = 0;
        releaseMemory();
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hknpCollisionPair;

namespace hkBlockStreamBase {
class Block;

class Stream {
public:
    ~Stream() { m_blocks.clearAndDeallocate(); }

    void* m_allocator;
    void* m_numTotalElements;
    void* m_unknown10;
    void* m_unknown18;
    hkArray<Block*, hkContainerHeapAllocator> m_blocks;
};
} // namespace hkBlockStreamBase

template <class T>
class hkBlockStream : public hkBlockStreamBase::Stream {
public:
    ~hkBlockStream();
};

// src: PC_PDB_2019 0x1418f59a0
template <>
hkBlockStream<hknpCollisionPair>::~hkBlockStream() {}
}   // namespace f4m_1418f59a0

// @f4 0x1418f5ad0
namespace f4m_1418f5ad0 {
// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,          // src: Havok
        DONT_DEALLOCATE_FLAG = 0x80000000    // src: Havok
    };

    ~hkArray() { clearAndDeallocate(); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void clearAndDeallocate()
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, getCapacity() * int(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An array whose first N elements live inside the object.  src: Havok (class name)
template <class T, unsigned N, class Allocator = hkContainerHeapAllocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    T m_storage[N];
};

// src: Havok (class name)
class hknpSolverData {
public:
    // The per-thread scratch lists of the solver.  src: PC_PDB_2019 (class name)
    struct ThreadData {
        // src: PC_PDB_2019 0x1418f5ad0
        ~ThreadData();

        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        hkInplaceArray<void*, 30> unk20;
        hkInplaceArray<void*, 30> unk120;
        hkInplaceArray<void*, 30> unk220;
        hkInplaceArray<void*, 30> unk320;
        hkInplaceArray<void*, 30> unk420;
    };
};

hknpSolverData::ThreadData::~ThreadData()
{
}
}   // namespace f4m_1418f5ad0

// @f4 0x1418f5d90
namespace f4m_1418f5d90 {
// src: PC_PDB_2019 0x1418f5d90

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char DAT_14382a4d0[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;
    uint32_t m_memAndRef;
    uint32_t m_pad0C;
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct Elem80 {
    uint8_t b[80];
};

struct Elem64 {
    uint8_t b[64];
};

class hknpSolverData : public hkReferencedObject {
public:
    struct ThreadData {
        uint8_t b[0x500];
        ~ThreadData();
    };

    virtual ~hknpSolverData();
    hkPodArray<Elem80> m_unk10;           // +0x10
    hkPodArray<Elem80> m_unk20;           // +0x20
    hkPodArray<Elem64> m_unk30;           // +0x30
    uint8_t unk40[0x20];                  // +0x40
    hkPodArray<uint64_t> m_unk60;         // +0x60
    uint8_t unk70[0xd0];                  // +0x70
    hkObjArray<ThreadData> m_unk140;      // +0x140
};

hknpSolverData::~hknpSolverData() {
}
}   // namespace f4m_1418f5d90
