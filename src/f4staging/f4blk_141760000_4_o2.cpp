// src/f4staging/f4blk_141760000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141764040
namespace f4m_141764040 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };
template <typename T, typename Allocator>
class hkArray {
public:
    void clearAndDeallocate();
    void clear() {
        T* p = m_data;
        for (int i = m_size - 1; i >= 0; --i)
            p[i].~T();
        m_size = 0;
    }
    void releaseMemory() {
        if ((m_capacityAndFlags & 0x80000000) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
struct hkTaskQueue { struct GraphInfo {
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
    }; };
template <typename T> struct hkFreeListArrayElement { T m_element; };

// src: PC_PDB_2019 0x141764040
template <>
void hkArray<hkFreeListArrayElement<hkTaskQueue::GraphInfo>, hkContainerHeapAllocator>::clearAndDeallocate() {
    clear();
    releaseMemory();
}
}   // namespace f4m_141764040

// @f4 0x1417640a0
namespace f4m_1417640a0 {
// src: PC_PDB_2019 0x1417640a0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;
extern hkContainerTempAllocator DAT_14382a4c8;

class Unnamed_1417640a0;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1417640a0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1417640a0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<Unnamed_1417640a0, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1417640a0

// @f4 0x141764100
namespace f4m_141764100 {
// src: PC_PDB_2019 0x140060630 (twin 0x141764100)

struct hkMemoryAllocator_141764100 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141764100 {
    uint64_t f;
};

template <typename T>
struct hkArray_141764100 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141764100*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141764100<Elem_141764100>;
}   // namespace f4m_141764100

// @f4 0x141764160
namespace f4m_141764160 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141764160)

struct hkMemoryAllocator_141764160 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141764160 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_141764160 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141764160() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141764160*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141764160<Elem_141764160>;
}   // namespace f4m_141764160

// @f4 0x1417641c0
namespace f4m_1417641c0 {
// Havok 2014.1 hkTaskQueue.h
class hkTaskQueue
{
	public:
		typedef hkUint8 Multiplicity;
		struct GraphIdDiscriminant {};
		typedef hkHandle<hkUint8, 0xFF, GraphIdDiscriminant> GraphId;

		struct PrioritizedTask
		{
			__forceinline hkBool32 operator<( const PrioritizedTask& other ) const
			{
				return ( this->m_priorityAndTaskId < other.m_priorityAndTaskId );
			}

			hkUint32 m_priorityAndTaskId;
			GraphId m_graphId;
			Multiplicity m_reaminingMultiplicity;
		};
};

// Havok 2014.1 hkMinHeap.h
template <typename T>
struct hkMinHeapDefaultOperations
{
	public:
		__forceinline static hkBool32 lessThan( const T& a, const T& b ) { return ( a < b ); }
		__forceinline static void swap( T& a, T& b ) { hkMath::swap( a, b ); }
};

template <typename T, typename OPS = hkMinHeapDefaultOperations<T> >
class hkMinHeap
{
	public:
		int downHeap( int i );

	protected:
		int _getSmallerChild( int i ) const;

		hkArray<T> m_contents;
};

// Havok 2014.1 hkMinHeap.inl
// src: PC_PDB_2019 0x1417641c0
template <>
int hkMinHeap<hkTaskQueue::PrioritizedTask>::downHeap( int i )
{
	int currentIndex = i;
	int heapSize = m_contents.getSize();

	int swapIndex = _getSmallerChild( currentIndex );

	while ( swapIndex < heapSize && hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask>::lessThan( m_contents[swapIndex], m_contents[currentIndex] ) )
	{
		hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask>::swap( m_contents[currentIndex], m_contents[swapIndex] );

		currentIndex = swapIndex;
		swapIndex = _getSmallerChild( currentIndex );
	}

	return currentIndex;
}
}   // namespace f4m_1417641c0

// @f4 0x1417643c0
namespace f4m_1417643c0 {
// Havok: free-list array of task-queue graph records; grow() enlarges the storage and threads the new slots onto the free list.

// src: Havok (class name)
struct hkResult {
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;  // src: Havok
};

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (class name)
class hkArrayUtil {
public:
    // src: PC_PDB_2019 0x1414d7140
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elementSize);
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF  // src: Havok
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void reserveExactly(int n)
    {
        if (getCapacity() < n) {
            hkArrayUtil::_reserve(Allocator::get(), this, n, int(sizeof(T)));
        }
    }

