// src/f4staging/f4blk_141a70000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141a7a0b0
namespace f4m_141a7a0b0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

class hkbRealVariableSequencedData
{
public:
    struct Sample
    {
        float m_time;
        float m_value;
    };
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    static __forceinline void constructWithArray(T* t, int n, const T* tcopy)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T(tcopy[i]);
    }

protected:
    // Assigns a's elements: reserve, destroy the surplus, assign the overlap, copy-construct the rest.
    // src: PC_PDB_2019 0x141a7a0b0
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<false>)
    {
        const int oldSize = m_size;
        const int newSize = a.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;
        _reserve(alloc, newSize);
        destruct(m_data + newSize, oldSize - newSize);
        copy(m_data, a.m_data, copiedSize);
        constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
        m_size = newSize;
        return *this;
    }

public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template hkArrayBase<hkbRealVariableSequencedData::Sample>& hkArrayBase<hkbRealVariableSequencedData::Sample>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkbRealVariableSequencedData::Sample>& a, hkTrait::TraitBool<false>);
}   // namespace f4m_141a7a0b0

// @f4 0x141a7a190
namespace f4m_141a7a190 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int32_t numBytes) = 0;
    virtual void blockFree(void* p, int32_t numBytes) = 0;
    virtual void* bufAlloc(int32_t& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int32_t numBytes) = 0;
};

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<true>);
};

class hkbEventSequencedData {
public:
    struct SequencedEvent {
        int32_t m_id;
        void* m_payload;
        void* m_sender;
        float m_time;
        __forceinline SequencedEvent(const SequencedEvent& other)
            : m_id(other.m_id)
            , m_payload(other.m_payload)
            , m_sender(other.m_sender)
            , m_time(other.m_time)
        {}
    };
};

// src: PC_PDB_2019 0x141a7a190
template <>
hkArrayBase<hkbEventSequencedData::SequencedEvent>&
hkArrayBase<hkbEventSequencedData::SequencedEvent>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hkbEventSequencedData::SequencedEvent>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hkbEventSequencedData::SequencedEvent));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace f4m_141a7a190

// @f4 0x141a7a3c0
namespace f4m_141a7a3c0 {
extern void* (__stdcall *DAT_142c175d0)(unsigned long index);   // TlsGetValue import slot
extern unsigned long DAT_145b02960;     // hkMemoryRouter TLS index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)DAT_142c175d0(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }
    char pad00[0x58];
    hkMemoryAllocator* m_heap;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    static void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes); }
    static void operator delete(void*) {}
    unsigned int m_memSizeAndRefCount;
};

template <class T>
struct hkArray
{
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbSequenceInternalState : public hkReferencedObject
{
public:
    hkArray<int> m_nextEvents;      // 0x10
    hkArray<int> m_nextReals;       // 0x20
    hkArray<int> m_nextBools;       // 0x30
    hkArray<int> m_nextInts;        // 0x40
    char pad50[8];
};

class hkbModifier : public hkReferencedObject
{
public:
    virtual hkReferencedObject* createInternalState();
    char pad[0x60 - 0x10];
};

class hkbSequence : public hkbModifier
{
public:
    virtual hkReferencedObject* createInternalState();
    char data[0x100 - 0x60];
};

// src: PC_PDB_2019 0x141a7a3c0
hkReferencedObject* hkbSequence::createInternalState()
{
    return new hkbSequenceInternalState();
}
}   // namespace f4m_141a7a3c0

// @f4 0x141a7a450
namespace f4m_141a7a450 {
class hkbSequenceInternalState : public hkReferencedObject
{
public:
    hkArray<int> m_nextSampleEvents;
    hkArray<int> m_nextSampleReals;
    hkArray<int> m_nextSampleBools;
    hkArray<int> m_nextSampleInts;
    hkReal m_time;
    hkBool m_isEnabled;
};

class hkbSequence : public hkReferencedObject
{
public:
    virtual void getInternalState(hkReferencedObject& internalStateOut) const;

    hkUint8 m_modifierAndSequencedData[0xb8 - 0x10];
    hkArray<int> m_nextSampleEvents;
    hkArray<int> m_nextSampleReals;
    hkArray<int> m_nextSampleBools;
    hkArray<int> m_nextSampleInts;
    hkReal m_time;
    hkBool m_isEnabled;
};

// src: PC_PDB_2019 0x141a7a450
void hkbSequence::getInternalState(hkReferencedObject& internalStateOut) const
{
    hkbSequenceInternalState& internalState = static_cast<hkbSequenceInternalState&>(internalStateOut);
    internalState.m_nextSampleEvents = m_nextSampleEvents;
    internalState.m_nextSampleReals = m_nextSampleReals;
    internalState.m_nextSampleBools = m_nextSampleBools;
    internalState.m_nextSampleInts = m_nextSampleInts;
    internalState.m_time = m_time;
    internalState.m_isEnabled = m_isEnabled;
}
}   // namespace f4m_141a7a450

