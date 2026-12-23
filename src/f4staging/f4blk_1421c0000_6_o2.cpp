// src/f4staging/f4blk_1421c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421c6170
namespace f4m_1421c6170 {
namespace Scaleform
{
namespace GFx
{

class ASString
{
public:
	unsigned char m_data[8];
};

namespace AS3
{

class CheckResult
{
public:
	CheckResult(bool result);
	~CheckResult()
	{
	}
	void DoNotCheck() const
	{
	}

private:
	bool Result;
};

class Value
{
public:
	CheckResult Convert2String(ASString& result) const;
};

namespace Instances
{
namespace fl_net
{

class URLRequest
{
public:
	virtual void AS3Constructor(unsigned int argc, const Value* argv);

private:
	unsigned char m_head[0x38];
	ASString m_url;
};

// src: PC_PDB_2019 0x1421c6170
void URLRequest::AS3Constructor(unsigned int argc, const Value* argv)
{
	if (argc < 1)
		return;
	argv[0].Convert2String(m_url).DoNotCheck();
}

}
}
}
}
}
}   // namespace f4m_1421c6170

// @f4 0x1421c61a0
namespace f4m_1421c61a0 {
struct Source_1421c61a0
{
    uint8_t unk00[0x40];
    uint32_t field40;   
    uint32_t field44;   
    uint32_t field48;   
    uint32_t field4c;   
};

struct Dest_1421c61a0
{
    uint8_t unk00[0x20];
    uint8_t unk20[0x20];
};

void FUN_142087920(Dest_1421c61a0* dest, uint32_t* unused, uint32_t* source);

void FUN_1421c61a0(Source_1421c61a0* source, uint32_t count, Dest_1421c61a0* dest)
{
    if (count < 1)
        return;

    uint32_t unused;
    FUN_142087920(dest, &unused, &source->field40);

    if (count >= 2)
        FUN_142087920((Dest_1421c61a0*)((uint8_t*)dest + 0x20), &unused, &source->field48);
}
}   // namespace f4m_1421c61a0

// @f4 0x1421c62b0
namespace f4m_1421c62b0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1421c0da0(void*, void*, void*, void*);

void FUN_1421c62b0(void* apArg1, Object* apArg2, void* apArg3)
{
    StackObj20 tmp;
    void* value = apArg2->m0;
    tmp.m8 = apArg3;
    tmp.m0 = apArg2;
    FUN_1421c0da0(apArg1, apArg1, &tmp, value);
}
}   // namespace f4m_1421c62b0

// @f4 0x1421c62e0
namespace f4m_1421c62e0 {
namespace Scaleform {
namespace GFx {
class ASStringNode {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t HashFlags;   // 1c
};
class ASString {
public:
    size_t GetHash() const { return pNode->HashFlags; }
    ASStringNode* pNode;
};
struct ASStringHashFunctor {
    size_t operator()(const ASString& str) const { return str.GetHash(); }
};
namespace AS3 {
template <class T>
class SPtr {
public:
    T* pObject;
};
namespace Instances { namespace fl_net {
class SharedObject;
}}
}
}

template <class T, int SID>
struct AllocatorLH {
};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        NodeRef(const C& f, const U& s) {
            pSecond = &s;
            pFirst = &f;
        }
        const C* pFirst;
        const U* pSecond;
    };
    struct NodeHashF {
    };
    struct NodeAltHashF {
    };
    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry {
};

template <class C, class U, class HashF, class Allocator, class HashNodeT, class Entry, class Container>
class Hash;

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
    template <class, class, class, class, class, class, class>
    friend class Hash;
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, size_t hashValue);
    void* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> {
};

template <class C, class U, class HashF, class Allocator, class HashNodeT, class Entry, class Container>
class Hash {
public:
    void Add(const C& key, const U& value);
    Container mHash;
};
}

typedef Scaleform::GFx::ASString SFString;
typedef Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject> SharedObjectPtr;
typedef Scaleform::HashNode<SFString, SharedObjectPtr, Scaleform::GFx::ASStringHashFunctor> SharedObjectNode;
typedef Scaleform::AllocatorLH<SFString, 324> SharedObjectAllocator;
typedef Scaleform::HashsetNodeEntry<SharedObjectNode, SharedObjectNode::NodeHashF> SharedObjectEntry;
typedef Scaleform::HashSet<SharedObjectNode, SharedObjectNode::NodeHashF, SharedObjectNode::NodeAltHashF, SharedObjectAllocator, SharedObjectEntry> SharedObjectSet;

