// src/f4staging/f4blk_141fc0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fcb0b0
namespace f4m_141fcb0b0 {
extern uint32_t DAT_145b02960;
extern uint8_t DAT_142e4e478;
extern void* DAT_142c175d0;

struct ThreadData_141fcb0b0
{
    uint64_t unk00[11];
    void* allocator;
};

struct AllocatorVtable_141fcb0b0
{
    void* unk00;
    void* (*allocate)(void* allocator, uint32_t size);
};

struct State_141fcb0b0
{
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
};

void* FUN_141fcb0b0()
{
    uint32_t tlsIndex = DAT_145b02960;
    void* tls = ((void* (*)(uint32_t))DAT_142c175d0)(tlsIndex);
    ThreadData_141fcb0b0* threadData = (ThreadData_141fcb0b0*)tls;
    AllocatorVtable_141fcb0b0* vtable = *(AllocatorVtable_141fcb0b0**)threadData->allocator;
    void* memory = vtable->allocate(threadData->allocator, 0x50);
    if (memory != 0) {
        State_141fcb0b0* state = (State_141fcb0b0*)memory;
        state->unk08 = 0xffff0001;
        state->vtable = &DAT_142e4e478;
        return memory;
    }
    return memory;
}
}   // namespace f4m_141fcb0b0

// @f4 0x141fcb100
namespace f4m_141fcb100 {
struct Source
{
    uint8_t unknown000[0x6c];
    uint32_t unknown06c;
    uint8_t unknown070[0x10];
    __m128 unknown080;
    __m128 unknown090;
    __m128 unknown0a0;
    uint32_t unknown0b0;
    uint32_t unknown0b4;
};

struct Destination
{
    uint8_t unknown000[0x10];
    __m128 unknown010;
    __m128 unknown020;
    __m128 unknown030;
    uint32_t unknown040;
    uint32_t unknown044;
    uint32_t unknown048;
};

void FUN_141fcb100(const Source* source, Destination* destination)
{
    destination->unknown010 = source->unknown080;
    destination->unknown020 = source->unknown090;
    destination->unknown030 = source->unknown0a0;
    destination->unknown040 = source->unknown06c;
    destination->unknown044 = source->unknown0b0;
    destination->unknown048 = source->unknown0b4;
}
}   // namespace f4m_141fcb100

// @f4 0x141fcb140
namespace f4m_141fcb140 {
struct SourceData_141fcb140
{
    uint8_t unk00[0x10];       
    uint8_t block10[0x10];     
    uint8_t block20[0x10];     
    uint8_t block30[0x10];     
    uint32_t value40;          
    uint32_t value44;          
    uint32_t value48;          
};

struct DestData_141fcb140
{
    uint8_t unk00[0x6c];       
    uint32_t value6c;          
    uint8_t unk70[0x10];       
    uint8_t block80[0x10];     
    uint8_t block90[0x10];     
    uint8_t blockA0[0x10];     
    uint32_t valueB0;          
    uint32_t valueB4;          
};

void FUN_141fcb140(DestData_141fcb140* dest, const SourceData_141fcb140* src)
{
    __m128 a = *(__m128*)src->block10;
    *(__m128*)dest->block80 = a;
    __m128 b = *(__m128*)src->block20;
    *(__m128*)dest->block90 = b;
    __m128 c = *(__m128*)src->block30;
    *(__m128*)dest->blockA0 = c;
    dest->value6c = src->value40;
    dest->valueB0 = src->value44;
    dest->valueB4 = src->value48;
}
}   // namespace f4m_141fcb140

// @f4 0x141fcb180
namespace f4m_141fcb180 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e4e478[];

Object* FUN_141fcb180(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e4e478;
    return apArg1;
}
}   // namespace f4m_141fcb180

// @f4 0x141fcb1a0
namespace f4m_141fcb1a0 {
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

void FUN_141fcb1a0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fcb1a0

// @f4 0x141fcb1d0
namespace f4m_141fcb1d0 {
// src: PC_PDB_2019 0x141fcb1d0

struct hkVector4f {
    __m128 m_quad;

    void operator=(const hkVector4f& a) {
        m_quad = a.m_quad;
    }
    void setSub(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_sub_ps(a.m_quad, b.m_quad);
    }
    void add(const hkVector4f& a) {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }
    void addMul(const hkVector4f& a, float s) {
        __m128 vs = _mm_set1_ps(s);
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, vs));
    }
    void setMul(float s, const hkVector4f& a) {
        __m128 vs = _mm_set1_ps(s);
        m_quad = _mm_mul_ps(vs, a.m_quad);
    }
};

typedef uint8_t hkBool;

class hkbModifier {
public:
    uint8_t pad[0x58];
};

class hkbDampingModifier : public hkbModifier {
public:
    float m_kP;
    float m_kI;
    float m_kD;
    hkBool m_enableScalarDamping;
    hkBool m_enableVectorDamping;
    float m_rawValue;
    float m_dampedValue;
    hkVector4f m_rawVector;
    hkVector4f m_dampedVector;
    hkVector4f m_vecErrorSum;
    hkVector4f m_vecPreviousError;
    float m_errorSum;
    float m_previousError;
    uint32_t pad2[2];
};

