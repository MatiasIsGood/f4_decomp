// src/f4staging/f4blk_1407e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1407e70e0
namespace f4m_1407e70e0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, uint32_t options);

inline void ReleaseAllocation(void* allocation)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, allocation, 0);
}

struct BufferEntry
{
    uint64_t key;
    void* allocation;
    size_t length;

    void Clear()
    {
        if (allocation)
        {
            ReleaseAllocation(allocation);
            allocation = 0;
        }
    }
};

struct BufferArray
{
    BufferEntry* entries;

    void FUN_1407e70e0(uint32_t first, uint32_t count);
};

void BufferArray::FUN_1407e70e0(uint32_t first, uint32_t count)
{
    BufferEntry* entry = entries + first;
    if (count)
    {
        size_t remaining = count;
        do
        {
            entry->Clear();
            ++entry;
        } while (--remaining);
    }
}
}   // namespace f4m_1407e70e0

// @f4 0x1407e71d0
namespace f4m_1407e71d0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

extern uint32_t DAT_1438cce04;
extern void FUN_14000a8a0(uint64_t);

uint32_t * FUN_1407e71d0(uint32_t * __restrict argument1,int64_t argument2,uint64_t argument3,uint64_t argument4)
{
  uint32_t handleStorage [2];

  *argument1 = 0;
  if ((argument2 == 0) || ((*(uint32_t *)(argument2 + 0x28) & 0x3ff) != 0)) {
    FUN_14000a8a0((uint64_t)(handleStorage));
  } else {
    handleStorage[0] = DAT_1438cce04;
  }
  *argument1 = handleStorage[0];
  *(uint64_t *)((uint8_t *)argument1 + 8) = argument3;
  *(uint64_t *)(&argument1[4]) = argument4;
  return (uint32_t *)((uint64_t)argument1);
}
}   // namespace f4m_1407e71d0

// @f4 0x1407e7240
namespace f4m_1407e7240 {
void* FUN_1407e7240(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1407e7240

// @f4 0x1407e7250
namespace f4m_1407e7250 {
struct Reference_1407e6380;

struct Reference_1407e7250
{
    uint8_t unk00[0x28];   
    uint32_t handleBits;   
};

extern uint32_t DAT_1438cce04;
void FUN_14000a8a0(uint32_t*,Reference_1407e6380*);

struct HandleInfo_1407e7250
{
    void* unk00;      
    void* unk08;      
    uint32_t first;   
    uint32_t second;  
    uint32_t unk18;   
    uint32_t unk1c;   
};

HandleInfo_1407e7250* FUN_1407e7250(HandleInfo_1407e7250* out, void* firstObject,
                                    void* secondObject, Reference_1407e7250* firstReference,
                                    Reference_1407e7250* secondReference,
                                    uint32_t firstValue, uint32_t secondValue)
{
    out->first = 0;
    out->second = 0;
    (&out->unk00)[0] = firstObject;
    out->unk08 = secondObject;

    uint32_t handle;
    if (firstReference && (firstReference->handleBits & 0x3ff) == 0)
        handle = DAT_1438cce04;
    else
    {
        uint32_t resolved;
        FUN_14000a8a0(&resolved, (Reference_1407e6380*)firstReference);
        handle = resolved;
    }
    out->first = handle;

    if (secondReference && (secondReference->handleBits & 0x3ff) == 0)
        handle = DAT_1438cce04;
    else
    {
        uint32_t resolved;
        FUN_14000a8a0(&resolved, (Reference_1407e6380*)secondReference);
        handle = resolved;
    }
    out->second = handle;
    out->unk18 = firstValue;
    out->unk1c = secondValue;
    return out;
}
}   // namespace f4m_1407e7250

// @f4 0x1407e72e0
namespace f4m_1407e72e0 {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows BGSDialogueEvent here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t first;
    uint32_t second;
};

// FUN_1407e72e0: initialise a descriptor that carries a pointer and a pair of
// thread-owner/count values.  A source that has no index yet is resolved through
// the engine helper; otherwise the global default value is used.
extern uint32_t DAT_1438cce04;

struct IndexSource {
    uint8_t     reserved[0x28];  // +0x00
    uint32_t    flags;           // +0x28
};

void FUN_14000a8a0(uint32_t* out, IndexSource* source);

struct Descriptor {
    void*       object;   // +0x00
    PairOfUInt32  ids;      // +0x08
};

Descriptor* FUN_1407e72e0(Descriptor* self, void* object, IndexSource* firstSource, IndexSource* secondSource)
{
    memset(&self->ids, 0, sizeof(PairOfUInt32));
    self->object = object;

    uint32_t firstId;
    if (firstSource && !(firstSource->flags & 0x3ff))
        firstId = DAT_1438cce04;
    else {
        uint32_t resolved;
        FUN_14000a8a0(&resolved, firstSource);
        firstId = resolved;
    }
    self->ids.first = firstId;

    uint32_t secondId;
    if (secondSource && !(secondSource->flags & 0x3ff))
        secondId = DAT_1438cce04;
    else {
        uint32_t resolved;
        FUN_14000a8a0(&resolved, secondSource);
        secondId = resolved;
    }
    self->ids.second = secondId;

    return self;
}
}   // namespace f4m_1407e72e0

// @f4 0x1407e7380
namespace f4m_1407e7380 {
class BGSLocation;
class HandleManager;

template <int N, int M>
class BSUntypedPointerHandle
{
public:
    unsigned int m_handle;                  // +0x00
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() { m_handle = 0; }
    BSPointerHandle(const BSPointerHandle& rhs) : Handle(rhs) {}
};

template <class T, class HandleManagerType>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apRef);
};

