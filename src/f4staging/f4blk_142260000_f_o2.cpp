// src/f4staging/f4blk_142260000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14226f100
namespace f4m_14226f100 {
// src: PC_PDB_2019 0x14226f100 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layout, enum types)
namespace Scaleform
{
    // src: PDB 1.10.155 (SDBM_Hash)
    template <class T>
    class FixedSizeHash
    {
    public:
        static unsigned __int64 SDBM_Hash(const void* data, unsigned __int64 size, unsigned __int64 seed = 5381)
        {
            const unsigned char* bytes = static_cast<const unsigned char*>(data);
            unsigned __int64 hash = seed;
            while (size > 0)
            {
                --size;
                hash = hash * 65599 + bytes[size];
            }
            return hash;
        }
    };

    namespace Render
    {
        namespace Text
        {
            class Allocator;

            // src: PDB 1.10.155 (members, AlignType and DisplayType values, presence tests and getters, HashFunctor)
            // The presence bits are literals: the PDB names no constants for them.
            class ParagraphFormat
            {
            public:
                enum AlignType
                {
                    Align_Left = 0,
                    Align_Right = 1,
                    Align_Justify = 2,
                    Align_Center = 3
                };

                enum DisplayType
                {
                    Display_Inline = 0,
                    Display_Block = 1,
                    Display_None = 2
                };

                struct HashFunctor
                {
                    static unsigned __int64 CalcHash(const ParagraphFormat& data);
                };

                AlignType GetAlignment() const { return AlignType((PresentMask & 0x600) >> 9); }
                bool IsBulletSet() const { return (PresentMask & 0x80) != 0; }
                bool IsBullet() const { return IsBulletSet() && (PresentMask & 0x8000) != 0; }
                unsigned int GetBlockIndent() const { return BlockIndent; }
                bool IsBlockIndentSet() const { return (PresentMask & 0x2) != 0; }
                int GetIndent() const { return Indent; }
                bool IsIndentSet() const { return (PresentMask & 0x4) != 0; }
                int GetLeading() const { return Leading; }
                bool IsLeadingSet() const { return (PresentMask & 0x8) != 0; }
                unsigned int GetLeftMargin() const { return LeftMargin; }
                bool IsLeftMarginSet() const { return (PresentMask & 0x10) != 0; }
                unsigned int GetRightMargin() const { return RightMargin; }
                bool IsRightMarginSet() const { return (PresentMask & 0x20) != 0; }
                bool IsTabStopsSet() const { return (PresentMask & 0x40) != 0; }
                DisplayType GetDisplay() const { return DisplayType((PresentMask & 0x1800) >> 11); }

                Allocator* pAllocator;
                unsigned int RefCount;
                unsigned int* pTabStops;
                unsigned short BlockIndent;
                short Indent;
                short Leading;
                unsigned short LeftMargin;
                unsigned short RightMargin;
                unsigned short PresentMask;
            };

            unsigned __int64 ParagraphFormat::HashFunctor::CalcHash(const ParagraphFormat& data)
            {
                unsigned __int64 hash = 0;
                if (data.IsTabStopsSet() && data.pTabStops)
                {
                    hash ^= FixedSizeHash<unsigned int>::SDBM_Hash(data.pTabStops,
                                                                   (data.pTabStops[0] + 1) * sizeof(unsigned int));
                }
                if (data.IsBlockIndentSet())
                {
                    hash ^= data.GetBlockIndent();
                }
                if (data.IsIndentSet())
                {
                    hash ^= static_cast<unsigned __int64>(data.GetIndent()) << 8;
                }
                if (data.IsLeadingSet())
                {
                    hash ^= static_cast<unsigned __int64>(data.GetLeading()) << 12;
                }
                if (data.IsLeftMarginSet())
                {
                    hash ^= static_cast<unsigned __int64>(data.GetLeftMargin()) << 16;
                }
                if (data.IsRightMarginSet())
                {
                    hash ^= static_cast<unsigned __int64>(data.GetRightMargin()) << 18;
                }
                hash ^= (static_cast<unsigned __int64>(data.PresentMask) << 9) |
                        (static_cast<unsigned __int64>(data.GetAlignment()) << 1) |
                        static_cast<unsigned __int64>(data.IsBullet());
                hash ^= static_cast<unsigned __int64>(data.GetDisplay()) << 10;
                return hash;
            }
        }
    }
}
}   // namespace f4m_14226f100