    void expandByUnchecked(int n) { m_size += n; }

    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    explicit hkHandle(int value) : m_value(static_cast<TYPE>(value)) {}
    TYPE value() const { return m_value; }

    TYPE m_value;  // src: Havok
};

// src: Havok (class name)
class hkTaskQueue {
public:
    // src: Havok (nested type name)
    struct GraphIdDiscriminant {
    };

    // src: Havok (nested type name)
    struct GraphInfo {
        GraphInfo() {}

        // src: Havok (nested type name)
        struct FreeListArrayOperations {
            static void setEmpty(GraphInfo& info, uint32_t next)
            {
                info.unk00 = next;
                info.unk4C = 1;
            }
        };

        uint32_t unk00;
        uint32_t unk04;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint32_t unk48;
        uint8_t unk4C;
        uint8_t unk4D;
        uint16_t unk4E;
        uint64_t unk50;
    };
};

// src: Havok (class name)
template <typename ELEMENT, typename INDEX, int GROWTH, typename OPERATIONS>
class hkFreeListArray {
public:
    void grow(int growth);

    hkArray<ELEMENT> m_elements;  // src: Havok
    int m_firstFree;              // src: Havok
};

// src: PC_PDB_2019 0x1417643c0
template <typename ELEMENT, typename INDEX, int GROWTH, typename OPERATIONS>
void hkFreeListArray<ELEMENT, INDEX, GROWTH, OPERATIONS>::grow(int growth)
{
    const int oldCapacity = m_elements.getSize();
    int newCapacity = oldCapacity ? oldCapacity * 2 : 1;
    if (oldCapacity + growth > newCapacity) {
        newCapacity = oldCapacity + growth;
    }
    const int numAdded = newCapacity - oldCapacity;
    m_elements.reserveExactly(newCapacity);
    m_elements.expandByUnchecked(numAdded);

    // Link the new slots into the free list, the last one onto the old head.
    const int lastIndex = newCapacity - 1;
    for (int i = oldCapacity; i <= lastIndex; ++i) {
        ELEMENT* element = &m_elements[INDEX(i).value()];
        const int next = (i < lastIndex) ? i + 1 : m_firstFree;
        new (element) ELEMENT();
        OPERATIONS::setEmpty(*element, next);
    }
    m_firstFree = oldCapacity;
}

template void hkFreeListArray<hkTaskQueue::GraphInfo, hkHandle<uint8_t, 0xFF, hkTaskQueue::GraphIdDiscriminant>, 8,
                              hkTaskQueue::GraphInfo::FreeListArrayOperations>::grow(int);
}   // namespace f4m_1417643c0

// @f4 0x1417644f0
namespace f4m_1417644f0 {
class hkTaskQueue
{
public:
    class EmptyTask
    {
    public:
        virtual void process();
    };
};

// src: PC_PDB_2019 0x1417644f0
void hkTaskQueue::EmptyTask::process()
{
}
}   // namespace f4m_1417644f0

// @f4 0x141764500
namespace f4m_141764500 {
struct PtrArray_141763db0;

struct EntryArray_141764500 {
    uint64_t* items;          
    int32_t size;             
    uint32_t sizeAndFlags;    
};

extern uint8_t DAT_14382a4d0;
void FUN_1414d7200(void*,PtrArray_141763db0*,int32_t);

void FUN_141764500(EntryArray_141764500* array, const uint64_t* value)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (PtrArray_141763db0*)array, 8);

    uint64_t* slot = &array->items[array->size];
    if (slot != 0)
        *slot = *value;
    ++array->size;
}
}   // namespace f4m_141764500

