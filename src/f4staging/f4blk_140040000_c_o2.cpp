// src/f4staging/f4blk_140040000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14004c2a0
namespace f4m_14004c2a0 {
class BSScrapArrayAllocator;
template <class T, class Allocator> class BSTArray;
typedef BSTArray<void*, BSScrapArrayAllocator> ScrapPointerArray;

uint32_t FUN_14004c8a0(ScrapPointerArray* entries, void* const& entry);

// src: the shared callee searches the scrap array and appends only missing pointers.
int CollectUniquePointer_14004c2a0(ScrapPointerArray* const& entries, void* entry)
{
    if (entry)
        FUN_14004c8a0(entries, entry);
    return 1;
}
}   // namespace f4m_14004c2a0

// @f4 0x14004c530
namespace f4m_14004c530 {
class BSScrapArrayAllocator;
template <class T, class Allocator> class BSTArray;
typedef BSTArray<void*, BSScrapArrayAllocator> ScrapPointerArray;

uint32_t FUN_14004c8a0(ScrapPointerArray* entries, void* const& entry);

// src: the shared callee searches the scrap array and appends only missing pointers.
int CollectUniquePointer_14004c530(ScrapPointerArray* const& entries, void* entry)
{
    if (entry)
        FUN_14004c8a0(entries, entry);
    return 1;
}
}   // namespace f4m_14004c530

// @f4 0x14004c570
namespace f4m_14004c570 {
class BSScrapArrayAllocator;
template <class T, class Allocator> class BSTArray;
typedef BSTArray<void*, BSScrapArrayAllocator> ScrapPointerArray;

bool FUN_14004d890(ScrapPointerArray* entries, void* const& entry);

// src: the callee searches for the pointer and shifts subsequent elements down.
int RemovePointerFromCollection(ScrapPointerArray* const& entries, void* entry)
{
    FUN_14004d890(entries, entry);
    return 1;
}
}   // namespace f4m_14004c570

// @f4 0x14004c5b0
namespace f4m_14004c5b0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14004c5b0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14004c5b0

