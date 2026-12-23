// src/f4staging/f4blk_141c50000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141c5c000
namespace f4m_141c5c000 {
struct Self141c5c000 {
    long long unk00, unk08, unk10;
    long long value;
};

// src: reasoned - trivial 8-byte field getter at offset 0x18
long long FUN_141c5c000(Self141c5c000* self)
{
    return self->value;
}
}   // namespace f4m_141c5c000

// @f4 0x141c5c010
namespace f4m_141c5c010 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * FUN_141c5c010();
};

// FUN_141c5c010: returns the pointer stored at offset 0x20 of the object.
void * Object20::FUN_141c5c010()
{
    return this->unk20;
}
}   // namespace f4m_141c5c010

// @f4 0x141c5c020
namespace f4m_141c5c020 {
// FUN_141c5c020: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_141c5c020 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_141c5c020 {
    uint64_t unk00;  // 00

    void FUN_141c5c020(Inner_141c5c020* a_object);
};

void Object_141c5c020::FUN_141c5c020(Inner_141c5c020* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_141c5c020

// @f4 0x141c5c040
namespace f4m_141c5c040 {
struct Object_141c5c040
{
    uint8_t unk00[0x28];
    uint8_t value; // 0x28
};

// Sets the 8-bit field at offset 0x28.
void FUN_141c5c040(Object_141c5c040* object, uint8_t value)
{
    object->value = value;
}
}   // namespace f4m_141c5c040

// @f4 0x141c5c050
namespace f4m_141c5c050 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long DecRefCount() { long c = _InterlockedDecrement(&m_uiRefCount); if (c == 0) DeleteThis(); return c; }
    volatile long m_uiRefCount;  // 08
};

class BSTriShape : public NiRefObject
{
};

