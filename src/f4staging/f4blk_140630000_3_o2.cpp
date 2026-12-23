// src/f4staging/f4blk_140630000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140633030
namespace f4m_140633030 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_140633030(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_140633030

// @f4 0x140633070
namespace f4m_140633070 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void unk01();
    virtual void blockFree(void* block, int32_t size); // slot 2
};

// src: Havok (hkMemoryRouter)
struct hkMemoryRouter
{
    uint8_t            unk00[0x58];
    hkMemoryAllocator* heap; // 0x58
};

extern uint32_t DAT_145b02960; // TLS slot of the thread's memory router

// src: RTTI
struct hkSlot
{
    // Only installs the vtable.
    hkSlot() {}
    virtual void unk00();

    void* FUN_140633070(uint32_t flags);

    uint8_t unk08[0x18];
};

// The deleting destructor of a global signal slot, written out by hand.
void* hkSlot::FUN_140633070(uint32_t flags)
{
    this->hkSlot::hkSlot();
    if (flags & 1)
    {
        static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960))->heap->blockFree(this, 0x20);
    }
    return this;
}
}   // namespace f4m_140633070

// @f4 0x1406330b0
namespace f4m_1406330b0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* FUN_1406330b0(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x18);
    }
    return self;
}
}   // namespace f4m_1406330b0

// @f4 0x140633120
namespace f4m_140633120 {
// The function-pointer slot of the signal.  src: RTTI (GlobalSlot)
typedef void (*SlotFn)(void* world, uint32_t bodyId);

// The signal's global slot.  src: RTTI (GlobalSlot / hkSignal2)
struct Signal2
{
    uint8_t pad000[0x18];
    SlotFn  m_pSlot;   // +0x18
};

// Invokes the slot with the world and body id.  src: reasoned name
void FUN_140633120(Signal2* self, void* world, uint32_t bodyId)
{
    self->m_pSlot(world, bodyId);
    goto done;
done:
    ;
}
}   // namespace f4m_140633120

// @f4 0x140633140
namespace f4m_140633140 {
struct Object
{
    uint8_t unknown000[0x18];
    uint64_t unknown018;
};

int FUN_140633140(Object* object, uint64_t* value, uint32_t kind)
{
    if (kind == 8 && *value == object->unknown018)
        return 1;
    return 0;
}
}   // namespace f4m_140633140

// @f4 0x140633160
namespace f4m_140633160 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140633160(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140633160

// @f4 0x140633180
namespace f4m_140633180 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140633180(void **item);
};