class hkbDampingModifierUtils {
public:
    static void modifyInternal(hkbDampingModifier& mod);
};

void hkbDampingModifierUtils::modifyInternal(hkbDampingModifier& mod) {
    if (mod.m_enableScalarDamping) {
        float error = mod.m_rawValue - mod.m_dampedValue;
        float errorSum = mod.m_errorSum + error;
        mod.m_errorSum = errorSum;
        float errorDiff = error - mod.m_previousError;
        mod.m_dampedValue += (mod.m_kI * errorSum) + (mod.m_kP * error) + (mod.m_kD * errorDiff);
        mod.m_previousError = error;
    }

    if (mod.m_enableVectorDamping) {
        hkVector4f error;
        error.setSub(mod.m_rawVector, mod.m_dampedVector);
        mod.m_vecErrorSum.add(error);
        hkVector4f errorDiff;
        errorDiff.setSub(error, mod.m_vecPreviousError);
        hkVector4f iTerm;
        iTerm.setMul(mod.m_kI, mod.m_vecErrorSum);
        hkVector4f dTerm;
        dTerm.setMul(mod.m_kD, errorDiff);
        mod.m_dampedVector.addMul(error, mod.m_kP);
        mod.m_dampedVector.add(iTerm);
        mod.m_dampedVector.add(dTerm);
        mod.m_vecPreviousError = error;
    }
}
}   // namespace f4m_141fcb1d0

// @f4 0x141fcb2a0
namespace f4m_141fcb2a0 {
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

class hkbDelayedModifierInternalState : public hkReferencedObject
{
public:
    hkbDelayedModifierInternalState()
    {
    }

    unsigned char m_padding10_18[0x18 - 0x10];
};

class hkbDelayedModifier
{
public:
    virtual hkReferencedObject* createInternalState();
};

// src: PC_PDB_2019 0x141fcb2a0
hkReferencedObject* hkbDelayedModifier::createInternalState()
{
    hkbDelayedModifierInternalState* state = new hkbDelayedModifierInternalState();
    return state;
}
}   // namespace f4m_141fcb2a0

// @f4 0x141fcb2f0
namespace f4m_141fcb2f0 {
struct Source_141fcb2f0
{
    uint8_t unk00[0x68];   
    uint32_t value;        
    uint8_t flag;          
};

struct Dest_141fcb2f0
{
    uint8_t unk00[0x10];   
    uint32_t value;        
    uint8_t flag;          
};

void FUN_141fcb2f0(const Source_141fcb2f0* source, Dest_141fcb2f0* dest)
{
    dest->value = source->value;
    dest->flag = source->flag;
}
}   // namespace f4m_141fcb2f0

// @f4 0x141fcb310
namespace f4m_141fcb310 {
struct Source_141fcb310
{
    uint8_t unk00[0x10];
    uint32_t value;      
    uint8_t flag;        
};

struct Dest_141fcb310
{
    uint8_t unk00[0x68];
    uint32_t value;      
    uint8_t flag;        
};

void FUN_141fcb310(Dest_141fcb310* dest, const Source_141fcb310* source)
{
    dest->value = source->value;
    dest->flag = source->flag;
}
}   // namespace f4m_141fcb310

// @f4 0x141fcb320
namespace f4m_141fcb320 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e4e788[];

Object* FUN_141fcb320(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e4e788;
    return apArg1;
}
}   // namespace f4m_141fcb320

// @f4 0x141fcb340
namespace f4m_141fcb340 {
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

void FUN_141fcb340(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fcb340

// @f4 0x141fcb370
namespace f4m_141fcb370 {
// src: PC_PDB_2019 0x141fcb370

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

struct hkMemoryRouter {
    unsigned char m_pad[0x58];
    hkMemoryAllocator* m_heap;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    unsigned int m_memSizeAndRefCount;

    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001u) {}
};

class hkbDetectCloseToGroundModifierInternalState : public hkReferencedObject {
public:
    unsigned char m_pad[0x08];

    static void* operator new(std::size_t size) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        return router->m_heap->blockAlloc(static_cast<int>(size));
    }

    hkbDetectCloseToGroundModifierInternalState() : hkReferencedObject() {}
    virtual ~hkbDetectCloseToGroundModifierInternalState();
};

class hkbDetectCloseToGroundModifier {
public:
    virtual hkReferencedObject* createInternalState();
};

hkReferencedObject* hkbDetectCloseToGroundModifier::createInternalState() {
    return new hkbDetectCloseToGroundModifierInternalState();
}
}   // namespace f4m_141fcb370

// @f4 0x141fcb3c0
namespace f4m_141fcb3c0 {
// hkbDetectCloseToGroundModifier, virtual slot 17: copies the modifier's
// one-byte setting at +0x78 into the output record's byte at +0x10.
struct hkbDetectCloseToGroundModifierOutput
{
    char pad00[0x10];
    unsigned char value;
};

struct hkbDetectCloseToGroundModifier
{
    char pad00[0x78];
    unsigned char value;