template <class T> class NiPointer
{
public:
    T* m_pObject;

    bool operator==(const NiPointer& p) const { return m_pObject == p.m_pObject; }
    bool operator!=(const NiPointer& p) const { return m_pObject != p.m_pObject; }
    NiPointer& operator=(const NiPointer& p)
    {
        T* old = m_pObject;
        T* next = p.m_pObject;
        if (old != next) {
            if (next)
                _InterlockedIncrement(&next->m_uiRefCount);
            m_pObject = next;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

extern "C" {
    extern unsigned int DAT_145c0bd80;
    extern NiPointer<BSTriShape> DAT_145c0bd78;
    void FUN_142bfe240();
    int FUN_142936bcc(void (*)());
}

template <class Element> class NiTNewInterface;
template <class Element, class Allocator> class NiTArray;

template <>
class NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape> > >
{
public:
    virtual ~NiTArray();
    NiPointer<BSTriShape>* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    void SetAt(unsigned int uiIndex, const NiPointer<BSTriShape>& element);
};

// src: PC_PDB_2019 0x141c5c050
void NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape> > >::SetAt(unsigned int uiIndex, const NiPointer<BSTriShape>& element)
{
    if (!(DAT_145c0bd80 & 1)) {
        DAT_145c0bd80 |= 1;
        DAT_145c0bd78.m_pObject = 0;
        FUN_142936bcc(FUN_142bfe240);
    }
    if (uiIndex >= m_usSize) {
        m_usSize = (unsigned short)(uiIndex + 1);
        if (element != DAT_145c0bd78)
            ++m_usESize;
    } else if (element != DAT_145c0bd78) {
        if (m_pBase[uiIndex] == DAT_145c0bd78)
            ++m_usESize;
    } else if (m_pBase[uiIndex] != DAT_145c0bd78) {
        --m_usESize;
    }
    m_pBase[uiIndex] = element;
}
}   // namespace f4m_141c5c050

// @f4 0x141c5c120
namespace f4m_141c5c120 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long DecRefCount() { long c = _InterlockedDecrement(&m_uiRefCount); if (c == 0) DeleteThis(); return c; }
    volatile long m_uiRefCount;  // 08
};

class NiGeometry : public NiRefObject
{
};

template <class T> class NiPointer
{
public:
    T* m_pObject;

    bool operator==(const NiPointer& p) const { return m_pObject == p.m_pObject; }
    bool operator!=(const NiPointer& p) const { return m_pObject != p.m_pObject; }
    NiPointer& operator=(const NiPointer& p)
    {
        T* old = m_pObject;
        T* next = p.m_pObject;
        if (old != next) {
            if (next)
                _InterlockedIncrement(&next->m_uiRefCount);
            m_pObject = next;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

extern "C" {
    extern unsigned int DAT_145c0bd90;
    extern NiPointer<NiGeometry> DAT_145c0bd88;
    void FUN_142bfe260();
    int FUN_142936bcc(void (*)());
}

template <class Element> class NiTNewInterface;
template <class Element, class Allocator> class NiTArray;

template <>
class NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry> > >
{
public:
    virtual ~NiTArray();
    NiPointer<NiGeometry>* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    void SetAt(unsigned int uiIndex, const NiPointer<NiGeometry>& element);
};

// src: PC_PDB_2019 0x141c5c120
void NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry> > >::SetAt(unsigned int uiIndex, const NiPointer<NiGeometry>& element)
{
    if (!(DAT_145c0bd90 & 1)) {
        DAT_145c0bd90 |= 1;
        DAT_145c0bd88.m_pObject = 0;
        FUN_142936bcc(FUN_142bfe260);
    }
    if (uiIndex >= m_usSize) {
        m_usSize = (unsigned short)(uiIndex + 1);
        if (element != DAT_145c0bd88)
            ++m_usESize;
    } else if (element != DAT_145c0bd88) {
        if (m_pBase[uiIndex] == DAT_145c0bd88)
            ++m_usESize;
    } else if (m_pBase[uiIndex] != DAT_145c0bd88) {
        --m_usESize;
    }
    m_pBase[uiIndex] = element;
}
}   // namespace f4m_141c5c120

// @f4 0x141c5c1f0
namespace f4m_141c5c1f0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void FUN_141c5c390(Object* object, uint32_t index);
void FUN_141c5c050(Object* object, uint32_t index, void* context);

uint32_t FUN_141c5c1f0(Object* object, uint32_t index, void* context)
{
    if (index >= object->count)
    {
        FUN_141c5c390(object, object->offset + index);
    }
    FUN_141c5c050(object, index, context);
    return index;
}
}   // namespace f4m_141c5c1f0

// @f4 0x141c5c240
namespace f4m_141c5c240 {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void FUN_141c5c4e0(Object* object, uint32_t index);
void FUN_141c5c120(Object* object, uint32_t index, void* context);

uint32_t FUN_141c5c240(Object* object, uint32_t index, void* context)
{
    if (index >= object->count)
    {
        FUN_141c5c4e0(object, object->offset + index);
    }
    FUN_141c5c120(object, index, context);
    return index;
}
}   // namespace f4m_141c5c240

// @f4 0x141c5c290
namespace f4m_141c5c290 {
// src: PC_PDB_2019 0x141c5c290 (Gamebryo/CoreLibs/NiParticle/NiPSysMeshEmitter.cpp)
// BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::SetSize: size 0 destroys every element;
// growing past the capacity allocates or reallocates (returning false when that fails), then constructs the new
// elements; shrinking destroys the extra ones.

// BSTArrayBase::~BSTArrayBase / BSTArrayHeapAllocator::~BSTArrayHeapAllocator (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* apBase);
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);

// BSTArrayHeapAllocator::Allocate / Reallocate (bound members; the shared header does not declare them yet).
bool FUN_141b10ff0(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
    uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// BSTArray<float, BSTArrayHeapAllocator> (the element; only its destructor is used here)
class NiPSysFloatArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~NiPSysFloatArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

// BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>
class NiPSysFloatArrayArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool FUN_141c5c290(uint32_t aiNewSize);

    // ConstructDefaultItems / DestructItems
    void FUN_141c5bd30(uint32_t auiStart, uint32_t auiCount);
    void FUN_141c5bf10(uint32_t auiStart, uint32_t auiCount);
};

bool NiPSysFloatArrayArray::FUN_141c5c290(uint32_t aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        NiPSysFloatArray* pData = (NiPSysFloatArray*)data;
        if (pData)
        {
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pData[i].~NiPSysFloatArray();
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else
    {
        uint32_t uiCapacity = capacity;
        if (aiNewSize > uiCapacity)
        {
            if (uiCapacity == 0)
                bResult = FUN_141b10ff0(this, aiNewSize, sizeof(NiPSysFloatArray));
            else
                bResult = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(NiPSysFloatArray));
            if (bResult)
                FUN_141c5bd30(size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            FUN_141c5bf10(aiNewSize, size - aiNewSize);
        }
        else
        {
            FUN_141c5bd30(size, aiNewSize - size);
        }
    }
    if (bResult)
        size = aiNewSize;
    return bResult;
}
}   // namespace f4m_141c5c290

// @f4 0x141c5c770
namespace f4m_141c5c770 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x54];
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
};

