// src/f4staging/f4blk_1420a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1420a8000
namespace f4m_1420a8000 {
struct Inner_1420a8000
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
};

struct Outer_1420a8000
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Inner_1420a8000* inner;   
};

void FUN_1420a8000(Outer_1420a8000* obj)
{
    obj->inner->unk80();
}
}   // namespace f4m_1420a8000

// @f4 0x1420a8010
namespace f4m_1420a8010 {
// src: PC_PDB_2019 0x1420a8010
//
// Returns the number of arguments this thunk accepts.

namespace Scaleform {
    namespace GFx {
        namespace AS3 {
            struct ThunkInfo {
                void* Method;                // +0x00
                const void** ArgType;        // +0x08
                const char* Name;            // +0x10
                const char* NamespaceName;   // +0x18
                unsigned __int64 NsKind : 4;      // +0x20
                unsigned __int64 CodeType_ : 2;
                unsigned __int64 MinArgNum_ : 3;
                unsigned __int64 MaxArgNum_ : 12;
                unsigned __int64 Ellipsis_ : 1;
                unsigned __int64 DefArgNum_ : 10;
                const void* DefArgValue;     // +0x28

                unsigned __int64 GetMaxArgNum() const;
            };
        }
    }
}

unsigned __int64 Scaleform::GFx::AS3::ThunkInfo::GetMaxArgNum() const
{
    return MaxArgNum_;
}
}   // namespace f4m_1420a8010

// @f4 0x1420a8020
namespace f4m_1420a8020 {
struct Obj_1420a8020
{
    char pad[32];
    int f;
};

int FUN_1420a8020(Obj_1420a8020* p)
{
    return p->f;
}
}   // namespace f4m_1420a8020

// @f4 0x1420a8030
namespace f4m_1420a8030 {
namespace Scaleform { namespace GFx { namespace AS3 {
class UserDefinedFunction { public: virtual unsigned long GetMaxParamNum() const; };
// src: PC_PDB_2019 0x1420a8030
unsigned long UserDefinedFunction::GetMaxParamNum() const { return 4095; }
} } }
}   // namespace f4m_1420a8030

// @f4 0x1420a8040
namespace f4m_1420a8040 {
struct Obj_1420a8040
{
    char pad[28];
    int f;
};

int FUN_1420a8040(Obj_1420a8040* p)
{
    return p->f;
}
}   // namespace f4m_1420a8040

// @f4 0x1420a8050
namespace f4m_1420a8050 {
// src: PC_PDB_2019 0x1420a8050
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Traits {
public:
    unsigned int GetMemSize() const;
};
}
}
}

unsigned int Scaleform::GFx::AS3::Traits::GetMemSize() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x68);
}
}   // namespace f4m_1420a8050

// @f4 0x1420a8560
namespace f4m_1420a8560 {
// Stand-in for the object whose word at offset 0x40 this accessor reads.
struct AccessorTarget {
    uint64_t unk00; // +0x00
    uint64_t unk08; // +0x08
    uint64_t unk10; // +0x10
    uint64_t unk18; // +0x18
    uint64_t unk20; // +0x20
    uint64_t unk28; // +0x28
    uint64_t unk30; // +0x30
    uint64_t unk38; // +0x38
    uint64_t unk40; // +0x40
};

uint64_t FUN_1420a8560(AccessorTarget* self) {
    return self->unk40;
}
}   // namespace f4m_1420a8560

// @f4 0x1420a8570
namespace f4m_1420a8570 {
// Getter returning the qword field at offset 0x30 of the object.
struct TargetObj {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2C;
    uint64_t unk30;
};

uint64_t FUN_1420a8570(TargetObj* p) { return p->unk30; }
}   // namespace f4m_1420a8570

// @f4 0x1420a8580
namespace f4m_1420a8580 {
struct Object;

struct Object
{
    uint8_t pad0[0x1e0];
    unsigned char m1e0; // +0x1e0
};


void* FUN_1420a8580(Object* apArg1)
{
    return &apArg1->m1e0;
}
}   // namespace f4m_1420a8580

// @f4 0x1420a8590
namespace f4m_1420a8590 {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* FUN_1420a8590(Object* object)
{
    return &object->unk08;
}
}   // namespace f4m_1420a8590

