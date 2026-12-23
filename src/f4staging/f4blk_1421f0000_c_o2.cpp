// src/f4staging/f4blk_1421f0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdarg.h>
#include <windows.h>
#include <new>
#include <intrin.h>

// @f4 0x1421fc020
namespace f4m_1421fc020 {
// FUN_1421fc020: reads a 32-bit value at the object's first field and
// returns it.
int FUN_1421fc020(int* self)
{
    return *self;
}
}   // namespace f4m_1421fc020

// @f4 0x1421fc030
namespace f4m_1421fc030 {
struct Obj_1421fc030
{
    void* f;
};

void* FUN_1421fc030(Obj_1421fc030* p)
{
    return p->f;
}
}   // namespace f4m_1421fc030

// @f4 0x1421fc040
namespace f4m_1421fc040 {
struct Obj_1421fc040
{
    void* f;
};

void* FUN_1421fc040(Obj_1421fc040* p)
{
    return p->f;
}
}   // namespace f4m_1421fc040

// @f4 0x1421fc050
namespace f4m_1421fc050 {
struct Obj_1421fc050
{
    void* f;
    void* FUN_1421fc050();
};

void* Obj_1421fc050::FUN_1421fc050()
{
    return f;
}
}   // namespace f4m_1421fc050

// @f4 0x1421fc060
namespace f4m_1421fc060 {
struct Obj_1421fc060
{
    void* f;
};

void* FUN_1421fc060(Obj_1421fc060* p)
{
    return p->f;
}
}   // namespace f4m_1421fc060

// @f4 0x1421fc070
namespace f4m_1421fc070 {
// FUN_1421fc070: reads a 32-bit value at the object's first field and
// returns it.
int FUN_1421fc070(int* self)
{
    return *self;
}
}   // namespace f4m_1421fc070

// @f4 0x1421fc080
namespace f4m_1421fc080 {
struct Obj_1421fc080
{
    void* f;
    void* FUN_1421fc080();
};

void* Obj_1421fc080::FUN_1421fc080()
{
    return f;
}
}   // namespace f4m_1421fc080

// @f4 0x1421fc090
namespace f4m_1421fc090 {
namespace Scaleform {
namespace GFx {
struct FrameBindData;
}

// Atomic value holder; the stored pointer is read with acquire semantics.
// src: PC_PDB_2019 0x1421fc090
template <class T>
class AtomicValueBase {
public:
    T Load_Acquire() const { return Value; }

    T Value;
};

} // namespace Scaleform

template class Scaleform::AtomicValueBase<Scaleform::GFx::FrameBindData*>;
}   // namespace f4m_1421fc090

// @f4 0x1421fc0a0
namespace f4m_1421fc0a0 {
struct Obj_1421fc0a0
{
    void* f;
    void* FUN_1421fc0a0();
};

void* Obj_1421fc0a0::FUN_1421fc0a0()
{
    return f;
}
}   // namespace f4m_1421fc0a0

// @f4 0x1421fc0b0
namespace f4m_1421fc0b0 {
struct Obj_1421fc0b0
{
    void* f;
    void* FUN_1421fc0b0();
};

void* Obj_1421fc0b0::FUN_1421fc0b0()
{
    return f;
}
}   // namespace f4m_1421fc0b0

// @f4 0x1421fc0c0
namespace f4m_1421fc0c0 {
class StreamLog
{
public:
    virtual void unknown000();
    virtual void unknown008(void* context, const char* format, va_list args);
};

struct LogContext
{
    uint32_t unknown000;
};

StreamLog* FUN_1422fa150();

void FUN_1421fc0c0(StreamLog* object, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    StreamLog* logger = FUN_1422fa150();
    if (logger != NULL)
    {
        LogContext context;
        context.unknown000 = 0x21000;
        logger->unknown008(&context, format, args);
        va_end(args);
    }
}
}   // namespace f4m_1421fc0c0

// @f4 0x1421fc110
namespace f4m_1421fc110 {
namespace Scaleform {

class String {
public:
    struct DataDesc {
        unsigned __int64 Size;
        volatile long RefCount;
        char Data[1];
    };
    union {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~3ull);
    }

