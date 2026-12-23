// src/f4staging/f4blk_142210000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142218050
namespace f4m_142218050 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed42d0[];
void FUN_142166e80(void*);

void* FUN_142218050(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed42d0;
    return apArg1;
}
}   // namespace f4m_142218050

// @f4 0x142218080
namespace f4m_142218080 {
extern uint8_t DAT_142ed4330[];
extern uint8_t DAT_142ed43f8[];
extern void FUN_14205f840(void);

uint64_t * FUN_142218080(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed4330);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142ed43f8);
  return argument1;
}
}   // namespace f4m_142218080

// @f4 0x1422180b0
namespace f4m_1422180b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1130[];
void FUN_142166e80(void*);

void* FUN_1422180b0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed1130;
    return apArg1;
}
}   // namespace f4m_1422180b0

// @f4 0x1422180e0
namespace f4m_1422180e0 {
extern uint8_t DAT_142cadf98[];
extern uint8_t DAT_142ed1190[];
extern void FUN_14205f840(void);

uint64_t * FUN_1422180e0(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed1190);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142cadf98);
  argument1[0xb] = (uint64_t)"textInput";
  return argument1;
}
}   // namespace f4m_1422180e0

// @f4 0x142218120
namespace f4m_142218120 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed10b0[];
void FUN_142166ee0(void*);

void* FUN_142218120(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ed10b0;
    return apArg1;
}
}   // namespace f4m_142218120

// @f4 0x142218150
namespace f4m_142218150 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    Object2* m28;
    uint8_t pad30[0x10];
    void* m40;
    void* m48;
    void* m50;
    int m58;
    unsigned char m5c;
    uint8_t pad5d[0x3];
    void* m60;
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
    Object5* m208;
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18;
};

extern "C" unsigned char DAT_142ed0780[];
extern "C" unsigned char DAT_142ed0ff0[];
void FUN_142166f40(Object*, void*);

Object* FUN_142218150(Object* apArg1, void* apArg2)
{
    FUN_142166f40(apArg1, apArg2);
    apArg1->m0 = DAT_142ed0780;
    void* temp1 = apArg1->m28->m80->m10->m208;
    temp1 = (uint8_t*)temp1 + 0x40;
    apArg1->m40 = temp1;
    ++*(int32_t*)((uint8_t*)temp1 + 0x18);
    apArg1->m48 = 0;
    (&apArg1->m50)[0] = 0;
    apArg1->m5c &= 0xc0;
    apArg1->m58 = 2;
    apArg1->m0 = DAT_142ed0ff0;
    void* temp2 = apArg1->m28->m80->m10->m208;
    temp2 = (uint8_t*)temp2 + 0x40;
    apArg1->m60 = temp2;
    ++*(int32_t*)((uint8_t*)temp2 + 0x18);
    return apArg1;
}
}   // namespace f4m_142218150

// @f4 0x1422181e0
namespace f4m_1422181e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed4540[];
void FUN_142166e80(void*);

void* FUN_1422181e0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed4540;
    return apArg1;
}
}   // namespace f4m_1422181e0

// @f4 0x142218210
namespace f4m_142218210 {
extern uint8_t DAT_142ed45a0[];
extern void FUN_14205f840(void);

uint64_t * FUN_142218210(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed45a0);
  argument1[10] = (uint64_t)"timer";
  argument1[0xb] = (uint64_t)"timerComplete";
  return argument1;
}
}   // namespace f4m_142218210

// @f4 0x142218250
namespace f4m_142218250 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed44c0[];
void FUN_142166ee0(void*);

void* FUN_142218250(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ed44c0;
    return apArg1;
}
}   // namespace f4m_142218250

