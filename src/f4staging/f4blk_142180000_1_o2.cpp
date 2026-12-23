// src/f4staging/f4blk_142180000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142181000
namespace f4m_142181000 {
// src: PC_PDB_2019 0x142181000

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

namespace Instances
{

// The thunk function object; only its reference count field is touched here.
class ThunkFunction
{
public:
    unsigned char m_unk000[0x20];  // 0x00
    unsigned int m_refCount;       // 0x20
};

}  // namespace Instances

class Value
{
public:
    void AssignUnsafe(Instances::ThunkFunction* v);

    unsigned long Flags;          // 0x00
    unsigned char m_unk008[0x08];  // 0x08

    union VU
    {
        Instances::ThunkFunction* m_pThunkFunction;
        unsigned __int64 m_words[2];
    };

    VU value;  // 0x10
};

void Value::AssignUnsafe(Instances::ThunkFunction* v)
{
    Flags = (Flags & ~0x10ul) | 0xful;

    VU payload;
    payload.m_pThunkFunction = v;
    value = payload;

    if (v)
        v->m_refCount = (v->m_refCount + 1) & 0x8fbfffff;
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142181000

// @f4 0x142181040
namespace f4m_142181040 {
namespace Scaleform {
namespace GFx { namespace AS3 { class Value { public: uint32_t Flags; void* Bonus; void* v[2]; }; } }
template <class T> class FixedSizeHash {};
template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {};
    struct NodeAltHashF {};
};
template <class C, int SID> struct AllocatorDH {};
template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    intptr_t NextInChain;
    size_t HashValue;
    C Value;
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType { size_t EntryCount; size_t SizeMask; };
    template <class K> const C* GetAlt(const K& key) const {
        intptr_t index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
private:
    template <class K> intptr_t findIndexAlt(const K& key) const;
    const Entry& E(size_t index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }
    TableType* pTable;
};
}

using namespace Scaleform;
typedef HashNode<unsigned __int64, GFx::AS3::Value, FixedSizeHash<unsigned __int64> > VNode;
typedef HashSetBase<VNode, VNode::NodeHashF, VNode::NodeAltHashF, AllocatorDH<VNode, 2>, HashsetCachedNodeEntry<VNode, VNode::NodeHashF> > VHash;

class VHashWrap {
public:
    const GFx::AS3::Value* Get(const unsigned __int64& key) const {
        const VNode* p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }
    VHash mHash;
};
namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {
class SparseArray {
public:
    const Value& At(size_t ind) const;
    size_t Length;          // 00
    size_t ValueLowInd;     // 08
    size_t ValueHighInd;    // 10
    Value DefaultValue;     // 18
    Value* ValueAData;      // 38
    size_t ValueASize;      // 40
    size_t ValueACap;       // 48
    uint64_t unk50;
    VHashWrap ValueH;       // 58
};
}}}}

// src: PC_PDB_2019 0x142181040
const GFx::AS3::Value& GFx::AS3::Impl::SparseArray::At(size_t ind) const {
    if (ind < ValueASize)
        return ValueAData[ind];
    if (ind < ValueLowInd || ind > ValueHighInd)
        return DefaultValue;
    const Value* v = ValueH.Get(ind);
    if (v)
        return *v;
    return DefaultValue;
}
}   // namespace f4m_142181040