    char operator[](unsigned __int64 index) const {
        return GetData()->Data[index];
    }
};

static inline int ToLowerAscii(char c) {
    int ch = c;
    if (ch >= 'A' && ch <= 'Z') {
        ch += 0x20;
    }
    return ch;
}

bool ComparePaths_1421fc110(const String& s1, const String& s2) {
    int i2 = static_cast<int>(s2.GetData()->Size) - 1;
    int i1 = static_cast<int>(s1.GetData()->Size) - 1;
    if ((i1 < 0 || i2 < 0) && i1 != i2) {
        return false;
    }
    while (i1 >= 0 && i2 >= 0) {
        char c1 = s1[i1];
        if (c1 == '\\' || c1 == '/') {
            char c2 = s2[i2];
            if (c2 == '\\' || c2 == '/') {
                return true;
            }
        }
        if (ToLowerAscii(c1) != ToLowerAscii(s2[i2])) {
            return false;
        }
        --i1;
        --i2;
    }
    if (i2 == i1) {
        return true;
    }
    char c = (i2 < i1) ? s1[i1] : s2[i2];
    return c == '\\' || c == '/';
}

}
}   // namespace f4m_1421fc110

// @f4 0x1421fc200
namespace f4m_1421fc200 {
namespace Scaleform {
class String { public: static int CompareNoCase(const char* a, const char* b); };
template <class C, int Stat>
class RefCountBase {
public:
    virtual ~RefCountBase();
    volatile int RefCount;
};
namespace Render {
class Font : public RefCountBase<Font, 75> {
public:
    enum { FF_Bold = 1, FF_Italic = 2, FF_BoldItalic = 3, FF_DeviceFont = 0x10, FF_CodePage_Mask = 0x300 };
    virtual const char* GetName() const;
    unsigned GetFontFlags() const { return FontFlags; }
    bool MatchFontFlags(unsigned matchFlags) const {
        unsigned matchMask = ((matchFlags & FF_CodePage_Mask) ? FF_CodePage_Mask : 0) | (matchFlags & FF_DeviceFont) | FF_BoldItalic;
        return ((FontFlags & matchMask) == (matchFlags & (FF_CodePage_Mask | FF_DeviceFont | FF_BoldItalic)));
    }
    bool MatchFont(const char* name, unsigned matchFlags) const {
        return MatchFontFlags(matchFlags) && !String::CompareNoCase(GetName(), name);
    }
    bool MatchSubstituteFont(Font* fd) const;
    float Ascent, Descent, Leading;   // 10
    unsigned FontFlags;               // 1c
};
}
}

// src: PC_PDB_2019 0x1421fc200
bool Scaleform::Render::Font::MatchSubstituteFont(Font* fd) const {
    unsigned matchFlags = fd->GetFontFlags() & (FF_CodePage_Mask | FF_BoldItalic);
    return MatchFont(fd->GetName(), matchFlags);
}
}   // namespace f4m_1421fc200

// @f4 0x1421fc2a0
namespace f4m_1421fc2a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xf8];
    Object2* mf8; // +0xf8
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x27];
    unsigned char m38; // +0x38
};

void FUN_14203f5b0(void*);
void FUN_14203fc30(void*);
void FUN_142040300(void*);

void FUN_1421fc2a0(Object* apArg1)
{
    void* value2 = apArg1->mf8;
    if (apArg1->mf8 != 0)
    {
        Object2* value = apArg1->mf8;
        FUN_14203f5b0(&apArg1->mf8->m10);
        FUN_14203fc30(&apArg1->mf8->m38);
        FUN_142040300(&value->m10);
        value2 = value;
    }
}
}   // namespace f4m_1421fc2a0

// @f4 0x1421fc330
namespace f4m_1421fc330 {
struct Object_1421fc330 {
    uint8_t pad0[0x38];
    uint8_t* unk38;
};

void FUN_1421fddf0(void* target, int mode);

void FUN_1421fc330(Object_1421fc330* self, uint8_t flag) {
    uint8_t* target = self->unk38;
    if (target == 0)
        return;
    if (flag) {
        target[0xf8] = 1;
        return;
    }
    FUN_1421fddf0(target, 3);
}
}   // namespace f4m_1421fc330

