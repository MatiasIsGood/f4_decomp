// src/f4staging/f4blk_1423e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423e7060
namespace f4m_1423e7060 {
extern "C" uint32_t DAT_142f0f6f8[];

struct Cls_1423e7060 {
    uint8_t unk00[0x70];
    uint8_t* data;
    uint8_t unk78[0x10];
    uint64_t size;
};

extern "C" uint64_t FUN_1423e7060(Cls_1423e7060* self, uint64_t index, uint8_t* dest)
{
    if (index >= self->size) {
        return 0;
    }
    uint8_t* src = self->data;
    uint8_t c = src[index];
    *dest = c;
    ++dest;
    ++index;
    uint32_t count = DAT_142f0f6f8[c] - 1;
    if (count != 0) {
        do {
            src = self->data;
            c = src[index];
            *dest = c;
            ++index;
            ++dest;
            --count;
        } while (count != 0);
    }
    return index;
}
}   // namespace f4m_1423e7060

// @f4 0x1423e70c0
namespace f4m_1423e70c0 {
// src: Scaleform MemoryHeap (Realloc is virtual 0x58)
class MemoryHeap_1423e70c0
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();    virtual void* Realloc(void* block, uint64_t newSize); // 0x58
};

extern MemoryHeap_1423e70c0* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

// Reasoned: Scaleform::Memory::Realloc on the global heap.
void* FUN_1423e70c0(void* block, uint64_t newSize)
{
    return DAT_146577eb0->Realloc(block, newSize);
}
}   // namespace f4m_1423e70c0

// @f4 0x1423e7190
namespace f4m_1423e7190 {
struct ByteArray
{
    uint8_t* data;
    size_t size;
    size_t capacity;

    void FUN_1423e7190(size_t newSize);
};

void FUN_1423e70e0(ByteArray* array, const void* heapOwner, size_t capacity);

void ByteArray::FUN_1423e7190(size_t newSize)
{
    if (newSize < size)
    {
        if (newSize < capacity / 2)
            FUN_1423e70e0(this, this, newSize);
    }
    else if (newSize > capacity)
    {
        FUN_1423e70e0(this, this, newSize + newSize / 4);
    }
    size = newSize;
}
}   // namespace f4m_1423e7190

