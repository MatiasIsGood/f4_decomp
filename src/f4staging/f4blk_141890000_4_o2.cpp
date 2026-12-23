// src/f4staging/f4blk_141890000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <intrin.h>
#include <malloc.h>
#include "hkPlanarPrelude.h"

// @f4 0x141894050
namespace f4m_141894050 {
// src: PC_PDB_2019 0x140060630 (twin 0x141894050)

struct hkMemoryAllocator_141894050 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141894050 {
    uint64_t f;
};

template <typename T>
struct hkArray_141894050 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141894050*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141894050<Elem_141894050>;
}   // namespace f4m_141894050

// @f4 0x1418940b0
namespace f4m_1418940b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418940b0)

struct hkMemoryAllocator_1418940b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_1418940b0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418940b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418940b0*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418940b0<Elem_1418940b0>;
}   // namespace f4m_1418940b0

// @f4 0x141894120
namespace f4m_141894120 {
// src: PC_PDB_2019 0x140060630 (twin 0x141894120)

struct hkMemoryAllocator_141894120 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141894120 {
    uint64_t f;
};

template <typename T>
struct hkArray_141894120 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141894120*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141894120<Elem_141894120>;
}   // namespace f4m_141894120

// @f4 0x141894190
namespace f4m_141894190 {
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

void FUN_141894190(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141894190

// @f4 0x1418941d0
namespace f4m_1418941d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1418941d0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418941d0

// @f4 0x141894230
namespace f4m_141894230 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_141894230(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141894230

// @f4 0x141894290
namespace f4m_141894290 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

struct hkSingletonInitNode;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141894290
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkSingletonInitNode*>::_pushBack(hkMemoryAllocator& alloc, hkSingletonInitNode* const& t);
}   // namespace f4m_141894290

// @f4 0x1418942f0
namespace f4m_1418942f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418942f0)

struct hkMemoryAllocator_1418942f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418942f0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418942f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418942f0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418942f0<Elem_1418942f0>;
}   // namespace f4m_1418942f0

// @f4 0x141894350
namespace f4m_141894350 {
// src: PC_PDB_2019 0x140060630 (twin 0x141894350)

struct hkMemoryAllocator_141894350 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_141894350 {
    uint64_t f;
};

template <typename T>
struct hkArray_141894350 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141894350*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141894350<Elem_141894350>;
}   // namespace f4m_141894350

// @f4 0x1418943b0
namespace f4m_1418943b0 {
struct Obj_1418943b0
{
    void FUN_1418943b0();
};

void Obj_1418943b0::FUN_1418943b0()
{
}
}   // namespace f4m_1418943b0

// @f4 0x1418943c0
namespace f4m_1418943c0 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int FUN_1418943c0(Object* apArg1)
{
    return apArg1->mc & 0x3fffffff;
}
}   // namespace f4m_1418943c0

// @f4 0x1418943d0
namespace f4m_1418943d0 {
extern void* DAT_145b07270;

void* FUN_1418943d0()
{
    return DAT_145b07270;
}
}   // namespace f4m_1418943d0

// @f4 0x1418943e0
namespace f4m_1418943e0 {
// src: PC_PDB_2019 0x1418943e0  int hkArrayBase<hkSingletonInitNode*>::FUN_1418943e0() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_1418943e0() const;
};

int hkArrayBase::FUN_1418943e0() const
{
    return size;
}
}   // namespace f4m_1418943e0

// @f4 0x1418943f0
namespace f4m_1418943f0 {
// FUN_1418943f0: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_1418943f0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1418943f0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1418943f0(const uint64_t& t);
}   // namespace f4m_1418943f0

// @f4 0x141894450
namespace f4m_141894450 {
// FUN_141894450: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4c8;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4c8;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_141894450(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141894450(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141894450(const uint64_t& t);
}   // namespace f4m_141894450

// @f4 0x141894570
namespace f4m_141894570 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
};


Object2* FUN_141894570(Object2* apArg1, void* apArg2, Object* apArg3)
{
    apArg1->m0 = apArg3->m8;
    return apArg1;
}
}   // namespace f4m_141894570

// @f4 0x141894580
namespace f4m_141894580 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    int m0; // +0x0
};


Object2* FUN_141894580(Object2* apArg1, void* apArg2, Object* apArg3)
{
    apArg1->m0 = apArg3->mc;
    return apArg1;
}
}   // namespace f4m_141894580