// @f4 0x142218280
namespace f4m_142218280 {
struct Object_142216d30;

extern const char DAT_142ed0780;
extern const char DAT_142ed4400;
void FUN_142166f40(Object_142216d30*);

struct RefCounted_142218280 {
    uint8_t unk00[0x18];                
    uint32_t refCount;                  
};

struct ObjD_142218280 {
    uint8_t unk00[0x40];                
    RefCounted_142218280 refData;       
};

struct NodeC_142218280 {
    uint8_t unk00[0x208];               
    ObjD_142218280* objD;               
};

struct NodeB_142218280 {
    uint8_t unk00[0x10];                
    NodeC_142218280* nodeC;             
};

struct NodeA_142218280 {
    uint8_t unk00[0x80];                
    NodeB_142218280* nodeB;             
};

struct Context_142218280 {
    const void* vtable;                 
    uint8_t unk08[0x20];                
    NodeA_142218280* nodeA;             
    uint8_t unk30[0x10];                
    RefCounted_142218280* refData;      
    void* unk48;                        
    void* unk50;                        
    uint32_t count;                     
    uint8_t flags;                      
};

Context_142218280* FUN_142218280(Context_142218280* context)
{
    FUN_142166f40((Object_142216d30*)context);
    context->vtable = &DAT_142ed0780;

    NodeC_142218280* nodeC = context->nodeA->nodeB->nodeC;
    RefCounted_142218280* refData = &nodeC->objD->refData;
    context->refData = refData;
    ++refData->refCount;
    context->unk48 = 0;
    (&context->unk50)[0] = 0;
    context->flags &= 0xc0;
    context->count = 2;
    context->vtable = &DAT_142ed4400;
    return context;
}
}   // namespace f4m_142218280

// @f4 0x1422182f0
namespace f4m_1422182f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1ef0[];
void FUN_142166e80(void*);

void* FUN_1422182f0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed1ef0;
    return apArg1;
}
}   // namespace f4m_1422182f0

// @f4 0x142218320
namespace f4m_142218320 {
extern uint8_t DAT_142ed1f50[];
extern void FUN_14205f840(void);

uint64_t * FUN_142218320(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed1f50);
  argument1[10] = (uint64_t)"touchBegin";
  argument1[0xb] = (uint64_t)"touchEnd";
  argument1[0xc] = (uint64_t)"touchMove";
  argument1[0xd] = (uint64_t)"touchOut";
  argument1[0xe] = (uint64_t)"touchOver";
  argument1[0xf] = (uint64_t)"touchRollOut";
  argument1[0x10] = (uint64_t)"touchRollOver";
  argument1[0x11] = (uint64_t)"touchTap";
  return argument1;
}
}   // namespace f4m_142218320

// @f4 0x1422183a0
namespace f4m_1422183a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1e70[];
void FUN_142166ee0(void*);

void* FUN_1422183a0(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ed1e70;
    return apArg1;
}
}   // namespace f4m_1422183a0

// @f4 0x1422183d0
namespace f4m_1422183d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    Object2* m28;
    uint8_t pad30[0x10];
    void* m40;
    void* m48;
    void* m50;
    int m58;
    uint8_t m5c;
    uint8_t pad5d[0x3];
    uint8_t AltKey;
    uint8_t CtrlKey;
    uint8_t ShiftKey;
    uint8_t CommandKey;
    uint8_t ControlKey;
    uint8_t pad65[0x3];
    void* RelatedObj;
    double LocalX;
    double LocalY;
    double SizeX;
    double SizeY;
    double StageX;
    double StageY;
    double Pressure;
    int TouchPointID;
    uint16_t FlagsAC;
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
    Object5* m208;
};

struct Object5
{
    uint8_t pad0[0x40];
    uint8_t m40;
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18;
};

extern unsigned char DAT_142ed0780[];
extern unsigned char DAT_142ed1db0[];
void FUN_142166f40(void*);

void* FUN_1422183d0(Object* apArg1)
{
    FUN_142166f40(apArg1);
    apArg1->m0 = DAT_142ed0780;
    unsigned char* hoist0 = &apArg1->m28->m80->m10->m208->m40;
    (&apArg1->m40)[0] = hoist0;
    ++((Object6*)hoist0)->m18;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    (&apArg1->m5c)[0] &= -0x40;
    apArg1->m0 = DAT_142ed1db0;
    apArg1->m58 = 2;
    (&apArg1->RelatedObj)[0] = 0;
    *(uint32_t*)&apArg1->CtrlKey = 0;
    apArg1->AltKey = 0;
    apArg1->SizeY = 0.0;
    apArg1->SizeX = 0.0;
    apArg1->LocalY = 0.0;
    apArg1->LocalX = 0.0;
    apArg1->StageY = 0.0;
    apArg1->StageX = 0.0;
    *(uint64_t*)&apArg1->Pressure = 0x3ff0000000000000ULL;
    apArg1->TouchPointID = 0;
    apArg1->FlagsAC = 0;
    return apArg1;
}
}   // namespace f4m_1422183d0