// @f4 0x141764560
namespace f4m_141764560 {
struct hkTaskQueue_GraphInfo
{
    int32_t firstFree;
    uint8_t pad04[0x48];
    uint8_t flag;
    uint8_t pad4d[3];
};

struct hkHandle_141764560
{
    uint8_t value;
};

struct hkFreeListArray_141764560
{
    hkTaskQueue_GraphInfo* elements;
    uint8_t pad08[8];
    int32_t firstFree;
};

extern "C" void FUN_1417637f0(hkTaskQueue_GraphInfo* element);

// src: PC_PDB_2019 0x141764560
void release(hkFreeListArray_141764560* owner, hkHandle_141764560 index)
{
    uint64_t offset = (uint64_t)index.value * 0x58;
    hkTaskQueue_GraphInfo* element = (hkTaskQueue_GraphInfo*)((uint8_t*)owner->elements + offset);
    FUN_1417637f0(element);
    element->firstFree = (&owner->firstFree)[0];
    (&element->flag)[0] = 1;
    owner->firstFree = (&index.value)[0];
}
}   // namespace f4m_141764560

// @f4 0x1417645a0
namespace f4m_1417645a0 {
struct Element_1417645a0 {
    uint32_t key;       
    uint8_t flag4;      
    uint8_t flag5;      
    uint8_t unk06;      
    uint8_t unk07;      
};

struct Object_1417645a0 {
    Element_1417645a0* elements;    
    uint32_t count;                 
};

void FUN_1417646c0(Object_1417645a0* array, int index);
void FUN_1417641c0(Object_1417645a0* array, int index);

void FUN_1417645a0(Object_1417645a0* array, int index)
{
    int lastIndex = (int)(array->count - 1);
    if (index == lastIndex) {
        array->count = lastIndex;
        return;
    }
    Element_1417645a0* last = &array->elements[lastIndex];
    Element_1417645a0* slot = &array->elements[index];
    uint32_t lastKey = last->key;
    uint32_t moveUp = lastKey < slot->key;
    slot->key = lastKey;
    slot->flag4 = last->flag4;
    slot->flag5 = last->flag5;
    array->count--;
    if (moveUp)
        return FUN_1417646c0(array, index);
    return FUN_1417641c0(array, index);
}
}   // namespace f4m_1417645a0

// @f4 0x141764600
namespace f4m_141764600 {
struct HashSlot_141763e10;
struct HashTable_141763e10;

extern uint8_t DAT_14382a4d0;

struct Source_141764600 {
    uint64_t unk00;    
    uint32_t unk08;    
    uint32_t index;    
};

struct Target_141764600 {
    uint32_t result;   
};
void FUN_1414d7140(HashSlot_141763e10*,void*,HashTable_141763e10*,int,int);

Target_141764600* FUN_141764600(Source_141764600* source, Target_141764600* target, int limit)
{
    uint32_t index = source->index;
    if ((int)(index & 0x3fffffff) < limit) {
        FUN_1414d7140((HashSlot_141763e10*)target, (void*)&DAT_14382a4d0, (HashTable_141763e10*)source, limit, 0x58);
        return target;
    }
    target->result = 0;
    return target;
}
}   // namespace f4m_141764600

// @f4 0x1417646c0
namespace f4m_1417646c0 {
typedef uint8_t hkUint8;
typedef uint32_t hkUint32;

class hkMemoryAllocator;

struct hkContainerHeapAllocator
{
    // hkContainerHeapAllocator::s_alloc
    static hkMemoryAllocator DAT_14382a4d0;
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elementSize);
};

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    void pushBack(const T& e)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::DAT_14382a4d0, this, sizeof(T));
        ::new (reinterpret_cast<hkPlacementNewArg*>(&m_data[m_size])) T(e);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkAlgorithm
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }
}

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    void operator=(const hkHandle& other) { m_value = other.m_value; }

    TYPE m_value;
};

class hkTaskQueue
{
public:
    struct GraphIdDiscriminant;
    typedef hkHandle<hkUint8, 255, GraphIdDiscriminant> GraphId;

    struct PrioritizedTask
    {
        bool operator<(const PrioritizedTask& other) const { return m_priorityAndTaskId < other.m_priorityAndTaskId; }

        hkUint32 m_priorityAndTaskId;
        GraphId m_graphId;
        hkUint8 m_reaminingMultiplicity;
    };
};

template<typename T>
struct hkMinHeapDefaultOperations
{
    static bool lessThan(const T& a, const T& b) { return a < b; }
};

template<typename T, typename Operations = hkMinHeapDefaultOperations<T> >
class hkMinHeap
{
public:
    void addEntry(const T& entry);
    int upHeap(int i);
    int downHeap(int i);

protected:
    int _getSmallerChild(int i) const;

public:
    hkArray<T, hkContainerHeapAllocator> m_contents;
};