// @f4 0x141894590
namespace f4m_141894590 {
namespace hknpContactSolverType {
enum Enum {
    kNone = 0,
    kSimple = 1
};
}

struct hknpContactJacobian {
    void* unk00;
    void* unk08;
    uint32_t field10;
};

extern "C" void* FUN_1416b2a20(const hknpContactJacobian* jac);
extern "C" void* FUN_1416b2aa0(void* jm);

namespace hknpContactJacobianUtil {

// src: PC_PDB_2019 0x141894590
unsigned int getShapeKeyA(hknpContactSolverType::Enum solverType, const hknpContactJacobian* jac)
{
    if (solverType == hknpContactSolverType::kSimple) return jac->field10;
    void* jm = FUN_1416b2a20(jac);
    return *(unsigned int*)FUN_1416b2aa0(jm);
}

}
}   // namespace f4m_141894590

// @f4 0x1418945c0
namespace f4m_1418945c0 {
extern uint64_t FUN_1416b2a20(uint64_t);
extern uint64_t FUN_1416b2aa0(uint64_t);

uint32_t FUN_1418945c0(int argument1,int64_t argument2)
{
  uint64_t value1;
  int64_t value2;

  if (argument1 == 1) {
    return *(uint32_t *)(argument2 + 0x14);
  }
  value1 = FUN_1416b2a20((uint64_t)(argument2));
  value2 = FUN_1416b2aa0((uint64_t)(value1));
  return *(uint32_t *)(value2 + 4);
}
}   // namespace f4m_1418945c0

// @f4 0x1418945f0
namespace f4m_1418945f0 {
bool FUN_1416b35e0(void*, void*);

bool FUN_1418945f0(int mode, void* first, void* second) {
    if (mode == 1)
        return *(bool*)((char*)second + 0x18);
    return FUN_1416b35e0(first, second);
}
}   // namespace f4m_1418945f0

// @f4 0x141894610
namespace f4m_141894610 {
// src: PC_PDB_2019 0x141894610

class hknpWorld;

struct hknpContactJacobian
{
    unsigned char pad00[0x19];
    unsigned char m_cellIndexB;   // 0x19
};

class hknpContactSolverType
{
public:
    enum Enum
    {
        SOLVER_TYPE_0,
        SOLVER_TYPE_1
    };
};

extern unsigned char FUN_1416b3610(const hknpWorld* world,
                                   const hknpContactJacobian* jac);

class hknpContactJacobianUtil
{
public:
    static unsigned char getCellIndexB(hknpContactSolverType::Enum solverType,
                                       const hknpWorld* world,
                                       const hknpContactJacobian* jac);
};

unsigned char hknpContactJacobianUtil::getCellIndexB(hknpContactSolverType::Enum solverType,
                                                     const hknpWorld* world,
                                                     const hknpContactJacobian* jac)
{
    if (solverType == hknpContactSolverType::SOLVER_TYPE_1)
        return jac->m_cellIndexB;

    return FUN_1416b3610(world, jac);
}
}   // namespace f4m_141894610

// @f4 0x141894630
namespace f4m_141894630 {
struct Object;

struct Object
{
    uint8_t pad0[0x2];
    unsigned char m2; // +0x2
    uint8_t pad3[0x19];
    unsigned char m1c; // +0x1c
};


int FUN_141894630(int apArg1, Object* apArg2)
{
    if (apArg1 == 1)
    {
        return apArg2->m1c;
    }
    return apArg2->m2;
}
}   // namespace f4m_141894630

// @f4 0x141894650
namespace f4m_141894650 {
struct Object;

struct Object
{
    uint8_t pad0[0x5];
    unsigned char m5; // +0x5
    uint8_t pad6[0x14];
    unsigned char m1a; // +0x1a
};


int FUN_141894650(int apArg1, Object* apArg2)
{
    if (apArg1 == 1)
    {
        return apArg2->m1a;
    }
    return apArg2->m5;
}
}   // namespace f4m_141894650

// @f4 0x141894670
namespace f4m_141894670 {
struct hknpStreamContactJacobian;
struct hknpContactJacobian;

struct hknpStreamContactJacobianUtil
{
	static int getTotalSize(const hknpStreamContactJacobian* jac);
};

// src: PC_PDB_2019 0x141894670
int FUN_141894670(int solverType, const hknpContactJacobian* jac)
{
	if (solverType == 1)
		return 0x150;
	return hknpStreamContactJacobianUtil::getTotalSize((const hknpStreamContactJacobian*)jac);
}
}   // namespace f4m_141894670

