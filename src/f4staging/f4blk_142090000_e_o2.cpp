// src/f4staging/f4blk_142090000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14209e040
namespace f4m_14209e040 {
// Empty stub: returns immediately without touching any state.
void FUN_14209e040() {
}
}   // namespace f4m_14209e040

// @f4 0x14209e050
namespace f4m_14209e050 {
// Empty stub: returns immediately without touching any state.
void FUN_14209e050() {
}
}   // namespace f4m_14209e050

// @f4 0x14209e060
namespace f4m_14209e060 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class RefCountBaseGC328;
class RefCountCollector328;

typedef void (*ForEachChildOp)(RefCountCollector328*, const RefCountBaseGC328**);

class Value
{
public:
    int Flags;
    unsigned char Bonus[8];
    unsigned char value[16];
};

// src: PC_PDB_2019 0x14209e060
void ForEachChild_GC_Internal(RefCountCollector328* prcc, const Value& v, ForEachChildOp op)
{
    int type = v.Flags & 0x1f;
    RefCountCollector328* collector = prcc;

    if (type < 0xb)
        return;

    if (type > 0xf)
    {
        if (type > 0x11)
            return;
        ((unsigned char*)&v)[0x18], ((unsigned char*)&v)[0x19];
        *(unsigned char*)&v = *(unsigned char*)&v;
        const RefCountBaseGC328** ptr = (const RefCountBaseGC328**)((unsigned char*)&v + 0x18);
        if (*ptr == 0)
            return;
        op(collector, ptr);
        return;
    }

    const RefCountBaseGC328** ptr = (const RefCountBaseGC328**)((unsigned char*)&v + 0x10);
    if (*ptr == 0)
        return;

    unsigned int adjusted = (unsigned int)(type - 0xb);
    const RefCountBaseGC328** selected = 0;
    if (adjusted <= 4)
        selected = ptr;
    op(collector, selected);
}

}
}
}
}   // namespace f4m_14209e060

// @f4 0x14209e0b0
namespace f4m_14209e0b0 {
typedef void (*Callback2V)(uint64_t, uint64_t);

void FUN_14209e0b0(int64_t argument1,uint64_t argument2,Callback2V UNRECOVERED_JUMPTABLE)
{
  if (*(int64_t *)(argument1 + 0x28) == 0) {
    return;
  }
                     (*UNRECOVERED_JUMPTABLE)((uint64_t)(argument2), (uint64_t)(argument1 + 0x28));
  return;
}
}   // namespace f4m_14209e0b0

// @f4 0x14209e0d0
namespace f4m_14209e0d0 {
namespace Scaleform {
typedef size_t UPInt;
typedef ptrdiff_t SPInt;
namespace GFx { namespace AS3 {

template<int Stat> class RefCountCollector;
template<int Stat> class RefCountBaseGC;
typedef RefCountCollector<328> Collector;
typedef void (*GcOp)(Collector*, const RefCountBaseGC<328>**);
class Object;

class AbsoluteIndex {
    SPInt Index;
public:
    explicit AbsoluteIndex(SPInt ind) : Index(ind) {}
    bool operator<(UPInt other) { return Index < 0 ? true : static_cast<UPInt>(Index) < other; }
    uint32_t Get() const { return static_cast<uint32_t>(Index); }
};

class SlotInfo {
    uint8_t state[0x28];
public:
    void ForEachChild_GC(Collector* prcc, const Object& obj, GcOp op) const;
};

class Slots {
    struct Pair {
        void* Key;
        SPInt Prev;
        SlotInfo Value;
    };
    UPInt FirstOwnSlotNum;
    const Slots* Parent;
    struct VArrayType {
        Pair* Data;
        UPInt Size, Capacity;
        UPInt GetSize() const { return Size; }
        const Pair& operator[](UPInt index) const { return Data[index]; }
    } VArray;
    void* Set;
public:
    UPInt GetSlotInfoNum() const { return FirstOwnSlotNum + VArray.GetSize(); }
    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const {
        if (ind < FirstOwnSlotNum)
            return Parent->GetSlotInfo(ind);
        return VArray[ind.Get() - FirstOwnSlotNum].Value;
    }
};

class GASRefCountBase { uint8_t state[0x28]; };
class Traits : public GASRefCountBase, public Slots {
public:
    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }
    void ForEachChild_GC_Slot(Collector* prcc, const Object& obj, GcOp op) const;
};

// src: PC_PDB_2019 0x14209e0d0
void Traits::ForEachChild_GC_Slot(Collector* prcc, const Object& obj, GcOp op) const {
    const UPInt size = GetSlotInfoNum();
    for (UPInt i = 0; i < size; ++i) {
        const SlotInfo& si = GetSlotInfo(AbsoluteIndex(i));
        si.ForEachChild_GC(prcc, obj, op);
    }
}
}}}
}   // namespace f4m_14209e0d0

