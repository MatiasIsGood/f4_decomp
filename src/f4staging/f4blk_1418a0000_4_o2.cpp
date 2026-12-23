// src/f4staging/f4blk_1418a0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418a4080
namespace f4m_1418a4080 {
// Havok success/failure code (hkResult); returned in memory because it has constructors.
struct HavokResult
{
    HavokResult() {}
    HavokResult(int value) : result(value) {}

    int result;  // 0 = success
};

struct HavokAllocator;

// Havok dynamic array of bytes (hkArray layout): data, size, capacity with flags in the top two bits.
struct HavokByteArray
{
    uint8_t* data;
    int size;
    int capacityAndFlags;

    HavokResult FUN_1418a4080(int count);
};

extern HavokAllocator DAT_14382a4d0;

HavokResult FUN_1414d7140(HavokAllocator* allocator, void* array, int count, int elementSize);

// Makes room for count bytes, growing the storage only when the capacity is too small.
HavokResult HavokByteArray::FUN_1418a4080(int count)
{
    if ((capacityAndFlags & 0x3fffffff) < count)
        return FUN_1414d7140(&DAT_14382a4d0, this, count, 1);
    return HavokResult(0);
}
}   // namespace f4m_1418a4080

// @f4 0x1418a40d0
namespace f4m_1418a40d0 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray64 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* FUN_1418a40d0(hkArray64* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        FUN_1414d7140(res, DAT_14382a4d0, self, numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1418a40d0

// @f4 0x1418a4120
namespace f4m_1418a4120 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_1418a4120(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1418a4120

// @f4 0x1418a4190
namespace f4m_1418a4190 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_1418a4190(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    self->m_size = numElem;
}
}   // namespace f4m_1418a4190

// @f4 0x1418a41f0
namespace f4m_1418a41f0 {
struct Allocator;extern Allocator DAT_14382a4d0;
struct Triple {short a,b,c;Triple():a(-2),b(-1),c(-1){} };
struct Element_FUN_14189a230 {void* unknown;void* pointer;Triple first,second;char rest[12];Element_FUN_14189a230():pointer(0){}~Element_FUN_14189a230();};
struct Array_FUN_1418a41f0;void FUN_1414d7140(int*,Allocator*,Array_FUN_1418a41f0*,int,int);
struct Array_FUN_1418a41f0 {Element_FUN_14189a230* data;int count,capacity;void FUN_1418a41f0(int);};
void Array_FUN_1418a41f0::FUN_1418a41f0(int n){int cap=capacity&0x3fffffff;if(cap<n){int twice=cap*2;int next=n<twice?twice:n;int status;FUN_1414d7140(&status,&DAT_14382a4d0,this,next,40);}int removed=count-n;Element_FUN_14189a230* end=data+n;while(--removed>=0)end[removed].~Element_FUN_14189a230();int added=n-count;Element_FUN_14189a230* first=data+count;for(int i=0;i<added;++i)new(first+i)Element_FUN_14189a230;count=n;}
}   // namespace f4m_1418a41f0

// @f4 0x1418a42f0
namespace f4m_1418a42f0 {
struct Allocator;extern Allocator DAT_14382a4d0;
struct Triple{short a,b,c;Triple(){a=-2;b=-1;c=-1;}};struct Element{Triple first,second;unsigned field0c,field10,field14;Element(){}};
struct Array;void FUN_1414d7140(int*,Allocator*,Array*,int,int);
struct Array{Element* data;int count,capacity;void FUN_1418a42f0(int);};
void Array::FUN_1418a42f0(int n){int cap=capacity&0x3fffffff;if(cap<n){int twice=cap*2;int next=n<twice?twice:n;int status;FUN_1414d7140(&status,&DAT_14382a4d0,this,next,24);}int added=n-count;Element* first=data+count;for(int i=0;i<added;++i)new(first+i)Element;count=n;}
}   // namespace f4m_1418a42f0

// @f4 0x1418a43a0
namespace f4m_1418a43a0 {
struct BoundPoint
{
    int16_t x, y, z;

    BoundPoint(int16_t first, int16_t other) throw() : x(first), y(other), z(other) {}
};

struct PackedBounds
{
    BoundPoint minimum;
    BoundPoint maximum;
    uint32_t key;

    PackedBounds() throw() : minimum(-2, -1), maximum(-2, -1) {}
};

struct BoundsArray
{
    PackedBounds* data;
    int32_t size;
    int32_t capacityAndFlags;
};
struct Allocator;
struct Result
{
    int32_t status;
};
extern Allocator DAT_14382a4d0;
void FUN_1414d7140(Result* result, Allocator* allocator, BoundsArray* array, int32_t capacity, int32_t elementSize);

void FUN_1418a43a0(BoundsArray* bounds, int32_t size)
{
    int32_t capacity = bounds->capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int32_t doubledCapacity = capacity * 2;
        int32_t newCapacity = size < doubledCapacity ? doubledCapacity : size;
        Result result;
        FUN_1414d7140(&result, &DAT_14382a4d0, bounds, newCapacity, sizeof(PackedBounds));
    }

    int32_t count = size - bounds->size;
    PackedBounds* entry = bounds->data + bounds->size;
    for (int32_t index = 0; index < count; ++index)
        new (&entry[index]) PackedBounds();
    bounds->size = size;
}
}   // namespace f4m_1418a43a0

// @f4 0x1418a4790
namespace f4m_1418a4790 {
// The destructor of IBehaviorGraphSwapSingleton: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class IBehaviorGraphSwapSingleton {
public:
    virtual ~IBehaviorGraphSwapSingleton();
};

IBehaviorGraphSwapSingleton::~IBehaviorGraphSwapSingleton()
{
}
}   // namespace f4m_1418a4790