extern "C" unsigned int DAT_1438cce04;

class BGSHelloEvent
{
public:
    BGSHelloEvent(BGSLocation* apLocation, TESObjectREFR* apRef1, TESObjectREFR* apRef2);

    BGSLocation* pLocation;                 // +0x00
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor1; // +0x08
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor2; // +0x0c
};

// src: PC_PDB_2019 0x1407e7380
BGSHelloEvent::BGSHelloEvent(BGSLocation* apLocation, TESObjectREFR* apRef1, TESObjectREFR* apRef2)
    : hActor1()
    , hActor2()
{
    pLocation = apLocation;

    unsigned int h1;
    if (apRef1 && (apRef1->m_uiRefCount & 0x3FF) == 0)
        h1 = DAT_1438cce04;
    else
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > created =
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef1);
        h1 = created.m_handle;
    }
    hActor1.m_handle = h1;

    unsigned int h2;
    if (apRef2 && (apRef2->m_uiRefCount & 0x3FF) == 0)
        h2 = DAT_1438cce04;
    else
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > created =
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef2);
        h2 = created.m_handle;
    }
    hActor2.m_handle = h2;
}
}   // namespace f4m_1407e7380

// @f4 0x1407e7420
namespace f4m_1407e7420 {
// A reference whose low ten count bits say how many holders it has.
struct CountedReference {
    uint32_t GetRefCount() const throw() { return countAndFlags & 0x3FF; }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t countAndFlags;
};

// A handle to a reference; zero-initialised until one is assigned.
struct ReferenceHandle {
    ReferenceHandle() throw() : value(0) {}

    uint32_t value;
};

ReferenceHandle FUN_14000a8a0(CountedReference* reference) throw();

// The handle that refers to nothing.
extern ReferenceHandle DAT_1438cce04;

// The handle for a reference: nothing for one that no longer has holders, otherwise the one the engine makes.
inline ReferenceHandle GetHandle(CountedReference* reference) throw()
{
    if (reference && reference->GetRefCount() == 0) {
        return DAT_1438cce04;
    }
    return FUN_14000a8a0(reference);
}

// An object together with a handle to a reference.
struct ObjectAndReference {
    ObjectAndReference(void* object, CountedReference* reference) throw();

    void* object;
    ReferenceHandle handle;
};

ObjectAndReference::ObjectAndReference(void* object, CountedReference* reference) throw()
{
    this->object = object;
    handle = GetHandle(reference);
}
}   // namespace f4m_1407e7420

// @f4 0x1407e7480
namespace f4m_1407e7480 {
class TESForm
{
public:
    uint8_t unk00[0x28];
    uint32_t iFormFlags;  // 0x28
};

class TESObjectREFR : public TESForm
{
};

class BGSLocation;

enum AQUIRE_TYPE
{
    AQUIRE_TYPE_NONE = 0
};

class ObjectHandle
{
public:
    ObjectHandle() : iBits(0) {}
    ObjectHandle(const ObjectHandle& aRhs) : iBits(aRhs.iBits) {}
    ObjectHandle& operator=(const ObjectHandle& aRhs)
    {
        iBits = aRhs.iBits;
        return *this;
    }

    uint32_t iBits;
};

extern ObjectHandle DAT_1438cce04;  // the invalid (null) handle

ObjectHandle FUN_14000a8a0(TESObjectREFR* apObject);  // CreateHandle

// Objects with no reference handle bits get the null handle without asking the manager.
inline ObjectHandle GetObjectHandle(TESObjectREFR* apObject)
{
    if (apObject && !(apObject->iFormFlags & 0x3ff))
        return DAT_1438cce04;
    return FUN_14000a8a0(apObject);
}

class BGSAddToPlayerInventoryEvent
{
public:
    BGSAddToPlayerInventoryEvent(TESObjectREFR* apOwner, BGSLocation* apLocation, TESObjectREFR* apContainer,
                                 TESForm* apBaseObject, AQUIRE_TYPE aeAquireType, unsigned int auiVal);