// @f4 0x141894690
namespace f4m_141894690 {
extern void FUN_1416b2c10(uint64_t);
extern void FUN_141997cb0(uint64_t, uint64_t);

void FUN_141894690(int argument1,uint64_t argument2)
{
  if (argument1 == 1) {
    FUN_141997cb0((uint64_t)(argument2), (uint64_t)(0));
    return;
  }
  FUN_1416b2c10((uint64_t)(argument2));
  return;
}
}   // namespace f4m_141894690

// @f4 0x1418946b0
namespace f4m_1418946b0 {
// src: PC_PDB_2019 0x1418946b0
// hknpContactJacobianUtil::setMaxImpulse

struct hknpContactSolverType
{
    enum Enum
    {
        SOLVER_STREAM = 0,
        SOLVER_MX = 1
    };
};

struct hknpContactJacobian
{
};

template <int N>
struct hknpMxContactJacobianBase : hknpContactJacobian
{
};

struct hknpStreamContactJacobian : hknpContactJacobian
{
};

namespace hknpMxContactJacobianUtil
{
void setMaxImpulse(hknpMxContactJacobianBase<1>* jac, int bodyIndex, float impulse);
}

class hknpStreamContactJacobianUtil
{
public:
    static void setMaxImpulse(hknpStreamContactJacobian* jac, float impulse);
};

namespace hknpContactJacobianUtil
{
void setMaxImpulse(hknpContactSolverType::Enum solverType, hknpContactJacobian* jac, float impulse);
}

void hknpContactJacobianUtil::setMaxImpulse(hknpContactSolverType::Enum solverType, hknpContactJacobian* jac, float impulse)
{
    if (solverType == hknpContactSolverType::SOLVER_MX)
        hknpMxContactJacobianUtil::setMaxImpulse(static_cast<hknpMxContactJacobianBase<1>*>(jac), 0, impulse);
    else
        hknpStreamContactJacobianUtil::setMaxImpulse(static_cast<hknpStreamContactJacobian*>(jac), impulse);
}
}   // namespace f4m_1418946b0

// @f4 0x1418946e0
namespace f4m_1418946e0 {
struct ScaleTarget_1418946e0
{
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
    uint64_t unk58; 
    uint64_t unk60; 
    uint64_t unk68; 
    uint64_t unk70; 
    uint64_t unk78; 
    uint64_t unk80; 
    uint64_t unk88; 
    uint64_t unk90; 
    uint64_t unk98; 
    uint64_t unka0; 
    uint64_t unka8; 
    uint64_t unkb0; 
    uint64_t unkb8; 
    uint64_t unkc0; 
    uint64_t unkc8; 
    uint64_t unkd0; 
    uint64_t unkd8; 
    float unkE0; 
    float unkE4; 
    float unkE8; 
    uint32_t unkEC; 
    float unkF0; 
    float unkF4; 
    float unkF8; 
};

void FUN_1416b2ba0(ScaleTarget_1418946e0* target, float scaleA, float scaleB);

void FUN_1418946e0(int mode, ScaleTarget_1418946e0* target, float scaleA, float scaleB)
{
    if (mode == 1)
    {
        target->unkF0 *= scaleB;
        target->unkF4 *= scaleB;
        target->unkF8 *= scaleB;
        target->unkE0 *= scaleA;
        target->unkE4 *= scaleA;
        target->unkE8 *= scaleA;
    }
    else
    {
        FUN_1416b2ba0(target, scaleA, scaleB);
    }
}
}   // namespace f4m_1418946e0

// @f4 0x141894770
namespace f4m_141894770 {
extern "C" void FUN_141997d10(void* object, int32_t mode, float* value);
extern "C" void FUN_1416b2c40(void* object, float value);

void FUN_141894770(int32_t mode, void* object, float value)
{
    if (mode == 1)
    {
        __declspec(align(16)) float values[4];
        __m128 v = _mm_set1_ps(value);
        _mm_store_ps(values, v);
        FUN_141997d10(object, 0, values);
    }
    else
    {
        FUN_1416b2c40(object, value);
    }
}
}   // namespace f4m_141894770

// @f4 0x1418947c0
namespace f4m_1418947c0 {
extern "C" void FUN_141997d80(void* object, int32_t mode, float* value);
extern "C" void FUN_1416b2ce0(void* object, float value);

void FUN_1418947c0(int32_t mode, void* object, float value)
{
    if (mode == 1)
    {
        __declspec(align(16)) float values[4];
        __m128 v = _mm_set1_ps(value);
        _mm_store_ps(values, v);
        FUN_141997d80(object, 0, values);
    }
    else
    {
        FUN_1416b2ce0(object, value);
    }
}
}   // namespace f4m_1418947c0

