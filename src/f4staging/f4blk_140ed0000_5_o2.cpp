// src/f4staging/f4blk_140ed0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x140ed5070
namespace f4m_140ed5070 {
// addr: 0x140ed5070
// src: public symbol name, PC_PDB_2019 0x140ed5070

struct NPColl_140ed5070
{
    virtual void v00();
};

struct Lambda_140ed5070
{
    NPColl_140ed5070** m_best;
    float* m_mass;
};

struct Node_140ed5070;

struct AVObj_140ed5070
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual Node_140ed5070* IsNode();
};

struct Node_140ed5070 : AVObj_140ed5070
{
};

struct Obj_140ed5070
{
    char pad[0x100];
    NPColl_140ed5070* m_coll;
};

struct Node2_140ed5070
{
    char pad[0x128];
    AVObj_140ed5070** m_data;
    char pad2[0x132 - 0x130];
    unsigned short m_count;
};

extern "C" float FUN_141d803e0(NPColl_140ed5070* c);

int FUN_140ed5070(AVObj_140ed5070* o, const Lambda_140ed5070& v)
{
    unsigned int i = 0;
    int r = i;
    if (o)
    {
        NPColl_140ed5070* c = ((Obj_140ed5070*)o)->m_coll;
        if (c)
        {
            if (((void* (*)(NPColl_140ed5070*))(*(void***)c)[25])(c))
            {
                float m = FUN_141d803e0(c);
                if (m > *v.m_mass)
                {
                    *v.m_mass = m;
                    *v.m_best = c;
                }
            }
        }
        Node2_140ed5070* n = (Node2_140ed5070*)o->IsNode();
        if (n)
        {
            unsigned int count = n->m_count;
            if (count)
            {
                unsigned long long off = i;
                do
                {
                    if (r == 1)
                        break;
                    AVObj_140ed5070* ch = *(AVObj_140ed5070**)(off + (unsigned long long)n->m_data);
                    r = FUN_140ed5070(ch, v);
                    ++i;
                    off += 8;
                } while (i < count);
            }
        }
    }
    return r;
}
}   // namespace f4m_140ed5070

// @f4 0x140ed5140
namespace f4m_140ed5140 {
// FUN_140ed5140: walks a scene graph depth first. Each node is handed to FUN_140ec5d30 with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t FUN_140ec5d30(Visitor* visitor, NiNode* node);

uint32_t FUN_140ed5140(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = FUN_140ec5d30(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = FUN_140ed5140(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140ed5140

// @f4 0x140ed5330
namespace f4m_140ed5330 {
// FUN_140ed5330: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to FUN_140ed5240, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_140ed5330 {
public:
    virtual ~Result_140ed5330();

    volatile long refCount;  // 08
};

void FUN_140ed5240(Result_140ed5330* a_result, void* a_arg);

class Object_140ed5330 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_140ed5330** a_result);  // 20

    void FUN_140ed5330(void* a_arg);
};

void Object_140ed5330::FUN_140ed5330(void* a_arg)
{
    Result_140ed5330* result = 0;
    if (Unk04(&result)) {
        FUN_140ed5240(result, a_arg);
    }
    Result_140ed5330* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_140ed5330

// @f4 0x140ed53b0
namespace f4m_140ed53b0 {
class BSTEventSourceBSMovementDataChangedEvent;  // BSTEventSource<BSMovementDataChangedEvent>
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTEventSource<BSMovementDataChangedEvent>*>: a BSTArray<BSTEventSource<BSMovementDataChangedEvent>*, BSScrapArrayAllocator>.
class BSTEventSourceBSMovementDataChangedEventPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTEventSourceBSMovementDataChangedEventPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTEventSourceBSMovementDataChangedEventPtrScrapArray* BSTEventSourceBSMovementDataChangedEventPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(BSTEventSourceBSMovementDataChangedEvent*));
    return this;
}
}   // namespace f4m_140ed53b0

// @f4 0x140ed5420
namespace f4m_140ed5420 {
class BSTEventSourceBSTransformDeltaEvent;  // BSTEventSource<BSTransformDeltaEvent>
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTEventSource<BSTransformDeltaEvent>*>: a BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSScrapArrayAllocator>.
class BSTEventSourceBSTransformDeltaEventPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTEventSourceBSTransformDeltaEventPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTEventSourceBSTransformDeltaEventPtrScrapArray* BSTEventSourceBSTransformDeltaEventPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(BSTEventSourceBSTransformDeltaEvent*));
    return this;
}
}   // namespace f4m_140ed5420

// @f4 0x140ed5490
namespace f4m_140ed5490 {
class TESQuestTarget;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<TESQuestTarget*>: a BSTArray<TESQuestTarget*, BSScrapArrayAllocator>.
class TESQuestTargetPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    TESQuestTargetPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
TESQuestTargetPtrScrapArray* TESQuestTargetPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(TESQuestTarget*));
    return this;
}
}   // namespace f4m_140ed5490