// src: PC_PDB_2019 0x1421c62e0
template <>
void Scaleform::Hash<SFString, SharedObjectPtr, Scaleform::GFx::ASStringHashFunctor, SharedObjectAllocator, SharedObjectNode, SharedObjectEntry, SharedObjectSet>::Add(const SFString& key, const SharedObjectPtr& value) {
    SharedObjectNode::NodeRef e(key, value);
    mHash.add(this, e, Scaleform::GFx::ASStringHashFunctor()(key));
}
}   // namespace f4m_1421c62e0

// @f4 0x1421c67a0
namespace f4m_1421c67a0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* ptr);
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;     // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

struct Memory
{
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <int Stat>
struct AllocatorBaseGH
{
    static void Free(void* p) { Memory::Free(p); }
};

template <class T, int Stat>
struct AllocatorGH : AllocatorBaseGH<Stat> {};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetMinCapacity() const { return 0; }
    bool NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;                // 0x00
    UPInt Size;             // 0x08
    SizePolicy Policy;      // 0x10

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;
        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();
        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        Size = newSize;
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    void PushBack(const T& val);
    void Clear() { this->ResizeNoConstruct(this, 0); }
};

namespace GFx {

class SharedObjectVisitor
{
public:
    virtual ~SharedObjectVisitor();
    virtual void Begin() = 0;
    char pad08[8];
};

namespace AS3 {

class VM;

namespace Instances { namespace fl { class Object; } }

class ASSharedObjectLoader : public SharedObjectVisitor
{
public:
    virtual void Begin();

    VM* pVM;                                                                                 // 0x10
    Instances::fl::Object* pData;                                                            // 0x18
    ArrayData<Instances::fl::Object*, AllocatorGH<Instances::fl::Object*, 2>, ArrayDefaultPolicy> ObjectStack;   // 0x20
    bool bArrayIsTop;                                                                        // 0x38
};

// src: PC_PDB_2019 0x1421c67a0
void ASSharedObjectLoader::Begin()
{
    ObjectStack.Clear();
    ObjectStack.PushBack(pData);
}

}
}
}
}   // namespace f4m_1421c67a0

// @f4 0x1421c6810
namespace f4m_1421c6810 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1421cae80(Container* object, void* context, uint64_t size);

