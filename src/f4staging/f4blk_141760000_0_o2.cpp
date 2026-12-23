// src/f4staging/f4blk_141760000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141760030
namespace f4m_141760030 {
// src: PC_PDB_2019 0x141760030
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

// One motion id the sort orders.
struct hknpMotionId;

// The comparison functor the sort carries along.
struct MotionIdLess
{
    unsigned char m_pad; // 0x00
};

// The engine's recursive sorter, called by its original address.
extern void FUN_141760050(hknpMotionId* pArr, int lo, int hi, MotionIdLess cmpLess);

// Sorts the array through the recursive sorter.
void FUN_141760030(hknpMotionId* pArr, int iSize, MotionIdLess cmpLess)
{
    if (iSize > 1)
        FUN_141760050(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace f4m_141760030

// @f4 0x141760050
namespace f4m_141760050 {
template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    bool operator<(const hkHandle& other) const { return m_value < other.m_value; }

    TYPE m_value;
};

struct hknpMotionIdBaseDiscriminant;

struct hknpMotionId : public hkHandle<unsigned int, 0x7fffffff, hknpMotionIdBaseDiscriminant>
{
};

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x141760050
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        i = d;
        j = h;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    template void quickSortRecursive<hknpMotionId, less<hknpMotionId> >(hknpMotionId* pArr, int d, int h, less<hknpMotionId> cmpLess);
}
}   // namespace f4m_141760050

// @f4 0x1417601d0
namespace f4m_1417601d0 {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x1417601d0
extern unsigned int DAT_145b02960;

class hkLifoAllocator
{
public:
	void* allocate(int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		char* pResult = m_pCur;
		char* pNewCur = pResult + iSize;
		if (iSize > m_iBlockSize || pNewCur > m_pBlockEnd)
			return allocateFromNewSlab(iSize);
		m_pCur = pNewCur;
		return pResult;
	}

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
	char* m_pBlockEnd;
	void* m_pBlockStart;

protected:
	void* allocateFromNewSlab(int numBytes);
	void slowBlockFree(void* p, int numBytes);
};

struct Elem_1417601d0
{
	char m_pad[4];
};

template <typename T>
class hkLocalBuffer
{
public:
	T* m_pData;
	int m_iSize;

	hkLocalBuffer(int iSize, const char* pName)
	{
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(DAT_145b02960);
		m_pData = (T*)pAlloc->allocate(iSize * (int)sizeof(T));
		m_iSize = iSize;
	}

	~hkLocalBuffer()
	{
		hkLifoAllocator::free(m_pData, m_iSize * (int)sizeof(T));
	}
};

template class hkLocalBuffer<Elem_1417601d0>;
}   // namespace f4m_1417601d0

// @f4 0x141760270
namespace f4m_141760270 {
// src: PC_PDB_2019 0x141572400 (twin 0x141760270)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_141760270 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_141760270 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    

    ~InnerArr_141760270() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141760270*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_141760270 {
    InnerArr_141760270* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141760270();
};

hkArray_141760270::~hkArray_141760270() {
    InnerArr_141760270* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_141760270();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_141760270*>(&DAT_14382a4d0)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_141760270)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141760270

// @f4 0x141760330
namespace f4m_141760330 {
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
void FUN_141760330(ValueBuffer* buffer)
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
}   // namespace f4m_141760330

// @f4 0x141760390
namespace f4m_141760390 {
// src: PC_PDB_2019 0x140060630 (twin 0x141760390)

struct hkMemoryAllocator_141760390 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141760390 {
    uint64_t f[16];
};

template <typename T>
struct hkArray_141760390 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141760390*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141760390<Elem_141760390>;
}   // namespace f4m_141760390

// @f4 0x141760410
namespace f4m_141760410 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void FUN_141507190(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            FUN_141507190(this, p, numBytes);
        }
    }
};

struct Element_141760410 {
    char bytes[0x4];
};

struct Buffer_141760410 {
    Element_141760410* m_p;  // 00
    int m_size;       // 08
};

// src: PC_PDB_2019 0x141760410 (hkLocalBuffer<hknpMotionId>::~hkLocalBuffer<hknpMotionId>)
// Frees the buffer's stack (LIFO) allocation: pops it when it is the top block, otherwise the slow path.
void FUN_141760410(Buffer_141760410* buffer)
{
    void* p = buffer->m_p;
    int numBytes = (buffer->m_size * (int)sizeof(Element_141760410) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(DAT_145b02960))->fastBlockFree(p, numBytes);
}
}   // namespace f4m_141760410

