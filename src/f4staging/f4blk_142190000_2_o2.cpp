// src/f4staging/f4blk_142190000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142192310
namespace f4m_142192310 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x1a8];
    void* m1a8; // +0x1a8
};


void* FUN_142192310(Object* apArg1)
{
    return apArg1->m28->m80->m1a8;
}
}   // namespace f4m_142192310

// @f4 0x142192330
namespace f4m_142192330 {
struct Record_142192330
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 value;
};
unsigned __int64 FUN_142192330(const Record_142192330* record)
{
    return record->value;
}
}   // namespace f4m_142192330

// @f4 0x142192340
namespace f4m_142192340 {
struct Record_142192340
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 value;
};
unsigned __int64 FUN_142192340(const Record_142192340* record)
{
    return record->value;
}
}   // namespace f4m_142192340

// @f4 0x142192350
namespace f4m_142192350 {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk142596440 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* FUN_142192350();
};

void* Unk142596440::FUN_142192350() {
    return unk18;
}
}   // namespace f4m_142192350

// @f4 0x142192410
namespace f4m_142192410 {
// Empty stub: returns immediately without touching any state.
void FUN_142192410() {
}
}   // namespace f4m_142192410

// @f4 0x142192420
namespace f4m_142192420 {
struct Element_142192420;
struct Helper_142192420;

struct Record_142192420
{
    uint32_t flags;                     
    uint8_t unk04[0x0c];                
    uint32_t kind;                      
};

struct HelperTable_142192420
{
    void* unk00;                        
    bool (*matches)(Helper_142192420* self, uint64_t index);  
};

extern "C" HelperTable_142192420 DAT_142ec2828;

struct Helper_142192420
{
    HelperTable_142192420* table;       
    void* owner;                        
    void* target;                       
};

struct Element_142192420
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(void* target, Record_142192420* record);
};

struct Owner_142192420
{
    uint8_t unk00[0x70];                
    Element_142192420** array1;         
    uint64_t count1;                    
    uint8_t unk80[0x08];                
    Element_142192420** array2;         
    uint64_t count2;                    
};

bool FUN_142198fc0(Element_142192420* element, Record_142192420* record);
void FUN_1420806b0(void* target, Element_142192420* element);

void FUN_142192420(Owner_142192420* owner, void* target, Record_142192420* record)
{
    void* capturedTarget = target;
    uint64_t i = 0;

    if (((uint8_t)(record->flags >> 3) & 1) != 0) {
        Helper_142192420 helper;
        helper.owner = owner;
        helper.target = target;
        helper.table = &DAT_142ec2828;
        if ((record->kind & 0x1f) == 0xa) {
            uint64_t count = owner->count1;
            uint64_t j = i;
            for (; j < count; ++j) {
                Element_142192420* element = owner->array1[j];
                if (FUN_142198fc0(element, record)) {
                    if (!helper.table->matches(&helper, j))
                        break;
                }
            }
        }
    }

    uint64_t count2 = owner->count2;
    for (; i < count2; ++i) {
        Element_142192420* element = owner->array2[i];
        if (((uint8_t)(record->flags >> 3) & 1) == 0) {
            if (FUN_142198fc0(element, record))
                FUN_1420806b0(capturedTarget, element);
        }
        element->unk38(capturedTarget, record);
    }
}
}   // namespace f4m_142192420

// @f4 0x142192520
namespace f4m_142192520 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void FUN_142192520(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;
  int64_t *value2;
  uint64_t value3;

  value1 = *(uint64_t *)(argument1 + 0x60);
  value3 = 0;
  if (value1 != 0) {
    do {
      value2 = *(int64_t **)(*(int64_t *)(argument1 + 0x58) + value3 * 8);
      ((Callback3V)(*(uint64_t *)(*value2 + 0x38)))((uint64_t)(value2), (uint64_t)(argument2), (uint64_t)(argument3));
      value3 = value3 + 1;
    } while (value3 < value1);
  }
  return;
}
}   // namespace f4m_142192520

// @f4 0x142192590
namespace f4m_142192590 {
// src: PC_PDB_2019 0x142192590
// Scaleform::GFx::AS3::Instances::fl::Array::GetDynamicProperty(AbsoluteIndex ind, Value& value)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    void Assign(const Value& other);
};

namespace Impl {
class SparseArray {
public:
    const Value& At(unsigned __int64 index) const;
};
} // namespace Impl

class AbsoluteIndex {
public:
    unsigned int Index;
    unsigned int unk04;
};