// @f4 0x140ed5500
namespace f4m_140ed5500 {
struct InitializedOwner140ed5500 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner140ed5500* FUN_140ed5500(InitializedOwner140ed5500* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_140ed5500

// @f4 0x140ed5530
namespace f4m_140ed5530 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class PlayerControllerXRawChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, PlayerControllerXRawChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace f4m_140ed5530

// @f4 0x140ed5590
namespace f4m_140ed5590 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    uint8_t pad28[0x18];
    void* m40; // +0x40
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char DAT_142d2d850[];
extern unsigned char DAT_142d452a0[];
extern unsigned char DAT_142d452c0[];
void FUN_140f63e90(void*);
void FUN_141b41d70(void*, void*, void*, void*);

void* FUN_140ed5590(Object* arChannelName, void* arObject, void* arInitialVal, Object2* apArg1)
{
    arChannelName->m8 = 0;
    (&arChannelName->m0)[0] = DAT_142d2d850;
    FUN_141b41d70(&arChannelName->m10, arObject, arInitialVal, apArg1);
    arChannelName->m18 = 0;
    FUN_140f63e90(&arChannelName->m20);
    arChannelName->m40 = arInitialVal;
    arChannelName->m0 = DAT_142d452a0;
    arChannelName->m20 = DAT_142d452c0;
    arChannelName->m18 = apArg1->m0;
    return arChannelName;
}
}   // namespace f4m_140ed5590

// @f4 0x140ed5680
namespace f4m_140ed5680 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class PlayerControllerYRawChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, PlayerControllerYRawChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace f4m_140ed5680

// @f4 0x140ed56e0
namespace f4m_140ed56e0 {
// The smoothed channel constructed inside the data channel.  src: RTTI
struct SmoothedChannel {
    void* vtbl;      // 0x00
    void* field08;   // 0x08
    uint32_t field10;// 0x10
    float field14;   // 0x14
    float field18;   // 0x18
    float field1c;   // 0x1c
};

// A channel of an animation graph: its vtable, the cached name and the smoothed channel.  src: RTTI
struct AnimationGraphDataChannel {
    void* vtbl;                    // 0x00
    uint32_t field08;              // 0x08
    void* name;                    // 0x10  BSFixedString
    uint32_t field18;              // 0x18
    SmoothedChannel smoothed;      // 0x20
    void* owner;                   // 0x40
};

extern "C" void* DAT_142d2d850;  // ??_7BSAnimationGraphChannel@@6B@
extern "C" void* DAT_142d45250;  // ??_7?$BSTAnimationGraphDataChannel@VActor@@MVPlayerControllerYSmoothedChannel@@@@6B@
extern "C" void* DAT_142d45270;  // ??_7?$BSTAnimationGraphDataChannel@...+...@@6B?$PlayerControllerYSmoothedChannel...
extern "C" void FUN_141b41d70(void* dst, const void* src);   // BSFixedString copy constructor
extern "C" void FUN_140f63d90(SmoothedChannel* channel);      // PlayerControllerYSmoothedChannel constructor

// Builds a smoothed animation graph data channel.  src: RTTI
AnimationGraphDataChannel* FUN_140ed56e0(AnimationGraphDataChannel* self, const void* name,
                                         void* owner, const uint32_t* value)
{
    void** vt = &self->vtbl;
    self->field08 = 0;
    *vt = &DAT_142d2d850;
    FUN_141b41d70(&self->name, name);
    self->field18 = 0;
    FUN_140f63d90(&self->smoothed);
    self->owner = owner;
    self->vtbl = &DAT_142d45250;
    self->smoothed.vtbl = &DAT_142d45270;
    self->field18 = *value;
    return self;
}
}   // namespace f4m_140ed56e0

// @f4 0x140ed5840
#pragma push_macro("FUN_140ed5840")
namespace f4m_140ed5840 {
// addr: 0x140ed5840
// src: PC_PDB_2019 0x140ed5840
// src: public symbol name, PC_PDB_2019 0x140ed5840

class Actor;

class BSFixedString // size 0x8
{
public:
    BSFixedString(const BSFixedString& arOther) throw();
    ~BSFixedString() throw();

    void* pData;
};

// BSIntrusiveRefCounted
struct BSIntrusiveRefCounted_140ed5840
{
    BSIntrusiveRefCounted_140ed5840() : uiRefCount(0) {}

    uint32_t uiRefCount;
};

class BSAnimationGraphChannel : public BSIntrusiveRefCounted_140ed5840
{
public:
    BSAnimationGraphChannel(const BSFixedString& arChannelName) : ChannelName(arChannelName), iValue(0) {}
    virtual ~BSAnimationGraphChannel();
    virtual void PollChannelUpdateImpl(bool abForce) = 0;
    virtual void ResetImpl() = 0;