// Moves the entry at i towards the root while its parent is not smaller; returns its final index.
// src: PC_PDB_2019 0x1417646c0
template<typename T, typename Operations>
int hkMinHeap<T, Operations>::upHeap(int i)
{
    int index = i;
    int parent = (index - 1) >> 1;
    while (parent >= 0 && !Operations::lessThan(m_contents[parent], m_contents[index]))
    {
        hkAlgorithm::swap(m_contents[index], m_contents[parent]);
        index = parent;
        parent = (index - 1) >> 1;
    }
    return index;
}

template int hkMinHeap<hkTaskQueue::PrioritizedTask>::upHeap(int i);
}   // namespace f4m_1417646c0

// @f4 0x1417647c0
namespace f4m_1417647c0 {
struct Object_1417647c0 {
    uint8_t unk00[0xb0];
    float unkB0;
    uint8_t unkB4[0x18];
    uint32_t unkCC;
};

extern "C" float DAT_142c4b1a8;
extern "C" float DAT_142c4b1a0;
extern "C" __m128 DAT_142dc03e0;
extern "C" float DAT_142dc44b0;
extern "C" float DAT_142c5442c;
extern "C" float DAT_142c4b7a8;

void FUN_141764850(Object_1417647c0* object, float weight, float minimum);
void FUN_141764970(Object_1417647c0* object, const void* config, float scale, float delta, int count, int flags);
void FUN_141764b90(Object_1417647c0* object, float threshold);

Object_1417647c0* FUN_1417647c0(Object_1417647c0* __restrict object)
{
    FUN_141764850(object, DAT_142c4b1a0, DAT_142c4b1a8);

    __m128 config = DAT_142dc03e0;
    FUN_141764970(object, &config, DAT_142c5442c, DAT_142dc44b0, 4, 1);

    object->unkB0 = 0.1f;
    FUN_141764b90(object, DAT_142c4b7a8);
    object->unkCC = 0;

    return object;
}
}   // namespace f4m_1417647c0

// @f4 0x141764b90
namespace f4m_141764b90 {
extern float DAT_142c7a5e0;
extern __m128 DAT_142db9e90;

struct SolverInfo
{
    char pad[0x60];
    float invValue[4];
    float refinedValue[4];
};

struct SimdFloat4
{
    __m128 value;
    SimdFloat4() {}
    SimdFloat4(float scalar) { value = _mm_shuffle_ps(_mm_load_ss(&scalar), _mm_load_ss(&scalar), 0); }
    operator __m128() const { return value; }
};

void FUN_141764b90(SolverInfo* self, float x)
{
    float inv = DAT_142c7a5e0 / x;
    SimdFloat4 v(inv);
    __m128 r = _mm_rcp_ps(v);
    _mm_store_ps(self->invValue, v);
    __m128 product = _mm_mul_ps(v, r);
    __m128 refined = _mm_sub_ps(DAT_142db9e90, product);
    __m128 result = _mm_mul_ps(refined, r);
    _mm_store_ps(self->refinedValue, result);
}
}   // namespace f4m_141764b90

// @f4 0x141764bd0
namespace f4m_141764bd0 {
struct hknpSolverInfo
{
    float m_tau;
    float m_frictionTau;
    hkSimdFloat32 m_damping;
    hkSimdFloat32 m_deltaTime;
    hkSimdFloat32 m_invDeltaTime;
    hkSimdFloat32 m_subStepDeltaTime;
    hkSimdFloat32 m_subStepInvDeltaTime;
    hkSimdFloat32 m_distanceToLinearTim;
    hkSimdFloat32 m_linearTimToDistance;
    hkSimdFloat32 m_collisionTolerance;
    hkSimdFloat32 m_unitScale;
    hkSimdFloat32 m_collisionAccuracy;
    float m_maxApproachSpeedForHighQualitySolver;
    int m_numSteps;
    float m_invNumSteps;
    int m_numMicroSteps;
    float m_invNumMicroSteps;
    float m_nominalGravityLength;
    float m_expectedDeltaTime;
    unsigned int m_stepSolveCount;
    hkVector4f m_globalAccelerationPerSubStep;
    hkVector4f m_globalAccelerationPerStep;
    hkVector4f m_integrateVelocityFactor;
    hkVector4f m_invIntegrateVelocityFactor;
    hkSimdFloat32 m_rhsFactor;
    hkSimdFloat32 m_frictionRhsFactor;
    float m_dampDivTau;
    float m_tauDivDamp;
    float m_dampDivFrictionTau;
    float m_frictionTauDivDamp;
};

struct hknpSolverStep
{
    // Flag values; the names are guesses from how init sets them.
    enum
    {
        FIRST_STEP = 1,
        LAST_STEP = 2
    };

