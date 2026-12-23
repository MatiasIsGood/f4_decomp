// src/f4staging/f4blk_142190000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142193100
namespace f4m_142193100 {
namespace Scaleform { namespace GFx { namespace AS3 {

class AbsoluteIndex
{
public:
    AbsoluteIndex(__int64 i) throw() : Index(i) {}
    bool IsInvalid() const throw() { return Index < 0; }
    __int64 Index;
};

class GlobalSlotIndex
{
public:
    GlobalSlotIndex(unsigned long i) throw() : Index(i) {}
    unsigned long Get() const throw() { return Index; }
    unsigned long Index;
};

namespace Impl {
class SparseArray
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const throw();
    unsigned __int64 GetSize() const throw() { return Size; }
    unsigned __int64 Size;
};
}

class Object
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
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    char pad[0x40 - 0x8];
};

namespace Instances { namespace fl {

class Array : public Object
{
public:
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    Impl::SparseArray SA;    // 0x40
};

// src: PC_PDB_2019 0x142193100
GlobalSlotIndex Array::GetNextDynPropIndex(GlobalSlotIndex ind) const
{
    GlobalSlotIndex result(0);
    if (ind.Get() <= SA.GetSize())
    {
        AbsoluteIndex aind = SA.GetNextArrayIndex(AbsoluteIndex((__int64)ind.Get() - 1));
        if (!aind.IsInvalid())
        {
            result = GlobalSlotIndex((unsigned long)aind.Index + 1);
            return result;
        }
    }
    unsigned long dind = ind.Get();
    if (dind >= (unsigned long)SA.GetSize())
        dind -= (unsigned long)SA.GetSize();
    result = Object::GetNextDynPropIndex(GlobalSlotIndex(dind));
    if (result.Get() != 0)
        result = GlobalSlotIndex(result.Get() + (unsigned long)SA.GetSize());
    return result;
}

} }

}}}
}   // namespace f4m_142193100

// @f4 0x142193190
namespace f4m_142193190 {
// FUN_142193190: advance a small counter, wrapping back to zero after 1,
// and return the location that received the new value.
unsigned int* FUN_142193190(int owner, unsigned int* out, unsigned int index)
{
    if (index <= 1)
        ++index;
    else
        index = 0;

    *out = index;
    return out;
}
}   // namespace f4m_142193190

// @f4 0x1421931b0
namespace f4m_1421931b0 {
uint32_t* FUN_1421931b0(void* unused, uint32_t* output, uint32_t flag)
{
    if (flag != 0) {
        *output = 0;
        return output;
    }
    *output = 1;
    return output;
}
}   // namespace f4m_1421931b0

