// src/f4staging/f4blk_1422f0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x1422f9640
namespace f4m_1422f9640 {
// src: PC_PDB_2019 0x1422f9640

namespace Scaleform {
    namespace GFx {
        class Stream {
        public:
            short ReadS16();

        private:
            bool PopulateBuffer(int size);

        public:
            char m_pad[0x29];
            unsigned char UnusedBits;
            char m_gap[0x22];
            unsigned int Pos;
            unsigned int DataSize;
            char m_gap2[0x0c];
            unsigned char* pBuffer;
            char m_tail[0x208];
        };
    }
}

short Scaleform::GFx::Stream::ReadS16() {
    UnusedBits = 0;
    if (static_cast<int>(DataSize - Pos) < 2)
        PopulateBuffer(2);
    short value = static_cast<short>(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
    Pos += 2;
    return value;
}
}   // namespace f4m_1422f9640

// @f4 0x1422f9690
namespace f4m_1422f9690 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};

void FUN_14210ecb0(void*);

void FUN_1422f9690(Object* apArg1)
{
    if (apArg1->m38 != 0)
    {
        FUN_14210ecb0(apArg1->m38);
        apArg1->m38 = 0;
    }
}
}   // namespace f4m_1422f9690

// @f4 0x1422f96c0
namespace f4m_1422f96c0 {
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
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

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
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
class TextKeyMap
{
public:
    enum KeyAction : int;

    enum KeyState : int;

    struct KeyMapEntry
    {
        Scaleform::GFx::TextKeyMap::KeyAction Action;
        unsigned int KeyCode;
        unsigned int SpecKeysPressed;
        Scaleform::GFx::TextKeyMap::KeyState mState;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422f96c0
template <>
void ArrayDataBase<Scaleform::GFx::TextKeyMap::KeyMapEntry, AllocatorGH<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2> Allocator;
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
            Data = (Scaleform::GFx::TextKeyMap::KeyMapEntry*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::TextKeyMap::KeyMapEntry) * newCapacity);
        } else {
            Data = (Scaleform::GFx::TextKeyMap::KeyMapEntry*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::TextKeyMap::KeyMapEntry) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1422f96c0

// @f4 0x1422f9760
namespace f4m_1422f9760 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

template <class T, int Stat> struct AllocatorGH {};

namespace GFx { namespace TextKeyMap {
struct KeyMapEntry
{
    KeyMapEntry() : Code(-1) {}
    uint32_t Mods;
    int Code;               // 0x04
    uint64_t Data;
};
}}

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    void Resize(UPInt newSize);
};

typedef ArrayData<GFx::TextKeyMap::KeyMapEntry, AllocatorGH<GFx::TextKeyMap::KeyMapEntry, 2>, ArrayDefaultPolicy> KeyMapArrayData;

// src: PC_PDB_2019 0x1422f9760
template <>
void KeyMapArrayData::Resize(UPInt newSize)
{
    UPInt oldSize = Size;
    if (newSize < oldSize)
    {
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(this, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(this, newSize + (newSize >> 2));
    }
    Size = newSize;
    if (newSize > oldSize)
    {
        GFx::TextKeyMap::KeyMapEntry* p = Data + oldSize;
        for (UPInt n = newSize - oldSize; n > 0; --n, ++p)
            ::new (p) GFx::TextKeyMap::KeyMapEntry;
    }
}

}
}   // namespace f4m_1422f9760

// @f4 0x1422f97f0
namespace f4m_1422f97f0 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1422f96c0(ArrData* self, void* heap, uint64_t newCap);