struct Arg1
{
	char pad00[0x54];
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
};

void FUN_141c64e00();

void FUN_141c5c770(Object* apThis, Arg1* apArg1)
{
	FUN_141c64e00();
	apArg1->u54 = apThis->u54;
	apArg1->u58 = apThis->u58;
	unsigned int v0 = apThis->u5c;
	apArg1->u5c = v0;
}
}   // namespace f4m_141c5c770

// @f4 0x141c5c7b0
namespace f4m_141c5c7b0 {
uint64_t FUN_141c64e40();
uint64_t FUN_141bb9fe0(uint64_t);
class DispatchInterface141c5c7b0_39 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c5c7b0_57 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c5c7b0_75 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141c5c7b0(uint64_t arg1, uint64_t arg2)
{
    FUN_141c64e40();
    FUN_141bb9fe0(arg2);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c5c7b0_39*>(value3)->Invoke(arg1 + 0x54, 4);
    *reinterpret_cast<uint64_t*>(value3 + 0x8) = (*reinterpret_cast<const uint64_t*>(value3 + 0x8) + callResult3);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141c5c7b0_57*>(value7)->Invoke(arg1 + 0x58, 4);
    *reinterpret_cast<uint64_t*>(value7 + 0x8) = (*reinterpret_cast<const uint64_t*>(value7 + 0x8) + callResult4);
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141c5c7b0_75*>(value11)->Invoke(arg1 + 0x5c, 4);
    *reinterpret_cast<uint64_t*>(value11 + 0x8) = (*reinterpret_cast<const uint64_t*>(value11 + 0x8) + callResult5);
    return callResult5;
}
}   // namespace f4m_141c5c7b0

// @f4 0x141c5c850
namespace f4m_141c5c850 {
struct Object;

struct Object
{
	char pad00[0x30];
	unsigned __int64 u30;
};

unsigned __int64 FUN_141c64ee0();
unsigned __int64 FUN_141bba1a0(unsigned __int64);

void FUN_141c5c850(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = FUN_141c64ee0();
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = FUN_141bba1a0(auiArg1);
	unsigned __int64 v1 = r1;
	apThis->u30 = v1;
}
}   // namespace f4m_141c5c850

// @f4 0x141c5c890
namespace f4m_141c5c890 {
void FUN_141c64f10();

void FUN_141c5c890(void)
{
    FUN_141c64f10();
    return;
}
}   // namespace f4m_141c5c890

// @f4 0x141c5c8a0
namespace f4m_141c5c8a0 {
uint64_t FUN_141c64f60();
class DispatchInterface141c5c8a0_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141c5c8a0_3e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c5c8a0_5c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c5c8a0_7a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141c5c8a0(uint64_t arg1, uint64_t arg2)
{
    FUN_141c64f60();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    reinterpret_cast<DispatchInterface141c5c8a0_24*>(arg2)->Invoke(value3);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c5c8a0_3e*>(value5)->Invoke(arg1 + 0x54, 4);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult3);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141c5c8a0_5c*>(value9)->Invoke(arg1 + 0x58, 4);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = (*reinterpret_cast<const uint64_t*>(value9 + 0x8) + callResult4);
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141c5c8a0_7a*>(value13)->Invoke(arg1 + 0x5c, 4);
    *reinterpret_cast<uint64_t*>(value13 + 0x8) = (*reinterpret_cast<const uint64_t*>(value13 + 0x8) + callResult5);
    return callResult5;
}
}   // namespace f4m_141c5c8a0

