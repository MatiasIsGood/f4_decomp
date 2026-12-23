// src/f4staging/f4blk_142300000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x142301000
namespace f4m_142301000 {
struct ScaleformResource;
struct MemoryHeap;

struct ResourceEntry
{
    ScaleformResource* resource;
    void* context;
};

void FUN_14210ecb0(ScaleformResource* resource);

inline void ReleaseEntries(ResourceEntry* entries, size_t first, size_t count)
{
    uintptr_t address = reinterpret_cast<uintptr_t>(entries + first + count) - sizeof(ResourceEntry);
    while (count)
    {
        const ResourceEntry& entry = *reinterpret_cast<const ResourceEntry*>(address);
        if (entry.resource)
            FUN_14210ecb0(entry.resource);
        address -= sizeof(ResourceEntry);
        --count;
    }
}

struct ResourceArray
{
    ResourceEntry* entries;
    size_t size;
    size_t capacity;

    void FUN_142301000(MemoryHeap* heap, size_t requested);
};

void FUN_142300d40(ResourceArray* array, MemoryHeap* heap, size_t capacity);

void ResourceArray::FUN_142301000(MemoryHeap* heap, size_t requested)
{
    if (requested < size)
    {
        ReleaseEntries(entries, requested, size - requested);
        if (requested < capacity / 2)
            FUN_142300d40(this, heap, requested);
    }
    else if (requested > capacity)
    {
        FUN_142300d40(this, heap, requested + requested / 4);
    }
    size = requested;
}
}   // namespace f4m_142301000

// @f4 0x1423010c0
namespace f4m_1423010c0 {
struct GFxArrayData1423010c0;
void FUN_142300de0(GFxArrayData1423010c0* array, const void* heapAddr, uint64_t capacity);

struct GFxArrayData1423010c0 {
    void* data;
    uint64_t size;
    uint64_t capacity;

