// src/f4staging/f4blk_140b20000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "TESForm.h"
#include "BSScrapArray.h"

// @f4 0x140b2d0d0
namespace f4m_140b2d0d0 {
// src: PC_PDB_2019 0x140b2d0d0 (BGSObjectInstanceExtra::ForEachModIndexData<lambda>, Game/Interface/Menus/ExamineMenu.cpp)
// Finds the mod-index chunk of the instance data buffer and hands each entry to the functor until it says stop.

// src: PC_PDB_2019 (BSDataBufferHeapAllocator)
struct BSDataBufferHeapAllocator
{
    char* pBuffer;          // 00
    uint32_t uiHeaderOffset;  // 08: the chunk headers start here
};

// One chunk header of a data buffer: bits 0-23 the chunk size, byte 3 the chunk type (0xff ends the list).
union BSDataBufferChunkHeader
{
    uint32_t uiValue;
    struct
    {
        unsigned char ucSize[3];
        unsigned char ucType;
    };
};

// src: PC_PDB_2019 (BSTDataBuffer<N, Allocator>): a block of up to N typed chunks, described by 4-byte headers
// (bits 0-23 size, bits 24-31 type; type 0xff ends the list).
template <unsigned int N, class Allocator>
class BSTDataBuffer : public Allocator
{
public:
    // The entries of the chunk of the given type (none when the buffer has no such chunk).
    template <class T>
    struct ChunkView
    {
        ChunkView(const T* apData, uint32_t auiCount) : pData(apData), uiCount(auiCount) {}

        const T* pData;
        uint32_t uiCount;
    };

    template <class T>
    ChunkView<T> GetChunk(unsigned char aucType) const
    {
        const BSDataBufferChunkHeader* pHeader;
        if (this->pBuffer && (pHeader = (const BSDataBufferChunkHeader*)(this->pBuffer + this->uiHeaderOffset)) != 0)
        {
            uint32_t uiOffset = 0;
            for (uint32_t i = 0; i < N; ++i, ++pHeader)
            {
                unsigned char ucType = pHeader->ucType;
                if (ucType == aucType)
                    return ChunkView<T>((const T*)(this->pBuffer + uiOffset), (pHeader->uiValue & 0xffffff) / sizeof(T));
                if (ucType == 0xff)
                    break;
                uiOffset += pHeader->uiValue & 0xffffff;
            }
        }
        return ChunkView<T>(0, 0);
    }
};

// src: PC_PDB_2019 (BGSMod::Attachment::Mod index data, 8 bytes)
struct ModIndexData
{
    uint32_t uiModFormID;   // 00
    uint32_t uiFlags;       // 04
};

// The ExamineMenu lambda: its operator() is FUN_140b28d90.
struct ExamineModFunctor140b2d0d0;
int FUN_140b28d90(const ExamineModFunctor140b2d0d0* functor, const ModIndexData* data);

struct ExamineModFunctor140b2d0d0
{
    int operator()(const ModIndexData* data) const { return FUN_140b28d90(this, data); }
};

// src: PC_PDB_2019 (BGSObjectInstanceExtra)
class BGSObjectInstanceExtra
{
public:
    template <class F>
    void ForEachModIndexData(const F& arFunctor) const;

    char unk00[0x18];
    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;   // 18
    unsigned short usItemIndex;                                    // 20
};

template <class F>
void BGSObjectInstanceExtra::ForEachModIndexData(const F& arFunctor) const
{
    if (pValues)
    {
        BSTDataBuffer<1, BSDataBufferHeapAllocator>::ChunkView<ModIndexData> mods = pValues->GetChunk<ModIndexData>(0);
        for (uint32_t i = 0; i < mods.uiCount; ++i)
        {
            if (!arFunctor(&mods.pData[i]))
                break;
        }
    }
}

template void BGSObjectInstanceExtra::ForEachModIndexData<ExamineModFunctor140b2d0d0>(const ExamineModFunctor140b2d0d0&) const;
}   // namespace f4m_140b2d0d0

