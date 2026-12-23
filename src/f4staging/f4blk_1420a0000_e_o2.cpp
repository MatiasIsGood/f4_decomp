// src/f4staging/f4blk_1420a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420ae0e0
namespace f4m_1420ae0e0 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1420ae0e0()
{
    return 1;
}
}   // namespace f4m_1420ae0e0

// @f4 0x1420ae0f0
namespace f4m_1420ae0f0 {
struct Obj_1420ae0f0
{
    char pad[8];
    unsigned short f;
    unsigned short FUN_1420ae0f0();
};

unsigned short Obj_1420ae0f0::FUN_1420ae0f0()
{
    return f;
}
}   // namespace f4m_1420ae0f0

// @f4 0x1420ae100
namespace f4m_1420ae100 {
// src: PC_PDB_2019 0x1420ae100
// Scaleform::GFx::AS3::Abc::TraitInfo::GetType() const
// Returns the low nibble of the trait kind field (offset 0).
int FUN_1420ae100(const unsigned char* kind)
{
    return *kind & 0xf;
}
}   // namespace f4m_1420ae100

// @f4 0x1420ae110
namespace f4m_1420ae110 {
struct Node1420ae110_1420ae110 {
    uint8_t flags;                 
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint32_t unk04;
    uint32_t unk08;
    int32_t index;                 
};

struct Context1420ae110_1420ae110 {
    uint8_t unk00[0xb0];
    void* arrayBase;               
    uint8_t unk_b8[0x128 - 0xb8];
    void** table;                  
};

struct Entry1420ae110_1420ae110 {
    uint8_t unk00[0x24];
    int32_t index;                 
};

void* FUN_1420ae110(Node1420ae110_1420ae110* node, Context1420ae110_1420ae110* context)
{
    uint32_t kind = node->flags & 0xf;
    if (kind != 0 && kind != 6)
    {
        Entry1420ae110_1420ae110* entry = (Entry1420ae110_1420ae110*)context->table[node->index];
        return (uint8_t*)context->arrayBase + (int64_t)entry->index * 16;
    }
    return (uint8_t*)context->arrayBase + (int64_t)node->index * 16;
}
}   // namespace f4m_1420ae110

// @f4 0x1420ae150
namespace f4m_1420ae150 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * FUN_1420ae150();
};

// FUN_1420ae150: returns the pointer stored at offset 0x20 of the object.
void * Object20::FUN_1420ae150()
{
    return this->unk20;
}
}   // namespace f4m_1420ae150

// @f4 0x1420ae160
namespace f4m_1420ae160 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {

// Constant pool of an ABC file; only the unsigned-int table is used here.
class ConstPool
{
public:
    unsigned long GetUInt(unsigned __int64 ind) const;

    unsigned long        DoubleCount;
    const unsigned char* Doubles;
    long*                ConstIntData;
    unsigned __int64     ConstIntSize;
    unsigned __int64     ConstIntPolicy;
    unsigned long*       ConstUIntData;
};

// src: PC_PDB_2019 0x1420ae160
// Returns entry ind of the unsigned-int constant table.
unsigned long ConstPool::GetUInt(unsigned __int64 ind) const
{
    return ConstUIntData[ind];
}

} } } }
}   // namespace f4m_1420ae160

// @f4 0x1420ae170
namespace f4m_1420ae170 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x28];
    Object5* m28; // +0x28
};

struct Object5
{
    uint8_t pad0[0x208];
    Object6* m208; // +0x208
};

struct Object6
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420ae170(Object* apArg1)
{
    return apArg1->m0->m20->m28->m28->m208->mc8;
}
}   // namespace f4m_1420ae170

// @f4 0x1420ae190
namespace f4m_1420ae190 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x208];
    Object5* m208; // +0x208
};

struct Object5
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420ae190(Object* apArg1)
{
    return apArg1->m20->m28->m28->m208->mc8;
}
}   // namespace f4m_1420ae190

