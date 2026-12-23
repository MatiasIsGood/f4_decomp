// src/f4staging/f4blk_1422f0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1422f7150
namespace f4m_1422f7150 {
extern void FUN_1422f7190(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1422f7150(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  FUN_1422f7190((uint64_t)(argument1), (uint64_t)(0), (uint64_t)(*(uint64_t *)(argument1 + 8)), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_1422f7150

// @f4 0x1422f7170
namespace f4m_1422f7170 {
extern void FUN_1422f7230(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1422f7170(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  FUN_1422f7230((uint64_t)(argument1), (uint64_t)(0), (uint64_t)(*(uint64_t *)(argument1 + 8)), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_1422f7170

// @f4 0x1422f7190
namespace f4m_1422f7190 {
// src: PC_PDB_2019 0x1422f7190

struct KME
{
    unsigned char pad[16];
};

struct ArgArray
{
    KME* data;
};

typedef int (__cdecl *LessFn)(KME const&, unsigned int);

unsigned __int64 FUN_1422f7190(
    ArgArray const& arr,
    unsigned __int64 start,
    unsigned __int64 end,
    unsigned int const& val,
    LessFn less)
{
    __int64 count = (__int64)(end - start);
    while (count > 0)
    {
        __int64 half = count >> 1;
        unsigned __int64 mid = start + half;
        if (less(arr.data[mid], val))
        {
            start = mid + 1;
            count -= half + 1;
        }
        else
            count = half;
    }
    return start;
}
}   // namespace f4m_1422f7190

// @f4 0x1422f7230
namespace f4m_1422f7230 {
struct TextKeyMapKeyMapEntry {
    uint32_t Action;
    uint32_t KeyCode;
    uint32_t SpecKeysPressed;
    uint32_t mState;
};

struct TextKeyMapKeyMapEntryArray {
    TextKeyMapKeyMapEntry* Data;
};

// src: PC_PDB_2019 0x1422f7230
uint64_t FUN_1422f7230(const TextKeyMapKeyMapEntryArray& arr, uint64_t start, uint64_t end,
                       const TextKeyMapKeyMapEntry& val,
                       int (*less)(const TextKeyMapKeyMapEntry&, const TextKeyMapKeyMapEntry&))
{
    int64_t count = (int64_t)(end - start);
    if (count > 0) {
        while (count > 0) {
            int64_t half = count >> 1;
            uint64_t mid = (uint64_t)half + start;
            if (less(arr.Data[mid], val)) {
                start = mid + 1;
                count -= half + 1;
            } else {
                count = half;
            }
        }
    }
    return start;
}
}   // namespace f4m_1422f7230

// @f4 0x1422f7370
namespace f4m_1422f7370 {
extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142ee8d50[];

struct RefCountImplCore
{
    void* volatile vftable;
    uint32_t volatile RefCount;
};

struct State : RefCountImplCore
{
    uint32_t volatile StateType;
};

struct WStringBuffer
{
    uint64_t volatile Data;
    uint64_t volatile Length;
    uint64_t volatile Capacity;
    uint64_t volatile Extra;
};

struct Clipboard : State
{
    WStringBuffer PlainText;
    void* volatile pStyledText;

    Clipboard* FUN_1422f7370();
};

Clipboard* Clipboard::FUN_1422f7370()
{
    StateType = 0x19;
    vftable = (void*)DAT_142d274a0;
    RefCount = 1;
    vftable = (void*)DAT_142ee8d50;
    PlainText.Data = 0;
    PlainText.Length = 0;
    PlainText.Capacity = 0;
    PlainText.Extra = 0;
    pStyledText = 0;
    return this;
}
}   // namespace f4m_1422f7370

// @f4 0x1422f73b0
namespace f4m_1422f73b0 {
// src: PC_PDB_2019 0x1422f73b0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace Scaleform { namespace GFx { namespace TextKeyMap { enum KeyAction : int; } } }
namespace Scaleform { namespace GFx { namespace TextKeyMap { enum KeyState : int; } } }

struct Scaleform_GFx_TextKeyMap_KeyAction
{
    Scaleform_GFx_TextKeyMap_KeyAction(uint32_t aunk00) : unk00(aunk00) {}

    uint32_t unk00;   // 00
};

struct Scaleform_GFx_TextKeyMap_KeyState
{
    Scaleform_GFx_TextKeyMap_KeyState(uint32_t aunk00) : unk00(aunk00) {}

    uint32_t unk00;   // 00
};

namespace Scaleform {
namespace GFx {
namespace TextKeyMap {
class KeyMapEntry
{
public:
    KeyMapEntry(Scaleform::GFx::TextKeyMap::KeyAction, unsigned int, unsigned char, Scaleform::GFx::TextKeyMap::KeyState);

    Scaleform_GFx_TextKeyMap_KeyAction Action;   // 00 Scaleform::GFx::TextKeyMap::KeyAction
    unsigned int KeyCode;   // 04
    unsigned int SpecKeysPressed;   // 08
    Scaleform_GFx_TextKeyMap_KeyState mState;   // 0C Scaleform::GFx::TextKeyMap::KeyState
};
}
}
}


Scaleform::GFx::TextKeyMap::KeyMapEntry::KeyMapEntry(Scaleform::GFx::TextKeyMap::KeyAction ka, unsigned int kc, unsigned char specKeys, Scaleform::GFx::TextKeyMap::KeyState ks)
    : Action((uint32_t)ka), KeyCode((unsigned int)kc), SpecKeysPressed((unsigned int)specKeys), mState((uint32_t)ks)
{
}
}   // namespace f4m_1422f73b0

// @f4 0x1422f73d0
namespace f4m_1422f73d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x4];
    unsigned int m4; // +0x4
};


Object* FUN_1422f73d0(Object* apArg1)
{
    apArg1->m4 = 0xffffffff;
    return apArg1;
}
}   // namespace f4m_1422f73d0

// @f4 0x1422f73e0
namespace f4m_1422f73e0 {
// Scaleform::GFx::Resource vftable
extern const void* const DAT_142eafc20[];
// Scaleform::GFx::TextFieldDef vftable
extern const void* const DAT_142ee8db0[];

namespace Scaleform
{
    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}

        volatile T Value;
    };

    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    public:
        AtomicInt() {}
    };

    class StringLH
    {
    public:
        StringLH();

        void* pData;
    };

    namespace Render
    {
        template <class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            T Width, Height;
        };

        template <class T>
        class Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}
            Rect(T left, T top, const Size<T>& sz) : x1(left), y1(top), x2(left + sz.Width), y2(top + sz.Height) {}
            void SetRect(T left, T top, const Size<T>& sz)
            {
                x2 = left + sz.Width;
                y2 = top + sz.Height;
                x1 = left;
                y1 = top;
            }

            T x1, y1, x2, y2;
        };

        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            Color() {}
            void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };
    }

    namespace GFx
    {
        class ResourceLib;
        class FontResource;

        // Stand-in without virtuals: the game's Resource vftable (DAT_142eafc20) has no
        // symbol-map name, so the ctor stores it by hand.
        class Resource
        {
        public:
            Resource() : vfptr(DAT_142eafc20)
            {
                RefCount.Value = 1;
                pLib = 0;
            }

            const void* const* vfptr;
            AtomicInt<int> RefCount;
            ResourceLib* pLib;
        };

        class ResourceId
        {
        public:
            enum
            {
                InvalidId = 1 << 18
            };

            ResourceId() : Id(InvalidId) {}
            ResourceId(unsigned id) : Id(id) {}

            unsigned Id;
        };

        template <class T>
        class ResourcePtr
        {
        public:
            enum HandleType
            {
                RP_Ptr,
                RP_Index
            };

            ResourcePtr() : HType(RP_Ptr), pResource(0) {}
            ResourcePtr(T* p) : HType(RP_Ptr), pResource(p) {}

            HandleType HType;
            T* pResource;
        };

        class CharacterDef : public Resource
        {
        public:
            CharacterDef() {}

            ResourceId Id;
        };

        struct TextFieldDef : public CharacterDef
        {
            enum alignment
            {
                ALIGN_LEFT
            };

            TextFieldDef();

            ResourcePtr<FontResource> pFont;
            ResourceId FontId;
            StringLH FontClass;
            Render::Rect<float> TextRect;
            float TextHeight;
            Render::Color ColorV;
            int MaxLength;
            float LeftMargin;
            float RightMargin;
            float Indent;
            float Leading;
            StringLH DefaultText;
            StringLH VariableName;
            unsigned short Flags;
            alignment Alignment;
        };

        // src: PC_PDB_2019 0x1422f73e0
        TextFieldDef::TextFieldDef()
            : pFont((vfptr = DAT_142ee8db0, (FontResource*)0)), FontId(0), TextHeight(1.0f), MaxLength(0), LeftMargin(0), RightMargin(0), Indent(0), Leading(0), Flags(0), Alignment(ALIGN_LEFT)
        {
            ColorV.SetRGBA(0, 0, 0, 255);
            TextRect.SetRect(0, 0, Render::Size<float>(0, 0));
        }
    }
}
}   // namespace f4m_1422f73e0

