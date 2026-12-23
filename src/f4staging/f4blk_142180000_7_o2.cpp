// src/f4staging/f4blk_142180000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1421870d0
namespace f4m_1421870d0 {
struct Field_1421870d0 {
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
    virtual void* unk180(void* arg2, void* arg3);
};

struct TextHolder_1421870d0 {
    const uint8_t* text;
};

struct NameWrapper_1421870d0 {
    TextHolder_1421870d0* holder;
};

struct Level3_1421870d0 {
    uint8_t unk000[0x1c8];
    void* result;
};

struct Level2_1421870d0 {
    uint8_t unk000[0x80];
    Level3_1421870d0* unk80;
};

struct Owner_1421870d0 {
    uint8_t unk000[0x28];
    Level2_1421870d0* unk28;
    uint8_t unk030[0x18];
    Field_1421870d0* unk48;
};

extern const char* DAT_143866670;

// src: PC_PDB_2019 0x1421870d0
void* FUN_1421870d0(Owner_1421870d0* owner, NameWrapper_1421870d0* wrapper, void* other)
{
    Field_1421870d0* field = owner->unk48;
    if (field != other)
        return field->unk180(wrapper, other);

    TextHolder_1421870d0* holder = wrapper->holder;
    const char* str2 = DAT_143866670;
    const char* str1 = (const char*)holder->text;

    if (strcmp(str1, str2) == 0)
        return owner->unk28->unk80->result;

    return 0;
}
}   // namespace f4m_1421870d0

// @f4 0x142187130
namespace f4m_142187130 {
namespace Scaleform
{
template <class T>
class ArrayLH
{
public:
    T* Data;
    size_t Size;
    size_t Capacity;

    size_t GetSize() const { return Size; }
    const T& operator[](size_t index) const { return Data[index]; }
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
};

class ASConstString
{
public:
    ASStringNode* pNode;

    const char* ToCStr() const { return pNode->pData; }
    bool operator==(const ASConstString& other) const { return pNode == other.pNode; }
    bool operator==(const char* str) const { return strcmp(pNode->pData, str) == 0; }
};

class ASString : public ASConstString
{
};

namespace AS3
{
template <class T>
class SPtr
{
public:
    T* pObject;

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
};

namespace Instances
{
namespace fl
{
class Namespace;
class XML;
}
}

class VM
{
public:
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
    Instances::fl::Namespace* pXMLNamespace;

    Instances::fl::Namespace* GetXMLNamespace() const { return pXMLNamespace; }
};

class Traits
{
public:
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
    VM* pVM;

    VM& GetVM() const { return *pVM; }
};

namespace Instances
{
namespace fl
{
class Namespace
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    ASString Uri;

    const ASString& GetUri() const { return Uri; }
};

class XML
{
public:
    virtual void vfunc00();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void vfunc08();
    virtual void vfunc09();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual void vfunc24();
    virtual void vfunc25();
    virtual void vfunc26();
    virtual void vfunc27();
    virtual void vfunc28();
    virtual void vfunc29();
    virtual void vfunc30();
    virtual void vfunc31();
    virtual void vfunc32();
    virtual void vfunc33();
    virtual void vfunc34();
    virtual void vfunc35();
    virtual void vfunc36();
    virtual void vfunc37();
    virtual void vfunc38();
    virtual void vfunc39();
    virtual void vfunc40();
    virtual void vfunc41();
    virtual void vfunc42();
    virtual void vfunc43();
    virtual void vfunc44();
    virtual void vfunc45();
    virtual void vfunc46();
    virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* lp) const;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Traits* pTraits;
    uint64_t unk30;
    uint64_t unk38;
    ASString Text;
    SPtr<XML> Parent;

    VM& GetVM() const { return pTraits->GetVM(); }
};

class XMLElement : public XML
{
public:
    virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* lp) const;

    SPtr<Namespace> Ns;
    ArrayLH<SPtr<Namespace> > Namespaces;

