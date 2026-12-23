// src/f4staging/f4blk_1419c0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x1419cb270
namespace f4m_1419cb270 {
class hkOArchive
{
public:
    void writeArrayGeneric(const void* data, int elemsize, int nelem);
};

// src: PC_PDB_2019 0x1419cb270
void writePodArray(hkOArchive& oa, hkClassMember::Type mtype, int elemsize,
                   int nelem, const void* startAddress)
{
    switch (mtype)
    {
    case hkClassMember::TYPE_VECTOR4:
    case hkClassMember::TYPE_QUATERNION:
    case hkClassMember::TYPE_MATRIX3:
    case hkClassMember::TYPE_ROTATION:
    case hkClassMember::TYPE_QSTRANSFORM:
    case hkClassMember::TYPE_MATRIX4:
    case hkClassMember::TYPE_TRANSFORM:
        nelem *= elemsize / sizeof(float);
        elemsize = sizeof(float);
        // Fall through to write the scalar elements.
    case hkClassMember::TYPE_BOOL:
    case hkClassMember::TYPE_CHAR:
    case hkClassMember::TYPE_INT8:
    case hkClassMember::TYPE_UINT8:
    case hkClassMember::TYPE_INT16:
    case hkClassMember::TYPE_UINT16:
    case hkClassMember::TYPE_INT32:
    case hkClassMember::TYPE_UINT32:
    case hkClassMember::TYPE_INT64:
    case hkClassMember::TYPE_UINT64:
    case hkClassMember::TYPE_REAL:
    case hkClassMember::TYPE_HALF:
        oa.writeArrayGeneric(startAddress, elemsize, nelem);
        return;

    case hkClassMember::TYPE_POINTER:
    case hkClassMember::TYPE_FUNCTIONPOINTER:
    case hkClassMember::TYPE_ARRAY:
    case hkClassMember::TYPE_INPLACEARRAY:
    case hkClassMember::TYPE_STRUCT:
    case hkClassMember::TYPE_SIMPLEARRAY:
    case hkClassMember::TYPE_HOMOGENEOUSARRAY:
    case hkClassMember::TYPE_VARIANT:
    case hkClassMember::TYPE_ULONG:
        ; // Fall through to the diagnostic for unsupported member types.
    default:
    {
        char assertBuf[512]; // Havok diagnostic text buffer.
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Unknown class member found during write of plain data array.";
        if (hkError::messageError(0x747e1e03, assertBuf, "Copier\\hkObjectCopier.cpp", 259))
            __debugbreak();
        break;
    }
    }
}
}   // namespace f4m_1419cb270

// @f4 0x1419cb770
namespace f4m_1419cb770 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator DAT_14382a4d0;
};

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    struct Implementation;

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 127) & ~127;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end)
        {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }

    __forceinline void fastBlockFree(void* p, int numBytes)
    {
        const int numBytesAligned = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && static_cast<char*>(p) + numBytesAligned == m_cur && m_firstNonLifoEnd != p)
        {
            m_cur = p;
        }
        else
        {
            slowBlockFree(p, numBytesAligned);
        }
    }

protected:
    void* allocateFromNewSlab(int nbytes);
    void slowBlockFree(void* p, int numBytes);

public:
    Implementation* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
    void* m_cachedEmptySlab;
    hkMemoryAllocator* m_slabAllocator;
    hkMemoryAllocator* m_largeAllocator;
    hkMemoryAllocator* m_internalAllocator;
};

// hkMemoryRouter::s_memoryRouter (the TLS slot of the thread's router)
extern DWORD DAT_145b02960;

class hkMemoryRouter
{
public:
    static __forceinline hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }

    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

template<typename T>
__forceinline T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc(n * int(sizeof(T))));
}

template<typename T>
__forceinline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * int(sizeof(T)) + 127) & ~127);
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

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    __forceinline ~hkArray() { releaseMemory(); }

    __forceinline void clear()
    {
        this->m_size = 0;
    }

    __forceinline void releaseMemory()
    {
        clear();
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get(this).bufFree(this->m_data, this->getCapacity() * int(sizeof(T)));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

template<typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    // Gives the lifo stack memory back (the elements too if they are still in it), then the heap buffer if it grew.
    // src: PC_PDB_2019 0x1419cb770
    ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

template hkLocalArray<char>::~hkLocalArray();
}   // namespace f4m_1419cb770