// @f4 0x1422f74a0
namespace f4m_1422f74a0 {
struct State
{
    void* volatile vftable;
    uint32_t volatile RefCount;
    uint32_t Reserved;
    uint32_t volatile StateType;
};

struct KeyMapArray
{
    void* volatile Data;
    uint64_t volatile Size;
    uint64_t volatile Capacity;
};

struct TextKeyMap : State
{
    KeyMapArray Map;
};

extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142ee8da0[];

TextKeyMap* FUN_1422f74a0(TextKeyMap* thisPtr)
{
    thisPtr->StateType = 0x1au;
    thisPtr->vftable = DAT_142d274a0;
    thisPtr->RefCount = 1u;
    thisPtr->vftable = DAT_142ee8da0;
    thisPtr->Map.Data = 0;
    thisPtr->Map.Size = 0;
    thisPtr->Map.Capacity = 0;
    return thisPtr;
}
}   // namespace f4m_1422f74a0

// @f4 0x1422f74e0
namespace f4m_1422f74e0 {
// Global memory heap: its free entry is the thirteenth virtual slot.
class MemoryHeap
{
public:
    virtual void Reserved00();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Free(void* p);
};

// Pointer to the heap the engine allocates arrays through.
extern MemoryHeap* DAT_146577eb0;
// Array of key-map entries.
class ArrayBase
{
public:
    ~ArrayBase();

