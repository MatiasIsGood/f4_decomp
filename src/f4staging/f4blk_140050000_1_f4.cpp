// src/f4staging/f4blk_140050000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include "Setting.h"

// @f4 0x140051060
namespace f4m_140051060 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
extern void FUN_141b10fc0(BSTArrayBase* elements);
extern void FUN_141b11250(BSTArrayHeapAllocator* allocator);
struct ModItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
    ~ModItemArray() {
        if (allocator.data) {
            allocator.Deallocate();
            elements.size = 0;
        }
        FUN_141b10fc0(&elements);
        FUN_141b11250(&allocator);
    }
};
namespace BGSMod { namespace Template {
class Items : public BaseFormComponent {
public:
    virtual ~Items();
    ModItemArray items;
};
}}
extern void FUN_1400510c0(BGSMod::Template::Items* items);

// src: RTTI for BGSMod::Template::Items; destroys its item contents and storage.
BGSMod::Template::Items::~Items()
{
    FUN_1400510c0(this);
}
}   // namespace f4m_140051060

// @f4 0x140051400
namespace f4m_140051400 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline void* Unknown140051400Allocate(MemoryManager& manager, size_t size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&manager, &DAT_1438cce00);
    }
    return manager.Allocate(size, 0, false);
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140051400Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