// @f4 0x1423e7210
namespace f4m_1423e7210 {
extern "C" void FUN_1423e70e0(void* self, void* alloc, size_t cap);
struct GArr {
    void* data;
    size_t size;
    size_t cap;
    void FUN_1423e7210(void* alloc, size_t newSize);
};
void GArr::FUN_1423e7210(void* alloc, size_t newSize) {
    if (newSize < size) {
        if (newSize >= (cap >> 1)) {
            size = newSize;
            return;
        }
        FUN_1423e70e0(this, alloc, newSize);
    } else {
        if (newSize <= cap) {
            size = newSize;
            return;
        }
        FUN_1423e70e0(this, alloc, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace f4m_1423e7210

// @f4 0x1423e7350
namespace f4m_1423e7350 {
namespace Scaleform
{
struct AllocInfo;

// src: reasoned from the heap allocation interface
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* AllocSysDirect(size_t size);
    virtual void FreeSysDirect(void* ptr, size_t size);
    virtual MemoryHeap* GetAllocHeap(const void* ptr);
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* Realloc(void* ptr, size_t size);
    virtual void Free(void* ptr);
    virtual size_t GetUsableSize(const void* ptr);
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
};
}

extern "C" Scaleform::MemoryHeap* DAT_146577eb0;
extern "C" const unsigned DAT_142f0f6f8[];

namespace Scaleform
{
class RefCountImpl;

// src: PC_PDB_2019 0x1423e7350 (array type)
// src: reasoned member names from inline and heap buffer growth
template <class T, size_t StaticSize, size_t GrowFactor>
class ArrayStaticBuffPOD
{
public:
    void PushBack(const T& value)
    {
        if (Size < StaticSize)
        {
            StaticData[Size] = value;
        }
        else
        {
            if (Size == StaticSize)
            {
                Capacity *= GrowFactor;
                T* newData = static_cast<T*>(
                    Heap ? Heap->Alloc(Capacity * sizeof(T), nullptr)
                         : DAT_146577eb0->AllocAutoHeap(this, Capacity * sizeof(T), nullptr));
                DynamicData = newData;
                memcpy(newData, StaticData, sizeof(StaticData));
            }
            else if (Size >= Capacity)
            {
                Capacity *= GrowFactor;
                DynamicData = static_cast<T*>(
                    DAT_146577eb0->Realloc(DynamicData, Capacity * sizeof(T)));
            }
            DynamicData[Size] = value;
        }
        ++Size;
    }

private:
    MemoryHeap* Heap;
    size_t Size;
    size_t Capacity;
    T StaticData[StaticSize];
    T* DynamicData;
};

namespace Render
{
class Font;
class Image;
class FontCacheHandle;

// src: reasoned from the glyph and shadow parameters
struct GlyphParam
{
    FontCacheHandle* Font;
    unsigned short GlyphIndex;
    unsigned short FontSize;
    unsigned short Flags;
    unsigned short BlurX;
    unsigned short BlurY;
    unsigned short BlurStrength;
};

struct TextFieldParam
{
    GlyphParam TextParam;
    GlyphParam ShadowParam;
    unsigned ShadowColor;
    float ShadowOffsetX;
    float ShadowOffsetY;
};

// src: reasoned coordinate names for the layout rectangle
template <class T>
struct Rect
{
    T x1;
    T y1;
    T x2;
    T y2;
};

// src: PC_PDB_2019 0x1423e7350
class TextLayout
{
public:
    class Builder
    {
        TextFieldParam Param;
        Rect<float> Bounds;
        Rect<float> ClipBox;
        ArrayStaticBuffPOD<unsigned char, 1024, 2> Data;
        ArrayStaticBuffPOD<Font*, 32, 2> Fonts;
        ArrayStaticBuffPOD<Image*, 32, 2> Images;
        ArrayStaticBuffPOD<RefCountImpl*, 32, 2> RefCntData;
        Font* LastFont;
        float LastScale;

        void recordData(const unsigned char* data);
    };
};

// src: PC_PDB_2019 0x1423e7350
void TextLayout::Builder::recordData(const unsigned char* data)
{
    unsigned size = DAT_142f0f6f8[*data];
    while (size--)
        Data.PushBack(*data++);
}
}
}
}   // namespace f4m_1423e7350

// @f4 0x1423e74b0
namespace f4m_1423e74b0 {
void FUN_1423e74d0(void* apThis, int aiA, void* apB, void* apC, void* apD);

void FUN_1423e74b0(void** apThis, void* apA, void* apB)
{
	FUN_1423e74d0(apThis, 0, apThis[1], apA, apB);
}
}   // namespace f4m_1423e74b0

// @f4 0x1423e74d0
namespace f4m_1423e74d0 {
extern "C" void* FUN_1423e74d0(void* self, int64_t first, int64_t last, int* value, int (*comp)(void*, int));

extern "C" void* FUN_1423e74d0(void* self, int64_t first, int64_t last, int* value, int (*comp)(void*, int))
{
    int64_t count = last - first;
    if (count > 0) {
        do {
            int64_t half = count >> 1;
            int64_t mid = half + first;
            void* elem = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(self)) + (mid << 6);
            if (comp(elem, *value)) {
                first = mid + 1;
                count += -1 - half;
            } else {
                count = half;
            }
        } while (count > 0);
    }
    return reinterpret_cast<void*>(first);
}
}   // namespace f4m_1423e74d0

// @f4 0x1423e76e0
namespace f4m_1423e76e0 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18And20And28And30(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint32_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint16_t*>(fields + 48) = 0;
    return fields;
}
}   // namespace f4m_1423e76e0

// @f4 0x1423e7700
namespace f4m_1423e7700 {
// src: PC_PDB_2019 0x1423e7700
extern "C" void FUN_1423e8220(void* self);

struct Reader
{
    volatile void* source;    // 0x00
    volatile void* buffer;    // 0x08
    volatile uint64_t size;   // 0x10
    volatile int64_t position;// 0x18
    volatile void* chunk;     // 0x20
    volatile int64_t chunkEnd;// 0x28
    volatile void* fields[4]; // 0x30..0x47
    volatile uint8_t failed;  // 0x50