// @f4 0x1420a85a0
namespace f4m_1420a85a0 {
// src: PC_PDB_2019 0x1420a85a0

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {

class TraitInfo {
public:
    class MetaInfo { public:
        long info;
    };

    unsigned char kind;      // 0
    long name_ind;           // 4
    long SlotId;             // 8
    long Ind;                // 12
    long default_value_lo;   // 16
    long default_value_hi;   // 20
    MetaInfo meta_info;      // 24

    MetaInfo const& GetMetaInfo() const;
};

TraitInfo::MetaInfo const& TraitInfo::GetMetaInfo() const
{
    return meta_info;
}

} // namespace Abc
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420a85a0

// @f4 0x1420a85b0
namespace f4m_1420a85b0 {
struct Object;

struct Object
{
    uint8_t pad0[0xf8];
    unsigned char mf8; // +0xf8
};


void* FUN_1420a85b0(Object* apArg1)
{
    return &apArg1->mf8;
}
}   // namespace f4m_1420a85b0

// @f4 0x1420a85c0
namespace f4m_1420a85c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x98];
    Object2* m98; // +0x98
};

struct Object2
{
    uint8_t pad0[0xf8];
    unsigned char mf8; // +0xf8
};


void* FUN_1420a85c0(Object* apArg1)
{
    return &apArg1->m98->mf8;
}
}   // namespace f4m_1420a85c0

// @f4 0x1420a8820
namespace f4m_1420a8820 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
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
};


void FUN_1420a8820(Object* apArg1)
{
    apArg1->m28->vf7();
}
}   // namespace f4m_1420a8820

// @f4 0x1420a8830
namespace f4m_1420a8830 {
struct HeapPageLookup_1420a8830;

struct HeapRegion_1420a8830 {
    uint8_t unk00[0x20];
    HeapPageLookup_1420a8830* lookup;  
};

struct HeapPageLookup_1420a8830 {
    uint8_t unk00[0x28];
    void* slots[1];                    
};

struct HeapSlotOwner_1420a8830 {
    uint8_t unk00[0x98];
    float value;                       
};

float FUN_1420a8830(void* block)
{
    uintptr_t address = (uintptr_t)block;
    HeapRegion_1420a8830* region = (HeapRegion_1420a8830*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner_1420a8830* owner = (HeapSlotOwner_1420a8830*)region->lookup->slots[(uint32_t)index];
    return owner->value;
}
}   // namespace f4m_1420a8830

// @f4 0x1420a8870
namespace f4m_1420a8870 {
namespace Scaleform {
namespace GFx {

class ASString {
public:
    void* pNode;
};

class MouseState {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    unsigned int CursorType;
    unsigned int uiUnknown44;
    void* pUnknown48;

    unsigned int GetCursorType() const { return CursorType; }
};

class MovieImpl {
public:
    enum {
        GFX_MAX_MICE_SUPPORTED = 1,
        MouseStateOffset = 0x21D0
    };

    // The mouse states sit at +0x21D0, past members not modelled here.
    MouseState* GetMouseState(unsigned int mouseIndex) {
        if (mouseIndex >= GFX_MAX_MICE_SUPPORTED) {
            return 0;
        }
        return reinterpret_cast<MouseState*>(reinterpret_cast<char*>(this) + MouseStateOffset) + mouseIndex;
    }
};

class ASMovieRootBase {
public:
    virtual ~ASMovieRootBase();

    MovieImpl* GetMovieImpl() const { return pMovieImpl; }