    void FUN_141fcb3c0(hkbDetectCloseToGroundModifierOutput* out) const;
};

void hkbDetectCloseToGroundModifier::FUN_141fcb3c0(hkbDetectCloseToGroundModifierOutput* out) const
{
    out->value = value;
}
}   // namespace f4m_141fcb3c0

// @f4 0x141fcb3d0
namespace f4m_141fcb3d0 {
// hkbDetectCloseToGroundModifier: loads the modifier's one-byte setting at 0x78 from the record's byte at +0x10.
struct hkbDetectCloseToGroundModifierRecord
{
    char pad00[0x10];
    unsigned char value;
};

struct hkbDetectCloseToGroundModifier
{
    char pad00[0x78];
    unsigned char value;

    void FUN_141fcb3d0(const hkbDetectCloseToGroundModifierRecord* in);
};

void hkbDetectCloseToGroundModifier::FUN_141fcb3d0(const hkbDetectCloseToGroundModifierRecord* in)
{
    value = in->value;
}
}   // namespace f4m_141fcb3d0

// @f4 0x141fcb3e0
namespace f4m_141fcb3e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e4ed40[];

Object* FUN_141fcb3e0(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e4ed40;
    return apArg1;
}
}   // namespace f4m_141fcb3e0

// @f4 0x141fcb400
namespace f4m_141fcb400 {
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

void FUN_141fcb400(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fcb400

// @f4 0x141fcb430
namespace f4m_141fcb430 {
// src: PC_PDB_2019 0x141fcb430 hkbDockingGeneratorInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
class hkMemoryAllocator {
public:
  virtual void v0();
  virtual void* blockAlloc(int numBytes);
};
class hkbDockingGeneratorInternalState {
public:
  virtual ~hkbDockingGeneratorInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbDockingGeneratorInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbDockingGeneratorInternalState* FUN_141fcb430()
{
  char* tls = (char*)TlsGetValue(DAT_145b02960);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x20);
  hkbDockingGeneratorInternalState* r = 0;
  if (p) r = new (p) hkbDockingGeneratorInternalState();
  return r;
}
}   // namespace f4m_141fcb430

// @f4 0x141fcb480
namespace f4m_141fcb480 {
void FUN_141fcb480(int64_t argument1,int64_t argument2)
{
  *(uint32_t *)(argument2 + 0x10) = *(uint32_t *)(argument1 + 200);
  *(uint32_t *)(argument2 + 0x14) = *(uint32_t *)(argument1 + 0xcc);
  *(uint32_t *)(argument2 + 0x18) = *(uint32_t *)(argument1 + 0xd0);
  *(uint32_t *)(argument2 + 0x1c) = *(uint32_t *)(argument1 + 0xd4);
  return;
}
}   // namespace f4m_141fcb480

// @f4 0x141fcb4b0
namespace f4m_141fcb4b0 {
void FUN_141fcb4b0(int64_t argument1,int64_t argument2)
{
  *(uint32_t *)(argument1 + 200) = *(uint32_t *)(argument2 + 0x10);
  *(uint32_t *)(argument1 + 0xcc) = *(uint32_t *)(argument2 + 0x14);
  *(uint32_t *)(argument1 + 0xd0) = *(uint32_t *)(argument2 + 0x18);
  *(uint32_t *)(argument1 + 0xd4) = *(uint32_t *)(argument2 + 0x1c);
  return;
}
}   // namespace f4m_141fcb4b0

// @f4 0x141fcb4e0
namespace f4m_141fcb4e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e4f518[];

Object* FUN_141fcb4e0(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e4f518;
    return apArg1;
}
}   // namespace f4m_141fcb4e0

// @f4 0x141fcb500
namespace f4m_141fcb500 {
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

void FUN_141fcb500(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fcb500

// @f4 0x141fcb530
namespace f4m_141fcb530 {
extern unsigned long DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int size) = 0;
};
struct hkMemoryRouter {
    char stackAndTemp[0x58];
    hkMemoryAllocator* heap;
};
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    unsigned short referenceCount, memSizeAndFlags;
    hkReferencedObject() : referenceCount(1), memSizeAndFlags(0xffff) {}
};
class hkbEvaluateExpressionModifierInternalState : public hkReferencedObject {
public:
    virtual ~hkbEvaluateExpressionModifierInternalState();
    static void* operator new(size_t size) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        return router->heap->blockAlloc(static_cast<int>(size));
    }
    struct ExpressionArray {
        void* data;
        int size;
        unsigned capacityAndFlags;
        ExpressionArray() : data(0), size(0), capacityAndFlags(0x80000000) {}
    } expressions;
};
class hkbEvaluateExpressionModifier {
public:
    virtual hkReferencedObject* createInternalState();
};
// src: PC_PDB_2019 0x141fcb530
hkReferencedObject* hkbEvaluateExpressionModifier::createInternalState() {
    return new hkbEvaluateExpressionModifierInternalState;
}
}   // namespace f4m_141fcb530