void FUN_1421c6810(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1421cae80(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1421cae80(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1421c6810

// @f4 0x1421c6860
namespace f4m_1421c6860 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1421cafb0(Container* object, void* context, uint64_t size);

void FUN_1421c6860(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1421cafb0(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1421cafb0(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1421c6860

// @f4 0x1421c68b0
namespace f4m_1421c68b0 {
struct Manager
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
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* DAT_146577eb0;

void FUN_1421c68b0(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        DAT_146577eb0->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_1421c68b0

// @f4 0x1421c6910
namespace f4m_1421c6910 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_1421c6910(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            DAT_146577eb0->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421c6910

// @f4 0x1421c6a40
namespace f4m_1421c6a40 {
namespace Scaleform {

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

class ASString
{
public:
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASStringNode* pNode;
};

struct ASStringHashFunctor {};

namespace AS3 {

template <int N>
class RefCountBaseGC
{
    template <class T> friend class SPtr;
    void ReleaseInternal() const throw();
    char pad[0x20];
public:
    uint32_t RefCount;
};

template <class T>
class SPtr
{
public:
    ~SPtr() throw()
    {
        T* p = pObject;
        if (p)
        {
            if ((uintptr_t)p & 1)
                pObject = (T*)((uintptr_t)p - 1);
            else if (p->RefCount & 0x3FFFFF)
            {
                p->RefCount = p->RefCount - 1;
                p->ReleaseInternal();
            }
        }
    }
    T* pObject;
};

namespace Instances { namespace fl_net {
class SharedObject : public RefCountBaseGC<328> {};
} }

} }

template <class K, class V, class H>
struct HashNode
{
    struct NodeHashF {};
    K First;
    V Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    void Clear() throw();
    int64_t NextInChain;
    C Value;
};

typedef HashNode<GFx::ASString, GFx::AS3::SPtr<GFx::AS3::Instances::fl_net::SharedObject>, GFx::ASStringHashFunctor> SharedNode;

// src: PC_PDB_2019 0x1421c6a40
template <>
void HashsetNodeEntry<SharedNode, SharedNode::NodeHashF>::Clear() throw()
{
    Value.Second.~SPtr();
    Value.First.~ASString();
    NextInChain = -2;
}

}
}   // namespace f4m_1421c6a40

// @f4 0x1421c6aa0
namespace f4m_1421c6aa0 {
namespace Scaleform {

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Object;
}
}
}
}

template <class T>
struct ConstructorMov
{
    static void Construct(void* p, T const& source)
    {
        if (p)
            *static_cast<T*>(p) = source;
    }
};

// src: PC_PDB_2019 0x1421c6aa0
template struct ConstructorMov<GFx::AS3::Instances::fl::Object*>;

}
}   // namespace f4m_1421c6aa0

// @f4 0x1421c6ab0
namespace f4m_1421c6ab0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421c6ab0() {
}
}   // namespace f4m_1421c6ab0

// @f4 0x1421c6ac0
namespace f4m_1421c6ac0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value {
public:
    int GetKind() const { return Flags & 0x1f; }
    bool IsUndefined() const { return GetKind() == 0; }
    bool IsNull() const {
        int kind = GetKind();
        return ((kind >= 12 && kind <= 15) || kind == 10) && value == 0;
    }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

    uint32_t Flags; // +0x00
    void* Bonus;    // +0x08
    void* value;    // +0x10
    void* unk18;    // +0x18
};

class VMAppDomain;

class VM {
public:
    CheckResult ConstructBuiltinValue(Value& v, const char* gname, unsigned int argc, const Value* argv);
    bool IsException() const { return HandleException; }

private:
    bool Construct(const char* gname, VMAppDomain& appDomain, Value& result, unsigned int argc, const Value* argv,
                   bool extCall);

public:
    const void* const* vtable;   // +0x000
    bool Initialized;            // +0x008
    bool InDestructor;           // +0x009
    bool LoadingAbcFile;         // +0x00A
    void* StringManagerRef;      // +0x010
    void* GC;                    // +0x018
    void* UI;                    // +0x020
    int InInitializer;           // +0x028
    void* MHeap;                 // +0x030
    void* XMLSupport_;           // +0x038
    void* OpStack[4];            // +0x040
    void* RegisterFile[5];       // +0x060
    void* ScopeStack[4];         // +0x088
    bool HandleException;        // +0x0A8
    Value ExceptionObj;          // +0x0B0
    void* GlobalObjects[3];      // +0x0D0
    void* CallStack[22];         // +0x0E8
    VMAppDomain* SystemDomain;   // +0x198
    VMAppDomain* CurrentDomain;  // +0x1A0
};

// Constructs a builtin class instance by name in the current domain and reports whether a value came back.
CheckResult VM::ConstructBuiltinValue(Value& v, const char* gname, unsigned int argc, const Value* argv)
// src: PC_PDB_2019 0x1421c6ac0
{
    Construct(gname, *CurrentDomain, v, argc, argv, true);
    return CheckResult(!IsException() && !v.IsNullOrUndefined());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421c6ac0

// @f4 0x1421c6bf0
namespace f4m_1421c6bf0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421c6bf0() {
}
}   // namespace f4m_1421c6bf0

// @f4 0x1421c6c00
namespace f4m_1421c6c00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct RefNode;
struct Event;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x208];
    void* m208;
};

struct RefNode
{
    uint8_t pad0[0x18];
    int refCount;
};

struct Event
{
    uint8_t pad0[0x20];
    int refCount;
    uint8_t pad24[0x2c];
    void* target;
};

void* FUN_1420c6790(void*);
void* FUN_1420d1b30(void*, Object*);
RefNode* FUN_1421abe60(void*, void*, int, int);
void* FUN_1421aca00(void*);
void* FUN_14221f1a0(Object*, void*, void*, int, unsigned char);
void* FUN_142220bc0(Object*, void*, int);
unsigned char FUN_142222300(Object*, void*, int);

static inline void ReleaseEventIfNeeded(Event* evt)
{
    if (((uintptr_t)evt & 1) != 0)
        return;
    int count = evt->refCount;
    if ((count & 0x3fffff) == 0)
        return;
    evt->refCount = count - 1;
    FUN_1420c6790(evt);
}

static inline void ReleaseName(RefNode* node)
{
    if (--node->refCount == 0)
        FUN_1421aca00(node);
}

void FUN_1421c6c00(Object* apArg1)
{
    Object2* base;
    base = apArg1->m28;
    int flags;
    flags = 0;
    auto t2 = base->m80->m10->m208;
    RefNode* evtName = (RefNode*)FUN_1421abe60(t2, "close", 5, flags);
    ++evtName->refCount;

    if (FUN_142222300(apArg1, &evtName, 0) != 0)
    {
        Event* efe;
        FUN_14221f1a0(apArg1, &efe, &evtName, 0, 0);
        auto t1 = (uint8_t*)efe;
        FUN_1420d1b30(t1 + 0x50, apArg1);
        FUN_142220bc0(apArg1, efe, 0);
        if (efe != 0)
            ReleaseEventIfNeeded(efe);
    }

    ReleaseName(evtName);
}
}   // namespace f4m_1421c6c00