// @f4 0x1421931d0
namespace f4m_1421931d0 {
namespace Scaleform { namespace GFx { namespace AS3 {
class GlobalSlotIndex { public: explicit GlobalSlotIndex(unsigned ind) : Index(ind) {} unsigned Get() const { return Index; } unsigned Index; };
namespace Instances { namespace fl {
class XMLList {
public:
    virtual ~XMLList();
    GlobalSlotIndex FUN_1421931d0(GlobalSlotIndex ind) const;   // XMLList::GetNextDynPropIndex (unnamed)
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
    unsigned ListSize;   // 60
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// unnamed: XMLList next dynamic property index
GlobalSlotIndex Instances::fl::XMLList::FUN_1421931d0(GlobalSlotIndex ind) const {
    if (ind.Get() < ListSize)
        return GlobalSlotIndex(ind.Get() + 1);
    return GlobalSlotIndex(0);
}
}   // namespace f4m_1421931d0

// @f4 0x1421931f0
namespace f4m_1421931f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class GlobalSlotIndex
{
public:
    unsigned long Index;
};

namespace Instances {
namespace fl {

class Namespace
{
public:
    GlobalSlotIndex GetNextPropIndex(GlobalSlotIndex ind) const;
};

// src: PC_PDB_2019 0x1421931f0
GlobalSlotIndex Namespace::GetNextPropIndex(GlobalSlotIndex ind) const
{
    GlobalSlotIndex result;
    if (ind.Index <= 1)
        result.Index = ind.Index + 1;
    else
        result.Index = 0;
    return result;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421931f0

// @f4 0x142193210
namespace f4m_142193210 {
namespace Scaleform
{
namespace GFx
{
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
        unsigned int uiValue;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

class GlobalSlotIndex
{
public:
    unsigned int Index;                     // +0x00
};

namespace Instances
{
namespace fl
{
class Array
{
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;

    unsigned char m_pad_0008[0x38];         // +0x08
    unsigned __int64 m_uiSize;              // +0x40
};
}
}
}
}
}

extern "C" void FUN_1420a9350(void* apThis, void* apName, unsigned int auiIndex);
extern "C" void FUN_1420d3a80(void* apName, unsigned int auiValue);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142193210
void Scaleform::GFx::AS3::Instances::fl::Array::GetNextPropertyName(
    Scaleform::GFx::AS3::Value& name, Scaleform::GFx::AS3::GlobalSlotIndex ind) const
{
    if (ind.Index == 0)
    {
        if ((name.Flags & 0x1f) > 9)
        {
            const bool bWeak = (static_cast<unsigned int>(name.Flags) >> 9) & 1;
            if (bWeak)
                FUN_1420c6b30(&name);
            else
                FUN_1420c6890(&name);
        }
        name.Flags &= 0xffffffe0;
        return;
    }
    if (static_cast<unsigned __int64>(ind.Index) <= m_uiSize)
    {
        FUN_1420d3a80(&name, ind.Index - 1);
        return;
    }
    FUN_1420a9350(const_cast<Scaleform::GFx::AS3::Instances::fl::Array*>(this), &name,
                  ind.Index - static_cast<unsigned int>(m_uiSize));
}
}   // namespace f4m_142193210

// @f4 0x142193320
namespace f4m_142193320 {
struct StringNode_142193320;
struct StringManager_142193320;
struct Value_142193320;
struct RefTarget_14219e1d0;

struct Node_1421933c0;
Node_1421933c0* FUN_1421abe60(void* data, void* context, int count, int flags);
void FUN_1420810c0(void* context, Node_1421933c0** slot);
void FUN_1421aca00(RefTarget_14219e1d0* node);

struct StringNode_142193320
{
    uint8_t unk00[0x18];         
    uint32_t refCount;           
};

struct Object_142193320
{
    StringNode_142193320* node;  
};

struct StringManager_142193320
{
};

struct Level3_142193320
{
    uint8_t unk00[0x208];                    
    StringManager_142193320* stringManager;  
};

struct Level2_142193320
{
    uint8_t unk00[0x10];      
    Level3_142193320* unk10;  
};

struct Level1_142193320
{
    uint8_t unk00[0x80];      
    Level2_142193320* unk80;  
};

struct State_142193320
{
    uint8_t unk00[0x28];      
    Level1_142193320* unk28;  
};

struct Value_142193320
{
};

extern const char DAT_142eb42ac[];

// src: PC_PDB_2019 0x142193320
void FUN_142193320(State_142193320* state, Value_142193320* name, uint32_t ind)
{
    Level3_142193320* level3 = state->unk28->unk80->unk10;
    Object_142193320 str1;
    StringNode_142193320* node;
    uint32_t remaining;
    Object_142193320 str2;

    switch (ind)
    {
    case 1:
        str2.node = reinterpret_cast<StringNode_142193320*>(FUN_1421abe60(level3->stringManager, (void*)DAT_142eb42ac, 3, 0));
        ++str2.node->refCount;
        FUN_1420810c0(name, reinterpret_cast<Node_1421933c0**>(&str2));
        node = str2.node;
        break;
    case 2:
        str1.node = reinterpret_cast<StringNode_142193320*>(FUN_1421abe60(level3->stringManager, (void*)"localName", 9, 0));
        ++str1.node->refCount;
        FUN_1420810c0(name, reinterpret_cast<Node_1421933c0**>(&str1));
        node = str1.node;
        break;
    default:
        return;
    }

    remaining = --node->refCount;
    if (remaining == 0)
        FUN_1421aca00(reinterpret_cast<RefTarget_14219e1d0*>(node));
}
}   // namespace f4m_142193320

// @f4 0x1421933c0
namespace f4m_1421933c0 {
struct RefTarget_14219e1d0;

struct Tag_1421933c0 {};

struct Node_1421933c0
{
    uint8_t unk00[0x10];          
    Node_1421933c0* unk10;        
    int refCount;                 
    uint8_t unk1C[0x1ec];         
    void* unk208;                 
};

struct Mid_1421933c0
{
    uint8_t unk00[0x80];          
    Node_1421933c0* unk80;        
};

struct Outer_1421933c0
{
    uint8_t unk00[0x28];          
    Mid_1421933c0* unk28;         
};

extern uint8_t DAT_142c98a50;

Node_1421933c0* FUN_1421abe60(void* data, void* context, int count, int flags);
void FUN_1420810c0(void* context, Node_1421933c0** slot);
void FUN_1421aca00(RefTarget_14219e1d0*);

static inline void releaseIfZero_1421933c0(Node_1421933c0* result)
{
    if (--result->refCount == 0)
        FUN_1421aca00((RefTarget_14219e1d0*)result);
}

void FUN_1421933c0(Outer_1421933c0* outer, void* context, int flag, Tag_1421933c0)
{
    Node_1421933c0* node = outer->unk28->unk80->unk10;

    if (flag)
    {
        void* data = node->unk208;
        Node_1421933c0* result = FUN_1421abe60(data, &DAT_142c98a50, 1, 0);
        ++result->refCount;
        FUN_1420810c0(context, &result);
        releaseIfZero_1421933c0(result);
    }
    else
    {
        FUN_1420810c0(context, &node->unk10);
    }
}
}   // namespace f4m_1421933c0

// @f4 0x142193530
namespace f4m_142193530 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    void Assign(const Value& arValue);

