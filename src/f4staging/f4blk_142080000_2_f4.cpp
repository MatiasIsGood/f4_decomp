// src/f4staging/f4blk_142080000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142082630
namespace f4m_142082630 {
// src: PC_PDB_2019 0x142082630 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, base classes, template
// arguments)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, SysAllocPaged*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (member, constructor)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (DestructArray, Free): plain elements on a chosen heap
    template <class Element, int Id>
    struct AllocatorDH_POD
    {
        static void DestructArray(Element*, unsigned __int64) {}
        static void Free(void* memory) { Memory::Free(memory); }
    };

    // src: PDB 1.10.155 (members, constructor, destructor)
    template <class Element, class Store, class Growth>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}
        ~ArrayDataBase()
        {
            Store::DestructArray(Data, Size);
            Store::Free(Data);
        }

        Element* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    // src: PDB 1.10.155 (base, member, constructor)
    template <class Element, class Store, class Growth>
    struct ArrayDataDH : public ArrayDataBase<Element, Store, Growth>
    {
        ArrayDataDH(MemoryHeap* heap) : pHeap(heap) {}

        const MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (member, constructor)
    template <class Contents>
    class ArrayBase
    {
    public:
        ArrayBase(MemoryHeap* heap) : Data(heap) {}

    private:
        Contents Data;
    };

    // src: PDB 1.10.155 (base, constructor)
    template <class Element, int Id = 2, class Growth = ArrayDefaultPolicy>
    class ArrayDH_POD : public ArrayBase<ArrayDataDH<Element, AllocatorDH_POD<Element, Id>, Growth> >
    {
    public:
        explicit ArrayDH_POD(MemoryHeap* heap)
            : ArrayBase<ArrayDataDH<Element, AllocatorDH_POD<Element, Id>, Growth> >(heap)
        {
        }
    };

    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class Element, int Id, class Growth>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        Element& operator[](unsigned __int64 slot) { return Data[slot]; }
        const Element& operator[](unsigned __int64 slot) const { return Data[slot]; }

    private:
        Element* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    namespace GFx
    {
        namespace AS3
        {
            // src: PDB 1.10.155 (member, constructor, Get, the comparison with a count)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 position) : Index(position) {}

                // before the first count positions; a negative index is before every position
                bool operator<(unsigned __int64 count) { return Index < 0 ? true : (unsigned __int64)Index < count; }

                unsigned long Get() const { return static_cast<unsigned long>(Index); }

            private:
                __int64 Index;
            };

            // src: PDB 1.10.155 (members, the binding enumeration, IsCppBinding, GetBindingType): a slot's
            // attributes, binding and value index
            class SlotInfo
            {
            public:
                enum BindingType
                {
                    BT_Unknown = 0,
                    BT_ValueArray = 1,
                    BT_Value = 2,
                    BT_ObjectAS = 3,
                    BT_ObjectCpp = 4,
                    BT_Boolean = 5,
                    BT_Int = 6,
                    BT_UInt = 7,
                    BT_Number = 8,
                    BT_String = 9,
                    BT_ConstChar = 10,
                    BT_Code = 11,
                    BT_Get = 12,
                    BT_Set = 13,
                    BT_GetSet = 14
                };

                bool IsCppBinding() const { return CppBinding != 0; }
                BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                uint8_t unknown008[0x20];
            };

            // src: PDB 1.10.155 (members, Pair with its members, GetSlotInfoNum, GetSlotInfo, GetOwnSlotInfo): the
            // slots of a class, its parent's first
            class Slots
            {
            public:
                struct Pair;

                unsigned __int64 GetSlotInfoNum() const { return FirstOwnSlotNum + VArray.GetSize(); }

                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const;
                SlotInfo& GetOwnSlotInfo(AbsoluteIndex ind);

            private:
                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                uint8_t unknown028[0x8];
            };

            // defined out of the class: the shared headers' own Pair takes the bare name (board L0660)
            struct Slots::Pair
            {
                uint8_t unknown000[0x10];
                SlotInfo Value;
            };

            inline const SlotInfo& Slots::GetSlotInfo(AbsoluteIndex ind) const
            {
                if (ind < FirstOwnSlotNum)
                {
                    return Parent->GetSlotInfo(ind);
                }
                return VArray[ind.Get() - FirstOwnSlotNum].Value;
            }

            inline SlotInfo& Slots::GetOwnSlotInfo(AbsoluteIndex ind)
            {
                return VArray[ind.Get() - FirstOwnSlotNum].Value;
            }

            // src: PDB 1.10.155 (members)
            struct VarInfo
            {
                VarInfo() : _1(0), _4(0), _8(0), _value(0) {}

                unsigned int _1;
                unsigned int _4;
                unsigned int _8;
                unsigned int _value;
            };

            // src: PDB 1.10.155 (function name and parameter): offset rounded up to a power of two
            template <int Alignment>
            inline unsigned int AlignMem(unsigned int offset)
            {
                const unsigned int mask = Alignment - 1;
                return (offset + mask) & ~mask;
            }

            // src: PDB 1.10.155 (member, GetMemoryHeap; size of what precedes it)
            class VM
            {
            public:
                MemoryHeap* GetMemoryHeap() const { return MHeap; }

            private:
                uint8_t unknown000[0x30];
                MemoryHeap* const MHeap;
            };

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

            private:
                uint8_t unknown008[0x18];
                unsigned long RefCount;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (bases, members, GetVM, GetSlotInfo, GetOwnSlotInfo, CalculateMemSize)
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }

                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }

                void CalculateMemSize(unsigned int parent_size);

            protected:
                SlotInfo& GetOwnSlotInfo(AbsoluteIndex ind) { return Slots::GetOwnSlotInfo(ind); }

            private:
                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned int MemSize;
                uint8_t unknown06c[0x14];
                VM* pVM;
            };

            // Lays out the values of the class's own slots after the parent's parent_size bytes: one pool each for
            // the one-, four- and eight-byte values and the full values, every pool but the first aligned to its
            // size (full values to 32 bytes), and gives each slot its offset there. Code slots and C++ bindings
            // take no room.
            void Traits::CalculateMemSize(unsigned int parent_size)
            {
                MemSize = parent_size;

                VM& vm = GetVM();
                ArrayDH_POD<AbsoluteIndex> indices(vm.GetMemoryHeap());
                const unsigned __int64 slotCount = GetSlotInfoNum();

                VarInfo counts;
                for (unsigned __int64 slot = FirstOwnSlotInd.Get(); slot < slotCount; ++slot)
                {
                    const SlotInfo& info = GetSlotInfo(AbsoluteIndex(slot));

                    if (info.IsCppBinding())
                    {
                        continue;
                    }

                    SlotInfo::BindingType binding = info.GetBindingType();
                    switch (binding)
                    {
                    case SlotInfo::BT_Value:
                        ++counts._value;
                        break;
                    case SlotInfo::BT_ObjectAS:
                    case SlotInfo::BT_String:
                        ++counts._8;
                        break;
                    case SlotInfo::BT_Boolean:
                        ++counts._1;
                        break;
                    case SlotInfo::BT_Int:
                        ++counts._4;
                        break;
                    case SlotInfo::BT_UInt:
                        ++counts._4;
                        break;
                    case SlotInfo::BT_Number:
                        ++counts._8;
                        break;
                    case SlotInfo::BT_Code:
                    case SlotInfo::BT_Get:
                    case SlotInfo::BT_Set:
                    case SlotInfo::BT_GetSet:
                        break;
                    default:
                        break;
                    }
                }

                if (counts._1 + counts._4 + counts._8 + counts._value == 0)
                {
                    return;
                }

                VarInfo poolStart;
                poolStart._1 = parent_size;

                poolStart._4 = poolStart._1 + counts._1 * 1;
                if (counts._4 > 0)
                {
                    poolStart._4 = AlignMem<4>(poolStart._4);
                }

                poolStart._8 = poolStart._4 + counts._4 * 4;
                if (counts._8 > 0)
                {
                    poolStart._8 = AlignMem<8>(poolStart._8);
                }

                poolStart._value = poolStart._8 + counts._8 * 8;
                if (counts._value > 0)
                {
                    poolStart._value = AlignMem<32>(poolStart._value);
                }

                MemSize = poolStart._value + counts._value * 32;

                VarInfo nextIndex;
                for (unsigned __int64 slot = FirstOwnSlotInd.Get(); slot < slotCount; ++slot)
                {
                    SlotInfo& info = GetOwnSlotInfo(AbsoluteIndex(slot));

                    if (info.IsCppBinding())
                    {
                        continue;
                    }

                    switch (info.GetBindingType())
                    {
                    case SlotInfo::BT_Boolean:
                        info.ValueInd = poolStart._1 + nextIndex._1++ * 1;
                        break;
                    case SlotInfo::BT_Int:
                    case SlotInfo::BT_UInt:
                        info.ValueInd = poolStart._4 + nextIndex._4++ * 4;
                        break;
                    case SlotInfo::BT_Number:
                        info.ValueInd = poolStart._8 + nextIndex._8++ * 8;
                        break;
                    case SlotInfo::BT_String:
                    case SlotInfo::BT_ObjectAS:
                        info.ValueInd = poolStart._8 + nextIndex._8++ * 8;
                        break;
                    case SlotInfo::BT_Value:
                        info.ValueInd = poolStart._value + nextIndex._value++ * 32;
                        break;
                    default:
                        break;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142082630

// @f4 0x142082920
namespace f4m_142082920 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct Value;

struct MemoryHeap {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void Free(void* ptr); // +0x60
};

}
}
}