    const SPtr<Namespace>* FindNamespace(const ASString& uri) const
    {
        for (size_t i = 0; i < Namespaces.GetSize(); ++i)
        {
            if (Namespaces[i]->GetUri() == uri)
            {
                return &Namespaces[i];
            }
        }
        return 0;
    }
};

// src: PC_PDB_2019 0x142187130
Namespace* XMLElement::FindNamespaceByURI(const ASString& uri, XML* lp) const
{
    Namespace* result = 0;
    const SPtr<Namespace>* pNs = FindNamespace(uri);
    if (pNs)
    {
        result = pNs->GetPtr();
    }
    else if (Parent != lp)
    {
        result = Parent->FindNamespaceByURI(uri, lp);
    }
    else if (uri == "xml")
    {
        result = GetVM().GetXMLNamespace();
    }
    return result;
}
}
}
}
}
}
}   // namespace f4m_142187130

// @f4 0x1421871f0
namespace f4m_1421871f0 {
struct NodeVtable_1421871f0 {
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
};

struct Node_1421871f0 : NodeVtable_1421871f0 {
    uint8_t unk08[0x30];                          
    void* unk38;                                  
    Node_1421871f0* unk40;                        
    uint8_t unk48[8];                             
    Node_1421871f0* unk50;                        
    uint8_t unk58[0x128];                         
    virtual void* unk180(void* arg, int flags);   
};

struct Holder_1421871f0 {
    uint8_t unk00[0x40];                          
    Node_1421871f0* node;                         
};

bool FUN_1420b5fe0(Node_1421871f0* node);
bool FUN_1420b5f70(Node_1421871f0* node);

void* FUN_1421871f0(Holder_1421871f0* holder, void** key)
{
    Node_1421871f0* node = holder->node;
    while (node)
    {
        if (FUN_1420b5fe0(node))
            return node->unk180(key, 0);

        if (!FUN_1420b5f70(node))
            continue;

        Node_1421871f0* candidate = node->unk50;
        if (candidate && candidate->unk38 == *key)
            return candidate;

        node = node->unk40;
    }
    return 0;
}
}   // namespace f4m_1421871f0

// @f4 0x142187270
namespace f4m_142187270 {
// src: PC_PDB_2019 0x142187270

typedef unsigned long long UPInt;
typedef unsigned int UInt32;
typedef long long SPInt;

namespace Scaleform { namespace GFx { namespace AS3 {

class Value {
public:
    unsigned int Flags;
    unsigned int Pad;
    unsigned __int64 D0, D1, D2;
};

namespace Impl {

class ArrayFunc {
public:
    virtual ~ArrayFunc() {}
    virtual void operator()(UInt32 ind, const Value& v) = 0;
};

typedef struct { size_t EntryCount; size_t SizeMask; } TableType;

struct HashNode {
    unsigned __int64 First;
    Value Second;
};

struct Entry {
    size_t NextInChain;
    size_t CachedHash;
    HashNode Val;
    bool IsEmpty() const { return NextInChain == (size_t)-2; }
};

class ValueArray {
public:
    Value* Data;
    UPInt Size;
    UPInt Capacity;
    UPInt pad;
    UPInt GetSize() const { return Size; }
    const Value& operator[](UPInt i) const { return Data[i]; }
};

class ValueHash {
public:
    TableType* pTable;
    const Entry& E(SPInt index) const { return ((Entry*)(pTable + 1))[index]; }

    struct ConstIterator {
        const ValueHash* pHash;
        SPInt Index;

        const HashNode* operator->() const { return &pHash->E(Index).Val; }

        bool IsEnd() const {
            return (pHash == NULL) || (pHash->pTable == NULL) ||
                   (Index > (SPInt)pHash->pTable->SizeMask);
        }

        void operator++() {
            if (Index <= (SPInt)pHash->pTable->SizeMask) {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }

        ConstIterator() : pHash(NULL), Index(0) {}
        ConstIterator(const ValueHash* h, SPInt index) : pHash(h), Index(index) {}
    };