// @f4 0x14209e170
namespace f4m_14209e170 {
struct State_14209e170
{
    uint8_t unk00[0x94];
    uint8_t flag94;
    uint8_t unk95[0x13];
    uint32_t unkA8;
    uint32_t unkAC;
    uint32_t unkB0;
    uint32_t unkB4;
    uint8_t unkB8[0x18];
    uint32_t count;
    uint32_t divisorD4;
    uint32_t divisorD8;
    uint32_t divisorDC;
    uint32_t unkE0;
    uint8_t flagE4;
};
struct CallData_14209e170
{
    void* argument;
    uint32_t f08;
    uint64_t f0c;
    uint64_t f14;
};
extern "C" uint64_t FUN_1420abd90(State_14209e170* object, uint32_t selector);
extern "C" void FUN_14210ebf0(void* argument);
extern "C" void FUN_142085550(State_14209e170* object, uint32_t selector, bool flag, CallData_14209e170* data);
extern "C" void FUN_14210ec90(void* argument);
void FUN_14209e170(State_14209e170* object, void* argument, uint32_t flags)
{
    State_14209e170* state = object;
    if (state->flagE4 > 0)
        return;

    uint64_t result;
    uint32_t mode = 0;
    bool flag = false;
    uint32_t selector = 2;
    uint32_t count = state->count;
    if (count != 0)
    {
        if (count % state->divisorDC == 0)
            mode = 2;
        else if (count % state->divisorD8 == 0)
            mode = 1;

        if (count % state->divisorD4 == 0)
            flag = true;
    }

    uint32_t flagBits = flags & 3;
    if (flagBits != 0)
    {
        state->flag94 |= 0x20;
    }
    else
    {
        flag = false;
        if ((flags & 0x20) == 0)
        {
            if (flags & 0x10)
                selector = 1;
            else
                selector = (flags & 8) ? 0 : mode;
        }
    }

    result = FUN_1420abd90(state, selector);
    if (argument)
        FUN_14210ebf0(argument);

    CallData_14209e170 data;
    data.argument = argument;
    *(uint64_t*)((char*)&data + 0x14) = 0;
    *(uint64_t*)((char*)&data + 0x0c) = 0;
    *(uint32_t*)((char*)&data + 0x08) = 0;
    FUN_142085550(state, selector, flag, &data);

    if (flagBits != 0)
        ++state->count;

    uint32_t oldMax = state->unkB0;
    uint32_t clamped = (uint32_t)result;
    state->unkA8 = 0;
    if ((uint32_t)result < oldMax)
        clamped = oldMax;
    state->unkB4 = (uint32_t)result;
    state->unkB0 = clamped;

    if (state->flag94 & 0x10)
        state->unkE0 = (flags & ~7u) | 8u;

    if (data.argument)
        FUN_14210ec90(data.argument);
}
}   // namespace f4m_14209e170

