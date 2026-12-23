// src/f4staging/f4blk_1421c0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1421c1120
namespace f4m_1421c1120 {
struct Object_1421c1120 {
    int64_t next;
    uint64_t hash;
    uint64_t unk10;
};

struct Table_1421c1120 {
    uint64_t unk00;
    uint64_t mask;
    Object_1421c1120 entries[1];
};

struct HashMap_1421c1120 {
    Table_1421c1120* table;
};

int64_t FUN_1421c1120(HashMap_1421c1120* self, uint64_t* key, int64_t bucket)
{
    Table_1421c1120* table = self->table;
    int64_t index = bucket;
    Object_1421c1120* entry = &table->entries[index];
    if (entry->next != -2 && (entry->hash & table->mask) == bucket)
    {
        uint64_t mask = table->mask;
        for (;;)
        {
            uint64_t hash = entry->hash;
            if ((hash & mask) == bucket && hash == *key)
                return index;
            index = entry->next;
            if (index == -1)
                break;
            entry = &table->entries[index];
        }
    }
    return -1;
}
}   // namespace f4m_1421c1120

// @f4 0x1421c1190
namespace f4m_1421c1190 {
namespace Scaleform {
namespace GFx {
class ASStringNode { public: const char* pData; uint64_t unk08, unk10; int RefCount; unsigned HashFlags; };
class ASString {
public:
    size_t GetHash() const { return pNode->HashFlags; }
    bool operator==(const ASString& o) const { return pNode == o.pNode; }
    ASStringNode* pNode;
};
struct ASStringHashFunctor { size_t operator()(const ASString& s) const { return s.GetHash(); } };
namespace AS3 {
template <class T> class SPtr { public: T* pObject; };
namespace Instances { namespace fl_net { class SharedObject; } }
}
}
template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF { size_t operator()(const HashNode& n) const { return HashF()(n.First); } };
    struct NodeAltHashF {};
    template <class K> bool operator==(const K& key) const { return First == key; }
};
template <class C, int SID> struct AllocatorLH {};
template <class C, class HashF>
class HashsetNodeEntry {
public:
    bool IsEmpty() const { return NextInChain == -2; }
    size_t GetCachedHash(size_t maskValue) const { return HashF()(Value) & maskValue; }
    intptr_t NextInChain;
    C Value;
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType { size_t EntryCount; size_t SizeMask; };
private:
    template <class K> intptr_t findIndexCore(const K& key, size_t hashValue) const;
    const Entry& E(size_t index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }
    TableType* pTable;
};
}

using namespace Scaleform;
using namespace Scaleform::GFx;
typedef HashNode<ASString, AS3::SPtr<AS3::Instances::fl_net::SharedObject>, ASStringHashFunctor> SONode;
typedef HashsetNodeEntry<SONode, SONode::NodeHashF> SOEntry;
typedef HashSetBase<SONode, SONode::NodeHashF, SONode::NodeAltHashF, AllocatorLH<ASString, 324>, SOEntry> SOHash;

// src: PC_PDB_2019 0x1421c1190
template <>
template <>
intptr_t SOHash::findIndexCore<ASString>(const ASString& key, size_t hashValue) const {
    size_t index = hashValue;
    const SOEntry* e = &E(index);
    if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != index)
        return -1;
    for (;;) {
        if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            return index;
        index = e->NextInChain;
        if (index == (size_t)-1)
            break;
        e = &E(index);
    }
    return -1;
}
}   // namespace f4m_1421c1190

// @f4 0x1421c13b0
namespace f4m_1421c13b0 {
struct Object;

struct Object
{
    unsigned char m0; // +0x0
};

unsigned char FUN_142086f10(void*, void*, void*, void*);

void* FUN_1421c13b0(void* apArg1, void* apArg2, Object* apArg3, void* apArg4)
{
    apArg3->m0 = FUN_142086f10(apArg4, apArg2, apArg3, apArg4);
    return apArg1;
}
}   // namespace f4m_1421c13b0

// @f4 0x1421c14a0
namespace f4m_1421c14a0 {
struct Source_1421c1620;

struct RefCounted_1421c14a0 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    long refCount;                     
};

