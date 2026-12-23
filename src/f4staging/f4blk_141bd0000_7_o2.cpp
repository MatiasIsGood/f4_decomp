// src/f4staging/f4blk_141bd0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x141bd7040
namespace f4m_141bd7040 {
typedef uint64_t (*StoredCallback1)();
typedef void (*StoredCallback2)(uint64_t, uint64_t);

void FUN_141bd7040(int64_t *argument1,uint16_t argument2,int64_t argument3,int64_t argument4)



{

  int64_t value1;

  

  value1 = (*reinterpret_cast<const StoredCallback1*>((*argument1 + 0x128)))();

  if (value1 != 0) {

    (*reinterpret_cast<const StoredCallback2*>((*argument1 + 0x130)))((uint64_t)(argument1), (uint64_t)(0));

  }

  *(uint16_t *)(argument1 + 0x10) = argument2;

  argument1[0x11] = argument3;

  argument1[0x12] = argument4;

  return;

}
}   // namespace f4m_141bd7040

// @f4 0x141bd70b0
namespace f4m_141bd70b0 {
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

void NiFree(void* pMemory);

class NiObjectGroup
{
public:
    ~NiObjectGroup();

    uint32_t m_uiSize;       // 0x00, set by the constructor (guess name)
    void*    m_pvBuffer;     // 0x08, NiMalloc'd, freed by the destructor (guess name)
    void*    m_pvFree;       // 0x10 (guess name)
    uint32_t m_uiRefCount;   // 0x18

    // Inline in the source (no out-of-line copy); delete expands to dtor + Deallocate.

    void DecRefCount()
    {
        if (--m_uiRefCount == 0)
        {
            this->~NiObjectGroup();
            MemoryManager::GetSingleton().Deallocate(this, false);
        }
    }
};

// Virtual slots before the group accessor are placeholders; GetGroup (slot 0x128) is a reasoned name.
class NiTriStripsData
{
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot0A();
    virtual void VSlot0B();
    virtual void VSlot0C();
    virtual void VSlot0D();
    virtual void VSlot0E();
    virtual void VSlot0F();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot1A();
    virtual void VSlot1B();
    virtual void VSlot1C();
    virtual void VSlot1D();
    virtual void VSlot1E();
    virtual void VSlot1F();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual NiObjectGroup* GetGroup();   // slot 0x128

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint16_t m_usTriangles;              // 0x70, NiTriBasedGeomData triangle count
    uint16_t usUnknown72;                // meaning unknown
    uint32_t uiUnknown74;                // meaning unknown
    uint64_t uiUnknown78;                // meaning unknown
    uint16_t m_usStrips;                 // 0x80
    uint16_t usUnknown82;                // meaning unknown
    uint32_t uiUnknown84;                // meaning unknown
    uint16_t* m_pusStripLengths;         // 0x88
    uint16_t* m_pusStripLists;           // 0x90

    void Replace(unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists);
};

// src: PC_PDB_2019 0x141bd70b0
void NiTriStripsData::Replace(unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists)
{
    if (GetGroup())
    {
        if (pusStripLengths != m_pusStripLengths)
            GetGroup()->DecRefCount();
        if (pusStripLists != m_pusStripLists)
            GetGroup()->DecRefCount();
    }
    else
    {
        if (pusStripLengths != m_pusStripLengths)
            NiFree(m_pusStripLengths);
        if (pusStripLists != m_pusStripLists)
            NiFree(m_pusStripLists);
    }

    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;

    m_usTriangles = 0;
    for (unsigned short i = 0; i < usStrips; i++)
        m_usTriangles += pusStripLengths[i] - 2;
}
}   // namespace f4m_141bd70b0