// @f4 0x141fcb590
namespace f4m_141fcb590 {
struct Elem16 { unsigned short v; };
// stand-in: internal state with one array of 16-bit values
class hkbInternalStateU16 : public hkReferencedObject {
public:
    hkArray<Elem16> m_values;
};
// stand-in: modifier with one array of 16-bit values
class hkbModifierU16 : public hkReferencedObject {
public:
    char pad[0x68 - sizeof(hkReferencedObject)];
    hkArray<Elem16> m_values;
    virtual void getInternalState(hkReferencedObject& internalStateOut) const;
};

// src: PC_PDB_2019 0x141fcb590
void hkbModifierU16::getInternalState(hkReferencedObject& internalStateOut) const
{
    hkbInternalStateU16& state = static_cast<hkbInternalStateU16&>(internalStateOut);
    state.m_values = m_values;
}
}   // namespace f4m_141fcb590

// @f4 0x141fcb670
namespace f4m_141fcb670 {
class hkMemoryAllocator;

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

    template <typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    template <typename T>
    static void constructWithArray(T* t, int n, const T* tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            new (&t[i]) T(tcopy[i]);
        }
    }
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline hkArray& operator=(const hkArray& a)
    {
        _copyFromArray(Allocator::get(this), a);
        return *this;
    }

    __forceinline void _copyFromArray(hkMemoryAllocator& alloc, const hkArray& a)
    {
        int oldSize = m_size;
        int size = a.getSize();
        int copiedSize = size > oldSize ? oldSize : size;
        if (getCapacity() < size)
        {
            int capacity2 = 2 * getCapacity();
            hkArrayUtil::_reserve(alloc, this, size < capacity2 ? capacity2 : size, sizeof(T));
        }
        hkArrayUtil::copy(m_data, a.m_data, copiedSize);
        hkArrayUtil::constructWithArray(m_data + copiedSize, size - copiedSize, a.m_data + copiedSize);
        m_size = size;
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
    unsigned int m_memSizeAndRefCount;   // 08
};

class hkbVariableBindingSet;
class hkbBindable;
class hkbNodeInfo;
class hkbExpressionDataArray;
class hkbCompiledExpressionSet;

// src: Havok (hkbBindable)
class hkbBindable : public hkReferencedObject
{
public:
    hkbVariableBindingSet* m_variableBindingSet;   // 10
    hkArray<hkbBindable*> m_cachedBindables;       // 18
    bool m_areBindablesCached;                     // 28
    bool m_hasEnableChanged;                       // 29
};

// src: Havok (hkbNode)
class hkbNode : public hkbBindable
{
public:
    unsigned __int64 m_userData;   // 30
    const char* m_name;            // 38
    short m_id;                    // 40
    char m_cloneState;             // 42
    char m_type;                   // 43
    hkbNodeInfo* m_nodeInfo;       // 48
};

// src: Havok (hkbModifier)
class hkbModifier : public hkbNode
{
public:
    bool m_enable;                 // 50
    bool m_padModifier[3];         // 51
};

// src: Havok (hkbEvaluateExpressionModifier)
class hkbEvaluateExpressionModifier : public hkbModifier
{
public:
    struct InternalExpressionData
    {
        char m_raisedEvent;
        char m_wasTrueInPreviousFrame;
    };

    virtual void setInternalState(const hkReferencedObject& internalStateIn);

    hkbExpressionDataArray* m_expressions;                      // 58
    hkbCompiledExpressionSet* m_compiledExpressionSet;          // 60
    hkArray<InternalExpressionData> m_internalExpressionsData;  // 68
};

// src: Havok (hkbEvaluateExpressionModifierInternalState)
class hkbEvaluateExpressionModifierInternalState : public hkReferencedObject
{
public:
    hkArray<hkbEvaluateExpressionModifier::InternalExpressionData> m_internalExpressionsData;   // 10
};

// src: PC_PDB_2019 0x141fcb670
void hkbEvaluateExpressionModifier::setInternalState(const hkReferencedObject& internalStateIn)
{
    const hkbEvaluateExpressionModifierInternalState& internalState =
        static_cast<const hkbEvaluateExpressionModifierInternalState&>(internalStateIn);

    m_internalExpressionsData = internalState.m_internalExpressionsData;
}
}   // namespace f4m_141fcb670