// @f4 0x1421c6cd0
namespace f4m_1421c6cd0 {
void FUN_1420c6790(__int64);          // ReleaseInternal
void FUN_1420d1b30(__int64, __int64); // SPtr<Object>::SetPtr
void FUN_1421aca00(__int64);          // ASStringNode::ReleaseNode
void FUN_14221f1a0(__int64, __int64, __int64, bool, bool);
void FUN_142220bc0(__int64, __int64, bool);
bool FUN_142222300(__int64, __int64, bool);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
class ASStringNode  // src: PDB 1.10.155
{
public:
    char pad00[0x18];
    int RefCount;  // 0x18
};

class ASString  // src: PDB 1.10.155
{
public:
    ASStringNode* pNode;
};

template <class T>
class SPtr  // src: PDB 1.10.155
{
public:
    T* pObject;
};

class VM;  // src: PDB 1.10.155

class RefCountBaseGC  // src: PDB 1.10.155
{
public:
    char pad00[0x20];
    unsigned int RefCount;  // 0x20
};

class VM  // src: PDB 1.10.155
{
public:
    char pad00[0x298];
    ASStringNode* pEventName;  // 0x298, vtable slot 83
};

namespace fl
{
class Object : public RefCountBaseGC  // src: PDB 1.10.155
{
public:
    char pad24[0x2C];
    SPtr<Object> Target;  // 0x50
    char pad58[0x278];
    VM* pVM;  // 0x2d0
};
}  // namespace fl

namespace fl_events
{
class Event : public fl::Object  // src: PDB 1.10.155
{
};
}  // namespace fl_events

class VMPTraits  // src: PDB 1.10.155
{
public:
    char pad00[0x80];
    fl::Object* pObject;  // 0x80
};

namespace fl_net
{
class URLLoader  // src: PDB 1.10.155
{
public:
    char pad00[0x28];
    VMPTraits* pTraits;  // 0x28