// @f4 0x141bd7220
namespace f4m_141bd7220 {
extern "C" void FUN_141bd7220(void* self, uint16_t* out0, uint64_t* out1, uint64_t* out2, uint32_t* out3)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *out0 = *reinterpret_cast<uint16_t*>(p + 0x80);
    *out1 = *reinterpret_cast<uint64_t*>(p + 0x88);
    *out2 = *reinterpret_cast<uint64_t*>(p + 0x90);
    uint16_t a = *reinterpret_cast<uint16_t*>(p + 0x70);
    uint16_t b = *reinterpret_cast<uint16_t*>(p + 0x80);
    *out3 = static_cast<uint32_t>(static_cast<uint16_t>(a + b + b));
}
}   // namespace f4m_141bd7220

// @f4 0x141bd7260
namespace f4m_141bd7260 {
// Returns the base strip index.  src: traced callee
extern "C" int FUN_141b94ea0(void* self);

// The strip data object.  src: RTTI (NiTriStripsData)
struct NiTriStripsData {
    uint8_t m_pad00[0x70];
    uint16_t m_uField70;   // +0x70
    uint8_t m_pad72[0x0e];
    uint16_t m_uField80;   // +0x80
};

// Returns the total index count.
// src: RTTI (NiTriStripsData, virtual function slot 36)
int FUN_141bd7260(NiTriStripsData* self)
{
    uint16_t& uField80 = self->m_uField80;
    uint16_t uSum = (uint16_t)(uField80 + uField80 + self->m_uField70);
    uint32_t uCount = (uint32_t)(uSum + uField80) * 2;

    return FUN_141b94ea0(self) + uCount;
}
}   // namespace f4m_141bd7260

// @f4 0x141bd72b0
namespace f4m_141bd72b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141bc9a60(void*, int);

void* FUN_141bd72b0(void* apArg1, int apArg2)
{
    FUN_141bc9a60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141bd72b0

// @f4 0x141bd7310
namespace f4m_141bd7310 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiTriStripsData;

void FUN_141bd6ea0(NiTriStripsData* object);  // NiTriStripsData's destructor

// src: RTTI (slot 0 of NiTriStripsData's vtable, .?AVNiTriStripsData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiTriStripsData* object, unsigned int flags)
{
    FUN_141bd6ea0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bd7310

// @f4 0x141bd73a0
namespace f4m_141bd73a0 {
extern "C" void FUN_141bc9a60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141bd73a0 {
    uint8_t unk00[0x18];
    int32_t refCount;
};

extern "C" void FUN_141bd73a0(Cls_141bd73a0* self)
{
    if (--self->refCount != 0) {
        return;
    }
    FUN_141bc9a60(self);
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, self, false);
}
}   // namespace f4m_141bd73a0

// @f4 0x141bd73f0
namespace f4m_141bd73f0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a598;

class NiTriStripsData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTriStripsData::GetRTTI() const
{
    return &DAT_145c0a598;
}
}   // namespace f4m_141bd73f0

// @f4 0x141bd7400
namespace f4m_141bd7400 {
struct Object_141bd7400 {
    char unk00[0x70];
    unsigned short base;    // 70
    char unk72[0xe];
    unsigned short pairs;   // 80
};

// src: reasoned; the base count plus two per pair. Name unknown.
int FUN_141bd7400(const Object_141bd7400* object)
{
    return object->base + object->pairs * 2;
}
}   // namespace f4m_141bd7400

// @f4 0x141bd7410
namespace f4m_141bd7410 {
class NiTriStripsData;

NiTriStripsData* FUN_141bd7410(NiTriStripsData* self)
{
    return self;
}
}   // namespace f4m_141bd7410