// @f4 0x14209e2f0
namespace f4m_14209e2f0 {
namespace Scaleform { class AmpStats;
namespace GFx {
class MovieImpl {
public:
    unsigned GetFlags() const { return *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this) + 0x2f84); }   // Flags at +0x2f84 (layout between omitted)
    bool IsCollectDisabled() const { return ((GetFlags() >> 2) & 1) != 0; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    AmpStats* pAdvanceStats;   // 30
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
    void* pRenderContext;      // 88
};
namespace AS3 {
class ASRefCountCollector { public: void ForceCollect(AmpStats* stats, unsigned collectFlags); };
class VM { public: uint64_t unk00, unk08, unk10, unk18; ASRefCountCollector* GC; };
class MovieRoot {
public:
    virtual ~MovieRoot();
    virtual void ForceCollect(unsigned gcFlags);
    uint64_t unk08;
    MovieImpl* pMovieImpl;   // 10
    uint64_t unk18, unk20, unk28, unk30, unk38;
    VM* pAVM;                // 40
};
}
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x14209e2f0
void AS3::MovieRoot::ForceCollect(unsigned gcFlags) {
    unsigned flags;
    switch (gcFlags) {
    case 0: flags = 8; break;
    case 1: flags = 0x10; break;
    case 2: flags = 0x20; break;
    default: flags = 0; break;
    }
    if (!pMovieImpl->pRenderContext || pMovieImpl->IsCollectDisabled())
        flags |= 1;
    pAVM->GC->ForceCollect(pMovieImpl->pAdvanceStats, flags);
}
}   // namespace f4m_14209e2f0

// @f4 0x14209e350
namespace f4m_14209e350 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {
namespace Text {

struct DocView
{
    uint8_t unknown000[0x14b];
    uint8_t flags14b;
};

}
}

namespace GFx {

struct TextField
{
    uint8_t unknown000[0xe0];
    Scaleform::Render::Text::DocView* pDocument;
};

void FUN_14209e350(TextField* const object)
{
    object->pDocument->flags14b |= 2;
}

}
}
}   // namespace f4m_14209e350

// @f4 0x14209e360
namespace f4m_14209e360 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
    class AmpStats;

    namespace GFx
    {
        namespace AS3
        {
            class ASRefCountCollector
            {
            public:
                uint8_t unknown000[0xac];
                uint32_t unknown0ac;
                uint32_t unknown0b0;
                uint8_t unknown0b4[0x14];
                uint32_t unknown0c8;
                uint8_t unknown0cc[0x14];
                uint32_t unknown0e0;
                uint8_t unknown0e4;

                void ForceCollect(AmpStats* stats, unsigned int mode);
            };
        }
    }
}

void FUN_14209e360(Scaleform::GFx::AS3::ASRefCountCollector* object, Scaleform::AmpStats* stats)
{
    if (object->unknown0e4 > 0)
    {
        object->unknown0e0 = 0xau;
    }
    else
    {
        object->ForceCollect(stats, 2u);
        uint32_t value = object->unknown0c8;
        object->unknown0b0 = 0u;
        object->unknown0ac = value;
    }
}
}   // namespace f4m_14209e360

// @f4 0x14209e3b0
namespace f4m_14209e3b0 {
struct TargetObject_14209e3b0 {
    uint8_t unk00[0xac];              
    uint32_t unkac;                   
    uint32_t unkb0;                   
    uint8_t unkb4[0x14];              
    uint32_t unkc8;                   
    uint8_t unkcc[0x14];              
    uint32_t unke0;                   
    uint8_t unke4;                    
};

struct SubObjectA_14209e3b0 {
    uint8_t unk00[0x30];              
    void* arg;                        
};

struct SubObjectB_14209e3b0 {
    uint8_t unk00[0x20];              
    TargetObject_14209e3b0* target;   
};

struct Controller_14209e3b0 {
    uint8_t unk00[0x10];              
    SubObjectA_14209e3b0* subA;       
    uint8_t unk18[0x28];              
    SubObjectB_14209e3b0* subB;       
};

void FUN_14209e170(TargetObject_14209e3b0* target, void* arg, int mode);

void FUN_14209e3b0(Controller_14209e3b0* controller)
{
    void* arg = controller->subA->arg;
    TargetObject_14209e3b0* target = controller->subB->target;

    if (target->unke4 > 0) {
        target->unke0 = 10;
    } else {
        FUN_14209e170(target, arg, 2);
        uint32_t saved = target->unkc8;
        target->unkb0 = 0;
        target->unkac = saved;
    }
}
}   // namespace f4m_14209e3b0

