// src/f4staging/f4blk_1423f0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423f2e30
namespace f4m_1423f2e30 {
namespace Scaleform {
class MemoryHeap;

namespace Render {
namespace Text {
class ParagraphFormat {
public:
    enum AlignType { Align_Left, Align_Right, Align_Justify, Align_Center };

    ParagraphFormat()
        : pHeap(nullptr), RefCount(1), pTabStops(nullptr), pBulletData(nullptr), Indent(0), PresentMask(0) {}
    ~ParagraphFormat();
    ParagraphFormat Merge(const ParagraphFormat&) const;

    void SetAlignment(AlignType align) {
        PresentMask = static_cast<unsigned short>((PresentMask & ~0x600) | ((align & 3) << 9) | 1);
    }

private:
    MemoryHeap* pHeap;
    unsigned RefCount;
    unsigned* pTabStops;
    void* pBulletData;
    short Indent;
    unsigned short PresentMask;
};

class StyledText {
    unsigned char TextState[0x30];
    const ParagraphFormat* pDefaultParagraphFormat;

public:
    const ParagraphFormat& GetDefaultParagraphFormat() const { return *pDefaultParagraphFormat; }
    void SetDefaultParagraphFormat(const ParagraphFormat&);
};

class DocView {
    unsigned char ViewState[0x10];
    StyledText* pDocument;

public:
    StyledText* GetStyledText() const { return pDocument; }
    void SetParagraphFormat(const ParagraphFormat&, size_t start, size_t end);
    void SetDefaultParagraphFormat(const ParagraphFormat& format) {
        pDocument->SetDefaultParagraphFormat(pDocument->GetDefaultParagraphFormat().Merge(format));
    }
};
}

namespace ContextImpl {
class EntryData;
struct EntryPage;

class Entry {
    unsigned char EntryState[0x28];
    Entry* pNextPropagate;
    unsigned char EntryEnd[8];

protected:
    EntryData* getWritableData(unsigned changes);
    void addToPropagateImpl();
    void AddToPropagate() { if (!pNextPropagate) addToPropagateImpl(); }
    EntryData* GetReadOnlyData() const;
};

struct EntryDataPage {
    unsigned char PageState[0x28];
    EntryData* Entries[1];
};

struct EntryPage {
    unsigned char PageState[0x20];
    EntryDataPage* pDataPage;
    unsigned char PageEnd[0x10];
    Entry Entries[1];
};

inline EntryData* Entry::GetReadOnlyData() const {
    const EntryPage* page = reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
    const unsigned index = static_cast<unsigned>(
        (reinterpret_cast<const char*>(this) - reinterpret_cast<const char*>(page->Entries)) / ptrdiff_t(sizeof(Entry)));
    return page->pDataPage->Entries[index];
}

class EntryData {};
}

class TreeText : public ContextImpl::Entry {
    class NodeData : public ContextImpl::EntryData {
        unsigned char NodeState[0x90];

    public:
        Text::DocView* pDocView;
        unsigned char TextState[8];
        unsigned char Flags;
    };

public:
    enum Alignment { Align_Left, Align_Right, Align_Center, Align_Justify };
    void SetAlignment(Alignment align);
};

// src: PC_PDB_2019 0x1423f2e30
void TreeText::SetAlignment(Alignment align) {
    const NodeData* data = static_cast<const NodeData*>(GetReadOnlyData());
    if (data->pDocView) {
        Text::ParagraphFormat::AlignType paragraphAlign;
        switch (align) {
        case Align_Right: paragraphAlign = Text::ParagraphFormat::Align_Right; break;
        case Align_Center: paragraphAlign = Text::ParagraphFormat::Align_Center; break;
        case Align_Justify: paragraphAlign = Text::ParagraphFormat::Align_Justify; break;
        default: paragraphAlign = Text::ParagraphFormat::Align_Left; break;
        }
        Text::ParagraphFormat format;
        format.SetAlignment(paragraphAlign);
        data->pDocView->SetParagraphFormat(format, 0, size_t(-1));
        data->pDocView->SetDefaultParagraphFormat(format);
    }
    static_cast<NodeData*>(getWritableData(0x400))->Flags |= 1;
    AddToPropagate();
}
}
}
}   // namespace f4m_1423f2e30