void target_1422f97f0(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1422f96c0(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1422f96c0(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1422f97f0

// @f4 0x1422f98e0
namespace f4m_1422f98e0 {
// src: PC_PDB_2019 0x1422f98e0

namespace Scaleform
{
namespace GFx
{
class Resource
{
public:
    void FUN_1421281b0();
    void FUN_142128e20();
};

class FontResource : public Resource
{
};

class ResourceHandle
{
public:
    enum HandleType
    {
        HT_None = 0
    };

    HandleType HType;
    union
    {
        unsigned int BindIndex;
        Resource* pResource;
    };
};

template <typename T>
class ResourcePtr : public ResourceHandle
{
public:
    void SetFromHandle(const ResourceHandle& src);
};

template <typename T>
void ResourcePtr<T>::SetFromHandle(const ResourceHandle& src)
{
    if (src.HType == HT_None)
    {
        if (src.pResource)
            src.pResource->FUN_1421281b0();
    }
    if (HType == HT_None)
    {
        if (pResource)
            pResource->FUN_142128e20();
    }
    HType = src.HType;
    pResource = src.pResource;
}

template class ResourcePtr<FontResource>;
}
}
}   // namespace f4m_1422f98e0

// @f4 0x1422f99b0
namespace f4m_1422f99b0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142e0f314[];
extern void FUN_1422f6ce0(uint64_t);

void FUN_1422f99b0(int64_t *argument1)
{
  uint8_t *value1;

  FUN_1422f6ce0((uint64_t)(argument1 + 3));
  value1 = (uint8_t *)DAT_142e0f314;
  if ((uint8_t *)argument1[3] != (uint8_t *)0x0) {
    value1 = (uint8_t *)argument1[3];
  }
                     ((Callback3V)(*(uint64_t *)(*argument1 + 0x38)))((uint64_t)(argument1), (uint64_t)(value1), (uint64_t)(argument1[4]));
  return;
}
}   // namespace f4m_1422f99b0

// @f4 0x1422f9b30
namespace f4m_1422f9b30 {
struct Object_1422f9b30;
struct Arg_1422f9b30;

extern const char DAT_142e0f314[];

void FUN_14210ecb0(void* ptr);
uint64_t FUN_142124f30(Arg_1422f9b30* arg);
bool FUN_1422f6ba0(void*,uint64_t);
void FUN_14211d2f0(void* dest, void* src, uint64_t count);

struct Object_1422f9b30 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(const char* str, uint64_t length);  
    uint64_t field08;
    uint64_t field10;
    void* buffer;      
    uint64_t length;   
    uint64_t field28;
    uint64_t field30;
    void* ptr38;       
};

void FUN_1422f9b30(Object_1422f9b30* object, Arg_1422f9b30* arg)
{
    if (object->ptr38)
    {
        FUN_14210ecb0(object->ptr38);
        object->ptr38 = 0;
    }

    uint64_t count = FUN_142124f30(arg) + 1;
    FUN_1422f6ba0((void*)&object->buffer, count);

    void* src = (void*)(*(uint64_t*)arg & 0xfffffffffffffffc);
    uint64_t len = *(uint64_t*)src & 0x7fffffffffffffff;
    FUN_14211d2f0(object->buffer, (char*)src + 0xc, len);

    const char* str = object->buffer ? (const char*)object->buffer : DAT_142e0f314;
    object->unk38(str, object->length);
}
}   // namespace f4m_1422f9b30

// @f4 0x1422f9bd0
namespace f4m_1422f9bd0 {
namespace Scaleform {

class RefCountNTSImpl
{
public:
    void Release() const;
    unsigned __int64 RefCount;
};

class WStringBuffer
{
public:
    void SetString(const wchar_t* pstr, unsigned __int64 length);
    const wchar_t* ToWStr() const { return pText ? pText : L""; }
    wchar_t* pText;             // 0x00
    unsigned __int64 Length;    // 0x08
    unsigned __int64 Size;      // 0x10
    unsigned __int64 Reserved;  // 0x18
};

namespace Render { namespace Text {
class StyledText : public RefCountNTSImpl {};
}}

namespace GFx {

class State
{
public:
    virtual void vf0();
    char pad08[0x10];
};

class Clipboard : public State
{
public:
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void OnTextStore(const wchar_t* ptext, unsigned __int64 len);

    void SetText(const wchar_t* ptext, unsigned __int64 len);

    WStringBuffer PlainText;                        // 0x18
    Render::Text::StyledText* pStyledText;          // 0x38
};

// src: PC_PDB_2019 0x1422f9bd0
void Clipboard::SetText(const wchar_t* ptext, unsigned __int64 len)
{
    if (pStyledText)
    {
        pStyledText->Release();
        pStyledText = 0;
    }
    PlainText.SetString(ptext, len);
    OnTextStore(PlainText.ToWStr(), PlainText.Length);
}

}}
}   // namespace f4m_1422f9bd0

// @f4 0x1422f9c50
namespace f4m_1422f9c50 {
void FUN_1422f9a30(void*, void*, void*, void*);
void FUN_1422f9bd0(void*, void*, void*);

void FUN_1422f9c50(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    FUN_1422f9a30(apArg1, apArg4, apArg3, apArg4);
    FUN_1422f9bd0(apArg1, apArg2, apArg3);
}
}   // namespace f4m_1422f9c50

// @f4 0x1422f9d80
namespace f4m_1422f9d80 {
struct Stream;

struct Stream
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    uint8_t pad28[0x8];
    unsigned char m30; // +0x30
    uint8_t pad31[0x2f];
    void* m60; // +0x60
    int m68; // +0x68
    unsigned char m6c; // +0x6c
};

extern unsigned char DAT_142ee9098[];
void FUN_142123160(void*, void*);
void FUN_1422fa220(void*, void*, void*, void*);

void* FUN_1422f9d80(Stream* apThis, void* pinput, void* pheap, void* plog, void* pparseControl)
{
    apThis->m0 = DAT_142ee9098;
    (&apThis->m20)[0] = 0;
    FUN_142123160(&apThis->m30, pheap);
    apThis->m60 = &apThis->m6c;
    apThis->m68 = 0x200;
    FUN_1422fa220(apThis, pinput, plog, pparseControl);
    return apThis;
}
}   // namespace f4m_1422f9d80