    ObjectHandle hOwnerRef;      // 0x00
    ObjectHandle hContainerRef;  // 0x04
    BGSLocation* pLocation;      // 0x08
    TESForm* pItemBase;          // 0x10
    AQUIRE_TYPE eAquiretype;     // 0x18
    unsigned int uiItemValue;    // 0x1C
};

// src: PC_PDB_2019 0x1407e7480
BGSAddToPlayerInventoryEvent::BGSAddToPlayerInventoryEvent(TESObjectREFR* apOwner, BGSLocation* apLocation,
                                                           TESObjectREFR* apContainer, TESForm* apBaseObject,
                                                           AQUIRE_TYPE aeAquireType, unsigned int auiVal)
    : pLocation(apLocation)
{
    hOwnerRef = GetObjectHandle(apOwner);
    hContainerRef = GetObjectHandle(apContainer);
    pItemBase = apBaseObject;
    eAquiretype = aeAquireType;
    uiItemValue = auiVal;
}
}   // namespace f4m_1407e7480

// @f4 0x1407e7520
namespace f4m_1407e7520 {
struct Reference_1407e6380;

struct Reference_1407e7520;

extern uint32_t DAT_1438cce04;
void FUN_14000a8a0(uint32_t*,Reference_1407e6380*);

struct Reference_1407e7520
{
    uint8_t unk00[0x28];              
    uint32_t handleBits;              
};

struct HandleRecord_1407e7520
{
    uint32_t first;                   
    uint32_t second;                  
    void* context;                    
    uint64_t unk10;                   
    uint32_t unk18;                   
    uint32_t unk1c;                   
};

HandleRecord_1407e7520* FUN_1407e7520(HandleRecord_1407e7520* out,
                                      Reference_1407e7520* first,
                                      Reference_1407e7520* second,
                                      void* context,
                                      uint64_t unk10,
                                      uint32_t unk18,
                                      uint32_t unk1c)
{
    out->first = 0;
    out->second = 0;
    (&out->context)[0] = context;

    uint32_t handle;
    if (first && (first->handleBits & 0x3ff) == 0)
        handle = DAT_1438cce04;
    else
    {
        uint32_t resolved;
        FUN_14000a8a0(&resolved, (Reference_1407e6380*)first);
        handle = resolved;
    }
    out->first = handle;

    if (second && (second->handleBits & 0x3ff) == 0)
        handle = DAT_1438cce04;
    else
    {
        uint32_t resolved;
        FUN_14000a8a0(&resolved, (Reference_1407e6380*)second);
        handle = resolved;
    }
    out->second = handle;

    out->unk10 = unk10;
    out->unk18 = unk18;
    out->unk1c = unk1c;

    return out;
}
}   // namespace f4m_1407e7520

// @f4 0x1407e75c0
namespace f4m_1407e75c0 {
struct Object {
    char pad00[0x28];
    unsigned int flags;        // 0x28
};

struct Result {
    int value;                 // 0x00
    void* fields[2];           // 0x08, 0x10
};

extern int DAT_1438cce04;

extern "C" void FUN_14000a8a0(int* out, Object* object);

Result* FUN_1407e75c0(Result* result, Object* object, void* arg3, void* arg4)
{
    int value;
    result->value = 0;
    if (object != nullptr && (object->flags & 0x3ff) == 0) {
        value = DAT_1438cce04;
    } else {
        FUN_14000a8a0(&value, object);
    }
    result->value = value;
    result->fields[0] = arg3;
    result->fields[1] = arg4;
    return result;
}
}   // namespace f4m_1407e75c0

// @f4 0x1407e7630
namespace f4m_1407e7630 {
struct Reference_1407e6380;

struct Reference_1407e7630;

extern uint32_t DAT_1438cce04;
void FUN_14000a8a0(uint32_t*,Reference_1407e6380*);

struct Reference_1407e7630
{
    uint8_t unk00[0x28];
    uint32_t handleBits;  
};

struct HandlePair_1407e7630
{
    uint32_t first;   
    uint32_t second;  
    uint32_t flag;    
};

HandlePair_1407e7630* FUN_1407e7630(HandlePair_1407e7630* out, Reference_1407e7630* first,
                                    Reference_1407e7630* second, uint8_t flag)
{
    uint64_t zero = 0;
    *(uint64_t*)out = zero;
    uint32_t handle;
    if (first && (first->handleBits & 0x3ff) == 0)
        handle = DAT_1438cce04;
    else
    {
        uint32_t resolved;
        FUN_14000a8a0(&resolved, (Reference_1407e6380*)first);
        handle = resolved;
    }
    out->first = handle;
    if (second && (second->handleBits & 0x3ff) == 0)
        handle = DAT_1438cce04;
    else
    {
        uint32_t resolved;
        FUN_14000a8a0(&resolved, (Reference_1407e6380*)second);
        handle = resolved;
    }
    (&out->second)[0] = handle;
    out->flag = flag != 0 ? 1 : 0;
    return out;
}
}   // namespace f4m_1407e7630

// @f4 0x1407e76d0
namespace f4m_1407e76d0 {
struct Source
{
    uint8_t unknown000[0x28];
    uint32_t unknown028;
};

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0x4];
    void* unknown008;
};

