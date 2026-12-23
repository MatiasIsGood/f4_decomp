// src/f4staging/f4blk_141fb0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fb0130
namespace f4m_141fb0130 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return FUN_141506f20(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hkbModifier;

// Havok's heap allocator for containers.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator DAT_14382a4d0;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// Frees the stack block (and the heap block, if the array grew past it).  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkbModifier*>::~hkLocalArray()
{
    if (m_localMemory == m_data) {
        m_size = 0;
    }
    hkDeallocateStackInline(m_localMemory, m_initialCapacity);
}
}   // namespace f4m_141fb0130

// @f4 0x141fb0740
namespace f4m_141fb0740 {
// src: PC_PDB_2019 0x141fb0740

class hclClothData
{
public:
    struct BufferDefinition
    {
        unsigned char m_padding[0x20];
        int m_numVertices;
    };

    unsigned char m_padding00[0x28];
    hkArray<const BufferDefinition*, hkContainerHeapAllocator> m_bufferDefinitions;
    unsigned char m_padding38[0x48];
};

class hclBufferUsageTracker
{
public:
    struct BufferTracker
    {
        unsigned char m_padding[0x128];

        BufferTracker();
        ~BufferTracker();
        void setNumberOfVertices(unsigned int numVertices);
    };

protected:
    hclBufferUsageTracker(const hclClothData* clothData);

    const hclClothData* m_clothData;
    hkArray<BufferTracker, hkContainerHeapAllocator> m_bufferUsage;
};

hclBufferUsageTracker::hclBufferUsageTracker(const hclClothData* clothData)
    : m_clothData(clothData)
{
    m_bufferUsage.setSize(clothData->m_bufferDefinitions.getSize());

    for (int i = 0; i < clothData->m_bufferDefinitions.getSize(); ++i)
    {
        m_bufferUsage[i].setNumberOfVertices(
            clothData->m_bufferDefinitions[i]->m_numVertices);
    }
}
}   // namespace f4m_141fb0740

// @f4 0x141fb0b50
namespace f4m_141fb0b50 {
// src: Havok 2014 hkBitField.h:52 / hkBitField.inl:13,68
template<class Storage> class hkBitFieldBase
{
public:
    __forceinline hkBitFieldBase() : m_storage() {}
    inline ~hkBitFieldBase() {}
    Storage m_storage;
};
struct hkBitFieldStorageA
{
    __forceinline hkBitFieldStorageA() : m_words(0), m_numBits(0) {}
    hkArray<unsigned int,hkContainerHeapAllocator> m_words;
    int m_numBits;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorageA>
{
public:
    __forceinline hkBitField() : hkBitFieldBase<hkBitFieldStorageA>() {}
};
struct BufferTracker
{
    hkBitField m_componentRead[4];
    hkBitField m_componentReadBeforeWrite[4];
    hkBitField m_componentWritten[4];
    hkBool m_trianglesRead;
};
void FUN_141fb0b50(BufferTracker* t, int n)
{
    for (int i = 0; i < n; ++i)
    {
        ::new (reinterpret_cast<hkPlacementNewArg*>(t + i)) BufferTracker;
    }
}
}   // namespace f4m_141fb0b50

// @f4 0x141fb0da0
namespace f4m_141fb0da0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);    // 0x20
};

extern hkMemoryAllocator DAT_14382a4d0;    // hkContainerHeapAllocator::s_alloc

template <class T>
struct hkArray_141fb0da0
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray_141fb0da0() throw()
    {
        m_size = 0;
        const uint32_t capacity = m_capacityAndFlags;
        if ((capacity & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& alloc = DAT_14382a4d0;
            alloc.bufFree(m_data, (capacity & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct Entry_141fb0da0
{
    hkArray_141fb0da0<float> values;    // 0x00
    uint64_t unk10;                     // 0x10
};

class Owner_FUN_141fb0da0
{
public:
    ~Owner_FUN_141fb0da0();

    Entry_141fb0da0 first[4];           // 0x00
    Entry_141fb0da0 second[4];          // 0x60
    Entry_141fb0da0 third[4];           // 0xC0
};

Owner_FUN_141fb0da0::~Owner_FUN_141fb0da0()
{
}
}   // namespace f4m_141fb0da0
