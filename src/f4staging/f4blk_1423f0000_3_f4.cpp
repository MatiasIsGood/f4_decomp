// src/f4staging/f4blk_1423f0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x1423f3130
namespace f4m_1423f3130 {
namespace Scaleform {
class SysAllocPaged;

class MemoryHeap {
public:
    struct HeapDesc;
    struct AllocInfo;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, SysAllocPaged* allocator);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* Realloc(void* allocation, size_t size);
    virtual void Free(void* allocation);
    virtual void* AllocAutoHeap(const void* address, size_t size, const AllocInfo* info);
    virtual void* AllocAutoHeap(const void* address, size_t size, size_t alignment, const AllocInfo* info);
    virtual MemoryHeap* GetAllocHeap(const void* address);
};

extern "C" MemoryHeap* DAT_146577eb0;

namespace Render {
class Color {
public:
    Color(const Color& color) : Raw(color.Raw) {}
    unsigned Raw;
};

namespace Text {
class TextAllocator {
    char AllocatorState[0x30];

public:
    MemoryHeap* pHeap;
};

class TextFormat {
    char FormatState[0x40];
    unsigned ColorValue;
    char TextFormatState[6];
    unsigned short PresentMask;

public:
    explicit TextFormat(MemoryHeap* heap);
    ~TextFormat();
    TextFormat Merge(const TextFormat& format) const;
    void SetColor(const Color& color)
    {
        ColorValue = color.Raw;
        PresentMask |= 1;
    }
};

class StyledText {
    char TextState[0x10];
    TextAllocator* pAllocator;
    char ParagraphState[0x20];
    const TextFormat* pDefaultTextFormat;

public:
    MemoryHeap* GetHeap() const
    {
        return !pAllocator ? DAT_146577eb0->GetAllocHeap(this) : pAllocator->pHeap;
    }
    const TextFormat& GetDefaultTextFormat() const { return *pDefaultTextFormat; }
    void SetDefaultTextFormat(const TextFormat& format);
};

class DocView {
    char ViewState[0x10];
    StyledText* pDocument;

public:
    MemoryHeap* GetHeap() const { return pDocument->GetHeap(); }
    void SetTextFormat(const TextFormat& format, size_t start, size_t end);
    void SetDefaultTextFormat(const TextFormat& format)
    {
        pDocument->SetDefaultTextFormat(pDocument->GetDefaultTextFormat().Merge(format));
    }
};
} // namespace Text

namespace ContextImpl {
class EntryData {};
struct EntryPage;

class Entry {
    char EntryState[0x28];
    Entry* pNextPropagate;
    char EntryEnd[8];

protected:
    EntryData* getWritableData(unsigned changes);
    void addToPropagateImpl();
    void AddToPropagate()
    {
        if (!pNextPropagate)
            addToPropagateImpl();
    }
    EntryData* GetReadOnlyData() const;
};

struct EntryDataPage {
    char PageState[0x28];
    EntryData* Entries[1];
};

struct EntryPage {
    char PageState[0x20];
    EntryDataPage* pDataPage;
    char PageEnd[0x10];
    Entry Entries[1];
};

inline EntryData* Entry::GetReadOnlyData() const
{
    const EntryPage* page = reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
    const unsigned index = static_cast<unsigned>(
        (reinterpret_cast<const char*>(this) - reinterpret_cast<const char*>(page->Entries)) / ptrdiff_t(sizeof(Entry)));
    return page->pDataPage->Entries[index];
}
} // namespace ContextImpl

class TreeText : public ContextImpl::Entry {
    enum { Change_Text = 0x400, LayoutDirty = 1 };
    class NodeData : public ContextImpl::EntryData {
        char NodeState[0x90];