extern "C" {
extern Scaleform::GFx::AS3::MemoryHeap* DAT_146577eb0;
void FUN_1420c6890(Scaleform::GFx::AS3::Value* self);
}

namespace Scaleform {
namespace GFx {

struct MovieImpl {
    uint8_t pad0[0x48];
    AS3::VM* pAS3VM;
};

struct DisplayObject {
    uint8_t pad0[0x20];
    MovieImpl* pMovieImpl;
    uint8_t pad1[0x60];
    uint16_t Flags;
};

namespace AS3 {

struct BonusObj {
    uint32_t RefCount;
};

struct Object;

struct Value {
    uint32_t Flags;
    uint32_t pad;
    BonusObj* Bonus;
    Object* VObj;

    inline Value(Object* v);

    ~Value() {
        uint32_t f = Flags;
        if ((int)(f & 0x1f) > 9) {
            if ((uint8_t)(f >> 9) & 1) {
                BonusObj* b = Bonus;
                if (--b->RefCount == 0) {
                    DAT_146577eb0->Free(b);
                }
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

struct Class {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void Call(const Value& _this, unsigned int argc, const Value* argv); // +0xa8
};

struct Traits {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void InitOnDemand(); // +0x50

    uint8_t pad0[0x80];
    Class* pConstructor; // +0x88
};

struct Object {
    uint8_t pad0[0x20];
    uint32_t RefCount;
    uint32_t pad1;
    Traits* pTraits; // +0x28

    void AddRef() {
        uint32_t rc = RefCount + 1;
        RefCount = rc & 0x8fbfffff;
    }
};

inline Value::Value(Object* v) : Flags(0x0c) {
    VObj = v;
    Bonus = 0;
    if (v) {
        v->AddRef();
    }
}

namespace Instances {
namespace fl_display {
struct DisplayObject : public Object {};
}
}

class AvmDisplayObj;

class VM {
    friend class AvmDisplayObj;
private:
    int ExecuteCode(unsigned int max_stack_depth);
public:
    uint8_t pad0[0xa8];
    uint8_t HandleException;
    uint8_t pad1[0x47];
    uint64_t CallStackSize; // +0xf0

    void OutputAndIgnoreException();
};

class AvmDisplayObj {
public:
    uint8_t pad0[8];
    Instances::fl_display::DisplayObject* pAS3CollectiblePtr; // +0x08
    Instances::fl_display::DisplayObject* pAS3RawPtr;         // +0x10
    GFx::DisplayObject* pDispObj;                             // +0x18
    const char* pClassName;                                   // +0x20
    void* AppDomain;                                          // +0x28
    unsigned char Flags;                                      // +0x30

    Instances::fl_display::DisplayObject* GetAS3Obj() const {
        Instances::fl_display::DisplayObject* p = pAS3RawPtr;
        if (!p) {
            p = pAS3CollectiblePtr;
        }
        if ((uintptr_t)p & 1) {
            p = reinterpret_cast<Instances::fl_display::DisplayObject*>(reinterpret_cast<uintptr_t>(p) - 1);
        }
        return p;
    }

    unsigned int CallCtor(bool execute);
};

}
}
}

// src: PC_PDB_2019 0x142082920
unsigned int Scaleform::GFx::AS3::AvmDisplayObj::CallCtor(bool execute) {
    if (!pAS3RawPtr && !pAS3CollectiblePtr) {
        return 0;
    }

    Traits* traits = GetAS3Obj()->pTraits;
    if (!traits->pConstructor) {
        traits->InitOnDemand();
    }

    Class* ctor = traits->pConstructor;
    union TaggedObj { unsigned __int64 v; Object* p; } as3;
    as3.p = pAS3RawPtr;
    if (!as3.p) { as3.p = pAS3CollectiblePtr; }
    if (as3.v & 1) { --as3.v; }
    Value _this(as3.p);

    unsigned int res = 0;
    VM* vm = pDispObj->pMovieImpl->pAS3VM;
    if (!vm) {
        return 0;
    }
    uint64_t stackSize = vm->CallStackSize;
    ctor->Call(_this, 0, 0);
    if (vm->CallStackSize > stackSize) {
        if (execute) {
            vm->ExecuteCode(1);
            if (vm->HandleException) {
                vm->OutputAndIgnoreException();
                pDispObj->Flags |= 0x20;
            }
            return 0;
        }
        return 1;
    }
    return res;
}
}   // namespace f4m_142082920

// @f4 0x142082c70
namespace f4m_142082c70 {
namespace Scaleform
{
namespace GFx
{
class DisplayObject;

struct ASStringNode
{
    void ReleaseNode();