// @f4 0x14004c630
namespace f4m_14004c630 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14004c630(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14004c630

// @f4 0x14004c6c0
namespace f4m_14004c6c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14004c6c0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14004c6c0

// @f4 0x14004c710
namespace f4m_14004c710 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14004c710(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14004c710

// @f4 0x14004c790
namespace f4m_14004c790 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_14004c790(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14004c790

// @f4 0x14004c7b0
namespace f4m_14004c7b0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14004c7b0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14004c7b0

// @f4 0x14004c8a0
namespace f4m_14004c8a0 {
class ScrapHeap;

struct BSScrapArrayOfPointers_14004c8a0 {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void** Items() { return static_cast<void**>(allocator.data); }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (Items()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    uint32_t Push(void* const& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF) {
            new (&Items()[index]) void*(item);
        }
        return index;
    }

    uint32_t AddUnique(void* const& item);
};

// Returns the index of the item, appending it when the array does not hold it yet.
uint32_t BSScrapArrayOfPointers_14004c8a0::AddUnique(void* const& item)
{
    uint32_t index = Find(item);
    if (index == 0xFFFFFFFF) {
        index = Push(item);
    }
    return index;
}
}   // namespace f4m_14004c8a0

// @f4 0x14004c950
namespace f4m_14004c950 {
// src: PC_PDB_2019 0x14004c950
// Shared/FormComponents/BGSMod_Container.cpp

class BGSKeyword;

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T, class U>
bool operator==(BSTTuple<T, U> const& lhs, BSTTuple<T, U> const& rhs)
{
    return lhs.first == rhs.first && lhs.second == rhs.second;
}

class BSScrapArrayAllocator
{
public:
    virtual void* Allocate(uint32_t count, uint32_t itemSize);
    virtual void Deallocate();

    void* data;             // 0x08
    uint32_t capacity;      // 0x10
};

template <class T, class Allocator>
class BSTArray
{
public:
    Allocator allocator;    // 0x00
    BSTArrayBase base;      // after the allocator
};


typedef BSTTuple<BGSKeyword const*, unsigned int> KeywordIndexPair;
typedef BSTArray<KeywordIndexPair, BSScrapArrayAllocator> KeywordIndexArray;

template <class T, class Allocator>
uint32_t FindIndex(BSTArray<T, Allocator> const& arArray, T const& arValue)
{
    uint32_t index = uint32_t(-1);
    for (uint32_t i = 0; i < arArray.base.size && index == uint32_t(-1); ++i)
    {
        if (static_cast<T*>(arArray.allocator.data)[i] == arValue)
            index = i;
    }
    return index;
}

template <class T, class Allocator>
uint32_t AppendValue(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    BSTArrayAllocatorFunctor<Allocator> allocator(&arArray.allocator);
    uint32_t index = arArray.base.AddUninitialized(allocator, arArray.allocator.capacity, sizeof(T));
    if (index != uint32_t(-1))
    {
        T* pEntry = static_cast<T*>(arArray.allocator.data) + index;
        if (pEntry)
        {
            pEntry->first = arValue.first;
            pEntry->second = arValue.second;
        }
    }
    return index;
}

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    uint32_t index = FindIndex(arArray, arValue);
    if (index == uint32_t(-1))
        index = AppendValue(arArray, arValue);
    return index;
}
template unsigned int AddUnique<KeywordIndexPair, BSScrapArrayAllocator>(KeywordIndexArray& arArray, KeywordIndexPair const& arValue);
}   // namespace f4m_14004c950

// @f4 0x14004caf0
namespace f4m_14004caf0 {
struct SearchEntry
{
    void* value;
    uint32_t key;
    uint8_t unknown00c[0x4];
};

struct SearchArray
{
    uint8_t unknown000[0x8];
    SearchEntry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
    uint32_t key;
};

int FUN_14004caf0(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].value == target->value &&
            object->entries[startIndex].key == target->key)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_14004caf0

// @f4 0x14004cb50
namespace f4m_14004cb50 {
// Key of 16 bytes: a pointer-sized id and a 32-bit sub id.
struct EntryKey
{
    uint64_t id;
    uint32_t subId;
};

// Array of keys with the count at 0x18.
struct EntryKeyList
{
    void* unk00;
    EntryKey* entries;  // 0x08
    uint8_t unk10[8];
    uint32_t count;     // 0x18
};

// Returns the index of the entry equal to key, or 0xffffffff.
uint32_t FUN_14004cb50(EntryKeyList* list, const EntryKey* key)
{
    uint32_t found = (uint32_t)-1;
    for (uint32_t i = 0; i < list->count && found == (uint32_t)-1; ++i) {
        if (list->entries[i].id == key->id && list->entries[i].subId == key->subId)
            found = i;
    }
    return found;
}
}   // namespace f4m_14004cb50

// @f4 0x14004cbb0
namespace f4m_14004cbb0 {
// addr: 0x14004cbb0
// src: reasoned, PC_PDB_2019 0x14004cbb0
// BGSMod::Container::ForEachAttachment, instantiated for the attachment saving functor

namespace BSContainer
{
    enum ForEachResult_14004cbb0
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSStreamer
{
    struct ScrapStreamer_14004cbb0
    {
        char pad00[0x10];
        uint8_t* pCursor;   // 0x10

    };
}

namespace BGSMod
{
    struct AttachmentForm_14004cbb0
    {
        char pad00[0x14];
        uint32_t uiFormID;   // 0x14
    };

    struct Attachment_14004cbb0
    {
        AttachmentForm_14004cbb0* pMod;   // 0x00
        uint8_t ucIndex;                  // 0x08
        uint8_t bFlag0 : 1;               // 0x09
        uint8_t bFlag1 : 1;
    };

    class SaveAttachmentFunctor_14004cbb0
    {
    public:
        BSStreamer::ScrapStreamer_14004cbb0* pStreamer;   // 0x00

        BSContainer::ForEachResult_14004cbb0 operator()(const Attachment_14004cbb0& arAttachment) const
        {
            BSStreamer::ScrapStreamer_14004cbb0& rStreamer = *pStreamer;
            if (arAttachment.pMod)
            {
                uint32_t uiFormID = arAttachment.pMod->uiFormID;
                const uint8_t* pBytes = (const uint8_t*)&uiFormID;
                *rStreamer.pCursor++ = pBytes[0];
                *rStreamer.pCursor++ = pBytes[1];
                *rStreamer.pCursor++ = pBytes[2];
                *rStreamer.pCursor++ = pBytes[3];
                *rStreamer.pCursor++ = arAttachment.ucIndex;
                *rStreamer.pCursor++ = arAttachment.bFlag0;
                *rStreamer.pCursor++ = arAttachment.bFlag1;
            }
            return BSContainer::kContinue;
        }
    };

    struct ChunkHeader_14004cbb0
    {
        uint32_t uiSize : 24;
        uint32_t ucType : 8;
    };

    class Container_14004cbb0
    {
    public:
        void* data;             // 0x00
        uint32_t uiCapacity;    // 0x08
        uint32_t uiUnknown;     // 0x0c

        BSContainer::ForEachResult_14004cbb0 FUN_14004cbb0(const SaveAttachmentFunctor_14004cbb0& arFunctor) const;

        void GetChunk(uint32_t auiType, const void*& arpData, uint32_t& auiCount) const
        {
            if (data)
            {
                const char* pData = static_cast<const char*>(data);
                const ChunkHeader_14004cbb0* pHeader = reinterpret_cast<const ChunkHeader_14004cbb0*>(pData + uiCapacity);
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

BSContainer::ForEachResult_14004cbb0 BGSMod::Container_14004cbb0::FUN_14004cbb0(const SaveAttachmentFunctor_14004cbb0& arFunctor) const
{
    const void* pData;
    uint32_t uiCount;
    GetChunk(0, pData, uiCount);
    const Attachment_14004cbb0* pAttachments = static_cast<const Attachment_14004cbb0*>(pData);
    BSContainer::ForEachResult_14004cbb0 eResult = BSContainer::kContinue;
    for (uint32_t i = 0; eResult == BSContainer::kContinue && i < uiCount; ++i)
        eResult = arFunctor(pAttachments[i]);
    return eResult;
}
}   // namespace f4m_14004cbb0

// @f4 0x14004ccc0
namespace f4m_14004ccc0 {
namespace BSContainer {
enum ForEachResult {
    kAbort = 0,
    kContinue = 1
};
} // namespace BSContainer

class TESFile;

class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int32_t aiIndex);
    static void AddCompileIndex(uint32_t& aruiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

namespace BGSMod {

namespace Attachment {
class Mod : public TESForm {
public:
    virtual ~Mod();
};
} // namespace Attachment

class Container {
public:
    struct AttachmentEntry {
        union {
            uint32_t uiFormID;
            Attachment::Mod* pMod;
        };
        uint64_t f08;
    };

    struct BlockHeader {
        uint32_t uiSize : 24;
        uint32_t uiType : 8;
    };

    struct InitFunctor {
        TESForm** ppOwner;

        BSContainer::ForEachResult operator()(AttachmentEntry& arEntry) const {
            TESForm* pOwner = *ppOwner;
            uint32_t uiFormID = arEntry.uiFormID;
            if (uiFormID != 0 && pOwner != 0) {
                TESFile* pFile = pOwner->GetFile(-1);
                TESForm::AddCompileIndex(uiFormID, pFile);
                TESForm* pForm = TESForm::GetFormByNumericID(uiFormID);
                Attachment::Mod* pMod = dynamic_cast<Attachment::Mod*>(pForm);
                arEntry.pMod = pMod;
                if (!pMod) {
                    arEntry.pMod = 0;
                }
            }
            return BSContainer::kContinue;
        }
    };

    BlockHeader* GetHeaders() const {
        if (pBuffer) {
            return reinterpret_cast<BlockHeader*>(pBuffer + uiBufferSize);
        }
        return 0;
    }

    void GetData(uint8_t aucType, AttachmentEntry*& arpData, uint32_t& aruiCount) const {
        BlockHeader* pHeader = GetHeaders();
        if (pHeader) {
            uint32_t uiOffset = 0;
            for (uint32_t i = 0; i < 2; ++i) {
                uint8_t ucType = static_cast<uint8_t>(pHeader->uiType);
                if (ucType == aucType) {
                    arpData = reinterpret_cast<AttachmentEntry*>(pBuffer + uiOffset);
                    aruiCount = pHeader->uiSize / sizeof(AttachmentEntry);
                    return;
                }
                if (ucType == 0xff) {
                    break;
                }
                uiOffset += pHeader->uiSize;
                ++pHeader;
            }
        }
        arpData = 0;
        aruiCount = 0;
    }

    // src: PC_PDB_2019 0x14004ccc0
    template <class Functor>
    BSContainer::ForEachResult ForEachAttachment(const Functor& arFunctor);

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
};

// src: PC_PDB_2019 0x14004ccc0
template <>
BSContainer::ForEachResult Container::ForEachAttachment<Container::InitFunctor>(const InitFunctor& arFunctor) {
    AttachmentEntry* pData;
    uint32_t uiCount;
    GetData(0, pData, uiCount);

    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    uint32_t i = 0;
    do {
        if (i >= uiCount) {
            break;
        }
        eResult = arFunctor(pData[i]);
        ++i;
    } while (eResult == BSContainer::kContinue);
    return eResult;
}

} // namespace BGSMod
}   // namespace f4m_14004ccc0

// @f4 0x14004cdd0
namespace f4m_14004cdd0 {
// addr: 0x14004cdd0
// src: PC_PDB_2019 0x14004cdd0
// src: reasoned from the function's data layout
// BGSMod::Container::ForEachAttachment<<lambda_505f0c714c41c2990f633f19743ce878> >
// Shared/FormComponents/BGSMod_Container.cpp

enum ForEachResult_14004cdd0
{
    kStop_14004cdd0 = 0,
    kContinue_14004cdd0 = 1
};

// One attachment slot in the container's packed data.
struct Instance_14004cdd0
{
    void* pMod;
    uint64_t unk08;
};

struct Container_14004cdd0
{
    const uint8_t* data;
    uint32_t chunkOffset;
    uint32_t unk0C;
};

// The lambda captures a cursor into a slot array by reference.
struct Functor_14004cdd0
{
    Instance_14004cdd0** ppCursor;
};

ForEachResult_14004cdd0 FUN_14004cdd0(const Container_14004cdd0* apThis, Functor_14004cdd0& arFunctor)
{
    // Locate the attachment chunk (type 0) in the chunk header table.
    const uint32_t* header = 0;
    uint32_t offset;
    const uint8_t* data = apThis->data;
    if (data != 0)
    {
        const uint8_t* chunk = data + apThis->chunkOffset;
        if (chunk != 0)
        {
            uint32_t chunkStart = 0;
            for (uint32_t i = 0; i < 2; ++i)
            {
                uint8_t type = chunk[3];
                if (type == 0)
                {
                    offset = chunkStart;
                    header = (const uint32_t*)chunk;
                    break;
                }
                if (type == 0xFF)
                    break;
                chunkStart += *(const uint32_t*)chunk & 0xFFFFFF;
                chunk += 4;
            }
        }
    }

    Instance_14004cdd0* instances;
    uint32_t count;
    if (header != 0)
    {
        instances = (Instance_14004cdd0*)(apThis->data + offset);
        count = (*header >> 4) & 0xFFFFF;
    }
    else
    {
        instances = 0;
        count = 0;
    }

    ForEachResult_14004cdd0 result = kContinue_14004cdd0;
    uint32_t i = 0;
    while (result == kContinue_14004cdd0 && i < count)
    {
        while ((*arFunctor.ppCursor)->pMod == 0)
            ++*arFunctor.ppCursor;
        instances[i] = **arFunctor.ppCursor;
        ++*arFunctor.ppCursor;
        result = kContinue_14004cdd0;
        ++i;
    }
    return result;
}
}   // namespace f4m_14004cdd0

// @f4 0x14004ce90
namespace f4m_14004ce90 {
void FUN_14004a280(void*, void*);

namespace BSContainer
{
    enum ForEachResult_14004d570
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSStreamer
{
    class ScrapStreamer;
}

class BSDataBufferHeapAllocator;

template <int N, class Allocator>
class BSTDataBuffer_14004d570
{
public:
    void* data;
    uint32_t uiCapacity;
    uint32_t uiUnknown;
};

namespace BGSMod
{
    namespace Property
    {
        class Mod_14004d570
        {
        public:
            uint64_t uiData0;
            uint64_t uiData1;
        };
    }

    class SaveModFunctor_14004d570
    {
    public:
        BSStreamer::ScrapStreamer* pStreamer;

        BSContainer::ForEachResult_14004d570 operator()(const Property::Mod_14004d570& arMod) const
        {
            FUN_14004a280((void*)&arMod, pStreamer);
            return BSContainer::kContinue;
        }
    };

    struct ChunkHeader_14004d570
    {
        uint32_t uiSize : 24;
        uint32_t ucType : 8;
    };

    class Container : public BSTDataBuffer_14004d570<2, BSDataBufferHeapAllocator>
    {
    public:
        BSContainer::ForEachResult_14004d570 FUN_14004ce90(const SaveModFunctor_14004d570& arFunctor) const;

        void GetChunk(uint32_t auiType, const void*& arpData, uint32_t& auiCount) const
        {
            if (data)
            {
                const char* pData = static_cast<const char*>(data);
                const ChunkHeader_14004d570* pHeader = reinterpret_cast<const ChunkHeader_14004d570*>(pData + uiCapacity);
                if (pHeader)
                {
                    uint32_t uiOffset = 0;
                    for (uint32_t i = 0; i < 2; ++i)
                    {
                        uint8_t ucType = pHeader->ucType;
                        if (ucType == 0)
                        {
                            arpData = pData + uiOffset;
                            auiCount = (*reinterpret_cast<const uint32_t*>(pHeader) >> 4) & 0xFFFFF;
                            return;
                        }
                        if (ucType == 0xFF)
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

BSContainer::ForEachResult_14004d570 BGSMod::Container::FUN_14004ce90(const SaveModFunctor_14004d570& arFunctor) const
{
    const void* pData;
    uint32_t uiModCount;
    GetChunk(1, pData, uiModCount);
    const Property::Mod_14004d570* pMods = static_cast<const Property::Mod_14004d570*>(pData);
    BSContainer::ForEachResult_14004d570 eResult = BSContainer::kContinue;
    for (uint32_t i = 0; eResult == BSContainer::kContinue && i < uiModCount; ++i)
        eResult = arFunctor(pMods[i]);
    return eResult;
}
}   // namespace f4m_14004ce90

// @f4 0x14004cf30
namespace f4m_14004cf30 {
namespace BGSMod {
namespace Property { struct Mod; }
namespace Attachment { struct Instance; }

class Container {
public:
    struct Data {
        Attachment::Instance* AttachmentA;
        Property::Mod* PropertyModA;
        unsigned uiAttachmentCount;
        unsigned uiPropertyModCount;

        Data() : AttachmentA(0), PropertyModA(0), uiAttachmentCount(0), uiPropertyModCount(0) {}
        template<class F> void ForEachAttachment(const F& arFunctor) const;
    };
    Data& GetData(Data&) const;
};

namespace Attachment {
struct Mod {
    struct Data : Container::Data {
        unsigned char target, priority, rank, flag0, flag1;
        Data() : Container::Data(), target(43), priority(0), rank(0), flag0(0), flag1(0) {}
        unsigned GetSaveSize() const;
    };
    unsigned char unknown[0x88];
    Container container;
    unsigned char unknown89[0x39];
    unsigned char target, priority, rank, unknownC5, flags;
};
struct Instance {
    Mod* attachment;
    unsigned long long unknown;

    static void GetData(const Mod& mod, Mod::Data& data) {
        data.flag0 = mod.flags & 1;
        data.flag1 = (mod.flags >> 1) & 1;
        data.target = mod.target;
        data.priority = mod.priority;
        data.rank = mod.rank;
        mod.container.GetData(data);
    }
};
}

struct SaveSizeFunctor { unsigned& size; };

// src: PC_PDB_2019 0x14004cf30
template<> void Container::Data::ForEachAttachment(const SaveSizeFunctor& arFunctor) const
{
    if (!AttachmentA) return;
    for (unsigned i = 0; i < uiAttachmentCount; ++i) {
        Attachment::Mod::Data data;
        const Attachment::Instance& instance = AttachmentA[i];
        if (instance.attachment) {
            instance.GetData(*instance.attachment, data);
            arFunctor.size += data.GetSaveSize();
        }
    }
}
}
}   // namespace f4m_14004cf30