// @f4 0x142181190
namespace f4m_142181190 {
// src: PC_PDB_2019 0x142181190
// Scaleform::GFx::AS3::Classes::fl::Array::Call
// Forwards the call to the class-object base implementation.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value
{
};

// The shared base of the AS3 class objects; the forwarded call sits after the
// inherited virtuals.
class Class
{
public:
	virtual void s0();
	virtual void s1();
	virtual void s2();
	virtual void s3();
	virtual void s4();
	virtual void s5();
	virtual void s6();
	virtual void s7();
	virtual void s8();
	virtual void s9();
	virtual void s10();
	virtual void s11();
	virtual void CallInternal(Value& result, unsigned int argc, Value const* const argv, bool abFlag = false);   // 0x60
};

namespace Classes
{
namespace fl
{

class Array : public Class
{
private:
	virtual void Call(Value const& value, Value& result, unsigned int argc, Value const* const argv);
};

}   // namespace fl
}   // namespace Classes

void Classes::fl::Array::Call(Value const& value, Value& result, unsigned int argc, Value const* const argv)
{
	CallInternal(result, argc, argv);
}

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace f4m_142181190

// @f4 0x142181250
namespace f4m_142181250 {
struct Inner_142181250 {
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
    void** unk70;
};

struct Outer_142181250 {
    uint64_t unk00;
    Inner_142181250* inner;
    void* slot;
};

void FUN_1421a02a0(void** slot, void* item);

bool FUN_142181250(Outer_142181250* outer, uint64_t index)
{
    if (outer->slot == 0)
    {
        Inner_142181250* inner = outer->inner;
        void** slot = &outer->slot;
        void* item = inner->unk70[index];
        FUN_1421a02a0(slot, item);
    }
    return true;
}
}   // namespace f4m_142181250

// @f4 0x142181280
namespace f4m_142181280 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

class Class
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void CallVirtual(Value& result, unsigned int argc, const Value* const argv, bool flag);
};

namespace Classes
{
namespace fl
{
class Boolean : public Class
{
public:
    virtual void Call(const Value& thisVal, Value& result, unsigned int argc, const Value* const argv);
};

// src: PC_PDB_2019 0x142181280
void Boolean::Call(const Value& thisVal, Value& result, unsigned int argc, const Value* const argv)
{
    CallVirtual(result, argc, argv, false);
}
}
}
}
}
}
}   // namespace f4m_142181280

// @f4 0x1421812a0
namespace f4m_1421812a0 {
namespace Scaleform {
template<class T, int Stat> struct AllocatorLH;
struct ArrayDefaultPolicy {
    size_t Capacity;
};

template<class T, class Allocator, class Policy> class ArrayDataBase {
public:
    T* Data;
    size_t Size;
    Policy CapacityPolicy;
    void ResizeNoConstruct(const void* heapAddress, size_t newSize);
};

template<class T, class Allocator, class Policy>
struct ArrayData : ArrayDataBase<T, Allocator, Policy> {
    typedef T ValueType;
    void PushBack(const T& value) {
        this->ResizeNoConstruct(this, this->Size + 1);
        new (this->Data + (this->Size - 1)) T(value);
    }
};
template<class DataType> class ArrayBase {
    DataType Data;
public:
    typedef typename DataType::ValueType ValueType;
    const ValueType& operator[](size_t index) const { return Data.Data[index]; }
    void PushBack(const ValueType& value) { Data.PushBack(value); }
};
template<class T, int Stat = 2, class Policy = ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Stat>, Policy> > {};

namespace GFx {
struct ASStringNode;
class ASString { ASStringNode* pNode; };
namespace AS3 {
template<int Stat> class RefCountCollector;
template<int Stat> class RefCountBaseGC {
    uintptr_t collectorAndGeneration;
    RefCountBaseGC* next;
    RefCountBaseGC* previous;
    mutable unsigned countFlags;
public:
    typedef void (*VisitChild)(RefCountCollector<Stat>*, const RefCountBaseGC**);
    virtual void ForEachChild_GC(RefCountCollector<Stat>*, VisitChild) const;
    virtual ~RefCountBaseGC();
    void AddRef_Unsafe() const { countFlags = (countFlags + 1) & 0x8fbfffffu; }
};
class GASRefCountBase : public RefCountBaseGC<328> {};

template<class T> class SPtr {
    T* pObject;
public:
    SPtr(const SPtr& other) : pObject(other.pObject) {
        if (pObject)
            pObject->AddRef_Unsafe();
    }
    ~SPtr();
};
class Traits;
class Value;
class Object : public GASRefCountBase {
    struct DynAttrsKey;
    struct UserDataHolder;
    struct DynamicPropertyTable;
    SPtr<Traits> pTraits;
    DynamicPropertyTable* dynamicProperties;
    UserDataHolder* pUserData;
};
class Instance : public Object {};
namespace Instances { namespace fl {
class Object : public Instance {};
class Namespace;
class XMLAttr;
class XML : public Object {
    ASString name;
    SPtr<XML> parent;
};
class ChildGet;
class XMLElement : public XML {
    friend class ChildGet;
    SPtr<Namespace> elementNamespace;
    ArrayLH<SPtr<Namespace> > namespaces;
    ArrayLH<SPtr<XMLAttr> > attributes;
    ArrayLH<SPtr<XML> > children;
public:
    class CallBack {
    public:
        virtual ~CallBack();
        virtual bool Call(size_t index) = 0;
    };
};
class XMLList : public Object {
    friend class ChildGet;
    SPtr<Object> targetObject;
    ASStringNode* targetProperty;
    SPtr<Namespace> targetNamespace;
    ArrayLH<SPtr<XML> > list;
};
class ChildGet : public XMLElement::CallBack {
    XMLElement& element;
    XMLList& result;
public:
    virtual bool Call(size_t index);
};

// src: PC_PDB_2019 0x1421812a0
bool ChildGet::Call(size_t index)
{
    result.list.PushBack(element.children[index]);
    return true;
}
}}}}}
}   // namespace f4m_1421812a0