    void* m_data;   // 0x00
};

// src: PC_PDB_2019 0x1422f74e0
ArrayBase::~ArrayBase()
{
    if (m_data)
        DAT_146577eb0->Free(m_data);
}
}   // namespace f4m_1422f74e0

// @f4 0x1422f7500
namespace f4m_1422f7500 {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorGH {};

namespace GFx {

class TextKeyMap {
public:
    struct KeyMapEntry;
};

} // namespace GFx

template <class T, class Alloc, class Policy>
struct ArrayData {
    T* pData;                    // +0x00
    unsigned __int64 m_size;     // +0x08
    unsigned __int64 m_capacity; // +0x10
};

// The heap interface; the deallocation entry is the thirteenth virtual function.
class MemoryHeap {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* p);
};

extern MemoryHeap* DAT_146577eb0;

template <class Data>
class ArrayBase {
public:
    ~ArrayBase();

    Data Data;   // +0x00
};

template <class Data>
ArrayBase<Data>::~ArrayBase()
{
    if (Data.pData)
        DAT_146577eb0->Free(Data.pData);
}

} // namespace Scaleform

// src: PC_PDB_2019 0x1422f7500
template class Scaleform::ArrayBase<
    Scaleform::ArrayData<Scaleform::GFx::TextKeyMap::KeyMapEntry,
                         Scaleform::AllocatorGH<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2>,
                         Scaleform::ArrayDefaultPolicy>>;
}   // namespace f4m_1422f7500

// @f4 0x1422f7520
namespace f4m_1422f7520 {
class Allocator
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* pMemory);
};

extern Allocator* DAT_146577eb0;

class ArrayDataBase
{
public:
    void* pData;  // 0x00
};

void FUN_1422f7520(ArrayDataBase* pThis)
{
    if (pThis->pData)
        DAT_146577eb0->Free(pThis->pData);
}
}   // namespace f4m_1422f7520

// @f4 0x1422f7540
namespace f4m_1422f7540 {
// Global memory heap: its free entry is the thirteenth virtual slot.
class MemoryHeap
{
public:
    virtual void Reserved00();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Free(void* p);
};

// Pointer to the heap the engine allocates arrays through.
extern MemoryHeap* DAT_146577eb0;
// Data block of the key-map array.
class ArrayDataBase
{
public:
    ~ArrayDataBase();