// @f4 0x1418a47b0
namespace f4m_1418a47b0 {
// src: RTTI (BSBehaviorGraphSwapGenerator : hkbGenerator : hkbNode) and Havok's class shape. Constructor: the
// generator part for node type 0x16 (its vtable is stored before the member at +0x50 is built by FUN_141872490, so
// that member, the flag bit and +0x78 belong to the generator part), then no swapped generator at +0x90.

class hkbNode;
void FUN_1418bb520(hkbNode* node, int nodeType) throw();   // hkbNode(hkbNodeType)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(int nodeType) { FUN_1418bb520(this, nodeType); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x50 - 0x38];
};

struct Member141872490
{
    Member141872490() { FUN_141872490(); }
    void FUN_141872490() throw();

    char unk00[0x28];
};

// src: Havok (hkbGenerator)
class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(int nodeType) : hkbNode(nodeType), unk78(0) { flags |= 1; }
    virtual ~hkbGenerator();

    Member141872490 unk50;          // 50
    void* unk78;                    // 78
};

// src: RTTI (BSBehaviorGraphSwapGenerator)
class BSBehaviorGraphSwapGenerator : public hkbGenerator
{
public:
    BSBehaviorGraphSwapGenerator();
    virtual ~BSBehaviorGraphSwapGenerator();

    char unk80[0x90 - 0x80];
    void* swapGenerator;            // 90
};

BSBehaviorGraphSwapGenerator::BSBehaviorGraphSwapGenerator() : hkbGenerator(0x16), swapGenerator(0)
{
}
}   // namespace f4m_1418a47b0

// @f4 0x1418a4810
namespace f4m_1418a4810 {
struct FinishLoadedObjectFlag
{
    int32_t finishing;
};

struct VariableBindingSet;
struct GeneratorPartitionInfo;
struct BehaviorGraphSwapGenerator;

extern const void* const DAT_142dc2218[];
extern const void* const DAT_142dcdc78[];

void FUN_1418bb890(BehaviorGraphSwapGenerator* node, FinishLoadedObjectFlag flag);
void FUN_141872490(GeneratorPartitionInfo* partitions);

struct BehaviorGraphSwapGenerator
{
    const void* const* dispatch;
    uint32_t referenceState;
    VariableBindingSet* variableBindings;
    void** cachedBindables;
    uint32_t cachedBindableCount;
    uint32_t cachedBindableCapacity;
    bool bindablesCached;
    uint64_t userData;
    const char* name;
    uint16_t nodeId;
    uint8_t cloneState;
    uint8_t nodeType;

