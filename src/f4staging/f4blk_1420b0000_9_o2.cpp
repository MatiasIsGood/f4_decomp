// src/f4staging/f4blk_1420b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420b9090
namespace f4m_1420b9090 {
struct Object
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
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual int vf103(unsigned char);
    uint8_t pad8[0xb0];
    unsigned int mb8; // +0xb8
};

int FUN_142203f40(void*);

void FUN_1420b9090(Object* apArg1)
{
    int result;
    unsigned int value;
    if ((((uint8_t)(apArg1->mb8 >> 21) & 1)) != 0)
    {
        if ((((uint8_t)(apArg1->mb8 >> 22) & 1)) != 0)
        {
            value = (unsigned int)apArg1->mb8 >> 0x16;
            goto L_24;
        }
        result = apArg1->vf103((unsigned char)1);
        goto L_50;
    }
    else
    {
        L_24: ;
        value = apArg1->mb8;
    }
    result = apArg1->vf103(0);
    L_50: ;
    if (result != -1)
    {
        if (result != 1)
        {
            return;
        }
        FUN_142203f40(apArg1); return;
    }
    apArg1->mb8 |= 0x400000;
}
}   // namespace f4m_1420b9090

// @f4 0x1420b90f0
namespace f4m_1420b90f0 {
// src: PC_PDB_2019 0x1420b90f0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots, enum values)
namespace Scaleform
{
    namespace GFx
    {
        class InteractiveObject;

        // src: PDB 1.10.155 (members, FlagsType value, InvalidateOptAdvanceList)
        class MovieImpl
        {
        public:
            enum FlagsType
            {
                Flag_OptimizedAdvanceListInvalid = 0x80000
            };

            void InvalidateOptAdvanceList() { Flags |= Flag_OptimizedAdvanceListInvalid; }

            uint8_t unknown000[0x2f68];
            InteractiveObject* pPlayListHead;
            uint8_t unknown2f70[0x10];
            unsigned long Flags;
        };

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        // src: PDB 1.10.155 (slot 0)
        class AvmInteractiveObjBase
        {
        public:
            virtual ~AvmInteractiveObjBase();
        };

        // src: PDB 1.10.155 (slots)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknownVirtual020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknownVirtual040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
        };

        // src: PDB 1.10.155 (members, GetParent, GetMovieImpl, GetAvmObjImpl)
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();

            InteractiveObject* GetParent() const { return pParent; }
            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

            // the AVM object sits AvmObjOffset 32-bit words after the display object
            AvmDisplayObjBase* GetAvmObjImpl() { return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset); }

            uint8_t unknown008[0x18];
            ASMovieRootBase* pASRoot;
            uint8_t unknown028[0x10];
            InteractiveObject* pParent;
            uint8_t unknown040[0x2d];
            unsigned char AvmObjOffset;
            uint8_t unknown06e[0x2];
        };

        // src: PDB 1.10.155 (base, layout)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            uint8_t unknown070[0x20];
        };

        // src: PDB 1.10.155 (base, members)
        class InteractiveObject : public DisplayObject
        {
        public:
            InteractiveObject* pPlayNext;
            InteractiveObject* pPlayPrev;
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (base, members, GetDispObj, GetParent, GetMovieImpl)
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                DisplayObject* GetDispObj() const { return pDispObj; }
                InteractiveObject* GetParent() const { return GetDispObj()->GetParent(); }
                MovieImpl* GetMovieImpl() const { return GetDispObj()->GetMovieImpl(); }

                uint8_t unknown008[0x10];
                DisplayObject* pDispObj;
                uint8_t unknown020[0x18];
            };

            // src: PDB 1.10.155 (bases, slots, layout, GetIntObj, FindInsertToPlayList, MoveBranchInPlayList)
            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            public:
                virtual void unknown0b0();
                virtual void unknown0b8();
                virtual void unknown0c0();
                virtual InteractiveObject* FindInsertToPlayList(InteractiveObject* ch);

                InteractiveObject* GetIntObj() const { return static_cast<InteractiveObject*>(GetDispObj()); }

                void MoveBranchInPlayList();

                uint8_t unknown040[0x8];
            };

            // src: PDB 1.10.155 (ToAvmInteractiveObj); forced inline, as the library declares it
            __forceinline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* object)
            {
                if (!object)
                {
                    return 0;
                }
                return static_cast<AvmInteractiveObj*>(object->GetAvmObjImpl()->ToAvmInteractiveObjBase());
            }

            void AvmInteractiveObj::MoveBranchInPlayList()
            {
                // the branch runs from this object back through every object whose parent chain reaches it
                InteractiveObject* object = GetIntObj();
                InteractiveObject* last = object;
                InteractiveObject* before = object->pPlayNext;
                InteractiveObject* after = 0;

                for (InteractiveObject* current = object->pPlayPrev; current; current = current->pPlayPrev)
                {
                    InteractiveObject* ancestor = current;
                    for (; ancestor; ancestor = ancestor->GetParent())
                    {
                        if (ancestor == object)
                        {
                            break;
                        }
                    }
                    if (!ancestor)
                    {
                        // the first object outside the branch
                        after = current;
                        break;
                    }
                }

                // take the branch out of the play list
                if (after)
                {
                    last = after->pPlayNext;
                    after->pPlayNext = before;
                }
                else
                {
                    if (before)
                    {
                        last = GetMovieImpl()->pPlayListHead;
                        GetMovieImpl()->pPlayListHead = before;
                    }
                    else
                    {
                        last = object;
                    }
                }
                if (before)
                {
                    before->pPlayPrev = after;
                }

                object->pPlayNext = 0;
                last->pPlayPrev = 0;

                // and put it back where its parent wants it, or at the head
                InteractiveObject* owner = GetParent();
                if (owner)
                {
                    InteractiveObject* insertAfter = ToAvmInteractiveObj(owner)->FindInsertToPlayList(object);
                    if (insertAfter)
                    {
                        object->pPlayNext = insertAfter->pPlayNext;
                        if (object->pPlayNext)
                        {
                            object->pPlayNext->pPlayPrev = object;
                        }

                        insertAfter->pPlayNext = last;
                        last->pPlayPrev = insertAfter;
                    }
                    else
                    {
                        owner = 0;
                    }
                }
                if (!owner)
                {
                    InteractiveObject* head = GetMovieImpl()->pPlayListHead;
                    if (head)
                    {
                        object->pPlayNext = head;
                        head->pPlayPrev = object;
                    }
                    GetMovieImpl()->pPlayListHead = last;
                }
                GetMovieImpl()->InvalidateOptAdvanceList();
            }
        }
    }
}
}   // namespace f4m_1420b90f0