// @f4 0x140b2d180
namespace f4m_140b2d180 {
struct RecordTable_140b2d180 {
    uint8_t* payload;    
    uint32_t length;     
    uint32_t unk0c;      
};

struct TableEntry_140b2d180 {
    uint32_t formId;     
    uint16_t unk04;      
    uint8_t flag;        
    uint8_t unk07;       
};

struct Record_140b2d180 {
    uint64_t unk00;      
    uint64_t unk08;      
    uint32_t flags;      
    uint32_t unk14;      
};

struct Result_140b2d180 {
    void* unk00;         
    void* unk08;         
    void* unk10;         
    void* unk18;         
    void* unk20;         
    void* unk28;         
    void* unk30;         
    void* unk38;         
    void* unk40;         
    void* unk48;         
    void* boundObject;   
};

struct FlagOwner_140b2d180 {
    uint8_t flag;        
};

struct Context_140b2d180 {
    FlagOwner_140b2d180* unk00;  
    void** unk08;                
};

struct TableOwner_140b2d180 {
    void* unk00;                     
    void* unk08;                     
    void* unk10;                     
    RecordTable_140b2d180* table;    
};

void* FUN_14003ca20(uint32_t formId);
Result_140b2d180* FUN_1402e8480(Record_140b2d180* record);
void FUN_140b2ddf0(void** local, void* bound);

void FUN_140b2d180(TableOwner_140b2d180* owner, Context_140b2d180** contextPtr)
{
    RecordTable_140b2d180* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_140b2d180* entries = 0;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_140b2d180*)(payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    count = 0;

scan:
    for (uint32_t index = 0; index < count; ++index)
    {
        TableEntry_140b2d180* entry = &entries[index];
        Record_140b2d180* record = (Record_140b2d180*)FUN_14003ca20(entry->formId);
        if (record == 0)
            continue;
        Context_140b2d180* context = *contextPtr;
        if (entry->flag != 0)
            continue;
        if (context->unk00->flag != 0 && ((uint8_t)(record->flags >> 7) & 1) != 0)
            continue;
        void** slot = context->unk08;
        Result_140b2d180* __restrict result = FUN_1402e8480(record);
        if (result == 0)
            continue;
        void* local = *slot;
        void* bound = result->boundObject;
        FUN_140b2ddf0(&local, bound);
    }
}
}   // namespace f4m_140b2d180