    GeneratorPartitionInfo& PartitionInfo()
    {
        return *reinterpret_cast<GeneratorPartitionInfo*>(reinterpret_cast<char*>(this) + 0x50);
    }

    BehaviorGraphSwapGenerator* FUN_1418a4810(FinishLoadedObjectFlag flag);
};

BehaviorGraphSwapGenerator* BehaviorGraphSwapGenerator::FUN_1418a4810(FinishLoadedObjectFlag flag)
{
    FUN_1418bb890(this, flag);
    dispatch = DAT_142dc2218;
    FUN_141872490(&PartitionInfo());
    userData |= 1;

    dispatch = DAT_142dcdc78;
    if (flag.finishing)
    {
        nodeType = 0x16;
    }
    return this;
}
}   // namespace f4m_1418a4810

// @f4 0x1418a4860
namespace f4m_1418a4860 {
// src: reasoned; the global listener at 0x145b072d0 (slots 1 and 2 take the event and its sender)
class Listener_145b072d0 {
public:
    virtual void Slot00();
    virtual void Slot01(void* event, void* sender);
    virtual void Slot02(void* event, void* sender);
};

extern Listener_145b072d0* DAT_145b072d0;

// src: reasoned; passes the event to slot 1 of the global listener, when there is one. Name unknown.
void FUN_1418a4860(void* sender, void* event)
{
    Listener_145b072d0* listener = DAT_145b072d0;
    if (listener) {
        listener->Slot01(event, sender);
    }
}
}   // namespace f4m_1418a4860

// @f4 0x1418a4880
namespace f4m_1418a4880 {
// src: reasoned; the global listener at 0x145b072d0 (slots 1 and 2 take the event and its sender)
class Listener_145b072d0 {
public:
    virtual void Slot00();
    virtual void Slot01(void* event, void* sender);
    virtual void Slot02(void* event, void* sender);
};

extern Listener_145b072d0* DAT_145b072d0;

// src: reasoned; passes the event to slot 2 of the global listener, when there is one. Name unknown.
void FUN_1418a4880(void* sender, void* event)
{
    Listener_145b072d0* listener = DAT_145b072d0;
    if (listener) {
        listener->Slot02(event, sender);
    }
}
}   // namespace f4m_1418a4880

// @f4 0x1418a48a0
namespace f4m_1418a48a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_1418a4bf0(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_1418a48a0(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0xa0);
    return mem ? FUN_1418a4bf0(mem, arg) : 0;
}
}   // namespace f4m_1418a48a0

// @f4 0x1418a48f0
namespace f4m_1418a48f0 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

bool FUN_1418a48f0(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_1418a48f0

// @f4 0x1418a4910
namespace f4m_1418a4910 {
extern "C" {
extern void* DAT_14382a4d0;
void __fastcall FUN_1414d7140(void* result, void* alloc, void* arr, int reqCap, int elemSize);
}

struct ChildInfo_1418a4910 {
    void* m_node;
    void* m_propertyBag;
    uint16_t m_flags;
    uint8_t m_syncToParent;
    uint8_t m_ignoreEvents;
    uint32_t pad14;
    ChildInfo_1418a4910() : m_node(0), m_propertyBag(0), m_flags(0), m_syncToParent(0), m_ignoreEvents(0) {}
};

__forceinline void construct_1418a4910(ChildInfo_1418a4910* p, int n) {
    for (int i = 0; i < n; ++i) {
        new (&p[i]) ChildInfo_1418a4910();
    }
}

struct ChildInfoArray_1418a4910 {
    ChildInfo_1418a4910* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap + cap;
            int newCap = (cap2 > n) ? cap2 : n;
            int res;
            FUN_1414d7140(&res, &DAT_14382a4d0, this, newCap, (int)sizeof(ChildInfo_1418a4910));
        }
        construct_1418a4910(m_data + m_size, n - m_size);
        m_size = n;
    }
};

