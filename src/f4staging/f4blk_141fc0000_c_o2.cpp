// src/f4staging/f4blk_141fc0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141fcc000
namespace f4m_141fcc000 {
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

void FUN_141fcc000(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fcc000

// @f4 0x141fcc140
namespace f4m_141fcc140 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* allocate(int numBytes);
};

class hkThreadMemory
{
public:
    unsigned char m_padding00_58[0x58];
    hkMemoryAllocator* m_allocator;
};

inline void* hkMalloc(int numBytes)
{
    hkThreadMemory* threadMemory = reinterpret_cast<hkThreadMemory*>(TlsGetValue(DAT_145b02960));
    return threadMemory->m_allocator->allocate(numBytes);
}

struct hkContainerHeapAllocator;

template <typename T, typename ALLOCATOR>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray()
        : m_data(nullptr)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }
};

struct hkVector4f
{
    float m_quad[4];
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkReferencedObject()
    {
        m_memSizeAndRefCount = 0xffff0001;
    }

    void* operator new(size_t size) throw()
    {
        return hkMalloc(static_cast<int>(size));
    }

    unsigned int m_memSizeAndRefCount;
    unsigned char m_padding0C_10[0x10 - 0x0c];
};

class hkbJigglerModifierInternalState : public hkReferencedObject
{
public:
    hkbJigglerModifierInternalState()
    {
    }

    hkArray<hkVector4f, hkContainerHeapAllocator> m_currentVelocitiesWS;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_currentPositions;
    unsigned char m_padding30_38[0x38 - 0x30];
};

class hkbJigglerModifier
{
public:
    virtual hkReferencedObject* createInternalState();
};

// src: PC_PDB_2019 0x141fcc140
hkReferencedObject* hkbJigglerModifier::createInternalState()
{
    hkbJigglerModifierInternalState* state = new hkbJigglerModifierInternalState();
    return state;
}
}   // namespace f4m_141fcc140

// @f4 0x141fcc1b0
namespace f4m_141fcc1b0 {
// src: PC_PDB_2019 0x141fcc1b0

extern "C" unsigned char DAT_14382a4d0[];

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4f {
    __m128 m_quad;
};

template <typename T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void copyFrom(const hkArray& other) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < other.m_size) {
            if (m_capacityAndFlags >= 0) {
                ((hkMemoryAllocator*)DAT_14382a4d0)->bufFree(m_data, cap * (int)sizeof(T));
            }
            int bytes = other.m_size * (int)sizeof(T);
            m_data = (T*)((hkMemoryAllocator*)DAT_14382a4d0)->bufAlloc(bytes);
            m_capacityAndFlags = bytes / (int)sizeof(T);
        }
        int n = other.m_size;
        m_size = n;
        T* dst = m_data;
        const T* src = other.m_data;
        for (int i = 0; i < n; ++i) {
            dst[i].m_quad = src[i].m_quad;
        }
    }
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    unsigned short m_memSizeAndFlags;
    unsigned short m_referenceCount;
};

class hkbJigglerModifierInternalState : public hkReferencedObject {
public:
    hkArray<hkVector4f> m_currentVelocitiesWS;
    hkArray<hkVector4f> m_currentPositions;
    int m_timeStep;
    bool m_isActive;
};

class hkbJigglerModifier {
public:
    virtual void getInternalState(hkReferencedObject& internalState) const;

    unsigned char m_f08[0x68];
    hkArray<hkVector4f> m_currentVelocitiesWS;
    hkArray<hkVector4f> m_currentPositions;
    int m_timeStep;
    bool m_isActive;
};

void hkbJigglerModifier::getInternalState(hkReferencedObject& internalState) const {
    hkbJigglerModifierInternalState& dst = (hkbJigglerModifierInternalState&)internalState;
    dst.m_currentVelocitiesWS.copyFrom(m_currentVelocitiesWS);
    dst.m_currentPositions.copyFrom(m_currentPositions);
    dst.m_timeStep = m_timeStep;
    dst.m_isActive = m_isActive;
}
}   // namespace f4m_141fcc1b0

// @f4 0x141fcc320
namespace f4m_141fcc320 {
// src: PC_PDB_2019 0x141fcc320

extern "C" unsigned char DAT_14382a4d0[];

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4f {
    __m128 m_quad;
};

template <typename T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void copy(const hkArray& other) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < other.m_size) {
            hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
            if (m_capacityAndFlags >= 0) {
                alloc->bufFree(m_data, cap * (int)sizeof(T));
            }
            int bytes = other.m_size * (int)sizeof(T);
            m_data = (T*)alloc->bufAlloc(bytes);
            m_capacityAndFlags = bytes / (int)sizeof(T);
        }
        int n = other.m_size;
        m_size = n;
        T* dst = m_data;
        const T* src = other.m_data;
        for (int i = 0; i < n; ++i) {
            dst[i].m_quad = src[i].m_quad;
        }
    }
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    unsigned short m_memSizeAndRefCount;
    short m_referenceCount;
};

class hkbJigglerModifierInternalState : public hkReferencedObject {
public:
    hkArray<hkVector4f> m_f10;
    hkArray<hkVector4f> m_f20;
    int m_f30;
    unsigned char m_f34;
};

class hkbJigglerModifier {
public:
    virtual ~hkbJigglerModifier();
    virtual void setInternalState(const hkReferencedObject& state);

    unsigned char m_f08[0x68];
    hkArray<hkVector4f> m_f70;
    hkArray<hkVector4f> m_f80;
    int m_f90;
    unsigned char m_f94;
};

void hkbJigglerModifier::setInternalState(const hkReferencedObject& state) {
    const hkbJigglerModifierInternalState& s = (const hkbJigglerModifierInternalState&)state;
    m_f70.copy(s.m_f10);
    m_f80.copy(s.m_f20);
    m_f90 = s.m_f30;
    m_f94 = s.m_f34;
}
}   // namespace f4m_141fcc320

// @f4 0x141fcc4d0
namespace f4m_141fcc4d0 {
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

void FUN_141fcc4d0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fcc4d0
