// src/f4staging/f4blk_1420d0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x1420da720
namespace f4m_1420da720 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420da720()
{
    return false;
}
}   // namespace f4m_1420da720

// @f4 0x1420da730
namespace f4m_1420da730 {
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
};


void FUN_1420da730(Object* apArg1)
{
    apArg1->m28->vf18();
}
}   // namespace f4m_1420da730

// @f4 0x1420da740
namespace f4m_1420da740 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x9];
    unsigned char m9;
    uint8_t pada[0x2ae];
    void* m2b8;
    void* m2c0;
    unsigned __int64 m2c8;
};

struct Object2
{
    void* m0;
    uint8_t pad8[0x58];
    void* m60;
};

extern Object2* DAT_146577eb0;
void FUN_1420d9e00(void*);

void FUN_1420da740(Object* apArg1)
{
    void* value = apArg1->m2c0;
    unsigned char value2 = apArg1->m9;
    unsigned __int64 value4 = 0;
    apArg1->m9 = 1;
    unsigned __int64 cur = 0;
    if (value != 0)
    {
        do
        {
            FUN_1420d9e00(((void**)apArg1->m2b8)[cur]);
            cur = cur + 1;
        } while (cur < (unsigned __int64)value);
    }
    if ((unsigned __int64)apArg1->m2c0 > value4 && (unsigned __int64)(apArg1->m2c8 & -2) > value4)
    {
        void* ptr = apArg1->m2b8;
        if (ptr != 0)
        {
            Object2* obj = DAT_146577eb0;
            void** vt = (void**)obj->m0;
            ((void(*)(void*, void*))vt[0x0c])(obj, ptr);
            apArg1->m2b8 = 0;
        }
        apArg1->m2c8 = 0;
    }
    (&apArg1->m2c0)[0] = 0;
    apArg1->m9 = value2;
}
}   // namespace f4m_1420da740