bool HolderStub::FUN_140633180(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140633180

// @f4 0x1406331c0
namespace f4m_1406331c0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406331c0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406331c0

// @f4 0x1406331d0
namespace f4m_1406331d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406331d0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406331d0

// @f4 0x140633220
namespace f4m_140633220 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140633220(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140633220

// @f4 0x1406333f0
namespace f4m_1406333f0 {
// The global object.  src: reasoned name
extern "C" void* DAT_1459d6df8;

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct ObjectVtbl
{
    void (*m_pfn0)(void* aSelf, int aFlag);  // 0x00
};

// The object.  src: reasoned name
struct Object
{
    ObjectVtbl* m_pVtbl;  // 0x00
};

// Resets the input state.  src: reasoned name
extern "C" void FUN_140e78f50();

// Finalises the shutdown.  src: reasoned name
extern "C" void FUN_141dbad60();

// Releases the global object and finalises.
// src: reasoned name
void FUN_1406333f0()
{
    Object* obj = (Object*)DAT_1459d6df8;
    if (obj != NULL)
    {
        obj->m_pVtbl->m_pfn0(obj, 0);
        DAT_1459d6df8 = NULL;
    }

    FUN_140e78f50();
    FUN_141dbad60();
}
}   // namespace f4m_1406333f0

// @f4 0x140633430
namespace f4m_140633430 {
// Does nothing (an empty override or callback).
void FUN_140633430()
{
}
}   // namespace f4m_140633430

// @f4 0x140633440
namespace f4m_140633440 {
// Does nothing (an empty override or callback).
void FUN_140633440()
{
}
}   // namespace f4m_140633440

// @f4 0x140633450
namespace f4m_140633450 {
class BGSCollisionLayer;

struct CollisionLayerArray
{
    BGSCollisionLayer** begin() { return uiSize ? ppData : 0; }
    BGSCollisionLayer** end() { return uiSize ? ppData + uiSize : 0; }

    BGSCollisionLayer** ppData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;
};

class TESDataHandler
{
public:
    uint8_t pad00[0xd28];
    CollisionLayerArray CollisionLayerA;
};

class bhkCollisionFilter
{
public:
    uint8_t pad00[0x3a0];
    uint64_t ullTriggerMask;
    void* pSensorMask;
};

extern float DAT_14372ab30;
extern float DAT_14372ab48;
extern float DAT_14372aa88;
extern float DAT_146543dec;
extern float DAT_1438532ac;
extern float DAT_1438532b0;
extern TESDataHandler* DAT_1458cf080;
extern bhkCollisionFilter* DAT_1458e0ad8;

struct ApplyEditorDataFunctor
{
    uint64_t ullTriggerMask;
    void* pSensorMask;
};

int FUN_140634ae0(ApplyEditorDataFunctor* apFunctor, BGSCollisionLayer* apLayer);

namespace HavokSystem
{
    // src: PC_PDB_2019 0x140633450
    void ApplyEditorData()
    {
        ApplyEditorDataFunctor func;
        func.ullTriggerMask = 0;
        func.pSensorMask = 0;

        DAT_146543dec = DAT_14372ab30;
        DAT_1438532ac = DAT_14372ab48;
        DAT_1438532b0 = DAT_14372aa88;

        CollisionLayerArray& rLayers = DAT_1458cf080->CollisionLayerA;
        BGSCollisionLayer** pIter = 0;
        if (rLayers.uiSize != 0)
            pIter = rLayers.ppData;
        BGSCollisionLayer** pEnd = (rLayers.uiSize == 0) ? 0 : rLayers.ppData + rLayers.uiSize;
        if (pIter != pEnd)
        {
            do
            {
                if (*pIter && !FUN_140634ae0(&func, *pIter))
                    break;
                ++pIter;
            } while (pIter != pEnd);
            DAT_1458e0ad8->ullTriggerMask = func.ullTriggerMask;
            DAT_1458e0ad8->pSensorMask = func.pSensorMask;
        }
        else
        {
            DAT_1458e0ad8->ullTriggerMask = 0;
            DAT_1458e0ad8->pSensorMask = 0;
        }
    }
}
}   // namespace f4m_140633450

// @f4 0x140633590
namespace f4m_140633590 {
uint64_t FUN_141db90a0(uint64_t);
uint64_t FUN_141dbada0(uint64_t, uint32_t, uint32_t);

extern uint64_t DAT_1459db6b0;

void FUN_140633590(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value1 = DAT_1459db6b0;
    const uint64_t callResult1 = FUN_141db90a0(value1);
    if (!(arg2 >= static_cast<uint32_t>(callResult1))) {
        FUN_141dbada0(arg1, 0x32000, static_cast<uint32_t>(static_cast<uint64_t>(arg2) + 0x1));
        return;
    }
    return;
}
}   // namespace f4m_140633590

// @f4 0x1406335e0
namespace f4m_1406335e0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern void* DAT_142c9bf88;
extern int (*DAT_142c178f8)(char*, size_t, const char*, size_t);

struct RefObject_1406335e0
{
    virtual void unk00() = 0;
    virtual void Release() = 0;
    uint32_t refCount;                  
};

struct Stream_1406335e0
{
    void* vptr;                         
    uint32_t unk08;                     
    char name[64];                      
    uint8_t unk4c[0x40];                
    char name2[64];                     
    uint8_t unkcc[0x294];               
    RefObject_1406335e0** firstObject;  
    uint8_t unk368[0x390];              
    uint8_t* table;                     
    RefObject_1406335e0* root;          
    uint8_t unk708[8];                  
};

void FUN_141bb8f90(Stream_1406335e0* stream);
bool FUN_141cdfee0(Stream_1406335e0* stream, const char* path);
void FUN_141bb92f0(Stream_1406335e0* stream, RefObject_1406335e0* object);
int FUN_141db99c0();
void FUN_141db99b0(int layout);
bool FUN_141cdfef0(Stream_1406335e0* stream, const char* path);
void FUN_14054a150(void* table);
void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, void* object, int mode);
void FUN_141bb91c0(Stream_1406335e0* stream);
void FUN_141b11250(void* memory);

static inline void DecRef_1406335e0(RefObject_1406335e0* object)
{
    long remaining = _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount));
    if (remaining == 0)
        object->Release();
}

