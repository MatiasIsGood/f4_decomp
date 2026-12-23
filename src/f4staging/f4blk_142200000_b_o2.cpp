// src/f4staging/f4blk_142200000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x14220b080
namespace f4m_14220b080 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Input.cpp, EventId::ConvertKeyCodeToAscii
// src: PC_PDB_2019 0x14220b080

typedef unsigned char UByte;
typedef unsigned long UInt32;

namespace Scaleform {

class KeyModifiers {
public:
    UByte States;
    bool IsShiftPressed() const { return (States & 0x01) != 0; }
    bool IsCapsToggled() const  { return (States & 0x08) != 0; }
};

namespace GFx {

extern const UByte DAT_142ecb360[80];
extern const UByte DAT_142ecb3b0[80];
extern const UByte DAT_142ecb400[40];
extern const UByte DAT_142ecb428[40];

class EventId {
public:
    UInt32 Id;
    UInt32 WcharCode;
    UInt32 KeyCode;
    UByte  AsciiCode;
    UByte  unk0d, unk0e, unk0f;
    UByte  RollOverCnt;
    char   ControllerIndex;
    KeyModifiers KeysState;
    UByte ConvertKeyCodeToAscii() const;
};

}  // namespace GFx
}  // namespace Scaleform

UByte Scaleform::GFx::EventId::ConvertKeyCodeToAscii() const
{
    UByte asciiCode = 0;
    bool shift = KeysState.IsShiftPressed();
    if (KeysState.IsCapsToggled())
        shift = !shift;

    if (KeyCode >= 32 && KeyCode <= 80 + 32)
    {
        if (!shift)
            asciiCode = DAT_142ecb360[KeyCode - 32];
        else
            asciiCode = DAT_142ecb3b0[KeyCode - 32];
    }
    else if (KeyCode >= 186 && KeyCode <= 80 + 186)
    {
        if (!shift)
            asciiCode = DAT_142ecb400[KeyCode - 186];
        else
            asciiCode = DAT_142ecb428[KeyCode - 186];
    }
    return asciiCode;
}
}   // namespace f4m_14220b080

// @f4 0x14220b0f0
namespace f4m_14220b0f0 {
struct EventId_14220b0f0 {
    unsigned long long unk00;
    unsigned int keyCode;
    unsigned char asciiCode;
};

// src: PC_PDB_2019 0x14220b0f0
int fn_14220b0f0(const EventId_14220b0f0* ev) {
    int res = 0;
    switch (ev->keyCode) {
    case 37: res = 1; break;
    case 39: res = 2; break;
    case 36: res = 3; break;
    case 35: res = 4; break;
    case 45: res = 5; break;
    case 46: res = 6; break;
    case 8:  res = 8; break;
    case 13: res = 13; break;
    case 38: res = 14; break;
    case 40: res = 15; break;
    case 33: res = 16; break;
    case 34: res = 17; break;
    case 9:  res = 18; break;
    case 27: res = 19; break;
    default:
        if (ev->asciiCode >= 0x20) {
            res = ev->asciiCode;
        }
        break;
    }
    return res;
}
}   // namespace f4m_14220b0f0

// @f4 0x14220b220
namespace f4m_14220b220 {
// src: REASONED: the weak-pointer slot destructor — drops the last strong reference through
// the global reference manager; the map's own name is a template instantiation.

class WeakTarget
{
public:
    int m_refCount;   // +0x00
};

class RefCountManager
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Release(WeakTarget* pTarget);   // +0x60
};

extern RefCountManager* DAT_146577eb0;

struct WeakPtrTo
{
    WeakTarget* pObject;   // +0x00
};

void FUN_14220b220(WeakPtrTo* self)
{
    WeakTarget* pTarget = self->pObject;
    if (!pTarget)
        return;
    if (--pTarget->m_refCount != 0)
        return;
    DAT_146577eb0->Release(pTarget);
}
}   // namespace f4m_14220b220

// @f4 0x14220b240
namespace f4m_14220b240 {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* FUN_14220b240(Object* object)
{
    return &object->unk08;
}
}   // namespace f4m_14220b240