// @f4 0x141bd7420
namespace f4m_141bd7420 {
class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int*) throw();

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ScopedContext_141bd7420
{
    explicit ScopedContext_141bd7420(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedContext_141bd7420() throw() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class NiTriShape_Base_FUN_141bc9be0
{
public:
    NiTriShape_Base_FUN_141bc9be0() throw();
    virtual void Slot0() throw();
    char pad08[0x150 - 8];
};

class NiTriStrips;
void FUN_141bc9af0(NiTriStrips* self, NiTriStrips* clone, void* process) throw();

class NiTriStrips : public NiTriShape_Base_FUN_141bc9be0
{
public:
    NiTriStrips() throw() {}
    virtual void Slot1() throw();
    virtual void Slot2() throw();
    virtual void Slot3() throw();
    virtual void Slot4() throw();
    virtual void Slot5() throw();
    virtual void Slot6() throw();
    virtual void Slot7() throw();
    virtual void Slot8() throw();
    virtual void Slot9() throw();
    virtual void Slot10() throw();
    virtual void Slot11() throw();
    virtual void Slot12() throw();
    virtual void Slot13() throw();
    virtual void Slot14() throw();
    virtual void Slot15() throw();
    virtual void Slot16() throw();
    virtual void Slot17() throw();
    virtual void Slot18() throw();
    virtual void Slot19() throw();
    virtual void Slot20() throw();
    virtual void Slot21() throw();
    virtual void Slot22() throw();
    virtual void Slot23() throw();
    virtual void Slot24() throw();
    virtual void Slot25() throw();

    NiTriStrips* FUN_141bd7420(void* process);

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0x10, true);
    }
};

NiTriStrips* NiTriStrips::FUN_141bd7420(void* process)
{
    ScopedContext_141bd7420 scope(0x3b);
    NiTriStrips* clone = new NiTriStrips();
    FUN_141bc9af0(this, clone, process);
    return clone;
}
}   // namespace f4m_141bd7420

// @f4 0x141bd7500
namespace f4m_141bd7500 {
// src: PC_PDB_2019 0x141bd7500
class NiStream;

class NiTriStrips
{
public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

extern bool FUN_141bc9b00(NiTriStrips* geometry, NiStream& kStream);

// src: PC_PDB_2019 0x141bd7500
bool NiTriStrips::RegisterStreamables(NiStream& kStream)
{
    return FUN_141bc9b00(this, kStream);
}
}   // namespace f4m_141bd7500

// @f4 0x141bd7510
namespace f4m_141bd7510 {
void FUN_141bc9b10();

void FUN_141bd7510(void)
{
    FUN_141bc9b10();
    return;
}
}   // namespace f4m_141bd7510

// @f4 0x141bd7520
namespace f4m_141bd7520 {
void FUN_141bc9b20();

void FUN_141bd7520(void)
{
    FUN_141bc9b20();
    return;
}
}   // namespace f4m_141bd7520

// @f4 0x141bd7530
namespace f4m_141bd7530 {
void FUN_141bc9b30();

void FUN_141bd7530(void)
{
    FUN_141bc9b30();
    return;
}
}   // namespace f4m_141bd7530

// @f4 0x141bd7540
namespace f4m_141bd7540 {
void FUN_141bc9b40();

void FUN_141bd7540(void)
{
    FUN_141bc9b40();
    return;
}
}   // namespace f4m_141bd7540

// @f4 0x141bd7550
namespace f4m_141bd7550 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The object's base part; its constructor is the shared one.  src: reasoned name
struct ObjectBase141bc9be0 {
    void** vtable;
    char unknown008[0x148];
};

void FUN_141bc9be0(ObjectBase141bc9be0* base) throw();

// src: RTTI NiTriStrips
extern void* DAT_142e1b088[];

// src: RTTI NiTriStrips
struct NiTriStrips : ObjectBase141bc9be0 {
    NiTriStrips()
    {
        FUN_141bc9be0(this);
        vtable = DAT_142e1b088;
    }
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~ContextScope() { DAT_146a8c9c0 = saved; }
};

// Creates a NiTriStrips (16-byte aligned) with the thread context set to 0x3b.
NiTriStrips* FUN_141bd7550()
{
    ContextScope scope(0x3b);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiTriStrips), 0x10, true);
    if (memory)
        return new (memory) NiTriStrips();
    return nullptr;
}
}   // namespace f4m_141bd7550