// @f4 0x1420b9260
namespace f4m_1420b9260 {
namespace Scaleform {

typedef unsigned char UByte;
typedef size_t UPInt;

template <class T, int SID>
struct AllocatorGH {};

struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val);

    // Appends without the out-of-line call.
    void Append(const T& val)
    {
        this->ResizeNoConstruct(this, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};

template <class T, int SID, class SizePolicy>
class Array {
public:
    ArrayData<T, AllocatorGH<T, SID>, SizePolicy> Data;
};

// The reference-counted base of render objects.
class RefCountImplCore {
public:
    virtual ~RefCountImplCore();

    volatile int RefCount;
};

namespace Render {

template <class Container>
class ShapeDataFloatTempl : public RefCountImplCore {
public:
    enum { Shape_NewPath = 2 };
    enum StatusType { Status_Path = 3 };

    void MoveTo(float x, float y);

    static void writeFloat(Container& data, float v)
    {
        const UByte* bytes = reinterpret_cast<const UByte*>(&v);
        data.Data.PushBack(bytes[0]);
        data.Data.PushBack(bytes[1]);
        data.Data.PushBack(bytes[2]);
        data.Data.PushBack(bytes[3]);
    }

    StatusType Status;
    uint8_t fillsAndStrokes[0x30];
    Container* Data;
    unsigned int StartingPos;
    float StartX;
    float StartY;
    float LastX;
    float LastY;
};

// Starts a new path at (x, y): the path tag, then both coordinates as raw bytes.  src: PC_PDB_2019 0x1420b9260
template <>
void ShapeDataFloatTempl<Array<UByte, 2, ArrayDefaultPolicy> >::MoveTo(float x, float y)
{
    Array<UByte, 2, ArrayDefaultPolicy>& data = *Data;
    data.Data.Append(UByte(Shape_NewPath));
    writeFloat(data, x);
    writeFloat(data, y);
    Status = Status_Path;
    StartX = x;
    StartY = y;
    LastX = x;
    LastY = y;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1420b9260

// @f4 0x1420b9380
namespace f4m_1420b9380 {
struct Object_1420b9380
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual bool unk38(void* param);
};

struct SubObject_1420b9380
{
    uint8_t pad00[0x18];
    uint8_t flags;   
};

struct QueryParams_1420b9380
{
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t pad0d[3];
    uint32_t unk10;
};

bool FUN_1420b9380(SubObject_1420b9380* sub)
{
    if ((sub->flags & 2) == 0)
    {
        Object_1420b9380* obj = (Object_1420b9380*)((uint8_t*)sub - 0x50);

        QueryParams_1420b9380 params;
        params.unk00 = 2;
        params.unk08 = 0;
        params.unk0c = 0;
        params.unk10 = 0xff00;

        if (!obj->unk38(&params))
            return false;
    }
    return true;
}
}   // namespace f4m_1420b9380

// @f4 0x1420b93d0
namespace f4m_1420b93d0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420b93d0()
{
    return false;
}
}   // namespace f4m_1420b93d0

// @f4 0x1420b93e0
namespace f4m_1420b93e0 {
// FUN_1420b93e0: 7 bytes.
// Reads the Flags byte through the pointer and returns whether bit 0 (the
// NEED_ARGUMENTS flag) is set.
bool FUN_1420b93e0(const unsigned char* flags)
{
    return (*flags & 1) != 0;
}
}   // namespace f4m_1420b93e0

// @f4 0x1420b93f0
namespace f4m_1420b93f0 {
// src: PC_PDB_2019 0x1420b93f0
bool FUN_1420b93f0(unsigned char flags)
{
    return (flags & 1) != 0;
}
}   // namespace f4m_1420b93f0

// @f4 0x1420b9400
namespace f4m_1420b9400 {
struct Flags_1420b9400
{
    uint8_t flags;                  
};

uint32_t FUN_1420b9400(const Flags_1420b9400* self)
{
    return (self->flags >> 2) & 1;
}
}   // namespace f4m_1420b9400

// @f4 0x1420b9410
namespace f4m_1420b9410 {
uint32_t FUN_1420b9410(uint8_t value)
{
    return (value >> 2) & 1;
}
}   // namespace f4m_1420b9410

// @f4 0x1420b9420
namespace f4m_1420b9420 {
struct Obj_1420b9420
{
    char pad[12];
    unsigned char f;
    unsigned char FUN_1420b9420();
};

unsigned char Obj_1420b9420::FUN_1420b9420()
{
    return f;
}
}   // namespace f4m_1420b9420

// @f4 0x1420b9430
namespace f4m_1420b9430 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x1420b9430
class CallFrame
{
public:
    bool DiscardResult; // offset 0, // src: PC_PDB_2019 0x1420b9430
    bool NeedToDiscardResult() const;
};

bool CallFrame::NeedToDiscardResult() const // src: PC_PDB_2019 0x1420b9430
{
    return DiscardResult;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420b9430

// @f4 0x1420b9440
namespace f4m_1420b9440 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Abc
{
class MethodInfo
{
public:
    bool NeedToSetDXNS() const;

    unsigned char Flags;   // 0x00
};
}
}
}
}