extern uint32_t DAT_1438cce04;

uint32_t FUN_14000a8a0(uint32_t* result);

Object* FUN_1407e76d0(Object* object, const Source* source, void* value)
{
    object->unknown000 = 0;
    uint32_t field;
    if (source && (source->unknown028 & 0x3ff) == 0)
        field = DAT_1438cce04;
    else
        FUN_14000a8a0(&field);
    object->unknown000 = field;
    object->unknown008 = value;
    return object;
}
}   // namespace f4m_1407e76d0

// @f4 0x1407e7730
namespace f4m_1407e7730 {
void* FUN_1407e7730(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1407e7730

// @f4 0x1407e7740
namespace f4m_1407e7740 {
extern uint32_t DAT_1438cce04;  // the null handle

void FUN_14000a8a0(uint32_t* handle, TESObjectREFR* ref);   // gets/creates the reference's handle

// The handle for a reference: the null handle for an unreferenced object.
inline uint32_t GetHandle_1407e7740(TESObjectREFR* ref)
{
    if (ref && (ref->m_uiRefCount & 0x3FF) == 0)
        return DAT_1438cce04;
    uint32_t handle;
    FUN_14000a8a0(&handle, ref);
    return handle;
}

// A reference handle paired with a data pointer.
class RefHandlePair_FUN_1407e7740
{
public:
    RefHandlePair_FUN_1407e7740(TESObjectREFR* ref, void* data);

    uint32_t handle;    // 0x00
    void* data;         // 0x08
};

RefHandlePair_FUN_1407e7740::RefHandlePair_FUN_1407e7740(TESObjectREFR* ref, void* data) : handle(0)
{
    handle = GetHandle_1407e7740(ref);
    this->data = data;
}
}   // namespace f4m_1407e7740

// @f4 0x1407e77a0
namespace f4m_1407e77a0 {
// The input object.
struct Input
{
    unsigned char pad28[0x28];
    uint32_t flags;           // 0x28
};

// The result written to the caller.
struct Result
{
    int32_t field0;           // 0x00
    int32_t field4;           // 0x04
    void* field8;             // 0x08
};

// The lookup output.
struct Temp
{
    int32_t value;            // 0x00
};

extern "C" int32_t DAT_1438cce04;
extern "C" void FUN_14000a8a0(Temp* temp, Input* input);

// Resolves the two inputs into the result.
extern "C" Result* FUN_1407e77a0(Result* out, Input* first, Input* second, void* extra)
{
    out->field0 = 0;
    out->field4 = 0;

    int32_t value0;
    if (first != 0 && (first->flags & 0x3ff) == 0)
    {
        value0 = DAT_1438cce04;
    }
    else
    {
        Temp temp;
        FUN_14000a8a0(&temp, first);
        value0 = temp.value;
    }
    out->field0 = value0;

    int32_t value1;
    if (second != 0 && (second->flags & 0x3ff) == 0)
    {
        value1 = DAT_1438cce04;
    }
    else
    {
        Temp temp;
        FUN_14000a8a0(&temp, second);
        value1 = temp.value;
    }
    out->field4 = value1;
    out->field8 = extra;
    return out;
}
}   // namespace f4m_1407e77a0

// @f4 0x1407e7830
namespace f4m_1407e7830 {
struct Self1407e7830 {
    int value;
};

// src: reasoned — stores a dword and returns the object
Self1407e7830* FUN_1407e7830(Self1407e7830* self, int value)
{
    self->value = value;
    return self;
}
}   // namespace f4m_1407e7830

// @f4 0x1407e7840
namespace f4m_1407e7840 {
class TESObjectREFR
{
public:
    uint32_t GetRefCount() const { return refCountAndFlags & 0x3ff; }

    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* handleVtable;
    uint32_t refCountAndFlags;
};

struct ObjectRefHandle
{
    uint32_t handle;
};

extern ObjectRefHandle DAT_1438cce04;

ObjectRefHandle* FUN_14000a8a0(ObjectRefHandle* handle, TESObjectREFR* ref);

inline ObjectRefHandle GetHandle(TESObjectREFR* ref)
{
    if (ref && ref->GetRefCount() == 0)
        return DAT_1438cce04;
    ObjectRefHandle handle;
    FUN_14000a8a0(&handle, ref);
    return handle;
}

struct HandlePair
{
    ObjectRefHandle first;
    ObjectRefHandle second;
    uint32_t unk08;
    uint32_t unk0C;

    HandlePair* FUN_1407e7840(TESObjectREFR* a, TESObjectREFR* b, uint32_t value08, uint32_t value0C);
};

HandlePair* HandlePair::FUN_1407e7840(TESObjectREFR* a, TESObjectREFR* b, uint32_t value08, uint32_t value0C)
{
    first.handle = 0;
    second.handle = 0;
    first = GetHandle(a);
    second = GetHandle(b);
    unk08 = value08;
    unk0C = value0C;
    return this;
}
}   // namespace f4m_1407e7840

// @f4 0x1407e78d0
namespace f4m_1407e78d0 {
extern uint32_t DAT_1438cce04;

// Stand-ins (Q5 flagged until include/ has the classes).
struct P2_1407e78d0 {
    char pad[0x28];        // Q4 debt
    uint32_t f28;          // +0x28
};

class Cls1407e78d0 {
public:
    uint32_t f00;          // +0x00

    Cls1407e78d0* FUN_1407e78d0(P2_1407e78d0* p2);
};

extern void FUN_14000a8a0(uint32_t*);

Cls1407e78d0* Cls1407e78d0::FUN_1407e78d0(P2_1407e78d0* p2)
{
    f00 = 0;
    if (p2 != 0 && (p2->f28 & 0x3ff) == 0) {
        f00 = DAT_1438cce04;
        return this;
    }
    uint32_t out;
    FUN_14000a8a0(&out);
    f00 = out;
    return this;
}
}   // namespace f4m_1407e78d0

// @f4 0x1407e7920
namespace f4m_1407e7920 {
// A reference handle and the mask that goes with it.  src: reasoned name
struct RefHandlePair {
    uint32_t handle;                 // 0x00
    volatile uint32_t mask;          // 0x04
};

// The part of a handle-bearing object this helper inspects.  src: reasoned
// name (BSHandleRefObject and its handle word)
struct HandleRefObject {
    unsigned char pad00[0x28];
    uint32_t handleBits;             // 0x28
};

// The handle value that means "no object".  src: modded community
extern "C" int DAT_1438cce04;

// Resolves the object's handle, creating one when it does not have it yet.
// src: reasoned name (BSHandleRefObject handle helper)
extern "C" void FUN_14000a8a0(uint32_t* apHandle, HandleRefObject* apObject);

// Fills the handle/mask pair for the object.  src: reasoned name
RefHandlePair* FUN_1407e7920(RefHandlePair* result, HandleRefObject* object, uint32_t mask)
{
    result->handle = 0;

    if (object && (object->handleBits & 0x3ff) == 0) {
        result->handle = DAT_1438cce04;
    } else {
        uint32_t handle;
        FUN_14000a8a0(&handle, object);
        result->handle = handle;
    }

    result->mask = mask;
    return result;
}
}   // namespace f4m_1407e7920

// @f4 0x1407e7990
namespace f4m_1407e7990 {
extern uint32_t DAT_1438cce04;

// Stand-ins (Q5 flagged until include/ has the classes).
struct P2_1407e7990 {
    char pad[0x28];        // Q4 debt
    uint32_t f28;          // +0x28
};

class Cls1407e7990 {
public:
    uint32_t f00;          // +0x00

    Cls1407e7990* FUN_1407e7990(P2_1407e7990* p2);
};

extern void FUN_14000a8a0(uint32_t*);

Cls1407e7990* Cls1407e7990::FUN_1407e7990(P2_1407e7990* p2)
{
    f00 = 0;
    if (p2 != 0 && (p2->f28 & 0x3ff) == 0) {
        f00 = DAT_1438cce04;
        return this;
    }
    uint32_t out;
    FUN_14000a8a0(&out);
    f00 = out;
    return this;
}
}   // namespace f4m_1407e7990

// @f4 0x1407e79e0
namespace f4m_1407e79e0 {
extern uint32_t DAT_1438cce04;

// Stand-ins (Q5 flagged until include/ has the classes).
struct P2_1407e79e0 {
    char pad[0x28];        // Q4 debt
    uint32_t f28;          // +0x28
};

class Cls1407e79e0 {
public:
    uint32_t f00;          // +0x00

    Cls1407e79e0* FUN_1407e79e0(P2_1407e79e0* p2);
};

extern void FUN_14000a8a0(uint32_t*);

Cls1407e79e0* Cls1407e79e0::FUN_1407e79e0(P2_1407e79e0* p2)
{
    f00 = 0;
    if (p2 != 0 && (p2->f28 & 0x3ff) == 0) {
        f00 = DAT_1438cce04;
        return this;
    }
    uint32_t out;
    FUN_14000a8a0(&out);
    f00 = out;
    return this;
}
}   // namespace f4m_1407e79e0

// @f4 0x1407e7a30
namespace f4m_1407e7a30 {
struct HandleRef {
    uint8_t unk00[0x28];
    uint32_t refCount;
};

struct ObjectHandle {
    __forceinline ObjectHandle() : value(0) {}

    uint32_t value;
};

extern const ObjectHandle DAT_1438cce04;
ObjectHandle FUN_14000a8a0(HandleRef* ref);

__forceinline ObjectHandle GetHandle(HandleRef* ref) {
    if (ref && (ref->refCount & 0x3ff) == 0) {
        return DAT_1438cce04;
    }
    return FUN_14000a8a0(ref);
}

struct HandlePairData {
    __forceinline HandlePairData(HandleRef* first, HandleRef* second, void* data, uint32_t flags) {
        this->first = GetHandle(first);
        this->second = GetHandle(second);
        this->data = data;
        this->flags = flags;
    }

    ObjectHandle first;
    ObjectHandle second;
    void* data;
    uint32_t flags;
};

HandlePairData FUN_1407e7a30(HandleRef* first, HandleRef* second, void* data, uint32_t flags) {
    return HandlePairData(first, second, data, flags);
}
}   // namespace f4m_1407e7a30

// @f4 0x1407e7ad0
namespace f4m_1407e7ad0 {
extern uint32_t DAT_1438cce04; // the invalid handle

// src: reasoned (a reference: handle reference count in the low 10 bits of 0x28)
struct Reference_1407e7ad0
{
    uint8_t  unk00[0x28];
    uint32_t handleRefCount; // 0x28
};

void FUN_14000a8a0(uint32_t* handle, Reference_1407e7ad0* reference); // creates the reference's handle

// src: reasoned
struct Entry_1407e7ad0
{
    Entry_1407e7ad0(Reference_1407e7ad0* reference, uint32_t kind, void* data, void* extra);

    uint32_t handle; // 0x00
    uint32_t unk04;
    void*    data;   // 0x08
    void*    extra;  // 0x10
    uint32_t kind;   // 0x18
};

// Constructor: holds a handle to the reference (invalid for a reference without handles).
Entry_1407e7ad0::Entry_1407e7ad0(Reference_1407e7ad0* reference, uint32_t k, void* d, void* e)
{
    handle = 0;
    uint32_t value;
    if (reference && !(reference->handleRefCount & 0x3FF))
    {
        value = DAT_1438cce04;
    }
    else
    {
        uint32_t created;
        FUN_14000a8a0(&created, reference);
        value = created;
    }
    handle = value;
    kind = k;
    extra = e;
    data = d;
}
}   // namespace f4m_1407e7ad0

// @f4 0x1407e7b40
namespace f4m_1407e7b40 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};



Object* FUN_1407e7b40(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4)
{
	apThis->u10 = (unsigned int)auiArg1;
	apThis->u8 = auiArg2;
	apThis->u14 = (unsigned int)auiArg4;
	apThis->u0 = auiArg3;
	return apThis;
}
}   // namespace f4m_1407e7b40