struct Source_1421c14a0 {
    uint32_t flags;                    
    uint32_t unk04;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    uint64_t unk18;                    
};

struct Result_1421c14a0 {
    RefCounted_1421c14a0* object;      
    uint32_t flags;                    
    uint32_t unk0c;                    
    uint64_t unk10;                    
    uint64_t unk18;                    
    uint64_t unk20;                    
};
void FUN_14207db50(Source_1421c1620*);
void FUN_14207dae0(Source_1421c1620*);

Result_1421c14a0* FUN_1421c14a0(Result_1421c14a0* result, RefCounted_1421c14a0** objectPtr, Source_1421c14a0* source)
{
    RefCounted_1421c14a0* object = *objectPtr;
    result->object = object;
    object->refCount++;

    result->flags = source->flags;
    result->unk10 = source->unk08;
    result->unk18 = source->unk10;
    result->unk20 = source->unk18;

    uint32_t flags = source->flags;
    if ((int)(flags & 0x1f) > 9) {
        if ((uint8_t)(flags >> 9) & 1)
            FUN_14207db50((Source_1421c1620*)source);
        else
            FUN_14207dae0((Source_1421c1620*)source);
    }

    return result;
}
}   // namespace f4m_1421c14a0

// @f4 0x1421c1590
namespace f4m_1421c1590 {
struct Source_1421c1620;

struct RefCounted_1421c1590 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;                     
};

struct Payload_1421c1590 {
    uint32_t flags;                    
    uint32_t unk04;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    uint64_t unk18;                    
};

struct Result_1421c1590 {
    RefCounted_1421c1590* first;       
    RefCounted_1421c1590* second;      
    uint32_t flags;                    
    uint64_t unk18;                    
    uint64_t unk20;                    
    uint64_t unk28;                    
};
void FUN_14207db50(Source_1421c1620*);
void FUN_14207dae0(Source_1421c1620*);

Result_1421c1590* FUN_1421c1590(Result_1421c1590* result, RefCounted_1421c1590** first, RefCounted_1421c1590** second, Payload_1421c1590* payload)
{
    RefCounted_1421c1590* a = *first;
    result->first = a;
    a->refCount++;

    RefCounted_1421c1590* b = *second;
    result->second = b;
    b->refCount++;

    result->flags = payload->flags;
    result->unk18 = payload->unk08;
    result->unk20 = payload->unk10;
    result->unk28 = payload->unk18;

    uint32_t flags = payload->flags;
    if ((int)(flags & 0x1f) > 9) {
        if ((uint8_t)((flags >> 9) & 1))
            FUN_14207db50(reinterpret_cast<Source_1421c1620*>(payload));
        else
            FUN_14207dae0(reinterpret_cast<Source_1421c1620*>(payload));
    }

    return result;
}
}   // namespace f4m_1421c1590

// @f4 0x1421c1620
namespace f4m_1421c1620 {
struct RefCounted_1421c1620 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;              
};

struct Source_1421c1620 {
    uint32_t flags;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
};

struct Result_1421c1620 {
    RefCounted_1421c1620* object;   
    uint32_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint8_t flag;                   
};

void FUN_14207db50(Source_1421c1620* source);
void FUN_14207dae0(Source_1421c1620* source);

Result_1421c1620* FUN_1421c1620(Result_1421c1620* result, RefCounted_1421c1620** objectPtr, Source_1421c1620* source, uint8_t flag)
{
    RefCounted_1421c1620* object = *objectPtr;
    uint8_t savedFlag = flag;
    result->object = object;
    ++object->refCount;
    result->unk08 = source->flags;
    result->unk10 = source->unk08;
    result->unk18 = source->unk10;
    result->unk20 = source->unk18;

    uint32_t flags = source->flags;
    int32_t low = (int32_t)(flags & 0x1f);
    if (low > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
            FUN_14207db50(source);
        else
            FUN_14207dae0(source);
    }
    result->flag = savedFlag;
    return result;
}
}   // namespace f4m_1421c1620