    int RefCount;
    MovieImpl* pMovieImpl;
};

namespace AS3 {

class MovieRoot : public ASMovieRootBase {
public:
    void GetMouseCursorType(ASString& result, unsigned long mouseIndex);

protected:
    void GetMouseCursorTypeString(ASString& result, unsigned int cursorType) const;
};

// src: PC_PDB_2019 0x1420a8870
void MovieRoot::GetMouseCursorType(ASString& result, unsigned long mouseIndex) {
    GetMouseCursorTypeString(result, GetMovieImpl()->GetMouseState(mouseIndex)->GetCursorType());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420a8870

// @f4 0x1420a8a70
namespace f4m_1420a8a70 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {

struct Multiname
{
    uint8_t unknown000[0x10];
};

struct File
{
    uint8_t unknown000[0xb0];
    Multiname* multinames;
};

}

struct VMAbcFile
{
    uint8_t unknown000[0x98];
    Abc::File* file;
};

Abc::Multiname const& FUN_1420a8a70(const VMAbcFile* object, uint64_t index)
{
    return object->file->multinames[index];
}

}
}
}
}   // namespace f4m_1420a8a70

// @f4 0x1420a8a90
namespace f4m_1420a8a90 {
// src: PC_PDB_2019 0x1420a8a90

typedef unsigned long long UPInt;
typedef long long SPInt;

namespace Scaleform {

template<class T, int SID> struct AllocatorGH {};
struct ArrayDefaultPolicy { UPInt Capacity; };

template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;
    UPInt Size;
    SizePolicy Policy;
    void ResizeNoConstruct(const void* pheap, UPInt newSize);
    void PushBack(const T& val) {
        ResizeNoConstruct(this, Size + 1);
        T* p = Data + Size - 1;
        if (p)
            *p = val;
    }
};

namespace GFx { namespace AS3 {

namespace Instances { namespace fl { class Namespace; } }

template<class T>
class SPtr {
public:
    T* pObject;
    SPtr() : pObject(0) {}
    SPtr(const SPtr& o) : pObject(o.pObject) {
        if (pObject) {
            unsigned int* r = (unsigned int*)((char*)pObject + 0x20);
            *r = (*r + 1) & 0x8fbfffff;
        }
    }
    SPtr& operator=(const SPtr& o) {
        pObject = o.pObject;
        if (pObject) {
            unsigned int* r = (unsigned int*)((char*)pObject + 0x20);
            *r = (*r + 1) & 0x8fbfffff;
        }
        return *this;
    }
};

struct TableType { UPInt EntryCount; UPInt SizeMask; };
struct Key {
    void* Name;
    SPtr<const Instances::fl::Namespace> pNs;
};
struct HashNode { Key First; void* Second; };
struct Entry {
    SPInt NextInChain;
    UPInt HashValue;
    HashNode Val;
    bool IsEmpty() const { return NextInChain == (SPInt)-2; }
};

struct MultinameHashBase {
    TableType* pTable;
    const Entry& E(SPInt idx) const { return ((const Entry*)(pTable + 1))[idx]; }

    struct ConstIterator {
        const MultinameHashBase* pHash;
        SPInt Index;
        const Key* operator->() const { return &pHash->E(Index).Val.First; }
        bool IsEnd() const {
            return (pHash == 0) || (pHash->pTable == 0) ||
                   (Index > (SPInt)pHash->pTable->SizeMask);
        }
        void operator++() {
            if (Index <= (SPInt)pHash->pTable->SizeMask) {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }
        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const MultinameHashBase* h, SPInt i) : pHash(h), Index(i) {}
    };
    struct Iterator : ConstIterator {
        Iterator(const MultinameHashBase* h, SPInt i) : ConstIterator(h, i) {}
    };
    Iterator Begin() {
        if (!pTable) return Iterator(0, 0);
        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty()) i0++;
        return Iterator(this, i0);
    }
    ConstIterator Begin() const { return const_cast<MultinameHashBase*>(this)->Begin(); }
};

typedef SPtr<const Instances::fl::Namespace> NsPtr;
typedef ArrayDataBase<NsPtr, AllocatorGH<NsPtr, 2>, ArrayDefaultPolicy> NsArrayData;

void FUN_1420a8a90(const MultinameHashBase* self, NsArrayData* multinames)
{
    MultinameHashBase::ConstIterator it = self->Begin();
    while (!it.IsEnd())
    {
        const NsPtr& ns = it->pNs;
        multinames->PushBack(ns);
        ++it;
    }
}

} } }
}   // namespace f4m_1420a8a90

// @f4 0x1420a8bc0
namespace f4m_1420a8bc0 {
struct Holder_1420a8bc0 {
    void* unk00;                    
    void* unk08;                    
    void* unk10;                    
    void* unk18;                    
    void* unk20;                    
    void* unk28;                    
    void* unk30;                    
    void* unk38;                    
    Holder_1420a8bc0** children;    
    uint64_t count;                 
};

void FUN_1420a8a90(void* state);

void FUN_1420a8bc0(Holder_1420a8bc0* holder, void* context)
{
    FUN_1420a8a90(&holder->unk30);

    for (uint64_t i = 0; i < holder->count; ++i)
    {
        FUN_1420a8bc0(holder->children[i], context);
    }
}
}   // namespace f4m_1420a8bc0

// @f4 0x1420a8c20
namespace f4m_1420a8c20 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_1421e6210(void*, void*);

void* FUN_1420a8c20(Object* apArg1, void* apArg2)
{
    FUN_1421e6210(apArg1->m18, apArg2);
    return apArg2;
}
}   // namespace f4m_1420a8c20

// @f4 0x1420a8c40
namespace f4m_1420a8c40 {
// virtual Scaleform::GFx::ASString Scaleform::GFx::AS3::InstanceTraits::CTraits::GetName() const
// src: PC_PDB_2019 0x1420a8c40
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad[0x18];
    int RefCount;
    void AddRef() { ++RefCount; }
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASStringNode* pNode;
};