    void ResizeNoConstruct(const void* heapAddr, uint64_t newSize);
};

// src: reasoned name (grows or shrinks the reserved block, then sets the element count)
void GFxArrayData1423010c0::ResizeNoConstruct(const void* heapAddr, uint64_t newSize)
{
    if (newSize < size) {
        if (newSize < (capacity >> 1))
            FUN_142300de0(this, heapAddr, newSize);
    } else if (newSize > capacity) {
        FUN_142300de0(this, heapAddr, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace f4m_1423010c0

// @f4 0x142301400
namespace f4m_142301400 {
// permuter: matched under flags: /O2 /GS /MD /GR

extern void FUN_1423e8e30(uint64_t, uint64_t);

void FUN_142301400(int64_t *argument1,uint32_t *argument2)
{
  int64_t value1;
  int64_t value3;
  uint64_t value2;

  value2 = 0;
  *(uint32_t *)(argument1 + 4) = *argument2;
  if ((uint64_t)argument1[1] > 0) {
    value3 = 0;
    do {
      int64_t * __restrict ptr = (int64_t *)(*argument1 + value3);
      value1 = *(int64_t *)(*ptr + 0x170);
      if (value1 != 0) {
        FUN_1423e8e30((uint64_t)(value1), (uint64_t)(argument1 + 4));
      }
      value2 = value2 + 1;
      value3 = 0x10 + value3;
    } while (value2 < (uint64_t)argument1[1]);
  }
  return;
}
}   // namespace f4m_142301400

// @f4 0x142301470
namespace f4m_142301470 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_StaticText.cpp, StaticTextSnapshotData::SetSelected
// src: PC_PDB_2019 0x142301470

namespace Scaleform {

typedef size_t         UPInt;
typedef unsigned int   UInt32;
typedef unsigned char  UByte;

class Color {
public:
    UInt32 Raw;
    Color() {}
    Color(UInt32 c) { Raw = c; }
    Color(const Color& c) { Raw = c.Raw; }
    Color& operator=(const Color& c) { Raw = c.Raw; return *this; }
};

template<class T> class Ptr {
public:
    T* pObject;
    T* operator->() const { return pObject; }
};

template<class T> inline T Min(T a, T b) { return (a < b) ? a : b; }

template<class T> class ArrayLH {
public:
    T*   Data;
    UPInt Size;
    UPInt Capacity;
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt index) const { return Data[index]; }
};

namespace Render { namespace Text {

struct HighlightInfo {
    enum { Flag_Background = 0x8 };
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    UByte Flags;
    HighlightInfo() { Reset(); }
    void Reset() { BackgroundColor = TextColor = UnderlineColor = 0; Flags = 0; }
    void SetBackgroundColor(const Color& backgr) { Flags |= Flag_Background; BackgroundColor = backgr; }
};

struct HighlightDesc {
    UPInt         StartPos;
    UPInt         Length;
    ptrdiff_t     Offset;
    UPInt         AdjStartPos;
    UPInt         GlyphNum;
    unsigned      Id;
    HighlightInfo Info;
    HighlightDesc() : StartPos((UPInt)-1), Length(0), Offset(-1), AdjStartPos(0), GlyphNum(0), Id(0) {}
};

class Highlighter {
public:
    char pad[8];
    void Add(HighlightDesc& desc);
    void Remove(const HighlightDesc& desc);
};

}}

namespace GFx {

class StaticTextSnapshotData;

class StaticTextCharacter
{
public:
    class HighlightDesc
    {
    public:
        Render::Text::Highlighter HighlightManager;
        Render::Text::Highlighter& GetManager() { return HighlightManager; }
    };

    char           pad[0x170];
    HighlightDesc* pHighlight;
    HighlightDesc* FUN_1422ff400();
    HighlightDesc* GetTextHighlighter() { return pHighlight; }
    friend class StaticTextSnapshotData;
protected:
    void           RecreateVisibleTextLayout();
};

class StaticTextSnapshotData
{
public:
    typedef Render::Text::HighlightDesc HighlightDesc;
    void SetSelected(UPInt start, UPInt end, bool bselect) const;

private:
    struct CharRef
    {
        Ptr<StaticTextCharacter> pChar;
        UPInt                    CharCount;
    };

    ArrayLH<CharRef> StaticTextCharRefs;
    char             SnapshotString[8];
    Color            SelectColor;
};

void StaticTextSnapshotData::SetSelected(UPInt start, UPInt end, bool bselect) const
{
    UPInt baseIdx = 0, lenUnprocessed = end - start, charStartIdx, charEndIdx;
    for (UPInt i = 0; i < StaticTextCharRefs.GetSize(); i++)
    {
        charStartIdx = baseIdx;
        charEndIdx = baseIdx + StaticTextCharRefs[i].CharCount;
        if ( (charStartIdx >= start && charStartIdx < end) ||
             (start >= charStartIdx && start < charEndIdx) )
        {
            StaticTextCharacter* pstc = StaticTextCharRefs[i].pChar.pObject;
            StaticTextCharacter::HighlightDesc* phighlight = pstc->GetTextHighlighter();
            if (!phighlight)
                phighlight = pstc->FUN_1422ff400();
            HighlightDesc desc;
            desc.Info.SetBackgroundColor(SelectColor);
            desc.StartPos = (baseIdx > start) ? 0 : (start - baseIdx);
            desc.Length = Min(lenUnprocessed, StaticTextCharRefs[i].CharCount - desc.StartPos);
            desc.GlyphNum = desc.Length;
            desc.AdjStartPos = desc.StartPos;
            if (bselect)
            {
                phighlight->GetManager().Add(desc);
            }
            else
            {
                phighlight->GetManager().Remove(desc);
            }
            lenUnprocessed -= desc.Length;
            pstc->RecreateVisibleTextLayout();
        }
        baseIdx = charEndIdx;
    }
}

}}
}   // namespace f4m_142301470

// @f4 0x142301600
namespace f4m_142301600 {
extern "C" void FUN_142300b50(void* dst, void* src);

struct CopiedFields {
    uint32_t f10;
    uint32_t f14;
    uint32_t f18;
    uint32_t f1c;
    uint32_t f20;
    uint32_t f24;
    uint32_t f28;
    uint32_t f2c;
    float    f30;
    uint32_t f34;
    uint32_t f38;
    uint32_t f3c;
    uint32_t f40;
    uint32_t f44;
    uint32_t f48;
    uint8_t  f4c;
};

void FUN_142301600(void* dst, void* src)
{
    CopiedFields* d = (CopiedFields*)((char*)dst + 0x130);
    CopiedFields* s = (CopiedFields*)((char*)src + 0x10);
    d->f10 = s->f10;
    d->f14 = s->f14;
    d->f18 = s->f18;
    d->f1c = s->f1c;
    d->f20 = s->f20;
    d->f24 = s->f24;
    d->f28 = s->f28;
    uint32_t v2c = s->f2c;
    __m128 v30 = _mm_load_ss(&s->f30);
    d->f2c = v2c;
    _mm_store_ss(&d->f30, v30);
    d->f34 = s->f34;
    d->f38 = s->f38;
    d->f3c = s->f3c;
    d->f40 = s->f40;
    d->f44 = s->f44;
    d->f48 = s->f48;
    d->f4c = s->f4c;
    FUN_142300b50(dst, src);
}
}   // namespace f4m_142301600

// @f4 0x1423016a0
namespace f4m_1423016a0 {
// FUN_1423016a0: sets a byte flag at offset 0x30.
// src: reasoned name from the single immediate store (bool field write).
struct Unk1423016a0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    bool  f30;
};

void FUN_1423016a0(Unk1423016a0* self) {
    self->f30 = true;
}
}   // namespace f4m_1423016a0

// @f4 0x142301c10
namespace f4m_142301c10 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
};