    int Flags;                              // +0x00
    unsigned char m_pad_0004[0x1c];         // +0x04
};

class GlobalSlotIndex
{
public:
    unsigned int Index;                     // +0x00
};

class Object
{
public:
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);

    unsigned char m_pad_0008[0x38];         // +0x08
};

namespace Impl
{
class SparseArray
{
public:
    const Value& At(unsigned __int64 auiIndex) const;

    unsigned __int64 Size;                  // +0x00
    unsigned char m_pad_0008[0x38];         // +0x08
};
}

namespace Instances
{
namespace fl
{
class Array : public Object
{
public:
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);

    Impl::SparseArray SA;                   // +0x40
};
}
}
}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142193530
void Scaleform::GFx::AS3::Instances::fl::Array::GetNextPropertyValue(Scaleform::GFx::AS3::Value& value,
                                                                    Scaleform::GFx::AS3::GlobalSlotIndex ind)
{
    if (ind.Index == 0)
    {
        if ((value.Flags & 0x1f) > 9)
        {
            const bool bWeak = (static_cast<unsigned int>(value.Flags) >> 9) & 1;
            if (bWeak)
                FUN_1420c6b30(&value);
            else
                FUN_1420c6890(&value);
        }
        value.Flags &= 0xffffffe0;
        return;
    }
    if (static_cast<unsigned __int64>(ind.Index) <= SA.Size)
    {
        value.Assign(SA.At(ind.Index - 1));
        return;
    }
    Scaleform::GFx::AS3::GlobalSlotIndex nextIndex;
    nextIndex.Index = ind.Index - static_cast<unsigned int>(SA.Size);
    Object::GetNextPropertyValue(value, nextIndex);
}
}   // namespace f4m_142193530

// @f4 0x1421935b0
namespace f4m_1421935b0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
    namespace GFx
    {
        class ASString
        {
        public:
            uint8_t unknown000[0x10];
        };

        namespace AS3
        {
            class GlobalSlotIndex
            {
            public:
                uint32_t unknown000;
            };

            class Value
            {
            public:
                void Assign(const Value&);
                void Assign(const ASString&);
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace
                    {
                    public:
                        uint8_t unknown000[0x38];
                        ASString unknown038;
                        Value unknown048;
                    };
                }
            }
        }
    }
}

void FUN_1421935b0(
    Scaleform::GFx::AS3::Instances::fl::Namespace* object,
    Scaleform::GFx::AS3::Value& value,
    Scaleform::GFx::AS3::GlobalSlotIndex index)
{
    switch (index.unknown000)
    {
    case 1:
        value.Assign(object->unknown038);
        break;
    case 2:
        value.Assign(object->unknown048);
        break;
    }
}
}   // namespace f4m_1421935b0

// @f4 0x1421935f0
namespace f4m_1421935f0 {
namespace Scaleform {
namespace GFx {

class ASString {
public:
    unsigned long Flags;
    unsigned long Extra;
};

namespace AS3 {

class Value {
public:
    void Assign(const ASString& str);
    void SetNull();
};

class GlobalSlotIndex {
public:
    unsigned long Index;
};

namespace Instances {
namespace fl {

class Namespace {
public:
    unsigned long long m00, m08, m10, m18, m20, m28, m30;
    ASString Name;
};

class Object {
public:
    virtual ~Object();
    unsigned long long m08, m10, m18, m20, m28, m30, m38;
};

class QName : public Object {
public:
    ASString LocalName;
    Namespace* Ns;

    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
};

}
}
}
}
}

// src: PC_PDB_2019 0x1421935f0
void Scaleform::GFx::AS3::Instances::fl::QName::GetNextPropertyValue(Scaleform::GFx::AS3::Value& value, Scaleform::GFx::AS3::GlobalSlotIndex ind)
{
    switch (ind.Index) {
    case 1:
        if (Ns)
            value.Assign(Ns->Name);
        else
            value.SetNull();
        return;
    case 2:
        value.Assign(LocalName);
        return;
    default:
        return;
    }
}
}   // namespace f4m_1421935f0