// @f4 0x141bd7600
namespace f4m_141bd7600 {
struct Ptr {
    void* p;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142e1b088[];

void FUN_141b0f450(void*, void*) throw();
void* Allocate(void*, int, int, int);
void* FUN_141bd69e0(void*, uint16_t, Ptr, Ptr, Ptr, Ptr, uint32_t, uint16_t, uint16_t, void*, void*);
void FUN_141bc9bb0(void*, void*) throw();

void* FUN_141bd7600(void* self, uint16_t usVertices, Ptr pkVertex, Ptr pkNormal, Ptr pkColor, Ptr pkTexture, uint32_t eNBTMethod, uint16_t usTriangles, uint16_t usStrips, void* pusStripLengths, void* pusStripLists)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* data = DAT_1438cc980.Allocate(0xa0, 0, false);
    FUN_141bc9bb0(self, data ? FUN_141bd69e0(data, usVertices, pkVertex, pkNormal, pkColor, pkTexture, eNBTMethod, usTriangles, usStrips, pusStripLengths, pusStripLists) : data);
    ((void**)self)[0] = DAT_142e1b088;
    return self;
}
}   // namespace f4m_141bd7600

// @f4 0x141bd7700
namespace f4m_141bd7700 {
struct Ptr {
    void* p;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142e1b088[];

void FUN_141b0f450(void*, void*) throw();
void* FUN_141bd6a80(void*, uint16_t, Ptr, Ptr, Ptr, uint16_t, uint16_t, void*, void*);
void FUN_141bc9bb0(void*, void*) throw();

void* FUN_141bd7700(void* self, uint16_t usVertices, Ptr pkVertex, Ptr pkColor, Ptr pkTexture, uint16_t usTriangles, uint16_t usStrips, void* pusStripLengths, void* pusStripLists)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* data = DAT_1438cc980.Allocate(0xa0, 0, false);
    if (data)
    {
        data = FUN_141bd6a80(data, usVertices, pkVertex, pkColor, pkTexture, usTriangles, usStrips, pusStripLengths, pusStripLists);
    }
    FUN_141bc9bb0(self, data);
    ((void**)self)[0] = DAT_142e1b088;
    return self;
}
}   // namespace f4m_141bd7700

// @f4 0x141bd77e0
namespace f4m_141bd77e0 {
struct ConstructedObject;

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const char DAT_142e1b088;  // vtable of NiTriStrips (src: RTTI)

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // src: symbol map (MemoryManager::Allocate)

struct StripData_141bd77e0;

struct Handle_141bd77e0 {
    uint64_t value;
};
StripData_141bd77e0* FUN_141bd6b10(StripData_141bd77e0* data, uint16_t count, Handle_141bd77e0 arg2, Handle_141bd77e0 arg3,
                                   uint64_t arg4, uint32_t arg5, uint16_t arg6, uint16_t arg7,
                                   uint64_t arg8, uint64_t arg9);

struct ConstructedObject_141bd77e0 {
    const void* vtable;
};
void FUN_141bc9bb0(ConstructedObject*);

ConstructedObject_141bd77e0* FUN_141bd77e0(ConstructedObject_141bd77e0* self, uint16_t count, Handle_141bd77e0 arg2, Handle_141bd77e0 arg3,
                                      uint64_t arg4, uint32_t arg5, uint16_t arg6, uint16_t arg7,
                                      uint64_t arg8, uint64_t arg9)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    StripData_141bd77e0* data = (StripData_141bd77e0*)FUN_141b0efd0(&DAT_1438cc980, 0xa0, 0, false);
    if (data)
        data = FUN_141bd6b10(data, count, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    ((void (*)(ConstructedObject_141bd77e0*, StripData_141bd77e0*))FUN_141bc9bb0)(self, data);
    self->vtable = (decltype(self->vtable))&DAT_142e1b088;
    return self;
}
}   // namespace f4m_141bd77e0