// @f4 0x141c5caa0
namespace f4m_141c5caa0 {
struct BSFixedString141c5caa0;
struct InheritVelocityModifier141c5caa0;

extern "C" {
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_142b57d10;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern const char DAT_142e25fe8;
extern BSFixedString141c5caa0 DAT_1458d4170;

void FUN_141b41d40(BSFixedString141c5caa0* str, const char* value);
void FUN_142936bcc(void* arg);
void FUN_141c651d0(InheritVelocityModifier141c5caa0* self, const BSFixedString141c5caa0* name, int count);
}

struct Vector141c5caa0 {
    float x;              
    float y;              
    float z;              

    inline Vector141c5caa0() : x(DAT_145c08da0), y(DAT_145c08da4), z(DAT_145c08da8) {}
};

struct InheritVelocityModifier141c5caa0 {
    const void* dispatch;          
    uint64_t unk08;                
    uint64_t unk10;                
    uint64_t unk18;                
    uint64_t unk20;                
    uint64_t unk28;                
    uint64_t unk30;                
    Vector141c5caa0 unk38;         
    Vector141c5caa0 unk44;         
    float unk50;                   
    float unk54;                   
    float unk58;                   
    float unk5c;                   
};

InheritVelocityModifier141c5caa0* FUN_141c5caa0(InheritVelocityModifier141c5caa0* self)
{
    uint32_t flags = DAT_1458d4178;
    if ((flags & 1) == 0) {
        DAT_1458d4178 = flags | 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }
    FUN_141c651d0(self, &DAT_1458d4170, 1000);
    self->dispatch = &DAT_142e25fe8;
    self->unk30 = 0;
    self->unk38.Vector141c5caa0::Vector141c5caa0();
    self->unk44.Vector141c5caa0::Vector141c5caa0();
    self->unk50 = 3.4028234663852886e38f;
    self->unk54 = 1.0f;
    self->unk58 = 1.0f;
    self->unk5c = 0.0f;
    return self;
}
}   // namespace f4m_141c5caa0

// @f4 0x141c5cba0
namespace f4m_141c5cba0 {
struct C {
    long long unk00, unk08, unk10, unk18, unk20, unk28;
    long long value;                 // 0x30
};

// src: reasoned - trivial 8-byte field setter at offset 0x30
void FUN_141c5cba0(C* self, long long value)
{
    self->value = value;
}
}   // namespace f4m_141c5cba0

// @f4 0x141c5cc70
namespace f4m_141c5cc70 {
// src: reasoned. Component-wise equality of two points (the engine's NiPoint3 comparison, inlined).
inline bool SamePoint(const NiPoint3& a, const NiPoint3& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

// src: RTTI (.?AVBSPSysInheritVelocityModifier@@); compared fields from this function
class BSPSysInheritVelocityModifier {
public:
    virtual ~BSPSysInheritVelocityModifier();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    NiPoint3 value38;   // 38
    NiPoint3 value44;   // 44
    float value50;      // 50
    float value54;      // 54
    float value58;      // 58
    float value5C;      // 5C
};

// src: modding community (NiParticleInfo: velocity first, 0x20 bytes each)
struct InheritVelocityParticleInfo {
    NiPoint3 velocity;  // 00
    uint8_t unk0C[0x14];
};

// src: modding community (NiPSysData: its particle infos at +0x90)
struct InheritVelocityParticleData {
    uint8_t unk00[0x90];
    InheritVelocityParticleInfo* particleInfo;  // 90
};

// src: modding community (NiClamp, inlined)
inline float Clamp(float value, float low, float high)
{
    if (value > high) {
        return high;
    }
    if (!(value >= low)) {
        return low;
    }
    return value;
}

// src: modding community (NiPoint3 arithmetic, inlined)
inline NiPoint3 operator*(const NiPoint3& point, float scale)
{
    NiPoint3 result = { point.x * scale, point.y * scale, point.z * scale };
    return result;
}

inline NiPoint3 operator+(const NiPoint3& point, const NiPoint3& other)
{
    NiPoint3 result = { point.x + other.x, point.y + other.y, point.z + other.z };
    return result;
}

float FUN_141b12e50(float low, float high);  // a random number in [low, high] (NiRandom-style)

// src: modding community (NiPSysModifier::Initialize(data, index), slot 41, overridden by BSPSysInheritVelocityModifier)
// and RTTI. With the chance at +0x54 (percent), adds the velocity at +0x44 times a random factor around +0x58 (varied by
// the fraction at +0x5C, the low end clamped to [0, FLT_MAX]) to the new particle's velocity.
void Initialize(BSPSysInheritVelocityModifier* modifier, InheritVelocityParticleData* data, unsigned short index)
{
    NiPoint3& velocity = data->particleInfo[index].velocity;
    if (!(FUN_141b12e50(0.0f, 100.0f) >= modifier->value54)) {
        float variation = modifier->value58 * modifier->value5C;
        float low = modifier->value58 - variation;
        float clamped = Clamp(low, 0.0f, FLT_MAX);
        float factor = FUN_141b12e50(clamped, modifier->value58 + variation);
        velocity = velocity + modifier->value44 * factor;
    }
}
}   // namespace f4m_141c5cc70

// @f4 0x141c5cd30
namespace f4m_141c5cd30 {
struct Object;

struct Object
{
	char pad00[0x44];
	float f44;
	float f48;
	float f4c;
	unsigned int u50;
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void FUN_141c5cd30(Object* apThis)
{
	apThis->u50 = 0x7f7fffff;
	apThis->f44 = DAT_145c08da0;
	apThis->f48 = DAT_145c08da4;
	float v0 = DAT_145c08da8;
	apThis->f4c = v0;
}
}   // namespace f4m_141c5cd30

// @f4 0x141c5cd70
namespace f4m_141c5cd70 {
class NiObject;
class NiAVObject;
class NiCloningProcess;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    bool GetAt(K akKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t uiUnk00;
    unsigned int uiSize;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class and member names)
class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
};

// src: PC_PDB_2019 (class name)
class NiPSysModifier {
public:
    virtual ~NiPSysModifier();
    virtual void ProcessClone(NiCloningProcess& kCloning);