class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long stringFlags);
    ASString CreateConstString(const char* pstr) { return ASString(CreateConstStringNode(pstr, strlen(pstr), 0)); }
};

namespace AS3 {

struct TypeInfo
{
    void* pad[2];
    const char* Name;
};

struct ClassInfo
{
    const TypeInfo* Type;
    const char* GetName() const { return Type->Name; }
};

class StringManagerRef
{
public:
    char pad[0x208];
    ASStringManager* pManager;
};

class VM
{
public:
    char pad[0x10];
    StringManagerRef* StringManager;
    ASStringManager& GetStringManager() const { return *StringManager->pManager; }
};

namespace InstanceTraits {

class CTraits
{
public:
    virtual ASString GetName() const;
    char pad[0x78];
    VM* pVM;
    char pad2[0xd0 - 0x88];
    const ClassInfo* CI;
};

// src: PC_PDB_2019 0x1420a8c40
ASString CTraits::GetName() const
{
    return pVM->GetStringManager().CreateConstString(CI->GetName());
}

}}}}
}   // namespace f4m_1420a8c40

// @f4 0x1420a8d30
namespace f4m_1420a8d30 {
extern void FUN_1421b0770(uint64_t, uint64_t);

uint64_t * FUN_1420a8d30(int64_t argument1,uint64_t *argument2,int64_t argument3)
{
  uint8_t buffer18 [16];

  FUN_1421b0770((uint64_t)(*(int64_t *)(argument3 + 0x40) + (uint64_t)*(uint32_t *)(argument1 + 8) * 8), (uint64_t)(buffer18));
  *argument2 = (*(uint64_t *)&buffer18[0]);
  argument2[1] = *(uint64_t *)&buffer18[8];
  return argument2;
}
}   // namespace f4m_1420a8d30

// @f4 0x1420a8d70
namespace f4m_1420a8d70 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};


void* FUN_1420a8d70(Object* apArg1, void* apArg2)
{
    apArg1->m28->vf4(apArg2);
    return apArg2;
}
}   // namespace f4m_1420a8d70

// @f4 0x1420a8d90
namespace f4m_1420a8d90 {
int64_t * FUN_1420a8d90(int64_t argument1,int64_t *argument2)
{
  int *value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1 + 0xd0);
  *argument2 = value2;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  return argument2;
}
}   // namespace f4m_1420a8d90

// @f4 0x1420a8db0
namespace f4m_1420a8db0 {
struct Source_1420a8db0 {
    int32_t unk00;
    int32_t index;
};

struct Table_1420a8db0 {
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
    uint64_t base;
};

uint64_t FUN_1420a8db0(Source_1420a8db0* source, Table_1420a8db0* table)
{
    return (uint64_t)source->index * 16 + table->base;
}
}   // namespace f4m_1420a8db0

// @f4 0x1420a8dc0
namespace f4m_1420a8dc0 {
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
    virtual void vf4(void*);
};


void* FUN_1420a8dc0(Object* apArg1, void* apArg2)
{
    apArg1->mc8->vf4(apArg2);
    return apArg2;
}
}   // namespace f4m_1420a8dc0

// @f4 0x1420a8e60
namespace f4m_1420a8e60 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1420a8e60();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1420a8e60()
{
    return form;
}
}   // namespace f4m_1420a8e60

// @f4 0x1420a8e70
namespace f4m_1420a8e70 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {

class NamespaceInfo
{
public:
    uint64_t unknown000;
};

class ConstPool
{
public:
    uint8_t unknown000[0x58];
    NamespaceInfo* namespaces;
    uint8_t unknown060[0x40];
    NamespaceInfo unknown0a0;
};

class Multiname
{
public:
    int32_t Ind;
    int32_t NextIndex;
    int32_t NameIndex;
    uint32_t Kind;

    NamespaceInfo const& FUN_1420a8e70(ConstPool const& cp) const;
};

} } } }

using namespace Scaleform::GFx::AS3::Abc;

NamespaceInfo const& Multiname::FUN_1420a8e70(ConstPool const& cp) const
{
    int64_t index = Ind;
    if (index == 0)
    {
        return cp.unknown0a0;
    }
    int64_t offset = index + index * 2;
    return cp.namespaces[offset];
}
}   // namespace f4m_1420a8e70