// @f4 0x14226f440
namespace f4m_14226f440 {
// src: PC_PDB_2019 0x14226f440
// Scaleform HashSetBase<Render::Text::ParagraphFormat*>::Clear: marks every used entry empty, frees the table through the global
// heap and leaves the set without a table.

namespace Scaleform
{
namespace Render
{
namespace Text
{
class ParagraphFormat
{
public:
    struct HashFunctor
    {
    };
};
}
}

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorLH
{
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    void Clear();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef Render::Text::ParagraphFormat* FormatPtr;
typedef Render::Text::ParagraphFormat::HashFunctor FormatHash;

template <>
void HashSetBase<FormatPtr, FormatHash, FormatHash, AllocatorLH<FormatPtr, 74>, HashsetCachedEntry<FormatPtr, FormatHash> >::Clear()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            HashsetCachedEntry<FormatPtr, FormatHash>* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        AllocatorLH<FormatPtr, 74>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_14226f440

// @f4 0x14226f4a0
namespace f4m_14226f4a0 {
// src: PC_PDB_2019 0x14226f4a0
// Scaleform HashSetBase<Render::Text::TextFormat*>::Clear: marks every used entry empty, frees the table through the global
// heap and leaves the set without a table.

namespace Scaleform
{
namespace Render
{
namespace Text
{
class TextFormat
{
public:
    struct HashFunctor
    {
    };
};
}
}

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorLH
{
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    void Clear();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef Render::Text::TextFormat* FormatPtr;
typedef Render::Text::TextFormat::HashFunctor FormatHash;

template <>
void HashSetBase<FormatPtr, FormatHash, FormatHash, AllocatorLH<FormatPtr, 74>, HashsetCachedEntry<FormatPtr, FormatHash> >::Clear()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            HashsetCachedEntry<FormatPtr, FormatHash>* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        AllocatorLH<FormatPtr, 74>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_14226f4a0

// @f4 0x14226f540
namespace f4m_14226f540 {
struct Object_14226f540
{
    char unk00[0x38];
    void* unk38;                 
    char unk40[0x0a];
    uint16_t flags;              
};

void FUN_14210ec90(void* ptr);

void FUN_14226f540(Object_14226f540* object)
{
    if (object->unk38 != 0)
        FUN_14210ec90(object->unk38);
    object->unk38 = 0;
    object->flags &= 0xf7ff;
}
}   // namespace f4m_14226f540

// @f4 0x14226f5c0
namespace f4m_14226f5c0 {
extern void* DAT_146577eb0;

struct Manager_14226f5c0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* ptr);
};

struct Target_14226f5c0 {
    uint64_t unk00;
    uint64_t unk08;
    void* pointer;              
    uint16_t unk18;
    uint16_t unk1a;
    uint16_t unk1c;
    uint16_t unk1e;
    uint16_t unk20;
    uint16_t flags;             
};

void FUN_14226f5c0(Target_14226f5c0* target)
{
    Manager_14226f5c0* manager = (Manager_14226f5c0*)DAT_146577eb0;
    manager->unk60(target->pointer);
    target->pointer = 0;
    target->flags &= 0xffbf;
}
}   // namespace f4m_14226f5c0

// @f4 0x14226f600
namespace f4m_14226f600 {
extern void FUN_142124670(uint64_t);

void FUN_14226f600(int64_t argument1)
{
  FUN_142124670((uint64_t)(argument1 + 0x20));
  *(uint16_t *)(argument1 + 0x4a) = *(uint16_t *)(argument1 + 0x4a) & 0xfeff;
  return;
}
}   // namespace f4m_14226f600

// @f4 0x14226f650
namespace f4m_14226f650 {
namespace Scaleform {
struct AllocInfo;
class MemoryHeap { public: virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void* Alloc(size_t size, const AllocInfo* info = 0); virtual void v58(); virtual void Free(void* p); };
}
extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap
namespace Scaleform { namespace Render { namespace Text {
class ParagraphFormat {
protected:
    void CopyTabStops(const unsigned* psrcTabStops);
    void FreeTabStops() {
        DAT_146577eb0->Free(pTabStops);
        pTabStops = 0;
    }
public:
    uint64_t unk00, unk08;
    unsigned* pTabStops;   // 10
};
}}}

using namespace Scaleform::Render::Text;

// src: PC_PDB_2019 0x14226f650
void ParagraphFormat::CopyTabStops(const unsigned* psrcTabStops) {
    if (psrcTabStops) {
        unsigned n = psrcTabStops[0];
        if (!pTabStops || pTabStops[0] != n) {
            FreeTabStops();
            pTabStops = static_cast<unsigned*>(DAT_146577eb0->Alloc((n + 1) * sizeof(unsigned)));
            pTabStops[0] = n;
        }
        memcpy(pTabStops + 1, psrcTabStops + 1, n * sizeof(unsigned));
    } else
        FreeTabStops();
}
}   // namespace f4m_14226f650

// @f4 0x14226f730
namespace f4m_14226f730 {
struct ParagraphStorage_14226f730
{
    uint64_t count;              
    uint64_t unk08;              
    uint64_t unk10;              
};

struct StorageView_14226f730
{
    uint64_t count;              
};

struct AllocatorView_14226f730
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    StorageView_14226f730* paragraphStorage; 
};

struct Allocator_14226f730
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    ParagraphStorage_14226f730* paragraphStorage; 
    uint32_t unk20;              
    uint32_t paragraphStorageCap; 
    uint64_t unk28;              
    uint64_t unk30;              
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
    uint64_t unk88;              
};

void FUN_142271e80(ParagraphStorage_14226f730** storage, ParagraphStorage_14226f730** other, uint64_t hint);

// src: PC_PDB_2019 0x14226f730
bool FUN_14226f730(Allocator_14226f730* allocator, bool noAllocationsAllowed)
{
    ParagraphStorage_14226f730* storage = allocator->paragraphStorage;
    uint64_t oldCount = 0;
    if (storage)
        oldCount = storage->count;

    if (!noAllocationsAllowed)
    {
        uint64_t n = 0;
        if (storage)
            n = storage->count;
        uint64_t threshold = n * 5 / 4;
        StorageView_14226f730* secondPtr = (StorageView_14226f730*)storage;
        uint64_t second = !secondPtr ? 0 : secondPtr->count;
        if (threshold > second)
            FUN_142271e80(&allocator->paragraphStorage, &allocator->paragraphStorage, threshold);
    }

    ParagraphStorage_14226f730* currentStorage = (&allocator->paragraphStorage)[0];
    uint64_t current = 0;
    if (currentStorage)
        current = currentStorage->count;
    if (current >= allocator->paragraphStorageCap)
    {
        uint64_t adjusted = 0;
        if (currentStorage)
            adjusted = currentStorage->count;
        (&allocator->paragraphStorageCap)[0] = (uint32_t)adjusted + 10;
    }
    else if ((currentStorage ? currentStorage->count : 0) <= 100)
    {
        (&allocator->paragraphStorageCap)[0] = 100;
    }

    StorageView_14226f730* finalStorage = ((AllocatorView_14226f730*)allocator)->paragraphStorage;
    uint64_t newCount = !finalStorage ? 0 : finalStorage->count;
    return oldCount != newCount;
}
}   // namespace f4m_14226f730

// @f4 0x14226f800
namespace f4m_14226f800 {
// src: PC_PDB_2019 0x14226f800
namespace Scaleform { namespace Render { namespace Text {

class TextFormat;

struct HashTable_14226f800
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
};

class TextFormatSet_14226f800
{
public:
    unsigned __int64 GetSize() const { return pTable == 0 ? 0 : pTable->EntryCount; }
    void FUN_142271fc0(void* pheapAddr, unsigned __int64 newSize); // HashSetBase<TextFormat*,...>::setRawCapacity
    void SetCapacity(void* pheapAddr, unsigned __int64 newSize)
    {
        unsigned __int64 newRawSize = (newSize * 5) / 4;
        if (newRawSize <= GetSize())
            return;
        FUN_142271fc0(pheapAddr, newRawSize);
    }
    HashTable_14226f800* pTable;
};

// Scaleform::Render::Text::Allocator (bound by address: the class name collides with a shared type under Q5)
struct TextAllocator_14226f800
{
    char pad00[0x10];
    TextFormatSet_14226f800 TextFormatStorage;   // +0x10
    char pad18[8];
    unsigned int MaxNumTextFormats;              // +0x20
};

bool FUN_14226f800(TextAllocator_14226f800* pThis, bool noAllocationsAllowed) // Allocator::FlushTextFormatCache
{
    TextFormatSet_14226f800& TextFormatStorage = pThis->TextFormatStorage;
    unsigned int& MaxNumTextFormats = pThis->MaxNumTextFormats;
    unsigned __int64 oldSize = TextFormatStorage.GetSize();
    if (!noAllocationsAllowed)
        TextFormatStorage.SetCapacity(&TextFormatStorage, TextFormatStorage.GetSize());
    if (TextFormatStorage.GetSize() >= MaxNumTextFormats)
        MaxNumTextFormats = (unsigned int)TextFormatStorage.GetSize() + 10;
    else if (TextFormatStorage.GetSize() <= 100)
        MaxNumTextFormats = 100;
    return oldSize != TextFormatStorage.GetSize();
}

} } }
}   // namespace f4m_14226f800

// @f4 0x14226f8d0
namespace f4m_14226f8d0 {
struct Object;
struct Object2;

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

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

extern Object* DAT_146577eb0;

void FUN_14226f8d0(Object2* apArg1)
{
    DAT_146577eb0->vf12(apArg1->m10);
    apArg1->m10 = 0;
}
}   // namespace f4m_14226f8d0

// @f4 0x14226f980
namespace f4m_14226f980 {
// Stand-in for the one-pointer Scaleform string used by the shared empty-string global.
struct FontListString
{
	void* pData;
};

// Scaleform::StringDH holds two pointers; the format has a font list and a URL of that type.
struct FontListStringDH
{
	void* pData;
	void* m_heap;
};

// The real layout of TextFormat: the presentation mask at 0x4a selects the font list at 0x10.
struct FontListFormat
{
	void* pAllocator;                                   // 00
	unsigned int RefCount;                              // 08
	FontListStringDH FontList;                          // 10
	FontListStringDH Url;                               // 20
	void* pImageDesc;                                   // 30
	void* pFontHandle;                                  // 38
	unsigned long ColorV;                               // 40
	short LetterSpacing;                                // 44
	unsigned short FontSize;                            // 46
	unsigned char FormatFlags;                          // 48
	unsigned short PresentMask;                         // 4a