// @f4 0x14220b250
namespace f4m_14220b250 {
// FUN_14220b250: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_14220b250(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_14220b250

// @f4 0x14220b260
namespace f4m_14220b260 {
namespace Scaleform
{
    namespace Render
    {
        template <typename T>
        struct Point
        {
            T x;
            T y;
        };
    }

    namespace GFx
    {
        class InputEventsQueueEntry
        {
        public:
            enum QueueEntryType
            {
                QE_Mouse = 0
            };

            struct MouseEntry
            {
                float PosX;
                float PosY;
                uint16_t ButtonsState;
                int8_t WheelScrollDelta;
                uint8_t Flags;
                uint8_t MouseIndex;
            };

            union Entry
            {
                MouseEntry mouseEntry;
                uint64_t raw[9];
            };

            QueueEntryType t;
            Entry u;
        };

        class InputEventsQueue
        {
        public:
            enum { Queue_Length = 100 };

            InputEventsQueueEntry Queue[Queue_Length];
            size_t StartPos;
            size_t UsedEntries;
            Render::Point<float> LastMousePos[1];
            uint32_t LastMousePosMask;

            const InputEventsQueueEntry* GetEntry();
        };

        // src: PC_PDB_2019 0x14220b260
        const InputEventsQueueEntry* InputEventsQueue::GetEntry()
        {
            if (UsedEntries == 0)
            {
                if ((LastMousePosMask & 1) != 0)
                {
                    size_t idx = StartPos;
                    if (idx >= Queue_Length)
                        idx -= Queue_Length;
                    UsedEntries = 1;
                    InputEventsQueueEntry* pe = &Queue[idx];
                    pe->t = InputEventsQueueEntry::QE_Mouse;
                    pe->u.mouseEntry.MouseIndex = 0;
                    pe->u.mouseEntry.PosX = LastMousePos[0].x;
                    uint32_t yBits = *(const uint32_t*)&LastMousePos[0].y;
                    pe->u.mouseEntry.ButtonsState = 0;
                    *(uint32_t*)&pe->u.mouseEntry.PosY = yBits;
                    pe->u.mouseEntry.Flags = 0x40;
                    LastMousePosMask &= ~1u;
                }
                if (UsedEntries == 0)
                    return nullptr;
            }

            size_t pos = StartPos;
            size_t next = pos + 1;
            --UsedEntries;
            if (next == Queue_Length)
                next = 0;
            StartPos = next;
            return &Queue[pos];
        }
    }
}
}   // namespace f4m_14220b260

// @f4 0x14220b310
namespace f4m_14220b310 {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* FUN_14220b310(Object* object)
{
    return &object->unk08;
}
}   // namespace f4m_14220b310

// @f4 0x14220b320
namespace f4m_14220b320 {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* FUN_14220b320(Object* object)
{
    return &object->unk08;
}
}   // namespace f4m_14220b320

// @f4 0x14220b330
namespace f4m_14220b330 {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* FUN_14220b330(Object* object)
{
    return &object->unk08;
}
}   // namespace f4m_14220b330

// @f4 0x14220b480
namespace f4m_14220b480 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
class InteractiveObject;
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
class WeakPtrProxy;

template <class C>
class WeakPtr
{
    Ptr<WeakPtrProxy> pProxy;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14220b480
template <>
void ArrayDataBase<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, AllocatorLH<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>*)Allocator::Realloc(Data, sizeof(Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>) * newCapacity);
        } else {
            Data = (Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_14220b480

// @f4 0x14220b520
namespace f4m_14220b520 {
void FUN_14220b520(int64_t argument1)
{
  *(uint8_t *)(argument1 + 0x4c) = *(uint8_t *)(argument1 + 0x4c) & 0xe0;
  *(uint32_t *)(argument1 + 0x40) = 0xffffffff;
  *(uint64_t *)(argument1 + 0x44) = 0;
  *(uint64_t *)(argument1 + 0x30) = 0;
  *(uint64_t *)(argument1 + 0x38) = 0;
  return;
}
}   // namespace f4m_14220b520

// @f4 0x14220b540
namespace f4m_14220b540 {
namespace Scaleform {
namespace GFx { class InteractiveObject; }
struct ArrayDefaultPolicy {};
template <class C>
class WeakPtr {
public:
    WeakPtr() : pProxy(0) {}
    void* pProxy;
};
template <class T, int SID>
struct AllocatorLH {
    static void Construct(T* p) { ::new (p) T(); }
    static void ConstructArray(T* p, size_t count) {
        for (size_t i = 0; i < count; ++i, ++p)
            Construct(p);
    }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;
    void Resize(size_t newSize) {
        size_t oldSize = this->Size;
        this->ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};
template <class ArrayDataT>
class ArrayBase {
public:
    void Resize(size_t newSize);
    ArrayDataT Data;
};
}

using namespace Scaleform;
typedef WeakPtr<GFx::InteractiveObject> WeakObj;
typedef ArrayData<WeakObj, AllocatorLH<WeakObj, 2>, ArrayDefaultPolicy> WeakArrayData;

// src: PC_PDB_2019 0x14220b540
template <>
void ArrayBase<WeakArrayData>::Resize(size_t newSize) {
    Data.Resize(newSize);
}
}   // namespace f4m_14220b540

// @f4 0x14220b5a0
namespace f4m_14220b5a0 {
struct Object
{
    void** elements;
    uint64_t count;
};

void FUN_14220b600(Object* object, Object* other, uint64_t count);

void FUN_14220b5a0(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    FUN_14220b600(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_14220b5a0

// @f4 0x14220b600
namespace f4m_14220b600 {
// Scaleform array storage (SF_Array.h): resizing an array without constructing new elements; shrinking destroys
// the dropped elements (last first) and may release memory, growing reserves 25% extra.

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return DAT_146577eb0->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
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
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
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
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

class WeakPtrProxy
{
public:
    void Release()
    {
        if (--RefCount == 0)
            Memory::Free(this);
    }

    int RefCount;
    void* pObject;
};

template <class C>
class WeakPtr
{
public:
    Ptr<WeakPtrProxy> pProxy;
};

namespace GFx { class InteractiveObject; }

// src: PC_PDB_2019 0x14220b600
template void ArrayDataBase<WeakPtr<GFx::InteractiveObject>, AllocatorLH<WeakPtr<GFx::InteractiveObject>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

}
}   // namespace f4m_14220b600

// @f4 0x14220b6c0
namespace f4m_14220b6c0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Input.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14220b6c0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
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
class SysAllocPaged : public SysAllocBase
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
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *DAT_146577eb0;
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
              void operator delete(void *p) { ; Scaleform::Memory::Free((p)); }
};
}
namespace Scaleform {
class   WeakPtrProxy;
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
public:
    WeakPtrProxy*  CreateWeakProxy() const;
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline void    Clear()
    {
        if (pObject) pObject->Release();
        pObject = 0;
    }
};
class WeakPtrProxy : public NewOverrideBase<Stat_Default_Mem>
{
public:
    inline void  Release()
    {
        RefCount--;
        if (RefCount == 0)
            delete this;
    }
private:
    int                         RefCount;
};
template<class C>
class WeakPtr
{
public:
    inline void    operator = (C* ptr)
    {
        if (ptr)
        {
            pProxy = *ptr->CreateWeakProxy();
        }
        else
        {
            pProxy.Clear();
        }
    }
private:
    mutable Ptr<WeakPtrProxy> pProxy;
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
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p)
    {
        ::new(p) T;
    }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i=0; i< count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Resize(UPInt newSize)       { Data.Resize(newSize); }
    ValueType& operator [] (UPInt index)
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
}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
};
class DisplayObject : public DisplayObjectBase
{
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
};
}}
namespace Scaleform { namespace GFx {
class InputEventsQueueEntry
{
};
class MouseState
{
protected:
    mutable WeakPtr<InteractiveObject>    TopmostEntity;
    mutable WeakPtr<InteractiveObject>    PrevTopmostEntity;
    mutable WeakPtr<InteractiveObject>    ActiveEntity;
    mutable ArrayLH<WeakPtr<InteractiveObject> > MouseButtonDownEntities;
public:
    void SetMouseButtonDownEntity(unsigned buttonIdx, InteractiveObject* pch);
};
}}
namespace Scaleform { namespace GFx {
void MouseState::SetMouseButtonDownEntity(unsigned buttonIdx, InteractiveObject* pch)
{
    if (buttonIdx >= MouseButtonDownEntities.GetSize())
        MouseButtonDownEntities.Resize(buttonIdx + 1);
    MouseButtonDownEntities[buttonIdx] = pch;
}
}}
}   // namespace f4m_14220b6c0