// @f4 0x14209e410
namespace f4m_14209e410 {
struct Owner_14209e410
{
    uint8_t unk000[0x98];              
    uint64_t unk98;                    
    uint64_t unkA0;                    
};

void FUN_142255a20(uint64_t value, uint32_t flags);

void FUN_14209e410(Owner_14209e410* owner)
{
    uint64_t slot = owner->unkA0;
    if (slot == 0) {
        if (owner->unk98 == slot)
            return;
    }
    uint64_t value = slot;
    if (value == 0)
        value = owner->unk98;
    if ((value & 1) != 0)
        --value;
    FUN_142255a20(value, 0);
}
}   // namespace f4m_14209e410

// @f4 0x14209e460
namespace f4m_14209e460 {
struct RefCounted_14209e8d0;
void FUN_1420c6790(RefCounted_14209e8d0*);

struct RefCounted_14209e460
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

struct Holder_14209e460
{
    uint64_t unk00;
    uintptr_t ptr;
    uint64_t unk10;
};

void FUN_14209e460(Holder_14209e460* holder)
{
    uintptr_t value = holder->ptr;
    if (value != 0)
    {
        if (value & 1)
        {
            holder->ptr = value - 1;
        }
        else
        {
            RefCounted_14209e460* object = (RefCounted_14209e460*)value;
            uint32_t count = object->refCount;
            if ((count & 0x3fffff) != 0)
            {
                object->refCount = count - 1;
                FUN_1420c6790((RefCounted_14209e8d0*)object);
            }
        }
        holder->ptr = 0;
    }
    holder->unk10 = 0;
}
}   // namespace f4m_14209e460

// @f4 0x14209e4c0
namespace f4m_14209e4c0 {
struct RefCounted_14209e8d0;
void FUN_1420c6790(RefCounted_14209e8d0*);

struct RefCounted_14209e4c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

struct Holder_14209e4c0
{
    uint64_t unk00;
    uintptr_t ptr;
    uint64_t unk10;
};

void FUN_14209e4c0(Holder_14209e4c0* holder)
{
    uintptr_t value = holder->ptr;
    if (value != 0)
    {
        if (value & 1)
        {
            holder->ptr = value - 1;
        }
        else
        {
            RefCounted_14209e4c0* object = (RefCounted_14209e4c0*)value;
            uint32_t count = object->refCount;
            if ((count & 0x3fffff) != 0)
            {
                object->refCount = count - 1;
                FUN_1420c6790((RefCounted_14209e8d0*)object);
            }
        }
        holder->ptr = 0;
    }
    holder->unk10 = 0;
}
}   // namespace f4m_14209e4c0

// @f4 0x14209e520
namespace f4m_14209e520 {
struct RefCounted_14209e8d0;
void FUN_1420c6790(RefCounted_14209e8d0*);

struct RefCounted_14209e520
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

struct Holder_14209e520
{
    uint64_t unk00;
    uintptr_t ptr;
    uint64_t unk10;
};

void FUN_14209e520(Holder_14209e520* holder)
{
    uintptr_t value = holder->ptr;
    if (value != 0)
    {
        if (value & 1)
        {
            holder->ptr = value - 1;
        }
        else
        {
            RefCounted_14209e520* object = (RefCounted_14209e520*)value;
            uint32_t count = object->refCount;
            if ((count & 0x3fffff) != 0)
            {
                object->refCount = count - 1;
                FUN_1420c6790((RefCounted_14209e8d0*)object);
            }
        }
        holder->ptr = 0;
    }
    holder->unk10 = 0;
}
}   // namespace f4m_14209e520

// @f4 0x14209e580
namespace f4m_14209e580 {
struct LoaderInfo;
struct RefCountBaseGC;

struct AvmDisplayObjContainer
{
    LoaderInfo* loaderInfo;
    LoaderInfo* loaderInfo2;
    uint8_t pad10[0x40];
};

struct AvmSpriteBase
{
    uint8_t pad0[0x20];
};

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class AvmSprite : public AvmDisplayObjContainer, public AvmSpriteBase
{
public:
    virtual void ForceShutdown();
    uint8_t pad50[0x38];
    uint8_t Flags;
    uint8_t pad69[3];
};
}
}
}

void FUN_1420c6790(void*);
void FUN_142255a20(LoaderInfo*, int);