// src: REASONED (the pack's static entry takes the flags by value, but the bytes
// read the flags byte at 0x00 and extract bit 6)
bool Scaleform::GFx::AS3::Abc::MethodInfo::NeedToSetDXNS() const
{
    return (Flags >> 6) & 1;
}
}   // namespace f4m_1420b9440

// @f4 0x1420b9450
namespace f4m_1420b9450 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
class MethodInfo {
public:
    enum { SET_DXNS = 0x40 };
    static bool NeedToSetDXNS(uint8_t flags);
};
}}}}

// src: PC_PDB_2019 0x1420b9450
bool Scaleform::GFx::AS3::Abc::MethodInfo::NeedToSetDXNS(uint8_t flags) {
    return ((flags >> 6) & 1) != 0;
}
}   // namespace f4m_1420b9450

// @f4 0x1420b9460
namespace f4m_1420b9460 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 { namespace VM {

enum State
{
    StateStepInto = 1
};

}}}}

struct Object
{
    uint8_t unknown000[0xf0];
    uint64_t unknown0f0;
};

bool FUN_1420b9460(Object* object, unsigned __int64 value, Scaleform::GFx::AS3::VM::State& state)
{
    if (value != object->unknown0f0)
    {
        state = Scaleform::GFx::AS3::VM::StateStepInto;
        return true;
    }
    return false;
}
}   // namespace f4m_1420b9460

// @f4 0x1420b9480
namespace f4m_1420b9480 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b9480()
{
    return true;
}
}   // namespace f4m_1420b9480

// @f4 0x1420b9490
namespace f4m_1420b9490 {
namespace Scaleform {

struct ArrayDefaultPolicy {
    unsigned __int64 Capacity;

    bool NeverShrinking() const;
};

// src: PC_PDB_2019 0x1420b9490
bool ArrayDefaultPolicy::NeverShrinking() const {
    return false;
}

}  // namespace Scaleform
}   // namespace f4m_1420b9490

// @f4 0x1420b94a0
namespace f4m_1420b94a0 {
// src: PC_PDB_2019 0x1420b94a0
namespace Scaleform { namespace GFx { namespace AS3 {

class ValueRegisterFile
{
public:
    struct Page
    {
        unsigned short Size;
        unsigned short Reserved; // 0x02
        char pad[0xc];
        Page* pNext;             // 0x10
        Page* pPrev;             // 0x18
    };
private:
    Page* NewPage(unsigned short pageSize);
    Page* AllocPage(unsigned short pageSize);
public:
    char pad[0x10];
    unsigned short MaxReservedPageSize; // 0x10
    char pad12[0xe];
    Page* pReserved;                    // 0x20
};

ValueRegisterFile::Page* ValueRegisterFile::NewPage(unsigned short pageSize)
{
    if (pageSize <= MaxReservedPageSize)
    {
        for (Page* p = pReserved; p; p = p->pNext)
        {
            if (p->Reserved >= pageSize)
            {
                if (p == pReserved)
                {
                    pReserved = p->pNext;
                    if (pReserved)
                        pReserved->pPrev = 0;
                    p->pNext = 0;
                    return p;
                }
                else
                {
                    p->pPrev->pNext = p->pNext;
                    if (p->pNext)
                        p->pNext->pPrev = p->pPrev;
                    p->pNext = 0;
                    p->pPrev = 0;
                }
                return p;
            }
        }
    }
    return AllocPage(pageSize);
}

} } }
}   // namespace f4m_1420b94a0

