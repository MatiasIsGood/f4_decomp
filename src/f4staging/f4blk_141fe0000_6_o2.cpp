// src/f4staging/f4blk_141fe0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141fe62b0
namespace f4m_141fe62b0 {
namespace hkcdVertexGeometry
{
    struct LineIdDiscriminant;
}

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    void operator=(const hkHandle& other) { m_value = other.m_value; }

    TYPE m_value;
};

namespace hkcdVertexGeometryImpl
{
    struct VertexLinePair
    {
        int m_vtxId;
        hkHandle<unsigned int, 0xFFFFFFFF, hkcdVertexGeometry::LineIdDiscriminant> m_lineId;
    };
}

namespace hkAlgorithm
{
    // Keeps the first of each run of equal elements; returns the new count.
    // src: PC_PDB_2019 0x141fe62b0
    template<typename T, typename EQUAL>
    int removeDuplicatesFromSortedList(T* __restrict elements, int numElements, EQUAL equal)
    {
        if (numElements == 0)
        {
            return 0;
        }
        int unique = 0;
        for (int i = 1; i < numElements; i++)
        {
            if (!equal(elements[unique], elements[i]))
            {
                unique++;
                elements[unique] = elements[i];
            }
        }
        return unique + 1;
    }

    typedef hkcdVertexGeometryImpl::VertexLinePair VertexLinePair;
    template int removeDuplicatesFromSortedList<VertexLinePair, bool (*)(const VertexLinePair&, const VertexLinePair&)>(
        VertexLinePair* __restrict elements, int numElements, bool (*equal)(const VertexLinePair&, const VertexLinePair&));
}
}   // namespace f4m_141fe62b0

// @f4 0x141fe65e0
namespace f4m_141fe65e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;                          // hkMemoryRouter TLS index

class hkLifoAllocator
{
protected:
    void* allocateFromNewSlab(int size) throw();

public:
    char pad00[0x10];
    int m_slabSize;             // 0x10
    char* m_cur;                // 0x18
    char* m_end;                // 0x20

    void* fastBlockAlloc(int numBytes) throw()
    {
        numBytes = (numBytes + 0x7f) & ~0x7f;
        char* p = m_cur;
        char* next = p + numBytes;
        if (numBytes <= m_slabSize && next <= m_end)
        {
            m_cur = next;
            return p;
        }
        return allocateFromNewSlab(numBytes);
    }
};

inline hkLifoAllocator& getLifoAllocator()
{
    return *(hkLifoAllocator*)TlsGetValue(DAT_145b02960);
}

namespace hkcdVertexGeometryImpl { struct VertexPlanePair { uint32_t a; uint32_t b; }; }

template <class T>
class hkFixedArray
{
public:
    T* m_data;
    int m_size;
};

template <class T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};

// src: PC_PDB_2019 0x141fe65e0
template <class T>
hkLocalBuffer<T>::hkLocalBuffer(int capacity, const char* what)
{
    int bytes = capacity * (int)sizeof(T);
    this->m_data = (T*)getLifoAllocator().fastBlockAlloc(bytes);
    this->m_size = capacity;
}

template hkLocalBuffer<hkcdVertexGeometryImpl::VertexPlanePair>::hkLocalBuffer(int, const char*);
}   // namespace f4m_141fe65e0

// @f4 0x141fe6650
namespace f4m_141fe6650 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141fdd950(ConstructedObject* object);

extern const char DAT_142eabd80;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141fe6650(ConstructedObject* object)
{
    FUN_141fdd950(object);
    object->vtable = &DAT_142eabd80;
    return object;
}
}   // namespace f4m_141fe6650

// @f4 0x141fe66d0
namespace f4m_141fe66d0 {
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
void FUN_141fe66d0(ValueBuffer* buffer)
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
}   // namespace f4m_141fe66d0

// @f4 0x141fe6730
namespace f4m_141fe6730 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe6730)

struct hkMemoryAllocator_141fe6730 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141fe6730 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141fe6730 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fe6730*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fe6730<Elem_141fe6730>;
}   // namespace f4m_141fe6730

// @f4 0x141fe6790
namespace f4m_141fe6790 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe6790)

struct hkMemoryAllocator_141fe6790 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141fe6790 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141fe6790 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fe6790*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fe6790<Elem_141fe6790>;
}   // namespace f4m_141fe6790

// @f4 0x141fe67f0
namespace f4m_141fe67f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe67f0)

struct hkMemoryAllocator_141fe67f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141fe67f0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141fe67f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fe67f0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fe67f0<Elem_141fe67f0>;
}   // namespace f4m_141fe67f0

// @f4 0x141fe6850
namespace f4m_141fe6850 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe6850)

struct hkMemoryAllocator_141fe6850 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141fe6850 {
    uint64_t f;
};

template <typename T>
struct hkArray_141fe6850 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fe6850*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fe6850<Elem_141fe6850>;
}   // namespace f4m_141fe6850

// @f4 0x141fe68b0
namespace f4m_141fe68b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe68b0)

struct hkMemoryAllocator_141fe68b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141fe68b0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141fe68b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fe68b0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fe68b0<Elem_141fe68b0>;
}   // namespace f4m_141fe68b0

// @f4 0x141fe6910
namespace f4m_141fe6910 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe6910)