// @f4 0x142193640
namespace f4m_142193640 {
namespace Scaleform
{
namespace GFx
{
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
        unsigned int uiValue;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

class GlobalSlotIndex
{
public:
    unsigned int Index;                     // +0x00
};

namespace Instances
{
namespace fl
{
class XML
{
public:
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);

    unsigned char m_pad_0008[0x08];         // +0x08
};
}
}
}
}
}

extern "C" void FUN_1420812d0(void* apValue, void* apObject);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142193640
void Scaleform::GFx::AS3::Instances::fl::XML::GetNextPropertyValue(Scaleform::GFx::AS3::Value& value,
                                                                  Scaleform::GFx::AS3::GlobalSlotIndex ind)
{
    if (ind.Index != 0)
    {
        FUN_1420812d0(&value, this);
        return;
    }
    if ((value.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(value.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&value);
        else
            FUN_1420c6890(&value);
    }
    value.Flags &= 0xffffffe0;
}
}   // namespace f4m_142193640

// @f4 0x1421936a0
namespace f4m_1421936a0 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Object;
class GlobalSlotIndex { public: unsigned Index; unsigned Get() const { return Index; } };
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    void Assign(Object* v);
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890();
        }
    }
    void SetUndefined() {
        Release();
        Flags &= ~0x1fu;
    }
private:
    void ReleaseWeakRef();
    void FUN_1420c6890();   // ReleaseInternal
public:
    uint32_t Flags;
    void* Bonus;
    void* value[2];
};
template <class T> class SPtr { public: T* GetPtr() const { return pObject; } T* pObject; };
namespace Instances { namespace fl {
class XML;
class XMLList {
public:
    virtual ~XMLList();
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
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
    SPtr<Object>* ListData;   // 58
    unsigned ListSize;        // 60
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1421936a0
void Instances::fl::XMLList::GetNextPropertyValue(Value& value, GlobalSlotIndex ind) {
    if (ind.Get() <= ListSize)
        value.Assign(ListData[ind.Get() - 1].GetPtr());
    else
        value.SetUndefined();
}
}   // namespace f4m_1421936a0

// @f4 0x142193740
namespace f4m_142193740 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Multiname;

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

class Value
{
public:
    void Assign(const Value& v);
};

CheckResult GetArrayInd(const Multiname& prop_name, unsigned long& ind);

namespace Impl {

class SparseArray
{
public:
    const Value& At(unsigned long long ind) const;
};

}

class Object
{
public:
    virtual void vfn0();
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    char pad[0x38];
};

namespace Instances { namespace fl {

class Object : public AS3::Object
{
public:
};

class Array : public Object
{
public:
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);

    Impl::SparseArray SA;   // 0x40
};

// src: PC_PDB_2019 0x142193740
CheckResult Array::GetProperty(const Multiname& prop_name, Value& value)
{
    unsigned long ind;
    if (GetArrayInd(prop_name, ind).Result)
    {
        value.Assign(SA.At(ind));
        return true;
    }
    return AS3::Object::GetProperty(prop_name, value);
}

}}}}}
}   // namespace f4m_142193740

// @f4 0x1421937c0
namespace f4m_1421937c0 {
struct Variant_1421937c0 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;
};

struct Result_1421937c0 {
    uint8_t ok;
};

bool* FUN_1420af0d0(bool* out, void* key, uint32_t* index);
void FUN_1420812d0(void* target, void* source);
void FUN_1420c6b30(Variant_1421937c0* variant);
void FUN_1420c6890(Variant_1421937c0* variant);

Result_1421937c0* FUN_1421937c0(void* source, Result_1421937c0* result, void* key, Variant_1421937c0* variant)
{
    uint32_t index;
    bool found;
    if (*FUN_1420af0d0(&found, key, &index))
    {
        if (index == 0)
        {
            FUN_1420812d0(variant, source);
            result->ok = 1;
            return result;
        }

        int bitsCopy = variant->bits;
        if ((bitsCopy & 0x1f) > 9)
        {
            if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
                FUN_1420c6b30(variant);
            else
                FUN_1420c6890(variant);
        }
        variant->bits &= 0xffffffe0;
    }

    result->ok = 0;
    return result;
}
}   // namespace f4m_1421937c0

// @f4 0x142193860
namespace f4m_142193860 {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0;
};

struct Object2
{
    unsigned char m0;
};