// @f4 0x14220b7b0
namespace f4m_14220b7b0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Input.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14220b7b0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef char                SInt8;
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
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
}
namespace Scaleform {
class   WeakPtrProxy;
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
template<class C>
class WeakPtr
{
private:
    mutable Ptr<WeakPtrProxy> pProxy;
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
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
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
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline void SetPoint(const Point<T> &pt)   { SetPoint(pt.x, pt.y); }
    inline const Point<T>& operator = (const Point<T> &pt) { SetPoint(pt); return *this; }
};
template <class T>
class RectData
{
};
typedef Point<float> PointF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
namespace GFx {
using Render::PointF;
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
};
class DisplayObject : public DisplayObjectBase
{
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
};
}}
namespace Scaleform { namespace GFx {
class InputEventsQueueEntry
{
public:
    typedef UInt16 ButtonsStateType;
    enum MouseButtonFlags
    {
        MouseButton_Released = 0x80,
        MouseButton_Move     = 0x40,
        MouseButton_Wheel    = 0x20
    };
    enum QueueEntryType
    {
        QE_Mouse,
        QE_Key,
        QE_Touch,
        QE_Gesture,
        QE_AnalogGamePad,
		QE_Accelerometer,
		QE_Geolocation,
		QE_Status
    } t;
    struct MouseEntry
    {
        float               PosX, PosY;
        ButtonsStateType    ButtonsState;
        SInt8               WheelScrollDelta;
        UInt8               Flags;
        PointF GetPosition() const   { return PointF(PosX, PosY); }
        bool IsButtonsStateChanged() const  { return ButtonsState != 0; }
        bool IsAnyButtonReleased() const
        {
            return !(Flags & MouseButton_Move) &&
                (Flags & MouseButton_Released) && ButtonsState != 0;
        }
        bool IsMouseWheel() const     { return (Flags & MouseButton_Wheel) != 0; }
    };
    struct KeyEntry
    {
    };
    struct GamePadAnalogEntry
    {
    };
    struct TouchEntry
    {
    };
    struct GestureEntry
    {
    };
	struct AccelerometerEntry
    {
        double  Timestamp;
    };
	struct GeolocationEntry
    {
    };
	struct StatusEntry
    {
    };
    union Entry
    {
        MouseEntry      mouseEntry;
        KeyEntry        keyEntry;
        TouchEntry      touchEntry;
        GestureEntry    gestureEntry;
        GamePadAnalogEntry  gamepadAnalogEntry;
		AccelerometerEntry accelerometerEntry;
		GeolocationEntry geolocationEntry;
		StatusEntry statusEntry;
    } u;
    const MouseEntry& GetMouseEntry() const { return u.mouseEntry; }
};
class InputEventsQueue
{
public:
    typedef InputEventsQueueEntry                    QueueEntry;
};
class MouseState
{
public:
    typedef UInt16 ButtonsStateType;
    enum MouseButtonMask
    {
        MouseButton_Left   = 1,
        MouseButton_Right  = 2,
        MouseButton_Middle = 4,
        MouseButton_MaxNum = (sizeof(ButtonsStateType)*8),
        MouseButton_LastButton = (1 << (MouseButton_MaxNum - 1)),
        MouseButton_AllMask    = ((1 << MouseButton_MaxNum) - 1)
    };
protected:
    mutable WeakPtr<InteractiveObject>    TopmostEntity;
    mutable WeakPtr<InteractiveObject>    PrevTopmostEntity;
    mutable WeakPtr<InteractiveObject>    ActiveEntity;
    mutable ArrayLH<WeakPtr<InteractiveObject> > MouseButtonDownEntities;
    unsigned    CurButtonsState;
    unsigned    PrevButtonsState;
    PointF      LastPosition;
    unsigned    mPresetCursorType;
    unsigned    CursorType;
    int         WheelDelta;
    bool        TopmostEntityIsNull           :1;
    bool        PrevTopmostEntityWasNull      :1;
    bool        MouseInsideEntityLast         :1;
    bool        MouseMoved                    :1;
    bool        Activated                     :1;
public:
    void UpdateState(const InputEventsQueue::QueueEntry&);
};
}}
namespace Scaleform { namespace GFx {
void MouseState::UpdateState(const InputEventsQueue::QueueEntry& qe)
{
    Activated = true;
    PrevButtonsState = CurButtonsState;
    if (qe.GetMouseEntry().IsButtonsStateChanged())
    {
        if (qe.GetMouseEntry().IsAnyButtonReleased())
        {
            CurButtonsState &= (~(qe.GetMouseEntry().ButtonsState & MouseButton_AllMask));
        }
        else
        {
            unsigned bs = qe.GetMouseEntry().ButtonsState;
            CurButtonsState |= (bs & MouseButton_AllMask);
        }
    }
    if (qe.GetMouseEntry().IsMouseWheel())
        WheelDelta = qe.GetMouseEntry().WheelScrollDelta;
    else
        WheelDelta = 0;
    if (((int)qe.GetMouseEntry().GetPosition().x != (int)LastPosition.x ||
        (int)qe.GetMouseEntry().GetPosition().y != (int)LastPosition.y))
        MouseMoved = true;
    else
        MouseMoved = false;
    LastPosition  = qe.GetMouseEntry().GetPosition();
}
}}
}   // namespace f4m_14220b7b0