// @f4 0x1422f9df0
namespace f4m_1422f9df0 {
// src: PC_PDB_2019 0x1422f9df0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142ee9098[];
void FUN_14210ec90(uint8_t*);
void FUN_142123160(uint8_t*, uint8_t*);
void FUN_142124670(uint8_t*);

uint8_t* FUN_1422f9df0(uint8_t* a0, uint64_t a1, uint32_t a2, uint64_t a3, uint64_t a4, uint64_t a5)
{
    uint64_t v0;
    uint32_t v1;
    uint64_t v2;
    uint32_t t0;
    *(uint64_t*)(a0) = (uint64_t)DAT_142ee9098;
    *(uint64_t*)((a0 + 0x30) - 0x10) = (uint64_t)0;
    FUN_142123160((a0 + 0x30), (uint8_t*)a3);
    *(uint64_t*)(a0 + 0x60) = a1;
    if ((a1 != (uint64_t)0)) {
        *(uint32_t*)(a0 + 0x68) = a2;
        v0 = a1;
    } else {
        *(uint32_t*)(a0 + 0x68) = 0;
        v0 = (uint64_t)0;
    }
    if ((*(uint64_t*)(a0 + 0x20) != (uint64_t)0)) {
        FUN_14210ec90((uint8_t*)*(uint64_t*)(a0 + 0x20));
    }
    *(uint64_t*)(a0 + 0x20) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x8) = a4;
    *(uint64_t*)(a0 + 0x10) = a5;
    if ((a5 != (uint64_t)0)) {
        v1 = *(uint32_t*)((uint8_t*)(uint8_t*)a5 + 0x18);
        v2 = a5;
    } else {
        v1 = 0;
        v2 = (uint64_t)0;
    }
    *(uint32_t*)(a0 + 0x18) = v1;
    *(uint16_t*)(a0 + 0x28) = (uint16_t)0x0;
    FUN_142124670((a0 + 0x30));
    *(uint64_t*)(a0 + 0x44) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x40) = 0;
    t0 = ((uint32_t*)(a0 + 0x68))[0];
    *(uint32_t*)(a0 + 0x4c) = 0;
    *(uint8_t*)(a0 + 0x58) = (uint8_t)0x0;
    *(uint32_t*)(a0 + 0x50) = t0;
    *(uint32_t*)(a0 + 0x54) = t0;
    return a0;
}
}   // namespace f4m_1422f9df0

// @f4 0x1422f9f80
namespace f4m_1422f9f80 {
extern const void* const DAT_142ee9098[];
extern const void* const DAT_142ee9088[];
extern void* DAT_146577eb0;

struct ResourceHolder_1422f9f80
{
    const void* const* vtable; 
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* owner;               
    uint64_t unk28;
    void* refCounted;          
    uint64_t unk38;
};

struct RefCounted_1422f9f80
{
    uint64_t unk00;
    long refCount;             
};

struct Manager_1422f9f80
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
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
};

extern "C" void FUN_14210ec90(void* owner);

void FUN_1422f9f80(ResourceHolder_1422f9f80* holder)
{
    RefCounted_1422f9f80* counted = (RefCounted_1422f9f80*)((uintptr_t)holder->refCounted & 0xfffffffffffffffc);
    holder->vtable = DAT_142ee9098;

    if (_InterlockedDecrement(&counted->refCount) == 0)
    {
        Manager_1422f9f80* manager = (Manager_1422f9f80*)DAT_146577eb0;
        manager->unk68();
    }

    if (holder->owner != 0)
        FUN_14210ec90(holder->owner);

    holder->vtable = DAT_142ee9088;
}
}   // namespace f4m_1422f9f80

// @f4 0x1422f9ff0
namespace f4m_1422f9ff0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee9088[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1422f9ff0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee9088;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422f9ff0