// @f4 0x1420ae1b0
namespace f4m_1420ae1b0 {
// src: PC_PDB_2019 0x1420ae1b0

namespace Scaleform
{
namespace Render
{
template <typename T>
class Matrix2x4;

class TextureManager;

// The image interface the delegate forwards to. Its full virtual order is not
// described by the shared headers; only the slot this forwarder reaches is named.
class ImageBase
{
public:
    virtual void reserved00();
    virtual void reserved01();
    virtual void reserved02();
    virtual void reserved03();
    virtual void reserved04();
    virtual void reserved05();
    virtual void reserved06();
    virtual void reserved07();
    virtual void reserved08();
    virtual void reserved09();
    virtual void reserved10();
    virtual void reserved11();
    virtual void reserved12();
    virtual void reserved13();
    virtual void reserved14();
    virtual void reserved15();
    virtual void reserved16();
    virtual void reserved17();
    virtual void reserved18();
    virtual void reserved19();
    virtual void reserved20();
    virtual void reserved21();

    virtual void GetUVNormMatrix(Matrix2x4<float>* mat, TextureManager* manager);
};

class ImageDelegate
{
public:
    virtual void GetUVNormMatrix(Matrix2x4<float>* mat, TextureManager* manager);

private:
    unsigned char m_delegateState[0x20];
    ImageBase* m_image;
};
}
}

void Scaleform::Render::ImageDelegate::GetUVNormMatrix(Matrix2x4<float>* mat, TextureManager* manager)
{
    m_image->GetUVNormMatrix(mat, manager);
}
}   // namespace f4m_1420ae1b0

// @f4 0x1420ae1c0
namespace f4m_1420ae1c0 {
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
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
};


void FUN_1420ae1c0(Object* apArg1)
{
    apArg1->m28->vf23();
}
}   // namespace f4m_1420ae1c0

// @f4 0x1420ae1d0
namespace f4m_1420ae1d0 {
extern int DAT_146577d08;
extern int DAT_146577d28;
extern void* DAT_146577d10;
void FUN_142936bcc(void (*)());
void FUN_142c01110();

void* FUN_1420ae1d0()
{
    if ((DAT_146577d28 & 1) == 0)
    {
        DAT_146577d28 = DAT_146577d28 | 1;
        DAT_146577d08 = 0;
        DAT_146577d10 = 0;
        FUN_142936bcc(FUN_142c01110);
    }
    return &DAT_146577d08;
}
}   // namespace f4m_1420ae1d0

// @f4 0x1420ae250
namespace f4m_1420ae250 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* FUN_1420ae250(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x24);
    return apArg2;
}
}   // namespace f4m_1420ae250

// @f4 0x1420ae270
namespace f4m_1420ae270 {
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
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
};


void FUN_1420ae270(Object* apArg1)
{
    apArg1->m28->vf12();
}
}   // namespace f4m_1420ae270

// @f4 0x1420ae280
namespace f4m_1420ae280 {
struct Node
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x38];
    Node* node;
};

uint64_t FUN_1420ae280(Object* object)
{
    Node* node = object->node;
    if (node != nullptr)
        return node->unknown008;
    return 0;
}
}   // namespace f4m_1420ae280

// @f4 0x1420ae290
namespace f4m_1420ae290 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


void* FUN_1420ae290(void* apArg1, Object* apArg2)
{
    if (apArg2 != 0)
    {
        if (apArg2->m38 != 0)
        {
            return apArg2->m38->m8;
        }
    }
    return 0;
}
}   // namespace f4m_1420ae290

// @f4 0x1420ae590
namespace f4m_1420ae590 {
// src: PC_PDB_2019 0x1420ae590
namespace Scaleform { namespace GFx { namespace AS3 {
typedef unsigned int U32; typedef unsigned __int64 U64;
class Value {
public:
  U32 Flags; U64 Bonus; struct VU { U64 v[2]; } value;
  __forceinline bool IsWeakRef() const { return (Flags >> 9) & 1; }
  __forceinline void AddRef() const {
    int k = (int)(Flags & 0x1f);
    if ((int)k <= 9) return;
    if (IsWeakRef()) { ++*(int*)Bonus; return; }
    switch (k) {
    case 10: ++*(int*)((char*)value.v[0] + 0x18); break;
    case 11: case 12: case 13: case 14: case 15: { int* p=(int*)value.v[0]; if(p) p[8]=(p[8]+1)&0x8fbfffff; break; }
    case 16: case 17: { int* p=(int*)value.v[1]; if(p) p[8]=(p[8]+1)&0x8fbfffff; break; }
    }
  }
  Value() {}
};
class AbsoluteIndex { public: __int64 Index; };
class VTable { public: void* pTraits; Value* VTMethods_data; Value GetValue(AbsoluteIndex ind) const; };
Value VTable::GetValue(AbsoluteIndex ind) const {
  Value* m = VTMethods_data + (U32)ind.Index;
  U32 flags = m->Flags;
  U32 type = flags & 0x1f;
  Value result;
  if (type == 6) {
    void* traits = pTraits;
    result.Flags = 7; result.Bonus = 0; result.value.v[1] = (U64)traits;
    *(U32*)&result.value.v[0] = (U32)ind.Index;
  } else {
    Value* d = &result;
    d->Flags = m->Flags;
    d->Bonus = m->Bonus;
    d->value.v[0] = m->value.v[0];
    d->value.v[1] = m->value.v[1];
    m->AddRef();
  }
  return result;
}
}}}
}   // namespace f4m_1420ae590

