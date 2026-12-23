// src/f4staging/f4blk_1402a0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1402a5330
namespace f4m_1402a5330 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned int* apuiInitFence);  // MemoryManager::UpdateInitState
extern void* FUN_141b0efd0(MemoryManager* self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);  // MemoryManager::Allocate

namespace BGSCharacterTint {

enum EntrySlot {
    kForeheadMask,
    kEyesMask,
    kNoseMask,
    kEarsMask,
    kCheeksMask,
    kMouthMask,
    kNeckMask,
    kLipColor,
    kCheekColor,
    kEyeliner,
    kEyeSocketUpper,
    kEyeSocketLower,
    kSkinTone,
    kPaint,
    kLaughLines,
    kCheekColorLower,
    kNose,
    kChin,
    kNeck,
    kForehead,
    kDirt,
    kScars,
};

enum EntryType {
    kMask,
    kPalette,
    kTextureSet,
};

namespace Template {
class Entry {
public:
    virtual ~Entry();
    char pad08[0x10];
    EntrySlot eSlot;
    const uint16_t usIDLink;
    int8_t cFlags;

    EntryType GetType() const
    {
        if (eSlot < kLipColor)
            return kMask;
        if (eSlot < kScars)
            return kPalette;
        return kTextureSet;
    }
};
}

class __declspec(novtable) Entry {
public:
    Entry(uint16_t ausIDLink) : pTemplate(0), usIDLink(ausIDLink), cTintingValue(0) {}
    virtual ~Entry();
    virtual void Slot01();
    virtual void Slot02();
    virtual void SetFromTemplateDefault(const Template::Entry& arTemplate);

    static void* operator new(size_t aSize)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), aSize, 0, false);
    }
    static void operator delete(void* apMem);

    static Entry* Create(const Template::Entry& arTemplate);

    Template::Entry* pTemplate;
    const uint16_t usIDLink;
    uint8_t cTintingValue;
};

class MaskEntry : public Entry {
public:
    MaskEntry(const Template::Entry& arTemplate) : Entry(arTemplate.usIDLink) {}
    virtual ~MaskEntry();
};

class PaletteEntry : public Entry {
public:
    PaletteEntry(const Template::Entry& arTemplate) : Entry(arTemplate.usIDLink), uiColor(0xffffffff), usColorID(0xffff) {}
    virtual ~PaletteEntry();
    virtual void SetFromTemplateDefault(const Template::Entry& arTemplate);

    uint32_t uiColor;
    uint16_t usColorID;
};

class TextureSetEntry : public Entry {
public:
    TextureSetEntry(const Template::Entry& arTemplate) : Entry(arTemplate.usIDLink) {}
    virtual ~TextureSetEntry();
};

// src: PC_PDB_2019 0x1402a5330
Entry* Entry::Create(const Template::Entry& arTemplate)
{
    Entry* pentry = 0;
    switch (arTemplate.GetType()) {
    case kMask:
        pentry = new MaskEntry(arTemplate);
        break;
    case kPalette:
        pentry = new PaletteEntry(arTemplate);
        break;
    case kTextureSet:
        pentry = new TextureSetEntry(arTemplate);
        break;
    }
    if (pentry)
        pentry->SetFromTemplateDefault(arTemplate);
    return pentry;
}

}
}   // namespace f4m_1402a5330

// @f4 0x1402a5c40
namespace f4m_1402a5c40 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* initState);

void FUN_1401b2cf0(void* object);
void FUN_1401b2e60(void* object, void* source);
void FUN_141b10fd0(void* allocator);
void FUN_141b10d00(void* arrayBase);

// Returns the heap, setting it up on first use.
inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The 0x28-byte entry this function creates.
struct EntryBase {
    EntryBase() { FUN_1401b2cf0(this); }
    void* header;
};

struct Entry : EntryBase {
    static void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }

    Entry() : index(-1), count(0) {}

    int32_t index;
    uint32_t count;
    struct Items {
        Items()
        {
            FUN_141b10fd0(&allocator);
            FUN_141b10d00(&base);
        }
        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
    } items;
};

// An array of entry pointers.
struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* FUN_1402a5c40(void* source);
};

// Creates an entry, copies it from source when one is given, and appends it.
Entry* EntryList::FUN_1402a5c40(void* source)
{
    Entry* entry = new Entry;
    if (source) {
        FUN_1401b2e60(entry, source);
    }
    uint32_t index = base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&allocator), allocator.capacity, sizeof(Entry*));
    if (index != 0xFFFFFFFF) {
        new (&static_cast<Entry**>(allocator.data)[index]) Entry*(entry);
    }
    return entry;
}
}   // namespace f4m_1402a5c40
