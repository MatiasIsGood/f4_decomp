// src/f4staging/f4blk_141db0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141db2020
namespace f4m_141db2020 {
// Frees the four temporary vertex buffers of a cloth buffer bound to a tri-shape, then drops the shape reference.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

// src: RTTI
class NiObject : public NiRefObject {
};

// src: RTTI
class NiObjectNET : public NiObject {
};

// src: RTTI
class NiAVObject : public NiObjectNET {
};

// src: RTTI
class BSGeometry : public NiAVObject {
};

// src: RTTI
class BSTriShape : public BSGeometry {
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        T* held = object;
        if (held) {
            uint32_t newRefCount = _InterlockedDecrement(&held->refCount);
            if (newRefCount == 0) {
                held->DeleteThis();
            }
        }
    }

    T* object;
};

// src: RTTI
class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

// src: RTTI
class hkReferencedObject : public hkBaseObject {
public:
    uint32_t memSizeAndRefCount;
};

// src: RTTI
class hclBuffer : public hkReferencedObject {
public:
    // src: PC_PDB_2019 0x141e18b50
    virtual ~hclBuffer();
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
};

namespace BSClothUtils {

// src: RTTI
class BSTriShapeBuffer : public hclBuffer {
public:
    // src: PC_PDB_2019 0x141db2020
    virtual ~BSTriShapeBuffer();

    NiPointer<BSTriShape> shape;
    __m128* tempBuffer0;
    __m128* tempBuffer1;
    __m128* tempBuffer2;
    __m128* tempBuffer3;
};

BSTriShapeBuffer::~BSTriShapeBuffer()
{
    __m128* buffer0 = tempBuffer0;
    if (buffer0) {
        MemoryManager::Instance().Deallocate(buffer0, true);
    }
    __m128* buffer1 = tempBuffer1;
    if (buffer1) {
        MemoryManager::Instance().Deallocate(buffer1, true);
    }
    __m128* buffer2 = tempBuffer2;
    if (buffer2) {
        MemoryManager::Instance().Deallocate(buffer2, true);
    }
    __m128* buffer3 = tempBuffer3;
    if (buffer3) {
        MemoryManager::Instance().Deallocate(buffer3, true);
    }
}

}
}   // namespace f4m_141db2020

// @f4 0x141db2210
namespace f4m_141db2210 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray() { releaseMemory(); }
    void releaseMemory() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    uint16_t m_memSizeAndFlags;   // 08
    int16_t m_referenceCount;     // 0a
};

class hkMatrix4f {
public:
    __m128 m_col0, m_col1, m_col2, m_col3;
};

class __declspec(novtable) hclTransformSet : public hkReferencedObject {
public:
    virtual ~hclTransformSet();
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_transforms;          // 10
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_inverseTransposes;   // 20
};

// src: PC_PDB_2019 0x141db2210
hclTransformSet::~hclTransformSet() {
}
}   // namespace f4m_141db2210

// @f4 0x141db24d0
#pragma push_macro("s_alloc")
namespace f4m_141db24d0 {
extern "C" unsigned char DAT_14382a4d0[];
#define s_alloc DAT_14382a4d0

template <typename T>
struct hkBitFieldStorage
{
	hkBitFieldStorage& operator=(hkBitFieldStorage const&);
	unsigned __int64 m_a;
	unsigned __int64 m_b;
	unsigned __int64 m_c;
};

namespace hclTransformSetUsage
{
struct TransformTracker
{
	TransformTracker(TransformTracker const&);
	~TransformTracker();
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_a;
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_b;
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_c;
};
}

// src: PC_PDB_2019 0x141db24d0
hkArray<hclTransformSetUsage::TransformTracker,hkContainerHeapAllocator>& FUN_141db24d0(hkArray<hclTransformSetUsage::TransformTracker,hkContainerHeapAllocator>* self, hkArray<hclTransformSetUsage::TransformTracker,hkContainerHeapAllocator> const* a)
{
	*self = *a;
	return *self;
}
}   // namespace f4m_141db24d0
#pragma pop_macro("s_alloc")

// @f4 0x141db2740
namespace f4m_141db2740 {
template <typename Storage>
struct hkBitFieldStorage {
    Storage m_words;
    int m_numBits;
    hkBitFieldStorage& operator=(const hkBitFieldStorage& other);
};

struct hclTransformSetUsage {
    struct TransformTracker {
        hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator>> m_read;
        hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator>> m_readBeforeWrite;
        hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator>> m_written;
        TransformTracker(const TransformTracker& other);
        ~TransformTracker();
    };

    hkUint8 m_perComponentFlags[2];
    hkArray<TransformTracker, hkContainerHeapAllocator> m_perComponentTransformTrackers;

    hclTransformSetUsage& operator=(const hclTransformSetUsage& other);
};

hclTransformSetUsage& hclTransformSetUsage::operator=(const hclTransformSetUsage& other) {
    m_perComponentFlags[0] = other.m_perComponentFlags[0];
    m_perComponentFlags[1] = other.m_perComponentFlags[1];
    m_perComponentTransformTrackers = other.m_perComponentTransformTrackers;
    return *this;
}
}   // namespace f4m_141db2740