    BSFixedString ChannelName;
    int32_t iValue;
};

template <class T, class Val>
class PlayerFirstSpeedSmoothedChannel // size 0x28
{
public:
    PlayerFirstSpeedSmoothedChannel() throw();
    virtual ~PlayerFirstSpeedSmoothedChannel();

    uint8_t pad08[0x20];
};

template <class T, class Val, template <class, class> class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel, public Channel<T, Val>
{
public:
    BSTAnimationGraphDataChannel(const BSFixedString& arChannelName, const T& arObject, const Val& arInitialVal);
    virtual ~BSTAnimationGraphDataChannel();
    virtual void PollChannelUpdateImpl(bool abForce);
    virtual void ResetImpl();

    const T& rotObject;
};

typedef BSTAnimationGraphDataChannel<Actor, float, PlayerFirstSpeedSmoothedChannel> PlayerFirstSpeedChannel_140ed5840;

#define FUN_140ed5840 BSTAnimationGraphDataChannel

template <>
PlayerFirstSpeedChannel_140ed5840::FUN_140ed5840(const BSFixedString& arChannelName, const Actor& arObject, const float& arInitialVal)
    : BSAnimationGraphChannel(arChannelName), rotObject(arObject)
{
    iValue = *(const int32_t*)&arInitialVal;
}
}   // namespace f4m_140ed5840
#pragma pop_macro("FUN_140ed5840")

// @f4 0x140ed58c0
namespace f4m_140ed58c0 {
// src: RTTI (vtable symbol names these classes)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& copy);
    void* data;
};

// src: RTTI
class Actor {};

// src: RTTI
struct BSAnimationGraphChannelData {
    BSAnimationGraphChannelData() : field8(0) {}
    uint32_t field8;
};

// src: RTTI
class BSAnimationGraphChannel : public BSAnimationGraphChannelData {
public:
    BSAnimationGraphChannel(const BSFixedString& name) : name(name), field18(0) {}
    virtual void ChannelVirtual() {}
    virtual void SmoothedVirtual() {}

    BSFixedString name;
    uint32_t field18;
};

// src: RTTI
template <class T, class U>
class PlayerPitchDeltaSmoothedChannel {
public:
    PlayerPitchDeltaSmoothedChannel();
    virtual void SmoothedVirtual() {}
    void* data[3];
};

// src: RTTI
template <class T1, class T2, template <class, class> class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel, public Channel<T1, T2> {
public:
    BSTAnimationGraphDataChannel(const BSFixedString& name, void* field40, const uint32_t* value);
    virtual void ChannelVirtual() {}
    virtual void SmoothedVirtual() {}

    void* field40;
};

// src: RTTI
template <class T1, class T2, template <class, class> class Channel>
BSTAnimationGraphDataChannel<T1, T2, Channel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, void* a_field40, const uint32_t* a_value)
    : BSAnimationGraphChannel(name),
      Channel<T1, T2>(),
      field40(a_field40)
{
    this->field18 = *a_value;
}

template class BSTAnimationGraphDataChannel<Actor, float, PlayerPitchDeltaSmoothedChannel>;
}   // namespace f4m_140ed58c0