struct ChildrenInfo_1418a4910 {
    ChildInfoArray_1418a4910* m_childInfos;
};

struct Node_1418a4910 {
    uint8_t pad00[0x90];
    void* m_child;

    void getChildren(int flags, ChildrenInfo_1418a4910& childrenInfo);
};

// Populates the child info list with the swap generator's active child node.
// src: PC_PDB_2019 0x1418a4910
void Node_1418a4910::getChildren(int flags, ChildrenInfo_1418a4910& childrenInfo) {
    (void)flags;
    if (m_child != 0) {
        childrenInfo.m_childInfos->setSize(1);
        childrenInfo.m_childInfos->m_data[0].m_node = m_child;
        childrenInfo.m_childInfos->m_data[0].m_syncToParent = 1;
    }
}
}   // namespace f4m_1418a4910

// @f4 0x1418a49f0
namespace f4m_1418a49f0 {
extern "C" {
extern uint32_t DAT_145b02f18;
extern char DAT_142dcdd68[];
extern char DAT_142c630d0[];
extern __m128 DAT_143828650;
extern __m128 DAT_143828480;
void FUN_14188b200(void* existing, void* slot);
}

struct ProfileEntry_1418a49f0
{
    const char* name;    
    uint32_t timestamp;  
    uint32_t unk0C;      
};

struct ProfileStack_1418a49f0
{
    void* unk00;                     
    ProfileEntry_1418a49f0* current; 
    void* unk10;                     
    ProfileEntry_1418a49f0* end;     
};

static inline void profilePush_1418a49f0(const char* name)
{
    ProfileStack_1418a49f0* stack = (ProfileStack_1418a49f0*)TlsGetValue(DAT_145b02f18);
    ProfileEntry_1418a49f0* entry = stack->current;
    if (entry < stack->end)
    {
        entry->name = name;
        entry->timestamp = (uint32_t)__rdtsc();
        stack->current = entry + 1;
    }
}

struct Generator_1418a49f0
{
    void* unk00; 
    void* unk08; 
    void* unk10; 
    void* unk18; 
    void* unk20; 
    void* unk28; 
    void* unk30; 
    void* unk38; 
    void* unk40; 
    void* unk48; 
    void* unk50; 
    void* unk58; 
    void* unk60; 
    void* unk68; 
    void* unk70; 
    void* unk78; 
    void* unk80; 
    void* unk88; 
    void* unk90; 
};

struct GraphState_1418a49f0
{
    int32_t unk00;  
    int32_t unk04;  
    uint64_t unk08; 
    uint32_t unk10; 
    int16_t unk14;  
    uint16_t unk16; 
    float unk18;    
    uint32_t unk1C; 
    uint64_t unk20; 
    uint64_t unk28; 
    int16_t unk30;  
    int16_t unk32;  
    int16_t unk34;  
    uint16_t unk36; 
    uint16_t unk38; 
    uint16_t unk3A; 
    uint8_t unk3C;  
};

void FUN_1418a49f0(Generator_1418a49f0* generator, void* unused, void** sourceSlot, GraphState_1418a49f0** graphSlot)
{
    profilePush_1418a49f0(DAT_142dcdd68);

    if (generator->unk90 != 0)
    {
        void* existing = *sourceSlot;
        if (graphSlot != existing && existing != 0)
            FUN_14188b200(existing, graphSlot);
    }
    else
    {
        (*graphSlot)->unk18 = 1.0f;
        __m128 zero = _mm_setzero_ps();
        char* block = (char*)(*graphSlot) + (*graphSlot)->unk14;
        *(__m128*)block = zero;
        *(__m128*)(block + 0x10) = DAT_143828650;
        *(__m128*)(block + 0x20) = DAT_143828480;

        char* tail = (char*)(*graphSlot) + (int64_t)(*graphSlot)->unk32 * 0x30 + (*graphSlot)->unk34;
        for (int32_t i = 0; i < (((*graphSlot)->unk04 > 2 && ((*graphSlot)->unk3C & 0x10) == 0) ? (int32_t)(*graphSlot)->unk32 + 1 : 0); )
        {
            *(int32_t*)tail = 0;
            ++i;
            tail += 4;
        }
    }

    profilePush_1418a49f0(DAT_142c630d0);
}
}   // namespace f4m_1418a49f0