namespace Instances {
namespace fl {

class Object {
public:
    void* vftable;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
};

class Array : public Object {
public:
    Impl::SparseArray SA;   // +0x40

    void FUN_142192590(AbsoluteIndex ind, Value& value);
};

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl;

void Array::FUN_142192590(AbsoluteIndex ind, Value& value) {
    value.Assign(SA.At(ind.Index));
}
}   // namespace f4m_142192590

// @f4 0x1421925c0
namespace f4m_1421925c0 {
// src: PC_PDB_2019 0x1421925c0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object
{
public:
    virtual ~Object();

private:
    unsigned char m_reserved[56];
};

class AbsoluteIndex
{
public:
    __int64 Index;
};

class Value
{
public:
    void FUN_1420812d0(Object* pObject);

private:
    unsigned long Flags;
    unsigned __int64 m_bonus;
    unsigned __int64 m_value0;
    unsigned __int64 m_value1;
};

struct ArrayDefaultPolicy
{
};

template <typename T, class Policy>
class ArrayBase
{
public:
    T* pData;
    unsigned __int64 Size;

    T& operator[](unsigned int index) const { return pData[index]; }
};

template <typename T, int N, class Policy>
class ArrayLH : public ArrayBase<T, Policy>
{
};

namespace Instances
{
namespace fl
{
class Object : public AS3::Object
{
};

class XMLList : public Object
{
public:
    virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);

private:
    void* TargetObject;
    void* TargetProperty;
    void* TargetNamespace;
    ArrayLH<AS3::Object*, 2, ArrayDefaultPolicy> List;
};

void XMLList::GetDynamicProperty(AbsoluteIndex ind, Value& value)
{
    value.FUN_1420812d0(List[(unsigned int)ind.Index]);
}
}
}
}
}
}
}   // namespace f4m_1421925c0

// @f4 0x142192620
namespace f4m_142192620 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0xd8];
    Object2* md8; // +0xd8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    uint8_t pad8[0x20];
    Object3* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80; // +0x80
    uint8_t pad88[0x68];
    void* mf0; // +0xf0
};

struct Object4
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void FUN_142093ff0(void*, int);

void* FUN_142192620(Object* apArg1)
{
    void* value2 = apArg1->md8;
    if (apArg1->md8->m40 == 0)
    {
        Object2* value = apArg1->md8;
        apArg1->md8->vf20();
        if (value->m28->m80->ma8 == 0)
        {
            FUN_142093ff0(value->m28->m80, 1);
        }
        value2 = value;
    }
    return apArg1->md8->m28->mf0;
}
}   // namespace f4m_142192620

// @f4 0x142192690
namespace f4m_142192690 {
struct Object;

struct Object
{
    uint8_t pad0[0xf0];
    void* mf0; // +0xf0
};


void* FUN_142192690(Object* apArg1)
{
    return apArg1->mf0;
}
}   // namespace f4m_142192690

// @f4 0x1421926a0
namespace f4m_1421926a0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    void* md0; // +0xd0
};


void* FUN_1421926a0(Object* apArg1)
{
    return apArg1->md0;
}
}   // namespace f4m_1421926a0

// @f4 0x1421926b0
namespace f4m_1421926b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0xd8];
    Object2* md8; // +0xd8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    uint8_t pad8[0x20];
    Object3* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80; // +0x80
    uint8_t pad88[0x68];
    void* mf0; // +0xf0
};

struct Object4
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void FUN_142093ff0(void*, int);

void* FUN_1421926b0(Object* apArg1)
{
    void* value2 = apArg1->md8;
    if (apArg1->md8->m40 == 0)
    {
        Object2* value = apArg1->md8;
        apArg1->md8->vf20();
        if (value->m28->m80->ma8 == 0)
        {
            FUN_142093ff0(value->m28->m80, 1);
        }
        value2 = value;
    }
    return apArg1->md8->m28->mf0;
}
}   // namespace f4m_1421926b0

// @f4 0x142192740
namespace f4m_142192740 {
// src: PC_PDB_2019 0x142192740
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
namespace fl {

class GlobalObjectScript {
public:
    virtual unsigned int GetFixedMemSize() const;
};

unsigned int GlobalObjectScript::GetFixedMemSize() const
{
    return 0x40;
}

} // namespace fl
} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142192740

// @f4 0x142192750
namespace f4m_142192750 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace InstanceTraits
{

class Function
{
public:
    // src: PC_PDB_2019 0x142192750
    virtual unsigned int GetFixedMemSize() const;
};

unsigned int Function::GetFixedMemSize() const
{
    return 104;
}

} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142192750