// @f4 0x1420b9510
namespace f4m_1420b9510 {
namespace Scaleform {
struct MemoryHeap {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68();
    virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, const void* info); // +0x70
};
}
extern Scaleform::MemoryHeap* DAT_146577eb0;

struct StackPage_1420b9510 {
    unsigned short Count;       // +0x00
    unsigned short Size;        // +0x02
    char pad04[0x14];
    StackPage_1420b9510* pNext; // +0x18
    StackPage_1420b9510* pPrev; // +0x20
    char Values[0x20];          // +0x28..+0x48
}; // size 0x48

struct ValueStack_1420b9510 {
    char pad00[0x18];
    StackPage_1420b9510* pFreePages; // +0x18

    StackPage_1420b9510* AllocPage_1420b9510(unsigned short reqSize);
};

StackPage_1420b9510* ValueStack_1420b9510::AllocPage_1420b9510(unsigned short reqSize) {
    StackPage_1420b9510* p = pFreePages;
    while (p) {
        if (p->Size >= reqSize) {
            if (p == pFreePages) {
                pFreePages = p->pNext;
                if (pFreePages) {
                    pFreePages->pPrev = 0;
                }
                p->pNext = 0;
                return p;
            } else {
                p->pPrev->pNext = p->pNext;
                if (p->pNext) {
                    p->pNext->pPrev = p->pPrev;
                }
                p->pNext = 0;
                p->pPrev = 0;
                return p;
            }
        }
        p = p->pNext;
    }
    unsigned short cap = 64;
    if (cap < reqSize) {
        cap = reqSize;
    }
    unsigned __int64 bytes = sizeof(StackPage_1420b9510) + static_cast<__int64>(static_cast<int>(cap) - 1) * 0x20;
    StackPage_1420b9510* page = static_cast<StackPage_1420b9510*>(DAT_146577eb0->AllocAutoHeap(this, bytes, 0));
    page->Size = cap;
    page->Count = 0;
    return page;
}
}   // namespace f4m_1420b9510

// @f4 0x1420b95d0
namespace f4m_1420b95d0 {
namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    unsigned __int64 Size;

    StringDataPtr() : pStr(0), Size(0) {}
    StringDataPtr(const char* p, unsigned __int64 sz) : pStr(p), Size(sz) {}

    StringDataPtr GetNextToken(char separator) const;

    void TrimLeft(unsigned __int64 size) {
        unsigned __int64 n = (Size < size) ? Size : size;
        pStr += n;
        Size -= n;
    }
};

class Tokenizer_1420b95d0 {
public:
    StringDataPtr Remaining;
    StringDataPtr Current;

    StringDataPtr* NextToken();
};

StringDataPtr* Tokenizer_1420b95d0::NextToken() {
    Current = Remaining.GetNextToken('.');
    Remaining.TrimLeft(Current.Size);
    if (*Remaining.pStr == '.') {
        Remaining.TrimLeft(1);
    }
    return &Current;
}

}
}   // namespace f4m_1420b95d0

// @f4 0x1420b9640
namespace f4m_1420b9640 {
// Empty stub: returns immediately without touching any state.
void FUN_1420b9640() {
}
}   // namespace f4m_1420b9640

// @f4 0x1420b9650
namespace f4m_1420b9650 {
#pragma warning(suppress: 4273)
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

// src: PC_PDB_2019 0x1420b9650
namespace Scaleform {
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

class MemoryHeap
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void Free(void* ptr); // slot 12
};
extern MemoryHeap* DAT_146577eb0; // Memory::pGlobalHeap

template <class T> class ArrayLH_1420b9650
{
public:
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i) { return Data[i]; }
    void RemoveAt(UPInt index)
    {
        if (Size == 1)
        {
            if ((Capacity & ~(UPInt)1) > 0)
            {
                if (Data)
                {
                    DAT_146577eb0->Free(Data);
                    Data = 0;
                }
                Capacity = 0;
            }
            Size = 0;
        }
        else
        {
            memmove(Data + index, Data + index + 1, (Size - 1 - index) * sizeof(T));
            --Size;
        }
    }
    T* Data;          // +0x00
    UPInt Size;       // +0x08
    UPInt Capacity;   // +0x10
};