// @f4 0x1421c16a0
namespace f4m_1421c16a0 {
// src: PC_PDB_2019 0x1421c16a0

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    char pad[0x18];
    unsigned int RefCount;
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    __forceinline ASString() { pNode = 0; }
    __forceinline ASString(const ASString& other) {
        pNode = other.pNode;
        ++pNode->RefCount;
    }
};

namespace AS3 {

class Value {
private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;

public:
    unsigned long Flags;
    uint32_t pad04;
    uint64_t Bonus;
    struct VU {
        uint64_t v[2];
    } value;

    __forceinline bool IsWeakRef() const {
        return (Flags >> 9) & 1;
    }

    __forceinline void AddRef() const {
        if ((int)(Flags & 0x1f) > 9) {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    __forceinline Value(const Value& other) {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
    }
};

template <typename T>
struct Clean {
    typedef T type;
};

template <typename T>
struct Clean<const T&> {
    typedef T type;
};

template <typename T>
struct Clean<T&> {
    typedef T type;
};

template <typename A0>
struct DefArgs1 {
    __forceinline DefArgs1(A0 a0) : _0(a0) {}
    typename Clean<A0>::type _0;
};

template <typename A0, typename A1>
struct DefArgs2 : public DefArgs1<A0> {
    __forceinline DefArgs2(A0 a0, A1 a1) : DefArgs1<A0>(a0), _1(a1) {}
    typename Clean<A1>::type _1;
};

template <typename A0, typename A1, typename A2>
struct DefArgs3 : public DefArgs2<A0, A1> {
    DefArgs3(A0 a0, A1 a1, A2 a2);
    typename Clean<A2>::type _2;
};

template <typename A0, typename A1, typename A2>
DefArgs3<A0, A1, A2>::DefArgs3(A0 a0, A1 a1, A2 a2)
    : DefArgs2<A0, A1>(a0, a1), _2(a2)
{
}

template DefArgs3<Scaleform::GFx::ASString const&, bool, Scaleform::GFx::AS3::Value const&>::DefArgs3(
    Scaleform::GFx::ASString const& a0, bool a1, Scaleform::GFx::AS3::Value const& a2);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421c16a0

// @f4 0x1421c1720
namespace f4m_1421c1720 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object3* m0;
};

struct Object2
{
    void* m0;
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    void* m18;
    void* m20;
    void* m28;
    uint8_t m30;
    void* FUN_1421c1720(Object* __restrict apArg2, Object4* apArg3, Object6* apArg4, unsigned char apArg5);
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    Object5* m0;
};

struct Object5
{
    uint8_t pad0[0x18];
    int32_t m18;
};

struct Object6
{
    unsigned int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

void FUN_14207dae0(Object6*, Object*, Object4*, Object6*);
void FUN_14207db50(Object6*, Object*, Object4*, Object6*);

void* Object2::FUN_1421c1720(Object* __restrict apArg2, Object4* __restrict apArg3, Object6* apArg4, unsigned char apArg5)
{
    this->m0 = apArg2->m0;
    ++(&apArg2->m0->m18)[0];
    this->m8 = apArg3->m0;
    ++apArg3->m0->m18;
    this->m10 = (&apArg4->m0)[0];
    this->m18 = apArg4->m8;
    this->m20 = apArg4->m10;
    this->m28 = (&apArg4->m18)[0];
    if (((int)((&apArg4->m0)[0] & 0x1f)) > 9)
    {
        if (0 != (((uint8_t)(apArg4->m0 >> 9) & 1)))
        {
            FUN_14207db50(apArg4, apArg2, apArg3, apArg4);
        }
        else
        {
            FUN_14207dae0(apArg4, apArg2, apArg3, apArg4);
        }
    }
    this->m30 = apArg5;
    return this;
}
}   // namespace f4m_1421c1720

// @f4 0x1421c17a0
namespace f4m_1421c17a0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;

    void AddRef() { ++RefCount; }
};

class ASString {
public:
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }

    ASStringNode* pNode;
};