    void init(const hknpSolverInfo& solverInfo, int iStep, int iMicroStep);

    hkPadSpu<int> m_currentStep;
    hkSimdFloat32 m_intregratePositionFactor;
    hkPadSpu<int> m_flags;
};

// src: PC_PDB_2019 0x141764bd0
void hknpSolverStep::init(const hknpSolverInfo& solverInfo, int iStep, int iMicroStep)
{
    hkSimdFloat32 step;
    step.setFromInt32(iStep);
    m_currentStep = iStep;
    m_intregratePositionFactor = solverInfo.m_integrateVelocityFactor.getComponent<0>() * step + hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    m_flags = 0;
    m_flags |= (iStep == 0 && iMicroStep == 0) ? FIRST_STEP : 0;
    m_flags |= (iStep == solverInfo.m_numSteps - 1 && iMicroStep == solverInfo.m_numMicroSteps - 1) ? LAST_STEP : 0;
}
}   // namespace f4m_141764bd0

// @f4 0x141764c50
namespace f4m_141764c50 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hknpCsUint8Writer;

struct hknpCsJacRange
{
    uint8_t unknown000[0x10];
    hknpCsJacRange* unknown010;
    uint8_t unknown018[0x8];
    uint8_t unknown020;
};

struct hknpConstraintSolver
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual hknpCsJacRange* allocateTemps(hknpCsJacRange* jacRange, hknpCsUint8Writer** writers);
};

hknpCsJacRange* FUN_141764c50(hknpConstraintSolver* object, hknpCsJacRange* jacRange, hknpCsUint8Writer** writers)
{
    uint8_t value = jacRange->unknown020;
    hknpCsJacRange* next = jacRange;
    do
    {
        next = next->unknown010;
    } while (next != NULL && next->unknown020 == value);
    return next;
}
}   // namespace f4m_141764c50

// @f4 0x141764c70
namespace f4m_141764c70 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hknpSimulationThreadContext;
struct hknpSolverStepInfo;
struct hknpSolverStep;
struct hknpSolverVelocity;
struct hknpIdxRange;

struct hknpCsJacRange
{
    uint8_t unknown000[0x10];
    const hknpCsJacRange* unknown010;
    uint8_t unknown018[0x8];
    uint8_t unknown020;
};

struct hknpConstraintSolver
{
    uint8_t unknown000[0x10];
};

const hknpCsJacRange* FUN_141764c70(hknpConstraintSolver* object, const hknpSimulationThreadContext& tl, const hknpSolverStepInfo& stepInfo, const hknpSolverStep& solverStep, const hknpCsJacRange* jacRange, hknpSolverVelocity* solverVelA, hknpSolverVelocity* solverVelB, const hknpIdxRange& motionEntryA, const hknpIdxRange& motionEntryB)
{
    uint8_t type = jacRange->unknown020;
    const hknpCsJacRange* current = jacRange;
    do
    {
        current = current->unknown010;
    } while (current != nullptr && current->unknown020 == type);
    return current;
}
}   // namespace f4m_141764c70

// @f4 0x141764c90
namespace f4m_141764c90 {
struct Node_141764c90
{
    uint64_t unk00;
    uint64_t unk08;
    Node_141764c90* next;
    uint64_t unk18;
    uint8_t key;
};

typedef void (*Callback_141764c90)(Node_141764c90* node, void* arg);

Node_141764c90* FUN_141764c90(Callback_141764c90 callback, Node_141764c90* node, void* arg)
{
    uint8_t key = node->key;

    while (node != 0)
    {
        if (callback != 0)
            callback(node, arg);

        node = node->next;
        if (node == 0 || node->key != key)
            break;
    }

    return node;
}
}   // namespace f4m_141764c90