// @f4 0x142192760
namespace f4m_142192760 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits {
class UserDefined { public: virtual unsigned int GetFixedMemSize() const; };
// src: PC_PDB_2019 0x142192760
unsigned int UserDefined::GetFixedMemSize() const { return 72; }
} } } }
}   // namespace f4m_142192760

// @f4 0x142192770
namespace f4m_142192770 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {

class UserDefined {
public:
    virtual unsigned int FUN_142192770() const;
};

} // namespace ClassTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142192770
unsigned int Scaleform::GFx::AS3::ClassTraits::UserDefined::FUN_142192770() const
{
    return 80u;
}
}   // namespace f4m_142192770

// @f4 0x142192860
namespace f4m_142192860 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x100];
    Object2* m100; // +0x100
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    uint8_t pad8[0x20];
    Object3* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80; // +0x80
};

struct Object4
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void FUN_142093ff0(void*, int);

void* FUN_142192860(Object* apArg1)
{
    if (apArg1->m100->m40 == 0)
    {
        Object2* value = apArg1->m100;
        apArg1->m100->vf20();
        if (value->m28->m80->ma8 == 0)
        {
            FUN_142093ff0(value->m28->m80, 1);
        }
    }
    return apArg1->m100;
}
}   // namespace f4m_142192860

// @f4 0x1421928d0
namespace f4m_1421928d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
};


void FUN_1421928d0(Object* apArg1)
{
    apArg1->mc8->vf9();
}
}   // namespace f4m_1421928d0

// @f4 0x1421928e0
namespace f4m_1421928e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0xd8];
    Object2* md8; // +0xd8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    uint8_t pad8[0x20];
    Object3* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80; // +0x80
};

struct Object4
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void FUN_142093ff0(void*, int);

void* FUN_1421928e0(Object* apArg1)
{
    if (apArg1->md8->m40 == 0)
    {
        Object2* value = apArg1->md8;
        apArg1->md8->vf20();
        if (value->m28->m80->ma8 == 0)
        {
            FUN_142093ff0(value->m28->m80, 1);
        }
    }
    return apArg1->md8;
}
}   // namespace f4m_1421928e0

// @f4 0x142192a00
namespace f4m_142192a00 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_142192a00();
};

int BGSActionData::FUN_142192a00() {
    return 0;
}
}   // namespace f4m_142192a00

// @f4 0x142192a10
namespace f4m_142192a10 {
namespace Scaleform {
class ArrayDefaultPolicy;
template<class T,int Stat,class Policy> class ArrayLH { public: unsigned __int64 storage[3]; };
namespace GFx { namespace AS3 {
template<class T> class SPtr;
namespace Instances { namespace fl {
class Namespace;
typedef ArrayLH<SPtr<Namespace>,2,ArrayDefaultPolicy> NamespaceArray;
class XMLElement { public:
 unsigned __int64 baseXML[9]; void* Ns; NamespaceArray Namespaces;
 virtual const NamespaceArray* GetInScopeNamespaces() const;
};
// src: PC_PDB_2019 0x142192a10
const NamespaceArray* XMLElement::GetInScopeNamespaces() const { return &Namespaces; }
} } } } }
}   // namespace f4m_142192a10

// @f4 0x142192a20
namespace f4m_142192a20 {
struct Object;

struct Object
{
    uint8_t pad0[0xf0];
    void* mf0; // +0xf0
};

void FUN_142192e50(void*);

void FUN_142192a20(Object* apArg1)
{
    FUN_142192e50(apArg1->mf0);
}
}   // namespace f4m_142192a20

// @f4 0x142192a30
namespace f4m_142192a30 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_142192a30();
};

int BGSActionData::FUN_142192a30() {
    return 0;
}
}   // namespace f4m_142192a30

// @f4 0x142192a40
namespace f4m_142192a40 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class XML { public: enum Kind { Element = 5 }; };
class XMLElement : public XML { public: virtual Kind GetKind() const; };
// src: PC_PDB_2019 0x142192a40
XML::Kind XMLElement::GetKind() const { return Element; }
} } } } }
}   // namespace f4m_142192a40

// @f4 0x142192a50
namespace f4m_142192a50 {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int FUN_142192a50()
{
    return 3;
}
}   // namespace f4m_142192a50

// @f4 0x142192a60
namespace f4m_142192a60 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_142192a60()
{
    return 1;
}
}   // namespace f4m_142192a60