// @f4 0x141fcb7a0
namespace f4m_141fcb7a0 {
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
class hkbEvaluateExpressionModifierInternalState : public hkReferencedObject {
public:
    static void* operator new(size_t nbytes);
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141fcb7a0 (HK_DECLARE_CLASS_ALLOCATOR new)
void* hkbEvaluateExpressionModifierInternalState::operator new(size_t nbytes) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141fcb7a0

// @f4 0x141fcb7d0
namespace f4m_141fcb7d0 {
struct hkResult
{
    hkResult() throw() {}
    int m_enum;
};

class hkMemoryAllocator;

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

struct hkbEvaluateExpressionModifier
{
    struct InternalExpressionData
    {
        uint8_t m_raisedEvent;
        uint8_t m_wasTrueInPreviousFrame;
    };
};

extern hkMemoryAllocator DAT_14382a4d0;

template <typename T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141fcb7d0
template <>
hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator>&
hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    typedef hkbEvaluateExpressionModifier::InternalExpressionData T;
    const int n = a.m_size;
    const int common = n > this->m_size ? this->m_size : n;
    this->_reserve(DAT_14382a4d0, n);
    const T* src = a.m_data;
    T* dst = this->m_data;
    for (int i = 0; i < common; ++i)
        dst[i] = src[i];
    const T* srcTail = a.m_data + common;
    T* tail = this->m_data + common;
    const int rest = n - common;
    for (int i = 0; i < rest; ++i) {
        T* p = &tail[i];
        if (p)
            *p = srcTail[i];
    }
    this->m_size = n;
    return *this;
}
}   // namespace f4m_141fcb7d0

// @f4 0x141fcb8e0
namespace f4m_141fcb8e0 {
// src: PDB 1.10.155

struct hkResult {
    int m_enum;
    hkResult(int e) : m_enum(e) {}
};

struct hkTrait {
    template <bool B> struct TraitBool {};
};

class hkMemoryAllocator;

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

struct hkbEvaluateExpressionModifier {
    struct InternalExpressionData {
        uint16_t v;
    };
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline void _reserve(hkMemoryAllocator& alloc, int n) {
        int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int req = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, req, sizeof(T));
        }
    }
    hkArrayBase<T>& copyFromArray_141fcb8e0(hkMemoryAllocator& alloc, const hkArrayBase<T>& a, hkTrait::TraitBool<false>);
};

template <>
hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>& hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::copyFromArray_141fcb8e0(
    hkMemoryAllocator& alloc,
    const hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>& a,
    hkTrait::TraitBool<false>)
{
    int newSize = a.m_size;
    int minSize = (newSize > m_size) ? m_size : newSize;
    _reserve(alloc, newSize);
    const hkbEvaluateExpressionModifier::InternalExpressionData* src = a.m_data;
    hkbEvaluateExpressionModifier::InternalExpressionData* dst = m_data;
    for (int i = 0; i < minSize; ++i) {
        dst[i] = src[i];
    }
    const hkbEvaluateExpressionModifier::InternalExpressionData* src2 = a.m_data + minSize;
    hkbEvaluateExpressionModifier::InternalExpressionData* dst2 = m_data + minSize;
    int rem = newSize - minSize;
    for (int i = 0; i < rem; ++i) {
        ::new (dst2 + i) hkbEvaluateExpressionModifier::InternalExpressionData(src2[i]);
    }
    m_size = newSize;
    return *this;
}
}   // namespace f4m_141fcb8e0

// @f4 0x141fcb9d0
namespace f4m_141fcb9d0 {
// src: PC_PDB_2019 0x141fcb9d0 hkbEventDrivenModifierInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
class hkMemoryAllocator {
public:
  virtual void v0();
  virtual void* blockAlloc(int numBytes);
};
class hkbEventDrivenModifierInternalState {
public:
  virtual ~hkbEventDrivenModifierInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbEventDrivenModifierInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbEventDrivenModifierInternalState* FUN_141fcb9d0()
{
  char* tls = (char*)TlsGetValue(DAT_145b02960);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x18);
  hkbEventDrivenModifierInternalState* r = 0;
  if (p) r = new (p) hkbEventDrivenModifierInternalState();
  return r;
}
}   // namespace f4m_141fcb9d0

// @f4 0x141fcba20
namespace f4m_141fcba20 {
// hkbEventDrivenModifier: copies the modifier's one-byte setting at 0x69 into the record's byte at +0x10.
struct hkbEventDrivenModifierRecord
{
    char pad00[0x10];
    unsigned char value;
};

struct hkbEventDrivenModifier
{
    char pad00[0x69];
    unsigned char value;

    void FUN_141fcba20(hkbEventDrivenModifierRecord* out) const;
};

void hkbEventDrivenModifier::FUN_141fcba20(hkbEventDrivenModifierRecord* out) const
{
    out->value = value;
}
}   // namespace f4m_141fcba20

// @f4 0x141fcba30
namespace f4m_141fcba30 {
// hkbEventDrivenModifier: loads the modifier's one-byte setting at 0x69 from the record's byte at +0x10.
struct hkbEventDrivenModifierRecord
{
    char pad00[0x10];
    unsigned char value;
};

struct hkbEventDrivenModifier
{
    char pad00[0x69];
    unsigned char value;

    void FUN_141fcba30(const hkbEventDrivenModifierRecord* in);
};

void hkbEventDrivenModifier::FUN_141fcba30(const hkbEventDrivenModifierRecord* in)
{
    value = in->value;
}
}   // namespace f4m_141fcba30