    void* m_data;   // 0x00
};

// src: PC_PDB_2019 0x1422f7540
ArrayDataBase::~ArrayDataBase()
{
    if (m_data)
        DAT_146577eb0->Free(m_data);
}
}   // namespace f4m_1422f7540

// @f4 0x1422f7560
namespace f4m_1422f7560 {
struct Object_1422f7560 {
    int unk00;
    void* unk08;
};

void FUN_142128e20(void* object);

void FUN_1422f7560(Object_1422f7560* object)
{
    if (object->unk00 != 0)
        return;
    void* target = object->unk08;
    if (target != 0)
        FUN_142128e20(target);
}
}   // namespace f4m_1422f7560

// @f4 0x1422f7580
namespace f4m_1422f7580 {
struct Object_1422f69c0;

extern void* DAT_142ee8d50;
extern void* DAT_142eb8ff8;

void FUN_14210ecb0(void* ptr);
void FUN_1422f69c0(Object_1422f69c0*);
void FUN_14210ead0(void* ptr);

struct UnkObject_1422f7580 {
    void* vftable;        
    uint64_t unk08;       
    uint64_t unk10;       
    uint64_t unk18;       
    uint64_t unk20;       
    uint64_t unk28;       
    uint64_t unk30;       
    void* unk38;          
};

void FUN_1422f7580(UnkObject_1422f7580* object)
{
    object->vftable = &DAT_142ee8d50;

    if (object->unk38 != 0) {
        FUN_14210ecb0(object->unk38);
        object->unk38 = 0;
    }

    FUN_1422f69c0(reinterpret_cast<Object_1422f69c0*>(&object->unk18));

    object->vftable = &DAT_142eb8ff8;
    FUN_14210ead0(object);
}
}   // namespace f4m_1422f7580

// @f4 0x1422f75d0
namespace f4m_1422f75d0 {
// Scaleform::GFx::TextFieldDef::~TextFieldDef
// src: PC_PDB_2019 0x1422f75d0

namespace Scaleform {

// The allocator interface; only the slot this function calls is known by name.
class MemoryHeap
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
    virtual void Free(void* ptr);
};

// The global Scaleform heap (Scaleform::Memory::pGlobalHeap in the SDK).
extern MemoryHeap* DAT_146577eb0;

// The virtual tables of Scaleform::GFx::Resource and Scaleform::GFx::TextFieldDef (no names in the shared map).
extern const void* const DAT_142eafc20[];
extern const void* const DAT_142ee8db0[];

// Raw 4-byte atomic operations.
struct AtomicOpsRaw_4ByteImpl
{
    typedef long T;

    static T ExchangeAdd_NoSync(volatile T* p, T val)
    {
        return _InterlockedExchangeAdd(p, val);
    }
};

template<int Size> struct AtomicOpsRaw;

template<>
struct AtomicOpsRaw<4> : AtomicOpsRaw_4ByteImpl
{
};

// Typed atomic operations: the value goes to the raw type and back through a union, as in the SDK.
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)> Ops;
    typedef typename Ops::T T;
    typedef volatile T* PT;

    union C2T_union
    {
        C c;
        T t;
    };

public:
    static C ExchangeAdd_NoSync(volatile C* p, C val)
    {
        C2T_union u;
        u.c = val;
        u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
        return u.c;
    }
};

class String
{
public:
    struct DataDesc
    {
        size_t Size;                // 0x00
        volatile unsigned long RefCount;   // 0x08

        // Drops one reference; true when it was the last one.
        bool Release()
        {
            return AtomicOps<unsigned long>::ExchangeAdd_NoSync(&RefCount, (unsigned long)-1) - 1 == 0;
        }
    };

    // The two low bits of the pointer carry the heap type.
    DataDesc* GetData() const
    {
        return (DataDesc*)(HeapTypeBits & ~(size_t)3);
    }

    // Q14: throw() keeps the compiler from adding an exception frame the game's unit does not have.
    ~String() throw()
    {
        DataDesc* pdesc = GetData();
        if (pdesc->Release())
            DAT_146577eb0->Free(pdesc);
    }

    size_t HeapTypeBits;   // 0x00
};