// @f4 0x142181310
namespace f4m_142181310 {
struct Inner_142181310 {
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
    void** table;   
};

struct Outer_142181310 {
    uint64_t unk00;
    Inner_142181310* inner;   
    void* slot;               
};
void FUN_1421a02a0(void**,void*);

bool FUN_142181310(Outer_142181310* obj, uint64_t index)
{
    if (obj->slot == 0)
    {
        Inner_142181310* inner = obj->inner;
        void* item = inner->table[index];
        FUN_1421a02a0((void**)&obj->slot, item);
    }
    return true;
}
}   // namespace f4m_142181310

// @f4 0x142181440
namespace f4m_142181440 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_142181440()
{
    return false;
}
}   // namespace f4m_142181440

// @f4 0x142181450
namespace f4m_142181450 {
class Value;

class CallTarget
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Forward(Value& result, unsigned int argc, const Value* const argv, bool flag);
};

void FUN_142181450(void* pThis, const Value& thisVal, Value& result, unsigned int argc, const Value* const argv)
{
    ((CallTarget*)pThis)->Forward(result, argc, argv, false);
}
}   // namespace f4m_142181450

// @f4 0x142181470
namespace f4m_142181470 {
class Value;

class CallTarget
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Forward(Value& result, unsigned int argc, const Value* const argv, bool flag);
};

void FUN_142181470(void* pThis, const Value& thisVal, Value& result, unsigned int argc, const Value* const argv)
{
    ((CallTarget*)pThis)->Forward(result, argc, argv, false);
}
}   // namespace f4m_142181470

// @f4 0x142181570
namespace f4m_142181570 {
struct RefObj_142181570 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint32_t refCount; 
    uint32_t unk1c; 
};

struct Local_142181570 {
    uint64_t unk00; 
    RefObj_142181570* object; 
};

struct Mid_142181570 {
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
    void* unk80; 
};

struct Outer_142181570 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    Mid_142181570* unk28; 
};

void* FUN_14205fb80(Local_142181570* out, int id, void* obj);
void FUN_1420d8800(void* obj, void* result);
void FUN_1421aca00(RefObj_142181570* obj);

void FUN_142181570(Outer_142181570* self)
{
    Mid_142181570* mid = self->unk28;
    void* obj = mid->unk80;

    Local_142181570 local;
    void* result = FUN_14205fb80(&local, 0x3ee, obj);
    FUN_1420d8800(obj, result);

    RefObj_142181570* refObj = local.object;
    if (--refObj->refCount == 0)
        FUN_1421aca00(refObj);
}
}   // namespace f4m_142181570