// @f4 0x1420a8e90
namespace f4m_1420a8e90 {
// Object read by the getter below; only the accessed field is known.
// Fields are named placeholders at their offsets.
class Unk141c1a190 {
public:
    void* FUN_1420a8e90();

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
};

static_assert(offsetof(Unk141c1a190, unk48) == 0x48, "field offset");

// Returns the pointer stored at offset 0x48.
void* Unk141c1a190::FUN_1420a8e90()
{
    return unk48;
}
}   // namespace f4m_1420a8e90

// @f4 0x1420a8ea0
namespace f4m_1420a8ea0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1420a8ea0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1420a8ea0()
{
    return form;
}
}   // namespace f4m_1420a8ea0

// @f4 0x1420a8eb0
namespace f4m_1420a8eb0 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420a8eb0(Object* apArg1)
{
    return apArg1->mc8;
}
}   // namespace f4m_1420a8eb0

// @f4 0x1420a8ec0
namespace f4m_1420a8ec0 {
// FUN_1420a8ec0: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1420a8ec0(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1420a8ec0

// @f4 0x1420a8ed0
namespace f4m_1420a8ed0 {
// FUN_1420a8ed0: reads a 32-bit value at the object's first field and
// returns it.
int FUN_1420a8ed0(int* self)
{
    return *self;
}
}   // namespace f4m_1420a8ed0

// @f4 0x1420a8ee0
namespace f4m_1420a8ee0 {
// src: PC_PDB_2019 0x1420a8ee0

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                // One namespace set of the constants pool.
                class NamespaceSetInfo
                {
                public:
                    const unsigned char* Data;
                };

                // The constants pool of one ABC block: the namespace set block starts at 0x70.
                class ConstPool
                {
                public:
                    const NamespaceSetInfo& GetNamespaceSet(unsigned __int64 ind) const;

                private:
                    uint8_t m_reserved[0x70];
                    const NamespaceSetInfo* const_ns_set;
                };

                // src: PC_PDB_2019 0x1420a8ee0
                const NamespaceSetInfo& ConstPool::GetNamespaceSet(unsigned __int64 ind) const
                {
                    return const_ns_set[ind];
                }
            }
        }
    }
}
}   // namespace f4m_1420a8ee0

// @f4 0x1420a8ef0
namespace f4m_1420a8ef0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1420a8ef0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1420a8ef0()
{
    return form;
}
}   // namespace f4m_1420a8ef0

// @f4 0x1420a8f00
namespace f4m_1420a8f00 {
// FUN_1420a8f00: reads a 32-bit value at the object's first field and
// returns it.
int FUN_1420a8f00(int* self)
{
    return *self;
}
}   // namespace f4m_1420a8f00

// @f4 0x1420a8f10
namespace f4m_1420a8f10 {
struct Holder_1420a8f10 {
    int32_t index;      
};

struct Container_1420a8f10 {
    uint8_t unk00[0x70];
    void** items;       
};

void** FUN_1420a8f10(Holder_1420a8f10* holder, Container_1420a8f10* container)
{
    return container->items + holder->index;
}
}   // namespace f4m_1420a8f10

// @f4 0x1420a8f20
namespace f4m_1420a8f20 {
uint64_t FUN_1420a8f20(int64_t argument1)
{
  return *(uint64_t *)
          (*(int64_t *)
            (*(int64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x20) + 0x28) + 0x28) + 0x1e0) +
          200);
}
}   // namespace f4m_1420a8f20

// @f4 0x1420a8f40
namespace f4m_1420a8f40 {
struct Obj_1420a8f40
{
    char pad[40];
    char f;
    void* FUN_1420a8f40();
};

void* Obj_1420a8f40::FUN_1420a8f40()
{
    return &f;
}
}   // namespace f4m_1420a8f40

// @f4 0x1420a8f50
namespace f4m_1420a8f50 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class SlotInfo
{
public:
    enum BindingType
    {
        BT_Data = 0x0,
        BT_Method = 0xC,
        BT_Getter = 0xD,
        BT_MethodAndGetter = 0xE
    };
};

class Traits
{
public:
    static SlotInfo::BindingType GetNewBT(SlotInfo::BindingType bt, SlotInfo::BindingType new_bt);
};

// src: PC_PDB_2019 0x1420a8f50
SlotInfo::BindingType Traits::GetNewBT(SlotInfo::BindingType bt, SlotInfo::BindingType new_bt)
{
    if ((bt == SlotInfo::BT_Method && new_bt == SlotInfo::BT_Getter) ||
        (bt == SlotInfo::BT_Getter && new_bt == SlotInfo::BT_Method))
        return SlotInfo::BT_MethodAndGetter;
    return bt;
}
}
}
}
}   // namespace f4m_1420a8f50