// @f4 0x1421fc360
namespace f4m_1421fc360 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {

class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        uint8_t unknown000[0xe4];
        int32_t unknown0e4;
        uint8_t unknown0e8[4];
        uint8_t unknown0ec;
    };
};

}
}

void FUN_1421fc360(Scaleform::GFx::MovieDataDef::LoadTaskData* object)
{
    if (object->unknown0e4 <= 1)
        object->unknown0ec = 1;
}
}   // namespace f4m_1421fc360

// @f4 0x1421fc380
namespace f4m_1421fc380 {
extern void (*DAT_142c17538)(void*);
extern void (*DAT_142c17530)(void*);

void FUN_14203f5b0(void* p);
void FUN_14203fc30(void* p);
void FUN_142040300(void* p);

struct Inner_1421fc380 {
    uint8_t unk00[0x40];
    void* unk40;
};

struct Object_1421fc380 {
    uint8_t unk00[0x18];
    Inner_1421fc380* unk18;
    uint64_t unk20;
    uint8_t unk28[0x20];
    CRITICAL_SECTION cs48;
    uint8_t unk70[0x8];
    uint64_t unk78;
    uint8_t unk80[0x18];
    CRITICAL_SECTION cs98;
    uint8_t unkC0[0x20];
    int32_t flagsE0;
    uint8_t unkE4[0x14];
    uint8_t flagF8;
};

void FUN_1421fc380(Object_1421fc380* object)
{
    DAT_142c17538(&object->cs48);
    object->unk78 = 0;
    DAT_142c17530(&object->cs48);

    DAT_142c17538(&object->cs98);
    object->unk20 = 0;
    DAT_142c17530(&object->cs98);

    if ((object->flagsE0 & 0xf) <= 1)
        object->flagF8 = 1;

    Inner_1421fc380* inner = object->unk18;
    void* target = inner->unk40;
    void* block = *(void**)((uint8_t*)target + 0xf8);
    if (block) {
        FUN_14203f5b0((uint8_t*)block + 0x10);
        FUN_14203fc30((uint8_t*)*(void**)((uint8_t*)target + 0xf8) + 0x38);
        FUN_142040300((uint8_t*)block + 0x10);
    }
}
}   // namespace f4m_1421fc380

// @f4 0x1421fc420
namespace f4m_1421fc420 {
// src: PC_PDB_2019 0x1421fc420
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp line 74 (DataAllocator::OverflowAlloc)
// Layout: GFx_MovieDef.h (DataAllocator, Block); Kernel/SF_Memory.h (MemoryHeap, SF_HEAP_ALLOC expands to a heap Alloc call)

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;

class MemoryHeap
{
public:
    virtual void Reserved0() { }
    virtual void Reserved1() { }
    virtual void Reserved2() { }
    virtual void Reserved3() { }
    virtual void Reserved4() { }
    virtual void Reserved5() { }
    virtual void Reserved6() { }
    virtual void Reserved7() { }
    virtual void Reserved8() { }
    virtual void Reserved9() { }
    virtual void* Alloc(UPInt size, unsigned tags);
};

namespace GFx {

class DataAllocator
{
    struct Block
    {
        Block*      pNext;
    };

    enum AllocConstants
    {
        BlockSize = 8192 - sizeof(Block*) - 8
    };

    UByte*          pCurrent;
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;

    inline void* AllocIndividual(UPInt bytes);

public:
    void* OverflowAlloc(UPInt bytes);
};

inline void* DataAllocator::AllocIndividual(UPInt bytes)
{
    Block* pblock = (Block*) pHeap->Alloc(bytes + sizeof(Block), 0);
    if (!pblock)
        return 0;
    pblock->pNext = pAllocations;
    pAllocations = pblock;
    return pblock + 1;
}

void* DataAllocator::OverflowAlloc(UPInt bytes)
{
    if (bytes > BlockSize / 2)
        return AllocIndividual(bytes);

    if (bytes > BytesLeft)
    {
        Block* pblock = (Block*) pHeap->Alloc(BlockSize + sizeof(Block), 0);
        if (!pblock)
            return 0;
        pblock->pNext = pAllocations;
        pAllocations = pblock;
        pCurrent = (UByte*) (pblock + 1);
        BytesLeft = BlockSize;
    }

    void* pmem = pCurrent;
    pCurrent += bytes;
    BytesLeft -= bytes;

    return pmem;
}

} // namespace GFx

} // namespace Scaleform
}   // namespace f4m_1421fc420