namespace AS3 {

class Value {
public:
    enum KindType {
        kUndefined,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kThunkFunction,
        kString
    };
    enum {
        kKindMask = 0x1F,
        kWeakRefBit = 9
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value), value2(other.value2) {
        if (other.IsRefCounted()) {
            other.AddRef();
        }
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return ((Flags >> kWeakRefBit) & 1) != 0; }

    void AddRef() const {
        if (IsWeakRef()) {
            AddRefWeakRef();
        } else {
            AddRefInternal();
        }
    }

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;

public:
    unsigned long Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
struct ArgStorage {
    typedef T Type;
};
template <class T>
struct ArgStorage<const T&> {
    typedef T Type;
};

template <class T0, class T1, class T2, class T3>
class DefArgs4 {
public:
    DefArgs4(T0 a0, T1 a1, T2 a2, T3 a3) : A0(a0), A1(a1), A2(a2), A3(a3) {}

    typename ArgStorage<T0>::Type A0;
    typename ArgStorage<T1>::Type A1;
    typename ArgStorage<T2>::Type A2;
    __declspec(align(8)) typename ArgStorage<T3>::Type A3;
};

// src: PC_PDB_2019 0x1421c17a0
template DefArgs4<const ASString&, const Value&, bool, long>::DefArgs4(const ASString& a0, const Value& a1, bool a2, long a3);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421c17a0

// @f4 0x1421c1820
namespace f4m_1421c1820 {
struct Source_1421c1620;

struct RefCounted_1421c1820 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;              
};

struct Source_1421c1820 {
    uint32_t flags;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
};

struct Result_1421c1820 {
    RefCounted_1421c1820* ref;  
    uint32_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    uint8_t unk28;              
    uint8_t unk29[7];
    uint32_t unk30;             
    uint8_t unk34[4];
    uint8_t unk38;              
};
void FUN_14207db50(Source_1421c1620*);
void FUN_14207dae0(Source_1421c1620*);

Result_1421c1820* FUN_1421c1820(Result_1421c1820* result, RefCounted_1421c1820** refPtr, Source_1421c1820* source, uint8_t flag, uint32_t arg4, uint8_t arg5)
{
    RefCounted_1421c1820* ref = *refPtr;
    result->ref = ref;
    ++ref->refCount;

    result->unk08 = source->flags;
    result->unk10 = source->unk08;
    result->unk18 = source->unk10;
    result->unk20 = source->unk18;

    uint32_t flags = source->flags;
    if ((int)(flags & 0x1f) > 9)
    {
        if ((uint8_t)((flags >> 9) & 1))
            FUN_14207db50(reinterpret_cast<Source_1421c1620*>(source));
        else
            FUN_14207dae0(reinterpret_cast<Source_1421c1620*>(source));
    }

    result->unk28 = flag;
    result->unk30 = arg4;
    result->unk38 = arg5;
    return result;
}
}   // namespace f4m_1421c1820

// @f4 0x1421c1c60
namespace f4m_1421c1c60 {
// src: PC_PDB_2019 0x1421c1c60 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void FUN_1420c6890(void *object) throw();
extern char DAT_142ebd460[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
struct UnboxArg {
    VM *vm;
    void *second;
    void *object;
};
} } }
using namespace Scaleform::GFx::AS3;
UnboxArg *FUN_1421c1c60(UnboxArg *self, VM *vm, void *second, unsigned int hasValue, const Value *value, void *const *initial)
{
    self->vm = vm;
    self->second = second;
    self->object = *initial;
    if (hasValue) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(DAT_142ebd460), tmp, *value);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace f4m_1421c1c60

// @f4 0x1421c1cf0
namespace f4m_1421c1cf0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
struct TypeInfo;
extern const TypeInfo DAT_142ec4830;

class Value;
void FUN_1420c6890(Value* v) throw();

class Value
{
public:
    enum { kKindMask = 0x1f, kWeakBit = 0x200 };

    Value() : Flags(0) { Bonus.pWeak = 0; }
    ~Value() throw()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }

private:
    void ReleaseWeakRef() throw();

public:

    unsigned long Flags;
    union { void* pWeak; unsigned long long raw; } Bonus;
    void* pObject;
    void* extra;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_net { class NetConnection; } }