// @f4 0x141a7a710
namespace f4m_141a7a710 {
// The container allocator is reached through its placeholder address; its vtable slots hold bufAlloc and bufFree.
extern unsigned __int64 DAT_14382a4d0;

typedef void(__cdecl* BufFreeFn)(void*, void*, int);
typedef void*(__cdecl* BufAllocFn)(void*, int&);

struct SampleArray : hkArray<int>
{
    using hkArrayBase<int>::m_data;
    using hkArrayBase<int>::m_size;
    using hkArrayBase<int>::m_capacityAndFlags;
};

struct hkbSequenceInternalState : hkReferencedObject // src: PDB 1.10.155
{
    SampleArray m_nextSampleEvents; // 0x10
    SampleArray m_nextSampleReals;  // 0x20
    SampleArray m_nextSampleBools;  // 0x30
    SampleArray m_nextSampleInts;   // 0x40
    float m_time;                   // 0x50
    hkBool m_isEnabled;             // 0x54
};

struct hkbSequence : hkReferencedObject // src: PDB 1.10.155
{
    char m_reserved[0xa8];          // 0x10 .. 0xb8
    SampleArray m_nextSampleEvents; // 0xb8
    SampleArray m_nextSampleReals;  // 0xc8
    SampleArray m_nextSampleBools;  // 0xd8
    SampleArray m_nextSampleInts;   // 0xe8
    float m_time;                   // 0xf8
    hkBool m_isEnabled;             // 0xfc

    // src: PC_PDB_2019 0x141a7a710
    virtual void setInternalState(const hkReferencedObject& internalStateIn);
};

void hkbSequence::setInternalState(const hkReferencedObject& internalStateIn)
{
    const hkbSequenceInternalState& state = static_cast<const hkbSequenceInternalState&>(internalStateIn);

    if ((m_nextSampleEvents.m_capacityAndFlags & hkArrayBase<int>::CAPACITY_MASK) < state.m_nextSampleEvents.m_size)
    {
        if (m_nextSampleEvents.m_capacityAndFlags >= 0)
        {
            BufFreeFn freeFn = (BufFreeFn)((unsigned __int64*)*(unsigned __int64*)&DAT_14382a4d0)[4];
            freeFn((void*)&DAT_14382a4d0, m_nextSampleEvents.m_data,
                   (m_nextSampleEvents.m_capacityAndFlags & hkArrayBase<int>::CAPACITY_MASK) * 4);
        }
        int bytes = state.m_nextSampleEvents.m_size * 4;
        m_nextSampleEvents.m_data = static_cast<int*>(
            ((BufAllocFn)((unsigned __int64*)*(unsigned __int64*)&DAT_14382a4d0)[3])((void*)&DAT_14382a4d0, bytes));
        m_nextSampleEvents.m_capacityAndFlags = bytes / 4;
    }
    int n1 = state.m_nextSampleEvents.m_size;
    m_nextSampleEvents.m_size = n1;
    {
        int* dst = m_nextSampleEvents.m_data;
        const int* src = state.m_nextSampleEvents.m_data;
        for (int i = 0; i < n1; ++i)
            dst[i] = src[i];
    }

    if ((m_nextSampleReals.m_capacityAndFlags & hkArrayBase<int>::CAPACITY_MASK) < state.m_nextSampleReals.m_size)
    {
        if (m_nextSampleReals.m_capacityAndFlags >= 0)
        {
            BufFreeFn freeFn = (BufFreeFn)((unsigned __int64*)*(unsigned __int64*)&DAT_14382a4d0)[4];
            freeFn((void*)&DAT_14382a4d0, m_nextSampleReals.m_data,
                   (m_nextSampleReals.m_capacityAndFlags & hkArrayBase<int>::CAPACITY_MASK) * 4);
        }
        int bytes = state.m_nextSampleReals.m_size * 4;
        m_nextSampleReals.m_data = static_cast<int*>(
            ((BufAllocFn)((unsigned __int64*)*(unsigned __int64*)&DAT_14382a4d0)[3])((void*)&DAT_14382a4d0, bytes));
        m_nextSampleReals.m_capacityAndFlags = bytes / 4;
    }
    int n2 = state.m_nextSampleReals.m_size;
    m_nextSampleReals.m_size = n2;
    {
        int* dst = m_nextSampleReals.m_data;
        const int* src = state.m_nextSampleReals.m_data;
        for (int i = 0; i < n2; ++i)
            dst[i] = src[i];
    }

    if ((m_nextSampleBools.m_capacityAndFlags & hkArrayBase<int>::CAPACITY_MASK) < state.m_nextSampleBools.m_size)
    {
        if (m_nextSampleBools.m_capacityAndFlags >= 0)
        {
            BufFreeFn freeFn = (BufFreeFn)((unsigned __int64*)*(unsigned __int64*)&DAT_14382a4d0)[4];
            freeFn((void*)&DAT_14382a4d0, m_nextSampleBools.m_data,
                   (m_nextSampleBools.m_capacityAndFlags & hkArrayBase<int>::CAPACITY_MASK) * 4);
        }
        int bytes = state.m_nextSampleBools.m_size * 4;
        m_nextSampleBools.m_data = static_cast<int*>(
            ((BufAllocFn)((unsigned __int64*)*(unsigned __int64*)&DAT_14382a4d0)[3])((void*)&DAT_14382a4d0, bytes));
        m_nextSampleBools.m_capacityAndFlags = bytes / 4;
    }
    int n3 = state.m_nextSampleBools.m_size;
    m_nextSampleBools.m_size = n3;
    {
        int* dst = m_nextSampleBools.m_data;
        const int* src = state.m_nextSampleBools.m_data;
        for (int i = 0; i < n3; ++i)
            dst[i] = src[i];
    }

    if ((m_nextSampleInts.m_capacityAndFlags & hkArrayBase<int>::CAPACITY_MASK) < state.m_nextSampleInts.m_size)
    {
        if (m_nextSampleInts.m_capacityAndFlags >= 0)
        {
            BufFreeFn freeFn = (BufFreeFn)((unsigned __int64*)*(unsigned __int64*)&DAT_14382a4d0)[4];
            freeFn((void*)&DAT_14382a4d0, m_nextSampleInts.m_data,
                   (m_nextSampleInts.m_capacityAndFlags & hkArrayBase<int>::CAPACITY_MASK) * 4);
        }
        int bytes = state.m_nextSampleInts.m_size * 4;
        m_nextSampleInts.m_data = static_cast<int*>(
            ((BufAllocFn)((unsigned __int64*)*(unsigned __int64*)&DAT_14382a4d0)[3])((void*)&DAT_14382a4d0, bytes));
        m_nextSampleInts.m_capacityAndFlags = bytes / 4;
    }
    int n4 = state.m_nextSampleInts.m_size;
    m_nextSampleInts.m_size = n4;
    {
        int* dst = m_nextSampleInts.m_data;
        const int* src = state.m_nextSampleInts.m_data;
        for (int i = 0; i < n4; ++i)
            dst[i] = src[i];
    }

    m_time = state.m_time;
    m_isEnabled = state.m_isEnabled;
}
}   // namespace f4m_141a7a710