    public:
        Text::DocView* pDocView;
        char TextState[8];
        unsigned char Flags;
    };

public:
    void SetColor(Color color, size_t start, size_t end);
};

// src: PC_PDB_2019 0x1423f3130
void TreeText::SetColor(Color color, size_t start, size_t end)
{
    const NodeData* data = static_cast<const NodeData*>(GetReadOnlyData());
    if (data->pDocView) {
        Text::TextFormat format(data->pDocView->GetHeap());
        format.SetColor(color);
        data->pDocView->SetTextFormat(format, start, end);
        data->pDocView->SetDefaultTextFormat(format);
    }
    static_cast<NodeData*>(getWritableData(Change_Text))->Flags |= LayoutDirty;
    AddToPropagate();
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423f3130

// @f4 0x1423f3760
namespace f4m_1423f3760 {
namespace Scaleform {
class SysAllocPaged;

class MemoryHeap {
public:
    struct HeapDesc;
    struct AllocInfo;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, SysAllocPaged* allocator);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* Realloc(void* allocation, size_t size);
    virtual void Free(void* allocation);
    virtual void* AllocAutoHeap(const void* address, size_t size, const AllocInfo* info);
    virtual void* AllocAutoHeap(const void* address, size_t size, size_t alignment, const AllocInfo* info);
    virtual MemoryHeap* GetAllocHeap(const void* address);
};

extern "C" MemoryHeap* DAT_146577eb0;

namespace Render {
namespace Text {
class TextAllocator {
    char AllocatorState[0x30];

public:
    MemoryHeap* pHeap;
};

class TextFormat {
    char FormatState[0x40];
    unsigned ColorValue;
    char TextFormatState[6];
    unsigned short PresentMask;

public:
    explicit TextFormat(MemoryHeap* heap);
    ~TextFormat();
    TextFormat Merge(const TextFormat& format) const;
    void SetFontName(const char* name, size_t length);
};

class StyledText {
    char TextState[0x10];
    TextAllocator* pAllocator;
    char ParagraphState[0x20];
    const TextFormat* pDefaultTextFormat;

public:
    MemoryHeap* GetHeap() const
    {
        return !pAllocator ? DAT_146577eb0->GetAllocHeap(this) : pAllocator->pHeap;
    }
    const TextFormat& GetDefaultTextFormat() const { return *pDefaultTextFormat; }
    void SetDefaultTextFormat(const TextFormat& format);
};

class DocView {
    char ViewState[0x10];
    StyledText* pDocument;

public:
    MemoryHeap* GetHeap() const { return pDocument->GetHeap(); }
    void SetTextFormat(const TextFormat& format, size_t start, size_t end);
    void SetDefaultTextFormat(const TextFormat& format)
    {
        pDocument->SetDefaultTextFormat(pDocument->GetDefaultTextFormat().Merge(format));
    }
};
} // namespace Text

namespace ContextImpl {
class EntryData {};
struct EntryPage;

class Entry {
    char EntryState[0x28];
    Entry* pNextPropagate;
    char EntryEnd[8];

protected:
    EntryData* getWritableData(unsigned changes);
    void addToPropagateImpl();
    void AddToPropagate()
    {
        if (!pNextPropagate)
            addToPropagateImpl();
    }
    EntryData* GetReadOnlyData() const;
};

struct EntryDataPage {
    char PageState[0x28];
    EntryData* Entries[1];
};

struct EntryPage {
    char PageState[0x20];
    EntryDataPage* pDataPage;
    char PageEnd[0x10];
    Entry Entries[1];
};

inline EntryData* Entry::GetReadOnlyData() const
{
    const EntryPage* page = reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
    const unsigned index = static_cast<unsigned>(
        (reinterpret_cast<const char*>(this) - reinterpret_cast<const char*>(page->Entries)) / ptrdiff_t(sizeof(Entry)));
    return page->pDataPage->Entries[index];
}
} // namespace ContextImpl

class TreeText : public ContextImpl::Entry {
    enum { Change_Text = 0x400, LayoutDirty = 1 };
    class NodeData : public ContextImpl::EntryData {
        char NodeState[0x90];

    public:
        Text::DocView* pDocView;
        char TextState[8];
        unsigned char Flags;
    };

public:
    void SetFont(const char* fontName, size_t start, size_t end);
};

// src: PC_PDB_2019 0x1423f3760
void TreeText::SetFont(const char* fontName, size_t start, size_t end)
{
    const NodeData* data = static_cast<const NodeData*>(GetReadOnlyData());
    if (data->pDocView) {
        Text::TextFormat format(data->pDocView->GetHeap());
        format.SetFontName(fontName, size_t(-1));
        data->pDocView->SetTextFormat(format, start, end);
        data->pDocView->SetDefaultTextFormat(format);
    }
    static_cast<NodeData*>(getWritableData(Change_Text))->Flags |= LayoutDirty;
    AddToPropagate();
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423f3760

// @f4 0x1423f38b0
namespace f4m_1423f38b0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeText.cpp, TreeText::SetFontSize
// src: PC_PDB_2019 0x1423f38b0


namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned short UInt16;

class MemoryHeap
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual MemoryHeap* GetHeapByAddress(const void* p);
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace Render {

namespace ContextImpl {

class EntryData
{
public:
    unsigned char reserved[0xa0];
    unsigned char flags;
};

struct Entry
{
protected:
    EntryData* getWritableData(unsigned int mask);
    void addToPropagateImpl();
};

}

namespace Text {

class TextFormat
{
    void* pad0;
    unsigned char pad1[0x3c];
    short LetterSpacing;
    UInt16 FontSize;
    UInt16 pad48;
    UInt16 PresentMask;
    unsigned char pad4c[4];
public:
    enum { PresentMask_FontSize = 8 };
    TextFormat(MemoryHeap* pheap);
    ~TextFormat();
    TextFormat Merge(const TextFormat& fmt) const;
    void SetFontSize(float fontSize)
    {
        FontSize = (fontSize < 3276.8f) ? (UInt16)(fontSize * 20.0f) : (UInt16)65535u;
        PresentMask |= PresentMask_FontSize;
    }
};

class TextAllocator
{
    unsigned char pad[0x30];
    MemoryHeap* pHeap;
public:
    MemoryHeap* GetHeap() const { return pHeap; }
};

class StyledText
{
    unsigned char pad0[0x10];
    TextAllocator* pTextAllocator;
    unsigned char pad18[0x18];
    void* pDefaultParagraphFormat;
    TextFormat* pDefaultTextFormat;
public:
    MemoryHeap* GetHeap() const
    {
        if (!pTextAllocator)
            return DAT_146577eb0->GetHeapByAddress(this);
        return pTextAllocator->GetHeap();
    }
    const TextFormat* GetDefaultTextFormat() const { return pDefaultTextFormat; }
    void SetDefaultTextFormat(const TextFormat& fmt);
};

class DocView
{
    unsigned char pad[0x10];
public:
    StyledText* pDocument;
    MemoryHeap* GetHeap() const { return pDocument->GetHeap(); }
    const TextFormat* GetDefaultTextFormat() const { return pDocument->GetDefaultTextFormat(); }
    void SetDefaultTextFormat(const TextFormat& fmt) { pDocument->SetDefaultTextFormat(fmt); }
    void SetTextFormat(const TextFormat& fmt, UPInt startPos, UPInt endPos);
};

}

struct NodeRecord
{
    unsigned char reserved[0x90];
    Text::DocView* pDocView;
};

struct NodeTable
{
    unsigned char reserved[0x28];
    NodeRecord* records[1];
};

struct NodePage
{
    unsigned char reserved[0x20];
    NodeTable* table;
};

struct TreeText : ContextImpl::Entry
{
    unsigned char reserved[0x28];
    void* propagationLink;

public:
    void SetFontSize(float fontSize, UPInt startPos, UPInt endPos);
    static void UpdateDefaultTextFormat(Text::DocView* pdoc, const Text::TextFormat& fmt)
    {
        const Text::TextFormat* ptextFmt = pdoc->GetDefaultTextFormat();
        pdoc->SetDefaultTextFormat(ptextFmt->Merge(fmt));
    }
};

void TreeText::SetFontSize(float fontSize, UPInt startPos, UPInt endPos)
{
    NodePage* page = reinterpret_cast<NodePage*>(
        reinterpret_cast<uintptr_t>(this) & static_cast<uintptr_t>(0xfffffffffffff000ULL));
    intptr_t offset = reinterpret_cast<char*>(this) - reinterpret_cast<char*>(page) - 0x38;
    unsigned int index = static_cast<unsigned int>(offset / 0x38);
    NodeRecord* record = page->table->records[index];

    if (record->pDocView)
    {
        Text::TextFormat fmt(record->pDocView->GetHeap());
        fmt.SetFontSize(fontSize);
        record->pDocView->SetTextFormat(fmt, startPos, endPos);
        UpdateDefaultTextFormat(record->pDocView, fmt);
    }

    ContextImpl::EntryData* data = getWritableData(0x400);
    data->flags |= 1;
    if (!propagationLink)
        addToPropagateImpl();
}

}
}
}   // namespace f4m_1423f38b0

// @f4 0x1423f3a10
namespace f4m_1423f3a10 {
namespace Scaleform {
class SysAllocPaged;

class MemoryHeap {
public:
    struct HeapDesc;
    struct AllocInfo;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, SysAllocPaged* allocator);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* Realloc(void* allocation, size_t size);
    virtual void Free(void* allocation);
    virtual void* AllocAutoHeap(const void* address, size_t size, const AllocInfo* info);
    virtual void* AllocAutoHeap(const void* address, size_t size, size_t alignment, const AllocInfo* info);
    virtual MemoryHeap* GetAllocHeap(const void* address);
};

extern "C" MemoryHeap* DAT_146577eb0;

namespace Render {
namespace Text {
class Allocator_1423f3a10 {
    char AllocatorState[0x30];

public:
    MemoryHeap* pHeap;
};

class TextFormat {
    char FormatState[0x40];
    unsigned ColorValue;
    char TextFormatState[6];
    unsigned short PresentMask;

public:
    explicit TextFormat(MemoryHeap* heap);
    ~TextFormat();
    TextFormat Merge(const TextFormat& format) const;
    void SetBold(bool bold);
    void SetItalic(bool italic);
};

class StyledText {
    char TextState[0x10];
    Allocator_1423f3a10* pAllocator;
    char ParagraphState[0x20];
    const TextFormat* pDefaultTextFormat;

public:
    MemoryHeap* GetHeap() const
    {
        return !pAllocator ? DAT_146577eb0->GetAllocHeap(this) : pAllocator->pHeap;
    }
    const TextFormat& GetDefaultTextFormat() const { return *pDefaultTextFormat; }
    void SetDefaultTextFormat(const TextFormat& format);
};

class DocView {
    char ViewState[0x10];
    StyledText* pDocument;

public:
    MemoryHeap* GetHeap() const { return pDocument->GetHeap(); }
    void SetTextFormat(const TextFormat& format, size_t start, size_t end);
    void SetDefaultTextFormat(const TextFormat& format)
    {
        pDocument->SetDefaultTextFormat(pDocument->GetDefaultTextFormat().Merge(format));
    }
};
} // namespace Text

namespace ContextImpl {
class EntryData {};
struct EntryPage;

class Entry {
    char EntryState[0x28];
    Entry* pNextPropagate;
    char EntryEnd[8];

protected:
    EntryData* getWritableData(unsigned changes);
    void addToPropagateImpl();
    void AddToPropagate()
    {
        if (!pNextPropagate)
            addToPropagateImpl();
    }
    EntryData* GetReadOnlyData() const;
};

struct EntryDataPage {
    char PageState[0x28];
    EntryData* Entries[1];
};

struct EntryPage {
    char PageState[0x20];
    EntryDataPage* pDataPage;
    char PageEnd[0x10];
    Entry Entries[1];
};

inline EntryData* Entry::GetReadOnlyData() const
{
    const EntryPage* page = reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
    const unsigned index = static_cast<unsigned>(
        (reinterpret_cast<const char*>(this) - reinterpret_cast<const char*>(page->Entries)) / ptrdiff_t(sizeof(Entry)));
    return page->pDataPage->Entries[index];
}
} // namespace ContextImpl

class TreeText : public ContextImpl::Entry {
    enum { Change_Text = 0x400, LayoutDirty = 1 };
    class NodeData : public ContextImpl::EntryData {
        char NodeState[0x90];

    public:
        Text::DocView* pDocView;
        char TextState[8];
        unsigned char Flags;
    };

public:
    enum FontStyle { Normal, Bold, Italic, BoldItalic };
    void SetFontStyle(FontStyle style, size_t start, size_t end);
};

// src: PC_PDB_2019 0x1423f3a10
void TreeText::SetFontStyle(FontStyle style, size_t start, size_t end)
{
    const NodeData* data = static_cast<const NodeData*>(GetReadOnlyData());
    if (data->pDocView) {
        Text::TextFormat format(data->pDocView->GetHeap());
        switch (style) {
        case Normal:
            format.SetBold(false);
            format.SetItalic(false);
            break;
        case Bold:
            format.SetBold(true);
            format.SetItalic(false);
            break;
        case Italic:
            format.SetBold(false);
            format.SetItalic(true);
            break;
        case BoldItalic:
            format.SetBold(true);
            format.SetItalic(true);
            break;
        }
        data->pDocView->SetTextFormat(format, start, end);
        data->pDocView->SetDefaultTextFormat(format);
    }
    static_cast<NodeData*>(getWritableData(Change_Text))->Flags |= LayoutDirty;
    AddToPropagate();
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423f3a10