// A string that uses the local heap (Scaleform::StringLH).
class StringLH : public String
{
};

namespace Render {

template<class T>
struct Rect
{
    T x1;
    T y1;
    T x2;
    T y2;
};

struct Color
{
    unsigned int Raw;
};

}  // namespace Render

namespace GFx {

struct ResourceLibBase;

class Resource
{
public:
    // Q14: the SDK's destructor is empty and the compiler stores Resource's virtual table here by itself.
    // That table has no name in the shared symbol map, so the store is written out against its address.
    virtual ~Resource() { *(void**)this = (void*)DAT_142eafc20; }

    // Out of line in the game's unit (GFx_Resource.cpp).
    void Release();

    long RefCount;          // 0x08
    ResourceLibBase* pLib;  // 0x10
};

struct ResourceId
{
    unsigned int Id;
};

struct ResourceHandle
{
    enum HandleType
    {
        RH_Pointer,
        RH_Index,
        RH_Binding
    };

    HandleType HType;   // 0x00
    union
    {
        unsigned int BindIndex;
        Resource* pResource;
    };                  // 0x08
};

class FontResource;

template<class T>
class ResourcePtr : public ResourceHandle
{
public:
    // Q14: throw() keeps the compiler from adding an exception frame the game's unit does not have.
    ~ResourcePtr() throw()
    {
        if (HType == RH_Pointer)
        {
            Resource* p = pResource;
            if (p)
                p->Release();
        }
    }
};

class CharacterDef : public Resource
{
public:
    ResourceId Id;   // 0x18
};

class __declspec(novtable) TextFieldDef : public CharacterDef
{
public:
    enum alignment
    {
        ALIGN_Left,
        ALIGN_Center,
        ALIGN_Right
    };

    virtual ~TextFieldDef();