// @f4 0x141a7ab50
namespace f4m_141a7ab50 {
// src: PC_PDB_2019 0x141a7ab50

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
};

class hkMemoryRouter {
public:
    char m_pad[0x58];
    hkMemoryAllocator* m_heap;
};

class hkbSequenceInternalState {
public:
    static void* operator new(unsigned __int64 nbytes);
};

void* hkbSequenceInternalState::operator new(unsigned __int64 nbytes) {
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    return router->m_heap->blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141a7ab50

// @f4 0x141a7ab80
namespace f4m_141a7ab80 {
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

void FUN_141a7ab80(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a7ab80

// @f4 0x141a7abd0
namespace f4m_141a7abd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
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
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t pad0c;
};
class hkbSequenceInternalState : public hkReferencedObject {
public:
    virtual ~hkbSequenceInternalState();
    uint8_t m_state[0x48];
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSizeAndFlags == 0xffff ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
    }
    void* FUN_1418c5c40(unsigned int flags);   // scalar deleting destructor (unnamed)
};

// unnamed scalar deleting destructor of hkbSequenceInternalState (sizeof == 0x58)
void* hkbSequenceInternalState::FUN_1418c5c40(unsigned int flags) {
    this->hkbSequenceInternalState::~hkbSequenceInternalState();
    if (flags & 1)
        hkbSequenceInternalState::operator delete(this, sizeof(hkbSequenceInternalState));
    return this;
}
}   // namespace f4m_141a7abd0

// @f4 0x141a7ac90
namespace f4m_141a7ac90 {
struct hkpConstraintQueryParameters
{
    float m_subStepDeltaTime;
    float m_frameDeltaTime;
    float m_invSubStepDeltaTime;
    float m_invFrameDeltaTime;
    float m_invMicroStepDeltaTime;
};

struct hkpMotorSolverInput
{
    float m_effMass;
    const hkpConstraintQueryParameters* m_stepInfo;
    unsigned int m_solverFlags;
    float m_lastResults;
    float m_positionError;
    float m_deltaTarget;
};

struct hkpMotorSolverOutput
{
    float m_targetPosition;
    float m_targetVelocity;
    float m_maxForce;
    float m_minForce;
    float m_tau;
    float m_damping;
};

struct hkpConstraintMotor
{
    enum Type
    {
        TYPE_POSITION = 1,
        TYPE_VELOCITY,
        TYPE_SPRING_DAMPER,
        TYPE_CALLBACK
    };