    unsigned char pad00[0x18];
    unsigned int RefCount;
};

class ASString
{
public:
    ASString(ASStringNode* pNode) : pNode(pNode) { ++pNode->RefCount; }
    ~ASString()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASStringNode* pNode;
};

namespace AS3
{
template <class T> class SPtr;

template <int STAT>
class RefCountBaseGC
{
    template <class T> friend class SPtr;
private:
    void ReleaseInternal() const;

public:
    unsigned char pad00[0x20];
    unsigned int RefCount;
};

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    ~SPtr()
    {
        T* obj = pObject;
        if (obj)
        {
            if (reinterpret_cast<uintptr_t>(obj) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(obj) - 1);
            else
            {
                unsigned int rc = obj->RefCount;
                if ((rc & 0x3fffff) != 0)
                {
                    obj->RefCount = rc - 1;
                    obj->ReleaseInternal();
                }
            }
        }
    }
    T* pObject;
};

class AvmDisplayObj
{
public:
    virtual ~AvmDisplayObj();
    virtual AvmDisplayObj* GetParent() const;
    void* pDispatcher08;
    void* pDispatcher10;
};

namespace Instances
{
namespace fl_gfx
{
class MouseCursorEvent : public RefCountBaseGC<328>
{
};
}

namespace fl_events
{
class Event;
class EventDispatcher
{
public:
    bool Dispatch(Event* evt, DisplayObject* target);
};
}
}

namespace Classes
{
namespace fl_events
{
struct EventDispatcher
{
    SPtr<Instances::fl_gfx::MouseCursorEvent> CreateMouseCursorEventObject(const ASString& type, unsigned int mouseIdx);
};
}
}

class Stage
{
public:
    unsigned char pad00[0x6d];
    unsigned char AvmObjOffset;
    unsigned char pad6e[0x128 - 0x6e];
    unsigned int Flags128;