bool FUN_1406335e0(const char* source, const char* destination, int layout)
{
    Stream_1406335e0 streamA;
    FUN_141bb8f90(&streamA);
    void* vtable = &DAT_142c9bf88;
    streamA.table = 0;
    streamA.root = 0;
    bool result = false;
    streamA.vptr = vtable;
    streamA.root = 0;

    if (destination != 0) {
        if (FUN_141cdfee0(&streamA, source)) {
            RefObject_1406335e0* object = *streamA.firstObject;
            if (object != 0) {
                _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));

                Stream_1406335e0 streamB;
                FUN_141bb8f90(&streamB);
                vtable = &DAT_142c9bf88;
                streamB.root = 0;
                streamB.table = 0;
                streamB.vptr = vtable;
                DAT_142c178f8(streamB.name, 64, streamA.name, 63);
                DAT_142c178f8(streamB.name2, 64, streamA.name2, 63);
                FUN_141bb92f0(&streamB, object);
                int previousLayout = FUN_141db99c0();
                FUN_141db99b0(layout);
                result = FUN_141cdfef0(&streamB, destination);
                FUN_141db99b0(previousLayout);

                uint8_t* tableB = streamB.table;
                vtable = &DAT_142c9bf88;
                streamB.vptr = vtable;
                if (tableB != 0) {
                    FUN_14054a150(tableB + 8);
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, tableB, 0);
                }
                RefObject_1406335e0* rootB = streamB.root;
                streamB.table = 0;
                if (rootB != 0)
                    DecRef_1406335e0(rootB);
                FUN_141bb91c0(&streamB);

                DecRef_1406335e0(object);
            }
        }
    }

    uint8_t* tableA = streamA.table;
    RefObject_1406335e0* rootA = streamA.root;
    streamA.vptr = vtable;
    if (tableA != 0) {
        FUN_14054a150(tableA + 8);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, tableA, 0);
    }
    rootA = streamA.root;
    streamA.table = 0;
    if (rootA != 0)
        DecRef_1406335e0(rootA);
    FUN_141bb91c0(&streamA);
    return result;
}
}   // namespace f4m_1406335e0

// @f4 0x140633860
namespace f4m_140633860 {
class DispatchInterface140633860_2a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142cbe958[];
extern unsigned char DAT_142c4a7c0[];

uint64_t FUN_140633860(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cbe958);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value2 == 0) {
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
        return reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
    if (value3 == 0) {
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
        return reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
    }
    reinterpret_cast<DispatchInterface140633860_2a*>(value2)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
    return reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
}
}   // namespace f4m_140633860

// @f4 0x1406338b0
namespace f4m_1406338b0 {
class DispatchInterface1406338b0_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, int64_t) = 0;
};

uint64_t FUN_1406338b0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1406338b0_13*>(value1)->Invoke(arg2, static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3))));
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    return callResult1;
}
}   // namespace f4m_1406338b0

// @f4 0x1406338e0
namespace f4m_1406338e0 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038(int64_t index, int value);
};

struct ObjectHolder
{
    uint8_t unknown000[0x10];
    VirtualObject* object;
};

int* FUN_1406338e0(ObjectHolder* holder, int* result, int index, int value)
{
    VirtualObject* object = holder->object;
    *result = 1;
    if (object != NULL)
    {
        object->unknown038(index, value);
        *result = 0;
    }
    return result;
}
}   // namespace f4m_1406338e0

// @f4 0x140633920
namespace f4m_140633920 {
struct BSFileStream {
    char pad00[0x60];
    int bufferedPos;
    char pad64[0x11C];
    int filePos;
};

struct HavokFileStreambufReader {
    char pad00[0x10];
    BSFileStream* stream;
};

int FUN_140633920(HavokFileStreambufReader* self) {
    BSFileStream* stream = self->stream;
    if (stream) {
        int pos = stream->bufferedPos;
        return pos == -1 ? stream->filePos : pos;
    }
    return 0;
}
}   // namespace f4m_140633920

// @f4 0x140633950
namespace f4m_140633950 {
struct ObjectState_140633950 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t state; 
};

uint8_t* FUN_140633950(const ObjectState_140633950* object, uint8_t* output)
{
    if (object->state != 0) {
        *output = (uint8_t)((const uint8_t*)object->state)[0x4c];
    } else {
        *output = 0;
    }
    return output;
}
}   // namespace f4m_140633950

// @f4 0x140633970
namespace f4m_140633970 {
struct VirtualInterface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual int unknown058();
};

struct Object
{
    uint8_t unknown000[0x10];
    VirtualInterface* object;
};