// @f4 0x142181660
namespace f4m_142181660 {
struct Local_142181570;
struct RefObj_142181570;

struct Inner_142181660 {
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
    void* payload;                  
};

struct Outer_142181660 {
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    Inner_142181660* inner;         
};

struct Target_142181660 {
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint32_t refCount;              
    uint32_t unk1c;                 
};

struct Snapshot_142181660 {
    uint64_t unk00;                 
    Target_142181660* target;       
};
void* FUN_14205fb80(Local_142181570*,int,void*);
void FUN_1420d8800(void* payload, void* value);
void FUN_1421aca00(RefObj_142181570*);

void FUN_142181660(Outer_142181660* self)
{
    void* payload = self->inner->payload;
    Snapshot_142181660 snapshot;
    void* value = FUN_14205fb80((Local_142181570*)&snapshot, 0x433, payload);
    FUN_1420d8800(payload, value);
    Target_142181660* target = snapshot.target;
    if (--target->refCount == 0)
        FUN_1421aca00((RefObj_142181570*)target);
}
}   // namespace f4m_142181660

// @f4 0x1421816b0
namespace f4m_1421816b0 {
class Value;

class CallTarget
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Forward(Value& result, unsigned int argc, const Value* const argv, bool flag);
};

void FUN_1421816b0(void* pThis, const Value& thisVal, Value& result, unsigned int argc, const Value* const argv)
{
    ((CallTarget*)pThis)->Forward(result, argc, argv, false);
}
}   // namespace f4m_1421816b0

// @f4 0x1421816d0
namespace f4m_1421816d0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

class Class {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void Call(const Value& __formal, Value& result, unsigned argc, const Value* const argv);
    virtual void CallImpl(Value& result, unsigned argc, const Value* const argv, bool isConstruct);
};

namespace Classes {
namespace fl {

class Number : public Class {
public:
    virtual void Call(const Value& __formal, Value& result, unsigned argc, const Value* const argv);
};

} // namespace fl
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421816d0
void Scaleform::GFx::AS3::Classes::fl::Number::Call(const Scaleform::GFx::AS3::Value& __formal,
                                                   Scaleform::GFx::AS3::Value& result, unsigned argc,
                                                   const Scaleform::GFx::AS3::Value* const argv)
{
    CallImpl(result, argc, argv, false);
}
}   // namespace f4m_1421816d0

// @f4 0x1421816f0
namespace f4m_1421816f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags; // +0x00
    void* Bonus;         // +0x08
    void* value[2];      // +0x10
};

class Multiname;
class CheckResult {
public:
    CheckResult(bool r) : result(r) {}
    bool result;
};

class Object {
public:
    virtual void ForEachChild_GC(void* prcc, void* op) const;
    virtual ~Object();
    virtual void Finalize_GC();
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    virtual void GetDynamicProperty(unsigned __int64 ind, Value& value);
    virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
    virtual void GetDescendants(void* list, const Multiname& prop_name);
    virtual CheckResult DeleteProperty(const Multiname& prop_name);
    virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
    virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
    virtual void AS3Constructor(unsigned argc, const Value* argv);
    virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall = false);
};

class Class : public Object {
};

namespace Classes {
namespace fl {

class QName : public Class {
private:
    virtual void Call(const Value&, Value& result, unsigned argc, const Value* const argv);
};

// Calling QName as a function constructs a new QName from the arguments.
void QName::Call(const Value&, Value& result, unsigned argc, const Value* const argv)
// src: PC_PDB_2019 0x1421816f0
{
    Construct(result, argc, argv);
}

} // namespace fl
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421816f0

// @f4 0x142181710
namespace f4m_142181710 {
class Value;

class CallTarget
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Forward(Value& result, unsigned int argc, const Value* const argv, bool flag);
};

void FUN_142181710(void* pThis, const Value& thisVal, Value& result, unsigned int argc, const Value* const argv)
{
    ((CallTarget*)pThis)->Forward(result, argc, argv, false);
}
}   // namespace f4m_142181710

// @f4 0x142181730
namespace f4m_142181730 {
struct RefObj_142181570;

struct Interface_142181730 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* context, int value, void* ptr, bool flag) = 0;
};

struct Context_142181730 {
    uint64_t unk00;    
    uint64_t unk08;    
    void* unk10;       
};

struct Counted_142181730 {
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    uint32_t refCount; 
};

void* FUN_1421a2310(void* source, Counted_142181730** out);
void FUN_1420810c0(Context_142181730* owner, void* result);
void FUN_1421aca00(RefObj_142181570*);

