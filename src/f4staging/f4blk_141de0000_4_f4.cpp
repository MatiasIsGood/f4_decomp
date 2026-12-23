// src/f4staging/f4blk_141de0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141de41e0
namespace f4m_141de41e0 {
class hkFinishLoadedObjectFlag
{
public:
	hkFinishLoadedObjectFlag() : m_finishing(0) {}
	int m_finishing;
};

class hkbGetHandleOnBoneModifier
{
public:
	hkbGetHandleOnBoneModifier(hkFinishLoadedObjectFlag flag);
	uint8_t raw[0x70];
};

void* getVtablehkbGetHandleOnBoneModifier();

// src: PC_PDB_2019 0x141de41e0
void* getVtablehkbGetHandleOnBoneModifier()
{
	union
	{
		__declspec(align(16)) void* ptr;
		char buf[sizeof(hkbGetHandleOnBoneModifier)];
	} u;
	hkFinishLoadedObjectFlag f;
	new (u.buf) hkbGetHandleOnBoneModifier(f);
	return u.ptr;
}
}   // namespace f4m_141de41e0

// @f4 0x141de4f00
namespace f4m_141de4f00 {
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
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject { public: uint16_t m_memSizeAndFlags; uint16_t m_referenceCount; uint32_t pad0c; };
struct hkbLayerGeneratorLayerInternalState { uint64_t a, b; };
class __declspec(novtable) hkbLayerGeneratorInternalState : public hkReferencedObject {
public:
    virtual ~hkbLayerGeneratorInternalState();
    int m_numActiveLayers;                                                                    // 10
    int m_pad14;
    hkArray<hkbLayerGeneratorLayerInternalState, hkContainerHeapAllocator> m_layerInternalStates;   // 18
};

// src: PC_PDB_2019 0x141de4f00
hkbLayerGeneratorInternalState::~hkbLayerGeneratorInternalState() {
}
}   // namespace f4m_141de4f00

// @f4 0x141de4fc0
namespace f4m_141de4fc0 {
// src: PC_PDB_2019 0x141de4fc0
// hkbLayerGeneratorInternalState's scalar deleting destructor: frees the layer state array, then (when asked)
// returns the object to the thread's Havok heap using its recorded allocation size.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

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
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
extern unsigned long DAT_145b02960;                         // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return DAT_14382a4d0;
}

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkbLayerGenerator
{
public:
    struct LayerInternalState
    {
        uint8_t unk00[0x10];
    };
};

class __declspec(novtable) hkbLayerGeneratorInternalState : public hkReferencedObject
{
public:
    hkbLayerGeneratorInternalState() {}
    virtual ~hkbLayerGeneratorInternalState() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkbLayerGeneratorInternalState) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }
    void operator delete(void*, void*) {}

    void* FUN_141de4fc0(unsigned int auiFlags);

    int m_numActiveLayers;
    hkArray<hkbLayerGenerator::LayerInternalState, hkContainerHeapAllocator> m_layerInternalStates;
    bool m_initSync;
};

// The compiler-generated scalar deleting destructor, written out under the placeholder name.
void* hkbLayerGeneratorInternalState::FUN_141de4fc0(unsigned int auiFlags)
{
    this->hkbLayerGeneratorInternalState::~hkbLayerGeneratorInternalState();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141de4fc0