// @f4 0x140b2d280
namespace f4m_140b2d280 {
void* FUN_14003ca20(uint32_t formId);

struct RecordTable_140b2d280 {
    uint8_t* payload;   
    uint32_t length;    
    uint32_t unk0c;     
};

struct TableEntry_140b2d280 {
    uint32_t formId;    
    uint32_t unk04;     
};

struct TableOwner_140b2d280 {
    void* unk00;          
    void* unk08;          
    void* unk10;          
    RecordTable_140b2d280* table;   
};

int FUN_140b290b0(void* context, void* record, TableEntry_140b2d280* entry);

void FUN_140b2d280(void* object, void* contextPtr)
{
    TableOwner_140b2d280* owner = (TableOwner_140b2d280*)object;
    void** context = (void**)contextPtr;
    RecordTable_140b2d280* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_140b2d280* entries = 0;
    uint32_t index;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_140b2d280*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    for (index = 0; index < count; ++index)
    {
        TableEntry_140b2d280* entry = &entries[index];
        void* record = FUN_14003ca20(entry->formId);
        if (record != 0)
        {
            if (FUN_140b290b0(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace f4m_140b2d280

// @f4 0x140b2d350
namespace f4m_140b2d350 {
struct Record
{
    uint32_t id;
    uint8_t arg1;
    uint8_t arg2;
    uint8_t skip;
    uint8_t unk_07;
};

struct Header
{
    uint32_t word;
};

struct Settings
{
    uint8_t mode;
};

struct Handler
{
    Settings* settings;
    void* target;
};

struct Environment
{
    Handler* handler;
};

struct Item
{
    uint8_t unk_00[0x10];
    uint32_t flags;

    bool IsHidden() const { return ((flags >> 7) & 1) != 0; }
};

struct Stream
{
    uint8_t* data;
    uint32_t size;
};

struct Holder
{
    uint8_t unk_00[0x18];
    Stream* stream;
};

extern Item* FUN_14003ca20(uint32_t id);
extern int FUN_140b256e0(void* target, Item* item, uint8_t arg1, uint8_t arg2);

inline void Locate(const Stream* stream, Record*& records, uint32_t& count)
{
    uint8_t* data = stream->data;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + stream->size);
        if (header) {
            uint32_t offset = 0;
            for (uint32_t index = 0; index < 1; ++index) {
                uint8_t kind = reinterpret_cast<uint8_t*>(header)[3];
                if (kind == 0) {
                    records = reinterpret_cast<Record*>(data + offset);
                    count = (header->word >> 3) & 0x1fffff;
                    return;
                }
                if (kind == 0xff) {
                    break;
                }
                offset += header->word & 0xffffff;
                ++header;
            }
        }
    }
    records = 0;
    count = 0;
}

// Walks a packed table of records and applies each one to its item until one fails.
void FUN_140b2d350(Holder* holder, Environment* environment)
{
    Stream* stream = holder->stream;
    if (!stream) {
        return;
    }
    Record* records;
    uint32_t count;
    Locate(stream, records, count);
    for (uint32_t index = 0; index < count; ++index) {
        Item* item = FUN_14003ca20(records[index].id);
        if (!item) {
            continue;
        }
        Handler* handler = environment->handler;
        if (records[index].skip != 0) {
            continue;
        }
        if (handler->settings->mode != 0 && item->IsHidden()) {
            continue;
        }
        if (!FUN_140b256e0(handler->target, item, records[index].arg1, records[index].arg2)) {
            break;
        }
    }
}
}   // namespace f4m_140b2d350

// @f4 0x140b2d440
namespace f4m_140b2d440 {
class TESBoundObject;
struct ExaminePropertyVisitor;

// src: PC_PDB_2019 0x141b114b0
class BSScrapArrayAllocator {
public:
    void Deallocate();

    void* scrapHeap;
    uint8_t* data;
    uint32_t capacity;
};

void FUN_141b10d00(BSTArrayBase* array);
void FUN_141b10fc0(BSTArrayBase* array);
bool FUN_141b10d50(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator,
                  uint32_t capacity, uint32_t itemSize);

// src: reasoned names for the byte array and the callbacks that collect and visit mod priorities.
struct PriorityArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    PriorityArray() {
        allocator.scrapHeap = nullptr;
        allocator.data = nullptr;
        allocator.capacity = 0;
        FUN_141b10d00(&base);
        FUN_141b10d50(&base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&allocator), 32, 1);
    }

    void Clear() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void Add(uint8_t priority) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, 1);
        new (allocator.data + index) uint8_t(priority);
    }
};

struct CollectPriority {
    PriorityArray& priorities;
};

struct CollectModPriority {
    const bool& includeDisabled;
    const CollectPriority& collect;
};

struct CollectModIndex {
    const CollectModPriority& collect;
};

// src: PC_PDB_2019 0x140050bd0
namespace BGSMod {
class Container {
public:
    const void* properties;
    uint32_t propertyCount;
};

namespace Template {
class Item {
public:
    Item* GetParentItem() const;

    const TESBoundObject* object;
    const Item* parent;
    Container properties;
};
}

namespace Attachment {
class Mod;
}
}

// src: reasoned names for the form components and attachment data used during visitation.
struct TESFormLayout {
    void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    bool IsDeleted() const {
        return (formFlags & (1u << 7)) != 0;
    }
};

struct FullNameComponent {
    void* vtable;
    const char* name;
};

struct DescriptionComponent {
    void* vtable;
    const void* descriptionFile;
    uint32_t descriptionOffset;
};

struct ModelMaterialSwapComponent {
    void* vtable;
    const char* modelName;
    const void* modelTextures;
    const void* materialSwap;
    const void* textureRemaps;
    const void* modelData;
    const void* modelResources;
    const void* modelTags;
};

namespace BGSMod {
namespace Attachment {
class Mod {
public:
    TESFormLayout form;
    FullNameComponent fullName;
    DescriptionComponent description;
    ModelMaterialSwapComponent model;
    Container properties;
    const void* attachPoint;
    const void* attachParentSlots;
    uint32_t attachParentSlotCount;
    const void* targetKeywords;
    uint32_t targetKeywordCount;
    uint32_t includedModCount;
    uint32_t attachFlags;
    uint8_t maxRank;
    uint8_t priority;
};
}
}

// src: reasoned names for the packed mod index and its data-buffer directory.
struct ModIndex {
    uint32_t formID;
    uint8_t attachIndex;
    uint8_t rank;
    bool disabled;
    uint8_t flags;
};

struct DataBlock {
    uint32_t byteSize : 24;
    uint32_t type : 8;
};

struct ModDataBuffer {
    const uint8_t* data;
    uint32_t size;

};

struct BSExtraDataLayout {
    void* vtable;
    BSExtraDataLayout* next;
    uint16_t flags;
};

// src: PC_PDB_2019 0x140b2d440
class BGSObjectInstanceExtra : public BSExtraDataLayout {
public:
    const BGSMod::Template::Item* GetItem(const TESBoundObject& object) const;
    static BGSMod::Attachment::Mod* GetModFromID(uint32_t formID);