void FUN_1420806b0(void*, void*);
Object* FUN_1420af0d0(void*, void*, void*, void*);

void* FUN_142193860(void* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    unsigned char tmp;
    int ind;
    if ((FUN_1420af0d0(&tmp, apArg3, &ind, apArg4))->m0 != 0 && ind == 0)
    {
        FUN_1420806b0(apArg4, apArg1);
        apArg2->m0 = 1;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_142193860

// @f4 0x1421938d0
namespace f4m_1421938d0 {
namespace Scaleform {
template <class T>
class Pickable {
public:
    T* GetPtr() const { return pV; }
    T* pV;
};
namespace GFx { namespace AS3 {
class Object;
class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};
class Value {
public:
    enum KindType { kUndefined = 0, kThunkFunction = 9 };
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890();
        }
    }
    void SetUndefined() {
        Release();
        Flags &= ~0x1f;
    }
    void Assign(Object* v);
    void Pick(Object* v);
private:
    void ReleaseWeakRef();
    void FUN_1420c6890();   // Value::ReleaseInternal
public:
    uint32_t Flags;     // 00
    void* pWeakProxy;   // 08
    void* VObj;         // 10
    void* VObj2;        // 18
};
class Multiname;
CheckResult GetVectorInd(const Multiname& m, unsigned long& ind);
class Object {
public:
    virtual ~Object();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
};
namespace Instances { namespace fl {
class XMLList : public Object {};
class XML : public Object {
public:
    virtual CheckResult GetProperty(const Multiname& prop_name, XMLList& list);   // 1b0
    Pickable<XMLList> MakeXMLListInstance(const Multiname& mn);
};
class XMLElement : public XML {
public:
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    virtual CheckResult GetProperty(const Multiname& prop_name, XMLList& list);
};
}}
}}}

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl;

// src: PC_PDB_2019 0x1421938d0
CheckResult XMLElement::GetProperty(const Multiname& prop_name, Value& value) {
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        if (ind == 0) {
            value.Assign(this);
            return true;
        }
        value.SetUndefined();
        return false;
    }
    XMLList* list = MakeXMLListInstance(prop_name).GetPtr();
    value.Pick(list);
    return GetProperty(prop_name, *list);
}
}   // namespace f4m_1421938d0

// @f4 0x1421939b0
namespace f4m_1421939b0 {
// Vtables of the attribute and child visitor callbacks used below.
extern const void* DAT_142ec2828[];
extern const void* DAT_142ec2818[];

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

    bool Result;
};

class Multiname
{
public:
    bool IsAttr() const { return ((Kind >> 3) & 1) != 0; }

    unsigned int Kind;
};

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

namespace Instances
{
namespace fl
{
class XML
{
public:
    virtual ~XML();
};

class XMLList
{
public:
    void Apppend(XML& node);
};

class XMLElement : public XML
{
public:
    // Visitor handed to ForEachAttr / ForEachChild: vtable, the element, the result list.
    class CallBack
    {
    public:
        CallBack(const void* const* table, XMLElement* element, XMLList& list) : vtable(table), Element(element), List(list) {}

        const void* const* vtable;
        XMLElement* Element;
        XMLList& List;
    };

    unsigned long ForEachAttr(const Multiname& prop_name, CallBack& cb);
    unsigned long ForEachChild(const Multiname& prop_name, CallBack& cb);

protected:
    virtual CheckResult GetProperty(const Multiname& prop_name, XMLList& list);

public:
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    XML* Ns;
    XML** NamespacesData;
    size_t NamespacesSize;
    size_t NamespacesCapacity;
    XML** AttrsData;
    size_t AttrsSize;
    size_t AttrsCapacity;
    XML** ChildrenData;
    size_t ChildrenSize;
    size_t ChildrenCapacity;
};

// src: PC_PDB_2019 0x1421939b0
CheckResult XMLElement::GetProperty(const Multiname& prop_name, XMLList& list)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind))
    {
        if (ind < ChildrenSize)
        {
            list.Apppend(*ChildrenData[ind]);
        }
        return true;
    }
    if (prop_name.IsAttr())
    {
        CallBack cb(DAT_142ec2828, this, list);
        ForEachAttr(prop_name, cb);
        return true;
    }
    CallBack cb(DAT_142ec2818, this, list);
    return ForEachChild(prop_name, cb) != 0;
}
}
}
}
}
}
}   // namespace f4m_1421939b0