	bool IsFontListSet() const { return (PresentMask & 4) != 0; }
	FontListString const& FUN_14226f980() const;
};

extern FontListString DAT_146580ba0;
extern unsigned int DAT_146580ba8;

void FUN_142122ec0(FontListString* a_string);
void FUN_142c01760();
int FUN_142936bcc(void (*a_function)());

// src: PC_PDB_2019 0x14226f980
FontListString const& FontListFormat::FUN_14226f980() const
{
	unsigned int state = DAT_146580ba8;
	if (!(state & 1)) {
		DAT_146580ba8 = state | 1;
		FUN_142122ec0(&DAT_146580ba0);
		FUN_142936bcc(FUN_142c01760);
	}
	// The mask bit selects the format's own font list over the shared empty string.
	if (IsFontListSet()) {
		return *(FontListString const*)&FontList;
	}
	return DAT_146580ba0;
}
}   // namespace f4m_14226f980

// @f4 0x14226fc40
namespace f4m_14226fc40 {
// src: PC_PDB_2019 0x14226fc40
// Scaleform::Render::Text::ParagraphFormat::GetTabStops

namespace Scaleform { namespace Render { namespace Text {

class ParagraphFormat
{
public:
    const unsigned int* GetTabStops(unsigned int* pnum) const;

private:
    void* pAllocator;           // 0x00
    unsigned int RefCount;      // 0x08
    unsigned int* pTabStops;    // 0x10
};

const unsigned int* ParagraphFormat::GetTabStops(unsigned int* pnum) const
{
    if (pTabStops)
    {
        if (pnum)
            *pnum = *pTabStops;
        return pTabStops + 1;
    }
    return 0;
}

} } } // namespace Scaleform::Render::Text
}   // namespace f4m_14226fc40

// @f4 0x14226fc60
namespace f4m_14226fc60 {
// FUN_14226fc60: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_14226fc60(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_14226fc60

// @f4 0x14226fc70
namespace f4m_14226fc70 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void Free(void* ptr);
};

}  // namespace Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace Render {
namespace Text {

class Allocator;

class ParagraphFormat {
public:
    Allocator* pAllocator;
    unsigned int RefCount;
    unsigned int* pTabStops;
    unsigned short BlockIndent;
    short Indent;
    short Leading;
    unsigned short LeftMargin;
    unsigned short RightMargin;
    unsigned short PresentMask;