// @f4 0x140ed5940
namespace f4m_140ed5940 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5940(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5940

// @f4 0x140ed5960
namespace f4m_140ed5960 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5960(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5960

// @f4 0x140ed5980
namespace f4m_140ed5980 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5980(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5980

// @f4 0x140ed59a0
namespace f4m_140ed59a0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed59a0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed59a0

// @f4 0x140ed59c0
namespace f4m_140ed59c0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed59c0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed59c0

// @f4 0x140ed59e0
namespace f4m_140ed59e0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed59e0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed59e0

// @f4 0x140ed5a00
namespace f4m_140ed5a00 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5a00(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5a00

// @f4 0x140ed5a20
namespace f4m_140ed5a20 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5a20(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5a20

// @f4 0x140ed5a40
namespace f4m_140ed5a40 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5a40(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5a40

// @f4 0x140ed5a60
namespace f4m_140ed5a60 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5a60(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5a60

// @f4 0x140ed5a80
namespace f4m_140ed5a80 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5a80(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5a80

// @f4 0x140ed5aa0
namespace f4m_140ed5aa0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5aa0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5aa0

// @f4 0x140ed5ac0
namespace f4m_140ed5ac0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5ac0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5ac0

// @f4 0x140ed5ae0
namespace f4m_140ed5ae0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5ae0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5ae0

// @f4 0x140ed5b00
namespace f4m_140ed5b00 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
};

struct ArrayCount
{
    uint32_t length;
};

ArrayStorage* FUN_141b10fd0(ArrayStorage* storage);
ArrayCount* FUN_141b10d00(ArrayCount* count);

struct Array
{
    ArrayStorage storage;
    ArrayCount count;

    Array* FUN_140ed5b00();
};

Array* Array::FUN_140ed5b00()
{
    FUN_141b10fd0(&storage);
    FUN_141b10d00(&count);
    return this;
}
}   // namespace f4m_140ed5b00

// @f4 0x140ed5b20
namespace f4m_140ed5b20 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5b20(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5b20

// @f4 0x140ed5b40
namespace f4m_140ed5b40 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5b40(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5b40

// @f4 0x140ed5b60
namespace f4m_140ed5b60 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5b60(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5b60

// @f4 0x140ed5b80
namespace f4m_140ed5b80 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5b80(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5b80

// @f4 0x140ed5ba0
namespace f4m_140ed5ba0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5ba0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5ba0

// @f4 0x140ed5bc0
namespace f4m_140ed5bc0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5bc0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5bc0

// @f4 0x140ed5be0
namespace f4m_140ed5be0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5be0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5be0

// @f4 0x140ed5c00
namespace f4m_140ed5c00 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5c00(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5c00

// @f4 0x140ed5c20
namespace f4m_140ed5c20 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5c20(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5c20

// @f4 0x140ed5c40
namespace f4m_140ed5c40 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5c40(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5c40

// @f4 0x140ed5c60
namespace f4m_140ed5c60 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5c60(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5c60

// @f4 0x140ed5c80
namespace f4m_140ed5c80 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5c80(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5c80

// @f4 0x140ed5ca0
namespace f4m_140ed5ca0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5ca0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5ca0

// @f4 0x140ed5cc0
namespace f4m_140ed5cc0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5cc0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5cc0

// @f4 0x140ed5ce0
namespace f4m_140ed5ce0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5ce0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5ce0

// @f4 0x140ed5d00
namespace f4m_140ed5d00 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5d00(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5d00

// @f4 0x140ed5d20
namespace f4m_140ed5d20 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5d20(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5d20

// @f4 0x140ed5d40
namespace f4m_140ed5d40 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5d40(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5d40

// @f4 0x140ed5d60
namespace f4m_140ed5d60 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5d60(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5d60

// @f4 0x140ed5d80
namespace f4m_140ed5d80 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5d80(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5d80

// @f4 0x140ed5da0
namespace f4m_140ed5da0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5da0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5da0

// @f4 0x140ed5dc0
namespace f4m_140ed5dc0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5dc0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5dc0

// @f4 0x140ed5de0
namespace f4m_140ed5de0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5de0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5de0

// @f4 0x140ed5e00
namespace f4m_140ed5e00 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5e00(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5e00

// @f4 0x140ed5e20
namespace f4m_140ed5e20 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5e20(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5e20

// @f4 0x140ed5e40
namespace f4m_140ed5e40 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5e40(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5e40

// @f4 0x140ed5e60
namespace f4m_140ed5e60 {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    void* field_00;
    void* field_08;
    uint32_t field_10;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* FUN_140ed5e60(ScrapArray* array, uint32_t capacity)
{
    array->allocator.field_00 = 0;
    array->allocator.field_08 = 0;
    array->allocator.field_10 = 0;
    FUN_141b10d00(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    FUN_141b10d50(&array->base, functor, capacity, 8);
    return array;
}
}   // namespace f4m_140ed5e60

// @f4 0x140ed5ed0
namespace f4m_140ed5ed0 {
class BSTEventSourceBSTransformDeltaEvent;  // BSTEventSource<BSTransformDeltaEvent>
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSScrapArrayAllocator>
class BSTEventSourceBSTransformDeltaEventPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTEventSourceBSTransformDeltaEventPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTEventSourceBSTransformDeltaEventPtrScrapBSTArray* BSTEventSourceBSTransformDeltaEventPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(BSTEventSourceBSTransformDeltaEvent*));
    return this;
}
}   // namespace f4m_140ed5ed0

// @f4 0x140ed5f40
namespace f4m_140ed5f40 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5f40(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5f40

// @f4 0x140ed5f60
namespace f4m_140ed5f60 {
void FUN_141b10d00(void*);

void* FUN_140ed5f60(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_140ed5f60

// @f4 0x140ed5f90
namespace f4m_140ed5f90 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed5f90(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed5f90

// @f4 0x140ed5fb0
namespace f4m_140ed5fb0 {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    void* field_00;
    void* field_08;
    uint32_t field_10;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* FUN_140ed5fb0(ScrapArray* array, uint32_t capacity)
{
    array->allocator.field_00 = 0;
    array->allocator.field_08 = 0;
    array->allocator.field_10 = 0;
    FUN_141b10d00(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    FUN_141b10d50(&array->base, functor, capacity, 8);
    return array;
}
}   // namespace f4m_140ed5fb0