    struct Iterator : ConstIterator {
        Iterator(const ValueHash* h, SPInt index) : ConstIterator(h, index) {}
    };

    Iterator Begin() {
        if (pTable == 0)
            return Iterator(NULL, 0);
        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return Iterator(this, i0);
    }
    ConstIterator Begin() const { return const_cast<ValueHash*>(this)->Begin(); }
};

class SparseArray {
    UPInt Length;
    UPInt ValueHLowInd;
    UPInt ValueHHighInd;
    char pad_default[32];
    ValueArray ValueA;
    ValueHash ValueH;
public:
    void ForEach(ArrayFunc& f) const;
};

void SparseArray::ForEach(ArrayFunc& f) const
{
    const UPInt sizeA = ValueA.GetSize();
    for (UInt32 i = 0; i < sizeA; ++i)
        f(i, ValueA[i]);

    ValueHash::ConstIterator it = ValueH.Begin();
    while (!it.IsEnd())
    {
        f(static_cast<UInt32>(it->First), it->Second);
        ++it;
    }
}

}}}}
}   // namespace f4m_142187270

// @f4 0x1421873a0
namespace f4m_1421873a0 {
// src: PC_PDB_2019 0x1421873a0
namespace Scaleform { namespace GFx { namespace AS3 {

class Multiname
{
public:
    char pad[0x10];
    unsigned int Kind;
    bool IsAttr() const { return (Kind & 0x1f) == 10; }
};

namespace Instances { namespace fl {

class XML
{
public:
    bool Matches(const Multiname& prop_name) const;
};

class XMLElement : public XML
{
public:
    class CallBack
    {
    public:
        virtual ~CallBack();
        virtual bool Call(unsigned __int64 pos); // slot 1 (+0x08)
    };
    char pad[0x70];
    XML** AttrsData;                  // +0x70
    unsigned __int64 AttrsSize;       // +0x78

    unsigned long ForEachAttr(const Multiname& prop_name, CallBack& cb);
};

unsigned long XMLElement::ForEachAttr(const Multiname& prop_name, CallBack& cb)
{
    unsigned long res = 0;
    if (prop_name.IsAttr())
    {
        const unsigned __int64 size = AttrsSize;
        for (unsigned __int64 i = 0; i < size; ++i)
        {
            XML* attr = AttrsData[i];
            if (attr->Matches(prop_name))
            {
                ++res;
                if (!cb.Call(i))
                    break;
            }
        }
    }
    return res;
}

} }
} } }
}   // namespace f4m_1421873a0

// @f4 0x142187920
namespace f4m_142187920 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_14209d590(void*, void*, void*);
void FUN_142187c30(void*, void*, void*);

void FUN_142187920(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_14209d590(apArg1, apArg2, apArg3);
    FUN_142187c30(&apArg1->m40, apArg2, apArg3);
}
}   // namespace f4m_142187920

// @f4 0x142187960
namespace f4m_142187960 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_14209d590(void);

void FUN_142187960(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  FUN_14209d590();
  if (*(int64_t *)(argument1 + 0x40) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x40));
  }
  return;
}
}   // namespace f4m_142187960

// @f4 0x1421879a0
namespace f4m_1421879a0 {
// src: PC_PDB_2019 0x1421879a0

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct RefCountBaseGC {};
struct RefCountCollector {};

typedef void (*GCOp)(RefCountCollector*, const RefCountBaseGC**);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;

extern "C" void FUN_14209da80(void* self, RefCountCollector* prcc, GCOp op);

struct Function {
    char reserved[0xd0];
    const RefCountBaseGC* ThunkTraits;
    const RefCountBaseGC* ThunkFunctionTraits;
    const RefCountBaseGC* MethodIndTraits;
    const RefCountBaseGC* VTableTraits;
};

extern "C" void FUN_1421879a0(Function* self, RefCountCollector* prcc, GCOp op)
{
    FUN_14209da80(self, prcc, op);
    if (self->ThunkTraits)
        op(prcc, &self->ThunkTraits);
    if (self->ThunkFunctionTraits)
        op(prcc, &self->ThunkFunctionTraits);
    if (self->MethodIndTraits)
        op(prcc, &self->MethodIndTraits);
    if (self->VTableTraits)
        op(prcc, &self->VTableTraits);
}
}   // namespace f4m_1421879a0