    Reader* init(void* s, void* b, uint64_t n);
};

Reader* Reader::init(void* s, void* b, uint64_t n)
{
    source = s;
    buffer = b;
    size = n;
    position = -1;
    chunkEnd = -1;
    chunk = 0;
    fields[0] = 0;
    fields[1] = 0;
    fields[2] = 0;
    fields[3] = 0;
    failed = 0;
    FUN_1423e8220(this);
    return this;
}
}   // namespace f4m_1423e7700

// @f4 0x1423e7750
namespace f4m_1423e7750 {
namespace Scaleform
{
namespace Render
{
namespace Text
{
class Highlighter
{
public:
    unsigned char m_pad_0000[56];
};

class HighlightDesc
{
public:
    HighlightDesc();

    unsigned __int64 StartPos;                              // +0x00
    unsigned __int64 EndPos;                                // +0x08
    unsigned __int64 StyleId;                               // +0x10
    unsigned __int64 Length;                                // +0x18
    unsigned __int64 RangeStart;                            // +0x20
    unsigned __int64 RangeEnd;                              // +0x28
    unsigned __int64 Overlap;                               // +0x30
    bool Valid;                                             // +0x38
    unsigned char m_pad_0039[7];                            // +0x39
};

class HighlighterRangeIterator
{
public:
    HighlighterRangeIterator(Highlighter const* pmanager, unsigned __int64 startPos, unsigned int flags);

private:
    void InitCurDesc();

public:
    Highlighter const* pManager;                            // +0x00
    unsigned __int64 CurTextPos;                            // +0x08
    unsigned __int64 CurRangeIndex;                         // +0x10
    HighlightDesc CurDesc;                                  // +0x18
    unsigned int Flags;                                     // +0x58
};
}
}
}

// src: PC_PDB_2019 0x1423e7750
Scaleform::Render::Text::HighlightDesc::HighlightDesc()
    : StartPos(~static_cast<unsigned __int64>(0))
    , EndPos(0)
    , StyleId(~static_cast<unsigned __int64>(0))
    , Length(0)
    , RangeStart(0)
    , RangeEnd(0)
    , Overlap(0)
    , Valid(false)
{
}

Scaleform::Render::Text::HighlighterRangeIterator::HighlighterRangeIterator(Scaleform::Render::Text::Highlighter const* pmanager,
                                                                          unsigned __int64 startPos, unsigned int flags)
    : pManager(pmanager)
    , CurTextPos(startPos)
    , CurRangeIndex(0)
    , CurDesc()
    , Flags(flags)
{
    InitCurDesc();
}
}   // namespace f4m_1423e7750

// @f4 0x1423e78c0
namespace f4m_1423e78c0 {
struct Src_1423e78c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint8_t unk50;
};

struct Dst_1423e78c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint8_t unk38;
};

extern "C" Dst_1423e78c0* FUN_1423e78c0(Src_1423e78c0* self, Dst_1423e78c0* out)
{
    out->unk00 = self->unk18;
    out->unk08 = self->unk20;
    out->unk10 = self->unk28;
    out->unk18 = self->unk30;
    out->unk20 = self->unk38;
    out->unk28 = self->unk40;
    out->unk2c = self->unk44;
    out->unk30 = self->unk48;
    out->unk34 = self->unk4c;
    out->unk38 = self->unk50;
    return out;
}
}   // namespace f4m_1423e78c0

// @f4 0x1423e7910
namespace f4m_1423e7910 {
extern "C" {
    extern void FUN_1423e8220(void* rcx);
}

struct FUN_1423e7910_Object
{
    uint8_t unk00[0x8];
    void* ptr;
    void* end;
};

extern "C" void FUN_1423e7910(FUN_1423e7910_Object* self)
{
    void* current = self->ptr;
    if (current < self->end)
    {
        void* next = (void*)((uintptr_t)current + 1);
        self->ptr = next;
        FUN_1423e8220(self);
    }
}
}   // namespace f4m_1423e7910

// @f4 0x1423e7930
namespace f4m_1423e7930 {
extern "C" void FUN_1423e8320(void* obj);

struct TargetStruct
{
    void* vtable;
    uint8_t unk08[0x08];
    void* unk10;
    uint8_t unk18[0x20];
    void* unk38;
};

extern "C" void FUN_1423e7930(TargetStruct* self)
{
    void* vtable = self->vtable;
    void** vtable_ptr = (void**)vtable;
    void* val = vtable_ptr[1];

    if (self->unk10 < val)
    {
        if (self->unk38 != nullptr)
        {
            FUN_1423e8320(self);
        }
    }
}
}   // namespace f4m_1423e7930