namespace GFx {
class EventId;
class DisplayObject;
namespace AS3 {
namespace Instances { namespace fl_events {
class EventDispatcher
{
public:
    bool Dispatch(const EventId& evtId, DisplayObject* pdispObj);
};
} namespace fl_sensors {
class Accelerometer : public fl_events::EventDispatcher
{
public:
    char pad00[0x58];
    int accelerometerId; // +0x58
};
} }

class MovieRoot
{
public:
    virtual void NotifyAccelerometerEvent(const EventId* id, int evtIdAcc);
    char pad008[0x478 - 0x8];
    ArrayLH_1420b9650<Instances::fl_sensors::Accelerometer*>* pAccelerometers; // +0x478
};

void MovieRoot::NotifyAccelerometerEvent(const EventId* id, int evtIdAcc)
{
    if (pAccelerometers)
    {
        for (SPInt i = (SPInt)pAccelerometers->GetSize() - 1; i >= 0; --i)
        {
            Instances::fl_sensors::Accelerometer* acc = (*pAccelerometers)[i];
            if (!acc)
            {
                pAccelerometers->RemoveAt(i);
            }
            else if (acc->accelerometerId == evtIdAcc)
            {
                acc->Dispatch(*id, 0);
                break;
            }
        }
    }
}

} } }
}   // namespace f4m_1420b9650

// @f4 0x1420b9730
namespace f4m_1420b9730 {
typedef uint64_t code_t(...);


void FUN_1420c6790(void);
uint64_t FUN_1420d1b30(uint64_t, uint64_t);
uint64_t
FUN_14221f1a0(int64_t a1,uint64_t a2,uint64_t a3,uint8_t a4,
             uint8_t a5);
uint8_t FUN_142220b70(uint64_t a1,int64_t a2,uint64_t a3);
uint64_t FUN_1422256f0(int64_t a1,int64_t *a2,char a3);

void FUN_1420b9730(int64_t a1)
{
  char c1;
  uint64_t u2;
  int64_t l3;
  uint64_t h8;
  
  u2 = *(uint64_t *)(a1 + -0x38);
  l3 = *(int64_t *)(*(int64_t *)(a1 + -0x30) + 0x20) + 0x358;
  if (u2 == 0) {
    u2 = *(uint64_t *)(a1 + -0x40);
  }
  if ((u2 & 1) != 0) {
    u2 = u2 - 1;
  }
  if (u2 != 0) {
    c1 = (char)(FUN_1422256f0(u2,(int64_t *)(l3),0));
    if ((c1 == '\0') && (c1 = (char)(FUN_1422256f0(u2,(int64_t *)(l3),1)), c1 == '\0')) {
      return;
    }
    FUN_14221f1a0(u2,(uint64_t)(&h8),l3,1,0);
    FUN_1420d1b30(h8 + 0x50,u2);
    FUN_142220b70(u2,h8,*(uint64_t *)(a1 + -0x30));
    if (((h8 != 0) && ((h8 & 1) == 0)) && ((*(uint32_t *)(h8 + 0x20) & 0x3fffff) != 0)) {
      *(uint32_t *)(h8 + 0x20) = *(uint32_t *)(h8 + 0x20) - 1;
      FUN_1420c6790();
    }
  }
  return;
}
}   // namespace f4m_1420b9730

// @f4 0x1420b9800
namespace f4m_1420b9800 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(void*, void*);
};

void FUN_1421097a0(void*, int, int, int);

void FUN_1420b9800(Object* apArg1, void* apArg2)
{
    if (apArg1->m8 != 0)
    {
        FUN_1421097a0(apArg1->m8, 0, 0, 0);
        apArg1->m8->vf1(apArg1->m0, apArg2);
        apArg1->m8 = 0;
    }
}
}   // namespace f4m_1420b9800

// @f4 0x1420b9850
namespace f4m_1420b9850 {
// Empty stub: returns immediately without touching any state.
void FUN_1420b9850() {
}
}   // namespace f4m_1420b9850

// @f4 0x1420b9860
namespace f4m_1420b9860 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x158];
    Object2* m158; // +0x158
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
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
};


void FUN_1420b9860(Object* apArg1)
{
    apArg1->m158->vf72();
}
}   // namespace f4m_1420b9860

// @f4 0x1420b9880
namespace f4m_1420b9880 {
// Empty stub: returns immediately without touching any state.
void FUN_1420b9880() {
}
}   // namespace f4m_1420b9880

// @f4 0x1420b9890
namespace f4m_1420b9890 {
#pragma warning(suppress: 4273)
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

// src: PC_PDB_2019 0x1420b9890
namespace Scaleform {
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

class MemoryHeap
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void Free(void* ptr); // slot 12
};
extern MemoryHeap* DAT_146577eb0; // Memory::pGlobalHeap

template <class T> class ArrayLH_1420b9890
{
public:
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i) { return Data[i]; }
    void RemoveAt(UPInt index)
    {
        if (Size == 1)
        {
            if ((Capacity & ~(UPInt)1) > 0)
            {
                if (Data)
                {
                    DAT_146577eb0->Free(Data);
                    Data = 0;
                }
                Capacity = 0;
            }
            Size = 0;
        }
        else
        {
            memmove(Data + index, Data + index + 1, (Size - 1 - index) * sizeof(T));
            --Size;
        }
    }
    T* Data;          // +0x00
    UPInt Size;       // +0x08
    UPInt Capacity;   // +0x10
};