// @f4 0x1420ae640
namespace f4m_1420ae640 {
struct Table_1420ae640
{
    uint8_t unk00[0xb0];
    uint64_t base;   
};

uint64_t FUN_1420ae640(Table_1420ae640* self, uint32_t index)
{
    return (uint64_t)index * 32 + self->base;
}
}   // namespace f4m_1420ae640

// @f4 0x1420ae650
namespace f4m_1420ae650 {
// src: PC_PDB_2019 0x1420ae650
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace TR
{

// The set the state's value arrays are merged from.
enum MergeSet
{
    MERGE_SET_0,
    MERGE_SET_1,
    MERGE_SET_2
};

// One inline value array of the state.
struct ValueArray
{
    unsigned char m_data[0x20]; // 0x00
};

class State
{
public:
    ValueArray const& GetValueArray(MergeSet ms) const;

private:
    unsigned char unknown_00[0x18]; // 0x00
    ValueArray m_arrayA;            // 0x18
    ValueArray m_arrayB;            // 0x38
    ValueArray m_arrayC;            // 0x58
};

// Picks the array the merge set names.
ValueArray const& State::GetValueArray(MergeSet ms) const
{
    ValueArray const* pArray = 0;
    switch (ms)
    {
    case MERGE_SET_0:
        pArray = &m_arrayB;
        break;
    case MERGE_SET_1:
        pArray = &m_arrayC;
        break;
    case MERGE_SET_2:
        pArray = &m_arrayA;
        break;
    }
    return *pArray;
}

} // namespace TR
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420ae650

// @f4 0x1420ae670
namespace f4m_1420ae670 {
// src: PC_PDB_2019 0x1420ae670
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace TR
{

// The set the state's value arrays are merged from.
enum MergeSet
{
    MERGE_SET_0,
    MERGE_SET_1,
    MERGE_SET_2
};

// One inline value array of the state.
struct ValueArray
{
    unsigned char m_data[0x20]; // 0x00
};

class State
{
public:
    ValueArray const& FUN_1420ae670(MergeSet ms) const;

private:
    unsigned char unknown_00[0x18]; // 0x00
    ValueArray m_arrayA;            // 0x18
    ValueArray m_arrayB;            // 0x38
    ValueArray m_arrayC;            // 0x58
};

// Picks the array the merge set names.
ValueArray const& State::FUN_1420ae670(MergeSet ms) const
{
    ValueArray const* pArray = 0;
    switch (ms)
    {
    case MERGE_SET_0:
        pArray = &m_arrayB;
        break;
    case MERGE_SET_1:
        pArray = &m_arrayC;
        break;
    case MERGE_SET_2:
        pArray = &m_arrayA;
        break;
    }
    return *pArray;
}

} // namespace TR
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420ae670

// @f4 0x1420ae690
namespace f4m_1420ae690 {
// src: PC_PDB_2019 0x1420ae690
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
namespace MetadataInfo {
class Item {
public:
    long GetValueInd() const;
};
}
}
}
}
}

long Scaleform::GFx::AS3::Abc::MetadataInfo::Item::GetValueInd() const
{
    return *reinterpret_cast<const long*>(reinterpret_cast<const char*>(this) + 0x4);
}
}   // namespace f4m_1420ae690

// @f4 0x1420ae6a0
namespace f4m_1420ae6a0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class SlotInfo
{
public:
    long GetValueInd() const;

private:
    long ReadOnly : 2;
    long DontEnum : 2;
    long DontDelete : 2;
    long Internal : 2;
    long CppBinding : 2;
    long BindType : 5;
    long ValueInd : 17;
    long Padding01;
    void* pNs;
    void* CTraits;
    void* File;
    const void* TI;
};