static inline void releaseIfZero_142181730(Counted_142181730* object)
{
    if (--object->refCount == 0)
        FUN_1421aca00((RefObj_142181570*)object);
}

void FUN_142181730(Interface_142181730* self, void* unused, Context_142181730* context, int value, void* ptr)
{
    self->unk60(context, value, ptr, false);

    Counted_142181730* counted;
    void* result = FUN_1421a2310(context->unk10, &counted);
    FUN_1420810c0(context, result);

    releaseIfZero_142181730(counted);
}
}   // namespace f4m_142181730

// @f4 0x142181780
namespace f4m_142181780 {
// src: PC_PDB_2019 0x142181780
// Scaleform::GFx::AS3::Classes::fl::String::Call
// Forwards the call to the class-object base implementation.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value
{
};

// The shared base of the AS3 class objects; the forwarded call sits after the
// inherited virtuals.
class Class
{
public:
	virtual void s0();
	virtual void s1();
	virtual void s2();
	virtual void s3();
	virtual void s4();
	virtual void s5();
	virtual void s6();
	virtual void s7();
	virtual void s8();
	virtual void s9();
	virtual void s10();
	virtual void s11();
	virtual void CallInternal(Value& result, unsigned int argc, Value const* const argv, bool abFlag = false);   // 0x60
};

namespace Classes
{
namespace fl
{

class String : public Class
{
private:
	virtual void Call(Value const& value, Value& result, unsigned int argc, Value const* const argv);
};

}   // namespace fl
}   // namespace Classes

void Classes::fl::String::Call(Value const& value, Value& result, unsigned int argc, Value const* const argv)
{
	CallInternal(result, argc, argv);
}

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace f4m_142181780

// @f4 0x1421817a0
namespace f4m_1421817a0 {
struct Variant_142180330;

struct Intermediate_1421817a0
{
    uint8_t unk00[0x80];              
    void* source;                     
};

struct Result_1421817a0
{
    uint8_t unk00[0x70];              
    uint8_t flags;                    
    uint8_t unk71[7];                 
    uint32_t type;                    
};

struct Object_1421817a0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* arg, uint32_t count, void* context, bool extra);

    uint8_t unk08data[0x20];          
    Intermediate_1421817a0* link;     
};

Result_1421817a0* FUN_1420ae7f0(void* source, void* context);
void FUN_142080fd0(Variant_142180330*,Variant_142180330*);

// src: PC_PDB_2019 0x1421817a0
void FUN_1421817a0(Object_1421817a0* object, void* unused, void* arg, uint32_t count, void* context)
{
    Intermediate_1421817a0* intermediate = object->link;
    void* source = intermediate->source;

    if (count != 0)
    {
        Result_1421817a0* result = FUN_1420ae7f0(source, context);
        uint8_t bits = (uint8_t)(result->flags >> 5);
        bits = (uint8_t)~bits;
        if ((bits & 1) != 0 && result->type == 13)
            return FUN_142080fd0((Variant_142180330*)arg, (Variant_142180330*)context);
    }

    object->unk60(arg, count, context, false);
}
}   // namespace f4m_1421817a0

// @f4 0x142181830
namespace f4m_142181830 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

class Class {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void Call(const Value& __formal, Value& result, unsigned argc, const Value* const argv);
    virtual void CallImpl(Value& result, unsigned argc, const Value* const argv, bool isConstruct);
};

namespace Classes {
namespace fl {

class int_ : public Class {
public:
    virtual void Call(const Value& __formal, Value& result, unsigned argc, const Value* const argv);
};

} // namespace fl
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142181830
void Scaleform::GFx::AS3::Classes::fl::int_::Call(const Scaleform::GFx::AS3::Value& __formal,
                                                  Scaleform::GFx::AS3::Value& result, unsigned argc,
                                                  const Scaleform::GFx::AS3::Value* const argv)
{
    CallImpl(result, argc, argv, false);
}
}   // namespace f4m_142181830

// @f4 0x142181850
namespace f4m_142181850 {
class Value;

class CallTarget
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Forward(Value& result, unsigned int argc, const Value* const argv, bool flag);
};