// src: PC_PDB_2019 0x14209e580
void Scaleform::GFx::AS3::AvmSprite::ForceShutdown()
{
    LoaderInfo* value = this->loaderInfo;
    if (value != 0)
    {
        if ((((unsigned __int64)value) & 1) != 0)
        {
            this->loaderInfo = (LoaderInfo*)((uint8_t*)value - 1);
        }
        else
        {
            if ((*(int*)((uint8_t*)value + 0x20) & 0x3fffff) != 0)
            {
                void* object = value;
                *(int*)((uint8_t*)value + 0x20) = *(int*)((uint8_t*)value + 0x20) - 1;
                FUN_1420c6790(object);
            }
        }
        this->loaderInfo = 0;
    }
    LoaderInfo* loader = this->loaderInfo;
    this->loaderInfo2 = 0;
    if (loader != 0)
    {
        if ((((unsigned __int64)loader) & 1) != 0)
        {
            loader = (LoaderInfo*)((uint8_t*)loader - 1);
        }
        FUN_142255a20(loader, 0);
    }
}
}   // namespace f4m_14209e580

// @f4 0x14209e600
namespace f4m_14209e600 {
// Empty stub: returns immediately without touching any state.
void FUN_14209e600() {
}
}   // namespace f4m_14209e600

// @f4 0x14209e610
namespace f4m_14209e610 {
// Empty stub: returns immediately without touching any state.
void FUN_14209e610() {
}
}   // namespace f4m_14209e610

// @f4 0x14209e620
namespace f4m_14209e620 {
namespace Scaleform
{
    class RefCountNTSImpl
    {
    public:
        virtual void Slot00();
        virtual void Slot01();
        virtual void Slot02();
        virtual void Slot03();
        virtual void Slot04();
        virtual void Slot05();
        virtual void Slot06();
        virtual void Slot07();
        virtual void Slot08();
        virtual void Slot09();
        virtual void Slot10();
        virtual void Slot11();
        virtual void Slot12();
        virtual void Slot13();
        virtual void Slot14();
        virtual void Slot15();
        virtual void Slot16();
        virtual void Slot17();
        virtual void Slot18();
        virtual void Slot19();
        virtual void Slot20();
        virtual void Slot21();
        virtual void Slot22();
        virtual void Slot23();
        virtual void Slot24();
        virtual void Slot25();
        virtual void Slot26();
        virtual void Slot27();
        virtual void Slot28();
        virtual void Slot29();
        virtual void Slot30();
        virtual void Slot31();
        virtual void Slot32();
        virtual void Slot33();
        virtual void Slot34();
        virtual void Slot35();
        virtual void Slot36();
        virtual void Slot37();
        virtual void Slot38();
        virtual void Slot39();
        virtual void Slot40();
        virtual void Slot41();
        virtual void Slot42();
        virtual void Slot43();
        virtual void Slot44();
        virtual void Slot45();
        virtual void Slot46();
        virtual void Slot47();
        virtual void Slot48();
        virtual void Slot49();
        virtual void Slot50();
        virtual void Slot51();
        virtual void Slot52();
        virtual void Slot53();
        virtual void Slot54();
        virtual void Slot55();
        virtual void Slot56();
        virtual void Slot57();
        virtual void Slot58();
        virtual void Slot59();
        virtual void ForceShutdown();
        void Release() const;
        void AddRef() { ++RefCount; }
        int RefCount;
    };

    template <class T>
    class Ptr
    {
    public:
        T* pObject;
        Ptr& operator=(T* p)
        {
            if (p) p->AddRef();
            if (pObject) pObject->Release();
            pObject = p;
            return *this;
        }
    };

    namespace GFx
    {
        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:

            void SetDirtyFlag();
        };

        class DisplayList
        {
        public:
            void Clear(DisplayObjectBase* owner);
        };

        class InteractiveObject
        {
        public:
            void RemoveFromPlayList();
        };

        class DisplayObjContainer : public DisplayObjectBase
        {
        public:
            char pad[0xc8];
            DisplayList mDisplayList;
        };
    }
}

namespace Scaleform { namespace GFx { namespace AS3 {

void FUN_142209080(DisplayObjContainer* self);

class Stage : public DisplayObjContainer
{
public:
    virtual void ForceShutdown();
    char pad2[0x110 - sizeof(DisplayObjContainer)];
    Ptr<DisplayObjContainer> pRoot;
    InteractiveObject* FrameCounterObj;
};

}}}