// @f4 0x142192a70
namespace f4m_142192a70 {
// Fixed result: always reports four.
int FUN_142192a70()
{
    return 4;
}
}   // namespace f4m_142192a70

// @f4 0x142192a80
namespace f4m_142192a80 {
// src: PC_PDB_2019 0x142192a80
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

struct XML {
    enum Kind {
        Kind_Text = 2
    };
    virtual Kind GetKind() const;
};

struct XMLText : XML {
    virtual Kind GetKind() const;
};

XML::Kind XMLText::GetKind() const {
    return Kind_Text;
}

}}}}}
}   // namespace f4m_142192a80

// @f4 0x142192a90
namespace f4m_142192a90 {
// src: PC_PDB_2019 0x142192a90
namespace Scaleform {
template <class K> class FixedSizeHash {
public:
    size_t operator()(K const& data) const {
        size_t i = sizeof(K); size_t hash = 0x1505;
        unsigned char const* bytes = (unsigned char const*)&data;
        do { --i; size_t product = hash * 0x1003f; hash = bytes[i] + product; } while (i);
        return hash;
    }
};
template <class C, class U, class H> struct HashNode {
    C First; U Second;
    template <class K> bool operator==(K const& src) const { return First == src; }
    template <class K> static unsigned __int64 CalcHash(K const& data) { return H()(data); }
    unsigned __int64 GetHash() const { return H()(First); }
    struct NodeHashF { template <class K> unsigned __int64 operator()(K const& data) const { return data.GetHash(); } };
    struct NodeAltHashF { template <class K> unsigned __int64 operator()(K const& data) const { return HashNode::CalcHash(data); } };
};
template <class C, class HashF> class HashsetCachedNodeEntry {
public:
    size_t NextInChain; size_t CachedHash; C Value;
    bool IsEmpty() const { return NextInChain == (size_t)-2; }
    size_t GetCachedHash(size_t) const { return CachedHash; }
};
typedef struct { size_t EntryCount; size_t SizeMask; } TableType;
namespace GFx { namespace AS3 {
class Value { public: unsigned int Flags; unsigned int Pad; unsigned __int64 D0, D1, D2; };
namespace Impl {
typedef HashNode<unsigned __int64, Scaleform::GFx::AS3::Value, Scaleform::FixedSizeHash<unsigned __int64> > Node_t;
typedef HashsetCachedNodeEntry<Node_t, Node_t::NodeHashF> Entry_t;
class HashSet {
public:
    TableType* pTable;
    const Entry_t& E(size_t index) const { return *(((const Entry_t*)(pTable + 1)) + index); }
};
class SparseArray {
    unsigned __int64 Length, ValueHLowInd, ValueHHighInd;
    char pad_default[32]; char pad_valueA[32]; HashSet ValueH;
private:
    unsigned __int64 GetLeftEqualInd(unsigned __int64 start_from) const;
};
unsigned __int64 SparseArray::GetLeftEqualInd(unsigned __int64 start_from) const
{
    if ((__int64)start_from < 0)
        return start_from;
    HashSet const& hs = ValueH;
    TableType* const tbl = hs.pTable;
    do
    {
        unsigned __int64 hval = start_from;
        if (!tbl)
            continue;
        size_t hashValue = Node_t::NodeAltHashF()(hval) & tbl->SizeMask;
        size_t index = hashValue;
        const Entry_t* e = &hs.E(index);
        if (e->IsEmpty())
            continue;
        if (e->GetCachedHash(tbl->SizeMask) != index)
            continue;
        for (;;)
        {
            if (e->GetCachedHash(tbl->SizeMask) == hashValue && e->Value.First == start_from)
            {
                if ((__int64)index < 0)
                    break;
                if (&hs.E(index).Value)
                    return start_from;
                break;
            }
            size_t next = e->NextInChain;
            if (next == (size_t)-1)
                break;
            index = next;
            e = &hs.E(index);
        }
    } while ((__int64)--start_from >= 0);
    return start_from;
}
}}}}
}   // namespace f4m_142192a90

// @f4 0x142192b50
namespace f4m_142192b50 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};


void FUN_142192b50(Object* apArg1)
{
    apArg1->m10->vf6();
}
}   // namespace f4m_142192b50