// @f4 0x1418a4b30
namespace f4m_1418a4b30 {
class BSBehaviorGraphSwapGenerator;

bool FUN_1418a4b30(const BSBehaviorGraphSwapGenerator*)
{
    return true;
}
}   // namespace f4m_1418a4b30

// @f4 0x1418a4b40
namespace f4m_1418a4b40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

struct SubObj {
    uint64_t unk00[15];
    void* unk78;
    uint64_t unk80;
    uint32_t unk88;
    uint16_t unk8c;
    uint8_t flag8e;
};

struct ArgVtbl {
    void* fn[16];
    void* fn80;
};

struct Arg2 {
    ArgVtbl* vtbl;
    void* cached;
};

struct Host {
    uint64_t unk00[15];
    SubObj* obj78;
    uint64_t unk80[2];
    void* unk90;
};

extern "C" SubObj* FUN_14173d880(void* a, void* b);
extern "C" SubObj* FUN_1418bba60(void* mem);
extern "C" void FUN_1416550a0(SubObj* dst, void* src, uint32_t sz);
extern "C" void FUN_1418a4e30(Host* self);

void FUN_1418a4b40(Host* self, Arg2* arg2) {
    void* p90 = self->unk90;
    if (p90) {
        void* key = arg2->cached;
        if (!key) {
            key = arg2->vtbl->fn80;
        }
        void* src = FUN_14173d880(key, p90)->unk78;
        if (!self->obj78) {
            hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
            void* mem = r->m_heap->blockAlloc(0xa8);
            self->obj78 = mem ? FUN_1418bba60(mem) : 0;
        }
        SubObj* dst = self->obj78;
        FUN_1416550a0(dst, src, 0xa8);
        dst->flag8e = 0;
    } else {
        FUN_1418a4e30(self);
    }
}
}   // namespace f4m_1418a4b40

// @f4 0x1418a4bf0
namespace f4m_1418a4bf0 {
struct VariableBindingSet;
struct GeneratorPartitionInfo { uint8_t state[0x28]; };
struct BehaviorGraph;
struct BehaviorGraphSwapGenerator;

extern const void* const DAT_142dc2218[];
extern const void* const DAT_142dcdc78[];

void FUN_1418bb5a0(BehaviorGraphSwapGenerator* node, const BehaviorGraphSwapGenerator& source);
void FUN_141872490(GeneratorPartitionInfo* partitions);

struct BehaviorGraphSwapGenerator
{
    const void* const* dispatch;
    uint32_t referenceState;
    VariableBindingSet* variableBindings;
    void** cachedBindables;
    uint32_t cachedBindableCount;
    uint32_t cachedBindableCapacity;
    bool bindablesCached;
    uint64_t userData;
    const char* name;
    uint16_t nodeId;
    uint8_t cloneState;
    uint8_t nodeType;

    void* generatorSync;
    GeneratorPartitionInfo partitions;
    BehaviorGraph* activeGraph;
    void* graphBinding;
    void* graphMetadata;
    BehaviorGraph* replacementGraph;