void FUN_142423140(Object*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

Object* FUN_142301c10(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_142423140(apThis, auiArg1, auiArg2, auiArg3, &apThis->k40, 0x1000);
	return apThis;
}
}   // namespace f4m_142301c10

// @f4 0x142301c40
namespace f4m_142301c40 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
};

void FUN_142423140(Object*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

Object* FUN_142301c40(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_142423140(apThis, auiArg1, auiArg2, auiArg3, &apThis->k40, 0x300);
	return apThis;
}
}   // namespace f4m_142301c40

// @f4 0x142301c70
namespace f4m_142301c70 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
};

void FUN_142423140(Object*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

Object* FUN_142301c70(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_142423140(apThis, auiArg1, auiArg2, auiArg3, &apThis->k40, 0x400);
	return apThis;
}
}   // namespace f4m_142301c70

// @f4 0x142301ca0
namespace f4m_142301ca0 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
};

void FUN_142423140(Object*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

Object* FUN_142301ca0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_142423140(apThis, auiArg1, auiArg2, auiArg3, &apThis->k40, 0x800);
	return apThis;
}
}   // namespace f4m_142301ca0

// @f4 0x142301cd0
namespace f4m_142301cd0 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_142301cd0(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_14210ebf0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_142301cd0

// @f4 0x142301d10
namespace f4m_142301d10 {
struct ImageDecoder;
struct ImageUpdateSync;
struct ImageFile;
struct ImageHeap;

struct ImageSize
{
    uint32_t width;
    uint32_t height;
};

struct FileImageSource
{
    const void* vtable;
    uint32_t refCount;
    void* texture;
    ImageUpdateSync* updateSync;
    ImageHeap* heap;
    uint32_t format;
    ImageSize dimensions;
    uint32_t useFlags;
    void* fileData;
    size_t fileDataSize;
    size_t fileDataCapacity;
    const char* filePath;
};

struct EncodedImageSource : FileImageSource
{
    ImageDecoder* decoder;
    uint16_t encoding;
    uint32_t decodeFlags;
};

extern const void* DAT_142ee9870[];

FileImageSource* FUN_142423230(FileImageSource* image, uint32_t format,
    const ImageSize& dimensions, uint32_t useFlags, ImageUpdateSync* updateSync,
    ImageFile* file, size_t offset, size_t length);
void FUN_14210ebf0(ImageDecoder* decoder);

EncodedImageSource* FUN_142301d10(EncodedImageSource* image, ImageDecoder* decoder,
    uint32_t format, const ImageSize& dimensions, uint32_t decodeFlags,
    uint16_t encoding, uint32_t useFlags, ImageUpdateSync* updateSync,
    ImageFile* file, size_t offset, size_t length)
{
    FUN_142423230(image, format, dimensions, useFlags, updateSync, file, offset, length);
    image->vtable = DAT_142ee9870;
    if (decoder)
    {
        FUN_14210ebf0(decoder);
    }
    image->decoder = decoder;
    image->encoding = encoding;
    image->decodeFlags = decodeFlags;
    return image;
}
}   // namespace f4m_142301d10

// @f4 0x142301db0
namespace f4m_142301db0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7ff];
    unsigned char m840; // +0x840
    uint8_t pad841[0x43f];
    unsigned char mc80; // +0xc80
    uint8_t padc81[0xf];
    void* mc90; // +0xc90
    uint8_t padc98[0x8];
    void* mca0; // +0xca0
    uint8_t padca8[0x818];
    unsigned char m14c0; // +0x14c0
    uint8_t pad14c1[0x83f];
    unsigned char m1d00; // +0x1d00
    uint8_t pad1d01[0x83f];
    void* m2540; // +0x2540
    void* m2548; // +0x2548
    void* m2550; // +0x2550
    unsigned char m2558; // +0x2558
    uint8_t pad2559[0x103f];
    void* m3598; // +0x3598
    void* m35a0; // +0x35a0
    int m35a8; // +0x35a8
    unsigned char m35ac; // +0x35ac
};