    ResourcePtr<FontResource> pFont;  // 0x20
    ResourceId FontId;                // 0x30
    StringLH FontClass;               // 0x38
    Render::Rect<float> TextRect;     // 0x40
    float TextHeight;                 // 0x50
    Render::Color ColorV;             // 0x54
    int MaxLength;                    // 0x58
    float LeftMargin;                 // 0x5c
    float RightMargin;                // 0x60
    float Indent;                     // 0x64
    float Leading;                    // 0x68
    StringLH DefaultText;             // 0x70
    StringLH VariableName;            // 0x78
    unsigned short Flags;             // 0x80
    alignment Alignment;              // 0x84
};

// Releases VariableName, DefaultText, FontClass and pFont, in that order, then runs CharacterDef's destructor.
TextFieldDef::~TextFieldDef()
{
    // Q14: the SDK's destructor is empty and the compiler stores TextFieldDef's virtual table here by itself.
    // That table has no name in the shared symbol map, so the store is written out against its address.
    *(void**)this = (void*)DAT_142ee8db0;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422f75d0

// @f4 0x1422f7670
namespace f4m_1422f7670 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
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
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eb8ff8[];
void FUN_14210ead0(Object*);

void FUN_1422f7670(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        DAT_146577eb0->vf12(apArg1->m18);
    }
    apArg1->m0 = DAT_142eb8ff8;
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_1422f7670

// @f4 0x1422f76c0
namespace f4m_1422f76c0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0x1f];
    void* m38; // +0x38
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
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eb8ff8[];
extern unsigned char DAT_142ee8d50[];
void FUN_14210ead0(void*);
void FUN_14210ecb0(void*, int);
void FUN_1422f69c0(void*);

void* FUN_1422f76c0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee8d50;
    if (apArg1->m38 != 0)
    {
        FUN_14210ecb0(apArg1->m38, apArg2);
        apArg1->m38 = 0;
    }
    FUN_1422f69c0(&apArg1->m18);
    apArg1->m0 = DAT_142eb8ff8;
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422f76c0

// @f4 0x1422f7730
namespace f4m_1422f7730 {
struct Object;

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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_1422f75d0(void*, int);

void* FUN_1422f7730(void* apArg1, int apArg2)
{
    FUN_1422f75d0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422f7730

// @f4 0x1422f7770
namespace f4m_1422f7770 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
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
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eb8ff8[];
void FUN_14210ead0(Object*);

Object* FUN_1422f7770(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        DAT_146577eb0->vf12(apArg1->m18);
    }
    apArg1->m0 = DAT_142eb8ff8;
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422f7770

// @f4 0x1422f77d0
namespace f4m_1422f77d0 {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class Allocator, class SizePolicy>
struct ArrayData {
    typedef T ValueType;
    T* Data;
    size_t Size;
    size_t Policy;
};

template <class ArrayDataType>
class ArrayBase : public ArrayDataType {
public:
    typedef typename ArrayDataType::ValueType ValueType;
    void InsertAt(size_t index, const ValueType& val);

    template <class Key, class Less>
    size_t LowerBound(const Key& key, Less less) const {
        int64_t first = 0;
        int64_t count = static_cast<int64_t>(this->Size);
        while (count > 0) {
            int64_t step = count >> 1;
            int64_t mid = first + step;
            if (less(this->Data[mid], key)) {
                first = mid + 1;
                count -= step + 1;
            } else {
                count = step;
            }
        }
        return static_cast<size_t>(first);
    }
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> > {
};

namespace GFx {

class State {
public:
    virtual ~State();
    uint8_t pad08[16];
};

class TextKeyMap : public State {
public:
    enum KeyAction {};
    enum KeyState {};

    struct KeyMapEntry {
        KeyAction Action;
        unsigned int KeyCode;
        unsigned int SpecKeysPressed;
        KeyState mState;
    };

    void AddKeyEntry(const KeyMapEntry& keyMapEntry);

    Array<KeyMapEntry, 2, ArrayDefaultPolicy> Map;
};

struct KeyMapEntryLess {
    bool operator()(const TextKeyMap::KeyMapEntry& a, const TextKeyMap::KeyMapEntry& b) const {
        return static_cast<int32_t>(a.KeyCode - b.KeyCode) < 0;
    }
};

// src: PC_PDB_2019 0x1422f77d0
void TextKeyMap::AddKeyEntry(const KeyMapEntry& keyMapEntry) {
    size_t idx = Map.LowerBound(keyMapEntry, KeyMapEntryLess());
    Map.InsertAt(idx, keyMapEntry);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422f77d0

// @f4 0x1422f7850
namespace f4m_1422f7850 {
// Empty stub: returns immediately without touching any state.
void FUN_1422f7850() {
}
}   // namespace f4m_1422f7850

// @f4 0x1422f7860
namespace f4m_1422f7860 {
// Empty stub: returns immediately without touching any state.
void FUN_1422f7860() {
}
}   // namespace f4m_1422f7860

// @f4 0x1422f7870
namespace f4m_1422f7870 {
// Scaleform::GFx::TextKeyMap::KeyMapEntry layout (from the 2019-10-20 PC symbols).
struct KeyMapEntry
{
    int Action;                 // 0
    unsigned int KeyCode;       // 4
    unsigned int SpecKeysPressed; // 8
    int mState;                 // 12
};

// Returns the signed difference between the entry's key code and the requested one.
int FUN_1422f7870(KeyMapEntry const& p1, unsigned int keyCode)
{
    return p1.KeyCode - keyCode;
}
}   // namespace f4m_1422f7870

// @f4 0x1422f7880
namespace f4m_1422f7880 {
// src: PC_PDB_2019 0x1422f7880
//
// KeyMapEntryComparator::Compare: the key map's entries are ordered by key code,
// so the comparator subtracts one key code from the other.

namespace Scaleform
{
namespace GFx
{
// One entry of the text key map.
class TextKeyMap
{
public:
	enum KeyAction
	{
		kKeyAction_None = 0
	};

	enum KeyState
	{
		kKeyState_None = 0
	};

	struct KeyMapEntry
	{
		KeyAction Action;                // +0
		unsigned int KeyCode;            // +4
		unsigned int SpecKeysPressed;    // +8
		KeyState mState;                 // +0xc
	};
};

namespace
{
struct KeyMapEntryComparator
{
	static int Compare(const TextKeyMap::KeyMapEntry& p1, const TextKeyMap::KeyMapEntry& p2);
};
}

int KeyMapEntryComparator::Compare(const TextKeyMap::KeyMapEntry& p1, const TextKeyMap::KeyMapEntry& p2)
{
	return p1.KeyCode - p2.KeyCode;
}
}
}
}   // namespace f4m_1422f7880

// @f4 0x1422f7890
namespace f4m_1422f7890 {
struct Object_1422f7890
{
    uint32_t unk00;
    uint32_t unk04;
};

void FUN_1422f7890(Object_1422f7890* object)
{
    if (object != 0)
        object->unk04 = 0xffffffff;
}
}   // namespace f4m_1422f7890

// @f4 0x1422f78a0
namespace f4m_1422f78a0 {
void FUN_1422f78a0(uint32_t *argument1,uint32_t *argument2)
{
  if (argument1 != (uint32_t *)0x0) {
    *argument1 = *argument2;
    argument1[1] = argument2[1];
    argument1[2] = argument2[2];
    argument1[3] = argument2[3];
  }
  return;
}
}   // namespace f4m_1422f78a0

// @f4 0x1422f78c0
namespace f4m_1422f78c0 {
void FUN_1422f78c0(int64_t argument1,int64_t argument2)
{
  for (; argument2 != 0; argument2 = argument2 + -1) {
    if (argument1 != 0) {
      *(uint32_t *)(argument1 + 4) = 0xffffffff;
    }
    argument1 = argument1 + 0x10;
  }
  return;
}
}   // namespace f4m_1422f78c0

// @f4 0x1422f78e0
namespace f4m_1422f78e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};


bool FUN_1422f78e0(Object* apArg1)
{
    return (apArg1->m38 != 0);
}
}   // namespace f4m_1422f78e0

// @f4 0x1422f78f0
namespace f4m_1422f78f0 {
void FUN_142936d6e(void* dest, const void* src, size_t count);

void FUN_1422f78f0(void* dest, const void* src, size_t count)
{
    FUN_142936d6e(dest, src, count << 4);
}
}   // namespace f4m_1422f78f0

// @f4 0x1422f7900
namespace f4m_1422f7900 {
// Empty stub: returns immediately without touching any state.
void FUN_1422f7900() {
}
}   // namespace f4m_1422f7900

// @f4 0x1422f7910
namespace f4m_1422f7910 {
// Empty stub: returns immediately without touching any state.
void FUN_1422f7910() {
}
}   // namespace f4m_1422f7910

// @f4 0x1422f7920
namespace f4m_1422f7920 {
namespace Scaleform {
class KeyModifiers { public: uint8_t States; };
namespace GFx {
class TextKeyMap {
public:
    enum KeyState { State_Down, State_Up };
    struct KeyMapEntry {
        unsigned Action;            // 00
        unsigned KeyCode;           // 04
        unsigned SpecKeysPressed;   // 08
        KeyState State;             // 0c
    };
    const KeyMapEntry* FindFirstEntry(unsigned keyCode) const;
    const KeyMapEntry* Find(unsigned keyCode, const KeyModifiers& specKeysState, KeyState state) const;
    uint64_t unk00, unk08, unk10;
    KeyMapEntry* MapData;   // 18
    size_t MapSize;         // 20
};
}}

using namespace Scaleform;
using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1422f7920
const TextKeyMap::KeyMapEntry* TextKeyMap::Find(unsigned keyCode, const KeyModifiers& specKeysState, KeyState state) const {
    const KeyMapEntry* pentry = FindFirstEntry(keyCode);
    while (pentry) {
        if (pentry->State == state && (specKeysState.States & pentry->SpecKeysPressed) == pentry->SpecKeysPressed)
            return pentry;
        size_t index = pentry - MapData;
        if (index + 1 < MapSize && MapData[index + 1].KeyCode == pentry->KeyCode)
            pentry = &MapData[index + 1];
        else
            break;
    }
    return 0;
}
}   // namespace f4m_1422f7920

// @f4 0x1422f79a0
namespace f4m_1422f79a0 {
namespace Scaleform { namespace GFx {

namespace Alg {
template <class Array, class Value, class Less>
int64_t LowerBoundSliced(const Array& arr, int64_t start, int64_t end, const Value& val, Less less)
{
    int64_t first = start;
    int64_t len = end - start;
    int64_t half;
    int64_t middle;
    while (len > 0) {
        half = len >> 1;
        middle = first + half;
        if (less(arr[middle], val)) {
            first = middle + 1;
            len = len - half - 1;
        } else {
            len = half;
        }
    }
    return first;
}

template <class Array, class Value, class Less>
int64_t LowerBound(const Array& arr, const Value& val, Less less)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
}
}

class TextKeyMap {
public:
    struct KeyMapEntry {
        int Action;
        unsigned int KeyCode;
        unsigned int SpecKeysPressed;
        int mState;
    };

    uint8_t unknown00[0x18];

    struct EntryArray {
        KeyMapEntry* Data;
        int64_t Size;
        uint64_t Capacity;
        int64_t GetSize() const { return Size; }
        const KeyMapEntry& operator[](int64_t index) const { return Data[index]; }
    };
    EntryArray Map;

    static bool LessByKeyCode(const KeyMapEntry& entry, unsigned int keyCode) { return (int)(entry.KeyCode - keyCode) < 0; }

    const KeyMapEntry* FindFirstEntry(unsigned int keyCode) const;
};

// src: PC_PDB_2019 0x1422f79a0
const TextKeyMap::KeyMapEntry* TextKeyMap::FindFirstEntry(unsigned int keyCode) const
{
    int64_t index = Alg::LowerBound(Map, keyCode, LessByKeyCode);
    if ((uint64_t)index < (uint64_t)Map.GetSize() && Map[index].KeyCode == keyCode)
        return &Map[index];
    return 0;
}

} }
}   // namespace f4m_1422f79a0

// @f4 0x1422f7de0
namespace f4m_1422f7de0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1422f7de0();
};

int BGSActionData::FUN_1422f7de0() {
    return 0;
}
}   // namespace f4m_1422f7de0

// @f4 0x1422f7df0
namespace f4m_1422f7df0 {
// FUN_1422f7df0: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1422f7df0(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1422f7df0

// @f4 0x1422f7e00
namespace f4m_1422f7e00 {
// src: PC_PDB_2019 0x1422f7e00
unsigned int FUN_1422f7e00()
{
    return 0x8300u;
}
}   // namespace f4m_1422f7e00

// @f4 0x1422f7e10
namespace f4m_1422f7e10 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1422f7e10();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1422f7e10()
{
    return form;
}
}   // namespace f4m_1422f7e10

// @f4 0x1422f7e20
namespace f4m_1422f7e20 {
struct Obj_1422f7e20
{
    char pad[56];
    __int64 f;
};

__int64 FUN_1422f7e20(Obj_1422f7e20* p)
{
    return p->f;
}
}   // namespace f4m_1422f7e20

// @f4 0x1422f7e30
namespace f4m_1422f7e30 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1422f7e30();
};

int BGSActionData::FUN_1422f7e30() {
    return 0;
}
}   // namespace f4m_1422f7e30