// @f4 0x1423e7950
namespace f4m_1423e7950 {
extern "C" {
    extern void FUN_1423e8220(void* rcx);
}

struct FUN_1423e7950_Object
{
    uint8_t unk00[0x8];
    void* ptr_a;
    void* ptr_b;
};

extern "C" void FUN_1423e7950(FUN_1423e7950_Object* rcx, uint64_t rdx)
{
    void* rax = rcx->ptr_a;
    if (rax < rcx->ptr_b)
    {
        if (rdx != 0)
        {
            void* new_ptr = (void*)((uintptr_t)rax + rdx);
            rcx->ptr_a = new_ptr;
            FUN_1423e8220(rcx);
        }
    }
}
}   // namespace f4m_1423e7950

// @f4 0x1423e7970
namespace f4m_1423e7970 {
namespace Scaleform { namespace Render { namespace Text {
struct HighlightDesc
{
    unsigned long long StartPos;
    unsigned long long Length;
    long long Offset;
    unsigned long long AdjStartPos;
    unsigned long long GlyphNum;
    unsigned int Id;
    unsigned int Info;
    char unk30[16];
};
class Highlighter
{
public:
    HighlightDesc* Data;
    unsigned long long Size;
    unsigned long long Policy;
    unsigned int LastId;
    unsigned long long CorrectionPos;
    unsigned long long CorrectionLen;
    bool Valid;
    char HasUnderline;
    HighlightDesc* CreateNewHighlighter(HighlightDesc* p);
    void FUN_1423e7970(HighlightDesc& merge);
};
// src: PC_PDB_2019 0x1423e7970
void Highlighter::FUN_1423e7970(HighlightDesc& merge)
{
    unsigned long long mergeEnd = merge.StartPos + merge.Length;
    bool merged = false;
    unsigned long long n = Size;
    for (unsigned long long i = 0; i < n; ++i)
    {
        HighlightDesc& desc = Data[i];
        unsigned long long descEnd = desc.StartPos + desc.Length;
        if (desc.StartPos <= merge.StartPos && merge.StartPos <= descEnd)
        {
            if (mergeEnd > descEnd)
            {
                merged = true;
                desc.Length += mergeEnd - descEnd;
                desc.GlyphNum = desc.Length;
                Valid = false;
                HasUnderline = 0;
            }
        }
        else if (desc.StartPos > merge.StartPos && desc.StartPos < mergeEnd)
        {
            unsigned long long d = desc.StartPos - merge.StartPos;
            merged = true;
            desc.StartPos -= d;
            desc.AdjStartPos = desc.StartPos;
            desc.Length += d;
            desc.GlyphNum = desc.Length;
            Valid = false;
            HasUnderline = 0;
            if (descEnd <= mergeEnd)
            {
                desc.Length += mergeEnd - descEnd;
                desc.GlyphNum = desc.Length;
            }
        }
    }
    if (!merged)
        CreateNewHighlighter(&merge);
}
}}}
}   // namespace f4m_1423e7970

// @f4 0x1423e7c50
namespace f4m_1423e7c50 {
struct Object_1423e7c50 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t key;
    uint32_t unk2c;
    uint64_t unk30;
    uint64_t unk38;
};

struct Container_1423e7c50 {
    Object_1423e7c50* entries;
    int64_t count;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
    uint8_t unk30_hi;
};

void* FUN_1423e8010(Container_1423e7c50* container, uint32_t key);
void FUN_1423e8530(Container_1423e7c50* container, int64_t index, Object_1423e7c50* item);

Object_1423e7c50* FUN_1423e7c50(Container_1423e7c50* container, Object_1423e7c50* item)
{
    container->unk30 = 0x0; container->unk30_hi = 0x0;
    uint32_t key = item->key;
    if (!FUN_1423e8010(container, key))
    {
        int64_t count = container->count;
        int64_t low = 0;
        while (count > 0)
        {
            int64_t half = count >> 1;
            int64_t mid = half + low;
            if ((int32_t)(container->entries[mid].key - key) < 0)
            {
                low = mid + 1;
                count = count - half - 1;
            }
            else
            {
                count = half;
            }
        }
        FUN_1423e8530(container, low, item);
        return &container->entries[low];
    }
    return 0;
}
}   // namespace f4m_1423e7c50