// @f4 0x142193a90
namespace f4m_142193a90 {
extern uint8_t DAT_142ec2a58[];

struct Flags_142193a90 {
    uint32_t value;
};

struct Other_142193a90 {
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
};

struct Element_142193a90 {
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0(bool* result, Flags_142193a90* flags, Other_142193a90* other);
};

struct Context_142193a90 {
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
    Element_142193a90** elements;
    uint64_t count;
};

struct SearchParams_142193a90 {
    void* unk00;
    Context_142193a90* context;
    Other_142193a90* other;
};

extern "C" int FUN_1421876d0(Context_142193a90* context, Flags_142193a90* flags, SearchParams_142193a90* params);
__forceinline void Help_1(bool*& out, bool& result)
{
    *out = result;
}

bool* FUN_142193a90(Context_142193a90* context, bool* out, Flags_142193a90* flags, Other_142193a90* other)
{
    uint32_t flagBits = flags->value;
    bool result;
    if (((uint8_t)(flagBits >> 3) & 1) != 0) {
        uint64_t count = context->count;
        __declspec(align(16)) bool local;
        for (uint64_t i = 0; count > i; ++i) {
            (*(i + (context->elements)))->unk1b0(&local, flags, other);
        }
        result = other->unk60 != 0;
    } else {
        SearchParams_142193a90 params;
        params.context = context;
        params.other = other;
        params.unk00 = DAT_142ec2a58;
        result = FUN_1421876d0(context, flags, &params) != 0;
    }
    *out = result;
    return out;
}
}   // namespace f4m_142193a90

// @f4 0x142193b50
namespace f4m_142193b50 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142193b50
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
enum PickType { PickValue };
template <typename T>
class Pickable
{
public:
    Pickable() : pV(0) {}
public:
    T* GetPtr() const { return pV; }
    T& operator*() const
    {
        return *pV;
    }
private:
    T* pV;
};
template<class C>
class Ptr
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
class VMAppDomain;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    operator ObjType*() const
    {
        return pObject;
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
namespace Abc
{
    enum NamespaceKind
    {
        NS_Undefined = -1,
        NS_Public,
        NS_Protected,
        NS_StaticProtected,
        NS_Private,
        NS_Explicit,
        NS_PackageInternal
    };
    typedef SInt32 SInd;
    class MbiInd
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class CheckResult
{
public:
    CheckResult(bool r)
        : Result(r)
    {
    }
public:
    operator bool() const
    {
        return Result;
    }
private:
    bool Result;
};
struct ThunkInfo
{
};
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
public:
    void Assign(Object* v);
public:
    Value& operator =(Object* v) { Assign(v); return *this; }
public:
    template <typename OT>
    void Pick(Pickable<OT> v) { Pick(v.GetPtr()); }
    void Pick(Object* v);
public:
    template <typename OT>
    Value& operator =(Pickable<OT> v) { Pick(v); return *this; }
public:
    ASString AsString() const;
public:
    bool IsString() const ;
    bool IsUndefined() const ;
private:
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
enum MultinameKindBits
{
    MN_NS_Mask      = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime   = 0x01,
    MN_NS_Multi     = 0x02,
    MN_NameLate     = 0x04,
    MN_Attr         = 0x08
};
enum MultinameKind
{
    MN_QName        = MN_NS_Qualified,
    MN_QNameA       = MN_NS_Qualified | MN_Attr,
    MN_RTQName      = MN_NS_Runtime,
    MN_RTQNameA     = MN_NS_Runtime | MN_Attr,
    MN_RTQNameL     = MN_NS_Runtime | MN_NameLate,
    MN_RTQNameLA    = MN_NS_Runtime | MN_NameLate | MN_Attr,
    MN_Multiname    = MN_NS_Multi,
    MN_MultinameA   = MN_NS_Multi | MN_Attr,
    MN_MultinameL   = MN_NS_Multi | MN_NameLate,
    MN_MultinameLA  = MN_NS_Multi | MN_NameLate | MN_Attr,
    MN_Typename     = 0x10,
    MN_Invalid      = 0x20
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodBodyTable;
class File;
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Multiname
{
public:
    bool IsQName() const;
public:
    bool IsAnyNamespace() const;
public:
    const Value& GetName() const;
    Instances::fl::Namespace& GetNamespace() const;
};
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    VM& GetVM() const;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
namespace Instances
{
    namespace fl
    {
        class GlobalObjectScript;
    }
}
class Traits : public GASRefCountBase, public Slots
{
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class NamespaceInstanceFactory;
namespace InstanceTraits { namespace fl
{
    class Namespace;
}}
namespace Instances { namespace fl
{
    class Namespace : public GASRefCountBase
    {
    public:
        const Value& GetPrefix() const      ;
        const ASString& GetUri() const      ;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
};
class ValueStack : public VSBase
{
};
class VRFBase
{
};
class ValueRegisterFile : public VRFBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VMFile : public GASRefCountBase
{
};
class VMAbcFile : public VMFile
{
};
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
};
CheckResult GetVectorInd(const Multiname& prop_name, UInt32& ind);
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    Instances::fl::Namespace& GetPublicNamespace() const;
    Instances::fl::Namespace* GetDefXMLNamespace() const;
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class XML : public Instances::fl::Object
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class XMLList : public Instances::fl::Object
    {
    public:
        Pickable<Instances::fl::XMLList> MakeInstance();
        Pickable<Instances::fl::XMLList> MakeInstance(const Multiname& mn);
        Pickable<Instances::fl::XMLList> MakeInstance(Instances::fl::Object& tgt_obj, const ASString& tgt_prop, Namespace& tgt_ns);
        CheckResult GetProperty(const Multiname& prop_name, XMLList& list);
        Namespace* FindNamespaceByURI(const ASString& uri) const;
    public:
        virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    private:
        SPtr<Object>        TargetObject;
        ASStringNode*       TargetProperty;
        SPtr<Namespace>     TargetNamespace;
    public:
        ArrayLH<SPtr<XML> > List;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    Pickable<Instances::fl::XMLList> XMLList::MakeInstance(const Multiname& mn)
    {
        Pickable<XMLList> result;
        if (mn.GetName().IsString())
        {
            Namespace* ns = 0;
            if (mn.IsQName() && !mn.IsAnyNamespace())
            {
                ns = &mn.GetNamespace();
                if (ns->GetPrefix().IsUndefined())
                {
                    Namespace* local_ns = FindNamespaceByURI(ns->GetUri());
                    if (local_ns)
                        ns = local_ns;
                }
            }
            else
            {
                ns = GetVM().GetDefXMLNamespace();
                if (ns == 0)
                    ns = &GetVM().GetPublicNamespace();
                else if (ns->GetPrefix().IsUndefined())
                {
                    Namespace* local_ns = FindNamespaceByURI(ns->GetUri());
                    if (local_ns)
                        ns = local_ns;
                }
            }
            result = MakeInstance(
                *this,
                mn.GetName().AsString(),
                *ns
                );
        }
        else
            result = MakeInstance();
        return result;
    }
    CheckResult XMLList::GetProperty(const Multiname& prop_name, Value& value)
    {
        UInt32 ind;
        if (GetVectorInd(prop_name, ind))
        {
            if (ind < List.GetSize())
            {
                value = List[ind];
                return true;
            }
            return false;
        }
        Pickable<Instances::fl::XMLList> result = MakeInstance(prop_name);
        value = result;
        return GetProperty(prop_name, *result);
    }
}}
}}}
}   // namespace f4m_142193b50