    void FUN_140b2d440(const ExaminePropertyVisitor& arFunctor, const TESBoundObject* apObject,
                      bool abInOpOrder) const;

    template <class Visitor>
    void ForEachModIndexData(const Visitor& visit) const;

    template <class Visitor>
    void ForEachMod(const Visitor& visit, bool activeOnly) const;

    const ModDataBuffer* pValues;
    uint16_t usItemIndex;
};

struct ExaminePropertyVisitor;

// src: reasoned names for the operation filter and the property visitation state.
enum PropertyFilter {
    kSet,
    kAdd,
    kMultiply,
    kAll
};

struct PropertyVisitor {
    const PropertyFilter& filter;
    bool& foundAdd;
    bool& foundMultiply;
    const ExaminePropertyVisitor& visitor;
    const BGSMod::Attachment::Mod*& currentMod;
    uint8_t& currentRank;
};

void FUN_140b2cb80(const BGSObjectInstanceExtra* instance, const CollectModIndex& collect);
void FUN_140b2dfb0(const BGSMod::Container* properties, const PropertyVisitor& visit);

// src: PC_PDB_2019 0x140b2d440
void BGSObjectInstanceExtra::FUN_140b2d440(const ExaminePropertyVisitor& arFunctor,
                                            const TESBoundObject* apObject, bool abInOpOrder) const {
    if (!this->pValues && this->usItemIndex == 0xffff) {
        return;
    }

    const BGSMod::Attachment::Mod* pcurrentmod = nullptr;
    bool bfoundadd = false;
    bool bfoundmul = false;
    PropertyFilter efilter = abInOpOrder ? kSet : kAll;
    uint8_t ccurrentrank = 1;
    PropertyVisitor propvisitor = {efilter, bfoundadd, bfoundmul, arFunctor, pcurrentmod, ccurrentrank};

    PriorityArray priorityA;
    priorityA.Add(0);
    if (abInOpOrder) {
        bool includeDisabled = true;
        const CollectPriority collect = {priorityA};
        const CollectModPriority collectMods = {includeDisabled, collect};
        const CollectModIndex visitMods = {collectMods};
        FUN_140b2cb80(this, visitMods);
    }

    for (uint32_t priorityIndex = 0; priorityIndex < priorityA.base.size;) {
        uint8_t cpri = priorityA.allocator.data[priorityIndex++];
        efilter = abInOpOrder ? kSet : kAll;
        uint32_t pass = 0;
        do {
            if (apObject && cpri == 0) {
                for (const BGSMod::Template::Item* item = this->GetItem(*apObject); item;
                     item = item->GetParentItem()) {
                    FUN_140b2dfb0(&item->properties, propvisitor);
                }
            }

            ForEachMod([&abInOpOrder, &cpri, &pcurrentmod, &ccurrentrank, &propvisitor](
                                   const BGSMod::Attachment::Mod* mod, uint8_t rank) {
                if (!abInOpOrder || mod->priority == cpri) {
                    pcurrentmod = mod;
                    ccurrentrank = rank;
                    FUN_140b2dfb0(&mod->properties, propvisitor);
                    pcurrentmod = nullptr;
                    ccurrentrank = 1;
                }
            }, false);

            if (!abInOpOrder) {
                break;
            }
            ++pass;
            if (pass == 1) {
                if (!bfoundadd) {
                    pass = 2;
                } else {
                    efilter = kAdd;
                    continue;
                }
            }
            if (pass == 2) {
                if (!bfoundmul) {
                    break;
                }
                efilter = kMultiply;
            }
        } while (pass < 3);
    }
    priorityA.Clear();
    FUN_141b10fc0(&priorityA.base);
}

// src: reasoned names for the mod index traversal and its enabled-mod filter.
template <class Visitor>
void BGSObjectInstanceExtra::ForEachModIndexData(const Visitor& visit) const {
    if (!pValues) {
        return;
    }
    const uint8_t* data = pValues->data;
    if (!data) {
        return;
    }
    const DataBlock* block = reinterpret_cast<const DataBlock*>(data + pValues->size);
    if (!block) {
        return;
    }

    uint32_t offset = 0;
    uint32_t blockIndex = 0;
    do {
        const uint8_t type = static_cast<uint8_t>(block->type);
        if (type == 0) {
            const ModIndex* entries = reinterpret_cast<const ModIndex*>(data + offset);
            uint32_t count = block->byteSize / sizeof(ModIndex);
            for (uint32_t index = 0; index < count; ++index) {
                visit(entries[index]);
            }
            return;
        }
        if (type == 0xff) {
            return;
        }
        ++blockIndex;
        offset += (block++)->byteSize;
    } while (blockIndex < 1);
}

template <class Visitor>
void BGSObjectInstanceExtra::ForEachMod(const Visitor& visit, bool activeOnly) const {
    const auto visitIndex = [&activeOnly, &visit](const ModIndex& entry) {
        BGSMod::Attachment::Mod* mod = BGSObjectInstanceExtra::GetModFromID(entry.formID);
        if (mod && !entry.disabled && (!activeOnly || !mod->form.IsDeleted())) {
            visit(mod, entry.rank);
        }
    };
    ForEachModIndexData([&visitIndex](const ModIndex& entry) { visitIndex(entry); });
}
}   // namespace f4m_140b2d440

