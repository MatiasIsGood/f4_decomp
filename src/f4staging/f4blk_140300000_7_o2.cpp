// src/f4staging/f4blk_140300000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140307080
namespace f4m_140307080 {
struct Member8
{
	char data[0x10];
};

struct Member18
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	Member18 k18;
};
void FUN_140307100(Object* apThis);
void FUN_14072aa20(void* apThis);
void FUN_141b427e0(void* apThis);

void FUN_140307080(Object* apThis)
{
	FUN_140307100(apThis);
	FUN_14072aa20(&apThis->k18);
	FUN_141b427e0(&apThis->k8);
	FUN_141b427e0(apThis);
}
}   // namespace f4m_140307080

// @f4 0x1403070c0
namespace f4m_1403070c0 {
struct FlagsHolder
{
    uint8_t unk00[0x22];
    uint8_t flags;   
};

int FUN_1403070c0(const FlagsHolder* holder)
{
    uint8_t flags = holder->flags;
    if (flags & 4)
        return 2;
    if (flags & 8)
        return 3;
    if (flags & 0x10)
        return 4;
    if (flags & 0x20)
        return 5;
    return -1;
}
}   // namespace f4m_1403070c0

// @f4 0x140307100
namespace f4m_140307100 {
struct MemoryManager;
struct ManagedPayload
{
    virtual void Destroy(uint32_t flags);
};

struct TextPayload
{
    uintptr_t text;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);
void FUN_141b427e0(TextPayload* payload);

struct MessageValue
{
    unsigned char messageState[0x10];
    union
    {
        TextPayload* text;
        ManagedPayload* object;
        void* pointer;
    } data;
    uintptr_t auxiliary;
    uint16_t type;
    uint8_t ownership;

    void FUN_140307100();
};

void MessageValue::FUN_140307100()
{
    const uint8_t flags = ownership;
    if (flags & 8)
    {
        TextPayload* text = data.text;
        if (text)
        {
            FUN_141b427e0(text);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, text, false);
        }
        data.text = 0;
        return;
    }
    if (flags & 0x10)
    {
        ManagedPayload* object = data.object;
        if (object)
            object->Destroy(1);
        data.object = 0;
        return;
    }
    data.pointer = 0;
}
}   // namespace f4m_140307100

// @f4 0x1403071b0
namespace f4m_1403071b0 {
extern void FUN_140307100(void *storage);
// src: reasoned — replaces the stored pointer and selects value kind one.
uint8_t SetStoredPointerKindOne(void *storage, void *value) {
  FUN_140307100(storage);
  uint8_t *data = static_cast<uint8_t *>(storage);
  uint8_t flags = data[0x22];
  *reinterpret_cast<void **>(data + 0x10) = value;
  flags = (flags & 0xC3) | 4;
  data[0x22] = flags;
  return flags;
}
}   // namespace f4m_1403071b0

// @f4 0x1403072c0
namespace f4m_1403072c0 {
extern void FUN_140307100(void *storage);
// src: reasoned — replaces the stored pointer and selects value kind eight.
uint8_t SetStoredPointerKindEight(void *storage, void *value) {
  FUN_140307100(storage);
  uint8_t *data = static_cast<uint8_t *>(storage);
  uint8_t flags = data[0x22];
  *reinterpret_cast<void **>(data + 0x10) = value;
  flags = (flags & 0xC3) | 0x20;
  data[0x22] = flags;
  return flags;
}
}   // namespace f4m_1403072c0

// @f4 0x140307300
namespace f4m_140307300 {
// Creates the object's 8-byte helper (+0x10), initialises it from the argument (FUN_1401b30b0) and updates the
// flag bits at +0x22 (bit 3 set; bit 2 and the 2-bit field at 4 cleared). Real name unknown.

extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
void FUN_141b0f450(MemoryManager* singleton, int* state);

struct Helper140307300;
Helper140307300* FUN_1401b2cf0(Helper140307300* helper);   // Helper()

struct Helper140307300
{
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    void FUN_1401b30b0(void* source);

    void* data;
};

struct Owner140307300
{
    void FUN_140307300(void* source);

    char unk00[0x10];
    Helper140307300* helper;   // 10
    char unk18[0x22 - 0x18];
    uint8_t flag0 : 1;         // 22
    uint8_t flag1 : 1;
    uint8_t flag2 : 1;
    uint8_t hasHelper : 1;
    uint8_t mode : 2;
};

void Owner140307300::FUN_140307300(void* source)
{
    void* block = Helper140307300::operator new(sizeof(Helper140307300));
    helper = block ? FUN_1401b2cf0((Helper140307300*)block) : 0;
    helper->FUN_1401b30b0(source);
    flag2 = 0;
    hasHelper = 1;
    mode = 0;
}
}   // namespace f4m_140307300