// @f4 0x141bd78c0
namespace f4m_141bd78c0 {
struct NiGeometryData_TptrAllocation_NiPoint3 { // src: reasoned
    void* ptr;
};

struct NiGeometryData_TptrAllocation_NiPoint2 { // src: reasoned
    void* ptr;
};

extern const unsigned char DAT_142e1b088[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void* FUN_141b0f450(void* cbuffer, void* pInitFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void* FUN_141b0efd0(void* cbuffer, unsigned int size, unsigned __int64 alignment, int unknown); // MemoryManager::Allocate // src: PDB 1.10.155
void* FUN_141bd6bb0( // NiTriStripsData::NiTriStripsData // src: PDB 1.10.155
    void* pData,
    unsigned short usVertices,
    NiGeometryData_TptrAllocation_NiPoint3 pkVertex,
    NiGeometryData_TptrAllocation_NiPoint2 pkTexture,
    unsigned short usTriangles,
    unsigned short usStrips,
    unsigned short* pusStripLengths,
    unsigned short* pusStripLists);
void* FUN_141bc9bb0(void* pThis, void* pData); // NiTriBasedGeom::NiTriBasedGeom // src: PDB 1.10.155

// NiTriBasedGeom // src: PDB 1.10.155
struct NiTriBasedGeom {
    void** __vftable; // 0x00
};

// NiTriStrips // src: PDB 1.10.155
struct NiTriStrips : NiTriBasedGeom {
    NiTriStrips* FUN_141bd78c0(
        unsigned short usVertices,
        NiGeometryData_TptrAllocation_NiPoint3 pkVertex,
        NiGeometryData_TptrAllocation_NiPoint2 pkTexture,
        unsigned short usTriangles,
        unsigned short usStrips,
        unsigned short* pusStripLengths,
        unsigned short* pusStripLists);
};

// NiTriStrips constructor // src: PDB 1.10.155
NiTriStrips* NiTriStrips::FUN_141bd78c0(
    unsigned short usVertices,
    NiGeometryData_TptrAllocation_NiPoint3 pkVertex,
    NiGeometryData_TptrAllocation_NiPoint2 pkTexture,
    unsigned short usTriangles,
    unsigned short usStrips,
    unsigned short* pusStripLengths,
    unsigned short* pusStripLists)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450((void*)&DAT_1438cc980, (void*)&DAT_1438cce00);
    }
    void* pData = FUN_141b0efd0((void*)&DAT_1438cc980, 0xa0, 0, 0);
    if (pData != nullptr) {
        pData = FUN_141bd6bb0(
            pData,
            usVertices,
            pkVertex,
            pkTexture,
            usTriangles,
            usStrips,
            pusStripLengths,
            pusStripLists);
    }
    FUN_141bc9bb0(this, pData);
    this->__vftable = (void**)&DAT_142e1b088;
    return this;
}
}   // namespace f4m_141bd78c0

// @f4 0x141bd7980
namespace f4m_141bd7980 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);

struct Handle_141bd7980 { void* p; };

class NiTriStripsData_FUN_141bd6c40
{
public:
    NiTriStripsData_FUN_141bd6c40(uint16_t verts, Handle_141bd7980 a, Handle_141bd7980 b, void* c, uint32_t e,
                                  uint16_t f, uint16_t g, void* h, void* i) throw();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
    static void operator delete(void* memory);

    char pad[0xa0];
};

class NiTriBasedGeom_FUN_141bc9bb0
{
public:
    NiTriBasedGeom_FUN_141bc9bb0(NiTriStripsData_FUN_141bd6c40* data) throw();
    virtual ~NiTriBasedGeom_FUN_141bc9bb0();
};

// src: RTTI (class name)
class NiTriStrips : public NiTriBasedGeom_FUN_141bc9bb0
{
public:
    NiTriStrips(uint16_t verts, Handle_141bd7980 a, Handle_141bd7980 b, void* c, uint32_t e,
                uint16_t f, uint16_t g, void* h, void* i);
    virtual ~NiTriStrips();
};

NiTriStrips::NiTriStrips(uint16_t verts, Handle_141bd7980 a, Handle_141bd7980 b, void* c, uint32_t e,
                         uint16_t f, uint16_t g, void* h, void* i)
    : NiTriBasedGeom_FUN_141bc9bb0(new NiTriStripsData_FUN_141bd6c40(verts, a, b, c, e, f, g, h, i))
{
}
}   // namespace f4m_141bd7980