    void InitByDefaultValues();
};

// src: PC_PDB_2019 0x14226fc70
void ParagraphFormat::InitByDefaultValues() {
    PresentMask &= ~0x0600;
    PresentMask |= 0x0001;
    BlockIndent = 0;
    PresentMask &= ~0x0002;
    Indent = 0;
    PresentMask &= ~0x0004;
    Leading = 0;
    PresentMask &= ~0x0008;
    LeftMargin = 0;
    PresentMask &= ~0x0010;
    RightMargin = 0;
    PresentMask &= ~0x0020;
    PresentMask &= ~0x8080;
    DAT_146577eb0->Free(pTabStops);
    pTabStops = nullptr;
    PresentMask &= 0xFFBF;
}

}  // namespace Text
}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_14226fc70

// @f4 0x14226fcd0
namespace f4m_14226fcd0 {
namespace Scaleform
{
    // src: PC_PDB_2019 (Scaleform::String, reduced)
    class String
    {
    public:
        void Clear();

        void* pData;
    };

    // src: PC_PDB_2019 (Scaleform::StringDH)
    class StringDH : public String
    {
    public:
        void* pHeap;
    };

    class RefCountImpl;
}

// Scaleform::RefCountImpl::Release (not bound yet)
void FUN_14210ec90(Scaleform::RefCountImpl* pObject);

namespace Scaleform
{
    // src: PC_PDB_2019 (Scaleform::RefCountImpl, reduced)
    class RefCountImpl
    {
    public:
        void Release() { FUN_14210ec90(this); }
    };