// @f4 0x142187a20
namespace f4m_142187a20 {
struct Object_142187a20
{
    uint8_t unk00[0xf8];        
    void* unkF8;                
    void* unk100;               
};

typedef void (*Callback_142187a20)(void* context, void** field);

void FUN_14209dac0(Object_142187a20* object, void* context, Callback_142187a20 callback);

void FUN_142187a20(Object_142187a20* object, void* context, Callback_142187a20 callback)
{
    FUN_14209dac0(object, context, callback);
    if (object->unkF8 != 0)
        callback(context, &object->unkF8);
    if (object->unk100 != 0)
        callback(context, &object->unk100);
}
}   // namespace f4m_142187a20

// @f4 0x142187a80
namespace f4m_142187a80 {
struct Object;

struct Object
{
    uint8_t pad0[0x48];
    unsigned char m48; // +0x48
};

void FUN_14209d190(void*, void*, void*);
void FUN_14209d590(void*, void*, void*);

void FUN_142187a80(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_14209d590(apArg1, apArg2, apArg3);
    FUN_14209d190(apArg2, &apArg1->m48, apArg3);
}
}   // namespace f4m_142187a80

// @f4 0x142187ac0
namespace f4m_142187ac0 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void FUN_14209d190(void*, void*, void*);
void FUN_14209d590(void*, void*, void*);

void FUN_142187ac0(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_14209d590(apArg1, apArg2, apArg3);
    FUN_14209d190(apArg2, &apArg1->m50, apArg3);
}
}   // namespace f4m_142187ac0

// @f4 0x142187b00
namespace f4m_142187b00 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_14209d590(void);

void FUN_142187b00(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  uint64_t value1;
  uint64_t value2;

  FUN_14209d590();
  value1 = *(uint64_t *)(argument1 + 0xd0);
  value2 = 0;
  if (value1 != 0) {
    do {
      if (*(int64_t *)(*(int64_t *)(argument1 + 200) + value2 * 8) != 0) {
        (*argument3)((uint64_t)(argument2), (uint64_t)(*(int64_t *)(argument1 + 200) + value2 * 8));
      }
      value2 = value2 + 1;
    } while (value2 < value1);
  }
  return;
}
}   // namespace f4m_142187b00

// @f4 0x142187b80
namespace f4m_142187b80 {
struct Node_142187b80
{
    char unk00[0xf0];                
    void* unkF0;                     
};

void FUN_14209d350(Node_142187b80* node);

void FUN_142187b80(Node_142187b80* node, void* arg, void (*callback)(void*, void**))
{
    FUN_14209d350(node);
    void** slot = &node->unkF0;
    if (*slot != 0)
        callback(arg, slot);
}
}   // namespace f4m_142187b80

// @f4 0x142187bc0
namespace f4m_142187bc0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
template <unsigned int N>
class RefCountBaseGC;

template <unsigned int N>
class RefCountCollector;

class Value
{
public:
    unsigned long Flags;                    // +0x00
    unsigned char m_rest[0x1C];             // +0x04
};

void ForEachChild_GC_Internal(RefCountCollector<328>* prcc, const Value& value,
                              void (*callback)(RefCountCollector<328>*, const RefCountBaseGC<328>**));

namespace Instances
{
namespace fl
{
class Namespace
{
public:
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                                 void (*callback)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

    unsigned char m_pad_0008[0x40];         // +0x08
    Value Prefix;                           // +0x48
};

// src: PC_PDB_2019 0x142187bc0
void Namespace::ForEachChild_GC(RefCountCollector<328>* prcc,
                                void (*callback)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const
{
    const unsigned int flags = Prefix.Flags;
    const bool bIsGCObject = ((flags >> 9) & 1) != 0;
    if (static_cast<int>(flags & 0x1F) > 0xA && !bIsGCObject)
        ForEachChild_GC_Internal(prcc, Prefix, callback);
}
}
}
}
}
}
}   // namespace f4m_142187bc0

