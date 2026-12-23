// src/f4staging/f4blk_140050000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <stdint.h>

// @f4 0x140052060
namespace f4m_140052060 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140052060(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140052060

// @f4 0x140052080
namespace f4m_140052080 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140052080(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140052080

// @f4 0x140052110
namespace f4m_140052110 {
class Item
{
public:
    virtual void unknown000(int value);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t FUN_140052110();

    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_140052110()
{
    for (Item* item : *this)
    {
        if (item != 0)
            item->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_140052110

// @f4 0x140052170
namespace f4m_140052170 {
class BGSKeyword;

namespace BGSMod
{
namespace Template
{
class Item
{
public:
    bool HasNameKeyword(BGSKeyword const* keyword) const;
};
}
}

struct KeywordEntry
{
    BGSKeyword const* keyword;
    uint32_t unknown008;
};

struct KeywordList
{
    uint8_t unknown000[0x10];
    KeywordEntry* entries;
    uint8_t unknown018[0x8];
    uint32_t count;
};

struct MatchResult
{
    bool* found;
    BGSMod::Template::Item* item;
};

void FUN_140052170(KeywordList* list, MatchResult* result)
{
    uint32_t index = 0;
    while (index < list->count)
    {
        BGSKeyword const* keyword = list->entries[index].keyword;
        if (keyword && list->entries[index].unknown008 >= 100)
            *result->found = result->item->HasNameKeyword(keyword);
        if (!*result->found)
            index = list->count;
        ++index;
    }
}
}   // namespace f4m_140052170

// @f4 0x1400522d0
namespace f4m_1400522d0 {
struct ScrapArrayStorage { void* heap; void* data; uint32_t capacity; };
struct ScrapValueArray { ScrapArrayStorage allocator; BSTArrayBase elements; };
extern uint32_t FUN_141b12c80(uint32_t count);

// src: reasoned name; returns a randomly selected value slot from the array.
uint32_t* ChooseScrapValueSlot(ScrapValueArray* array)
{
    uint32_t index = FUN_141b12c80(array->elements.size);
    return static_cast<uint32_t*>(array->allocator.data) + index;
}
}   // namespace f4m_1400522d0

// @f4 0x140052320
namespace f4m_140052320 {
struct ManagedBufferCursor {
    BSTArrayHeapAllocator storage;
    void* cursor;
    uint16_t state;
};
extern void FUN_141b47f50(BSTArrayHeapAllocator* storage);

// src: reasoned name; allocates a buffer and starts its cursor at the beginning.
ManagedBufferCursor* InitializeManagedBufferCursor(ManagedBufferCursor* buffer, uint32_t bytes)
{
    buffer->storage.capacity = bytes;
    FUN_141b47f50(&buffer->storage);
    buffer->state = 0;
    buffer->cursor = buffer->storage.data;
    return buffer;
}
}   // namespace f4m_140052320

// @f4 0x140052390
namespace f4m_140052390 {
class BGSKeyword;

class BGSLocalizedString {
public:
    BGSLocalizedString();
    uint64_t data;
};

class TESFullName {
public:
    virtual void Init();
    BGSLocalizedString fullName;
};

namespace BGSMod {

class Container {
public:
    struct Data {
        uint64_t field00;
        uint64_t field08;
        uint64_t field10;
    };

    Container()
        : pData(0)
        , uiDataSize(0)
    {}

    void* pData;
    uint32_t uiDataSize;
};

namespace Template {

class Items;

class Item : public TESFullName, public Container {
public:
    struct Data : public Container::Data {
        BGSKeyword** pNameKeywordA;
        unsigned short usLevelMin;
        unsigned short usLevelMax;
        unsigned short usParent;
        unsigned char cTierStartLevel;
        unsigned char cAltLevelsPerTier;
        unsigned char cKeywords;
        bool bDefault;
        bool bFullNameEditorOnly;
    };

    Item(Data& arData);
    void Set(Data& arData);

    Items* pParentTemplate;
    BGSKeyword** pNameKeywordA;
    unsigned short usParent;
    unsigned char cLevelMin;
    unsigned char cLevelMax;
    unsigned char cKeywords;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;
};

} // namespace Template
} // namespace BGSMod

// src: PC_PDB_2019 0x140052390
BGSMod::Template::Item::Item(BGSMod::Template::Item::Data& arData)
    : pParentTemplate(0)
    , pNameKeywordA(0)
    , cKeywords(0)
    , bDefault(false)
    , bFullNameEditorOnly(false)
{
    Set(arData);
}
}   // namespace f4m_140052390

// @f4 0x1400523f0
namespace f4m_1400523f0 {
class BGSLocalizedString { public: BGSLocalizedString(); unsigned long long unk00; };
class TESFullName { public: TESFullName() {} virtual ~TESFullName() {} BGSLocalizedString fullName; };
namespace BGSMod
{
    class Container { public: Container() : pAttachments(0), uiCount(0) {} void* pAttachments; unsigned int uiCount; };
    namespace Template
    {
        class Items;
        class BGSKeyword;
        class Item : public TESFullName, public Container
        {
        public:
            Item();
            virtual ~Item() {}
            Items* pParentTemplate;
            BGSKeyword** pNameKeywordA;
            unsigned short usParent;
            unsigned char cLevelMin;
            unsigned char cLevelMax;
            unsigned char cKeywords;
            unsigned char cTierStartLevel;
            unsigned char cAltLevelsPerTier;
            bool bDefault : 1;
            bool bFullNameEditorOnly : 1;
        };
        // src: PC_PDB_2019 0x1400523f0
        Item::Item()
        {
            pParentTemplate = 0;
            pNameKeywordA = 0;
            usParent = 0xffff;
            cLevelMin = 0;
            cLevelMax = 0;
            cKeywords = 0;
            cTierStartLevel = 0;
            cAltLevelsPerTier = 0;
            bDefault = false;
            bFullNameEditorOnly = false;
        }
    }
}
}   // namespace f4m_1400523f0

// @f4 0x140052450
namespace f4m_140052450 {
struct ManagedByteBuffer { BSTArrayHeapAllocator storage; };
extern void FUN_141b47f50(BSTArrayHeapAllocator* storage);

// src: reasoned name; allocates the requested number of buffer bytes.
ManagedByteBuffer* InitializeSizedManagedBuffer(ManagedByteBuffer* buffer, uint32_t bytes)
{
    buffer->storage.capacity = bytes;
    FUN_141b47f50(&buffer->storage);
    return buffer;
}
}   // namespace f4m_140052450

// @f4 0x140052470
namespace f4m_140052470 {
struct ManagedBufferCursor {
    BSTArrayHeapAllocator storage;
    void* cursor;
    uint16_t state;
};
extern void FUN_141b47f50(BSTArrayHeapAllocator* storage);

// Allocates this buffer specialization and resets its cursor and state.
ManagedBufferCursor* FUN_140052470(ManagedBufferCursor* buffer, uint32_t bytes)
{
    buffer->storage.capacity = bytes;
    FUN_141b47f50(&buffer->storage);
    buffer->state = 0;
    buffer->cursor = buffer->storage.data;
    return buffer;
}
}   // namespace f4m_140052470

// @f4 0x1400524a0
namespace f4m_1400524a0 {
struct BSFixedStringCS { const char* data; };
extern void FUN_1401b2cf0(BSFixedStringCS* string);
class TESFullName {
public:
    TESFullName();
    virtual ~TESFullName();
    BSFixedStringCS fullName;
};

// src: RTTI for TESFullName; initializes its full-name string.
TESFullName::TESFullName()
{
    FUN_1401b2cf0(&fullName);
}
}   // namespace f4m_1400524a0

// @f4 0x1400524d0
namespace f4m_1400524d0 {
struct BGSMod_Template_Item;  // BGSMod::Template::Item
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator>
struct BGSMod_Template_ItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400524d0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSMod_Template_ItemPtrArray::FUN_1400524d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1400524d0

// @f4 0x140052570
namespace f4m_140052570 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

extern const void* DAT_142c4c208[];   // BGSMod::Template::Item vtable
extern const void* DAT_142c4bf38[];   // BaseFormComponent vtable

// Heap array member: data pointer and count.
struct ItemArray {
    void* data;       // 0x00
    uint32_t size;    // 0x08
};

void FUN_14004e630(ItemArray* array);   // ItemArray destructor
void FUN_141b427e0(void* text);         // string member destructor

// Object template item.  src: RTTI (BGSMod::Template::Item)
struct TemplateItem {
    const void* const* vtable;   // 0x00
    void* name;                  // 0x08
    ItemArray entries;           // 0x10
    void* unk20;                 // 0x20
    void* buffer;                // 0x28
    uint32_t unk30;              // 0x30
    bool bufferUsed;             // 0x34

    void FUN_140052570();
};

// Destructor body: frees the buffer, destroys the members, restores the base vtable.
void TemplateItem::FUN_140052570()
{
    vtable = DAT_142c4c208;
    void* memory = buffer;
    bufferUsed = false;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
    buffer = 0;
    FUN_14004e630(&entries);
    FUN_141b427e0(&name);
    vtable = DAT_142c4bf38;
}
}   // namespace f4m_140052570

// @f4 0x140052610
namespace f4m_140052610 {
struct BSFixedStringCS;
extern void FUN_141b427e0(BSFixedStringCS* string);
struct BSFixedStringCS {
    const char* data;
    ~BSFixedStringCS() { FUN_141b427e0(this); }
};
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BSFixedStringCS fullName;
};

// src: reasoned name; destroys the full-name storage and its base component.
void DestroyFullNameStorage(TESFullName* object)
{
    object->fullName.BSFixedStringCS::~BSFixedStringCS();
    object->BaseFormComponent::~BaseFormComponent();
}
}   // namespace f4m_140052610

// @f4 0x140052690
namespace f4m_140052690 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140052570(void* object);

void* FUN_140052690(void* object, unsigned int flags)
{
    FUN_140052570(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140052690

// @f4 0x1400526f0
namespace f4m_1400526f0 {
// BGSMod::Template::Items::`scalar deleting destructor'  // src: PDB 1.10.155

// BGSMod::Template::Items vftable  // src: RTTI
extern const unsigned char DAT_142c4c258[];
// BaseFormComponent vftable  // src: RTTI
extern const unsigned char DAT_142c4bf38[];
// MemoryManager::Instance cbuffer and init fence  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// BGSMod::Template::Items::ClearDataComponent  // src: PDB 1.10.155
extern void FUN_1400510c0(void* self);
// BSTArrayHeapAllocator::Deallocate  // src: PDB 1.10.155
extern void FUN_141b111f0(void* self);
// BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
extern void FUN_141b10fc0(void* self);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: PDB 1.10.155
extern void FUN_141b11250(void* self);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f450(unsigned char* buffer, unsigned* fence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern void FUN_141b0f2e0(unsigned char* buffer, void* block, bool release);

// Heap block and element count of BGSMod::Template::Items::ItemA.  // src: PDB 1.10.155
struct ItemAData {
    void* pBuffer;      // 0x00 (abs 0x08)
    uint32_t capacity;  // 0x08 (abs 0x10)
    uint32_t padding;   // 0x0c (abs 0x14)
    uint32_t iSize;     // 0x10 (abs 0x18)
};

// BGSMod::Template::Items  // src: PDB 1.10.155
struct TemplateItems {
    const unsigned char* vftable; // 0x00
    ItemAData ItemA;              // 0x08
};

TemplateItems* FUN_1400526f0(TemplateItems* self, int flags)
{
    self->vftable = DAT_142c4c258;
    FUN_1400510c0(self);
    if (self->ItemA.pBuffer != nullptr) {
        FUN_141b111f0(&self->ItemA);
        self->ItemA.iSize = 0;
    }
    FUN_141b10fc0((char*)&self->ItemA + 0x10);
    FUN_141b11250(&self->ItemA);
    self->vftable = DAT_142c4bf38;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1400526f0

// @f4 0x140052790
namespace f4m_140052790 {
extern "C" {
    void FUN_141b427e0(void* p);
    extern void* DAT_142c4bf38;
    extern int DAT_1438cce00;
    extern char DAT_1438cc980;
    void FUN_141b0f450(void* a, void* b);
    void FUN_141b0f2e0(void* a, void* b, int c);
}

struct Obj { void* vtbl; };

Obj* FUN_140052790(Obj* self, uint32_t b)
{
    FUN_141b427e0((char*)self + 8);
    self->vtbl = &DAT_142c4bf38;
    if (b & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140052790

// @f4 0x140052800
namespace f4m_140052800 {
struct BGSMod_Template_Item;  // BGSMod::Template::Item

// BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator>
struct BGSMod_Template_ItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140052800(BGSMod_Template_Item* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSMod_Template_ItemPtrArray::FUN_140052800(BGSMod_Template_Item* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSMod_Template_Item*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSMod_Template_Item**>(data)[index]) BGSMod_Template_Item*(item);
    }
    return index;
}
}   // namespace f4m_140052800

// @f4 0x140052860
namespace f4m_140052860 {
struct BGSMod_Template_Item;  // BGSMod::Template::Item

// BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator>
struct BGSMod_Template_ItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSMod_Template_ItemPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSMod_Template_Item*));
}
}   // namespace f4m_140052860

// @f4 0x1400528a0
namespace f4m_1400528a0 {
struct BGSMod_Template_Item;  // BGSMod::Template::Item

// BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator>
struct BGSMod_Template_ItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSMod_Template_ItemPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400528a0

// @f4 0x1400528d0
namespace f4m_1400528d0 {
// Does nothing (an empty override or callback).
void FUN_1400528d0()
{
}
}   // namespace f4m_1400528d0

// @f4 0x1400528e0
namespace f4m_1400528e0 {
// Does nothing (an empty override or callback).
void FUN_1400528e0()
{
}
}   // namespace f4m_1400528e0

// @f4 0x1400528f0
namespace f4m_1400528f0 {
extern void FUN_14004e6a0(void*);

struct S { char pad[0x34]; uint8_t f34; char rest[0x20]; };
struct D {
    char pad[0x18];
    uint64_t f18;
    uint16_t f20;
    uint16_t f22;
    uint16_t f24;
    uint8_t f26;
    uint8_t f27;
    uint8_t f28;
    uint8_t f29;
    uint8_t f2a;
};

D* FUN_1400528f0(S* self, D* dst)
{
    char* src = (char*)self + 0x10;
    dst->f28 = self->f34;
    dst->f18 = *(uint64_t*)(src + 0x18);
    dst->f20 = *(uint8_t*)(src + 0x22);
    dst->f22 = *(uint8_t*)(src + 0x23);
    dst->f24 = *(uint16_t*)(src + 0x20);
    dst->f26 = *(uint8_t*)(src + 0x25);
    dst->f27 = *(uint8_t*)(src + 0x26);
    dst->f2a = (*(uint8_t*)(src + 0x27) >> 1) & 1;
    dst->f29 = *(uint8_t*)(src + 0x27) & 1;
    FUN_14004e6a0(src);
    return dst;
}
}   // namespace f4m_1400528f0

// @f4 0x140052960
namespace f4m_140052960 {
// FUN_140052960: returns the constant 0x544a424f.
// src: reasoned â€” immediate-return shape.
int FUN_140052960(void* self) { return 0x544a424f; }
}   // namespace f4m_140052960

// @f4 0x140052970
namespace f4m_140052970 {
// An object holding a 16-bit field at offset 0x2B0.
struct Object140052970 {
    uint8_t unk000[0x2B0];
    uint16_t unk2B0;

    uint16_t FUN_140052970();
};

// Returns the 16-bit field at 0x2B0.
uint16_t Object140052970::FUN_140052970()
{
    return unk2B0;
}
}   // namespace f4m_140052970

// @f4 0x140052980
namespace f4m_140052980 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1401b2e10(void*);

void FUN_140052980(Object* apArg1)
{
    FUN_1401b2e10(&apArg1->m8);
}
}   // namespace f4m_140052980

// @f4 0x140052990
namespace f4m_140052990 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern "C" uint32_t FUN_1401b2eb0(void*);

void FUN_140052990(Object* apArg1)
{
    FUN_1401b2eb0(&apArg1->m8);
}
}   // namespace f4m_140052990

// @f4 0x1400529a0
namespace f4m_1400529a0 {
class BGSKeyword;

namespace BGSMod
{
namespace Template
{

class Item;

class Items
{
public:
    Item* At(unsigned int index) const { return pItemA[index]; }

    char pad00[8];
    Item** pItemA;
};

class Item
{
public:
    char pad00[0x20];
    Items* pParentTemplate;
    BGSKeyword** pNameKeywordA;
    unsigned short usParent;
    unsigned char cLevelMin;
    unsigned char cLevelMax;
    unsigned char cKeywords;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;

    Item* GetParentItem() const
    {
        return pParentTemplate && usParent != 0xffff ? pParentTemplate->At(usParent) : nullptr;
    }

    bool HasNameKeyword(BGSKeyword const* apKeyword) const;
};

}
}

// src: PC_PDB_2019 0x1400529a0
bool BGSMod::Template::Item::HasNameKeyword(BGSKeyword const* apKeyword) const
{
    bool found = false;

    // Q14: Keep the empty-list check separate from the loop bound.
    if (cKeywords != 0)
    {
        for (unsigned int index = 0; index < cKeywords && !found; ++index)
            found = pNameKeywordA[index] == apKeyword;
    }

    if (!found)
    {
        if (Item* parent = GetParentItem())
            found = parent->HasNameKeyword(apKeyword);
    }

    return found;
}
}   // namespace f4m_1400529a0

// @f4 0x140052a30
namespace f4m_140052a30 {
namespace BGSMod
{
    namespace Template
    {
        class Items;
    }
}

// src: RTTI and CommonLibF4, BGSMod::Template::Items::InitializeDataComponent, slot 2.
extern "C" void FUN_140052a30(BGSMod::Template::Items*)
{
}
}   // namespace f4m_140052a30

// @f4 0x140052a40
namespace f4m_140052a40 {
// src: reasoned; reads the pointer the object starts with.
void* FUN_140052a40(void* const* self)
{
    return self[0];
}
}   // namespace f4m_140052a40

// @f4 0x140052a50
namespace f4m_140052a50 {
struct Self140052a50 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; int f030; short f034; char f036;
    unsigned char value;
};

// src: reasoned - low bit of the byte at 0x37
bool FUN_140052a50(Self140052a50* self)
{
    if (self->value & 1)
        return true;
    return false;
}
}   // namespace f4m_140052a50

// @f4 0x140052a60
namespace f4m_140052a60 {
// src: reasoned; reads the 32-bit field at 8.
uint32_t FUN_140052a60(uint32_t const* self)
{
    return self[2];
}
}   // namespace f4m_140052a60

// @f4 0x140052a70
namespace f4m_140052a70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint16_t unk30;
};

unsigned int FUN_140052a70(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_140052a70

// @f4 0x140052a80
namespace f4m_140052a80 {
struct Record_140052a80
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char FUN_140052a80(const Record_140052a80* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 15);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_140052a80

// @f4 0x140052a90
namespace f4m_140052a90 {
// A cursor that remembers where it started.
struct Cursor140052a90 {
    void* current;
    void* unk08;
    void* saved;

    void FUN_140052a90();
};

// Saves the current position into the saved slot.
void Cursor140052a90::FUN_140052a90()
{
    saved = current;
}
}   // namespace f4m_140052a90

// @f4 0x140052aa0
namespace f4m_140052aa0 {
struct BGSMod_Template_Item;  // BGSMod::Template::Item
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator>
struct BGSMod_Template_ItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BGSMod_Template_ItemPtrArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, sizeof(BGSMod_Template_Item*));
}
}   // namespace f4m_140052aa0

// @f4 0x140052c50
namespace f4m_140052c50 {
extern "C" {
    void FUN_14015fd20(void* self);
    void FUN_14015fda0(void* self);
    extern void* DAT_142c4c2c8;
}

struct S { void* vtbl; char pad[0x28]; uint64_t ptr; uint32_t bits; };

S* FUN_140052c50(S* self)
{
    FUN_14015fd20(self);
    self->vtbl = &DAT_142c4c2c8;
    FUN_14015fda0(self);
    self->ptr = 0;
    self->bits = 0x7f7fffff;
    return self;
}
}   // namespace f4m_140052c50

// @f4 0x140052c90
namespace f4m_140052c90 {
uint64_t FUN_14015fe50();
uint64_t FUN_14015fd60(uint64_t);
class DispatchInterface140052c90_51 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142c4c2c8[];
extern __declspec(thread) uint8_t DAT_146a8c6f9;

uint64_t FUN_140052c90(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4c2c8);
    FUN_14015fe50();
    const uint8_t value481 = DAT_146a8c6f9;
    if (!(value481 != 0)) {
        const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        if (!(value541 == 0)) {
            const uint32_t value631 = *reinterpret_cast<const uint32_t*>(value541 + 0x10);
            if (!((static_cast<uint8_t>((value631 >> 14)) & 1) == 0)) {
                const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value541);
                reinterpret_cast<DispatchInterface140052c90_51*>(value541)->Invoke(1);
            }
        }
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = 0;
    return FUN_14015fd60(arg1);
}
}   // namespace f4m_140052c90

// @f4 0x140052d00
namespace f4m_140052d00 {
extern "C" {
    void FUN_14015fda0(void* self);
}

struct S { char pad[0x30]; uint64_t ptr; uint32_t bits; };

void FUN_140052d00(S* self)
{
    FUN_14015fda0(self);
    self->ptr = 0;
    self->bits = 0x7f7fffff;
}
}   // namespace f4m_140052d00

// @f4 0x140052d30
namespace f4m_140052d30 {
uint64_t FUN_14015fe50();
class DispatchInterface140052d30_47 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern __declspec(thread) uint8_t DAT_146a8c6f9;

void FUN_140052d30(uint64_t arg1)
{
    FUN_14015fe50();
    const uint8_t value381 = DAT_146a8c6f9;
    if (!(value381 != 0)) {
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        if (!(value441 == 0)) {
            const uint32_t value531 = *reinterpret_cast<const uint32_t*>(value441 + 0x10);
            if (!((static_cast<uint8_t>((value531 >> 14)) & 1) == 0)) {
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value441);
                reinterpret_cast<DispatchInterface140052d30_47*>(value441)->Invoke(1);
            }
        }
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = 0;
}
}   // namespace f4m_140052d30

// @f4 0x140052d90
namespace f4m_140052d90 {
// src: PC_PDB_2019 0x140052d90

class TESFile
{
public:
    bool GetChunkData(void* pData, unsigned int size); // 0x1401317f0
};

class BGSMaterialSwap;

// Base of a model component; the derived class adds the material swap below it.
class TESModel
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class BGSModelMaterialSwap : public TESModel
{
public:
    BGSMaterialSwap* pSwapForm; // 0x30
    float fColorRemappingIndex; // 0x38

    static void LoadModelMaterialSwapChunk(BGSModelMaterialSwap* apModel, TESFile* apFile);
};

// The file reader's per-thread current chunk marker.
extern __declspec(thread) unsigned int DAT_146a8c9c0;

void BGSModelMaterialSwap::LoadModelMaterialSwapChunk(BGSModelMaterialSwap* apModel, TESFile* apFile)
{
    unsigned int savedChunk[1];
    savedChunk[0] = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x62;

    if (apFile && apModel)
    {
        unsigned int uiid = 0;
        apFile->GetChunkData(&uiid, 4);
        apModel->pSwapForm = (BGSMaterialSwap*)uiid;
    }

    DAT_146a8c9c0 = savedChunk[0];
}
}   // namespace f4m_140052d90