// src: PC_PDB_2019 0x14209e620
void Scaleform::GFx::AS3::Stage::ForceShutdown()
{
    FrameCounterObj->RemoveFromPlayList();
    mDisplayList.Clear(this);
    SetDirtyFlag();
    if (pRoot.pObject) pRoot.pObject->ForceShutdown();
    pRoot = 0;
    FUN_142209080(this);
}
}   // namespace f4m_14209e620

// @f4 0x14209e8d0
namespace f4m_14209e8d0 {
struct RefCounted_14209e8d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;      
};

struct Handle_14209e8d0
{
    uint64_t value;      
    uint64_t unk08;
    uint64_t ptr;        
};

void FUN_1420c6790(RefCounted_14209e8d0* object);

void FUN_14209e8d0(Handle_14209e8d0* handle)
{
    RefCounted_14209e8d0* object = (RefCounted_14209e8d0*)handle->ptr;

    if (object != 0)
    {
        if (((uintptr_t)object & 1) != 0)
        {
            uint64_t* ptrSlot = &handle->ptr;
            uint64_t* valueSlot = &handle->value;
            *ptrSlot = (uintptr_t)object - 1;
            *valueSlot = 0xfffffffffffffffe;
            return;
        }

        if ((object->flags & 0x3fffff) != 0)
        {
            --object->flags;
            FUN_1420c6790(object);
        }
    }

    handle->value = 0xfffffffffffffffe;
}
}   // namespace f4m_14209e8d0

// @f4 0x14209e920
namespace f4m_14209e920 {
struct RefCounted_14209e8d0;

struct RefCounted_14209e920
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;      
};

struct Handle_14209e920
{
    uint64_t value;      
    uint64_t unk08;
    uint64_t ptr;        
};
void FUN_1420c6790(RefCounted_14209e8d0*);

void FUN_14209e920(Handle_14209e920* handle)
{
    RefCounted_14209e920* object = (RefCounted_14209e920*)handle->ptr;

    if (object != 0)
    {
        if (((uintptr_t)object & 1) != 0)
        {
            uint64_t* ptrSlot = &handle->ptr;
            uint64_t* valueSlot = &handle->value;
            *ptrSlot = (uintptr_t)object - 1;
            *valueSlot = 0xfffffffffffffffe;
            return;
        }

        if ((object->flags & 0x3fffff) != 0)
        {
            --object->flags;
            FUN_1420c6790((RefCounted_14209e8d0*)object);
        }
    }

    handle->value = 0xfffffffffffffffe;
}
}   // namespace f4m_14209e920

// @f4 0x14209e970
namespace f4m_14209e970 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned int RefCount;
    void ReleaseNode();
};

class ASString
{
public:
    ASStringNode* pNode;
};

} // namespace GFx

template<class K> class FixedSizeHash {};

template<class V, class H>
struct HashsetCachedEntry
{
    void* NextInChain;
    unsigned __int64 HashValue;
    V Value;
    void Free();
};

} // namespace Scaleform

// src: PC_PDB_2019 0x14209e970
void Scaleform::HashsetCachedEntry<Scaleform::GFx::ASString, Scaleform::FixedSizeHash<Scaleform::GFx::ASString> >::Free()
{
    Scaleform::GFx::ASStringNode* node = Value.pNode;
    if (--node->RefCount == 0)
        node->ReleaseNode();
    NextInChain = (void*)-2;
}
}   // namespace f4m_14209e970

// @f4 0x14209e9a0
namespace f4m_14209e9a0 {
namespace Scaleform {

template <class K> class FixedSizeHash {};

namespace GFx {
namespace AS3 {

template <int N>
class RefCountBaseGC
{
public:
    char pad00[0x20];
    uint32_t RefCount;      // 0x20
private:
    void ReleaseInternal() const throw();
public:
    void Release() const throw()
    {
        if (RefCount & 0x3fffff)
        {
            const_cast<RefCountBaseGC*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
};

namespace InstanceTraits {
class Function : public RefCountBaseGC<328>
{
};
}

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
            else
                p->Release();
        }
    }
    T* pObject;
};

}
}

template <class C, class HashF>
struct HashNode
{
    struct NodeHashF {};
    C First;
    GFx::AS3::SPtr<GFx::AS3::InstanceTraits::Function> Second;
};

template <class C, class H>
class HashsetCachedNodeEntry
{
public:
    void Free() throw();