// @f4 0x142187bf0
namespace f4m_142187bf0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_14209d590(void);

void FUN_142187bf0(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  FUN_14209d590();
  if (*(int64_t *)(argument1 + 0x48) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x48));
  }
  return;
}
}   // namespace f4m_142187bf0

// @f4 0x142187c30
namespace f4m_142187c30 {
// src: PC_PDB_2019 0x142187c30

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N> class RefCountCollector;
template <int N> class RefCountBaseGC;

typedef void (*GCOp)(RefCountCollector<328>*, RefCountBaseGC<328> const**);

struct Value {
    uint32_t flags;
    uint8_t data[28];
};

struct HashNode {
    uint64_t key;
    uint64_t link;
    uint64_t spare;
    Value value;
};

struct HashData {
    void* table;
    uint64_t count;
    HashNode nodes[1];
};

struct Hash {
    HashData* data;
    uint64_t reserved;

    struct Iterator {
        Hash* hash;
        int64_t index;

        Iterator() : hash(0), index(0) {}
        Iterator(const Iterator& other) : hash(other.hash), index(other.index) {}
        bool Valid() const;
        const Value& ValueAt() const;
        void Next();
    };

    Iterator Begin() const;
};

inline Hash::Iterator Hash::Begin() const
{
    Iterator it;
    uint64_t index = 0;
    if (!data) {
        it.hash = 0;
    } else {
        const uint64_t count = data->count;
        const uint8_t* node = (const uint8_t*)data + 0x10;
        do {
            if (*(const uint64_t*)node != (uint64_t)-2)
                break;
            ++index;
            node += 0x38;
        } while (index <= count);
        it.hash = (Hash*)this;
    }
    it.index = (int64_t)index;
    return it;
}

inline bool Hash::Iterator::Valid() const
{
    return hash != 0 && hash->data != 0 && index <= (int64_t)hash->data->count;
}

inline const Value& Hash::Iterator::ValueAt() const
{
    return hash->data->nodes[index].value;
}

inline void Hash::Iterator::Next()
{
    const uint64_t count = hash->data->count;
    if (index > (int64_t)count)
        return;
    ++index;
    if ((uint64_t)index > count)
        return;
    const uint64_t offset = (uint64_t)index * 0x38 + 0x10;
    uint8_t* node = (uint8_t*)hash->data + offset;
    do {
        if (*(uint64_t*)node != (uint64_t)-2)
            break;
        ++index;
        node += 0x38;
    } while ((uint64_t)index <= count);
}

namespace Impl {

class SparseArray {
public:
    uint64_t Length;
    uint64_t ValueHLowInd;
    uint64_t ValueHHighInd;
    Value DefaultValue;
    uint8_t ValueA[32];
    Hash ValueH;

    void ForEachChild_GC(RefCountCollector<328>* prcc, GCOp op) const;
};

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void FUN_14209d190(void* prcc, const void* values, void* op);
void FUN_14209e060(void* prcc, const void* value, void* op);

// src: PC_PDB_2019 0x142187c30
void Scaleform::GFx::AS3::Impl::SparseArray::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    Scaleform::GFx::AS3::GCOp op) const
{
    FUN_14209d190(prcc, ValueA, op);

    Hash::Iterator it;
    it = ValueH.Begin();
    while (it.Valid()) {
        const Value& value = it.ValueAt();
        const uint32_t word = value.flags;
        const int kind = (int)(word & 0x1f);
        const uint8_t shifted = (uint8_t)(word >> 9);
        if (kind > 10 && (shifted & 1) == 0)
            FUN_14209e060(prcc, &value, op);
        it.Next();
    }
}
}   // namespace f4m_142187c30