// src: PC_PDB_2019 0x1420ae6a0
long SlotInfo::GetValueInd() const
{
    return ValueInd;
}

} } }
}   // namespace f4m_1420ae6a0

// @f4 0x1420ae6b0
namespace f4m_1420ae6b0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Traits;

class Value {
public:
    unsigned int Flags;
    unsigned int pad04;
    void* VWeak;
    Traits* VTraits;

    enum KindType {
        kUndefined = 0,
        kClass = 8,
        kFunction = 9
    };

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
};

class VM {
public:
    char pad00[0x1D0];
    Traits* pTraitsA; // +0x1D0
    Traits* pTraitsB; // +0x1D8
    char pad1E0[0x90];
    Traits* pTraitsUndefined; // +0x270

    Traits& GetValueTraits(const Value& v) const;
};

struct VMHolder2 {
    char pad00[0x28];
    VM* pVM;
};

struct VMHolder1 {
    char pad00[0x28];
    VMHolder2* pH2;
};

struct Holder0 {
    char pad00[0x20];
    VMHolder1* pH1;

    VM* GetVM() const { return pH1->pH2->pVM; }
};

class Helper_1420ae6b0 {
public:
    Holder0* pH0;

    Traits* GetTraits(const Value& v) const;
};

Traits* Helper_1420ae6b0::GetTraits(const Value& v) const {
    Holder0* h = pH0;
    Traits* tr;
    switch (v.GetKind()) {
    case Value::kUndefined:
        tr = h->GetVM()->pTraitsUndefined;
        break;
    case Value::kClass:
        tr = v.VTraits;
        break;
    case Value::kFunction:
        tr = v.VTraits;
        break;
    default:
        tr = &h->GetVM()->GetValueTraits(v);
        break;
    }
    if (tr) {
        VM* vm = h->GetVM();
        if (tr == vm->pTraitsA)
            return vm->pTraitsB;
    }
    return tr;
}

}
}
}
}   // namespace f4m_1420ae6b0

// @f4 0x1420ae730
namespace f4m_1420ae730 {
// src: PC_PDB_2019 0x1420ae730
// Scaleform::GFx::AS3::Tracer::GetValueTraits

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Traits;
class VM;
class MethodInfo;

class CallFrame
{
public:
    unsigned char pad_00[0x28];   // +0x00
    MethodInfo* pMI;              // +0x28
    unsigned char pad_30[0x10];   // +0x30
    Traits* pSuperTraits;         // +0x40
};

class MethodInfo
{
public:
    unsigned char pad_00[0x28];   // +0x00
    VM* pVM;                      // +0x28
};

class Value
{
public:
    unsigned int Flags;           // +0x00
    unsigned char pad_04[0x0C];   // +0x04
    void* pValue;                 // +0x10
};

class VM
{
public:
    unsigned char pad_000[0x1D0]; // +0x000
    Traits* pObjectTraits;        // +0x1D0
    Traits* pClassTraits;         // +0x1D8
    unsigned char pad_1E0[0x270 - 0x1E0];
    Traits* pDefaultTraits;       // +0x270

    Traits& FUN_1420ae7f0(const Value& v) const;
};

class Traits
{
public:
    unsigned char pad_00[0x90];   // +0x00
    Traits* pParent;              // +0x90
};

class Tracer
{
public:
    unsigned char pad_00[0x20];   // +0x00
    const CallFrame& CF;          // +0x20

    const Traits* GetValueTraits(const Value& v, bool super_tr) const;
};

const Traits* Tracer::GetValueTraits(const Value& v, bool super_tr) const
{
    const Traits* pTraits;

    if (super_tr)
    {
        pTraits = CF.pSuperTraits;
        if (pTraits)
            goto done;
    }

    int iType = v.Flags & 0x1F;
    switch (iType)
    {
    case 0:
        pTraits = CF.pMI->pVM->pDefaultTraits;
        break;
    case 8:
        pTraits = (const Traits*)v.pValue;
        break;
    case 9:
        pTraits = (const Traits*)v.pValue;
        break;
    default:
        pTraits = &CF.pMI->pVM->FUN_1420ae7f0(v);
        break;
    }

    if (pTraits && pTraits == CF.pMI->pVM->pObjectTraits)
        pTraits = CF.pMI->pVM->pClassTraits;

done:
    if (super_tr && pTraits)
        return pTraits->pParent;

    return pTraits;
}

}
}
}
}   // namespace f4m_1420ae730