    AvmDisplayObj* GetAvmObj() const
    {
        return reinterpret_cast<AvmDisplayObj*>(reinterpret_cast<unsigned char*>(const_cast<Stage*>(this)) + static_cast<size_t>(AvmObjOffset) * 4);
    }
};

class ASVM
{
public:
    unsigned char pad00[0x3a8];
    Classes::fl_events::EventDispatcher* pEventDispatcherClass;
    unsigned char pad3b0[0x10];
    bool Initialized;
};

struct MouseCursorEventParams
{
    unsigned int id;
    unsigned char flag;
    unsigned char pad05[3];
    unsigned int newCursorType;
    unsigned int mouseIdx;
};

class MovieImpl;
class UserEventHandler
{
public:
    virtual ~UserEventHandler();
    virtual void HandleEvent(MovieImpl* pmovie, const MouseCursorEventParams& event);
};

class MovieImpl
{
public:
    unsigned char pad00[0x228];
    UserEventHandler* pUserEventHandler;
};

class MovieRoot
{
public:
    virtual void ChangeMouseCursorType(unsigned int mouseIdx, unsigned int newCursorType);
protected:
    void GetMouseCursorTypeString(ASString& cursorStr, unsigned int newCursorType) const;

public:
    unsigned char pad08[0x08];
    MovieImpl* pMovieImpl;             // 0x10
    unsigned char pad18[0x30];
    ASVM* pAVM;                        // 0x48
    unsigned char pad50[0x108];
    Stage* pStage;                     // 0x158
    ASStringNode* pEmptyStringNode;    // 0x160
};

// src: PC_PDB_2019 0x142082c70
void MovieRoot::ChangeMouseCursorType(unsigned int mouseIdx, unsigned int newCursorType)
{
    if (pStage && pAVM && pAVM->Initialized && pStage->Flags128)
    {
        Classes::fl_events::EventDispatcher* edClass = pAVM->pEventDispatcherClass;
        ASString cursorStr(pEmptyStringNode);
        GetMouseCursorTypeString(cursorStr, newCursorType);
        SPtr<Instances::fl_gfx::MouseCursorEvent> mce(edClass->CreateMouseCursorEventObject(cursorStr, mouseIdx));

        AvmDisplayObj* avmParent = pStage ? pStage->GetAvmObj()->GetParent() : 0;
        AvmDisplayObj* parent = avmParent ? reinterpret_cast<AvmDisplayObj*>(reinterpret_cast<uintptr_t>(avmParent) - 0x38) : 0;
        void* disp = parent->pDispatcher10;
        if (!disp)
            disp = parent->pDispatcher08;
        if (reinterpret_cast<uintptr_t>(disp) & 1)
            disp = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(disp) - 1);
        Instances::fl_events::EventDispatcher* ed = reinterpret_cast<Instances::fl_events::EventDispatcher*>(disp);

        if (ed && !ed->Dispatch(reinterpret_cast<Instances::fl_events::Event*>(mce.pObject), reinterpret_cast<DisplayObject*>(pStage)))
            return;
    }

    if (pMovieImpl->pUserEventHandler)
    {
        MouseCursorEventParams params;
        params.flag = 0;
        params.id = 0x17;
        params.newCursorType = newCursorType;
        params.mouseIdx = mouseIdx;
        pMovieImpl->pUserEventHandler->HandleEvent(pMovieImpl, params);
    }
}

}
}
}
}   // namespace f4m_142082c70