// @f4 0x1423e7d10
namespace f4m_1423e7d10 {
// src: PC_PDB_2019 0x1423e7d10
// Scaleform::Render::Text::Highlighter::CreateNewHighlighter

namespace Scaleform
{
namespace Render
{
namespace Text
{
struct HighlightDesc
{
    uint64_t StartPos;
    uint64_t Length;
    uint64_t AdjStartPos;
    uint64_t GlyphNum;
    uint64_t Info0;
    uint32_t Id;          // +0x28
    uint32_t Info1;
    uint64_t Info2;
    uint64_t Info3;
};

struct HighlightArray
{
    HighlightDesc* Data;
    size_t Size;
    size_t Policy;

    size_t GetSize() const { return Size; }
    const HighlightDesc& operator[](size_t index) const { return Data[index]; }
    HighlightDesc& operator[](size_t index) { return Data[index]; }

    void FUN_1423e8530(size_t index, const HighlightDesc& val); // ArrayBase::InsertAt
};

inline bool IdLess(const HighlightDesc& desc, unsigned id)
{
    return static_cast<int>(desc.Id - id) < 0;
}

inline size_t LowerBoundSliced(const HighlightArray& arr, size_t start, size_t end, unsigned val)
{
    intptr_t first = static_cast<intptr_t>(start);
    intptr_t len = static_cast<intptr_t>(end - start);
    intptr_t half;
    intptr_t middle;
    while (len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if (IdLess(arr[middle], val))
        {
            first = middle + 1;
            len = len - half - 1;
        }
        else
            len = half;
    }
    return static_cast<size_t>(first);
}

inline size_t LowerBound(const HighlightArray& arr, unsigned val)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val);
}

class Highlighter
{
public:
    HighlightArray Highlighters; // +0x00
    unsigned LastId;             // +0x18
    uint32_t CorrectionData;
    uint64_t CursorData;
    uint64_t StateData;
    bool Valid;                  // +0x30
    bool HasUnderline;           // +0x31

    const HighlightDesc* GetHighlighterPtr(unsigned id) const
    {
        size_t i = LowerBound(Highlighters, id);
        if (i < Highlighters.GetSize() && Highlighters[i].Id == id)
            return &Highlighters[i];
        return 0;
    }

    HighlightDesc* FUN_1423e7d10(HighlightDesc* pdesc);
};

HighlightDesc* Highlighter::FUN_1423e7d10(HighlightDesc* pdesc)
{
    Valid = false;
    HasUnderline = false;
    unsigned id;
    do
    {
        id = ++LastId;
    } while (GetHighlighterPtr(id) != 0);
    pdesc->Id = id;
    size_t i = LowerBound(Highlighters, id);
    Highlighters.FUN_1423e8530(i, *pdesc);
    return &Highlighters[i];
}
}
}
}
}   // namespace f4m_1423e7d10

// @f4 0x1423e7e20
namespace f4m_1423e7e20 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_Highlight.cpp line 167 (Highlighter::FreeHighlighter)
// src: IdComparator (Text_Highlight.cpp line 24); Alg::LowerBoundSliced (Kernel/SF_Alg.h); ArrayLH::RemoveAt (Kernel/SF_Array.h line 575)
// src: PC_PDB_2019 0x1423e7e20
typedef unsigned long long UPInt;
typedef long long SPInt;
typedef signed char SInt8;

extern "C" void* memmove(void*, const void*, UPInt);

namespace Scaleform {

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}
    UPInt Capacity;
};

template<class T, int SID> struct AllocatorLH
{
};

template<class T, class Alloc, class Policy> class ArrayData
{
public:
    typedef T ValueType;
    void Resize(UPInt newSize);
    void RemoveAt(UPInt index)
    {
        if (Size == 1)
        {
            Resize(0);
        }
        else
        {
            memmove(Data + index, Data + index + 1, (Size - 1 - index) * sizeof(T));
            --Size;
        }
    }
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt i) const { return Data[i]; }
    T& operator[](UPInt i) { return Data[i]; }

    T*    Data;
    UPInt Size;
    Policy SizePolicy;
};