// @f4 0x14220b850
namespace f4m_14220b850 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_14220b850 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14220b850 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14220b850 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14220b850 DAT_14657f5e0;

struct UnboxArg_14220b850 {
    VM_14220b850* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14220b850(VM_14220b850& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14220b850
void FUN_14220b850(
    const void*,
    VM_14220b850& vm,
    const ThunkInfo_14220b850& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14220b850 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657f5e0.adj;
        DAT_14657f5e0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14220b850

// @f4 0x14220be00
namespace f4m_14220be00 {
// Scaleform GFx AS3 method thunk: converts the first argument to an unsigned integer and, unless that
// raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value
{
public:
    void* GetObject() const { return value; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

inline void Coerce(const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(const Value& v, unsigned long& result) { v.Convert2UInt32(result); }

// Converted arguments of a one-argument native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
            Coerce(argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_events { 
class KeyboardEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::KeyboardEvent::*DAT_14657f030)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x14220be00
template <>
void ThunkFunc1<Instances::fl_events::KeyboardEvent, 11, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_events::KeyboardEvent* obj = static_cast<Instances::fl_events::KeyboardEvent*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_14657f030)(args.Result, args.a0);
}
}   // namespace f4m_14220be00

// @f4 0x14220bee0
namespace f4m_14220bee0 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool FUN_142086f10(void* buffer);
extern int32_t DAT_14657f7a8;
extern void (*DAT_14657f7a0)(uint64_t target, void* context, uint32_t flag);

void FUN_14220bee0(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657f7a0(target + DAT_14657f7a8, context, flag);
}
}   // namespace f4m_14220bee0

// @f4 0x14220bf40
namespace f4m_14220bf40 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_14220bf40 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14220bf40 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14220bf40 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14220bf40 DAT_14657ebc0;

struct UnboxArg_14220bf40 {
    VM_14220bf40* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14220bf40(VM_14220bf40& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14220bf40
void FUN_14220bf40(
    const void*,
    VM_14220bf40& vm,
    const ThunkInfo_14220bf40& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14220bf40 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657ebc0.adj;
        DAT_14657ebc0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14220bf40

// @f4 0x14220bfd0
namespace f4m_14220bfd0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657f508;
extern void (*DAT_14657f500)(uint64_t, void*, Object*, void*);

void FUN_14220bfd0(int32_t first, void* second, Object* object, void* value)
{
    DAT_14657f500(DAT_14657f508 + object->unknown010, value, object, value);
}
}   // namespace f4m_14220bfd0

// @f4 0x14220bff0
namespace f4m_14220bff0 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool FUN_142086f10(void* buffer);
extern int32_t DAT_14657edd8;
extern void (*DAT_14657edd0)(uint64_t target, void* context, uint32_t flag);

void FUN_14220bff0(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657edd0(target + DAT_14657edd8, context, flag);
}
}   // namespace f4m_14220bff0