// @f4 0x1421fc4f0
namespace f4m_1421fc4f0 {
struct Object
{
    void** items;
    uint64_t count;
};

void FUN_1421fd490(Object* object, Object* target, uint64_t count);
void FUN_1421281b0(void* source);

void FUN_1421fc4f0(Object* object, void* const& source)
{
    FUN_1421fd490(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            FUN_1421281b0(source);
        *last = source;
    }
}
}   // namespace f4m_1421fc4f0

// @f4 0x1421fc550
namespace f4m_1421fc550 {
struct Object
{
    void** items;
    uint64_t count;
};

void FUN_1421fd540(Object* object, Object* target, uint64_t count);
void FUN_1421281b0(void* source);

void FUN_1421fc550(Object* object, void* const& source)
{
    FUN_1421fd540(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            FUN_1421281b0(source);
        *last = source;
    }
}
}   // namespace f4m_1421fc550

// @f4 0x1421fc5b0
namespace f4m_1421fc5b0 {
struct Object
{
    void** items;
    uint64_t count;
};

void FUN_1421fd5f0(Object* object, Object* target, uint64_t count);
void FUN_1421281b0(void* source);

void FUN_1421fc5b0(Object* object, void* const& source)
{
    FUN_1421fd5f0(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            FUN_1421281b0(source);
        *last = source;
    }
}
}   // namespace f4m_1421fc5b0