struct hkMemoryAllocator_141fe6910 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141fe6910 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141fe6910 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fe6910*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fe6910<Elem_141fe6910>;
}   // namespace f4m_141fe6910

// @f4 0x141fe69e0
namespace f4m_141fe69e0 {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141fe69e0
extern unsigned int DAT_145b02960;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(DAT_145b02960);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char m_pad2[8];
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct Elem_141fe69e0
{
	char m_pad[8];
};

template <typename T>
class hkLocalBuffer
{
public:
	T* m_pData;
	int m_iSize;

	~hkLocalBuffer()
	{
		hkLifoAllocator::free(m_pData, m_iSize * (int)sizeof(T));
	}
};

template class hkLocalBuffer<Elem_141fe69e0>;
}   // namespace f4m_141fe69e0

// @f4 0x141fe6a50
namespace f4m_141fe6a50 {
// addr: 0x1415d86a0
// src: reasoned from RTTI (hkBaseObject-derived array holder destructor)

class Allocator1415d86a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator1415d86a0 DAT_14382a4d0;
extern const void* const DAT_142c4a7c0[];

struct IntBuffer1415d86a0 {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void FUN_141fe6a50(IntBuffer1415d86a0* buffer)
{
    int32_t count = buffer->count;
    buffer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator1415d86a0* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_141fe6a50

// @f4 0x141fe6ab0
namespace f4m_141fe6ab0 {
// addr: 0x1415d86a0
// src: reasoned from RTTI (hkBaseObject-derived array holder destructor)

class Allocator1415d86a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator1415d86a0 DAT_14382a4d0;
extern const void* const DAT_142c4a7c0[];

struct IntBuffer1415d86a0 {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void FUN_141fe6ab0(IntBuffer1415d86a0* buffer)
{
    int32_t count = buffer->count;
    buffer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator1415d86a0* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_141fe6ab0

// @f4 0x141fe6b10
namespace f4m_141fe6b10 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141fe6b10(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fe6b10

// @f4 0x141fe6b40
namespace f4m_141fe6b40 {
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

void FUN_141fe6b40(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141fe6b40

// @f4 0x141fe6b90
namespace f4m_141fe6b90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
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

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
namespace hkcdPlanarGeometryPrimitives { template <int N> class Collection : public hkReferencedObject {}; }
namespace hkcdVertexGeometry {
class VPolygonCollectionBase : public hkcdPlanarGeometryPrimitives::Collection<28> {
public:
    static void operator delete(void* p, size_t nbytes);
};
}

// src: PC_PDB_2019 0x141fe6b90 (HK_DECLARE_CLASS_ALLOCATOR sized delete)
void hkcdVertexGeometry::VPolygonCollectionBase::operator delete(void* p, size_t nbytes) {
    hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSizeAndFlags == 0xffff) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
}
}   // namespace f4m_141fe6b90

// @f4 0x141fe6be0
namespace f4m_141fe6be0 {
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

void FUN_141fe6be0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141fe6be0

// @f4 0x141fe6d80
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141fe6d80 {
// src: PC_PDB_2019 0x141fe6d80
extern "C" { extern __declspec(align(16)) const int DAT_142eac0c0[16 * 4]; }
#define g_vectorfConstants DAT_143828450
#define g_vectordConstants DAT_1438287f0
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {
public:
    typedef hkcdPlanarGeometryPrimitives::Plane Plane;
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

    hkVector4f m_offsetAndScale;
    hkArray<Plane, hkContainerHeapAllocator> m_planes;
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;
    hkCriticalSection* m_criticalAccess;

    __forceinline void getPlane(PlaneId planeId, Plane& planeOut) const {
        const int id = planeId.value();
        const Plane& src = m_planes[id & ~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG];
        if (id & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG) {
            planeOut.setOpposite(src);
        } else {
            planeOut = src;
        }
    }
};

namespace hkcdVertexGeometryImpl {
struct VertexPlanePair {
    hkcdPlanarGeometryPrimitives::PlaneId m_planeId;
    int m_vertexIdx;
};
}

namespace hkcdVertexGeometryImpl {
struct VertexPlanePairLess {
    const hkcdPlanarGeometryPrimitives::Plane& m_edgePlane0;
    const hkcdPlanarGeometryPrimitives::Plane& m_edgePlane1;
    const hkcdPlanarGeometryPlanesCollection* m_geomPlanes;

    hkBool32 operator()(const VertexPlanePair& pairA, const VertexPlanePair& pairB) const;
};

hkBool32 VertexPlanePairLess::operator()(const VertexPlanePair& pairA, const VertexPlanePair& pairB) const {
    hkcdPlanarGeometryPrimitives::Plane planeA;
    m_geomPlanes->getPlane(pairA.m_planeId, planeA);
    hkcdPlanarGeometryPrimitives::Plane planeB;
    m_geomPlanes->getPlane(pairB.m_planeId, planeB);
    return (hkcdPlanarGeometryPredicates::orientation(m_edgePlane0, m_edgePlane1, planeA, planeB) &
            hkcdPlanarGeometryPredicates::ORIENTATION_MASK) == hkcdPlanarGeometryPredicates::BEHIND;
}
}
}   // namespace f4m_141fe6d80
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