void FUN_141b10f40(BSTArrayBase* base, Unknown140051400Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// The plugin file being read.
class Unknown140051400File {
public:
    uint32_t FUN_1401316e0();
    bool FUN_140131730();
    bool FUN_1401317f0(void* buffer, uint32_t size);
};

static const uint32_t kUnknown140051400ObjectCount = 0x4554424f;
static const uint32_t kUnknown140051400Stop = 0x504f5453;

class Unknown140051400;

// TESFullName and BGSMod::Template::Item vtables.  src: f4decomp_symbols.json
extern const void* DAT_142c4c1b8[];
extern const void* DAT_142c4c208[];

void FUN_1401b2cf0(void* name) throw();

// The name component.  src: RTTI (TESFullName)
struct Unknown140051400FullName {
    Unknown140051400FullName()
    {
        vtable = DAT_142c4c1b8;
        FUN_1401b2cf0(&name);
    }

    const void* const* vtable;
    const char* name;
};

// The keyword container of an item (BGSMod::Container).
// src: PC_PDB_2019 0x140050d00
struct Unknown140051400Container {
    Unknown140051400Container() : data(0), size(0) {}

    void* data;
    uint32_t size;
};

// One item of the template (BGSMod::Template::Item).  src: RTTI
// src: PC_PDB_2019 0x1400523f0
struct Unknown140051400Item : Unknown140051400FullName, Unknown140051400Container {
    Unknown140051400Item()
    {
        bDefault = false;
        bFullNameEditorOnly = false;
        vtable = DAT_142c4c208;
        pParentTemplate = 0;
        pNameKeywordA = 0;
        usParent = 0xffff;
        cLevelMin = 0;
        cLevelMax = 0;
        cKeywords = 0;
        cTierStartLevel = 0;
        cAltLevelsPerTier = 0;
    }
    void FUN_140050d00(Unknown140051400File* apFile);

    Unknown140051400* pParentTemplate;
    void** pNameKeywordA;
    uint16_t usParent;
    uint8_t cLevelMin;
    uint8_t cLevelMax;
    uint8_t cKeywords;
    uint8_t cTierStartLevel;
    uint8_t cAltLevelsPerTier;
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;
};

// A BSTArray of template items.
struct Unknown140051400Items {
    Unknown140051400Item** Data() const { return static_cast<Unknown140051400Item**>(allocator.data); }

    void Reserve(uint32_t count)
    {
        Unknown140051400Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10f40(&base, functor, allocator.capacity, count, 8);
        functor.vtable = DAT_142c496c8;
    }

    void Push(Unknown140051400Item* item)
    {
        Unknown140051400Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown140051400Item*(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

inline bool Unknown140051400IsStop(Unknown140051400File* file)
{
    return file->FUN_1401316e0() == kUnknown140051400Stop;
}

// A template: its items.  src: RTTI (BGSMod::Template)
class Unknown140051400 {
public:
    void FUN_140051400(Unknown140051400File* file);

    uint64_t unk00;
    Unknown140051400Items items;
};

// Reads the items of the template from the file, up to the STOP chunk.
void Unknown140051400::FUN_140051400(Unknown140051400File* file)
{
    bool done = false;
    do {
        uint32_t type = file->FUN_1401316e0();
        if (!type) {
            return;
        }
        switch (type) {
        case kUnknown140051400ObjectCount: {
            uint32_t count;
            file->FUN_1401317f0(&count, 4);
            file->FUN_140131730();
            if (!count) {
                return;
            }
            Unknown140051400Items* list = &items;
            list->Reserve(count);
            for (uint32_t i = 0; i < count; ++i) {
                Unknown140051400Item* item = new (Unknown140051400Allocate(DAT_1438cc980, sizeof(Unknown140051400Item))) Unknown140051400Item;
                if (item) {
                    item->pParentTemplate = this;
                    item->FUN_140050d00(file);
                    list->Push(item);
                }
            }
            done = Unknown140051400IsStop(file);
            break;
        }
        case kUnknown140051400Stop:
            return;
        }
    } while (!done && file->FUN_140131730());
}
}   // namespace f4m_140051400

// @f4 0x140051700
namespace f4m_140051700 {
// src: PC_PDB_2019 0x140051700
// Shared/FormComponents/BGSMod_Template.cpp

// The memory context instance-data creation runs in.
const uint32_t kContextInstanceData = 0x57;

class TESBoundObject;
class ExtraDataList;

struct INSTANCE_FILTER
{
    unsigned int uiLevelOverride;    // 0x00
    unsigned char cTierStartLevel;   // 0x04
    unsigned char cAltLevelsPerTier; // 0x05
    bool bEpic;                      // 0x06
    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    uint64_t unk20;                  // 0x20
};

struct OBJ_REFR
{
    uint64_t unk00;          // 0x00
    uint64_t unk08;          // 0x08
    uint64_t unk10;          // 0x10
    uint64_t unk18;          // 0x18
    TESBoundObject* pObject; // 0x20
    uint64_t unk28;          // 0x28
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual bool AddChange(int aiChange);

    uint64_t unk08;             // 0x08
    uint64_t unk10;             // 0x10
    uint64_t unk18;             // 0x18
    uint64_t unk20;             // 0x20
    uint64_t unk28;             // 0x28
    uint64_t unk30;             // 0x30
    uint64_t unk38;             // 0x38
    uint64_t unk40;             // 0x40
    uint64_t unk48;             // 0x48
    uint64_t unk50;             // 0x50
    uint64_t unk58;             // 0x58
    uint64_t unk60;             // 0x60
    uint64_t unk68;             // 0x68
    uint64_t unk70;             // 0x70
    uint64_t unk78;             // 0x78
    uint64_t unk80;             // 0x80
    uint64_t unk88;             // 0x88
    uint64_t unk90;             // 0x90
    uint64_t unk98;             // 0x98
    uint64_t unkA0;             // 0xA0
    uint64_t unkA8;             // 0xA8
    uint64_t unkB0;             // 0xB0
    uint64_t unkB8;             // 0xB8
    OBJ_REFR data;              // 0xC0
    uint64_t unkF0;             // 0xF0
    uint64_t unkF8;             // 0xF8
    ExtraDataList* spExtraList; // 0x100
};

namespace BGSMod
{
    class Template
    {
    public:
        class Items
        {
        public:
            static bool CreateInstanceDataForReference(TESObjectREFR* apRef, const INSTANCE_FILTER* apInstanceFilter, bool abUseDefault);
            static bool CreateInstanceDataForObjectAndExtra(TESBoundObject& arObject, ExtraDataList& arExtraList, const INSTANCE_FILTER* apInstanceFilter, bool abUseDefault);
        };
    };
}

// Runs the enclosed code in a memory context and restores the thread's previous
// context on the way out.
class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }

    ~BSMemoryContext()
    {
        DAT_146a8c9c0 = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

bool BGSMod::Template::Items::CreateInstanceDataForReference(TESObjectREFR* apRef, const INSTANCE_FILTER* apInstanceFilter, bool abUseDefault)
{
    bool bCreated = false;
    {
        BSMemoryContext context(kContextInstanceData);

        if (apRef)
        {
            TESBoundObject* pObject = apRef->data.pObject;
            if (pObject)
            {
                bCreated = CreateInstanceDataForObjectAndExtra(*pObject, *apRef->spExtraList, apInstanceFilter, abUseDefault);
                if (bCreated)
                    apRef->AddChange((int)0x80000000);
            }
        }
    }
    return bCreated;
}
}   // namespace f4m_140051700