// @f4 0x142187d40
namespace f4m_142187d40 {
struct Object_142187d40;
struct Object2_142187d40;

struct Object_142187d40
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

struct Object2_142187d40
{
    void* m0; // +0x0
};

void* FUN_14209da80(void*, void*, void*);

void FUN_142187d40(Object_142187d40* apArg1, void* apArg2, void* apArg3)
{
    FUN_14209da80(apArg1, apArg2, apArg3);
    Object2_142187d40* sub = (Object2_142187d40*)&apArg1->md0;
    if (sub->m0 != 0)
    {
        ((void* (*)(void*, Object2_142187d40*))apArg3)(apArg2, sub);
    }
}
}   // namespace f4m_142187d40

// @f4 0x142187d80
namespace f4m_142187d80 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_14209dac0(void*, void*, void*);

void FUN_142187d80(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_14209dac0(apArg1, apArg2, apArg3);
    Object2* sub = (Object2*)&apArg1->md8;
    if (sub->m0 != 0)
    {
        ((void (*)(void*, Object2*))apArg3)(apArg2, sub);
    }
}
}   // namespace f4m_142187d80

// @f4 0x142187dc0
namespace f4m_142187dc0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_14209d590(void);

void FUN_142187dc0(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  FUN_14209d590();
  if (*(int64_t *)(argument1 + 0x48) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x48));
  }
  return;
}
}   // namespace f4m_142187dc0

// @f4 0x142187ec0
namespace f4m_142187ec0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_14209d590(void);

void FUN_142187ec0(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;

  FUN_14209d590();
  if (*(int64_t *)(argument1 + 0x48) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x48));
  }
  if (*(int64_t *)(argument1 + 0x50) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x50));
  }
  value1 = *(uint64_t *)(argument1 + 0x60);
  value2 = 0;
  value3 = 0;
  if (value1 != 0) {
    do {
      if (*(int64_t *)(*(int64_t *)(argument1 + 0x58) + value3 * 8) != 0) {
        (*argument3)((uint64_t)(argument2), (uint64_t)(*(int64_t *)(argument1 + 0x58) + value3 * 8));
      }
      value3 = value3 + 1;
    } while (value3 < value1);
  }
  value1 = *(uint64_t *)(argument1 + 0x78);
  value3 = 0;
  if (value1 != 0) {
    do {
      if (*(int64_t *)(*(int64_t *)(argument1 + 0x70) + value3 * 8) != 0) {
        (*argument3)((uint64_t)(argument2), (uint64_t)(*(int64_t *)(argument1 + 0x70) + value3 * 8));
      }
      value3 = value3 + 1;
    } while (value3 < value1);
  }
  value1 = *(uint64_t *)(argument1 + 0x90);
  if (value1 != 0) {
    do {
      if (*(int64_t *)(*(int64_t *)(argument1 + 0x88) + value2 * 8) != 0) {
        (*argument3)((uint64_t)(argument2), (uint64_t)(*(int64_t *)(argument1 + 0x88) + value2 * 8));
      }
      value2 = value2 + 1;
    } while (value2 < value1);
  }
  return;
}
}   // namespace f4m_142187ec0

// @f4 0x142187fc0
namespace f4m_142187fc0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_14209d590(void);

void FUN_142187fc0(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  uint64_t value1;
  uint64_t value2;

  FUN_14209d590();
  if (*(int64_t *)(argument1 + 0x40) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x40));
  }
  if (*(int64_t *)(argument1 + 0x50) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x50));
  }
  value1 = *(uint64_t *)(argument1 + 0x60);
  value2 = 0;
  if (value1 != 0) {
    do {
      if (*(int64_t *)(*(int64_t *)(argument1 + 0x58) + value2 * 8) != 0) {
        (*argument3)((uint64_t)(argument2), (uint64_t)(*(int64_t *)(argument1 + 0x58) + value2 * 8));
      }
      value2 = value2 + 1;
    } while (value2 < value1);
  }
  return;
}
}   // namespace f4m_142187fc0