template <class T>
struct DefArgs1
{
    T v0;
};

template <class R, class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<A0>& da);

    VM* vm;
    Value* result;
    A0 r0;
};

// src: PC_PDB_2019 0x1421c1cf0
template <>
UnboxArgV1<const Value, Instances::fl_net::NetConnection*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_net::NetConnection*>& da)
    : vm(&vm), result(&result), r0(da.v0)
{
    if (argc)
    {
        Value v;
        Impl::CoerceInternal(vm, DAT_142ec4830, v, argv[0]);
        r0 = static_cast<Instances::fl_net::NetConnection*>(v.pObject);
    }
}

}}}
}   // namespace f4m_1421c1cf0

// @f4 0x1421c1d80
namespace f4m_1421c1d80 {
extern uint64_t FUN_142086f10(uint64_t);

uint64_t * FUN_1421c1d80(uint64_t *argument1,uint64_t argument2,uint64_t argument3,int argument4, uint64_t argument5,uint8_t *argument6)
{
  uint8_t value1;

  *argument1 = argument2;
  argument1[1] = argument3;
  *(uint8_t *)(argument1 + 2) = *argument6;
  if (argument4 != 0) {
    value1 = (uint8_t)FUN_142086f10((uint64_t)(argument5));
    *(uint8_t *)(argument1 + 2) = value1;
  }
  return argument1;
}
}   // namespace f4m_1421c1d80

// @f4 0x1421c1e70
namespace f4m_1421c1e70 {
struct Scaleform_GFx_AS3_Value;
struct Scaleform_GFx_AS3_VM;
struct Scaleform_GFx_AS3_StringManager;
struct Scaleform_GFx_ASStringNode;
struct Scaleform_GFx_AS3_CheckResult;
struct Scaleform_GFx_AS3_DefArgs1_ulong;

struct Scaleform_GFx_AS3_DefArgs1_ulong
{
    unsigned int _0;
};

struct Scaleform_GFx_ASStringNode
{
    const char *pData;
    void *pManager;
    void *pLower;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

struct Scaleform_GFx_AS3_StringManager
{
    char pad[0x208];
    Scaleform_GFx_ASStringNode EmptyStringNode;
};

struct Scaleform_GFx_AS3_VM
{
    char pad[0x10];
    Scaleform_GFx_AS3_StringManager *StringManagerRef;
};

struct Scaleform_GFx_AS3_CheckResult
{
    bool Result;
};

struct Scaleform_GFx_AS3_UnboxArgV1_ASString_ulong
{
    Scaleform_GFx_AS3_VM *Vm;
    Scaleform_GFx_AS3_Value *Result;
    Scaleform_GFx_ASStringNode *pNode;
    unsigned int a0;
};

void FUN_142088350(struct Scaleform_GFx_AS3_Value *value, struct Scaleform_GFx_AS3_CheckResult *result, unsigned int *out);

struct Scaleform_GFx_AS3_UnboxArgV1_ASString_ulong *FUN_1421c1e70(
    struct Scaleform_GFx_AS3_UnboxArgV1_ASString_ulong *pThis,
    struct Scaleform_GFx_AS3_VM *vm,
    struct Scaleform_GFx_AS3_Value *result,
    unsigned int argc,
    const struct Scaleform_GFx_AS3_Value *argv,
    const struct Scaleform_GFx_AS3_DefArgs1_ulong *da)
{
    const struct Scaleform_GFx_AS3_DefArgs1_ulong *v6 = da;
    struct Scaleform_GFx_ASStringNode *p_EmptyStringNode;
    unsigned int argca;

    pThis->Vm = vm;
    pThis->Result = result;
    void *pStringManager = *(void **)((char *)vm->StringManagerRef + 0x208);
    p_EmptyStringNode = (struct Scaleform_GFx_ASStringNode *)((char *)pStringManager + 0x40);
    pThis->pNode = p_EmptyStringNode;
    ++p_EmptyStringNode->RefCount;
    pThis->a0 = v6->_0;
    if (argc != 0)
    {
        FUN_142088350((struct Scaleform_GFx_AS3_Value *)argv, (struct Scaleform_GFx_AS3_CheckResult *)&argca, &pThis->a0);
    }
    return pThis;
}
}   // namespace f4m_1421c1e70

// @f4 0x1421c1ed0
namespace f4m_1421c1ed0 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" void* FUN_142087060(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" void* FUN_142087920(const void* apValue, void* apCheckResult, Scaleform::GFx::ASString* apString);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        long lValue;
        char m_bytes[16];
    };

    unsigned long Flags;                    // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    FUN_142087060(&arValue, &check, &arOut);
}