// @f4 0x141764cf0
namespace f4m_141764cf0 {
typedef uint64_t vfunc_t(...);

uint8_t * FUN_141764cf0(vfunc_t *a1,uint8_t *a2,uint8_t *a3, uint8_t *a4,uint8_t *a5,uint8_t *a6, uint8_t *a7,uint8_t *a8,uint8_t *a9)
{
    uint8_t v1;

    v1 = a5[0x20];
    do {
        if (a1 != (vfunc_t *)0x0) {
            (*(vfunc_t *)(a1))(a2,a3,a4,a5,a6,a7,a8,a9);
        }
        a5 = *(uint8_t **)(a5 + 0x10);
    } while ((a5 != (uint8_t *)0x0) && (a5[0x20] == v1));
    return a5;
}
}   // namespace f4m_141764cf0

// @f4 0x141764db0
namespace f4m_141764db0 {
struct Object_141764db0
{
    virtual void unk00();                              
    virtual void unk08();                              
    virtual void unk10();                              
    virtual void unk18();                              
    virtual void unk20(void* objects, uint32_t count);  
};

struct ObjectPool_141764db0
{
    void* unk00;                            
    Object_141764db0* allocator;     
    int32_t count;                          
    void* objects[6];                       
};

void* FUN_141764db0(ObjectPool_141764db0* pool)
{
    int32_t count = pool->count;
    if (count > 0)
    {
        --count;
        pool->count = count;
        return pool->objects[count];
    }
    pool->allocator->unk20(pool->objects, 6);
    pool->count = 5;
    return pool->objects[5];
}
}   // namespace f4m_141764db0

// @f4 0x141764e00
namespace f4m_141764e00 {
struct CallbackOwner_141764e00 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(void* items, uint32_t count);
};

struct ItemBatch_141764e00 {
    uint64_t unk00;                          
    CallbackOwner_141764e00* owner;          
    int32_t count;                           
    uint32_t unk14;                          
    void* items[8];                          
};

void FUN_141764e00(ItemBatch_141764e00* batch, void* value)
{
    batch->items[batch->count++] = value;
    int32_t count = batch->count;
    if (count < 8)
        return;
    CallbackOwner_141764e00* owner = batch->owner;
    int32_t remaining = count - 6;
    owner->unk28(&batch->items[remaining], 6);
    batch->count = remaining;
}
}   // namespace f4m_141764e00

// @f4 0x141764e60
namespace f4m_141764e60 {
struct hkBlockStreamBase
{
    struct Block;
};

class hkBlockStreamAllocator
{
public:
    virtual void dummy00();
    virtual void dummy08();
    virtual void dummy10();
    virtual void dummy18();
    virtual void dummy20();
    virtual void blockFreeBatch(hkBlockStreamBase::Block** blocks, int nblocks);
};

// src: PC_PDB_2019 0x141764e60
class hkThreadLocalBlockStreamAllocator
{
public:
    void blockFreeBatch(hkBlockStreamBase::Block** blocks, int nblocks);

    int m_threadId;
    hkBlockStreamAllocator* m_blockStreamAllocator;
    int m_numFreeBlocks;
    hkBlockStreamBase::Block* m_freeBlocks[64];
};

void hkThreadLocalBlockStreamAllocator::blockFreeBatch(hkBlockStreamBase::Block** blocks, int nblocks)
{
    if (nblocks >= 6)
    {
        m_blockStreamAllocator->blockFreeBatch(blocks, nblocks);
        return;
    }
    int numFree = m_numFreeBlocks;
    if (numFree + nblocks >= 8)
    {
        int n = numFree > 6 ? 6 : numFree;
        numFree -= n;
        m_blockStreamAllocator->blockFreeBatch(&m_freeBlocks[numFree], n);
        m_numFreeBlocks = numFree;
    }
    for (int i = 0; i < nblocks; i++)
        m_freeBlocks[m_numFreeBlocks + i] = blocks[i];
    m_numFreeBlocks += nblocks;
}
}   // namespace f4m_141764e60

// @f4 0x141764f30
namespace f4m_141764f30 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*, int);
};


void FUN_141764f30(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        apArg1->m8->vf5(&apArg1->m18, apArg1->m10);
        apArg1->m10 = 0;
    }
}
}   // namespace f4m_141764f30