    void ExecuteCompleteEvent();  // src: PC_PDB_2019 0x1421c6cd0
};

// Dispatches the complete event when the loader has a listener.
void URLLoader::ExecuteCompleteEvent()
{
    ASString evtName;
    evtName.pNode = this->pTraits->pObject->pVM->pEventName;
    ++evtName.pNode->RefCount;
    if (FUN_142222300((__int64)this, (__int64)&evtName, false))
    {
        SPtr<fl_events::Event> efe;
        FUN_14221f1a0((__int64)this, (__int64)&efe, (__int64)&evtName, false, false);
        FUN_1420d1b30((__int64)&efe.pObject->Target, (__int64)this);
        FUN_142220bc0((__int64)this, (__int64)efe.pObject, false);
        fl_events::Event* pObject = efe.pObject;
        if (pObject != nullptr && ((__int64)pObject & 1) == 0)
        {
            unsigned int refCount = pObject->RefCount;
            if ((refCount & 0x3FFFFF) != 0)
            {
                pObject->RefCount = refCount - 1;
                FUN_1420c6790((__int64)pObject);
            }
        }
    }
    ASStringNode* pNode = evtName.pNode;
    if (--evtName.pNode->RefCount == 0)
        FUN_1421aca00((__int64)pNode);
}
}  // namespace fl_net
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1421c6cd0

// @f4 0x1421c6d80
namespace f4m_1421c6d80 {
// src: PC_PDB_2019 0x1421c6d80

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned long RefCount;        // +0x18
    unsigned long HashFlags;
    unsigned int Size;
    void ReleaseNode() throw();
};

class ASString {
public:
    ASStringNode* node_;
    ~ASString() throw() {
        ASStringNode* n = node_;
        if (--n->RefCount == 0)
            n->ReleaseNode();
    }
};

struct ASStringManager {
    char pad0[0x200];
    ASStringNode* pDummy;
    ASStringNode* CreateConstStringNode(const char* p, unsigned __int64 len, unsigned long flags) throw();
};

struct StrChain3 {
    char pad3[0x208];
    ASStringManager* pMgr; // +0x208
};
struct StrChain2 {
    char pad2[0x10];
    StrChain3* p3; // +0x10
};
struct StrChain1 {
    char pad1[0x80];
    StrChain2* p2; // +0x80
};

namespace AS3 {

namespace Instances {
namespace fl {
class Object {
public:
    char pad[0x28];
    StrChain1* pChain1; // +0x28
};
} // namespace fl
} // namespace Instances

template <class T>
class SPtr {
public:
    T* pObject;
    SPtr& SetPtr(T* p) throw();
    ~SPtr() throw();
};

namespace Instances {
namespace fl_events {

class Event;

class EventDispatcher : public Instances::fl::Object {
public:
    bool HasEventHandler(const ASString& name, bool b) const throw();
    SPtr<Event> CreateEventObject(const ASString& name, bool b1, bool b2) throw();
protected:
    bool DispatchSingleEvent(Event* pEvent, bool b) throw();
};

} // namespace fl_events
} // namespace Instances

template <unsigned int N>
class RefCountBaseGC {
private:
    void ReleaseInternal() const throw();
public:
    char pad[0x20];
    unsigned long RefCount; // +0x20
    template <class T> friend class SPtr;
};

namespace Instances {
namespace fl_events {
class Event : public RefCountBaseGC<328> {
};
} // namespace fl_events
} // namespace Instances

template <class T>
SPtr<T>::~SPtr() throw() {
    T* p = pObject;
    if (!p)
        return;
    if ((uintptr_t)p & 1)
        return;
    if (p->RefCount & 0x3fffff)
    {
        --p->RefCount;
        p->ReleaseInternal();
    }
}

namespace Instances {
namespace fl_net {

class Socket : public Instances::fl_events::EventDispatcher {
public:
    void ExecuteConnectEvent();
};

} // namespace fl_net
} // namespace Instances

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

void Scaleform::GFx::AS3::Instances::fl_net::Socket::ExecuteConnectEvent()
{
    ASString evtName;
    StrChain1* c1 = pChain1;
    StrChain2* c2 = c1->p2;
    StrChain3* c3 = c2->p3;
    ASStringManager* mgr = c3->pMgr;
    evtName.node_ = mgr->CreateConstStringNode("connect", 7, 0);
    ++evtName.node_->RefCount;

    if (HasEventHandler(evtName, false))
    {
        SPtr<Instances::fl_events::Event> efe = CreateEventObject(evtName, false, false);
        ((SPtr<Instances::fl::Object>*)((char*)efe.pObject + 0x50))->SetPtr(this);
        DispatchSingleEvent(efe.pObject, false);
    }
}
}   // namespace f4m_1421c6d80

// @f4 0x1421c6e50
namespace f4m_1421c6e50 {
struct Node_1421c6e50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;              
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

extern "C" void FUN_14221f7b0(void* owner, Node_1421c6e50** out, void* arg);
extern "C" void FUN_1420d1b30(void* ptr, void* owner);
extern "C" void FUN_142220bc0(void* owner, void* node, uint32_t flags);
void FUN_1420c6790();

void FUN_1421c6e50(void* owner, void* arg)
{
    Node_1421c6e50* node;
    FUN_14221f7b0(owner, &node, arg);
    FUN_1420d1b30((char*)node + 0x50, owner);
    FUN_142220bc0(owner, node, 0);

    if (node != 0 && ((uint8_t)(uintptr_t)node & 1) == 0)
    {
        uint32_t flags = node->flags;
        if ((flags & 0x3fffff) != 0)
        {
            node->flags = flags - 1;
            FUN_1420c6790();
        }
    }
}
}   // namespace f4m_1421c6e50

// @f4 0x1421c6eb0
namespace f4m_1421c6eb0 {
struct Node_1421c6e50;

struct Node_1421c6eb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;              
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

extern "C" void FUN_14221f7b0(void*, Node_1421c6e50**, void*);
extern "C" void FUN_1420d1b30(void* ptr, void* owner);
extern "C" void FUN_142220bc0(void* owner, void* node, uint32_t flags);
void FUN_1420c6790();

void FUN_1421c6eb0(void* owner, void* arg)
{
    Node_1421c6eb0* node;
    FUN_14221f7b0(owner, reinterpret_cast<Node_1421c6e50**>(&node), arg);
    FUN_1420d1b30((char*)node + 0x50, owner);
    FUN_142220bc0(owner, node, 0);

    if (node != 0 && ((uint8_t)(uintptr_t)node & 1) == 0)
    {
        uint32_t flags = node->flags;
        if ((flags & 0x3fffff) != 0)
        {
            node->flags = flags - 1;
            FUN_1420c6790();
        }
    }
}
}   // namespace f4m_1421c6eb0

// @f4 0x1421c6fc0
namespace f4m_1421c6fc0 {
// A string node keeps a reference count at a fixed offset.  src: reasoned name
struct ASStringNode {
    char reserved[0x18];
    long refCount;                 // +0x18
};

// A string is a single pointer to its interned node.  src: reasoned name
struct ASString {
    ASStringNode* node;            // +0x00
};

struct Level1 {
    char reserved[0x80];
    void* field80;                 // +0x80
};

struct Level2 {
    char reserved[0x2d0];
    void* field2d0;                // +0x2d0
};

struct Level3 {
    char reserved[0x2a0];
    ASStringNode* field2a0;        // +0x2a0
};

struct Object {
    char opaque;
};

struct Event {
    char reserved0[0x20];
    long gcFlags;                  // +0x20
    char reserved1[0x3c];
    unsigned long long bytesLoaded; // +0x60
    unsigned long long bytesTotal;  // +0x68
};

struct URLLoader {
    char reserved0[0x28];
    Level1* context;               // +0x28
    char reserved1[0x28];
    unsigned long bytesLoaded;     // +0x58
    unsigned long bytesTotal;      // +0x5c
};

extern "C" void FUN_1420c6790(Event* event);
extern "C" void FUN_1420d1b30(void* slot, Object* value);
extern "C" void FUN_1421aca00(ASStringNode* node);
extern "C" void FUN_14221ff60(URLLoader* self, Event** outEvent, const ASString& name);
extern "C" bool FUN_142220bc0(URLLoader* self, Event* event, bool bubble);
extern "C" bool FUN_142222300(URLLoader* self, const ASString& name, bool checkHandlers);

// Fires a progress event when the loader has a handler for it.  src: PC_PDB_2019 0x1421c6fc0
extern "C" void FUN_1421c6fc0(URLLoader* self, unsigned long bytesLoaded, unsigned long totalBytes)
{
    ASString evtName;
    evtName.node = ((Level3*)((Level2*)((Level1*)self->context)->field80)->field2d0)->field2a0;
    ++evtName.node->refCount;

    if (FUN_142222300(self, evtName, false))
    {
        self->bytesLoaded = bytesLoaded;
        self->bytesTotal = totalBytes;

        Event* efe;
        FUN_14221ff60(self, &efe, evtName);
        FUN_1420d1b30((char*)efe + 0x50, (Object*)self);
        efe->bytesLoaded = bytesLoaded;
        efe->bytesTotal = totalBytes;
        FUN_142220bc0(self, efe, false);

        Event* released = efe;
        if (released)
        {
            if (!((uintptr_t)released & 1))
            {
                if (released->gcFlags & 0x3fffff)
                {
                    --released->gcFlags;
                    FUN_1420c6790(released);
                }
            }
        }
    }

    ASStringNode* node = evtName.node;
    if (--node->refCount == 0)
        FUN_1421aca00(node);
}
}   // namespace f4m_1421c6fc0