    int64_t NextInChain;
    uint64_t HashValue;
    C Value;
};

typedef HashNode<uint32_t, FixedSizeHash<uint32_t> > Node_14209e9a0;

// src: PC_PDB_2019 0x14209e9a0
template <class C, class H>
void HashsetCachedNodeEntry<C, H>::Free() throw()
{
    Value.~C();
    NextInChain = -2;
}

template void HashsetCachedNodeEntry<Node_14209e9a0, Node_14209e9a0::NodeHashF>::Free() throw();

}
}   // namespace f4m_14209e9a0

// @f4 0x14209ea00
namespace f4m_14209ea00 {
struct Object;

struct Object
{
    __int64 m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

void FUN_142068ad0(void*);

void FUN_14209ea00(Object* apArg1)
{
    FUN_142068ad0(&apArg1->m10);
    apArg1->m0 = -2;
}
}   // namespace f4m_14209ea00

// @f4 0x14209ea20
namespace f4m_14209ea20 {
struct Object;
struct Object2;

struct Object
{
    __int64 m0;
    uint8_t pad8[0x18];
    Object2* m20;
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20;
};

void FUN_1420c6790(void*);

void FUN_14209ea20(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        if ((((unsigned __int64)apArg1->m20) & 1) != 0)
        {
            apArg1->m20 = (Object2*)((uint8_t*)apArg1->m20 - 1);
            (&apArg1->m0)[0] = -2;
            return;
        }
        if ((apArg1->m20->m20 & 0x3fffff) != 0)
        {
            void* value3 = apArg1->m20;
            apArg1->m20->m20 = apArg1->m20->m20 - 1;
            FUN_1420c6790(value3);
        }
    }
    apArg1->m0 = -2;
}
}   // namespace f4m_14209ea20

// @f4 0x14209ea70
namespace f4m_14209ea70 {
struct RefCounted_14209e8d0;

struct OtherObject_14209ea70
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    int32_t refCount;               
};

struct TaggedObject_14209ea70
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint32_t refCount;              
};

struct Context_14209ea70
{
    int64_t state;                  
    uint64_t unk08;                 
    OtherObject_14209ea70* other;   
    uintptr_t taggedPtr;            
};
void FUN_1420c6790(RefCounted_14209e8d0*);
void FUN_1421aca00(void*);

void FUN_14209ea70(Context_14209ea70* self)
{
    uintptr_t tagged = self->taggedPtr;
    if (tagged != 0)
    {
        if ((tagged & 1) != 0)
        {
            self->taggedPtr = tagged - 1;
        }
        else
        {
            TaggedObject_14209ea70* object = reinterpret_cast<TaggedObject_14209ea70*>(tagged);
            if ((object->refCount & 0x3fffff) != 0)
            {
                --object->refCount;
                FUN_1420c6790((RefCounted_14209e8d0*)object);
            }
        }
    }

    OtherObject_14209ea70* other = self->other;
    if (--other->refCount == 0)
        FUN_1421aca00((void*)other);

    self->state = -2;
}
}   // namespace f4m_14209ea70

// @f4 0x14209eac0
namespace f4m_14209eac0 {
struct RefCounted_14209e8d0;

struct OtherObject_14209eac0
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    int32_t refCount;               
};

struct TaggedObject_14209eac0
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint32_t refCount;              
};

struct Context_14209eac0
{
    int64_t state;                  
    uint64_t unk08;                 
    OtherObject_14209eac0* other;   
    uintptr_t taggedPtr;            
};
void FUN_1420c6790(RefCounted_14209e8d0*);
void FUN_1421aca00(void*);

void FUN_14209eac0(Context_14209eac0* self)
{
    uintptr_t tagged = self->taggedPtr;
    if (tagged != 0)
    {
        if ((tagged & 1) != 0)
        {
            self->taggedPtr = tagged - 1;
        }
        else
        {
            TaggedObject_14209eac0* object = reinterpret_cast<TaggedObject_14209eac0*>(tagged);
            if ((object->refCount & 0x3fffff) != 0)
            {
                --object->refCount;
                FUN_1420c6790((RefCounted_14209e8d0*)object);
            }
        }
    }

    OtherObject_14209eac0* other = self->other;
    if (--other->refCount == 0)
        FUN_1421aca00((void*)other);

    self->state = -2;
}
}   // namespace f4m_14209eac0