// @f4 0x141fcba40
namespace f4m_141fcba40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e502f0[];

Object* FUN_141fcba40(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e502f0;
    return apArg1;
}
}   // namespace f4m_141fcba40

// @f4 0x141fcba60
namespace f4m_141fcba60 {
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

void FUN_141fcba60(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fcba60

// @f4 0x141fcba90
namespace f4m_141fcba90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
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
template <typename T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject {
public:
    static void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
    static void operator delete(void* p, size_t nbytes);
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    uint32_t m_memSizeAndRefCount;   // 08
};
class hkbEventsFromRangeModifierInternalState : public hkReferencedObject {
public:
    hkbEventsFromRangeModifierInternalState() {}
    virtual ~hkbEventsFromRangeModifierInternalState();
    hkArray<bool> m_wasActiveInPreviousFrame;   // 10
};
class hkbEventsFromRangeModifier : public hkReferencedObject {
public:
    virtual hkReferencedObject* createInternalState();
};

// src: PC_PDB_2019 0x141fcba90
hkReferencedObject* hkbEventsFromRangeModifier::createInternalState() {
    return new hkbEventsFromRangeModifierInternalState();
}
}   // namespace f4m_141fcba90

// @f4 0x141fcbaf0
namespace f4m_141fcbaf0 {
class hkbEventsFromRangeModifierInternalState : public hkReferencedObject {
public:
    hkArray<hkBool> m_wasActive;
};
class hkbEventsFromRangeModifier : public hkReferencedObject {
public:
    char pad[0x68 - sizeof(hkReferencedObject)];
    hkArray<hkBool> m_wasActive;
    virtual void getInternalState(hkReferencedObject& internalStateOut) const;
};

// src: PC_PDB_2019 0x141fcbaf0
void hkbEventsFromRangeModifier::getInternalState(hkReferencedObject& internalStateOut) const
{
    hkbEventsFromRangeModifierInternalState& state = static_cast<hkbEventsFromRangeModifierInternalState&>(internalStateOut);
    state.m_wasActive = m_wasActive;
}
}   // namespace f4m_141fcbaf0

// @f4 0x141fcbba0
namespace f4m_141fcbba0 {
// src: PC_PDB_2019 0x141fcbba0
struct Allocator_14382a4d0
{
    struct VTable
    {
        void* slots[3];
        void* (*bufAlloc)(Allocator_14382a4d0* self, int& reqNumBytesInOut);   // +0x18
        void (*bufFree)(Allocator_14382a4d0* self, void* p, int numBytes);      // +0x20
    };
    VTable* vtbl;
};
extern Allocator_14382a4d0 DAT_14382a4d0; // hkContainerHeapAllocator::s_alloc

struct hkBool { char m_bool; };

template <class T> class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    int getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }
    __forceinline hkArray& operator=(const hkArray& a)
    {
        if (getCapacity() < a.m_size)
        {
            if (m_capacityAndFlags >= 0)
                DAT_14382a4d0.vtbl->bufFree(&DAT_14382a4d0, m_data, getCapacity() * sizeof(T));
            int numBytes = a.m_size * sizeof(T);
            m_data = (T*)DAT_14382a4d0.vtbl->bufAlloc(&DAT_14382a4d0, numBytes);
            m_capacityAndFlags = numBytes / sizeof(T);
        }
        int n = a.m_size;
        m_size = n;
        copy(m_data, a.m_data, n);
        return *this;
    }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    unsigned int m_memSizeAndRefCount;
};

class hkbEventsFromRangeModifierInternalState : public hkReferencedObject
{
public:
    hkArray<hkBool> m_wasActiveInPreviousFrame; // +0x10
};

class hkbModifier : public hkReferencedObject
{
public:
    char pad10[0x58];
};

class hkbEventsFromRangeModifier : public hkbModifier
{
public:
    virtual void setInternalState(const hkReferencedObject& internalStateIn);
    hkArray<hkBool> m_wasActiveInPreviousFrame; // +0x68
};

void hkbEventsFromRangeModifier::setInternalState(const hkReferencedObject& internalStateIn)
{
    const hkbEventsFromRangeModifierInternalState& internalState = (const hkbEventsFromRangeModifierInternalState&)internalStateIn;
    m_wasActiveInPreviousFrame = internalState.m_wasActiveInPreviousFrame;
}
}   // namespace f4m_141fcbba0