// @f4 0x140b2d7d0
namespace f4m_140b2d7d0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b2d7d0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class BGSComponent;

// src: PC_PDB_2019 0x140344ce0
class TESObjectMISC {
public:
    uint8_t GetDisplayIndex(BGSComponent* component);
};

// A form and the value paired with it.
struct Unknown140b2d7d0Pair {
    TESForm* form;
    uint32_t value;
};

// A position in a BSTArray.
template <class T>
class Unknown140b2d7d0Iterator {
public:
    explicit Unknown140b2d7d0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140b2d7d0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140b2d7d0Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray on the heap allocator.
template <class T>
class Unknown140b2d7d0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140b2d7d0Iterator<T> begin() const
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return Unknown140b2d7d0Iterator<T>(first);
    }
    Unknown140b2d7d0Iterator<T> end() const
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return Unknown140b2d7d0Iterator<T>(last);
    }
};

// A component and its display index.
struct Unknown140b2d7d0Entry {
    BGSComponent* component;
    uint8_t displayIndex;
};


// Collects the components of a pair list with their display indices.
struct Unknown140b2d7d0Builder {
    mutable Unknown140b2d7d0Array<Unknown140b2d7d0Entry> components;
    TESObjectMISC* item;
    mutable uint32_t changed;
};

// BGSTypedFormValuePair::ForEachPair<ExamineMenu::ComponentBuilderFunctor>  src: PC_PDB_2019 0x140b2d7d0
// Calls the functor on every pair of the list: adds each component with its display index.
void FUN_140b2d7d0(const Unknown140b2d7d0Builder& func, const Unknown140b2d7d0Array<Unknown140b2d7d0Pair>* pairs)
{
    if (pairs) {
        for (auto& pair : *pairs) {
            TESForm* form = pair.form;
            if (form->cFormType == 8) {
                BGSComponent* component = reinterpret_cast<BGSComponent*>(form);
                uint8_t displayIndex = func.item->GetDisplayIndex(component);
                Unknown140b2d7d0Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &func.components;
                uint32_t index = func.components.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), func.components.capacity, sizeof(Unknown140b2d7d0Entry));
                functor.vtable = DAT_142c496c8;
                if (index != (uint32_t)-1) {
                    Unknown140b2d7d0Entry* slot = static_cast<Unknown140b2d7d0Entry*>(func.components.data) + index;
                    if (slot) {
                        slot->component = component;
                        slot->displayIndex = displayIndex;
                    }
                }
                if (!func.changed) {
                    func.changed = 1;
                }
            }
        }
    }
}
}   // namespace f4m_140b2d7d0