    // src: PC_PDB_2019 (Scaleform::Ptr<C>, reduced)
    template <class C>
    class Ptr
    {
    public:
        Ptr& operator=(C* p)
        {
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            class Allocator;
            class HTMLImageTagDesc;

            // src: PC_PDB_2019 (Scaleform::Render::Text::FontHandle)
            class FontHandle : public RefCountImpl
            {
            };

            // src: PC_PDB_2019 (Scaleform::Render::Text::TextFormat)
            class TextFormat
            {
            public:
                enum
                {
                    Format_Bold = 0x1,
                    Format_Italic = 0x2,
                    Format_Underline = 0x4,
                    Format_Kerning = 0x8
                };

                enum
                {
                    PresentMask_Color = 0x1,
                    PresentMask_LetterSpacing = 0x2,
                    PresentMask_FontList = 0x4,
                    PresentMask_FontSize = 0x8,
                    PresentMask_Bold = 0x10,
                    PresentMask_Italic = 0x20,
                    PresentMask_Underline = 0x40,
                    PresentMask_Kerning = 0x80,
                    PresentMask_Url = 0x100,
                    PresentMask_ImageDesc = 0x200,
                    PresentMask_Alignment = 0x400,
                    PresentMask_FontHandle = 0x800
                };

                void InitByDefaultValues();
                void SetFontList(const char* pfontList, unsigned __int64 fontListSz = ~(unsigned __int64)0);

                void SetColor32(unsigned int color)
                {
                    ColorV = (ColorV & 0xFF000000u) | (color & 0xFFFFFFu);
                    PresentMask |= PresentMask_Color;
                }
                void SetAlpha(unsigned char alpha)
                {
                    ColorV = (ColorV & 0xFFFFFFu) | ((unsigned long)alpha << 24);
                }
                void SetFontSizeInTwips(unsigned int twips)
                {
                    FontSize = (unsigned short)twips;
                    PresentMask |= PresentMask_FontSize;
                }
                bool IsBold() const { return (FormatFlags & Format_Bold) != 0; }
                bool IsItalic() const { return (FormatFlags & Format_Italic) != 0; }
                bool IsFontHandleSet() const { return (PresentMask & PresentMask_FontHandle) != 0; }
                void ClearFontHandle()
                {
                    pFontHandle = 0;
                    PresentMask &= ~PresentMask_FontHandle;
                }
                void SetBold(bool bold = true)
                {
                    if (IsFontHandleSet() && IsBold() != bold)
                        ClearFontHandle();
                    if (bold)
                        FormatFlags |= Format_Bold;
                    else
                        FormatFlags &= ~Format_Bold;
                    PresentMask |= PresentMask_Bold;
                }
                void SetItalic(bool italic = true)
                {
                    if (IsFontHandleSet() && IsItalic() != italic)
                        ClearFontHandle();
                    if (italic)
                        FormatFlags |= Format_Italic;
                    else
                        FormatFlags &= ~Format_Italic;
                    PresentMask |= PresentMask_Italic;
                }
                void SetUnderline(bool underline = true)
                {
                    if (underline)
                        FormatFlags |= Format_Underline;
                    else
                        FormatFlags &= ~Format_Underline;
                    PresentMask |= PresentMask_Underline;
                }
                void SetKerning(bool kerning = true)
                {
                    if (kerning)
                        FormatFlags |= Format_Kerning;
                    else
                        FormatFlags &= ~Format_Kerning;
                    PresentMask |= PresentMask_Kerning;
                }
                void ClearLetterSpacing()
                {
                    LetterSpacing = 0;
                    PresentMask &= ~PresentMask_LetterSpacing;
                }
                void ClearAlignment() { PresentMask &= ~PresentMask_Alignment; }
                void ClearUrl()
                {
                    Url.Clear();
                    PresentMask &= ~PresentMask_Url;
                }

                Allocator* pAllocator;              // 00
                unsigned int RefCount;              // 08
                StringDH FontList;                  // 10
                StringDH Url;                       // 20
                Ptr<HTMLImageTagDesc> pImageDesc;   // 30
                Ptr<FontHandle> pFontHandle;        // 38
                unsigned long ColorV;               // 40
                short LetterSpacing;                // 44
                unsigned short FontSize;            // 46
                unsigned char FormatFlags;          // 48
                unsigned short PresentMask;         // 4a
            };

            // src: PC_PDB_2019 0x14226fcd0
            // Black 12 pt Times New Roman, no styles, no letter spacing, alignment or URL.
            void TextFormat::InitByDefaultValues()
            {
                SetColor32(0);
                SetFontList("Times New Roman");
                SetFontSizeInTwips(240);
                SetBold(false);
                SetItalic(false);
                SetUnderline(false);
                SetKerning(false);
                SetAlpha(255);
                ClearLetterSpacing();
                ClearAlignment();
                ClearUrl();
            }
        }
    }
}
}   // namespace f4m_14226fcd0