// @f4 0x141fcbc70
namespace f4m_141fcbc70 {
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

void FUN_141fcbc70(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fcbc70

// @f4 0x141fcbca0
namespace f4m_141fcbca0 {
class hkbFootIkDriver { public: struct InternalLegData; };

class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags, m_type;
  };
  struct Tracks {
    int m_numBytes, m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  bool hasTrack(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  float *accessData(int id) {
    return reinterpret_cast<float *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[id].m_dataOffset);
  }
};

class hkbFootIkControlsModifier {
public:
  struct Leg {
    char pad[0x26];
    char m_isPlantedMS;
    char pad2[9];
  };
  char base[0x60];
  struct ControlData {
    float gains[12];
    float legFlags[8];
  } m_controlData;
  hkArray<Leg> m_legs;
};

class hkbFootIkControlsModifierUtils {
public:
  static void modifyInternal(hkbFootIkControlsModifier &mod, hkbGeneratorOutput &inOut, const hkbFootIkDriver::InternalLegData *legData, int numLegData);
  static void setLegOutputProperties(hkbFootIkControlsModifier &mod, const hkbFootIkDriver::InternalLegData *legData, int numLegData);
};

extern void FUN_141fcbdb0(class hkbFootIkControlsModifier &mod, void *internalLegData, int numInternalLegData);

// src: PC_PDB_2019 0x141fcbca0
void hkbFootIkControlsModifierUtils::modifyInternal(hkbFootIkControlsModifier &mod, hkbGeneratorOutput &inOut, const hkbFootIkDriver::InternalLegData *legData, int numLegData)
{
  hkbGeneratorOutput::Tracks *tracks = inOut.m_tracks;
  if (tracks->m_numTracks > 20 && !(tracks->m_trackHeaders[20].m_flags & 16)) {
    float *data = reinterpret_cast<float *>(reinterpret_cast<char *>(tracks) + tracks->m_trackHeaders[20].m_dataOffset);
    if (tracks->m_trackHeaders[20].m_numData > 0) {
      for (int i = mod.m_legs.getSize(); i < numLegData; ++i) {
        mod.m_controlData.legFlags[i] = 1.0f;
      }
      for (int i = 0; i < mod.m_legs.getSize() && i < 8; ++i) {
        bool planted = mod.m_legs[i].m_isPlantedMS != 0;
        mod.m_controlData.legFlags[i] = (float)planted;
      }
      hkString::memCpy4(data, &mod.m_controlData, 20);
      tracks->m_trackHeaders[20].m_onFraction = 1.0f;
    }
    FUN_141fcbdb0(mod, (void *)legData, numLegData);
  }
}
}   // namespace f4m_141fcbca0

// @f4 0x141fcbdb0
namespace f4m_141fcbdb0 {
struct hkVector4f
{
    __m128 m_quad;
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    void setZero() { m_quad = _mm_setzero_ps(); }
};

struct hkBool
{
    char m_bool;
    hkBool() {}
    hkBool(bool b) : m_bool(b ? 1 : 0) {}
    hkBool& operator=(bool b) { m_bool = b ? 1 : 0; return *this; }
    hkBool& operator=(const hkBool& o) { m_bool = o.m_bool; return *this; }
};

struct hkaFootPlacementIkSolver;

struct hkbEventProperty
{
    int m_id;
    void* m_payload;
};

struct hkbFootIkDriver
{
    struct InternalLegData
    {
        hkVector4f m_groundPosition;
        hkVector4f m_groundNormal;
        hkaFootPlacementIkSolver* m_footIkSolver;
        float m_verticalError;
        hkBool m_hitSomething;
        hkBool m_isPlantedMS;
    };
};

struct hkbFootIkControlsModifier
{
    struct Leg
    {
        hkVector4f m_groundPosition;
        hkbEventProperty m_ungroundedEvent;
        float m_verticalError;
        hkBool m_hitSomething;
        hkBool m_isPlantedMS;
    };

    char pad00[0xb0];
    Leg* m_legsData;            // 0xb0
    int m_legsSize;             // 0xb8
    int m_legsCapacity;         // 0xbc
};

struct hkbFootIkControlsModifierUtils
{
    // src: PC_PDB_2019 0x141fcbdb0
    static void setLegOutputProperties(hkbFootIkControlsModifier& mod, const hkbFootIkDriver::InternalLegData* internalLegData, int numInternalLegData);
};

void hkbFootIkControlsModifierUtils::setLegOutputProperties(hkbFootIkControlsModifier& mod, const hkbFootIkDriver::InternalLegData* internalLegData, int numInternalLegData)
{
    const int numLegs = mod.m_legsSize;
    for (int i = 0; i < numLegs; i++)
    {
        hkbFootIkControlsModifier::Leg& leg = mod.m_legsData[i];
        if (i < numInternalLegData)
        {
            leg.m_groundPosition = internalLegData[i].m_groundPosition;
            leg.m_verticalError = internalLegData[i].m_verticalError;
            leg.m_hitSomething = internalLegData[i].m_hitSomething;
            leg.m_isPlantedMS = internalLegData[i].m_isPlantedMS;
        }
        else
        {
            leg.m_verticalError = 0.0f;
            leg.m_groundPosition.setZero();
            leg.m_hitSomething = false;
            leg.m_isPlantedMS = false;
        }
    }
}
}   // namespace f4m_141fcbdb0

// @f4 0x141fcbe60
namespace f4m_141fcbe60 {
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

class hkbGetUpModifierInternalState : public hkReferencedObject
{
public:
    hkbGetUpModifierInternalState()
    {
    }