// @f4 0x14209eb10
namespace f4m_14209eb10 {
struct Object;
struct Object2;

struct Object
{
    __int64 m0;
    uint8_t pad8[0x10];
    Object2* m18;
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20;
};

void* FUN_1420c6790(void*);

void FUN_14209eb10(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        if ((((unsigned __int64)apArg1->m18) & 1) != 0)
        {
            apArg1->m18 = (Object2*)((uint8_t*)apArg1->m18 - 1);
            (&apArg1->m0)[0] = -2;
            return;
        }
        if ((apArg1->m18->m20 & 0x3fffff) != 0)
        {
            void* value3 = apArg1->m18;
            apArg1->m18->m20 = apArg1->m18->m20 - 1;
            FUN_1420c6790(value3);
        }
    }
    apArg1->m0 = -2;
}
}   // namespace f4m_14209eb10

// @f4 0x14209eb60
namespace f4m_14209eb60 {
void FUN_1421aca00(void* ptr);

struct Handle_14209eb60
{
    uint64_t unk00;
    struct Block_14209eb60* block;
};

struct Block_14209eb60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

void FUN_14209eb60(Handle_14209eb60* handle)
{
    Block_14209eb60* block = handle->block;
    if (block != 0 && --block->refCount == 0)
        FUN_1421aca00(block);
    handle->unk00 = 0xfffffffffffffffe;
}
}   // namespace f4m_14209eb60

// @f4 0x14209ebb0
namespace f4m_14209ebb0 {
struct Object;

struct Object
{
    __int64 m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

void FUN_142128e20(void*);

void FUN_14209ebb0(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        FUN_142128e20(apArg1->m10);
    }
    apArg1->m0 = -2;
}
}   // namespace f4m_14209ebb0

// @f4 0x14209ebe0
namespace f4m_14209ebe0 {
void FUN_1421aca00(void* ptr);

struct Handle_14209ebe0
{
    uint64_t unk00;
    struct Block_14209ebe0* block;
};

struct Block_14209ebe0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

void FUN_14209ebe0(Handle_14209ebe0* handle)
{
    Block_14209ebe0* block = handle->block;
    if (block != 0 && --block->refCount == 0)
        FUN_1421aca00(block);
    handle->unk00 = 0xfffffffffffffffe;
}
}   // namespace f4m_14209ebe0

// @f4 0x14209ec10
namespace f4m_14209ec10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    uint8_t unknown000[0x18];
    uint32_t refCount;
    void ReleaseNode();
};

}}

struct Object
{
    int64_t NextInChain;
    Scaleform::GFx::ASStringNode* Value;
    uint8_t unknown010[0x8];
};

void FUN_14209ec10(Object* object)
{
    Scaleform::GFx::ASStringNode* node = object->Value;
    if (--node->refCount == 0)
        node->ReleaseNode();
    object->NextInChain = -2;
}
}   // namespace f4m_14209ec10

// @f4 0x14209ec40
namespace f4m_14209ec40 {
struct Object;

struct Object
{
    __int64 m0; // +0x0
    unsigned char m8; // +0x8
};

void FUN_142068c40(void*);

void FUN_14209ec40(Object* apArg1)
{
    FUN_142068c40(&apArg1->m8);
    apArg1->m0 = -2;
}
}   // namespace f4m_14209ec40

// @f4 0x14209ecd0
namespace f4m_14209ecd0 {
struct Object;

struct Object
{
    virtual void vf0(void*, void (*)());
    virtual void vf1(int);
};

void FUN_14208fb40();

void FUN_14209ecd0(Object* apArg1, void* apArg2)
{
    apArg1->vf0(apArg2, FUN_14208fb40);
    apArg1->vf1(1);
}
}   // namespace f4m_14209ecd0

// @f4 0x14209ef80
namespace f4m_14209ef80 {
// Empty stub: returns immediately without touching any state.
void FUN_14209ef80() {
}
}   // namespace f4m_14209ef80