void FUN_142181850(void* pThis, const Value& thisVal, Value& result, unsigned int argc, const Value* const argv)
{
    ((CallTarget*)pThis)->Forward(result, argc, argv, false);
}
}   // namespace f4m_142181850

// @f4 0x142181870
namespace f4m_142181870 {
// src: PC_PDB_2019 0x142181870
// Scaleform::GFx::AS3::Classes::fl::uint::Call
// Forwards the call to the class-object base implementation.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value
{
};

// The shared base of the AS3 class objects; the forwarded call sits after the
// inherited virtuals.
class Class
{
public:
	virtual void s0();
	virtual void s1();
	virtual void s2();
	virtual void s3();
	virtual void s4();
	virtual void s5();
	virtual void s6();
	virtual void s7();
	virtual void s8();
	virtual void s9();
	virtual void s10();
	virtual void s11();
	virtual void CallInternal(Value& result, unsigned int argc, Value const* const argv, bool abFlag = false);   // 0x60
};

namespace Classes
{
namespace fl
{

class uint : public Class
{
public:
	virtual void Call(Value const& value, Value& result, unsigned int argc, Value const* const argv);
};

}   // namespace fl
}   // namespace Classes

void Classes::fl::uint::Call(Value const& value, Value& result, unsigned int argc, Value const* const argv)
{
	CallInternal(result, argc, argv);
}

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace f4m_142181870

// @f4 0x142181bc0
namespace f4m_142181bc0 {
extern void FUN_14219e310(uint64_t, uint64_t);
extern void FUN_1421abbe0(uint64_t, uint64_t, uint64_t);

void FUN_142181bc0(int64_t argument1,uint64_t argument2,int argument3)
{
  FUN_14219e310((uint64_t)(argument1), (uint64_t)(2));
  FUN_1421abbe0((uint64_t)(argument1 + 0x40), (uint64_t)(argument2), (uint64_t)((int64_t)argument3));
  return;
}
}   // namespace f4m_142181bc0

// @f4 0x142181c50
namespace f4m_142181c50 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1421a7760(Container* object, void* context, uint64_t size);

void FUN_142181c50(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1421a7760(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1421a7760(object, context, capacity * 2 + 2);
}
}   // namespace f4m_142181c50

// @f4 0x142181ca0
namespace f4m_142181ca0 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1421a78c0(Container* object, void* context, uint64_t size);

void FUN_142181ca0(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1421a78c0(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1421a78c0(object, context, capacity * 2 + 2);
}
}   // namespace f4m_142181ca0

// @f4 0x142181cf0
namespace f4m_142181cf0 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1421a7a50(Container* object, void* context, uint64_t size);

void FUN_142181cf0(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1421a7a50(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1421a7a50(object, context, capacity * 2 + 2);
}
}   // namespace f4m_142181cf0

// @f4 0x142181d40
namespace f4m_142181d40 {
void FUN_14219bef0(void* self, void* arg, uint64_t flags);

struct Container_142181d40
{
    uint64_t unk00;   
    uint64_t count;   
    uint64_t unk10;   
};

void FUN_142181d40(Container_142181d40* self)
{
    if (self->count > 0 && (self->unk10 & ~(uint64_t)1) > 0)
        FUN_14219bef0(self, self, 0);
    self->count = 0;
}
}   // namespace f4m_142181d40

// @f4 0x142181de0
namespace f4m_142181de0 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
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

void FUN_142181de0(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        DAT_146577eb0->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_142181de0

// @f4 0x142181e40
namespace f4m_142181e40 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* DAT_146577eb0;

template <class T, int Stat>
struct AllocatorGH
{
    static void Free(void* address)
    {
        if (address)
            DAT_146577eb0->Free(address);
    }
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
namespace Instances
{
namespace fl
{
struct ConstStringKey
{
    unsigned char m_pad[8];
};
class ConstStringHashFn;
}
}
}
}

template <class Key>
class FixedSizeHash;

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF;
    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef GFx::AS3::Instances::fl::ConstStringKey ConstStringKey;
typedef const GFx::AS3::ClassInfo* ClassInfoPtr;
typedef HashNode<ConstStringKey, ClassInfoPtr, GFx::AS3::Instances::fl::ConstStringHashFn> ConstStringNode;
typedef HashsetCachedNodeEntry<ConstStringNode, ConstStringNode::NodeHashF> ConstStringEntry;

// src: PC_PDB_2019 0x142181e40
template <>
void HashSetBase<ConstStringNode, ConstStringNode::NodeHashF, ConstStringNode::NodeAltHashF,
                 AllocatorGH<ConstStringKey, 328>, ConstStringEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorGH<ConstStringKey, 328>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_142181e40

// @f4 0x142181ea0
namespace f4m_142181ea0 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* DAT_146577eb0;

namespace GFx
{
namespace AS3
{
extern "C" void FUN_1420c6890(void* value);

class Value
{
public:
    ~Value()
    {
        if ((m_flags & 0x1f) > 9)
        {
            if ((unsigned char)(u_flags >> 9) & 1)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

private:
    void ReleaseWeakRef();

    union { int m_flags; unsigned int u_flags; };
    unsigned char m_pad[0x1c];
};
}
}

template <class T, int Stat>
struct AllocatorDH
{
    static void Free(void* address)
    {
        DAT_146577eb0->Free(address);
    }
};

template <class Key>
class FixedSizeHash;

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF;
    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef GFx::AS3::Value Value;
typedef HashNode<unsigned __int64, Value, FixedSizeHash<unsigned __int64> > ValueNode;
typedef HashsetCachedNodeEntry<ValueNode, ValueNode::NodeHashF> ValueEntry;

// src: PC_PDB_2019 0x142181ea0
template <>
void HashSetBase<ValueNode, ValueNode::NodeHashF, ValueNode::NodeAltHashF,
                 AllocatorDH<ValueNode, 2>, ValueEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorDH<ValueNode, 2>::Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace f4m_142181ea0

// @f4 0x142181f40
namespace f4m_142181f40 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* DAT_146577eb0;

extern "C" void FUN_1420c6890();

namespace GFx
{
namespace AS3
{
class Value
{
public:
    ~Value()
    {
        const unsigned int flags = Flags;
        if (static_cast<int>(flags & 0x1f) > 9)
        {
            const unsigned char weak = static_cast<unsigned char>(flags >> 9);
            if (weak & 1)
                ReleaseWeakRef();
            else
                FUN_1420c6890();
        }
    }