// @f4 0x142193d90
namespace f4m_142193d90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* FUN_142193d90(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_142193d90

// @f4 0x142193da0
namespace f4m_142193da0 {
struct RefCounted_142193da0 {
    uint8_t unk00[0x18];
    int refCount;               
};

struct Shared_142193da0 {
    uint8_t unk00[0x20];
    uint32_t flags;             
};

struct Created_142193da0 {
    void* vtable;               
    uint8_t unk08[0x38];
    RefCounted_142193da0* owner; 
    Shared_142193da0* shared;   
};

struct Source_142193da0 {
    uint8_t unk00[0x28];
    void* unk28;                
    uint8_t unk30[0x10];
    RefCounted_142193da0* owner; 
    uint8_t unk48[8];
    Shared_142193da0* shared;   
};

extern void* DAT_142ebfd90;

void* FUN_142080150(void* arg);
void FUN_142060270(void* created, void* arg);

Created_142193da0** FUN_142193da0(Source_142193da0* source, Created_142193da0** out)
{
    void* unk28 = source->unk28;
    Shared_142193da0* shared = source->shared;
    void* r8 = *(void**)((uint8_t*)unk28 + 0x80);
    void* rax = *(void**)((uint8_t*)r8 + 0x220);
    void* r14 = *(void**)((uint8_t*)rax + 0xc8);

    Created_142193da0* created = (Created_142193da0*)FUN_142080150(r14);
    if (created)
    {
        FUN_142060270(created, r14);
        created->vtable = &DAT_142ebfd90;
        RefCounted_142193da0* owner = source->owner;
        created->owner = owner;
        owner->refCount++;
        created->shared = shared;
        if (shared)
        {
            uint32_t flags = shared->flags;
            flags++;
            flags &= 0x8fbfffff;
            shared->flags = flags;
        }
        *out = created;
    }
    else
    {
        *out = 0;
    }
    return out;
}
}   // namespace f4m_142193da0

// @f4 0x142193e50
namespace f4m_142193e50 {
struct RefCounted_142193e50 {
    uint8_t unk00[0x18];
    int refCount;               
};

struct Shared_142193e50 {
    uint8_t unk00[0x20];
    uint32_t flags;             
};

struct Created_142193e50 {
    void* vtable;               
    uint8_t unk08[0x38];
    RefCounted_142193e50* owner; 
    Shared_142193e50* shared;   
};

struct Source_142193e50 {
    uint8_t unk00[0x28];
    void* unk28;                
    uint8_t unk30[0x10];
    RefCounted_142193e50* owner; 
    uint8_t unk48[8];
    Shared_142193e50* shared;   
};

extern void* DAT_142ebfd90;

void* FUN_142080150(void* arg);
void FUN_142060270(void* created, void* arg);

Created_142193e50** FUN_142193e50(Source_142193e50* source, Created_142193e50** out)
{
    void* unk28 = source->unk28;
    Shared_142193e50* shared = source->shared;
    void* r8 = *(void**)((uint8_t*)unk28 + 0x80);
    void* rax = *(void**)((uint8_t*)r8 + 0x220);
    void* r14 = *(void**)((uint8_t*)rax + 0xc8);

    Created_142193e50* created = (Created_142193e50*)FUN_142080150(r14);
    if (created)
    {
        FUN_142060270(created, r14);
        created->vtable = &DAT_142ebfd90;
        RefCounted_142193e50* owner = source->owner;
        created->owner = owner;
        owner->refCount++;
        created->shared = shared;
        if (shared)
        {
            uint32_t flags = shared->flags;
            flags++;
            flags &= 0x8fbfffff;
            shared->flags = flags;
        }
        *out = created;
    }
    else
    {
        *out = 0;
    }
    return out;
}
}   // namespace f4m_142193e50

// @f4 0x142193f00
namespace f4m_142193f00 {
extern char DAT_142ebfd90;

void* FUN_142080150(void* traits) throw();
void FUN_142060270(void* object, void* traits) throw();

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class QName
{
public:
    void* vtable;
    uint8_t pad08[0x38];
    void* owner;
    void* flags;
};

template <class T>
class SPtr_193f00
{
public:
    T* pObject;
};

class XMLProcInstr
{
public:
    uint8_t pad00[0x28];
    void* traitsContext;
    uint8_t pad30[0x10];
    void* owner;
    uint8_t pad48[0x38];
    virtual SPtr_193f00<QName> GetQName();
};

}
}
}
}
}

