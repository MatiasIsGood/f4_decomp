// src/f4staging/f4blk_1422f0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422f9a30
namespace f4m_1422f9a30 {
namespace Scaleform {
class MemoryHeap;
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

// The vtable of Scaleform::Render::Text::Allocator (not in the symbol map).
extern const void* const DAT_142eb0d80[];

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo;

class MemoryHeap
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
};

// The vtable pointer is modelled as a field: the final vtable of the derived class is only known by address.
class RefCountNTSImpl
{
public:
    RefCountNTSImpl() : RefCount(1) {}

    const void* const* vtable;

    void AddRef() const { ++RefCount; }
    void Release() const;

    mutable int RefCount;
};

template <class C, int Stat>
class RefCountBaseNTS : public RefCountNTSImpl
{
public:
    RefCountBaseNTS(const void* const* pvtable) { vtable = pvtable; }

    void* operator new(UPInt size, MemoryHeap* pheap) { return pheap->Alloc(size); }
    void operator delete(void*, MemoryHeap*) {}
    void operator delete(void*) {}
};

template <class C>
class Ptr
{
public:
    // Takes over the reference of a new object (*new T).
    Ptr(C& robj) : pObject(&robj) {}
    ~Ptr()
    {
        if (pObject)
        {
            pObject->Release();
        }
    }

    operator C*() const { return pObject; }

    C* pObject;
};

namespace Render { namespace Text {

// Scaleform::HashSetLH storage: a single table pointer.
struct FormatStorage
{
    FormatStorage() : pTable(0) {}

    void* pTable;
};

class TextFormat
{
public:
    TextFormat(MemoryHeap* pheap);

    char m_data[0x50];
};

class Allocator : public RefCountBaseNTS<Allocator, 74>
{
public:
    Allocator(MemoryHeap* pheap)
        : RefCountBaseNTS<Allocator, 74>(DAT_142eb0d80), TextFormatStorageCap(100), ParagraphFormatStorageCap(100),
          NewParagraphId(1), pHeap(pheap), DefaultTextFormat(pheap), EasyMode(true)
    {
    }

    FormatStorage TextFormatStorage;       // +0x10
    FormatStorage ParagraphFormatStorage;  // +0x18
    unsigned TextFormatStorageCap;  // +0x20
    unsigned ParagraphFormatStorageCap;  // +0x24
    unsigned NewParagraphId;        // +0x28
    MemoryHeap* pHeap;              // +0x30
    TextFormat DefaultTextFormat;   // +0x38
    bool EasyMode;                  // +0x88
};

class StyledText : public RefCountBaseNTS<StyledText, 74>
{
public:
    StyledText(Allocator* pallocator);

    void CopyStyledText(StyledText* pdest, UPInt startPos, UPInt endPos) const;

    Ptr<Allocator> pTextAllocator;  // +0x10
    void* pParagraphsData;          // +0x18 ArrayLH<ParagraphPtrWrapper>
    UPInt ParagraphsSize;           // +0x20
    UPInt ParagraphsPolicy;         // +0x28
    void* pDefaultParagraphFormat;  // +0x30
    void* pDefaultTextFormat;       // +0x38
    unsigned char RTFlags;          // +0x40
};

} }  // namespace Render::Text

namespace GFx {

class Clipboard
{
public:
    void SetStyledText(Render::Text::StyledText* pstyledText);

    char m_pad00[0x38];
    Render::Text::StyledText* pStyledText;  // +0x38
};

// src: PC_PDB_2019 0x1422f9a30
void Clipboard::SetStyledText(Render::Text::StyledText* pstyledText)
{
    if (pStyledText)
    {
        pStyledText->Release();
    }
    MemoryHeap* pheap = DAT_146577eb0;
    Ptr<Render::Text::Allocator> pallocator = *new (pheap) Render::Text::Allocator(pheap);
    pStyledText = new (pheap) Render::Text::StyledText(pallocator);
    pstyledText->CopyStyledText(pStyledText, 0, (UPInt)-1);
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422f9a30