// @f4 0x1407e7b60
namespace f4m_1407e7b60 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1407e7b60(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1407e7b60

// @f4 0x1407e7b80
namespace f4m_1407e7b80 {
struct Reference_1407e6380;

struct Reference_1407e7b80;

extern uint32_t DAT_1438cce04;
void FUN_14000a8a0(uint32_t*,Reference_1407e6380*);

// A reference object; only its handle bits are read here.
struct Reference_1407e7b80
{
    uint8_t unk00[0x28];
    uint32_t handleBits;  // 0x28
};

// A pair of handles with the pointer and flag that travel with them.
struct HandlePair_1407e7b80
{
    uint32_t first;       // 0x00
    uint32_t second;      // 0x04
    void* context;        // 0x08
    uint8_t flag;         // 0x10
};

HandlePair_1407e7b80* FUN_1407e7b80(HandlePair_1407e7b80* out, Reference_1407e7b80* first,
                                    Reference_1407e7b80* second, void* context, uint8_t flag)
{
    out->first = 0;
    out->second = 0;
    uint32_t handle;
    if (first && (first->handleBits & 0x3ff) == 0)
        handle = DAT_1438cce04;
    else
    {
        uint32_t resolved;
        FUN_14000a8a0(&resolved, (Reference_1407e6380*)first);
        handle = resolved;
    }
    out->first = handle;
    if (second && (second->handleBits & 0x3ff) == 0)
        handle = DAT_1438cce04;
    else
    {
        uint32_t resolved;
        FUN_14000a8a0(&resolved, (Reference_1407e6380*)second);
        handle = resolved;
    }
    out->second = handle;
    out->context = context;
    out->flag = flag;
    return out;
}
}   // namespace f4m_1407e7b80

// @f4 0x1407e7c20
namespace f4m_1407e7c20 {
extern uint32_t DAT_1438cce04;
void FUN_14000a8a0(uint32_t* out, void* obj);

struct Obj_1407e7c20
{
    char pad[0x28];
    uint32_t flags;
};

struct Rec_1407e7c20
{
    uint32_t idA;
    uint32_t idB;
    void* ptr;
    uint32_t d;
    uint32_t e;
};

static uint32_t GetId_1407e7c20(Obj_1407e7c20* o)
{
    if (o && !(o->flags & 0x3ff))
        return DAT_1438cce04;
    uint32_t id;
    FUN_14000a8a0(&id, o);
    return id;
}

Rec_1407e7c20* FUN_1407e7c20(Rec_1407e7c20* self, Obj_1407e7c20* a, Obj_1407e7c20* b, void* ptr, uint32_t d, uint32_t e)
{
    self->idA = 0;
    self->idB = 0;
    self->idA = GetId_1407e7c20(a);
    self->idB = GetId_1407e7c20(b);
    self->ptr = ptr;
    self->d = d;
    self->e = e;
    return self;
}
}   // namespace f4m_1407e7c20

// @f4 0x1407e7cc0
namespace f4m_1407e7cc0 {
struct Reference_1407e6380;

struct Reference_1407e7cc0;

extern uint32_t DAT_1438cce04;
void FUN_14000a8a0(uint32_t*,Reference_1407e6380*);

struct Reference_1407e7cc0
{
    uint8_t unk00[0x28];
    uint32_t handleBits;
};

struct HandlePair_1407e7cc0
{
    uint32_t first;
    uint32_t second;
    void* context;
    uint32_t flag;
};

HandlePair_1407e7cc0* FUN_1407e7cc0(HandlePair_1407e7cc0* out, Reference_1407e7cc0* first,
                                    Reference_1407e7cc0* second, void* context, uint32_t flag)
{
    out->first = 0;
    out->second = 0;
    uint32_t handle;
    if (first && (first->handleBits & 0x3ff) == 0)
        handle = DAT_1438cce04;
    else
    {
        uint32_t resolved;
        FUN_14000a8a0(&resolved, (Reference_1407e6380*)first);
        handle = resolved;
    }
    out->first = handle;
    if (second && (second->handleBits & 0x3ff) == 0)
        handle = DAT_1438cce04;
    else
    {
        uint32_t resolved;
        FUN_14000a8a0(&resolved, (Reference_1407e6380*)second);
        handle = resolved;
    }
    out->second = handle;
    out->context = context;
    out->flag = flag;
    return out;
}
}   // namespace f4m_1407e7cc0

// @f4 0x1407e7d60
namespace f4m_1407e7d60 {
struct Reference_1407e6380;

struct Reference_1407e7d60;

extern uint32_t DAT_1438cce04;
void FUN_14000a8a0(uint32_t*,Reference_1407e6380*);

struct Reference_1407e7d60
{
    uint8_t unk00[0x28];
    uint32_t handleBits;  
};

struct HandlePair_1407e7d60
{
    uint32_t first;       
    uint32_t second;      
    void* context;        
    uint64_t extra;       
};

HandlePair_1407e7d60* FUN_1407e7d60(HandlePair_1407e7d60* out, Reference_1407e7d60* first,
                                    Reference_1407e7d60* second, void* context, uint64_t extra)
{
    out->first = 0;
    out->second = 0;
    uint32_t handle;
    if (first && (first->handleBits & 0x3ff) == 0)
        handle = DAT_1438cce04;
    else
    {
        uint32_t resolved;
        FUN_14000a8a0(&resolved, (Reference_1407e6380*)first);
        handle = resolved;
    }
    out->first = handle;
    if (second && (second->handleBits & 0x3ff) == 0)
        handle = DAT_1438cce04;
    else
    {
        uint32_t resolved;
        FUN_14000a8a0(&resolved, (Reference_1407e6380*)second);
        handle = resolved;
    }
    out->second = handle;
    out->context = context;
    out->extra = extra;
    return out;
}
}   // namespace f4m_1407e7d60

// @f4 0x1407e7e00
namespace f4m_1407e7e00 {
void* FUN_1407e7e00(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1407e7e00

// @f4 0x1407e7e10
namespace f4m_1407e7e10 {
void* FUN_1407e7e10(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1407e7e10

// @f4 0x1407e7e20
namespace f4m_1407e7e20 {
extern "C" void FUN_14000a8a0(void* out, void* in);
extern "C" uint32_t DAT_1438cce04;

struct Cls_1407e7e20 {
    void* unk00;
    uint32_t unk08;
};

struct Param_1407e7e20 {
    uint8_t unk00[0x28];
    uint32_t flags;
};

extern "C" Cls_1407e7e20* FUN_1407e7e20(Cls_1407e7e20* self, void* a2, Param_1407e7e20* a3)
{
    self->unk08 = 0;
    uint32_t val;
    if (a3 != nullptr && (a3->flags & 0x3ff) == 0) {
        val = DAT_1438cce04;
    } else {
        FUN_14000a8a0(&val, a3);
    }
    self->unk08 = val;
    self->unk00 = a2;
    return self;
}
}   // namespace f4m_1407e7e20

// @f4 0x1407e7e80
namespace f4m_1407e7e80 {
// Four-byte typed reference handle: an opaque bit pattern until resolved.
// src: PDB 1.10.155 BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
struct RefHandle {
    unsigned int iBits;
};

struct TESObjectREFR;  // src: PDB 1.10.155
struct BGSLocation;    // src: PDB 1.10.155

// Reference at offset 0x28 is the count whose low ten bits mark a valid handle.
// src: PDB 1.10.155 TESForm
struct TESObjectREFR {
    unsigned char reserved[0x28];
    unsigned int m_uiRefCount;
};

// Null handle bits shared by all typed reference handles.
// src: PDB 1.10.155 BSUntypedPointerHandle<21, 5>::hNull
extern unsigned DAT_1438cce04;

// Turns a live reference into a typed handle, written through the first argument.
// src: PDB 1.10.155 BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle
void __fastcall FUN_14000a8a0(RefHandle* apHandleOut, TESObjectREFR* apRef);

// src: PDB 1.10.155 BGSAttractionObject
struct BGSAttractionObject {
    RefHandle hActor;
    RefHandle hObject;
    BGSLocation* pLocation;
    unsigned int iCommanded;
};

// BGSAttractionObject::BGSAttractionObject // src: PDB 1.10.155
BGSAttractionObject* __fastcall FUN_1407e7e80(BGSAttractionObject* apThis,
                                              TESObjectREFR* apActor,
                                              TESObjectREFR* apObject,
                                              BGSLocation* apLocation,
                                              unsigned int aiCommanded)
{
    apThis->hActor.iBits = 0;
    apThis->hObject.iBits = 0;

    RefHandle handle;

    unsigned int actorBits;
    if (apActor == nullptr || (apActor->m_uiRefCount & 0x3ff) != 0)
    {
        FUN_14000a8a0(&handle, apActor);
        actorBits = handle.iBits;
    }
    else
    {
        actorBits = DAT_1438cce04;
    }
    apThis->hActor.iBits = actorBits;

    unsigned int objectBits;
    if (apObject == nullptr || (apObject->m_uiRefCount & 0x3ff) != 0)
    {
        FUN_14000a8a0(&handle, apObject);
        objectBits = handle.iBits;
    }
    else
    {
        objectBits = DAT_1438cce04;
    }
    apThis->hObject.iBits = objectBits;

    apThis->pLocation = apLocation;
    apThis->iCommanded = aiCommanded;
    return apThis;
}
}   // namespace f4m_1407e7e80

// @f4 0x1407e7f20
namespace f4m_1407e7f20 {
struct Source
{
    uint8_t unknown000[0x28];
    uint32_t unknown028;
};

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0x4];
    void* unknown008;
};

extern uint32_t DAT_1438cce04;

uint32_t FUN_14000a8a0(uint32_t* result);

Object* FUN_1407e7f20(Object* object, const Source* source, void* value)
{
    object->unknown000 = 0;
    uint32_t field;
    if (source && (source->unknown028 & 0x3ff) == 0)
        field = DAT_1438cce04;
    else
        FUN_14000a8a0(&field);
    object->unknown000 = field;
    object->unknown008 = value;
    return object;
}
}   // namespace f4m_1407e7f20

// @f4 0x1407e7f80
namespace f4m_1407e7f80 {
struct ObjectRefHandle;
ObjectRefHandle FUN_14000a8a0(TESObjectREFR* ref);
extern uint32_t DAT_1438cce04;

struct ObjectRefHandle
{
    uint32_t handle;
    ObjectRefHandle() : handle(0) {}
    ObjectRefHandle(TESObjectREFR* ref) : handle(0)
    {
        if (ref && (ref->m_uiRefCount & 0x3FF) == 0)
            handle = DAT_1438cce04;
        else
        {
            ObjectRefHandle created = FUN_14000a8a0(ref);
            handle = created.handle;
        }
    }
};

struct HandleAndValue
{
    HandleAndValue(TESObjectREFR* ref, uint32_t value);
    ObjectRefHandle handle;
    uint32_t value;
};

// src: reasoned name (constructor of a reference-handle plus value pair)
HandleAndValue::HandleAndValue(TESObjectREFR* ref, uint32_t initialValue) :
    handle(ref),
    value(initialValue)
{
}
}   // namespace f4m_1407e7f80

// @f4 0x1407e7ff0
namespace f4m_1407e7ff0 {
struct ObjectRefHandle;
ObjectRefHandle FUN_14000a8a0(TESObjectREFR* ref);
extern uint32_t DAT_1438cce04;

struct ObjectRefHandle
{
    uint32_t handle;
    ObjectRefHandle() : handle(0) {}
    ObjectRefHandle(TESObjectREFR* ref) : handle(0)
    {
        if (ref && (ref->m_uiRefCount & 0x3FF) == 0)
            handle = DAT_1438cce04;
        else
        {
            ObjectRefHandle created = FUN_14000a8a0(ref);
            handle = created.handle;
        }
    }
};

struct HandleAndValue_1407e7ff0
{
    HandleAndValue_1407e7ff0(TESObjectREFR* ref, uint32_t value);
    ObjectRefHandle handle;
    uint32_t value;
};

// src: reasoned name (constructor of a reference-handle plus value pair)
HandleAndValue_1407e7ff0::HandleAndValue_1407e7ff0(TESObjectREFR* ref, uint32_t initialValue) :
    handle(ref),
    value(initialValue)
{
}
}   // namespace f4m_1407e7ff0