// @f4 0x142192bd0
namespace f4m_142192bd0 {
namespace Scaleform {
class RefCountVImpl { public: virtual ~RefCountVImpl(); void FUN_14210ec90() const; /* Release */ volatile int RefCount; };
template <class C>
class Ptr {
public:
    ~Ptr() { if (pObject) pObject->FUN_14210ec90(); }
    C* GetPtr() const { return pObject; }
    C* pObject;
};
namespace GFx {
class LogState : public RefCountVImpl {};
class StateBag { public: Ptr<LogState> GetLogState() const; };
class MovieImpl { public: uint64_t unk00, unk08; StateBag States; };
class MovieRoot { public: uint64_t unk00, unk08; MovieImpl* pMovieImpl; };
namespace AS3 {
class ASVM {
public:
    LogState* GetLogState() const;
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
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    MovieRoot* pMovieRoot;   // 2d0
};
}
}}

// src: PC_PDB_2019 0x142192bd0
Scaleform::GFx::LogState* Scaleform::GFx::AS3::ASVM::GetLogState() const {
    return pMovieRoot->pMovieImpl->States.GetLogState().GetPtr();
}
}   // namespace f4m_142192bd0

// @f4 0x142192c60
namespace f4m_142192c60 {
// src: PC_PDB_2019 0x142192c60

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct MethodInfo;

template <class T>
struct ArrayLH_POD {
    T* Data;
    int Size;
    int Capacity;
    T operator[](int i) const { return Data[i]; }
};

struct MethodInfo {
    unsigned char Flags;
    int RetTypeInd;
    int MethodBodyInfoInd;
    ArrayLH_POD<unsigned int> ParamTypes;
};

struct MethodBodyInfo {
    unsigned char Prefix[0x18];
    int method_info_ind;
};

struct MethodTable {
    ArrayLH_POD<MethodInfo*> Info;
    unsigned char Rest[8];
};

struct MethodBodyTable {
    ArrayLH_POD<MethodBodyInfo*> Info;
    unsigned char Rest[8];
};

namespace Abc {
struct File {
    unsigned char Prefix[0xe0];
    MethodTable Methods;
    unsigned char Between[0x158 - 0xe0 - sizeof(MethodTable)];
    MethodBodyTable MethodBodies;
};
}

struct VMAbcFile {
    unsigned char Prefix[0x98];
    Abc::File* File;
};

namespace InstanceTraits {
struct Function {
    unsigned char Prefix[0xf0];
    int MethodInfoInd;
    VMAbcFile* File;
};
}

namespace Instances {
class Function {
public:
    virtual unsigned long GetMaxParamNum() const;
private:
    unsigned char Prefix[0x20];
    InstanceTraits::Function* pTraits;
};
}
}
}
}

using namespace Scaleform::GFx::AS3;

unsigned long Instances::Function::GetMaxParamNum() const
{
    InstanceTraits::Function* t = pTraits;
    const MethodInfo* mi = t->File->File->Methods.Info[t->MethodInfoInd];
    const MethodBodyInfo* mb = t->File->File->MethodBodies.Info[mi->MethodBodyInfoInd];
    const MethodInfo* def = pTraits->File->File->Methods.Info[mb->method_info_ind];

    return def->ParamTypes.Size;
}
}   // namespace f4m_142192c60

// @f4 0x142192cc0
namespace f4m_142192cc0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_142192cc0();
};

int BGSActionData::FUN_142192cc0() {
    return 0;
}
}   // namespace f4m_142192cc0

// @f4 0x142192cd0
namespace f4m_142192cd0 {
struct IndexedTable_142192cd0 {
    uint32_t unk00;
    uint32_t unk04;
    int32_t index;      
};

void* FUN_142192cd0(IndexedTable_142192cd0* table, void*** arrayHolder)
{
    int64_t index = table->index;
    void** array = *arrayHolder;
    return array[index];
}
}   // namespace f4m_142192cd0

// @f4 0x142192ce0
namespace f4m_142192ce0 {
uint64_t FUN_142192ce0(int64_t argument1,int argument2)
{
  return *(uint64_t *)
          (*(int64_t *)(*(int64_t *)(argument1 + 0x98) + 0x158) +
          (int64_t)
          *(int *)(*(int64_t *)
                    (*(int64_t *)(*(int64_t *)(argument1 + 0x98) + 0xe0) + (int64_t)argument2 * 8) +
                  8) * 8);
}
}   // namespace f4m_142192ce0