// @f4 0x142218480
namespace f4m_142218480 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed23d0[];
void FUN_142166e80(void*);

void* FUN_142218480(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ed23d0;
    return apArg1;
}
}   // namespace f4m_142218480

// @f4 0x1422184b0
namespace f4m_1422184b0 {
extern uint8_t DAT_142ed2430[];
extern void FUN_14205f840(void);

uint64_t * FUN_1422184b0(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed2430);
  argument1[10] = (uint64_t)"gesturePan";
  argument1[0xb] = (uint64_t)"gestureRotate";
  argument1[0xc] = (uint64_t)"gestureSwipe";
  argument1[0xd] = (uint64_t)"gestureZoom";
  return argument1;
}
}   // namespace f4m_1422184b0

// @f4 0x142218500
namespace f4m_142218500 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed2350[];
void FUN_142166ee0(void*);

void* FUN_142218500(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ed2350;
    return apArg1;
}
}   // namespace f4m_142218500

// @f4 0x142218530
namespace f4m_142218530 {
extern uint8_t DAT_142ed2290[];
extern void FUN_142217200(void);

uint64_t * FUN_142218530(uint64_t *argument1)
{
  FUN_142217200();
  argument1[0x15] = 0;
  argument1[0x14] = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed2290);
  argument1[0x13] = 0;
  argument1[0x17] = 0x3ff0000000000000;
  argument1[0x16] = 0x3ff0000000000000;
  argument1[0x12] = 0;
  argument1[0x18] = 0;
  *(uint8_t *)(argument1 + 0x19) = 0;
  return argument1;
}
}   // namespace f4m_142218530

// @f4 0x1422185e0
namespace f4m_1422185e0 {
namespace Scaleform {
struct MemoryHeap {
    virtual void pad00() = 0;
    virtual void pad08() = 0;
    virtual void pad10() = 0;
    virtual void pad18() = 0;
    virtual void pad20() = 0;
    virtual void pad28() = 0;
    virtual void pad30() = 0;
    virtual void pad38() = 0;
    virtual void pad40() = 0;
    virtual void pad48() = 0;
    virtual void pad50() = 0;
    virtual void pad58() = 0;
    virtual void Free(void* ptr) = 0;
};
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kNamespace = 10
    };

    unsigned int Flags;
    unsigned int pad04;
    void* Bonus;
    void* VObj1;
    void* VObj2;

private:
    void ReleaseWeakRef();
    void ReleaseInternal();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef()) ReleaseWeakRef();
            else ReleaseInternal();
        }
    }

    ~Value() { Release(); }
};

struct Elem40 {
    void* Key;
    Value Val;
};

struct ElemArray {
    Elem40* Data;
    unsigned __int64 Size;

    ~ElemArray();
};

ElemArray::~ElemArray() {
    unsigned __int64 n = Size;
    Elem40* p = Data + n - 1;
    for (; n; --n, --p) {
        p->~Elem40();
    }
    DAT_146577eb0->Free(Data);
}

}
}
}
}   // namespace f4m_1422185e0