    uint8_t unk08[0x30 - 0x08];
};

// src: PC_PDB_2019 (class and member names)
class BSPSysInheritVelocityModifier : public NiPSysModifier {
public:
    virtual void ProcessClone(NiCloningProcess& arCloning);

    NiAVObject* pEmitter;   // +0x30
    float afRest[10];
};

// src: PC_PDB_2019 0x141c5cd70
void BSPSysInheritVelocityModifier::ProcessClone(NiCloningProcess& arCloning)
{
    NiPSysModifier::ProcessClone(arCloning);
    NiObject* pkClone = nullptr;
    arCloning.m_kCloneMap.GetAt(reinterpret_cast<NiObject*>(this), pkClone);
    BSPSysInheritVelocityModifier* pkDest = reinterpret_cast<BSPSysInheritVelocityModifier*>(pkClone);
    NiObject* pkClonedEmitter = nullptr;
    arCloning.m_kCloneMap.GetAt(reinterpret_cast<NiObject*>(pEmitter), pkClonedEmitter);
    pkDest->pEmitter = reinterpret_cast<NiAVObject*>(pkClonedEmitter);
}
}   // namespace f4m_141c5cd70

// @f4 0x141c5ce80
namespace f4m_141c5ce80 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c5ca10();

void FUN_141c5ce80(void)
{
    FUN_141c5ca10();
    return;
}
}   // namespace f4m_141c5ce80

// @f4 0x141c5ce90
namespace f4m_141c5ce90 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141c65250(void* object);

// src: RTTI (BSPSysInheritVelocityModifier, vtable slot 0 is its scalar deleting destructor)
class BSPSysInheritVelocityModifier
{
public:
	virtual ~BSPSysInheritVelocityModifier() { FUN_141c65250(this); }

	void* FUN_141c5ce90(unsigned int flags);
};

void* BSPSysInheritVelocityModifier::FUN_141c5ce90(unsigned int flags)
{
	this->BSPSysInheritVelocityModifier::~BSPSysInheritVelocityModifier();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141c5ce90

// @f4 0x141c5cf30
namespace f4m_141c5cf30 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bda0;

class BSPSysInheritVelocityModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysInheritVelocityModifier::GetRTTI() const
{
    return &DAT_145c0bda0;
}
}   // namespace f4m_141c5cf30

// @f4 0x141c5cf40
namespace f4m_141c5cf40 {
struct Value
{
    uint32_t elements[3];
};

void FUN_141c5cf40(Value* destination, const Value* source)
{
    *destination = *source;
}
}   // namespace f4m_141c5cf40