// @f4 0x141894810
namespace f4m_141894810 {
struct hknpBodyId
{
    unsigned int value;
};

struct hknpContactJacobian;
struct hknpMxContactJacobianBase;
struct hknpStreamContactJacobian;

namespace hknpContactSolverType
{
    enum Enum
    {
        STREAM = 0,
        MX = 1
    };
}

struct hknpContactJacobianUtil
{
    static void scaleAngularPart(hknpContactSolverType::Enum solverType, hknpContactJacobian* jac, hknpBodyId bodyId, float effMassFactor, float frictionFactor);
};

void FUN_141997e10(hknpMxContactJacobianBase* jac, int index, hknpBodyId bodyId, const hkVector4f& effMassFactorVect, float frictionFactor);
void FUN_1416b2d90(hknpStreamContactJacobian* jac, hknpBodyId bodyId, float effMassFactor, float frictionFactor);

// src: PC_PDB_2019 0x141894810
void hknpContactJacobianUtil::scaleAngularPart(hknpContactSolverType::Enum solverType, hknpContactJacobian* jac, hknpBodyId bodyId, float effMassFactor, float frictionFactor)
{
    if (solverType == hknpContactSolverType::MX)
    {
        hkVector4f effMassFactorVect;
        effMassFactorVect.setAll(effMassFactor);
        float friction = frictionFactor;
        FUN_141997e10((hknpMxContactJacobianBase*)jac, 0, bodyId, effMassFactorVect, friction);
    }
    else
    {
        float effMass = effMassFactor;
        FUN_1416b2d90((hknpStreamContactJacobian*)jac, bodyId, effMass, frictionFactor);
    }
}
}   // namespace f4m_141894810

// @f4 0x141894870
namespace f4m_141894870 {
void* FUN_1416b2b50(void* base, int index);

void* FUN_141894870(int type, void* base, int index)
{
    if (type == 1)
        return (uint8_t*)base + 0x70 + ((int64_t)index << 5);

    return FUN_1416b2b50(base, index);
}
}   // namespace f4m_141894870

// @f4 0x1418948a0
namespace f4m_1418948a0 {
void* FUN_1416b2b80(void* base, int index);

void* FUN_1418948a0(int kind, void* base, int index)
{
    if (kind == 1)
        return (char*)base + ((int64_t)index << 5) + 0x74;

    return FUN_1416b2b80(base, index);
}
}   // namespace f4m_1418948a0

// @f4 0x1418948d0
namespace f4m_1418948d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
    uint8_t pad30[0x8];
    void* m38; // +0x38
};


void FUN_1418948d0(int apArg1, Object* apArg2, void* apArg3)
{
    if (apArg1 == 1)
    {
        apArg2->m28 = apArg3;
        return;
    }
    apArg2->m38 = apArg3;
}
}   // namespace f4m_1418948d0

// @f4 0x1418948f0
namespace f4m_1418948f0 {
struct FlagObject_1418948f0
{
    uint8_t unk00[0x30];
    uint8_t flags;              
};

void FUN_1416b3140(FlagObject_1418948f0* object, uint8_t value);

void FUN_1418948f0(int mode, FlagObject_1418948f0* object, uint8_t value)
{
    if (mode == 1)
    {
        if (value)
            object->flags &= 0xFE;
        else
            object->flags |= 1;
        return;
    }

    FUN_1416b3140(object, value);
}
}   // namespace f4m_1418948f0