// @f4 0x140b2d8d0
namespace f4m_140b2d8d0 {
struct Entry
{
    void* value;
    uint8_t unknown008[8];
};

struct EntryArray
{
    Entry* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct Container
{
    void* object;
};

extern "C" void FUN_140beb060(void* object, void* value);

void FUN_140b2d8d0(Container* container, const EntryArray* entries)
{
    if (entries)
    {
        Entry* begin = entries->count == 0 ? 0 : entries->data;
        Entry* end = entries->count == 0 ? 0 : entries->data + entries->count;
        for (Entry* entry = begin; entry != end; ++entry)
            FUN_140beb060(container->object, entry->value);
    }
}
}   // namespace f4m_140b2d8d0

// @f4 0x140b2d930
namespace f4m_140b2d930 {
extern "C" int FUN_140b25f50(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void FUN_140b2d930(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_140b25f50(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140b2d930

// @f4 0x140b2d9a0
namespace f4m_140b2d9a0 {
extern "C" int FUN_140b22850(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void FUN_140b2d9a0(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_140b22850(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140b2d9a0

// @f4 0x140b2da10
namespace f4m_140b2da10 {
extern "C" int FUN_140b264c0(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void FUN_140b2da10(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_140b264c0(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140b2da10

// @f4 0x140b2da80
namespace f4m_140b2da80 {
extern "C" int FUN_140b266d0(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void FUN_140b2da80(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_140b266d0(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140b2da80

// @f4 0x140b2daf0
namespace f4m_140b2daf0 {
extern "C" int FUN_140b25290(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void FUN_140b2daf0(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_140b25290(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140b2daf0

// @f4 0x140b2db60
namespace f4m_140b2db60 {
extern "C" int FUN_140b26070(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void FUN_140b2db60(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_140b26070(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140b2db60

// @f4 0x140b2dbd0
namespace f4m_140b2dbd0 {
class Unknown140b2dbd0Key;

// A key and how many of it.
struct Unknown140b2dbd0Entry {
    Unknown140b2dbd0Entry(Unknown140b2dbd0Key* key, uint32_t count) : key(key), count(count) {}

    Unknown140b2dbd0Key* key;
    uint32_t count;
};

// A position in an array of entries.
struct Unknown140b2dbd0Iterator {
    explicit Unknown140b2dbd0Iterator(Unknown140b2dbd0Entry* item) : item(item) {}
    Unknown140b2dbd0Entry*& Get() { return item; }
    Unknown140b2dbd0Entry& operator*() const { return *item; }
    Unknown140b2dbd0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140b2dbd0Iterator& other) const { return item != other.item; }

    Unknown140b2dbd0Entry* item;
};

// A BSTArray<Unknown140b2dbd0Entry> on the heap allocator.
struct Unknown140b2dbd0Array {
    Unknown140b2dbd0Iterator begin() const
    {
        Unknown140b2dbd0Entry* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown140b2dbd0Entry*>(allocator.data);
        }
        return Unknown140b2dbd0Iterator(first);
    }
    Unknown140b2dbd0Iterator end() const
    {
        Unknown140b2dbd0Entry* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140b2dbd0Entry*>(allocator.data) + base.size;
        }
        return Unknown140b2dbd0Iterator(last);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140b2dbd0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray<Unknown140b2dbd0Entry>.
struct Unknown140b2dbd0ScrapArray {
    Unknown140b2dbd0Entry* Data() const { return static_cast<Unknown140b2dbd0Entry*>(allocator.data); }
    Unknown140b2dbd0Iterator begin() const
    {
        Unknown140b2dbd0Entry* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return Unknown140b2dbd0Iterator(first);
    }
    Unknown140b2dbd0Iterator end() const
    {
        Unknown140b2dbd0Entry* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown140b2dbd0Iterator(last);
    }

    void Push(Unknown140b2dbd0Key* key, uint32_t count)
    {
        Unknown140b2dbd0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown140b2dbd0Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown140b2dbd0Entry(key, count);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Holds the totals.
struct Unknown140b2dbd0Totals {
    Unknown140b2dbd0ScrapArray* entries;
};

struct Unknown140b2dbd0 {
    void FUN_140b2dbd0(const Unknown140b2dbd0Array* source);

    Unknown140b2dbd0Totals* totals;
};

// Adds every entry of source with a key and a non-zero count to the totals: to the key's total, or as a new entry
// when the key has none yet.
void Unknown140b2dbd0::FUN_140b2dbd0(const Unknown140b2dbd0Array* source)
{
    if (source) {
        for (auto& entry : *source) {
            Unknown140b2dbd0Key* key = entry.key;
            uint32_t count = entry.count;
            Unknown140b2dbd0Totals* totals = this->totals;
            if (key && count) {
                bool add = true;
                for (auto& total : *totals->entries) {
                    if (total.key == key) {
                        total.count += count;
                        add = false;
                    }
                }
                if (add) {
                    totals->entries->Push(key, count);
                }
            }
        }
    }
}
}   // namespace f4m_140b2dbd0

// @f4 0x140b2dd80
namespace f4m_140b2dd80 {
extern "C" int FUN_140b23d50(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void FUN_140b2dd80(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_140b23d50(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140b2dd80

// @f4 0x140b2ddf0
namespace f4m_140b2ddf0 {
class Unknown140b2ddf0Key;

// A key and how many of it.
struct Unknown140b2ddf0Entry {
    Unknown140b2ddf0Entry(Unknown140b2ddf0Key* key, uint32_t count) : key(key), count(count) {}

    Unknown140b2ddf0Key* key;
    uint32_t count;
};

// A position in an array of entries.
struct Unknown140b2ddf0Iterator {
    explicit Unknown140b2ddf0Iterator(Unknown140b2ddf0Entry* item) : item(item) {}
    Unknown140b2ddf0Entry*& Get() { return item; }
    Unknown140b2ddf0Entry& operator*() const { return *item; }
    Unknown140b2ddf0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140b2ddf0Iterator& other) const { return item != other.item; }

    Unknown140b2ddf0Entry* item;
};

// A BSTArray<Unknown140b2ddf0Entry> on the heap allocator.
struct Unknown140b2ddf0Array {
    Unknown140b2ddf0Iterator begin() const
    {
        Unknown140b2ddf0Entry* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown140b2ddf0Entry*>(allocator.data);
        }
        return Unknown140b2ddf0Iterator(first);
    }
    Unknown140b2ddf0Iterator end() const
    {
        Unknown140b2ddf0Entry* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140b2ddf0Entry*>(allocator.data) + base.size;
        }
        return Unknown140b2ddf0Iterator(last);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140b2ddf0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray<Unknown140b2ddf0Entry>.
struct Unknown140b2ddf0ScrapArray {
    Unknown140b2ddf0Entry* Data() const { return static_cast<Unknown140b2ddf0Entry*>(allocator.data); }
    Unknown140b2ddf0Iterator begin() const
    {
        Unknown140b2ddf0Entry* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return Unknown140b2ddf0Iterator(first);
    }
    Unknown140b2ddf0Iterator end() const
    {
        Unknown140b2ddf0Entry* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown140b2ddf0Iterator(last);
    }

    void Push(Unknown140b2ddf0Key* key, uint32_t count)
    {
        Unknown140b2ddf0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown140b2ddf0Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown140b2ddf0Entry(key, count);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Holds the totals.
struct Unknown140b2ddf0Totals {
    Unknown140b2ddf0ScrapArray* entries;
};

struct Unknown140b2ddf0 {
    void FUN_140b2ddf0(const Unknown140b2ddf0Array* source);

    Unknown140b2ddf0Totals* totals;
};

// Adds every entry of source with a key and a non-zero count to the totals: to the key's total, or as a new entry
// when the key has none yet.
void Unknown140b2ddf0::FUN_140b2ddf0(const Unknown140b2ddf0Array* source)
{
    if (source) {
        for (auto& entry : *source) {
            Unknown140b2ddf0Key* key = entry.key;
            uint32_t count = entry.count;
            Unknown140b2ddf0Totals* totals = this->totals;
            if (key && count) {
                bool add = true;
                for (auto& total : *totals->entries) {
                    if (total.key == key) {
                        total.count += count;
                        add = false;
                    }
                }
                if (add) {
                    totals->entries->Push(key, count);
                }
            }
        }
    }
}
}   // namespace f4m_140b2ddf0

// @f4 0x140b2df40
namespace f4m_140b2df40 {
extern "C" int FUN_140b27840(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void FUN_140b2df40(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_140b27840(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140b2df40

// @f4 0x140b2dfb0
namespace f4m_140b2dfb0 {
// addr: 0x140b2dfb0
// src: reasoned, PC_PDB_2019 0x140b2dfb0
// BGSMod::Container::ForEachPropertyMod, instantiated for an examine-menu lambda


namespace BSContainer
{
    enum ForEachResult_140b2dfb0
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSDataBufferHeapAllocator;

template <int N, class Allocator>
class BSTDataBuffer_140b2dfb0
{
public:
    void* data;             // 0x00
    uint32_t uiCapacity;    // 0x08
    uint32_t uiUnknown;     // 0x0c
};

namespace BGSMod
{
    namespace Property
    {
        class Mod_140b2dfb0
        {
        public:
            uint64_t uiData0;       // 0x00
            uint32_t uiTarget : 11; // 0x08
            uint32_t uiType : 2;
            uint32_t uiRest : 19;
            uint32_t uiData1;       // 0x0c
        };
    }

    struct ChunkHeader_140b2dfb0
    {
        uint32_t uiSize : 24;
        uint32_t ucType : 8;
    };
}

BSContainer::ForEachResult_140b2dfb0 FUN_140b26c30(void* apOwner, void* apItem, const BGSMod::Property::Mod_140b2dfb0& arMod, bool abFlag);

namespace BGSMod
{
    class ExamineModFunctor_140b2dfb0
    {
    public:
        const uint32_t* pFilter;    // 0x00
        bool* pbFoundFirst;         // 0x08
        bool* pbFoundSecond;        // 0x10
        void* pOwner;               // 0x18
        void** ppItem;              // 0x20
        const bool* pbFlag;         // 0x28

        BSContainer::ForEachResult_140b2dfb0 operator()(const Property::Mod_140b2dfb0& arMod) const
        {
            BSContainer::ForEachResult_140b2dfb0 eResult = BSContainer::kContinue;
            if (*pFilter != 3)
            {
                if (arMod.uiType == 1)
                    *pbFoundFirst = true;
                else if (arMod.uiType == 2)
                    *pbFoundSecond = true;
            }
            if (*pFilter == 3 || arMod.uiType == *pFilter)
                eResult = FUN_140b26c30(pOwner, *ppItem, arMod, *pbFlag);
            return eResult;
        }
    };

    class Container : public BSTDataBuffer_140b2dfb0<2, BSDataBufferHeapAllocator>
    {
    public:
        BSContainer::ForEachResult_140b2dfb0 FUN_140b2dfb0(const ExamineModFunctor_140b2dfb0& arFunctor) const;

        void GetChunk(uint32_t auiType, const void*& arpData, uint32_t& auiCount) const
        {
            if (data)
            {
                const char* pData = static_cast<const char*>(data);
                const ChunkHeader_140b2dfb0* pHeader = reinterpret_cast<const ChunkHeader_140b2dfb0*>(pData + uiCapacity);
                if (pHeader)
                {
                    uint32_t uiOffset = 0;
                    for (uint32_t i = 0; i < 2; ++i)
                    {
                        if (pHeader->ucType == auiType)
                        {
                            arpData = pData + uiOffset;
                            auiCount = (*reinterpret_cast<const uint32_t*>(pHeader) >> 4) & 0xFFFFF;
                            return;
                        }
                        if (pHeader->ucType == 0xFF)
                            break;
                        uiOffset += pHeader->uiSize;
                        ++pHeader;
                    }
                }
            }
            arpData = 0;
            auiCount = 0;
        }
    };
}

BSContainer::ForEachResult_140b2dfb0 BGSMod::Container::FUN_140b2dfb0(const ExamineModFunctor_140b2dfb0& arFunctor) const
{
    const void* pData;
    uint32_t uiModCount;
    GetChunk(1, pData, uiModCount);
    const Property::Mod_140b2dfb0* pMods = static_cast<const Property::Mod_140b2dfb0*>(pData);
    BSContainer::ForEachResult_140b2dfb0 eResult = BSContainer::kContinue;
    for (uint32_t i = 0; eResult == BSContainer::kContinue && i < uiModCount; ++i)
        eResult = arFunctor(pMods[i]);
    return eResult;
}
}   // namespace f4m_140b2dfb0