// @f4 0x1421fc610
namespace f4m_1421fc610 {
extern void FUN_142122aa0(uint64_t, uint64_t);
extern void FUN_1421fd6a0(uint64_t, uint64_t, uint64_t);

void FUN_1421fc610(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  FUN_1421fd6a0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + (argument1[1] + -1) * 8;
  if (value1 != 0) {
    FUN_142122aa0((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_1421fc610

// @f4 0x1421fc660
namespace f4m_1421fc660 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { class FontResource; }

    template<class T, int SID>
    struct AllocatorGH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421fc660
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::FontResource*, AllocatorGH<GFx::FontResource*, 2>, ArrayDefaultPolicy>::PushBack(GFx::FontResource* const& val);
}
}   // namespace f4m_1421fc660

// @f4 0x1421fc6e0
namespace f4m_1421fc6e0 {
// Scaleform types (not in shared headers; Q5 flagged, accepted)

namespace Scaleform {

template <class T, uint32_t N>
struct AllocatorLH {
    T stackData[N];
    T* pHeap;
};

struct ArrayDefaultPolicy {
    uint64_t Capacity;
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase {
    T* Data;
    uint64_t Size;
    Allocator Allocator_;
    Policy Policy_;
};

template <class T, class Allocator, class Policy>
struct ArrayData : ArrayDataBase<T, Allocator, Policy> {
    void PushBack(const T& val);
};

struct AllocatorDHBase {
    void* pHeap;
};

template <class T, uint32_t N>
struct AllocatorDH : AllocatorDHBase {
    T stackData[N];
};

// ArrayDataDH - the inner data of ArrayDH (32 bytes total)
template <class T, class Pol>
struct ArrayDataDH {
    T* Data;
    uint64_t Size;
    Pol Policy;
    void* pHeap;
};

template <class T, uint32_t N, class Pol>
struct ArrayDH {
    ArrayDataDH<T, Pol> Data;
};

struct StringDH {
    uint16_t* Data;
    void* pHeap;
};

namespace GFx {

namespace MovieDataDef {

struct FrameLabelInfo {
    uint16_t* Name;
    unsigned int Frame;
};

struct SceneInfo {
    StringDH Name;
    unsigned int Offset;
    unsigned int NumFrames;
    ArrayDH<FrameLabelInfo, 2, ArrayDefaultPolicy> Labels;
};

} // namespace MovieDataDef

} // namespace GFx

} // namespace Scaleform

// External declarations (callees by FUN_ address)
void __fastcall FUN_1421fd3f0(
    Scaleform::ArrayDataBase<Scaleform::GFx::MovieDataDef::SceneInfo,
        Scaleform::AllocatorLH<Scaleform::GFx::MovieDataDef::SceneInfo, 2>,
        Scaleform::ArrayDefaultPolicy>* pThis,
    void* pArr,
    uint64_t newSize);

void __fastcall FUN_1421247a0(
    Scaleform::StringDH* dst,
    const Scaleform::StringDH* src,
    void* heap);

void __fastcall FUN_1421f6840(
    Scaleform::ArrayDataDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,
        Scaleform::ArrayDefaultPolicy>* pThis,
    void* srcData,
    uint64_t srcSize);

// PushBack implementation
template <>
void Scaleform::ArrayData<
    Scaleform::GFx::MovieDataDef::SceneInfo,
    Scaleform::AllocatorLH<Scaleform::GFx::MovieDataDef::SceneInfo, 2>,
    Scaleform::ArrayDefaultPolicy>::PushBack(
    const Scaleform::GFx::MovieDataDef::SceneInfo& val) // src: PC_PDB_2019 0x1421fc6e0
{
    FUN_1421fd3f0(this, this, this->Size + 1);

    Scaleform::GFx::MovieDataDef::SceneInfo* pNew =
        &this->Data[this->Size - 1];

    if (pNew != nullptr) {
        FUN_1421247a0(&pNew->Name, &val.Name, val.Name.pHeap);
        pNew->Offset = val.Offset;
        pNew->NumFrames = val.NumFrames;
        Scaleform::ArrayDataDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,
            Scaleform::ArrayDefaultPolicy>* pLabels = &pNew->Labels.Data;
        pLabels->Data = nullptr;
        pLabels->Size = 0;
        pLabels->Policy.Capacity = 0;
        pLabels->pHeap = val.Labels.Data.pHeap;
        FUN_1421f6840(pLabels, val.Labels.Data.Data, val.Labels.Data.Size);
    }
}
}   // namespace f4m_1421fc6e0

// @f4 0x1421fc760
namespace f4m_1421fc760 {
struct Object
{
    void** items;
    uint64_t count;
};

void FUN_1421fd490(Object* object, Object* target, uint64_t count);
void FUN_1421281b0(void* source);

void FUN_1421fc760(Object* object, void* const& source)
{
    FUN_1421fd490(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            FUN_1421281b0(source);
        *last = source;
    }
}
}   // namespace f4m_1421fc760

// @f4 0x1421fc7c0
namespace f4m_1421fc7c0 {
struct Object
{
    void** items;
    uint64_t count;
};

void FUN_1421fd540(Object* object, Object* target, uint64_t count);
void FUN_1421281b0(void* source);

void FUN_1421fc7c0(Object* object, void* const& source)
{
    FUN_1421fd540(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            FUN_1421281b0(source);
        *last = source;
    }
}
}   // namespace f4m_1421fc7c0

// @f4 0x1421fc820
namespace f4m_1421fc820 {
struct Object
{
    void** items;
    uint64_t count;
};

void FUN_1421fd5f0(Object* object, Object* target, uint64_t count);
void FUN_1421281b0(void* source);

void FUN_1421fc820(Object* object, void* const& source)
{
    FUN_1421fd5f0(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            FUN_1421281b0(source);
        *last = source;
    }
}
}   // namespace f4m_1421fc820

// @f4 0x1421fc880
namespace f4m_1421fc880 {
extern void FUN_142122aa0(uint64_t, uint64_t);
extern void FUN_1421fd6a0(uint64_t, uint64_t, uint64_t);

void FUN_1421fc880(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  FUN_1421fd6a0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + (argument1[1] + -1) * 8;
  if (value1 != 0) {
    FUN_142122aa0((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_1421fc880

// @f4 0x1421fcca0
namespace f4m_1421fcca0 {
void FUN_14210ec90(void*, void*);

void FUN_1421fcca0(void* apArg1, void* apArg2)
{
    FUN_14210ec90(apArg2, apArg2);
}
}   // namespace f4m_1421fcca0

// @f4 0x1421fccb0
namespace f4m_1421fccb0 {
void FUN_14210ec90(void*, void*);

void FUN_1421fccb0(void* apArg1, void* apArg2)
{
    FUN_14210ec90(apArg2, apArg2);
}
}   // namespace f4m_1421fccb0

// @f4 0x1421fccc0
namespace f4m_1421fccc0 {
struct String
{
    void* m0;
    int m8;
    int mc;
    int m10;
    int m14;
};

struct TagInfo
{
    int m0;
    int m4;
    int m8;
    int mc;
};

struct Object5
{
    uint8_t pad0[0x8];
    volatile long m8;
};

struct MemoryHeap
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
    virtual void vf12(Object5*);
};

extern "C" MemoryHeap* DAT_146577eb0;

extern "C" String* FUN_142122aa0(String*, const String*, const TagInfo*, bool);

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(String*, bool);
};

struct Object2
{
    uint8_t pad0[0x28];
    Object4* m28;
};

struct LoadProcess
{
    uint8_t pad0[0x18];
    Object2* m18;

    void FUN_1421fccc0(const String& fileURL, const TagInfo& tagInfo, bool calledFromDefSprite);
};

void LoadProcess::FUN_1421fccc0(const String& fileURL, const TagInfo& tagInfo, bool calledFromDefSprite)
{
    Object4* pBindProcess = this->m18->m28;
    if (pBindProcess == 0)
        return;

    String str;
    int tag8 = tagInfo.m8;
    int tag12 = tagInfo.mc;
    int tag4 = tagInfo.m4;
    int tag0 = tagInfo.m0;

    FUN_142122aa0(&str, &fileURL, &tagInfo, calledFromDefSprite);
    str.m8 = tag0;
    str.mc = tag4;
    str.m10 = tag8;
    str.m14 = tag12;

    pBindProcess->vf2(&str, calledFromDefSprite);

    Object5* ref = (Object5*)(((uintptr_t)str.m0) & ~(uintptr_t)3);
    if (_InterlockedDecrement(&ref->m8) == 0)
        DAT_146577eb0->vf12(ref);
}
}   // namespace f4m_1421fccc0

// @f4 0x1421fcda0
namespace f4m_1421fcda0 {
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
class FontResource;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421fcda0
template <>
void ArrayDataBase<Scaleform::GFx::FontResource*, AllocatorGH<Scaleform::GFx::FontResource*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::GFx::FontResource*, 2> Allocator;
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
            Data = (Scaleform::GFx::FontResource**)Allocator::Realloc(Data, sizeof(Scaleform::GFx::FontResource*) * newCapacity);
        } else {
            Data = (Scaleform::GFx::FontResource**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::FontResource*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421fcda0

// @f4 0x1421fce40
namespace f4m_1421fce40 {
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
}

namespace Scaleform {
namespace GFx {
class ExecuteTag;

class TimelineDef
{
public:
    struct Frame
    {
        Scaleform::GFx::ExecuteTag** pTagPtrList;
        unsigned int TagCount;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421fce40
template <>
void ArrayDataBase<Scaleform::GFx::TimelineDef::Frame, AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 2> Allocator;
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
            Data = (Scaleform::GFx::TimelineDef::Frame*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::TimelineDef::Frame) * newCapacity);
        } else {
            Data = (Scaleform::GFx::TimelineDef::Frame*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::TimelineDef::Frame) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421fce40

// @f4 0x1421fcee0
namespace f4m_1421fcee0 {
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

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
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
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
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

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { namespace GFx { namespace MovieDataDef { struct SceneInfo { char pad[56]; }; }}}
namespace Scaleform {

// src: PC_PDB_2019 0x1421fcee0
template void ArrayDataBase<GFx::MovieDataDef::SceneInfo, AllocatorLH<GFx::MovieDataDef::SceneInfo, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace f4m_1421fcee0

// @f4 0x1421fcf80
namespace f4m_1421fcf80 {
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
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
class MovieDefImpl;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421fcf80
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 2> Allocator;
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
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421fcf80