namespace GFx {
class EventId;
class DisplayObject;
namespace AS3 {
namespace Instances { namespace fl_events {
class EventDispatcher
{
public:
    bool Dispatch(const EventId& evtId, DisplayObject* pdispObj);
};
} namespace fl_sensors {
class Geolocation : public fl_events::EventDispatcher
{
public:
    char pad00[0x58];
    int geolocationId; // +0x58
};
} }

class MovieRoot
{
public:
    virtual void NotifyGeolocationEvent(const EventId* id, int evtIdGeo);
    char pad008[0x488 - 0x8];
    ArrayLH_1420b9890<Instances::fl_sensors::Geolocation*>* pGeolocations; // +0x488
};

void MovieRoot::NotifyGeolocationEvent(const EventId* id, int evtIdGeo)
{
    if (pGeolocations)
    {
        for (SPInt i = (SPInt)pGeolocations->GetSize() - 1; i >= 0; --i)
        {
            Instances::fl_sensors::Geolocation* geo = (*pGeolocations)[i];
            if (!geo)
            {
                pGeolocations->RemoveAt(i);
            }
            else if (geo->geolocationId == evtIdGeo)
            {
                geo->Dispatch(*id, 0);
                break;
            }
        }
    }
}

} } }
}   // namespace f4m_1420b9890

// @f4 0x1420b9970
namespace f4m_1420b9970 {
// Empty stub: returns immediately without touching any state.
void FUN_1420b9970() {
}
}   // namespace f4m_1420b9970

// @f4 0x1420b9980
namespace f4m_1420b9980 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