// @f4 0x141bd7b20
namespace f4m_141bd7b20 {
extern const unsigned char DAT_142e1b088[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// MemoryManager::UpdateInitState(&buffer, &initFence)
void FUN_141b0f450(unsigned char* buffer, unsigned* initFence);
// MemoryManager::Allocate(&buffer, size, alignment, zeroFill)
void* FUN_141b0efd0(unsigned char* buffer, unsigned size, unsigned alignment, unsigned zeroFill);

// src: PDB 1.10.155
struct NiPoint3;

// src: PDB 1.10.155
struct NiGeometryData
{
    template <class T>
    struct TPtrAllocation
    {
        T* Ptr;
    };
};

// NiTriStripsData::NiTriStripsData
void* FUN_141bd6d50(void* data, unsigned short usVertices,
                    NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                    NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, int eNBTMethod,
                    unsigned short usTriangles, unsigned short usStrips,
                    unsigned short* pusStripLengths, unsigned short* pusStripLists);
// NiTriBasedGeom::NiTriBasedGeom
void FUN_141bc9bb0(void* geom, void* data);

// src: PDB 1.10.155
class NiTriStrips
{
public:
    // src: PDB 1.10.155
    NiTriStrips(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, int eNBTMethod,
                unsigned short usTriangles, unsigned short usStrips,
                unsigned short* pusStripLengths, unsigned short* pusStripLists);

    const void* vftable; // 0x00
};

NiTriStrips::NiTriStrips(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                         NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, int eNBTMethod,
                         unsigned short usTriangles, unsigned short usStrips,
                         unsigned short* pusStripLengths, unsigned short* pusStripLists)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    void* data = FUN_141b0efd0(DAT_1438cc980, 0xA0, 0, 0);
    if (data != nullptr)
        data = FUN_141bd6d50(data, usVertices, pkVertex, pkNormal, eNBTMethod, usTriangles, usStrips,
                             pusStripLengths, pusStripLists);

    FUN_141bc9bb0(this, data);
    vftable = DAT_142e1b088;
}
}   // namespace f4m_141bd7b20

// @f4 0x141bd7bf0
namespace f4m_141bd7bf0 {
struct Ptr {
    void* p;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142e1b088[];

void FUN_141b0f450(void*, void*) throw();
void* FUN_141bd6de0(void*, uint16_t, Ptr, uint16_t, uint16_t, void*, void*);
void FUN_141bc9bb0(void*, void*) throw();

void* FUN_141bd7bf0(void* self, uint16_t usVertices, Ptr pkVertex, uint16_t usTriangles, uint16_t usStrips, void* pusStripLengths, void* pusStripLists)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* data = DAT_1438cc980.Allocate(0xa0, 0, false);
    if (data)
    {
        data = FUN_141bd6de0(data, usVertices, pkVertex, usTriangles, usStrips, pusStripLengths, pusStripLists);
    }
    FUN_141bc9bb0(self, data);
    ((void**)self)[0] = DAT_142e1b088;
    return self;
}
}   // namespace f4m_141bd7bf0

// @f4 0x141bd7cb0
namespace f4m_141bd7cb0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141bc9bb0(ConstructedObject* object);

extern const char DAT_142e1b088;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141bd7cb0(ConstructedObject* object)
{
    FUN_141bc9bb0(object);
    object->vtable = &DAT_142e1b088;
    return object;
}
}   // namespace f4m_141bd7cb0

// @f4 0x141bd7ce0
namespace f4m_141bd7ce0 {
struct DispatchObject141bd7ce0 { const void* dispatch; };
extern const char DAT_142e1b088[];
void FUN_141bc9be0(DispatchObject141bd7ce0* self);

DispatchObject141bd7ce0* FUN_141bd7ce0(DispatchObject141bd7ce0* self)
{
    FUN_141bc9be0(self);
    self->dispatch = DAT_142e1b088;
    return self;
}
}   // namespace f4m_141bd7ce0