// @f4 0x142192d10
namespace f4m_142192d10 {
namespace Scaleform
{

// Stand-in for the Scaleform ref-counted string handle (8 bytes, like the
// String member of Abc::File in the 2019-10-20 symbols).
class String
{
public:
    void* pData;
};

// Stand-in for the Scaleform smart pointer used by these classes; only the
// stored object pointer matters here.
template <class T>
class Ptr
{
public:
    T* pData;
    T& operator*() const { return *pData; }
    T* operator->() const { return pData; }
};

template <class T>
class SPtr
{
public:
    T* pData;
    T& operator*() const { return *pData; }
    T* operator->() const { return pData; }
};

namespace GFx
{
namespace AS3
{

namespace Abc
{

typedef long SInd;

// MethodInfo index
class MiInd
{
public:
    explicit MiInd(SInd ind = -1) : Ind(ind) {}

    SInd Get() const { return Ind; }
    bool IsValid() const { return Ind >= 0; }

private:
    SInd Ind;
};

// MethodBodyInfo index
class MbiInd
{
public:
    explicit MbiInd(SInd ind = -1) : Ind(ind) {}

    SInd Get() const { return Ind; }
    bool IsValid() const { return Ind >= 0; }

private:
    // Make sure the member variables stay with no padding
    SInd Ind;
};

// Linear (POD) array of Scaleform: the data pointer comes first, which is what
// the indexed loads below rely on.
template <class T>
class ArrayLH_POD
{
public:
    T* Data;
    unsigned long long Count;
    unsigned long long Capacity;

    unsigned long long GetSize() const { return Count; }
    T& operator[](unsigned long long i) const { return Data[i]; }
};

// AVM2 "method_info".
class MethodInfo
{
public:
    MbiInd GetMethodBodyInfoInd() const
    {
        return MbiInd(MethodBodyInfoInd);
    }

public:
    unsigned char Flags;
    SInd RetTypeInd;
    SInd MethodBodyInfoInd;
};

// MethodTable is an array of indexable MethodInfos stored in an ABC file
// Methods table (File::Methods).
class MethodTable
{
public:
    const MethodInfo& Get(Abc::MiInd ind) const
    {
        return *Info[ind.Get()];
    }

private:
    ArrayLH_POD<MethodInfo*> Info;
};

// The constant pool: string, number, namespace, multiname and trait tables.
class ConstPool
{
private:
    void* aPoolTables[25];
};

// A parsed ABC file; the parsed constant pool precedes the method table, which
// the 2019-10-20 symbols place at offset 0xe0.
class File
{
public:
    const MethodTable& GetMethods() const { return Methods; }

private:
    unsigned long DataSize;   // temporarily for parsing ...
    String Source;            // file name of the source ABC file
    unsigned short MinorVersion;
    unsigned short MajorVersion;
    ConstPool Const_Pool;
    MethodTable Methods;
};

} // namespace Abc

namespace Instances
{
namespace fl
{
class GlobalObjectScript;
}
}

class VMAbcFile;

namespace InstanceTraits
{

class CTraits
{
protected:
    // trait bookkeeping (ref-counted base, slots, name and scope tables) that
    // the 2019-10-20 symbols leave unnamed: 240 bytes up to the Function fields
    void* atraitReserved[30];
};

// A script function's traits.
class Function : public CTraits
{
public:
    VMAbcFile& GetFile() const;
    Abc::MiInd GetMethodInfoInd() const;

    Abc::MbiInd GetMethodBodyInfoInd() const;

private:
    const Abc::MiInd MethodInfoInd;
    const SPtr<VMAbcFile> File;
    const SPtr<Instances::fl::GlobalObjectScript> GOS;
};

} // namespace InstanceTraits

// A loaded ABC file in the VM.
class VMFile
{
protected:
    // VM, app domain, interned string/namespace and loaded-class tables:
    // 152 bytes up to the Abc::File handle in the 2019-10-20 symbols
    void* apvmReserved[19];
};

class VMAbcFile : public VMFile
{
public:
    const Abc::MethodTable& GetMethods() const { return File->GetMethods(); }
    const Abc::MethodInfo& GetMethodInfo(Abc::MiInd ind) const { return File->GetMethods().Get(ind); }
    Abc::MbiInd GetMethodBodyInfoInd(Abc::MiInd ind) const { return GetMethodInfo(ind).GetMethodBodyInfoInd(); }

private:
    Ptr<Abc::File> File;
};

inline VMAbcFile& InstanceTraits::Function::GetFile() const
{
    return *File;
}

inline Abc::MiInd InstanceTraits::Function::GetMethodInfoInd() const
{
    return MethodInfoInd;
}

// src: PC_PDB_2019 0x142192d10
Abc::MbiInd InstanceTraits::Function::GetMethodBodyInfoInd() const
{
    return GetFile().GetMethodBodyInfoInd(GetMethodInfoInd());
}

}}}
}   // namespace f4m_142192d10