struct Object2
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object4
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object6
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_142423140(void*, int, int, int, void*, __int64);
void FUN_142936d38(void*, int, void*);

Object* FUN_142301db0(Object* apArg1, void* apArg2, int apArg3, int apArg4)
{
    FUN_142423140(apArg1, 3, apArg3, 3, &apArg1->m40, 0x800);
    Object2* sub = (Object2*)&apArg1->m840;
    FUN_142423140(sub, 9, apArg3, 9, &sub->m40, 0x400);
    Object3* sub2 = (Object3*)&apArg1->mc80;
    FUN_142423140(sub2, 1, apArg3 + 2, 1, &sub2->m40, 0x800);
    Object4* sub3 = (Object4*)&apArg1->m14c0;
    FUN_142423140(sub3, 1, apArg3 + 2, 1, &sub3->m40, 0x800);
    Object5* sub4 = (Object5*)&apArg1->m1d00;
    FUN_142423140(sub4, 1, apArg3 + 2, 1, &sub4->m40, 0x800);
    Object6* sub5 = (Object6*)&apArg1->m2558;
    FUN_142423140(sub5, 1, apArg3, apArg4, &sub5->m40, 0x1000);
    apArg1->m3598 = 0;
    apArg1->m35a0 = apArg2;
    apArg1->m35a8 = apArg3;
    apArg1->m35ac = 1;
    apArg1->m2540 = sub2;
    apArg1->m2548 = sub3;
    (&apArg1->m2550)[0] = sub4;
    FUN_142936d38(apArg1->mc90, 0, apArg1->mca0);
    return apArg1;
}
}   // namespace f4m_142301db0

// @f4 0x142301f60
namespace f4m_142301f60 {
struct Object;
struct Arg3;

struct Object
{
	char* p0;
	char pad08[0xc];
	unsigned int u14;
	unsigned int u18;
	char pad1c[0x1c];
	unsigned __int64 u38;
	unsigned short u40;
	char pad42[0x2];
	unsigned int u44;
};

struct Arg3
{
	unsigned int u0;
	unsigned int u4;
};

extern char DAT_142ee9800[];
void FUN_1424230c0(Object*, unsigned __int64, unsigned int, unsigned __int64);
void FUN_14210ebf0(unsigned __int64);

Object* FUN_142301f60(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, Arg3* apArg3, unsigned int auiArg4, unsigned int auiArg5, unsigned short auiArg6, unsigned __int64 auiArg7)
{
	FUN_1424230c0(apThis, auiArg2, (unsigned int)auiArg5, auiArg7);
	apThis->p0 = DAT_142ee9800;
	if (auiArg1)
	{
	FUN_14210ebf0(auiArg1);
	}
	apThis->u38 = auiArg1;
	apThis->u40 = (unsigned short)((unsigned short)auiArg6);
	apThis->u44 = (unsigned int)auiArg4;
	unsigned int v0 = apArg3->u4;
	apThis->u14 = apArg3->u0;
	apThis->u18 = v0;
	return apThis;
}
}   // namespace f4m_142301f60