// @f4 0x141894920
namespace f4m_141894920 {
// addr: 0x141894920
// src: public Havok Physics names (callee symbols hknpMxContactJacobianUtil::setSurfaceVelocity and hknpStreamContactJacobianUtil::setSurfaceVelocity)

struct hknpSolverInfo;
struct hknpManifoldCollisionCache;
struct hknpStreamContactJacobian;
class hkVector4f;

template <int N>
struct hknpMxContactJacobianBase;

// Leading part of the Mx contact jacobian, up to its collision cache pointer.
struct MxJacobianHeader_141894920
{
    char pad00[0x28];
    hknpManifoldCollisionCache* m_collisionCache;
};

namespace hknpMxContactJacobianUtil
{
    void setSurfaceVelocity(const hknpSolverInfo& solverInfo, hknpManifoldCollisionCache* __restrict cache, hknpMxContactJacobianBase<1>* __restrict jacobian, int index, const hkVector4f& linearVelocity, const hkVector4f& angularVelocity);
}

// hknpStreamContactJacobianUtil::setSurfaceVelocity (static member)
void FUN_1416b2e70(const hknpSolverInfo& solverInfo, hknpStreamContactJacobian* jacobian, const hkVector4f& linearVelocity, const hkVector4f& angularVelocity);

// Sets the surface velocity on a contact jacobian of either layout.
void FUN_141894920(int jacobianType, void* jacobian, const hknpSolverInfo& solverInfo, const hkVector4f& linearVelocity, const hkVector4f& angularVelocity)
{
    if (jacobianType == 1)
    {
        MxJacobianHeader_141894920* header = (MxJacobianHeader_141894920*)jacobian;
        hknpMxContactJacobianUtil::setSurfaceVelocity(solverInfo, header->m_collisionCache, (hknpMxContactJacobianBase<1>*)jacobian, 0, linearVelocity, angularVelocity);
    }
    else
    {
        FUN_1416b2e70(solverInfo, (hknpStreamContactJacobian*)jacobian, linearVelocity, angularVelocity);
    }
}
}   // namespace f4m_141894920

// @f4 0x141894970
namespace f4m_141894970 {
void FUN_1419982e0(void* first, void* second, void* third, void* fourth, void* fifth);
void FUN_1416b3160(void* first, void* second, void* third, void* fourth, void* fifth);

void FUN_141894970(int mode, void* arg2, void* arg3, void* arg4, void* arg5, void* arg6)
{
    if (mode == 1) {
        FUN_1419982e0(arg3, arg2, arg4, arg5, arg6);
        return;
    }
    FUN_1416b3160(arg3, arg2, arg4, arg5, arg6);
}
}   // namespace f4m_141894970