void FUN_1420b9980(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1420b9980

// @f4 0x1420b9990
namespace f4m_1420b9990 {
namespace Scaleform {
class MemoryHeap;
class WeakPtrProxy;
class RefCountImplCore {
    int RefCount;
public:
    virtual ~RefCountImplCore();
};
class RefCountWeakSupportImpl : public RefCountImplCore {
    WeakPtrProxy* pWeakProxy;
};
template<class T, int Stat> class RefCountBaseWeakSupport : public RefCountWeakSupportImpl {};
template<class T> class Ptr {
    T* pObject;
public:
    T* GetPtr() const { return pObject; }
};
template<class T> class AutoPtr { T* pObject; bool Owner; };
template<class T> class WeakPtr;
template<class T, int Stat, class Policy> class ArrayLH;
struct ArrayDefaultPolicy;
template<class T> class IdentityHash;
template<class T, int Stat> struct AllocatorLH;
template<class K, class V, class H> struct HashNode {
    struct NodeHashF;
    struct NodeAltHashF;
    K First;
    V Second;
};
template<class N, class H> class HashsetNodeEntry;
template<class T, class H, class Alt, class Alloc, class Entry> class HashSetBase {
    struct TableType;
    TableType* pTable;
};
template<class T, class H, class Alt, class Alloc, class Entry>
class HashSet : public HashSetBase<T, H, Alt, Alloc, Entry> {};
template<class K, class V, class H, class Alloc, class Node = HashNode<K, V, H>,
    class Entry = HashsetNodeEntry<Node, typename Node::NodeHashF>,
    class Set = HashSet<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, Alloc, Entry> >
class Hash { Set Nodes; };
namespace Render { class TreeNode; }
namespace GFx {
class MovieImpl;
class ASSupport;
struct ASStringNode;
class ASConstString { ASStringNode* pNode; };
class ASString : public ASConstString {};
struct ASStringHashFunctor;
class InteractiveObject;
class AvmInteractiveObjBase;
class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};
class AvmInteractiveObjBase {
public:
    virtual ~AvmInteractiveObjBase();
};
class ASMovieRootBase : public RefCountImplCore {
    MovieImpl* pMovieImpl;
    Ptr<ASSupport> pASSupport;
    unsigned char AVMVersion;
};
template<class T> class LogBase {
public:
    virtual ~LogBase();
};
class ResourceId { unsigned Id; };
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase> {
    struct GeomDataType;
    struct PerspectiveDataType;
    struct IndirectTransformDataType;
    ASMovieRootBase* pASRoot;
    ResourceId Id;
    int Depth;
    unsigned CreateFrame;
    union { InteractiveObject* pParent; DisplayObjectBase* pParentChar; };
    float LastHitTestX, LastHitTestY;
    Ptr<Render::TreeNode> pRenNode;
    GeomDataType* pGeomData;
    PerspectiveDataType* pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    unsigned short ClipDepth, Flags;
    unsigned char BlendMode, AvmObjOffset;
protected:
    AvmDisplayObjBase* GetAvmObj() {
        // BindAvmObj stores the distance to the embedded AVM object in four-byte units.
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<char*>(this) + sizeof(uint32_t) * AvmObjOffset);
    }
};
class DisplayObject : public DisplayObjectBase {};
class InteractiveObject : public DisplayObject {
public:
    AvmInteractiveObjBase* GetAvmIntObj() { return GetAvmObj()->ToAvmInteractiveObjBase(); }
};
class DisplayObjContainer : public InteractiveObject {};
class KeyboardState {
public:
    class IListener {
    public:
        virtual ~IListener();
    };
};
enum FocusMovedType : int;
struct ProcessFocusKeyInfo;
namespace AS3 {
class ASVM;
class MemoryContextImpl;
class VMAppDomain;
class Object;
class Traits;
class WeakProxy;
struct ThunkInfo;
class Value {
    unsigned flags;
    WeakProxy* weakProxy;
    struct VU {
        union { Object* object; const ThunkInfo* thunk; unsigned index; } first;
        union { Object* receiver; const Traits* traits; } second;
    } value;
};
class FlashUI {
    unsigned state;
    bool needToCheckOpCode;
public:
    virtual ~FlashUI();
};
class EventChains {
    typedef ArrayLH<WeakPtr<DisplayObject>, 2, ArrayDefaultPolicy> Chain;
    Hash<int, AutoPtr<Chain>, IdentityHash<int>, AllocatorLH<int, 2> > chains;
};
class Stage : public DisplayObjContainer {};
namespace Instances { namespace fl_display { class DisplayObject; }}
template<class T> class SPtr { T* pointer; };
class AvmDisplayObj : public AvmDisplayObjBase {
    typedef Instances::fl_display::DisplayObject ASObject;
    SPtr<ASObject> collectible;
    ASObject* raw;
    GFx::DisplayObject* displayObject;
    char* className;
    VMAppDomain* appDomain;
    unsigned char flags;
};
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase {};
inline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* object)
{
    return object ? static_cast<AvmInteractiveObj*>(object->GetAvmIntObj()) : 0;
}

class MovieRoot : public ASMovieRootBase, public FlashUI, public KeyboardState::IListener {
    struct ActionEntry;
    class ActionQueueType {
        struct Level { ActionEntry* first; ActionEntry* insertAfter; ActionEntry* last; };
        Level levels[7];
        unsigned modificationCount;
        ActionEntry* freeList;
        unsigned freeEntries;
        MemoryHeap* pHeap;
    };
    Ptr<MemoryContextImpl> pMemContext;
    AutoPtr<ASVM> pAVM;
    Value externalInterfaceRetVal;
    unsigned lastCollectionFrame, collectionCount;
    Hash<ASString, Value, ASStringHashFunctor, AllocatorLH<ASString, 324> >* invokeAliases;
    ActionQueueType actionQueue;
    EventChains eventChains;
    Ptr<Stage> pStage;
public:
    virtual bool NotifyOnFocusChange(InteractiveObject* from, InteractiveObject* to,
        unsigned controller, FocusMovedType moved, ProcessFocusKeyInfo* keyInfo);
};

// Dispatches the cancellable keyFocusChange or mouseFocusChange event on the old target.
extern "C" bool FUN_1420bba00(AvmInteractiveObj*, InteractiveObject*, unsigned, FocusMovedType, ProcessFocusKeyInfo*);

// src: PC_PDB_2019 0x1420b9990
bool MovieRoot::NotifyOnFocusChange(InteractiveObject* from, InteractiveObject* to,
    unsigned controller, FocusMovedType moved, ProcessFocusKeyInfo* keyInfo)
{
    AvmInteractiveObj* target = from ? ToAvmInteractiveObj(from) : ToAvmInteractiveObj(pStage.GetPtr());
    return FUN_1420bba00(target, to, controller, moved, keyInfo);
}
}}}
}   // namespace f4m_1420b9990

// @f4 0x1420b9a00
namespace f4m_1420b9a00 {
struct Object;

struct Object
{
    uint8_t pad0[0x150];
    unsigned char m150; // +0x150
};

void FUN_1420c32c0(void*, int);

void FUN_1420b9a00(Object* apArg1)
{
    FUN_1420c32c0(&apArg1->m150, 0x1000014);
}
}   // namespace f4m_1420b9a00

// @f4 0x1420b9a20
namespace f4m_1420b9a20 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_14210abb0(void*);

void FUN_1420b9a20(Object* apArg1)
{
    FUN_14210abb0(apArg1->m10);
}
}   // namespace f4m_1420b9a20

// @f4 0x1420b9a30
namespace f4m_1420b9a30 {
// Empty stub: returns immediately without touching any state.
void FUN_1420b9a30() {
}
}   // namespace f4m_1420b9a30

// @f4 0x1420b9c20
namespace f4m_1420b9c20 {
// Empty stub: returns immediately without touching any state.
void FUN_1420b9c20() {
}
}   // namespace f4m_1420b9c20

// @f4 0x1420b9c30
namespace f4m_1420b9c30 {
struct Source_1420b9c30
{
    uint64_t unk00;              
    uint32_t type;               
    uint32_t unk0c;              
};

struct Object_1420b9c30
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint32_t counter18;          
    uint32_t unk1c;              
    uint32_t flags20;            
    uint32_t unk24;              
};