// @f4 0x141bd7d30
namespace f4m_141bd7d30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141bc9b50(void*, int);

void* FUN_141bd7d30(void* apArg1, int apArg2)
{
    FUN_141bc9b50(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141bd7d30

// @f4 0x141bd7d90
namespace f4m_141bd7d90 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a5b0;

class NiTriStrips {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTriStrips::GetRTTI() const
{
    return &DAT_145c0a5b0;
}
}   // namespace f4m_141bd7d90

// @f4 0x141bd7da0
namespace f4m_141bd7da0 {
class NiTriStrips;

NiTriStrips* FUN_141bd7da0(NiTriStrips* self)
{
    return self;
}
}   // namespace f4m_141bd7da0

// @f4 0x141bd7ea0
namespace f4m_141bd7ea0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
};

void FUN_141b963c0();

void FUN_141bd7ea0(Object* apThis, Arg1* apArg1)
{
	FUN_141b963c0();
	apArg1->u18 = apThis->u18;
	apArg1->u1c = apThis->u1c;
	apArg1->u20 = apThis->u20;
	unsigned int v0 = apThis->u24;
	apArg1->u24 = v0;
}
}   // namespace f4m_141bd7ea0

// @f4 0x141bd7ee0
namespace f4m_141bd7ee0 {
// The binary input of a stream.
struct StreamInput_141bd7ee0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual uint64_t Read(void* buffer, uint32_t size); // slot 5

    uint64_t position; // 0x08
};

// src: RTTI
class NiStream
{
public:
    // Reads raw bytes and advances the position.
    void ReadBytes(void* buffer, uint32_t size)
    {
        StreamInput_141bd7ee0* in = input;
        in->position += in->Read(buffer, size);
    }

    uint8_t                unk000[0x398];
    StreamInput_141bd7ee0* input; // 0x398
};

struct Object_141bd7ee0
{
    void FUN_141bd7ee0(NiStream* stream);

    uint8_t  unk00[0x18];
    uint32_t unk18; // 0x18
    uint32_t unk1C; // 0x1C
    uint32_t unk20; // 0x20
    uint32_t unk24; // 0x24
};

void FUN_141b96400(Object_141bd7ee0* object, NiStream* stream); // base class load

// Loads the base, then four 32-bit values.
void Object_141bd7ee0::FUN_141bd7ee0(NiStream* stream)
{
    FUN_141b96400(this, stream);
    stream->ReadBytes(&unk18, 4);
    stream->ReadBytes(&unk1C, 4);
    stream->ReadBytes(&unk20, 4);
    stream->ReadBytes(&unk24, 4);
}
}   // namespace f4m_141bd7ee0

// @f4 0x141bd7f90
namespace f4m_141bd7f90 {
void FUN_141b96440();

void FUN_141bd7f90(void)
{
    FUN_141b96440();
    return;
}
}   // namespace f4m_141bd7f90

// @f4 0x141bd7fa0
namespace f4m_141bd7fa0 {
void FUN_141b96450();

void FUN_141bd7fa0(void)
{
    FUN_141b96450();
    return;
}
}   // namespace f4m_141bd7fa0

// @f4 0x141bd7fb0
namespace f4m_141bd7fb0 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVNiVectorExtraData@@); the fields this function streams
struct NiVectorExtraDataStreamView {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t value18;  // 18
    uint32_t value1C;  // 1C
    uint32_t value20;  // 20
    uint32_t value24;  // 24
};

void FUN_141b964a0(NiVectorExtraDataStreamView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiVectorExtraData) and RTTI. Streams the base part, then
// 4 fields in the order the format keeps them.
void SaveBinary(NiVectorExtraDataStreamView* object, PairStream& stream)
{
    FUN_141b964a0(object, stream);
    PairSaveBinary(stream, object->value18);
    PairSaveBinary(stream, object->value1C);
    PairSaveBinary(stream, object->value20);
    PairSaveBinary(stream, object->value24);
}
}   // namespace f4m_141bd7fb0