// @f4 0x1422f7e40
namespace f4m_1422f7e40 {
struct Obj_1422f7e40
{
    char pad[24];
    char f;
    void* FUN_1422f7e40();
};

void* Obj_1422f7e40::FUN_1422f7e40()
{
    return &f;
}
}   // namespace f4m_1422f7e40

// @f4 0x1422f7e50
namespace f4m_1422f7e50 {
// Fixed result: always reports four.
int FUN_1422f7e50()
{
    return 4;
}
}   // namespace f4m_1422f7e50

// @f4 0x1422f7e60
namespace f4m_1422f7e60 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1422f7e60()
{
    return false;
}
}   // namespace f4m_1422f7e60

// @f4 0x1422f7e70
namespace f4m_1422f7e70 {
struct Color_1422f7e70
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
};

struct Target_1422f7e70
{
    uint8_t unk00[0x50];
    float unk50;
    Color_1422f7e70 color;
    uint8_t unk58[0x28];
    uint16_t flags;
};

void FUN_1422f7e70(Target_1422f7e70* target)
{
    uint16_t flag = 0x800;
    Color_1422f7e70 value;
    value.unk01 = 0;
    value.unk02 = 0;
    value.unk00 = 0;
    target->flags |= flag;
    value.unk03 = 0xff;
    (&target->color)[0] = value;
    target->unk50 = 240.0f;
    target->flags |= 0x528;
}
}   // namespace f4m_1422f7e70

// @f4 0x1422f7eb0
namespace f4m_1422f7eb0 {
void FUN_1422f7ec0();

void FUN_1422f7eb0(void)
{
    FUN_1422f7ec0();
    return;
}
}   // namespace f4m_1422f7eb0