void FUN_14210ebf0(Object_1420b9c30* parent, Source_1420b9c30* source, Object_1420b9c30* object);

void FUN_1420b9c30(void* unused, Source_1420b9c30* source, Object_1420b9c30* object)
{
    int type = source->type & 0x8f;

    switch (type)
    {
    case 6:
        ++object->counter18;
        break;
    case 7:
        return FUN_14210ebf0((Object_1420b9c30*)((char*)object - 0x18), source, object);
    case 8:
    case 9:
    case 10:
        object->flags20 = (object->flags20 + 1) & 0x8fbfffffu;
        break;
    case 11:
        object = (Object_1420b9c30*)((uintptr_t)object & ~(uintptr_t)2);
        object->flags20 = (object->flags20 + 1) & 0x8fbfffffu;
        break;
    default:
        break;
    }
}
}   // namespace f4m_1420b9c30

// @f4 0x1420b9c80
namespace f4m_1420b9c80 {
// void Scaleform::GFx::Value::ObjectInterface::ObjectRelease(Scaleform::GFx::Value* val, void* pobj)
// src: PC_PDB_2019 0x1420b9c80
namespace Scaleform {

class RefCountVImpl
{
public:
    void FUN_14210ec90(); // RefCountVImpl::Release
};

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    char pad[0x18];
    int RefCount;
};

namespace AS3 {
template <int Stat> class RefCountBaseGC
{
private:
    void ReleaseInternal() const;
public:
    void Release() const
    {
        if ((RefCount & 0x3FFFFF) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
    char pad[0x20];
    mutable unsigned int RefCount;
};
}

class Value
{
public:
    enum ValueType
    {
        VT_String = 6, VT_StringW = 7, VT_Object = 8, VT_Array = 9, VT_DisplayObject = 10, VT_Closure = 11,
        VT_TypeMask = 0x8F
    };
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* val, void* pobj);
    };
    void* pObjectInterface;
    unsigned int Type;
    ValueType GetType() const { return ValueType(Type & VT_TypeMask); }
};

// src: PC_PDB_2019 0x1420b9c80
void Value::ObjectInterface::ObjectRelease(Value* val, void* pobj)
{
    switch (val->GetType())
    {
    case VT_String:
        ((ASStringNode*)pobj)->Release();
        break;
    case VT_StringW:
        ((RefCountVImpl*)((char*)pobj - 0x18))->FUN_14210ec90();
        break;
    case VT_Closure:
        pobj = (void*)((unsigned __int64)pobj & ~(unsigned __int64)2);
        // fall through
    case VT_Object:
    case VT_Array:
    case VT_DisplayObject:
        ((AS3::RefCountBaseGC<328>*)pobj)->Release();
        break;
    default:
        break;
    }
}

}}
}   // namespace f4m_1420b9c80

// @f4 0x1420b9ce0
namespace f4m_1420b9ce0 {
// Empty stub: returns immediately without touching any state.
void FUN_1420b9ce0() {
}
}   // namespace f4m_1420b9ce0

// @f4 0x1420b9fd0
namespace f4m_1420b9fd0 {
// Empty stub: returns immediately without touching any state.
void FUN_1420b9fd0() {
}
}   // namespace f4m_1420b9fd0

// @f4 0x1420b9fe0
namespace f4m_1420b9fe0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b9fe0()
{
    return true;
}
}   // namespace f4m_1420b9fe0

// @f4 0x1420b9ff0
namespace f4m_1420b9ff0 {
namespace Scaleform { namespace GFx {
class TextField {
public:
    intptr_t GetCaretIndex() const;
};
class AvmTextFieldBase {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void VUnk018();
    virtual void VUnk019();
    virtual void VUnk020();
    virtual void VUnk021();
    virtual void VUnk022();
    virtual void VUnk023();
    virtual void VUnk024();
    virtual void VUnk025();
    virtual void VUnk026();
    virtual void VUnk027();
    virtual bool OnCharEvent(wchar_t wcharCode, unsigned controllerIdx);
    virtual bool InsertChars(uintptr_t pos, uintptr_t len, const wchar_t* pstr, unsigned controllerIdx);
};
namespace AS3 {
class AvmInteractiveObj {
public:
    virtual ~AvmInteractiveObj();
    uint64_t unk08;
    uint64_t unk10;
    TextField* pDispObj;   // 18
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};
class AvmTextField : public AvmInteractiveObj, public AvmTextFieldBase {
public:
    TextField* GetTextField() const { return pDispObj; }
    virtual bool OnCharEvent(wchar_t wcharCode, unsigned controllerIdx);
};
}
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1420b9ff0
bool AS3::AvmTextField::OnCharEvent(wchar_t wcharCode, unsigned controllerIdx) {
    return InsertChars(GetTextField()->GetCaretIndex(), 1, &wcharCode, controllerIdx);
}
}   // namespace f4m_1420b9ff0