__forceinline void UnboxValue(const Value& arValue, ASString& arOut)
{
    const unsigned int type = arValue.Flags & 0x1f;
    if (((type >= 0xc && type <= 0xf) || type == 0xa) && arValue.value.pObject == 0)
    {
        ASStringNode* pEmpty = &arOut.pNode->pManager->EmptyStringNode;
        ++pEmpty->RefCount;
        ASStringNode* pOld = arOut.pNode;
        if (--pOld->RefCount == 0)
            pOld->ReleaseNode();
        arOut.pNode = pEmpty;
    }
    else
    {
        CheckResult check;
        FUN_142087920(&arValue, &check, &arOut);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    typedef typename StoredArg<T1>::Type A0;

    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    A0 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da),
          a1(argc > 1 ? argv[1] : da._1)
    {
    }

    T2 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, const ASString&, const Value&>;
}
}
}

// src: PC_PDB_2019 0x1421c1ed0
}   // namespace f4m_1421c1ed0

// @f4 0x1421c1f90
namespace f4m_1421c1f90 {
namespace Scaleform
{
    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;
        };

        // stand-in: only the null string node (0x68) is reached here
        class ASStringManager
        {
        public:
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };

        class ASString
        {
        public:
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ASStringManager* GetManager() const { return pNode->pManager; }
            void AssignNode(ASStringNode* p)
            {
                p->AddRef();
                pNode->Release();
                pNode = p;
            }
            void SetNull() { AssignNode(&GetManager()->NullStringNode); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                bool IsNull() const { return (IsObjectKind() || IsString()) && value.VS.p1 == 0; }
                CheckResult Convert2String(ASString& result) const;

                unsigned long Flags;
                void* Bonus;
                union
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };

            // stand-in: only the exception flag (0xa8) is reached here
            class VM
            {
            public:
                bool IsException() const { return HandleException; }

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
                void* unk98;
                void* unkA0;
                bool HandleException;
            };

            template <typename T0, typename T1>
            struct DefArgs2
            {
                ASString _0;
                ASString _1;
            };

            __forceinline void ReadArg(VM& vm, const Value& v, ASString& to)
            {
                if (v.IsNull())
                    to.SetNull();
                else
                    v.Convert2String(to);
            }

            template <typename R>
            struct UnboxArgV0
            {
                UnboxArgV0(VM& vm, R& result) : vm(vm), Result(result) {}

                VM& vm;
                R& Result;
            };

            template <typename R, typename T0>
            struct UnboxArgV1 : public UnboxArgV0<R>
            {
                template <typename DA>
                __forceinline UnboxArgV1(VM& vm, R& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV0<R>(vm, result)
                    , _0(da._0)
                {
                    if (argc > 0)
                        ReadArg(vm, argv[0], _0);
                }

                ASString _0;
            };

            template <typename R, typename T0, typename T1>
            struct UnboxArgV2 : public UnboxArgV1<R, T0>
            {
                UnboxArgV2(VM& vm, R& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da);

                ASString _1;
            };

            // src: PC_PDB_2019 0x1421c1f90
            template <typename R, typename T0, typename T1>
            UnboxArgV2<R, T0, T1>::UnboxArgV2(VM& vm, R& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da)
                : UnboxArgV1<R, T0>(vm, result, argc, argv, da)
                , _1(da._1)
            {
                if (!vm.IsException() && argc > 1)
                    ReadArg(vm, argv[1], _1);
            }

            template struct UnboxArgV2<const Value, const ASString&, const ASString&>;
        }
    }
}
}   // namespace f4m_1421c1f90