    BehaviorGraphSwapGenerator* FUN_1418a4bf0(const BehaviorGraphSwapGenerator& source);
};

BehaviorGraphSwapGenerator* BehaviorGraphSwapGenerator::FUN_1418a4bf0(const BehaviorGraphSwapGenerator& source)
{
    FUN_1418bb5a0(this, source);
    dispatch = DAT_142dc2218;
    FUN_141872490(&partitions);

    dispatch = DAT_142dcdc78;
    activeGraph = 0;
    BehaviorGraph* replacement = source.replacementGraph;
    userData |= 1;
    replacementGraph = replacement;
    return this;
}
}   // namespace f4m_1418a4bf0

// @f4 0x1418a4c60
namespace f4m_1418a4c60 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_1418a4c60(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1418a4c60

// @f4 0x1418a4c90
namespace f4m_1418a4c90 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_1418a4c90(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1418a4c90

// @f4 0x1418a4ce0
namespace f4m_1418a4ce0 {
void FUN_1418a4df0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSBehaviorGraphSwapGenerator; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSBehaviorGraphSwapGenerator(void* object, uint32_t flags) {
    FUN_1418a4df0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 160 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_1418a4ce0

// @f4 0x1418a4d80
namespace f4m_1418a4d80 {
struct Object_1418a4d80;

struct Manager_1418a4d80
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual uint32_t Adjust(Object_1418a4d80* source, Object_1418a4d80* target, uint32_t value); // slot 4
};

struct Modifier_1418a4d80
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual uint32_t Adjust(uint32_t value); // slot 4
};

extern Manager_1418a4d80* DAT_145b072d8;

struct Object_1418a4d80
{
    uint32_t FUN_1418a4d80(Object_1418a4d80* target, uint32_t value);

    uint8_t             unk000[0x30];
    void*               unk030;   // 0x30
    uint8_t             unk038[0xB8];
    Modifier_1418a4d80* modifier; // 0xF0
    uint8_t             unk0F8[0xB2];
    bool                managed;  // 0x1AA
};

// Adjusts the value through the manager when both objects take part, otherwise through the target's modifier.
uint32_t Object_1418a4d80::FUN_1418a4d80(Object_1418a4d80* target, uint32_t value)
{
    Manager_1418a4d80* manager = DAT_145b072d8;
    if (manager && managed && this != target && target->unk030)
    {
        return manager->Adjust(this, target, value);
    }
    Modifier_1418a4d80* modifier = target->modifier;
    if (!modifier)
    {
        return value;
    }
    return modifier->Adjust(value);
}
}   // namespace f4m_1418a4d80

// @f4 0x1418a4de0
namespace f4m_1418a4de0 {
// src: RTTI
class IBehaviorGraphSymbolSwapSingleton
{
public:
    IBehaviorGraphSymbolSwapSingleton() {}
    virtual ~IBehaviorGraphSymbolSwapSingleton();

    void FUN_1418a4de0();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IBehaviorGraphSymbolSwapSingleton::FUN_1418a4de0()
{
    this->IBehaviorGraphSymbolSwapSingleton::IBehaviorGraphSymbolSwapSingleton();
}
}   // namespace f4m_1418a4de0

// @f4 0x1418a4df0
namespace f4m_1418a4df0 {
extern void* DAT_142dc2218[];
void FUN_1418a4ff0(void* apThis);
void FUN_14171ccb0(void* apThis);

void FUN_1418a4df0(void** apThis)
{
	*apThis = DAT_142dc2218;
	FUN_1418a4ff0(apThis);
	FUN_14171ccb0(apThis);
}
}   // namespace f4m_1418a4df0

// @f4 0x1418a4e20
namespace f4m_1418a4e20 {
// src: PC_PDB_2019 (hkbGenerator), 136 bytes
class hkbGenerator {
public:
    virtual bool canRecycleOutput() const;
};

// The base generator does not recycle its output.
// src: PC_PDB_2019 0x1418a4e20
bool hkbGenerator::canRecycleOutput() const
{
    return false;
}
}   // namespace f4m_1418a4e20

// @f4 0x1418a4e30
namespace f4m_1418a4e30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x78];
    Object4* m78; // +0x78
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
};

struct Object4
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
    int m88; // +0x88
    unsigned char m8c; // +0x8c
    uint8_t pad8d[0x13];
    unsigned int ma0; // +0xa0
    int ma4; // +0xa4
};