int FUN_140633970(Object* outer)
{
    VirtualInterface* object = outer->object;
    if (object != nullptr)
        return object->unknown058();
    return -1;
}
}   // namespace f4m_140633970

// @f4 0x140633990
namespace f4m_140633990 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned char u18;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142cbe9c8[];
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_141b54c50(unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned char);

Object* FUN_140633990(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = 0xffff0001;
	apThis->u18 = 1;
	apThis->pVtable = DAT_142cbe9c8;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x1b0, 0, false);
	if (r1)
	{
	unsigned __int64 r2 = FUN_141b54c50(r1, auiArg1, 1, 0x2800, 0);
	apThis->u10 = r2;
	return apThis;
	}
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_140633990

// @f4 0x140633a40
namespace f4m_140633a40 {
class DispatchInterface140633a40_2a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142cbe9c8[];
extern unsigned char DAT_142c4a7c0[];

uint64_t FUN_140633a40(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cbe9c8);
    if (!(value1 == 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(value3 == 0)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
            reinterpret_cast<DispatchInterface140633a40_2a*>(value3)->Invoke(1);
            *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
            return reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
        }
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
        return reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
    return reinterpret_cast<uintptr_t>(DAT_142c4a7c0);
}
}   // namespace f4m_140633a40

// @f4 0x140633aa0
namespace f4m_140633aa0 {
class DispatchInterface140633aa0_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, int64_t) = 0;
};

uint64_t FUN_140633aa0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140633aa0_13*>(value1)->Invoke(arg2, static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3))));
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    return callResult1;
}
}   // namespace f4m_140633aa0

// @f4 0x140633ad0
namespace f4m_140633ad0 {
// src: RTTI .?AVHavokFileStreambufWriter@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class HavokFileStreambufWriter {
public:
    virtual void FUN_140633ad0();  // vtable slot 6
};

// Does nothing in this class.
void HavokFileStreambufWriter::FUN_140633ad0()
{
}
}   // namespace f4m_140633ad0

// @f4 0x140633ae0
namespace f4m_140633ae0 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038(int64_t index, int value);
};

struct ObjectHolder
{
    uint8_t unknown000[0x10];
    VirtualObject* object;
};

int* FUN_140633ae0(ObjectHolder* holder, int* result, int index, int value)
{
    VirtualObject* object = holder->object;
    *result = 1;
    if (object != NULL)
    {
        object->unknown038(index, value);
        *result = 0;
    }
    return result;
}
}   // namespace f4m_140633ae0

// @f4 0x140633b20
namespace f4m_140633b20 {
// The stream state reached through the writer's +0x10 slot.  src: reasoned name
struct Inner
{
    uint8_t pad000[0x60];
    int32_t field60;    // +0x60
    uint8_t pad064[0x11c];
    int32_t field180;   // +0x180
};

// The writer holding the stream state.  src: reasoned name
struct Writer
{
    uint8_t pad000[0x10];
    Inner*  field10;    // +0x10
};

// Returns the stream's current position, or its stored position when unset.
// src: reasoned name
int32_t FUN_140633b20(Writer* self)
{
    Inner* p = self->field10;
    if (p != NULL)
    {
        int32_t v = p->field60;
        if (v == -1)
            v = p->field180;
        return v;
    }
    return 0;
}
}   // namespace f4m_140633b20

// @f4 0x140633b50
namespace f4m_140633b50 {
struct ObjectState_140633b50 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t state; 
};

uint8_t* FUN_140633b50(const ObjectState_140633b50* object, uint8_t* output)
{
    if (object->state != 0) {
        *output = (uint8_t)((const uint8_t*)object->state)[0x4c];
    } else {
        *output = 0;
    }
    return output;
}
}   // namespace f4m_140633b50

// @f4 0x140633b70
namespace f4m_140633b70 {
void* FUN_140633b70(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140633b70

// @f4 0x140633b80
namespace f4m_140633b80 {
void FUN_140011500(void* target);

int32_t FUN_140633b80(void** owner)
{
    FUN_140011500(*owner);
    return true;
}
}   // namespace f4m_140633b80

// @f4 0x140633bb0
namespace f4m_140633bb0 {
void FUN_1400115b0(void* target);

int32_t FUN_140633bb0(void** owner)
{
    FUN_1400115b0(*owner);
    return true;
}
}   // namespace f4m_140633bb0

// @f4 0x140633f00
namespace f4m_140633f00 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140633f00(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140633f00

// @f4 0x140633f80
namespace f4m_140633f80 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140633f80(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140633f80