namespace Render { namespace Text {

struct HighlightDesc
{
    UPInt StartPos;
    UPInt Length;
    SPInt Offset;
    UPInt AdjStartPos;
    UPInt GlyphNum;
    unsigned Id;
    unsigned unk2c;
    UPInt unk30;
    UPInt unk38;
};

struct IdComparator
{
    static int Compare(const HighlightDesc& p1, unsigned id)
    {
        return (int)p1.Id - (int)id;
    }
    static int Less(const HighlightDesc& p1, unsigned id)
    {
        return Compare(p1, id) < 0;
    }
};

class Highlighter
{
public:
    bool FreeHighlighter(unsigned id);
    void Invalidate() { Valid = false; HasUnderline = 0; }

private:
    ArrayData<HighlightDesc, AllocatorLH<HighlightDesc, 2>, ArrayDefaultPolicy> Highlighters;
    UPInt unk18, unk20, unk28;
    bool  Valid;
    SInt8 HasUnderline;
};

} // Text
} // Render

namespace Alg {

template<class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while (len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if (less(arr[middle], val))
        {
            first = middle + 1;
            len   = len - half - 1;
        }
        else
        {
            len = half;
        }
    }
    return (UPInt)first;
}

template<class Array, class Value, class Less>
UPInt LowerBound(const Array& arr, const Value& val, Less less)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
}

} // Alg

namespace Render { namespace Text {

bool Highlighter::FreeHighlighter(unsigned id)
{
    UPInt i = Alg::LowerBound(Highlighters, id, IdComparator::Less);
    if (i < Highlighters.GetSize() && Highlighters[i].Id == id)
    {
        Highlighters.RemoveAt(i);
        Invalidate();
        return true;
    }
    return false;
}

} // Text
} // Render

} // Scaleform
}   // namespace f4m_1423e7e20

// @f4 0x1423e7f00
namespace f4m_1423e7f00 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_Highlight.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423e7f00
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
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
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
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
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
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
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
}
namespace Scaleform { namespace Alg {
template<class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;
    while(len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if(less(arr[middle], val))
        {
            first = middle + 1;
            len   = len - half - 1;
        }
        else
        {
            len = half;
        }
    }
    return (UPInt)first;
}
template<class Array, class Value, class Less>
UPInt LowerBound(const Array& arr, const Value& val, Less less)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
}
}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color()                                                            { }
    inline Color(const Color &c)                                              { SetColor(c); }
    inline Color(UInt32 raw32)                                                { SetColor(raw32); }
    inline void            SetColor(const Color &c)                            { Raw = c.Raw; }
    inline void            SetColor(UInt32 raw)                                { Raw = raw; }
    inline const Color&   operator =  (const Color &c)        { Raw = c.Raw; return *this; }
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform {
namespace Render {
namespace Text {
struct HighlightInfo : public NewOverrideBase<StatRender_Text_Mem>
{
    Color       BackgroundColor;
    Color       TextColor;
    Color       UnderlineColor;
    UByte       Flags;
    HighlightInfo()                  { Reset(); }
    void Reset() { BackgroundColor = TextColor = UnderlineColor = 0; Flags = 0; }
};
struct HighlightDesc
{
    UPInt                   StartPos;
    UPInt                   Length;
    SPInt                   Offset;
    UPInt                   AdjStartPos;
    UPInt                   GlyphNum;
    unsigned                Id;
    HighlightInfo           Info;
    HighlightDesc():
        StartPos(Scaleform::UInt64(0xFFFFFFFFFFFFFFFF)),Length(0),Offset(-1),AdjStartPos(0),GlyphNum(0),Id(0) {}
};
class Highlighter : public NewOverrideBase<StatRender_Text_Mem>
{
protected:
    ArrayLH<HighlightDesc>  Highlighters;
public:
    HighlightDesc GetHighlighter(unsigned id) const;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct IdComparator
{
    static int Compare(const HighlightDesc& p1, unsigned id)
    {
        return (int)p1.Id - (int)id;
    }
    static int Less(const HighlightDesc& p1, unsigned id)
    {
        return Compare(p1, id) < 0;
    }
};
HighlightDesc Highlighter::GetHighlighter(unsigned id) const
{
    UPInt i = Alg::LowerBound(Highlighters, id, IdComparator::Less);
    if (i < Highlighters.GetSize() && Highlighters[i].Id == id)
        return Highlighters[i];
    return HighlightDesc();
}
}}}
}   // namespace f4m_1423e7f00