// @f4 0x142218670
namespace f4m_142218670 {
struct RefCounted_1422190e0;

struct RefObject_142218670
{
    uint64_t unk00;         
    uint64_t unk08;         
    uint64_t unk10;         
    uint64_t unk18;         
    uint32_t refCount;      
};

struct Container_142218670
{
    uint8_t unk000[0x18];   
    uint64_t entries[32];   
};

void FUN_14221dcf0(Container_142218670* self);
void FUN_1420c6790(RefCounted_1422190e0*);

void FUN_142218670(Container_142218670* self)
{
    FUN_14221dcf0(self);

    uint64_t* entry = &self->entries[32];
    for (int i = 0x1f; i >= 0; --i)
    {
        --entry;
        uint64_t value = *entry;
        if (value == 0)
            continue;

        if (value & 1)
        {
            *entry = value - 1;
        }
        else
        {
            RefObject_142218670* object = (RefObject_142218670*)value;
            uint32_t refCount = object->refCount;
            if ((refCount & 0x3fffff) != 0)
            {
                --refCount;
                object->refCount = refCount;
                FUN_1420c6790((RefCounted_1422190e0*)object);
            }
        }
    }
}
}   // namespace f4m_142218670

// @f4 0x1422186d0
namespace f4m_1422186d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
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
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;
void FUN_1422197f0(void*);

void FUN_1422186d0(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        void* value2 = apArg1->m0;
        if (apArg1->m8 != 0)
        {
            Object2* value = apArg1->m0;
            apArg1->m8 = 0;
            FUN_1422197f0(&value->m8);
            FUN_1422197f0(value);
            DAT_146577eb0->vf12(value);
            value2 = value;
        }
        apArg1->m0 = 0;
        apArg1->m8 = 0;
        return;
    }
    apArg1->m8 = 0;
}
}   // namespace f4m_1422186d0

// @f4 0x142218780
namespace f4m_142218780 {
class SysAllocator
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* memory);
};
extern SysAllocator* DAT_146577eb0;

namespace Scaleform { namespace GFx {
struct ASStringNode
{
    void ReleaseNode();
    char pad00[0x18];
    int32_t refCount;
};
} }
typedef Scaleform::GFx::ASStringNode ASStringNode_142218780;

struct ASString_142218780
{
    ~ASString_142218780()
    {
        ASStringNode_142218780* n = node;
        if (--n->refCount == 0)
            n->ReleaseNode();
    }
    ASStringNode_142218780* node;
};

struct Entry_142218780
{
    int64_t nextInChain;
    ASString_142218780 first;
    void* second;

    bool IsEmpty() const { return nextInChain == -2; }
    void Clear()
    {
        first.~ASString_142218780();
        nextInChain = -2;
    }
};

struct Table_142218780
{
    uint64_t entryCount;
    uint64_t sizeMask;
};

struct HashSet_142218780
{
    ~HashSet_142218780();
    Table_142218780* pTable;
    Entry_142218780& E(uint64_t i) { return ((Entry_142218780*)(pTable + 1))[i]; }
};

HashSet_142218780::~HashSet_142218780()
{
    if (pTable)
    {
        for (uint64_t i = 0, n = pTable->sizeMask; i <= n; i++)
        {
            Entry_142218780* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        DAT_146577eb0->Free(pTable);
        pTable = 0;
    }
}
}   // namespace f4m_142218780

// @f4 0x142218a00
namespace f4m_142218a00 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void FUN_142081560(void* dest, RCntPtr* p);
extern "C" void FUN_1420c6790(RCntPtr* p);

void target_142218a00(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        FUN_142081560(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            FUN_1420c6790(q);
        }
    }
}
}   // namespace f4m_142218a00

// @f4 0x142218aa0
namespace f4m_142218aa0 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void FUN_142081560(void* dest, RCntPtr* p);
extern "C" void FUN_1420c6790(RCntPtr* p);

void target_142218aa0(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        FUN_142081560(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            FUN_1420c6790(q);
        }
    }
}
}   // namespace f4m_142218aa0

// @f4 0x142218b50
namespace f4m_142218b50 {
// src: PC_PDB_2019 0x142218b50
// Scaleform AS3 UnboxArgV1<bool, Scaleform::GFx::AS3::Instances::fl_events::Event*>'s destructor: unless the VM is handling an exception, stores the returned bool into
// the result value (kind set, the value union copied whole from a temporary).

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_events
{
class Event;
}
}

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    enum
    {
        kThisKind = 1,
        kKindMask = 0x1f
    };

    struct VU
    {
        bool V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(bool v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    __forceinline ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    ~UnboxArgV1();

    A0 a0;
};

template <>
UnboxArgV1<bool, Scaleform::GFx::AS3::Instances::fl_events::Event*>::~UnboxArgV1()
{
}
}
}
}
}   // namespace f4m_142218b50

