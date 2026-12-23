// src/f4staging/f4blk_142700000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142704000
namespace f4m_142704000 {
namespace BSScript {
class StackFrame;
class IMemoryPagePolicy;
class IProfilePolicy;

struct MemoryPage {
    uint32_t size;
    uint8_t data[1];

    bool Contains(const StackFrame* frame) const {
        const uint8_t* address = reinterpret_cast<const uint8_t*>(frame);
        return address >= data && address < data + size;
    }
};

class Stack {
public:
    unsigned int GetPageForFrame(const StackFrame* frame) const;

private:
    struct MemoryPageData {
        MemoryPage* page;
        size_t used;
    };
    struct PageArray {
        uint32_t capacityAndFlags;
        union {
            MemoryPageData local[3];
            MemoryPageData* heap;
        };
        uint32_t size;
        const MemoryPageData& operator[](uint32_t index) const {
            return ((capacityAndFlags & 0x80000000u) ? local : heap)[index];
        }
    };
    uint64_t referenceState;
    IMemoryPagePolicy* policy;
    IProfilePolicy* profilePolicy;
    PageArray pages;
};

// src: PC_PDB_2019 0x142704000
unsigned int Stack::GetPageForFrame(const StackFrame* frame) const {
    uint32_t index = 0;
    bool found = false;
    while (index < pages.size && !found) {
        found = pages[index].page->Contains(frame);
        if (!found)
            ++index;
    }
    return index;
}
}
}   // namespace f4m_142704000

// @f4 0x142704060
namespace f4m_142704060 {
// One block of bytes.
struct Segment {
    uint8_t* base;
    uint64_t size;
};

// A list of segments that is kept in place while it is small.
struct SegmentList {
    Segment* GetData() throw() { return local ? reinterpret_cast<Segment*>(&heap) : heap; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    Segment* heap;
};

struct SegmentedData;
void FUN_142705c00(SegmentedData* data, void* first, void* second, uint32_t* segment, uint32_t* offset) throw();

struct SegmentedData {
    uint8_t* FUN_142704060(void* first, void* second, uint32_t segment) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    SegmentList segments;
};

// Finds where the item is stored and returns the address just past its 4-byte header.
uint8_t* SegmentedData::FUN_142704060(void* first, void* second, uint32_t segment) throw()
{
    uint32_t index = segment;
    uint32_t offset = 0;
    FUN_142705c00(this, first, second, &index, &offset);
    return segments.GetData()[index].base + (offset + sizeof(uint32_t));
}
}   // namespace f4m_142704060

// @f4 0x1427040c0
namespace f4m_1427040c0 {
// src: PC_PDB_2019 0x1427040c0

namespace BSScript {

class TypeInfo {
    unsigned char opaque[8];
};

class Variable {
public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
};

class StackFrame;

struct MemoryPageData {
    Variable* pVariables;
    unsigned char reserved[8];
};

class MemoryPages {
public:
    uint32_t uiSize;
    uint32_t uiCapacity;
    union {
        MemoryPageData* pHeapData;
        MemoryPageData sInlineData[3];
    };
};

class Stack {
    void* refCount;
    void* rkPolicy;
    void* pProfilePolicy;
    MemoryPages kPages;
    uint32_t uiFrames;
    void* pTop;
    uint32_t eState;
    uint32_t eFreezeState;
    Variable kReturnValue;
    uint32_t uiStackID;
    uint32_t eStackType;
    void* pOwningTasklet;
    void* kCallback;
    void* kObjToUnbind;
    void* kNextStack;

    void CalculateVariablePosition(StackFrame const* apFrame, unsigned int auiIndex,
                                   unsigned int& auiPage, unsigned int& auiOffset) const;

public:
    Variable const& GetStackFrameVariable(StackFrame const* apFrame, unsigned int auiIndex,
                                          unsigned int auiPageHint) const;
};

Variable const& Stack::GetStackFrameVariable(StackFrame const* apFrame, unsigned int auiIndex,
                                             unsigned int auiPageHint) const
{
    unsigned int uipage = auiPageHint;
    unsigned int uioffset = 0;
    CalculateVariablePosition(apFrame, auiIndex, uipage, uioffset);

    MemoryPageData const* pages = (kPages.uiSize & 0x80000000u)
        ? kPages.sInlineData
        : kPages.pHeapData;
    Variable const* variables = pages[uipage].pVariables;
    return *reinterpret_cast<Variable const*>(
        reinterpret_cast<char const*>(variables) + uioffset + 4);
}

} // namespace BSScript
}   // namespace f4m_1427040c0

// @f4 0x142704350
namespace f4m_142704350 {
struct BSFixedString {
    void* data;

    BSFixedString* FUN_141b41d40(const char* text);
    BSFixedString& FUN_141b41ed0(const BSFixedString& other);
};

struct ListEntry {
    void* unk00;
    ListEntry* next;  // 08
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
void FUN_142b57d10();
int FUN_142936bcc(void (*func)());
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct SavedContext {
    uint32_t value;
};

struct EntryOwner {
    uint8_t unk00[0x58];
    uint32_t count;     // 58
    ListEntry* head;    // 60

    void FUN_142706c40(ListEntry* entry, BSFixedString* name, bool flag);
    void FUN_142704350(uint32_t index, bool flag, BSFixedString* name);
};

// Clears the name, then fills it from the entry at the given position in the list.
void EntryOwner::FUN_142704350(uint32_t index, bool flag, BSFixedString* name)
{
    SavedContext saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x12;
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.FUN_141b41d40("");
        FUN_142936bcc(FUN_142b57d10);
    }
    name->FUN_141b41ed0(DAT_1458d4170);
    if (index < count) {
        uint32_t i = 0;
        for (ListEntry* entry = head; entry; entry = entry->next, ++i) {
            if (i == index) {
                FUN_142706c40(entry, name, flag);
                break;
            }
        }
    }
    DAT_146a8c9c0 = saved.value;
}
}   // namespace f4m_142704350