// @f4 0x141760480
namespace f4m_141760480 {
// The interface of a Havok memory allocator.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

// The allocator of Havok's containers: the heap allocator.
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
    void bufFree(void* p, int numBytes) { get().bufFree(p, numBytes); }
};

template <class T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray()
    {
        this->clear();
        if ((this->m_capacityAndFlags & this->DONT_DEALLOCATE_FLAG) == 0)
            Allocator().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = this->DONT_DEALLOCATE_FLAG;
    }
};

struct hknpMotionId {
    unsigned int m_value;
};

class hknpMotionManager {
public:
    struct CellData {
        hkArray<hknpMotionId, hkContainerHeapAllocator> m_solverIdToMotionId;
        ~CellData();
    };
};

// src: PC_PDB_2019 0x141760480
hknpMotionManager::CellData::~CellData()
{
}
}   // namespace f4m_141760480

// @f4 0x1417604e0
namespace f4m_1417604e0 {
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

void FUN_1417604e0(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1417604e0

// @f4 0x141760590
namespace f4m_141760590 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* DAT_14382a4d0[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141760590(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_141760590

// @f4 0x141760610
namespace f4m_141760610 {
// src: PC_PDB_2019 0x141571400 (twin 0x141760610)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_141760610 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141760610 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~Elem_141760610() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141760610*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayBase_141760610 {
    Elem_141760610* m_data;
    int m_size;
    int m_capacityAndFlags;

    void FUN_141760610(hkMemoryAllocator_141760610& alloc) {
        Elem_141760610* p = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            p[i].~Elem_141760610();
        }
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(Elem_141760610)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

void call_141760610(hkArrayBase_141760610* a, hkMemoryAllocator_141760610& alloc) {
    a->FUN_141760610(alloc);
}
}   // namespace f4m_141760610

// @f4 0x1417606e0
namespace f4m_1417606e0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417606e0)

struct hkMemoryAllocator_1417606e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1417606e0 {
    uint64_t f[16];
};

template <typename T>
struct hkArrayBase_1417606e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1417606e0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1417606e0<Elem_1417606e0>;
}   // namespace f4m_1417606e0

// @f4 0x141760740
namespace f4m_141760740 {
struct hkResult {
    int m_enum;
};

struct MotionCellData;

struct CellDataArray {
    MotionCellData* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern "C" void FUN_1414d7140(hkResult* result, void* alloc, void** data, int n, int alignment);

// hkArrayBase<hknpMotionManager::CellData>::_reserve  // src: PC_PDB_2019 0x141760740
hkResult* FUN_141760740(CellDataArray* array, hkResult* result, void* alloc, int n)
{
    int capacity = array->m_capacityAndFlags & 0x3FFFFFFF;
    if (capacity < n) {
        int doubled = capacity + capacity;
        if (n < doubled)
            n = doubled;
        FUN_1414d7140(result, alloc, (void**)&array->m_data, n, 16);
    } else {
        result->m_enum = 0;
    }
    return result;
}
}   // namespace f4m_141760740

// @f4 0x1417607b0
namespace f4m_1417607b0 {
// src: PC_PDB_2019 0x1417607b0 (twin 0x1417607b0)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_1417607b0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct CellData_1417607b0 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    CellData_1417607b0() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~CellData_1417607b0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417607b0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkResult_1417607b0 {
    int m_enum;
};

extern "C" void FUN_1414d7140(hkResult_1417607b0* out, hkMemoryAllocator_1417607b0& alloc, void* arr, int reqCap, int elemSize);

struct hkArrayBase_1417607b0 {
    CellData_1417607b0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void FUN_1417607b0(hkMemoryAllocator_1417607b0& alloc, int n) {
        int cap = m_capacityAndFlags & 0x3FFFFFFF;
        if (cap < n) {
            int cap2 = cap * 2;
            hkResult_1417607b0 res;
            FUN_1414d7140(&res, alloc, this, (n < cap2) ? cap2 : n, sizeof(CellData_1417607b0));
        }
        int numDestruct = m_size - n;
        CellData_1417607b0* p = m_data + n;
        for (int i = numDestruct - 1; i >= 0; --i) {
            p[i].~CellData_1417607b0();
        }
        int numConstruct = n - m_size;
        CellData_1417607b0* q = m_data + m_size;
        for (int i = 0; i < numConstruct; ++i) {
            ::new (static_cast<void*>(q + i)) CellData_1417607b0();
        }
        m_size = n;
    }
};

void call_1417607b0(hkArrayBase_1417607b0* a, hkMemoryAllocator_1417607b0& alloc, int n) {
    a->FUN_1417607b0(alloc, n);
}
}   // namespace f4m_1417607b0

// @f4 0x1417608c0
namespace f4m_1417608c0 {
// src: PC_PDB_2019 0x1417608c0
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

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct CellLike_1417608c0
{
	hkArray<int, hkContainerHeapAllocator> m_items;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x1417608c0
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<CellLike_1417608c0>;
}   // namespace f4m_1417608c0

// @f4 0x141760970
namespace f4m_141760970 {
// src: PC_PDB_2019 0x141572400 (twin 0x141760970)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_141760970 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_141760970 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    

    ~InnerArr_141760970() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141760970*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_141760970 {
    InnerArr_141760970* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141760970();
};

hkArray_141760970::~hkArray_141760970() {
    InnerArr_141760970* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_141760970();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_141760970*>(&DAT_14382a4d0)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_141760970)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141760970

// @f4 0x141760a30
namespace f4m_141760a30 {
// src: PC_PDB_2019 0x140060630 (twin 0x141760a30)

struct hkMemoryAllocator_141760a30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141760a30 {
    uint32_t f;
};

template <typename T>
struct hkArray_141760a30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141760a30*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141760a30<Elem_141760a30>;
}   // namespace f4m_141760a30

// @f4 0x141760a90
namespace f4m_141760a90 {
// src: PC_PDB_2019 0x140060630 (twin 0x141760a90)

struct hkMemoryAllocator_141760a90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141760a90 {
    uint64_t f[16];
};

template <typename T>
struct hkArray_141760a90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141760a90*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141760a90<Elem_141760a90>;
}   // namespace f4m_141760a90

// @f4 0x141760ba0
namespace f4m_141760ba0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1414e2750 (the real name: void hkArray<struct hknpMotionId,struct hkContainerTempAllocator>::FUN_141760ba0(struct hknpMotionId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

struct hknpMotionId
{
    uint8_t unknown000[0x4];
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void FUN_141760ba0(const T& e);
};

// hkArray<T, Allocator>::pushBack (src: PC_PDB_2019 0x1414e2750); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::FUN_141760ba0(const T& e)
{
    hkArrayBase<T>::_pushBack(AllocatorType().get(this), e);
}

template void hkArray<hknpMotionId, hkContainerTempAllocator>::FUN_141760ba0(const hknpMotionId& e);
}   // namespace f4m_141760ba0

// @f4 0x141760c00
namespace f4m_141760c00 {
struct HashSlot_141763e10;
struct HashTable_141763e10;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
extern uint8_t DAT_14382a4d0;
void FUN_1414d7140(HashSlot_141763e10*,void*,HashTable_141763e10*,int,int);

HashSlot* FUN_141760c00(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141763e10*)slot, &DAT_14382a4d0, (HashTable_141763e10*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141760c00

// @f4 0x141760dc0
namespace f4m_141760dc0 {
void FUN_141760dc0(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_141760dc0

// @f4 0x141760df0
namespace f4m_141760df0 {
// src: PC_PDB_2019 0x141760df0  hkPadSpu<hknpMotionId*>::val
struct hkPadSpu
{
    void* ptr;                // 0x00
    void* val() const;
};

void* hkPadSpu::val() const
{
    return ptr;
}
}   // namespace f4m_141760df0

// @f4 0x141760fd0
namespace f4m_141760fd0 {
class hkpConstraintAtom;
class hkpConstraintRuntime;

struct hknpBodyIdBaseDiscriminant;
struct hknpConstraintIdDiscriminant;
struct hknpImmediateConstraintIdDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

class hkpConstraintInfo
{
public:
    int m_maxSizeOfSchema;    // 00
    int m_sizeOfSchemas;      // 04
    int m_numSolverResults;   // 08
    int m_numSolverElemTemps; // 0c
};

class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType
    {
        CONSTRAINT_TYPE_BREAKABLE = 12,
        CONSTRAINT_TYPE_MALLEABLE = 13
    };

    struct ConstraintInfo : public hkpConstraintInfo
    {
        ConstraintInfo() { m_extraSchemaSize = 0; }

        hkpConstraintAtom* m_atoms; // 10
        hkUint32 m_sizeOfAllAtoms;  // 18
        hkUint32 m_extraSchemaSize; // 1c
    };

    virtual int getType() const;                                  // 20
    virtual void getConstraintInfo(ConstraintInfo& infoOut) const; // 28
    virtual hkBool isValid() const;                               // 30
    virtual void getRuntimeInfo(hkBool wantRuntime, void* infoOut) const; // 38
    virtual void addInstance(void* constraint, void* runtime, int sizeOfRuntime) const; // 40
    virtual void removeInstance(void* constraint, void* runtime, int sizeOfRuntime) const; // 48
    virtual void buildJacobian(const void* in, void* out);        // 50
    virtual hkBool isBuildJacobianCallbackRequired() const;       // 58
    virtual void buildJacobianCallback(const void* in, const void* out); // 60
    virtual void setSolvingMethod(int method);                    // 68
    virtual int setInertiaStabilizationFactor(float factor);      // 70
    virtual int getInertiaStabilizationFactor(float& factorOut) const; // 78
    virtual void setMaximumLinearImpulse(float maxImpulse);       // 80
    virtual void setMaximumAngularImpulse(float maxImpulse);      // 88
    virtual void setBreachImpulse(float breachImpulse);           // 90
    virtual float getMaximumLinearImpulse() const;                // 98
    virtual float getMaximumAngularImpulse() const;               // a0
    virtual float getBreachImpulse() const;                       // a8
    virtual void setBodyToNotify(int bodyIdx);                    // b0
    virtual unsigned char getNotifiedBodyIndex() const;           // b8
    virtual hkpConstraintData* getWrappedConstraintData() const;  // c0

    hkUlong m_userData; // 10
};

class hknpConstraint
{
public:
    enum FlagsEnum
    {
        IS_IMMEDIATE = 2
    };

    void initImmediate(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data);

    hknpBodyId m_bodyIdA;                  // 00
    hknpBodyId m_bodyIdB;                  // 04
    hkRefPtr<hkpConstraintData> m_data;    // 08
    hkHandle<hkUint32, 0x7fffffff, hknpConstraintIdDiscriminant> m_id;                        // 10
    hkHandle<unsigned short, 0xffff, hknpImmediateConstraintIdDiscriminant> m_immediateId;    // 14
    hkFlags<FlagsEnum, unsigned char> m_flags;                                                // 16
    hkEnum<hkpConstraintData::ConstraintType, unsigned char> m_type;                          // 17
    const hkpConstraintAtom* m_atoms;      // 18
    unsigned short m_sizeOfAtoms;          // 20
    unsigned short m_sizeOfSchemas;        // 22
    unsigned char m_numSolverResults;      // 24
    unsigned char m_numSolverElemTemps;    // 25
    unsigned short m_runtimeSize;          // 26
    hkpConstraintRuntime* m_runtime;       // 28
    hkUint64 m_userData;                   // 30
};

// src: PC_PDB_2019 0x141760fd0
void hknpConstraint::initImmediate(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data)
{
    hknpBodyId idB = bodyIdB;
    hknpBodyId idA = bodyIdA;
    m_data = data;
    m_bodyIdA = idA;
    m_bodyIdB = idB;

    hkpConstraintData::ConstraintInfo info;
    data->getConstraintInfo(info);
    m_atoms = info.m_atoms;

    if (data->getType() == hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE ||
        data->getType() == hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE)
    {
        m_type = static_cast<hkpConstraintData::ConstraintType>(data->getWrappedConstraintData()->getType());
    }
    else
    {
        m_type = static_cast<hkpConstraintData::ConstraintType>(data->getType());
    }

    m_sizeOfAtoms = static_cast<unsigned short>(info.m_sizeOfAllAtoms);
    m_sizeOfSchemas = static_cast<unsigned short>(info.m_sizeOfSchemas + info.m_extraSchemaSize);
    m_numSolverElemTemps = static_cast<unsigned char>(info.m_numSolverElemTemps);
    m_id = m_id.invalid();
    m_immediateId = m_immediateId.invalid();
    m_numSolverResults = 0;
    m_runtimeSize = 0;
    m_runtime = 0;
    m_flags.setAll(IS_IMMEDIATE);
}
}   // namespace f4m_141760fd0