// @f4 0x1420ae7f0
namespace f4m_1420ae7f0 {
struct Target_1420ae7f0
{
    uint8_t unk00[0x28];      
    void* unk28;              
    uint8_t unk30[0x98];      
    void* unkC8;              
    void* unkD0;              
    uint8_t unkD8[0x10];      
    void* unkE8;              
};

struct Context_1420ae7f0
{
    uint8_t unk000[0x1d8];              
    Target_1420ae7f0* slot0;            
    Target_1420ae7f0* slot1;            
    Target_1420ae7f0* slot2;            
    Target_1420ae7f0* slot3;            
    Target_1420ae7f0* slot4;            
    Target_1420ae7f0* slot5;            
    Target_1420ae7f0* slot6;            
    Target_1420ae7f0* slot7;            
    uint8_t unk218[0x58];               
    void* unk270;                       
};

struct TargetSpec_1420ae7f0
{
    uint32_t type;                      
    uint8_t unk04[0x0c];                
    Target_1420ae7f0* target;           
};

void* FUN_1420ae7f0(Context_1420ae7f0* context, TargetSpec_1420ae7f0* spec)
{
    int type = (int)(spec->type & 0x1f);

    switch (type)
    {
    case 1:
        return context->slot3->unkC8;
    case 2:
        return context->slot5->unkC8;
    case 3:
        return context->slot6->unkC8;
    case 4:
        return context->slot4->unkC8;
    case 10:
        if (spec->target != 0)
            return context->slot7->unkC8;
        return context->slot0->unkC8;
    case 11:
        return context->slot1->unkC8;
    case 12:
    case 13:
    case 14:
    case 15:
        if ((type >= 12 && type <= 15) || type == 10)
        {
            if (spec->target == 0)
                return context->slot0->unkC8;
        }
        return spec->target->unk28;
    case 5:
        return context->slot2->unkD0;
    case 7:
        return context->slot2->unkE8;
    case 9:
        return spec->target;
    case 16:
        return context->slot2->unkD0;
    case 17:
        return context->slot2->unkE8;
    case 8:
        return spec->target;
    default:
        return context->unk270;
    }
}
}   // namespace f4m_1420ae7f0

// @f4 0x1420ae920
namespace f4m_1420ae920 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class GASRefCountBase {
public:
    uint8_t pad00[0x20];
    uint32_t refCount;
};

class Value {
public:
    struct VU {
        uint64_t first;
        uint64_t second;
    };

    uint32_t Flags;
    uint8_t pad04[4];
    uint64_t Bonus;
    VU value;
};

class STPtr {
public:
    GASRefCountBase* pObject;
    void GetValueUnsafe(Value& v);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" void FUN_1420d0df0(Scaleform::GFx::AS3::Value* value);
extern "C" void FUN_142180fa0(Scaleform::GFx::AS3::Value* value, void* object);
extern "C" void FUN_142180fd0(Scaleform::GFx::AS3::Value* value, void* object);

// src: PC_PDB_2019 0x1420ae920
void Scaleform::GFx::AS3::STPtr::GetValueUnsafe(Scaleform::GFx::AS3::Value& v)
{
    STPtr* self = this;
    if (self->pObject == nullptr)
        goto setNull;

    uint64_t objectBits = (uint64_t)self->pObject & 0xfffffffffffffff8ui64;
    uint32_t kind = (uint32_t)self->pObject & 6U;

    Scaleform::GFx::AS3::Value::VU spare;
    spare.first = objectBits;

    switch (kind) {
    case 0:
        v.Flags &= 0xffffffecU;
        v.Flags |= 0xcU;
        break;
    case 2:
        v.Flags &= 0xffffffedU;
        v.Flags |= 0xdU;
        break;
    case 4:
        FUN_142180fa0(&v, (void*)objectBits);
        return;
    case 6:
        FUN_142180fd0(&v, (void*)objectBits);
        return;
    default:
        goto setNull;
    }

    v.value = spare;

    if (objectBits != 0) {
        Scaleform::GFx::AS3::GASRefCountBase* object = (Scaleform::GFx::AS3::GASRefCountBase*)objectBits;
        object->refCount = (object->refCount + 1U) & 0x8fbfffffU;
    }
    return;

setNull:
    FUN_1420d0df0(&v);
}
}   // namespace f4m_1420ae920