    unsigned char m_padding10_20[0x20 - 0x10];
};

class hkbGetUpModifier
{
public:
    virtual hkReferencedObject* createInternalState();
};

// src: PC_PDB_2019 0x141fcbe60
hkReferencedObject* hkbGetUpModifier::createInternalState()
{
    hkbGetUpModifierInternalState* state = new hkbGetUpModifierInternalState();
    return state;
}
}   // namespace f4m_141fcbe60

// @f4 0x141fcbeb0
namespace f4m_141fcbeb0 {
void FUN_141fcbeb0(int64_t argument1,int64_t argument2)
{
  *(uint32_t *)(argument2 + 0x10) = *(uint32_t *)(argument1 + 0x80);
  *(uint32_t *)(argument2 + 0x14) = *(uint32_t *)(argument1 + 0x84);
  *(uint8_t *)(argument2 + 0x18) = *(uint8_t *)(argument1 + 0x88);
  return;
}
}   // namespace f4m_141fcbeb0

// @f4 0x141fcbee0
namespace f4m_141fcbee0 {
void FUN_141fcbee0(int64_t argument1,int64_t argument2)
{
  *(uint32_t *)(argument1 + 0x80) = *(uint32_t *)(argument2 + 0x10);
  *(uint32_t *)(argument1 + 0x84) = *(uint32_t *)(argument2 + 0x14);
  *(uint8_t *)(argument1 + 0x88) = *(uint8_t *)(argument2 + 0x18);
  return;
}
}   // namespace f4m_141fcbee0

// @f4 0x141fcbf00
namespace f4m_141fcbf00 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e54700[];

Object* FUN_141fcbf00(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e54700;
    return apArg1;
}
}   // namespace f4m_141fcbf00

// @f4 0x141fcbf20
namespace f4m_141fcbf20 {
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

void FUN_141fcbf20(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fcbf20

// @f4 0x141fcbf50
namespace f4m_141fcbf50 {
// src: PC_PDB_2019 0x141fcbf50 hkbGetWorldFromModelModifierInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
class hkMemoryAllocator {
public:
  virtual void v0();
  virtual void* blockAlloc(int numBytes);
};
class hkbGetWorldFromModelModifierInternalState {
public:
  virtual ~hkbGetWorldFromModelModifierInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbGetWorldFromModelModifierInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbGetWorldFromModelModifierInternalState* FUN_141fcbf50()
{
  char* tls = (char*)TlsGetValue(DAT_145b02960);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x30);
  hkbGetWorldFromModelModifierInternalState* r = 0;
  if (p) r = new (p) hkbGetWorldFromModelModifierInternalState();
  return r;
}
}   // namespace f4m_141fcbf50

// @f4 0x141fcbfa0
namespace f4m_141fcbfa0 {
class CopySource
{
public:
    uint8_t m_unk000[0x60];  // 0x000
    __m128  m_v060;          // 0x060
    __m128  m_v070;          // 0x070
};

class CopyTarget
{
public:
    uint8_t m_unk000[0x10];  // 0x000
    __m128  m_v010;          // 0x010
    __m128  m_v020;          // 0x020
};

void FUN_141fcbfa0(const CopySource* pSource, CopyTarget* pTarget)
{
    pTarget->m_v010 = pSource->m_v060;
    pTarget->m_v020 = pSource->m_v070;
}
}   // namespace f4m_141fcbfa0

// @f4 0x141fcbfc0
namespace f4m_141fcbfc0 {
class hkVector4f {
public:
    hkVector4f& operator=(const hkVector4f& other)
    {
        m_quad = other.m_quad;
        return *this;
    }

    __m128 m_quad;
};

class hkQuaternionf {
public:
    hkVector4f m_vec;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    unsigned int m_memSizeAndRefCount; // +0x08
};

class hkbModifier : public hkReferencedObject {
public:
    uint8_t unk10[0x60 - 0x10];
};

class hkbGetWorldFromModelModifierInternalState : public hkReferencedObject {
public:
    hkVector4f m_translationOut; // +0x10
    hkQuaternionf m_rotationOut; // +0x20
};

class hkbGetWorldFromModelModifier : public hkbModifier {
public:
    virtual void setInternalState(const hkReferencedObject& internalStateIn);

    hkVector4f m_translationOut; // +0x60
    hkQuaternionf m_rotationOut; // +0x70
};

// Restores the modifier's outputs from a saved internal state object.
void hkbGetWorldFromModelModifier::setInternalState(const hkReferencedObject& internalStateIn)
// src: PC_PDB_2019 0x141fcbfc0
{
    const hkbGetWorldFromModelModifierInternalState& internalState =
        static_cast<const hkbGetWorldFromModelModifierInternalState&>(internalStateIn);
    m_translationOut = internalState.m_translationOut;
    m_rotationOut = internalState.m_rotationOut;
}
}   // namespace f4m_141fcbfc0

// @f4 0x141fcbfe0
namespace f4m_141fcbfe0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e54968[];

Object* FUN_141fcbfe0(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e54968;
    return apArg1;
}
}   // namespace f4m_141fcbfe0