// @f4 0x1420da800
namespace f4m_1420da800 {
// memmove import thunk (unnamed in the symbol map)
extern "C" void* FUN_142936d6e(void* dest, const void* src, unsigned __int64 count);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
        virtual void VirtualSlot13();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info);
    };

    // Memory::pGlobalHeap
    extern MemoryHeap* DAT_146577eb0;

    template <class T, int SID>
    struct AllocatorLH
    {
        static void* Alloc(const void* pheapAddr, UPInt size)
        {
            return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, AllocInfo(SID));
        }
        static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
        static void Free(void* p) { DAT_146577eb0->Free(p); }
        static void Construct(T* p, const T& src) { ::new (p) T(src); }
        static bool IsMovable() { return true; }
        static void Destruct(T* p) { p->~T(); }
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    struct ArrayDefaultPolicy
    {
        enum { Granularity = 4 };

        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }
        bool NeverShrinking() const { return false; }

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;
        typedef Allocator AllocatorType;

        void Reserve(const void* pheapAddr, UPInt newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
                return;
            if (newCapacity == 0)
            {
                if (Data)
                {
                    Allocator::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                UPInt gran = SizePolicy::Granularity;
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                {
                    if (Allocator::IsMovable())
                    {
                        Data = static_cast<T*>(Allocator::Realloc(Data, sizeof(T) * newCapacity));
                    }
                    else
                    {
                        T* newData = static_cast<T*>(Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity));
                        UPInt i, s;
                        s = (Size < newCapacity) ? Size : newCapacity;
                        for (i = 0; i < s; ++i)
                        {
                            Allocator::Construct(&newData[i], Data[i]);
                            Allocator::Destruct(&Data[i]);
                        }
                        for (i = s; i < Size; ++i)
                            Allocator::Destruct(&Data[i]);
                        Allocator::Free(Data);
                        Data = newData;
                    }
                }
                else
                    Data = static_cast<T*>(Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity));
                Policy.SetCapacity(newCapacity);
            }
        }

        void ResizeNoConstruct(UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                Allocator::DestructArray(Data + newSize, oldSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(this, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(this, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        ~ArrayDataBase()
        {
            Allocator::DestructArray(Data, Size);
            Allocator::Free(Data);
        }

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        void Resize(UPInt newSize) { this->ResizeNoConstruct(newSize); }
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        ValueType& operator[](UPInt index) { return Data.Data[index]; }
        void Clear() { Data.Resize(0); }

        void RemoveAt(UPInt index)
        {
            if (Data.Size == 1)
            {
                Clear();
            }
            else
            {
                ArrayData::AllocatorType::Destruct(Data.Data + index);
                FUN_142936d6e(Data.Data + index, Data.Data + index + 1, (Data.Size - 1 - index) * sizeof(ValueType));
                --Data.Size;
            }
        }

        ArrayData Data;
    };
}

namespace Scaleform
{
    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl
                {
                    class GlobalObject;
                }
            }

            class VM
            {
            public:
                virtual ~VM();

                void UnregisterGlobalObject(Instances::fl::GlobalObject& go);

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
                void* unkA8;
                void* unkB0;
                void* unkB8;
                void* unkC0;
                void* unkC8;
                ArrayLH<Instances::fl::GlobalObject*> GlobalObjects;
            };

            // src: PC_PDB_2019 0x1420da800
            void VM::UnregisterGlobalObject(Instances::fl::GlobalObject& go)
            {
                for (UPInt i = 0; i < GlobalObjects.GetSize(); ++i)
                {
                    if (GlobalObjects[i] == &go)
                    {
                        GlobalObjects.RemoveAt(i);
                        break;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1420da800

// @f4 0x1420da9e0
namespace f4m_1420da9e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ImageUpdate;

struct Image
{
    uint8_t unknown000[0x18];
    void* unknown018;
};

struct Interface
{
    virtual void unknown000() = 0;
    virtual void unknown008(ImageUpdate* update) = 0;
};

bool FUN_1420da9e0(Image* object, ImageUpdate* update)
{
    Interface* pointer = (Interface*)object->unknown018;
    if (pointer != NULL)
    {
        pointer->unknown008(update);
        return true;
    }
    return false;
}
}   // namespace f4m_1420da9e0

// @f4 0x1420daa10
namespace f4m_1420daa10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct ImageUpdateSync;

struct Image
{
    uint8_t unknown000[0x18];
    ImageUpdateSync* pUpdateSync;
    uint8_t unknown020[0x8];
};

struct ImageUpdateSync
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010(Image* object) = 0;
};

bool FUN_1420daa10(Image* const object)
{
    ImageUpdateSync* sync = object->pUpdateSync;
    if (sync != NULL)
    {
        sync->unknown010(object);
        return true;
    }
    return false;
}
}   // namespace f4m_1420daa10

// @f4 0x1420daa40
namespace f4m_1420daa40 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void target();
};
struct Obj {
    char m_pad[0x28];
    Base* m_obj;
};

void FUN_1420daa40(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_1420daa40

// @f4 0x1420daa50
namespace f4m_1420daa50 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void target();
};
struct Obj {
    char m_pad[0x28];
    Base* m_obj;
};

void FUN_1420daa50(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_1420daa50

// @f4 0x1420daa60
namespace f4m_1420daa60 {
// Does nothing (an empty override or callback).
void FUN_1420daa60()
{
}
}   // namespace f4m_1420daa60

// @f4 0x1420daa70
namespace f4m_1420daa70 {
namespace Scaleform { namespace Render { namespace Text {
class DocView
{
public:
    enum { Flags_AutoSizeX = 1, Flags_AutoSizeY = 2, Flags_WordWrap = 8 };
    char pad00[0x148];
    unsigned char Flags;

    bool IsWordWrap() const { return (Flags & Flags_WordWrap) != 0; }
    void FUN_14228d020();
    void FUN_14228d040();
    void SetAutoSizeX() { FUN_14228d020(); }
    void ClearAutoSizeX() { Flags &= ~Flags_AutoSizeX; }
    void SetAutoSizeY() { FUN_14228d040(); }
    void ClearAutoSizeY() { Flags &= ~Flags_AutoSizeY; }
};
}}}

namespace Scaleform { namespace GFx {
class TextField
{
public:
    enum { Flags_AutoSize = 1, Flags_NeedUpdateLayout = 0x2000 };
    char pad00[0xe0];
    Render::Text::DocView* pDocument;
    char padE8[0x14];
    unsigned int Flags;

    bool IsAutoSize() const { return (Flags & Flags_AutoSize) != 0; }
    bool IsWordWrap() const { return pDocument->IsWordWrap(); }
    Render::Text::DocView* GetDocument() const { return pDocument; }
    void SetNeedUpdateLayoutFlag() { Flags |= Flags_NeedUpdateLayout; }
    void SetDirtyFlag();
};

namespace AS3 {
class AvmTextField
{
public:
    char pad00[0x18];
    TextField* pDispObj;

    TextField* GetTextField() const { return pDispObj; }
    void UpdateAutosizeSettings();
};

// src: PC_PDB_2019 0x1420daa70
void AvmTextField::UpdateAutosizeSettings()
{
    TextField* ptxtDisp = GetTextField();
    const bool autoSizeByX = (ptxtDisp->IsAutoSize() && !ptxtDisp->IsWordWrap());
    const bool autoSizeByY = (ptxtDisp->IsAutoSize());
    if (autoSizeByX)
        ptxtDisp->GetDocument()->SetAutoSizeX();
    else
        ptxtDisp->GetDocument()->ClearAutoSizeX();
    if (autoSizeByY)
        ptxtDisp->GetDocument()->SetAutoSizeY();
    else
        ptxtDisp->GetDocument()->ClearAutoSizeY();
    ptxtDisp->SetNeedUpdateLayoutFlag();
    ptxtDisp->SetDirtyFlag();
}
}}}
}   // namespace f4m_1420daa70

// @f4 0x1420dab00
namespace f4m_1420dab00 {
namespace Scaleform {
class MemoryHeap;
struct StringDataPtr { const char* pStr; size_t Size; };
struct ArrayDefaultPolicy;
template<class T, int Stat, class Policy> class ArrayDH {
    T* Data;
    size_t Size, Capacity;
    MemoryHeap* pHeap;
};
template<class T, int Stat, class Policy> class ArrayDH_POD {
    T* Data;
    size_t Size, Capacity;
    MemoryHeap* pHeap;
};
template<class T, class Base> struct List {
    T* pLast;
    T* pFirst;
    T* GetLast() const { return pLast; }
};

namespace GFx { namespace AS3 {
class CheckResult {
    bool Result;
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }
};
namespace TR {
class State;
class Block {
public:
    Block* pPrev;
    Block* pNext;
    unsigned Flags;
    State* pState;
    size_t From;
    size_t GetFrom() const { return From; }
    bool IsInitializedBlock() const { return (Flags & 1) != 0; }
};
}

class FlashUI { unsigned char state[16]; };
class CallFrame;
class MethodInfo;
template<class T> class SPtr;
namespace InstanceTraits { namespace fl { class Catch; }}
class Tracer : public FlashUI {
    bool Done;
    MemoryHeap* Heap;
    const CallFrame& CF;
    MethodInfo& MI;
    size_t CurrOffset;
    const StringDataPtr BCode;
    const unsigned char* pCode;
    const size_t CodeEnd;
    size_t PrintOffset;
    TR::Block* CurrBlock;
    ArrayDH_POD<size_t, 328, ArrayDefaultPolicy> OrigOpcodePos, NewOpcodePos;
    struct Recalculate;
    ArrayDH_POD<Recalculate, 328, ArrayDefaultPolicy> PosToRecalculate;
    ArrayDH_POD<size_t, 328, ArrayDefaultPolicy> Orig2newPosMap;
    ArrayDH<TR::State*, 328, ArrayDefaultPolicy> States;
    List<TR::Block, TR::Block> Blocks;
    ArrayDH<SPtr<InstanceTraits::fl::Catch>, 2, ArrayDefaultPolicy> CatchTraits;

    // Q14: Keep the backward search separate from the exact-offset check.
    TR::Block* FindAtOrBefore(size_t bcp) const {
        TR::Block* block = Blocks.GetLast();
        while (block && bcp < block->GetFrom())
            block = block->pPrev;
        return block;
    }
    CheckResult UpdateBlock(size_t bcp);
public:
    CheckResult MergeBlock(TR::Block&, const TR::Block&);
    void InitializeBlock(TR::Block&, const TR::Block&);
};

// src: PC_PDB_2019 0x1420dab00
CheckResult Tracer::UpdateBlock(size_t bcp) {
    TR::Block* previous = CurrBlock;
    TR::Block* block = FindAtOrBefore(bcp);

    if (block && block->GetFrom() == bcp) {
        CurrBlock = block;
        if (block->IsInitializedBlock()) {
            if (block != previous && !MergeBlock(*block, *previous))
                return false;
        } else {
            InitializeBlock(*block, *previous);
        }
    }
    return true;
}
}}}
}   // namespace f4m_1420dab00

// @f4 0x1420dab90
namespace f4m_1420dab90 {
// Always false (a trivial override).
bool FUN_1420dab90()
{
    return false;
}
}   // namespace f4m_1420dab90

// @f4 0x1420daba0
namespace f4m_1420daba0 {
// src: PC_PDB_2019 0x1420daba0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member and method names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, member Capacity; the array of the slot records)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Tag, class PolicyType>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index) { return Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    namespace GFx
    {
        struct ASStringNode;
        class ASString;

        namespace AS3
        {
            class Value;
            class VMAbcFile;

            namespace Abc
            {
                struct TraitInfo;
            }

            namespace ClassTraits
            {
                class Traits;
            }

            // src: PDB 1.10.155 (class, base, member RefCount; the gap holds the state word)
            class GASRefCountBase
            {
            public:
                virtual ~GASRefCountBase();

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            class VM;

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, members Kind and IsInterface, GetIsInterface); the members after them are gaps
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        bool GetIsInterface() const { return IsInterface; }

                    private:
                        __int64 Kind : 4;
                        unsigned __int64 IsInterface : 1;
                        unsigned char unknown030[0x40];
                    };
                }
            }

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, member PublicNamespace, GetPublicNamespace); the rest is gaps
            class VM
            {
            public:
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }

            private:
                unsigned char unknown000[0x1a8];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                unsigned char unknown1b0[0x120];
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, operator<, Get, IsValid)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}

                AbsoluteIndex& operator=(const AbsoluteIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                bool operator<(unsigned __int64 other)
                {
                    return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other;
                }
                unsigned long Get() const { return static_cast<unsigned long>(Index); }
                bool IsValid() const { return Index >= 0; }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, the binding type, GetBindingType, GetAValueInd, GetNamespace)
            class SlotInfo
            {
            public:
                enum BindingType
                {
                    BT_Unknown = 0,
                    BT_ValueArray,
                    BT_Value,
                    BT_ObjectAS,
                    BT_ObjectCpp,
                    BT_Boolean,
                    BT_Int,
                    BT_UInt,
                    BT_Number,
                    BT_String,
                    BT_ConstChar,
                    BT_Code,
                    BT_Get,
                    BT_Set,
                    BT_GetSet
                };

                BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }
                AbsoluteIndex GetAValueInd() const { return AbsoluteIndex(ValueInd); }
                const Instances::fl::Namespace& GetNamespace() const { return *pNs; }

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            // src: PDB 1.10.155 (class, the virtual method table of a traits; SetMethod is called out of line)
            class VTable
            {
            public:
                void SetMethod(AbsoluteIndex ind, const Value& m, SlotInfo::BindingType dt);
            };

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent, VArray and Set, the nested Pair, GetSlotInfo,
            // GetPrevSlotIndex, FindSlotValues)
            class Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }

                const unsigned long* FindSlotValues(const ASString& name) const;

                __int64 GetPrevSlotIndex(__int64 ind) const
                {
                    if (static_cast<unsigned __int64>(ind) < FirstOwnSlotNum)
                        return Parent->GetPrevSlotIndex(ind);

                    return VArray[ind - FirstOwnSlotNum].Prev;
                }

            private:
                struct Pair
                {
                    SPtr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                void* Set;
            };

            // src: PDB 1.10.155 (class, bases, members FirstOwnSlotInd and pVM, GetVM, GetVT, UpdateVT, UpdateVT4IM)
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                VTable& GetVT() const;

            private:
                void UpdateVT(const SlotInfo& si, const Value& v, SlotInfo::BindingType new_bt);
                void UpdateVT4IM(const ASString& mn_name, const Instances::fl::Namespace& mn_ns, const Value& v, SlotInfo::BindingType bt);

                AbsoluteIndex FirstOwnSlotInd;
                unsigned char unknown060[0x20];
                VM* pVM;
                unsigned char unknown088[0x40];
            };

            // The method table is updated for the slot of the same method that a name has under an interface's namespace
            // src: PC_PDB_2019 0x1420dacb0 (function name, parameter names)
            // @f4-second-body 0x1420dacb0
            // written after the Scaleform GFx 4.3 source
            void Traits::UpdateVT(const SlotInfo& si, const Value& v, SlotInfo::BindingType new_bt)
            {
                VTable& table = GetVT();
                AbsoluteIndex valueInd = si.GetAValueInd();
                const SlotInfo::BindingType oldType = si.GetBindingType();

                // Code is never replaced by a getter or a setter
                if (oldType == SlotInfo::BT_Code && new_bt != oldType)
                    return;

                table.SetMethod(valueInd, v, new_bt);
            }

            // When a method is registered under the public namespace it may also be an interface method: the first slot of the
            // same name that sits in an interface's namespace gets the method too
            // src: PC_PDB_2019 0x1420daba0 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            void Traits::UpdateVT4IM(const ASString& mn_name, const Instances::fl::Namespace& mn_ns, const Value& v, SlotInfo::BindingType bt)
            {
                VM& machine = GetVM();

                if (&mn_ns == &machine.GetPublicNamespace())
                {
                    const unsigned long* slotValues = FindSlotValues(mn_name);

                    for (__int64 cursor = *slotValues; cursor >= 0; cursor = GetPrevSlotIndex(cursor))
                    {
                        const AbsoluteIndex slotIndex(cursor);
                        const SlotInfo& record = GetSlotInfo(slotIndex);
                        const Instances::fl::Namespace& recordNs = record.GetNamespace();

                        if (recordNs.GetIsInterface())
                        {
                            UpdateVT(record, v, bt);
                            break;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1420daba0

// @f4 0x1420dacb0
namespace f4m_1420dacb0 {
void* FUN_1420ae460(void* self, const int* ref);
void FUN_1420d0b10(void* self, __int64 hi, __int64 other, int kind);

void FUN_1420dacb0(void* self, const int* ref, __int64 other, int kind)
{
    void* p = FUN_1420ae460(self, ref);
    int packed = *ref;
    __int64 hi = (__int64)packed >> 15;
    int type = (packed << 17) >> 27;
    if (type == 0xb && kind != type) {
        return;
    }
    FUN_1420d0b10(p, hi, other, kind);
}
}   // namespace f4m_1420dacb0

// @f4 0x1420dad10
namespace f4m_1420dad10 {
// Does nothing (an empty override or callback).
void FUN_1420dad10()
{
}
}   // namespace f4m_1420dad10

// @f4 0x1420dad20
namespace f4m_1420dad20 {
// Stand-in object: the manipulated 2-bit state lives at offset +8.
struct StateHolder {
    void* unk00;
    uint64_t unk08;
};

// Bumps a saturating 2-bit counter held in the low bits of the state word.
void FUN_1420dad20(StateHolder* self) {
    int32_t state = (int32_t)self->unk08 & 3;
    if (state < 2) {
        self->unk08 &= ~3ULL;
        self->unk08 |= (uint64_t)((state + 1) & 3);
    }
}
}   // namespace f4m_1420dad20

// @f4 0x1420dad40
namespace f4m_1420dad40 {
struct Obj {
    char m_pad_0x0[0x460];
    unsigned char m_value;
};

void FUN_1420dad40(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1420dad40

// @f4 0x1420dad50
namespace f4m_1420dad50 {
// A view over a byte table: the table pointer sits at offset 0.
class ByteTable {
public:
    unsigned char FUN_1420dad50(size_t index);

    unsigned char* entries;
};

// Returns the byte at the given index in the table.
unsigned char ByteTable::FUN_1420dad50(size_t index)
{
    return entries[index];
}
}   // namespace f4m_1420dad50

// @f4 0x1420dad60
namespace f4m_1420dad60 {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace InstanceTraits {
class Traits
{
public:
    bool IsOfType(const Traits& other) const;
};
}

namespace ClassTraits {
class Traits
{
public:
    bool IsOfType(const Traits& other) const;

    char pad0[0xc8];
    InstanceTraits::Traits* pITraits;
};
}

struct ValueObject
{
    char pad0[0x28];
    ClassTraits::Traits* pClassTraits;
    const ClassTraits::Traits& GetClassTraits() const { return *pClassTraits; }
};

class Value
{
public:
    uint32_t Flags;
    uint32_t Bonus;
    void* Pad8;
    union
    {
        ClassTraits::Traits* pTraits;
        ValueObject* pObject;
    };

    uint32_t GetKind() const { return Flags & 0x1F; }
};

class Tracer
{
public:
    bool ValueIsOfType(const Value& value, const ClassTraits::Traits& type) const;
    const InstanceTraits::Traits& GetInstanceTraits(const Value& value) const;
};

// src: PC_PDB_2019 0x1420dad60
bool Tracer::ValueIsOfType(const Value& value, const ClassTraits::Traits& type) const
{
    switch (value.GetKind())
    {
    case 9:
        return value.pTraits->IsOfType(type);
    case 13:
        return value.pObject->GetClassTraits().IsOfType(type);
    default:
        return GetInstanceTraits(value).IsOfType(*type.pITraits);
    }
}

}}}
}   // namespace f4m_1420dad60

// @f4 0x1420dadc0
namespace f4m_1420dadc0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

namespace InstanceTraits {

class Traits
{
public:
    virtual ~Traits();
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
    virtual bool SupportsInterface(const Traits& itr) const;

    const Traits* GetParent() const { return pParent; }

    char pad08[0x88];
    Traits* pParent;  // 0x90
};

}  // namespace InstanceTraits

class Tracer
{
public:
    const InstanceTraits::Traits& GetInstanceTraits(const Value& v) const;
    bool ValueIsOfType(const Value& v, const InstanceTraits::Traits& ot) const;
};

// src: PC_PDB_2019 0x1420dadc0
bool Tracer::ValueIsOfType(const Value& v, const InstanceTraits::Traits& ot) const
{
    const InstanceTraits::Traits* cur = &GetInstanceTraits(v);
    if (&ot == cur)
        return true;
    while (cur)
    {
        if (cur->SupportsInterface(ot))
            return true;
        cur = cur->GetParent();
        if (cur == &ot)
            return true;
    }
    return false;
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1420dadc0