// @f4 0x142192e40
namespace f4m_142192e40 {
struct ASString {
	const char* pStr;
};

class XML {
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	ASString Text;
	void* unk48;
public:
	const ASString& FUN_142192e40() const;
};

const ASString& XML::FUN_142192e40() const { return Text; }
}   // namespace f4m_142192e40

// @f4 0x142192e50
namespace f4m_142192e50 {
__int64 FUN_1421620f0(__int64, __int64, __int64);
void FUN_1421aca00(__int64, int);

__int64 FUN_142192e50(__int64 a0, int a1, __int64 a2)
{
    __int64 v1023;
    struct { __int64 q[2]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1014;
    __int64 v1011;
    unsigned int v1012;
    __int64 v1013;
    
    unsigned int v1015;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    
    __int64 v1032;
    __int64 v1033;
    __int64 v1034;
    unsigned int v1035;
    __int64 v1036;
    __int64 v1053;
    {
        __int64& v1006_in1 = v1006;
        __int64& a2_in1 = a2;
        __int64& v1007_in1 = v1007;
        __int64& a0_in1 = a0;
        v1006_in1 = (__int64)(*(__int64*)((char*)((__int64)(a2_in1))));
        v1007_in1 = (__int64)((__int64)(a0_in1));
    }
    v1008 = (__int64)((__int64)(a0) + (__int64)16);
    *(int*)((char*)(v1006) + 24) += (int)1;
    v1009 = (__int64)(*(__int64*)((char*)(v1008)));
    v1010 = (unsigned int)(*(int*)((char*)(v1006) + 24));
    v1011 = (unsigned int)((unsigned int)0);
    *(int*)((char*)((__int64)&lframe)) = (int)((unsigned int)(a1));
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1006);
    if (v1009 != (__int64)0) {
        v1012 = (unsigned int)(*(int*)((char*)(v1006) + 28));
        v1013 = (unsigned int)((unsigned int)(a1));
        v1014 = (__int64)((__int64)&lframe);
        v1015 = (unsigned int)(v1012 & (unsigned int)16777215);
        v1016 = (unsigned int)(v1015 << (unsigned char)2);
        v1017 = (__int64)(v1016 ^ v1013);
        v1018 = (__int64)(v1017 & (__int64)*(__int64*)((char*)(v1009) + 8));
        v1023 = (__int64)FUN_1421620f0((__int64)(v1008), (__int64)(v1014), (__int64)(v1018));
        if (v1023 >= (__int64)0) {
            v1032 = (__int64)(v1023 + v1023);
            v1011 = (__int64)(*(__int64*)((char*)(v1009) + (v1032)*8 + 24));
            goto L142192ed6;
        }
    }
    v1033 = (__int64)(*(__int64*)((char*)(v1007) + 24));
    if (v1033 != (__int64)0) {
        v1034 = (__int64)(*(__int64*)((char*)(v1033) + 128));
        v1011 = (__int64)(*(__int64*)(424 + (char*)(v1034)));
        L142192ed6:;
    }
    
    v1035 = (unsigned int)(v1010 + (unsigned int)(-1));
    *(int*)((char*)(v1006) + 24) = (int)(v1035);
    if (v1035 == (unsigned int)0) {
        v1036 = (__int64)(v1006);
        FUN_1421aca00((__int64)(v1036), (int)((int)(v1035)));
    }
    v1053 = (__int64)(v1011);
    return (__int64)(v1053);
}
}   // namespace f4m_142192e50

// @f4 0x142192f10
namespace f4m_142192f10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x1a8];
    void* m1a8; // +0x1a8
};


void* FUN_142192f10(Object* apArg1)
{
    return apArg1->m28->m80->m1a8;
}
}   // namespace f4m_142192f10

// @f4 0x142192f30
namespace f4m_142192f30 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class Namespace;

class XMLElement {
public:
    virtual void unkVirtual();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    Namespace* Ns;

    virtual const Namespace& GetNamespace() const;
};

// src: PC_PDB_2019 0x142192f30
const Namespace& XMLElement::GetNamespace() const {
    return *Ns;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142192f30

// @f4 0x142192f40
namespace f4m_142192f40 {
struct Record_142192f40
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 value;
};
unsigned __int64 FUN_142192f40(const Record_142192f40* record)
{
    return record->value;
}
}   // namespace f4m_142192f40