extern int DAT_145b02960;
void* FUN_1418bba60(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* FUN_1418a4e30(Object* apArg1)
{
    if (apArg1->m78 == 0)
    {
        Object2* result = (Object2*)TlsGetValue(DAT_145b02960);
        void* result2 = result->m58->vf1(0xa8);
        void* value4 = result2;
        if (result2 != 0)
        {
            void* result3 = FUN_1418bba60(result2);
            value4 = result3;
        }
        apArg1->m78 = (Object4*)value4;
    }
    Object4* value5 = apArg1->m78;
    apArg1->m78->m8c = 0;
    value5->m80 = 0;
    value5->m88 = 0x3f800000;
    value5->ma4 = 0x3f800000;
    value5->ma0 = 0xbf800000;
    return value5;
}
}   // namespace f4m_1418a4e30

// @f4 0x1418a4eb0
namespace f4m_1418a4eb0 {
struct Obj_1418a4eb0
{
    void FUN_1418a4eb0();
};

void Obj_1418a4eb0::FUN_1418a4eb0()
{
}
}   // namespace f4m_1418a4eb0

// @f4 0x1418a4ec0
namespace f4m_1418a4ec0 {
class hkaSkeleton;
class hkbGeneratorPartitionInfo {
public:
    hkbGeneratorPartitionInfo();
    void mergePartitionInfos(const hkaSkeleton &skeleton, const hkbGeneratorPartitionInfo &info);
    unsigned m_boneMask[8], m_partitionMask[1];
    short m_numBones, m_numMaxPartitions;
};
class hkbSetup {
public:
    char m_pad[0x20];
    hkaSkeleton *m_skeleton;
};
class hkbCharacter {
public:
    char m_pad[0x78];
    hkbSetup *m_setup;
};
class hkbContext {
public:
    hkbCharacter *m_character;
};
class hkbGenerator;
struct hkbNodeChildInfo {
    hkbGenerator *m_node;
    hkbGenerator *m_nodeClone;
    hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};
class hkbGenerator : public hkReferencedObject {
public:
    char m_pad[0x40];
    hkbGeneratorPartitionInfo m_partitionInfo;
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo> &activeChildren, const hkbContext &context);
};

// src: PC_PDB_2019 0x1418a4ec0
void hkbGenerator::computePartitionInfo(const hkArray<hkbNodeChildInfo> &activeChildren, const hkbContext &context) {
    int numChildren = activeChildren.getSize();
    if (numChildren == 0) {
        hkbGeneratorPartitionInfo info;
        m_partitionInfo = info;
    } else {
        m_partitionInfo = activeChildren[0].m_nodeClone->m_partitionInfo;
    }
    const hkaSkeleton *skeleton = context.m_character->m_setup->m_skeleton;
    for (int i = 1; i < numChildren; ++i) {
        m_partitionInfo.mergePartitionInfos(*skeleton, activeChildren[i].m_nodeClone->m_partitionInfo);
    }
}
}   // namespace f4m_1418a4ec0

// @f4 0x1418a4ff0
namespace f4m_1418a4ff0 {
extern uint32_t DAT_145b02960;

struct Object_1418a4ff0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* ptr, uint32_t size);
};

struct TlsBlock_1418a4ff0 {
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
    Object_1418a4ff0* allocator;
};

struct Owner_1418a4ff0 {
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
    void* buffer;
};

void FUN_1418a4ff0(Owner_1418a4ff0* owner)
{
    void* buffer = owner->buffer;
    if (buffer) {
        TlsBlock_1418a4ff0* tls = (TlsBlock_1418a4ff0*)TlsGetValue(DAT_145b02960);
        tls->allocator->unk10(buffer, 0xa8);
    }
    owner->buffer = 0;
}
}   // namespace f4m_1418a4ff0