// @f4 0x142218b90
namespace f4m_142218b90 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142218b90 : public Traits {
    virtual ~TraitsSub_142218b90();
};

TraitsSub_142218b90::~TraitsSub_142218b90() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142218b90

// @f4 0x142218c20
namespace f4m_142218c20 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142218c20 : public Traits {
    virtual ~TraitsSub_142218c20();
};

TraitsSub_142218c20::~TraitsSub_142218c20() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142218c20

// @f4 0x142218c90
namespace f4m_142218c90 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142218c90 : public Traits {
    virtual ~TraitsSub_142218c90();
};

TraitsSub_142218c90::~TraitsSub_142218c90() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142218c90

// @f4 0x142218d10
namespace f4m_142218d10 {
struct Holder_142218d10
{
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
    uint32_t flags;   
};

void FUN_1420c6b30(uint32_t* field);
void FUN_1420c6890(uint32_t* field);
void FUN_142219050(Holder_142218d10* holder);

void FUN_142218d10(Holder_142218d10* holder)
{
    uint32_t flags = holder->flags;
    if ((int)(flags & 0x1F) > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
            FUN_1420c6b30(&holder->flags);
        else
            FUN_1420c6890(&holder->flags);
    }
    FUN_142219050(holder);
}
}   // namespace f4m_142218d10

// @f4 0x142218d60
namespace f4m_142218d60 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142218d60 : public Traits {
    virtual ~TraitsSub_142218d60();
};

TraitsSub_142218d60::~TraitsSub_142218d60() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142218d60

// @f4 0x142218de0
namespace f4m_142218de0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    Object3* m60; // +0x60
    uint8_t pad68[0x8];
    Object2* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

extern unsigned char DAT_142ed14d0[];
void FUN_1420c6790(void*);
void FUN_1421aca00(void*);
void FUN_142219050(void*);

void FUN_142218de0(Object* apArg1)
{
    apArg1->m0 = DAT_142ed14d0;
    if (apArg1->m70 != 0)
    {
        if ((((unsigned __int64)apArg1->m70) & 1) != 0)
        {
            apArg1->m70 = (Object2*)((uint8_t*)apArg1->m70 - 1);
        }
        else
        {
            if ((apArg1->m70->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m70;
                apArg1->m70->m20 = apArg1->m70->m20 - 1;
                FUN_1420c6790(value2);
            }
        }
    }
    void* value4 = apArg1->m60;
    if (--apArg1->m60->m18 == 0)
    {
        FUN_1421aca00(value4);
    }
    FUN_142219050(apArg1);
}
}   // namespace f4m_142218de0

// @f4 0x142218e40
namespace f4m_142218e40 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142218e40 : public Traits {
    virtual ~TraitsSub_142218e40();
};

TraitsSub_142218e40::~TraitsSub_142218e40() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142218e40

// @f4 0x142218eb0
namespace f4m_142218eb0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142218eb0 : public Traits {
    virtual ~TraitsSub_142218eb0();
};

TraitsSub_142218eb0::~TraitsSub_142218eb0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142218eb0

// @f4 0x142218fa0
namespace f4m_142218fa0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct ErrorEvent;
struct Object2;

struct ErrorEvent
{
    ~ErrorEvent();
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

void FUN_1421aca00(void*);
void FUN_142219050(void*);

// src: PC_PDB_2019 0x142218fa0
ErrorEvent::~ErrorEvent()
{
    void* value = this->m60;
    if (--this->m60->m18 == 0)
    {
        FUN_1421aca00(value);
    }
    FUN_142219050(this);
}
}   // namespace f4m_142218fa0

// @f4 0x142218fd0
namespace f4m_142218fd0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142218fd0 : public Traits {
    virtual ~TraitsSub_142218fd0();
};

TraitsSub_142218fd0::~TraitsSub_142218fd0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142218fd0