using Scaleform::GFx::AS3::Instances::fl::QName;
using Scaleform::GFx::AS3::Instances::fl::SPtr_193f00;
using Scaleform::GFx::AS3::Instances::fl::XMLProcInstr;

struct TraitsContext_142193f00
{
    uint8_t pad00[0x80];
    void* traits;
};

struct Traits_142193f00
{
    uint8_t pad00[0x1a8];
    void* flags;
    uint8_t pad1b0[0x70];
    void* inner;
};

struct Inner_142193f00
{
    uint8_t pad00[0xc8];
    void* traitsArg;
};

struct Owner_142193f00
{
    uint8_t pad00[0x18];
    uint32_t refCount;
};

struct Flags_142193f00
{
    uint8_t pad00[0x20];
    uint32_t flags;
};

// src: PC_PDB_2019 0x142193f00
SPtr_193f00<QName> XMLProcInstr::GetQName()
{
    SPtr_193f00<QName> result;
    TraitsContext_142193f00* context = *(TraitsContext_142193f00**)((uint8_t*)this + 0x28);
    Traits_142193f00* traits = (Traits_142193f00*)context->traits;
    Inner_142193f00* inner = (Inner_142193f00*)traits->inner;
    void* traitsArg = inner->traitsArg;
    Flags_142193f00* flags = (Flags_142193f00*)traits->flags;

    QName* object = (QName*)FUN_142080150(traitsArg);
    if (object != 0)
    {
        FUN_142060270(object, traitsArg);
        object->vtable = &DAT_142ebfd90;
        Owner_142193f00* owner = *(Owner_142193f00**)((uint8_t*)this + 0x40);
        object->owner = owner;
        owner->refCount++;
        object->flags = flags;
        if (flags != 0)
        {
            uint32_t value = flags->flags;
            value++;
            value &= 0x8fbfffff;
            flags->flags = value;
        }
        result.pObject = object;
    }
    else
    {
        result.pObject = 0;
    }
    return result;
}
}   // namespace f4m_142193f00