    const void* m_vtable;
    unsigned int m_memSizeAndRefCount;
    unsigned int m_basePadding;
    signed char m_type;
    unsigned int m_motorPadding;
    float m_minForce;
    float m_maxForce;
};

struct hkpPositionConstraintMotor : hkpConstraintMotor
{
    float m_tau;
    float m_damping;
    float m_proportionalRecoveryVelocity;
    float m_constantRecoveryVelocity;
};

struct hkpVelocityConstraintMotor : hkpConstraintMotor
{
    float m_tau;
    float m_velocityTarget;
    bool m_useVelocityTargetFromConstraint;
};

struct hkpSpringDamperConstraintMotor : hkpConstraintMotor
{
    float m_springConstant;
    float m_springDamping;
};

struct hkpCallbackConstraintMotor : hkpConstraintMotor
{
    void (*m_callback)(const hkpConstraintMotor*, const hkpMotorSolverInput*, hkpMotorSolverOutput*);
};

// src: PC_PDB_2019 0x141a7ac90
extern "C" void hkCalcMotorData(const hkpConstraintMotor* someMotor,
    const hkpMotorSolverInput* input, hkpMotorSolverOutput* output)
{
    float targetPosition;
    float targetVelocity;
    float minForce;
    float maxForce;
    float tau;
    float damping;

    switch (someMotor->m_type)
    {
    case hkpConstraintMotor::TYPE_POSITION:
    {
        const hkpPositionConstraintMotor& motor = *static_cast<const hkpPositionConstraintMotor*>(someMotor);
        const float deltaTarget = input->m_deltaTarget;
        const hkpConstraintQueryParameters& step = *input->m_stepInfo;
        float recovery = deltaTarget * motor.m_proportionalRecoveryVelocity * step.m_invFrameDeltaTime;
        float limit = step.m_invFrameDeltaTime * motor.m_constantRecoveryVelocity;
        const float remaining = deltaTarget - recovery;
        if (hkMath::fabs(remaining) > limit)
        {
            recovery += (remaining > 0.0f) ? limit : -limit;
        }
        else
        {
            recovery = deltaTarget;
        }

        targetPosition = input->m_lastResults;
        const float tp = targetPosition;
        const float distance = hkMath::fabs(deltaTarget);
        const float upper = distance - tp;
        const float lower = -distance - tp;
        targetVelocity = (hkMath::clamp(recovery, lower, upper) + input->m_positionError)
            * step.m_invMicroStepDeltaTime;
        damping = motor.m_damping;
        maxForce = motor.m_maxForce;
        minForce = -maxForce;
        tau = motor.m_tau;
        break;
    }
    case hkpConstraintMotor::TYPE_VELOCITY:
    {
        const hkpVelocityConstraintMotor& motor = *static_cast<const hkpVelocityConstraintMotor*>(someMotor);
        if (motor.m_useVelocityTargetFromConstraint)
            targetVelocity = (input->m_deltaTarget + input->m_positionError) * input->m_stepInfo->m_invMicroStepDeltaTime;
        else
            targetVelocity = motor.m_velocityTarget;

        tau = motor.m_tau;
        targetPosition = input->m_lastResults;
        maxForce = motor.m_maxForce;
        damping = motor.m_tau;
        minForce = motor.m_minForce;
        break;
    }
    case hkpConstraintMotor::TYPE_SPRING_DAMPER:
    {
        const hkpSpringDamperConstraintMotor& motor = *static_cast<const hkpSpringDamperConstraintMotor*>(someMotor);
        const float invMass = 1.0f / input->m_effMass;
        const float timeStep = input->m_stepInfo->m_subStepDeltaTime;
        targetPosition = input->m_deltaTarget + input->m_positionError;
        targetVelocity = 0.0f;
        tau = hkMath::clamp(timeStep * motor.m_springConstant * timeStep * invMass, 0.0f, 1.0f);
        damping = hkMath::clamp(timeStep * motor.m_springDamping * invMass, 0.0f, 1.0f);
        maxForce = motor.m_maxForce;
        minForce = motor.m_minForce;
        break;
    }
    case hkpConstraintMotor::TYPE_CALLBACK:
        static_cast<const hkpCallbackConstraintMotor*>(someMotor)->m_callback(someMotor, input, output);
        return;
    default:
        return;
    }

    output->m_targetVelocity = targetVelocity;
    output->m_targetPosition = targetPosition;
    output->m_maxForce = maxForce;
    output->m_minForce = minForce;
    output->m_tau = tau;
    output->m_damping = damping;
}
}   // namespace f4m_141a7ac90