    struct HashFunctor
    {
        size_t operator()(const Value& value) const { return 0; }
    };

private:
    void ReleaseWeakRef();

    unsigned int Flags;
    char storage[28];
};
}
}

template <class T, int Stat>
struct AllocatorGH
{
    static void Free(void* address)
    {
        if (address)
            DAT_146577eb0->Free(address);
    }
};

template <class Key, class Value, class Hash>
struct HashNode;

template <class Node, class Hash>
class HashsetCachedEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef GFx::AS3::Value ValueNode;
typedef HashsetCachedEntry<ValueNode, ValueNode::HashFunctor> ValueEntry;

// src: PC_PDB_2019 0x142181f40
template <>
void HashSetBase<ValueNode, ValueNode::HashFunctor, ValueNode::HashFunctor,
                 AllocatorGH<ValueNode, 2>, ValueEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorGH<ValueNode, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_142181f40

// @f4 0x142181ff0
namespace f4m_142181ff0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct HashFunctor
    {
    };

    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};
}
}

template <class T, class HashFunctor>
class HashsetCachedEntry
{
public:
    void Clear();

    __int64 NextInChain;                    // +0x00
    unsigned __int64 HashValue;             // +0x08
    T Value;                                // +0x10
};
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142181ff0
template <class T, class HashFunctor>
void Scaleform::HashsetCachedEntry<T, HashFunctor>::Clear()
{
    if ((Value.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(Value.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&Value);
        else
            FUN_1420c6890(&Value);
    }
    NextInChain = -2;
}

template class Scaleform::HashsetCachedEntry<Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Value::HashFunctor>;
}   // namespace f4m_142181ff0