// @f4 0x1418949b0
namespace f4m_1418949b0 {
// src: PC_PDB_2019 0x1418949b0 (function and parameter names, local names)
namespace hknpContactSolverType { enum Enum { STREAM = 0, NORMAL = 1 }; }

// src: PDB 1.10.155 (class hknpMotion: m_linearVelocity at 0x40 and m_angularVelocity at 0x50; the size 0x80, the gaps named by their offset)
class hknpMotion
{
public:
    uint8_t unknown000[0x40];
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    uint8_t unknown060[0x20];
};

namespace hknpContactJacobianTypes
{
    // src: PDB 1.10.155 (ContactPointData<1>: m_angular at 0x00, m_effectiveMass at 0x10 and m_rhs at 0x14, the size 0x20; the padding is written out here)
    template <int kPointCount>
    struct ContactPointData
    {
        hkHalf m_angular[kPointCount][8];
        float m_effectiveMass[kPointCount];
        float m_rhs[kPointCount];
        uint8_t unknown018[8];
    };
}

// ours: a stand-in for hknpContactJacobian, which the PDB declares without a record; the four contact points' data at 0x60 with a 0x20 stride is read from the instructions and unproven beyond the offsets and stride the loads use
struct hknpContactJacobian
{
    uint8_t unknown000[0x60];
    hknpContactJacobianTypes::ContactPointData<1> m_contactPointData[4];
    uint8_t unknown0e0[0x70];
};

struct hknpStreamContactJacobian;

// src: PC_PDB_2019 (hknpStreamContactJacobianUtil::getProjVelDiff 0x1416b2ae0)
class hknpStreamContactJacobianUtil
{
public:
    static void getProjVelDiff(const hknpStreamContactJacobian* jac, int numPoints, const hknpMotion& motionA, const hknpMotion& motionB, hkSimdFloat32* velocities);
};

// src: PDB 1.10.155 (the static member function getProjVelDiff with its parameters; the PDB has no record of the class itself)
class hknpContactJacobianUtil
{
public:
    static void getProjVelDiff(hknpContactSolverType::Enum solverType, hknpContactJacobian const* jac, hknpMotion const& motionA, hknpMotion const& motionB, hkVector4f const& normal, hkSimdFloat32* velocities);
};

// hknpContactJacobianUtil::getNumContactPoints (src: PC_PDB_2019 0x141894630)
int FUN_141894630(hknpContactSolverType::Enum solverType, hknpContactJacobian const* jac);

// ours: each contact point packs its two angular vectors as eight half floats in one 16-byte slot; the pair type and its unpack helper below are written here
struct AngularPair
{
    hkVector4f lo;
    hkVector4f hi;
};

static inline AngularPair unpackManifoldAngular(const hknpContactJacobianTypes::ContactPointData<1>& point)
{
    AngularPair out;
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(point.m_angular[0], &out.lo, &out.hi);
    return out;
}

// src: PC_PDB_2019 0x1418949b0
void hknpContactJacobianUtil::getProjVelDiff(hknpContactSolverType::Enum solverType, hknpContactJacobian const* jac, hknpMotion const& motionA, hknpMotion const& motionB, hkVector4f const& normal, hkSimdFloat32* velocities)
{
    const hknpMotion* pMotionB = &motionB; // Q14: pointer to the second motion, kept for the bytes (the PDB lists no such local); 479 B with it, 468 B without (the last two angular products fold their memory operand into the multiply)
    int numPoints = FUN_141894630(solverType, jac);
    if (solverType == hknpContactSolverType::NORMAL)
    {
        hkVector4f linDiff;
        linDiff.setSub(motionA.m_linearVelocity, pMotionB->m_linearVelocity);
        hkVector4f linDiffProjected;
        linDiffProjected.setMul(linDiff, normal);

        const AngularPair normalAng = unpackManifoldAngular(jac->m_contactPointData[0]);
        const AngularPair tangentAng = unpackManifoldAngular(jac->m_contactPointData[1]);
        const AngularPair bitangentAng = unpackManifoldAngular(jac->m_contactPointData[2]);
        const AngularPair rollingAng = unpackManifoldAngular(jac->m_contactPointData[3]);

        hkVector4f vel;
        vel.setAddMul(linDiffProjected, normalAng.lo, motionA.m_angularVelocity);
        vel.addMul(normalAng.hi, pMotionB->m_angularVelocity);
        velocities[0] = vel.horizontalAdd<3>();

        vel.setAddMul(linDiffProjected, tangentAng.lo, motionA.m_angularVelocity);
        vel.addMul(tangentAng.hi, pMotionB->m_angularVelocity);
        velocities[1] = vel.horizontalAdd<3>();

        vel.setAddMul(linDiffProjected, bitangentAng.lo, motionA.m_angularVelocity);
        vel.addMul(bitangentAng.hi, pMotionB->m_angularVelocity);
        velocities[2] = vel.horizontalAdd<3>();

        vel.setAddMul(linDiffProjected, rollingAng.lo, motionA.m_angularVelocity);
        vel.addMul(rollingAng.hi, pMotionB->m_angularVelocity);
        velocities[3] = vel.horizontalAdd<3>();
    }
    else
    {
        hknpStreamContactJacobianUtil::getProjVelDiff(reinterpret_cast<const hknpStreamContactJacobian*>(jac), numPoints, motionA, motionB, velocities);
    }
}
}   // namespace f4m_1418949b0

// @f4 0x141894b90
namespace f4m_141894b90 {
struct hknpCsAbstractJacGrid;
struct hknpSolverData;
struct hknpCsJacGridSchedulerInfo;

struct hknpCsAbstractJacGrid
{
    int m0;
    int m4;
    void* m8;
    int m10;
    int m14;
    void* m18;
    int m20;
    int m24;
    void* m28;
};

struct hknpSolverData
{
    uint8_t pad0[0x10];
    void* m10;
    int m18;
    uint8_t pad1c[0x4];
    void* m20;
    int m28;
    uint8_t pad2c[0x4];
    void* m30;
    int m38;
};

struct hknpCsJacGridSchedulerInfo
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    int m8;
    unsigned char mc;
    uint8_t padd[0x3];
    int m10;
    unsigned char m14;
};

void FUN_141894b90(hknpSolverData* solverData, hknpCsAbstractJacGrid* grids, hknpCsJacGridSchedulerInfo* infos)
{
    grids->m0 = 0x40;
    grids->m4 = solverData->m38;
    (&grids->m8)[0] = solverData->m30;
    grids->m10 = 0x50;
    grids->m14 = solverData->m18;
    grids->m18 = solverData->m10;
    (&grids->m20)[0] = 0x50;
    grids->m24 = solverData->m28;
    grids->m28 = solverData->m20;
    infos->m0 = (infos->m0 & ~1) | 2;
    (&infos->m4)[0] = 0xa;
    infos->m8 = (infos->m8 & ~1) | 2;
    (&infos->mc)[0] = 0x14;
    infos->m10 = (infos->m10 & ~3) | 1;
    infos->m14 = 0x1e;
}
}   // namespace f4m_141894b90