// @f4 0x142192f50
namespace f4m_142192f50 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_142192f70(void*, void*);

void* FUN_142192f50(Object* apArg1, void* apArg2)
{
    FUN_142192f70(&apArg1->m40, apArg2);
    return apArg2;
}
}   // namespace f4m_142192f50

// @f4 0x142192f70
namespace f4m_142192f70 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142192f70
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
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
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
public:
    static inline UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const UByte* data = (const UByte*) data_in;
        UPInt        h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }
    UPInt operator()(const C& data) const
    {
        unsigned char*  p = (unsigned char*) &data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    template<class K>
    const C* GetAlt(const K& key) const
    {
        SPInt   index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
    UPInt GetSize() const
    {
        return pTable == 0 ? 0 : (UPInt)pTable->EntryCount;
    }
private:
    template<class K>
    SPInt findIndexAlt(const K& key) const
    {
        if (pTable == 0)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }
    template<class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const
    {
        UPInt           index = hashValue;
        const Entry*    e     = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        while(1)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            {
                return index;
            }
            index = e->NextInChain;
            if (index == (UPInt)-1)
                break;
            e = &E(index);
        }
        return -1;
    }
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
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
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;
    template<class K>
    bool operator == (const K& src) const   { return (First == src); }
    template<class K>
    static UPInt CalcHash(const K& data)   { return HashF()(data); }
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return HashNode<C,U,HashF>::CalcHash(data); }
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
    bool    IsEmpty() const            { return NextInChain == -2;  }
    UPInt   GetCachedHash(UPInt maskValue) const  { (maskValue); return HashValue; }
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
public:
    Container   mHash;
public:
    bool    Get(const C& key, U* pvalue) const
    {
        const HashNode* p = mHash.GetAlt(key);
        if (p)
        {
            if (pvalue)
                *pvalue = p->Second;
            return true;
        }
        return false;
    }
    inline UPInt   GetSize() const              { return mHash.GetSize(); }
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
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashDH
    : public Hash<C, U, HashF, AllocatorDH<C, SID>, HashNode, Entry,
                HashSetDH<HashNode, typename HashNode::NodeHashF,
                    typename HashNode::NodeAltHashF, SID, Entry> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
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
template <typename T>
class Pickable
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
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
namespace Abc
{
    typedef SInt32 SInd;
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
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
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
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
	typedef AbsoluteIndex SelfType;
    explicit AbsoluteIndex(SPInt ind)
    : Index(ind)
    {
    }
public:
    bool operator <(UPInt other)
    {
        return Index < 0 ? true : (UPInt)Index < other;
    }
    SelfType operator +(UPInt v)
    {
        return SelfType(Index + v);
    }
public:
    UInt32 Get() const
    {
        return static_cast<UInt32>(Index);
    }
    bool IsValid() const
    {
        return Index >= 0;
    }
protected:
    SPInt Index;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class TraitInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
};
class Class : public Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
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
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
class SparseArray
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
private:
    UPInt GetValueHLowInd() const
    {
        return ValueHLowInd;
    }
    UPInt GetValueHHighInd() const
    {
        return ValueHHighInd;
    }
private:
    typedef HashDH<UPInt, Value> ValueHashDH;
    UPInt           Length;
    UPInt           ValueHLowInd;
    UPInt           ValueHHighInd;
    const Value     DefaultValue;
    ValueArrayDH    ValueA;
    ValueHashDH     ValueH;
};
}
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
namespace Impl
{
AbsoluteIndex SparseArray::GetNextArrayIndex(AbsoluteIndex ind) const
{
    if (!ind.IsValid())
    {
        if (ValueA.GetSize() > 0)
            return AbsoluteIndex(0);
        else if (ValueH.GetSize() > 0)
            return AbsoluteIndex(GetValueHLowInd());
    }
    else
    {
        if (ind < ValueA.GetSize())
        {
            if (ind.Get() == ValueA.GetSize() - 1)
            {
                if (ValueH.GetSize() > 0)
                    return AbsoluteIndex(GetValueHLowInd());
            }
            else
                return ind + 1;
        } if (ind.Get() >= GetValueHLowInd() && ind.Get() <= GetValueHHighInd())
        {
            for (UPInt i = ind.Get() + 1; i <= GetValueHHighInd(); ++i)
            {
                if (ValueH.Get(i, 0))
                    return AbsoluteIndex(i);
            }
        }
    }
    return AbsoluteIndex(-1);
}
}
}}}
}   // namespace f4m_142192f70