// @f4 0x140307380
namespace f4m_140307380 {
// addr: 0x140307380
// src: PC_PDB_2019 0x140307380
// src: RTTI class BGSTerminal (BGSTerminal::BGSTerminal, vftables)

void FUN_140314270(void* self);   // TESFurniture::TESFurniture
void FUN_141b10fd0(void* self);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void FUN_141b10d00(void* self);   // BSTArrayBase::BSTArrayBase
void FUN_1401b2cf0(void* self);   // BGSLocalizedString::BGSLocalizedString
void FUN_140314500(void* self);   // TESFurniture::InitializeData

extern void* DAT_142c73f08[];   // BGSTerminal vftable (TESBoundAnimObject)
extern void* DAT_142c74248[];   // BGSTerminal vftable (TESFullName)
extern void* DAT_142c74298[];   // BGSTerminal vftable (BGSModelMaterialSwap)
extern void* DAT_142c742f8[];   // BGSTerminal vftable (BGSDestructibleObjectForm)
extern void* DAT_142c74338[];   // BGSTerminal vftable (BGSOpenCloseForm)
extern void* DAT_142c74368[];   // BGSTerminal vftable (BaseFormComponent)
extern void* DAT_142c743b0[];   // BGSTerminal vftable (IKeywordFormBase)
extern void* DAT_142c743d8[];   // BGSTerminal vftable (BGSPropertySheet)
extern void* DAT_142c74418[];   // BGSTerminal vftable (BGSForcedLocRefType)
extern void* DAT_142c74458[];   // BGSTerminal vftable (BGSNativeTerminalForm)

struct TESFurniture_140307380
{
    void** vftable;              // 000
    uint8_t pad008[0x12];
    uint8_t formType;            // 01A
    uint8_t pad01B[0x68 - 0x1B];
    void** fullNameVftable;      // 068
    uint8_t pad070[0x08];
    void** materialSwapVftable;  // 078
    uint8_t pad080[0x38];
    void** destructibleVftable;  // 0B8
    uint8_t pad0C0[0x08];
    void** openCloseVftable;     // 0C8
    void** keywordFormVftable;   // 0D0
    void** keywordBaseVftable;   // 0D8
    uint8_t pad0E0[0x10];
    void** propertySheetVftable; // 0F0
    uint8_t pad0F8[0x08];
    void** forcedLocVftable;     // 100
    uint8_t pad108[0x08];
    void** nativeTermVftable;    // 110
    uint8_t pad118[0x1A0 - 0x118];
};

struct TerminalArray_140307380
{
    void Construct()
    {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct BGSLocalizedString_140307380
{
    void Construct() { FUN_1401b2cf0(this); }

    void* data;
};

struct BGSTerminal_140307380 : TESFurniture_140307380
{
    BGSTerminal_140307380* FUN_140307380();

    TerminalArray_140307380 bodyText;          // 1A0
    TerminalArray_140307380 menuItems;         // 1B8
    BGSLocalizedString_140307380 headerText;   // 1D0
    BGSLocalizedString_140307380 welcomeText;  // 1D8
};

BGSTerminal_140307380* BGSTerminal_140307380::FUN_140307380()
{
    FUN_140314270(this);
    vftable = DAT_142c73f08;
    fullNameVftable = DAT_142c74248;
    materialSwapVftable = DAT_142c74298;
    destructibleVftable = DAT_142c742f8;
    openCloseVftable = DAT_142c74338;
    keywordFormVftable = DAT_142c74368;
    keywordBaseVftable = DAT_142c743b0;
    propertySheetVftable = DAT_142c743d8;
    forcedLocVftable = DAT_142c74418;
    nativeTermVftable = DAT_142c74458;
    bodyText.Construct();
    menuItems.Construct();
    headerText.Construct();
    welcomeText.Construct();
    formType = 0x37;
    FUN_140314500(this);
    return this;
}
}   // namespace f4m_140307380

// @f4 0x140307560
namespace f4m_140307560 {
void FUN_140314500();

void FUN_140307560(void)
{
    FUN_140314500();
    return;
}
}   // namespace f4m_140307560

// @f4 0x140307570
namespace f4m_140307570 {
// src: PC_PDB_2019 (BSFixedStringCS: a case-sensitive pooled string)
class BSFixedStringCS
{
public:
    ~BSFixedStringCS() throw();

    void* pData;
};

// src: PC_PDB_2019 (TESCondition: the head of the condition item list)
class TESCondition
{
public:
    ~TESCondition() throw();

    void* pHead;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: PC_PDB_2019 (TESFurniture: its data cleared before the terminal's)
class TESFurniture
{
public:
    virtual ~TESFurniture();

    void ClearData() throw();

    char cFurnitureData[0x1a0 - 0x08];
};

// src: PC_PDB_2019 (BGSTerminal: the body texts at 0x1a0, the menu items at 0x1b8)
class BGSTerminal : public TESFurniture
{
public:
    // src: PC_PDB_2019 (BGSTerminal::BodyText, 16 bytes)
    struct BodyText
    {
        BSFixedStringCS kText;      // 0x00
        TESCondition kConditions;   // 0x08
    };

    // src: PC_PDB_2019 (BGSTerminal::MenuItem, 40 bytes)
    struct MenuItem
    {
        ~MenuItem() { ClearExistingResult(); }

        void ClearExistingResult() throw();

        BSFixedStringCS kText;          // 0x00
        BSFixedStringCS kResponseText;  // 0x08
        char cItemData[0x18 - 0x10];
        TESCondition kConditions;       // 0x18
        void* pResult;                  // 0x20
    };

    virtual void ClearData();

    BSTArray<BodyText> kBodyTexts;      // 0x1a0
    BSTArray<MenuItem> kMenuItems;      // 0x1b8
};

// Clears the furniture data, then destroys the body texts and the menu items and frees both arrays.
// src: PC_PDB_2019 0x140307570
void BGSTerminal::ClearData()
{
    TESFurniture::ClearData();
    BSTArray<BodyText>& rTexts = kBodyTexts;
    if (rTexts.data)
    {
        BodyText* pText = static_cast<BodyText*>(rTexts.data);
        const uint32_t uiSize = rTexts.size;
        if (uiSize)
        {
            for (uint64_t uiCount = uiSize; uiCount; --uiCount, ++pText)
                pText->~BodyText();
        }
        rTexts.Deallocate();
        rTexts.size = 0;
    }
    BSTArray<MenuItem>& rItems = kMenuItems;
    if (rItems.data)
    {
        MenuItem* pItem = static_cast<MenuItem*>(rItems.data);
        const uint32_t uiSize = rItems.size;
        if (uiSize)
        {
            for (uint64_t uiCount = uiSize; uiCount; --uiCount, ++pItem)
                pItem->~MenuItem();
        }
        rItems.Deallocate();
        rItems.size = 0;
    }
}
}   // namespace f4m_140307570

// @f4 0x140307e40
namespace f4m_140307e40 {
struct Terminal_140307e40;

struct Entry_140307e40
{
    void* first;        // 0x00
    char condition[8];  // 0x08
};

struct Functor_140307e40
{
    Terminal_140307e40* self;
    void* a;
    int* b;
};

void FUN_140314fe0(Terminal_140307e40* self) throw();
void FUN_14072aae0(void* condition, Terminal_140307e40* owner) throw();
void FUN_140308ac0(void* table, Functor_140307e40* functor) throw();
void SetDwordBitAt17CMask40000000(uint32_t* object, bool value) throw();
void SetDwordBitAt10Mask8(uint32_t* object, bool value) throw();

struct Terminal_140307e40
{
    virtual void Slot0();
    uint32_t pad08;
    uint32_t pad0c;
    uint32_t flags;                 // 0x10
    char pad14[0x1a0 - 0x14];
    Entry_140307e40* entries;       // 0x1a0
    uint32_t capacity;              // 0x1a8
    uint32_t pad1ac;
    uint32_t count;                 // 0x1b0
    char pad1b4[4];
    char table[8];                  // 0x1b8

    bool IsDeleted() const { return (flags >> 3) & 1; }
    Entry_140307e40* begin() { return count == 0 ? 0 : entries; }
    Entry_140307e40* end() { return count == 0 ? 0 : entries + count; }
    void FUN_140307e40();
};

void Terminal_140307e40::FUN_140307e40()
{
    if (IsDeleted())
        return;
    FUN_140314fe0(this);
    Entry_140307e40* it = begin();
    Entry_140307e40* last = end();
    for (; it != last; ++it)
        FUN_14072aae0(it->condition, this);
    char local58[8];
    int local50 = 0;
    Functor_140307e40 functor = { this, local58, &local50 };
    FUN_140308ac0(table, &functor);
    SetDwordBitAt17CMask40000000((uint32_t*)this, true);
    SetDwordBitAt10Mask8((uint32_t*)this, true);
}
}   // namespace f4m_140307e40
