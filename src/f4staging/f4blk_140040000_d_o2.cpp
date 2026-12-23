// src/f4staging/f4blk_140040000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x14004d020
namespace f4m_14004d020 {
// addr: 0x14004d020
// src: reasoned, PC_PDB_2019 0x14004d020
// BGSMod::Container::ForEachAttachment, instantiated for an attachment copying functor

namespace BSContainer
{
    enum ForEachResult_14004d020
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BGSMod
{
    struct Attachment_14004d020
    {
        uint64_t uiData0;   // 0x00
        uint64_t uiData1;   // 0x08
    };

    struct AttachmentSource_14004d020
    {
        Attachment_14004d020* pCurrent;   // 0x00
        uint64_t uiUnknown08;                              // 0x08
        uint32_t uiCount;                                  // 0x10
    };

    class CopyAttachmentFunctor_14004d020
    {
    public:
        uint32_t* pIndex;                                       // 0x00
        AttachmentSource_14004d020* pSource;                    // 0x08
        Attachment_14004d020** ppFallback;     // 0x10

        BSContainer::ForEachResult_14004d020 operator()(Attachment_14004d020& arAttachment) const
        {
            if (*pIndex < pSource->uiCount)
            {
                ++*pIndex;
                arAttachment = *pSource->pCurrent++;
            }
            else
            {
                arAttachment = *(*ppFallback)++;
            }
            return BSContainer::kContinue;
        }
    };

    struct ChunkHeader_14004d020
    {
        uint32_t uiSize : 24;
        uint32_t ucType : 8;
    };

    class Container_14004d020
    {
    public:
        void* data;             // 0x00
        uint32_t uiCapacity;    // 0x08
        uint32_t uiUnknown;     // 0x0c

        BSContainer::ForEachResult_14004d020 FUN_14004d020(const CopyAttachmentFunctor_14004d020& arFunctor) const;

        void GetChunk(uint32_t auiType, void*& arpData, uint32_t& auiCount) const
        {
            if (data)
            {
                char* pData = static_cast<char*>(data);
                const ChunkHeader_14004d020* pHeader = reinterpret_cast<const ChunkHeader_14004d020*>(pData + uiCapacity);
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

BSContainer::ForEachResult_14004d020 BGSMod::Container_14004d020::FUN_14004d020(const CopyAttachmentFunctor_14004d020& arFunctor) const
{
    void* pData;
    uint32_t uiCount;
    GetChunk(0, pData, uiCount);
    Attachment_14004d020* pAttachments = static_cast<Attachment_14004d020*>(pData);
    BSContainer::ForEachResult_14004d020 eResult = BSContainer::kContinue;
    for (uint32_t i = 0; eResult == BSContainer::kContinue && i < uiCount; ++i)
        eResult = arFunctor(pAttachments[i]);
    return eResult;
}
}   // namespace f4m_14004d020

// @f4 0x14004d140
namespace f4m_14004d140 {
void* FUN_140569070(uint32_t, uint16_t);
void FUN_14004c8a0(void*, void**);

struct S {
    uint16_t* data;
    uint32_t count;
};

void FUN_14004d140(S* self, void** out)
{
    for (uint32_t i = 0; i < self->count; i++) {
        void* r = FUN_140569070(2, self->data[i]);
        if (r)
            FUN_14004c8a0(*out, &r);
    }
}
}   // namespace f4m_14004d140

// @f4 0x14004d1a0
namespace f4m_14004d1a0 {
void* FUN_140569070(uint32_t, uint16_t);
void FUN_14004c8a0(void*, void**);

struct S {
    uint16_t* data;
    uint32_t count;
};

void FUN_14004d1a0(S* self, void** out)
{
    for (uint32_t i = 0; i < self->count; i++) {
        void* r = FUN_140569070(2, self->data[i]);
        if (r)
            FUN_14004c8a0(*out, &r);
    }
}
}   // namespace f4m_14004d1a0

// @f4 0x14004d200
namespace f4m_14004d200 {
struct HandleList_14004d200
{
    uint16_t* keys;              
    uint32_t count;              
    uint32_t unk0c;              
};

struct HandleSet_14004d200
{
    uint8_t unk00[8];                       
    BSTArrayHeapAllocator heap;             
    BSTArrayBase items;                     
};

struct HandleHolder_14004d200
{
    HandleSet_14004d200* set;               
};

uint64_t FUN_140569070(uint32_t type, uint16_t id);

void FUN_14004d200(HandleList_14004d200* list, HandleHolder_14004d200* holder)
{
    for (uint32_t i = 0; i < list->count; ++i)
    {
        uint64_t handle = FUN_140569070(2, list->keys[i]);
        HandleSet_14004d200* set = holder->set;
        uint32_t count = set->items.size;
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < count; ++index)
        {
            if (found != UINT32_MAX)
                break;
            if (static_cast<const uint64_t*>(set->heap.data)[index] == handle)
                found = index;
        }
        if (found != UINT32_MAX)
        {
            if (count == 1)
            {
                if (set->heap.data)
                    set->items.size = 0;
            }
            else
            {
                set->items.MoveItems(set->heap.data, found, found + 1, count - found - 1, sizeof(uint64_t));
                --set->items.size;
            }
        }
    }
}
}   // namespace f4m_14004d200

// @f4 0x14004d310
namespace f4m_14004d310 {
namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class BSDataBufferHeapAllocator;

template<int N, class Allocator>
class BSTDataBuffer
{
public:
    unsigned char* pBuffer;   // name guessed
    unsigned int uiSize;      // name guessed: blocks before the block headers

    // Name guessed: finds the block of the given type (0 attachments, 1 property mods).
    void GetEntry(unsigned int auiType, void*& arpData, unsigned int& auiCount) const
    {
        if (pBuffer)
        {
            const unsigned int* pHeader = reinterpret_cast<const unsigned int*>(pBuffer + uiSize);
            if (pHeader)
            {
                unsigned int uiOffset = 0;
                for (unsigned int i = 0; i < N; i++, pHeader++)
                {
                    unsigned char ucType = reinterpret_cast<const unsigned char*>(pHeader)[3];
                    if (ucType == auiType)
                    {
                        arpData = pBuffer + uiOffset;
                        auiCount = (*pHeader >> 4) & 0xFFFFF;
                        return;
                    }
                    if (ucType == 0xFF)
                        break;
                    uiOffset += *pHeader & 0xFFFFFF;
                }
            }
        }
        arpData = 0;
        auiCount = 0;
    }
};

namespace BGSMod
{
namespace Attachment { struct Instance; }
namespace Property { struct Mod
{
    unsigned long long uiUnknown0;   // meaning unknown
    unsigned long long uiUnknown8;   // meaning unknown
}; }

class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
{
public:
    struct Data
    {
        Attachment::Instance* AttachmentA;
        Property::Mod* PropertyModA;
        unsigned int uiAttachmentCount;
        unsigned int uiPropertyModCount;
    };

    template<class T> BSContainer::ForEachResult ForEachPropertyMod(const T& arFunctor);
};
}

struct lambda_1586e76944aaf17bbb2946cb4482d236
{
    unsigned int* puiCount;
    BGSMod::Container::Data* pData;
    BGSMod::Property::Mod** ppSource;

    BSContainer::ForEachResult operator()(BGSMod::Property::Mod& arMod) const
    {
        if (*puiCount < pData->uiPropertyModCount)
        {
            ++*puiCount;
            arMod = *pData->PropertyModA++;
        }
        else
        {
            arMod = **ppSource;
            ++*ppSource;
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x14004d310
template<class T>
BSContainer::ForEachResult BGSMod::Container::ForEachPropertyMod(const T& arFunctor)
{
    void* pData;
    unsigned int uiCount;
    GetEntry(1, pData, uiCount);
    Property::Mod* pMods = static_cast<Property::Mod*>(pData);
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; eResult == BSContainer::kContinue && i < uiCount; i++)
        eResult = arFunctor(pMods[i]);
    return eResult;
}


template BSContainer::ForEachResult BGSMod::Container::ForEachPropertyMod(const lambda_1586e76944aaf17bbb2946cb4482d236&);
}   // namespace f4m_14004d310

// @f4 0x14004d3f0
namespace f4m_14004d3f0 {
class TESForm;

// A 16-byte record of the type-1 section.
struct SectionRecord {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

// Resolves the record's form reference against the owning form.
void FUN_1402fc330(SectionRecord* record, TESForm* owner);

// Fixes up each record against the captured owning form.
struct RecordFixup {
    TESForm*& owner;

    int operator()(SectionRecord& record) const
    {
        FUN_1402fc330(&record, owner);
        return 1;
    }
};

// One entry of the section table: 24-bit byte size, 8-bit type (0xFF ends the table).
struct SectionHeader {
    uint32_t size : 24;
    uint32_t type : 8;
};

// The records of one section.
struct SectionRange {
    SectionRecord* records;
    uint32_t count;

    SectionRange(SectionRecord* r, uint32_t c) : records(r), count(c) {}
};

// A block of packed sections with a section table at headerOffset.
struct SectionBlock {
    uint8_t* data;
    uint32_t headerOffset;

    SectionRange GetRecords() const
    {
        const uint8_t* base = data;
        if (base) {
            const SectionHeader* header = reinterpret_cast<const SectionHeader*>(base + headerOffset);
            if (header) {
                uint32_t offset = 0;
                for (uint32_t i = 0; i < 2; ++i) {
                    if (header->type == 1)
                        return SectionRange(reinterpret_cast<SectionRecord*>(data + offset), header->size / sizeof(SectionRecord));
                    if (header->type == 0xff)
                        break;
                    offset += header->size;
                    ++header;
                }
            }
        }
        return SectionRange(0, 0);
    }


    int FUN_14004d3f0(RecordFixup& fixup);
};

// Runs the fixup over every record of the type-1 section, stopping when it returns 0.
int SectionBlock::FUN_14004d3f0(RecordFixup& fixup)
{
    SectionRange range = GetRecords();
    int result = 1;
    for (uint32_t i = 0; result && i < range.count; ++i)
        result = fixup(range.records[i]);
    return result;
}
}   // namespace f4m_14004d3f0

// @f4 0x14004d4d0
namespace f4m_14004d4d0 {
// addr: 0x14004d570
// src: reasoned, PC_PDB_2019 0x14004d570
// BGSMod::Container::ForEachPropertyMod, instantiated for the mod-saving functor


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
    void* data;             // 0x00
    uint32_t uiCapacity;    // 0x08
    uint32_t uiUnknown;     // 0x0c
};

namespace BGSMod
{
    namespace Property
    {
        class Mod_14004d570
        {
        public:
            void FUN_1402fc160(BSStreamer::ScrapStreamer& arStreamer) const;
            uint64_t uiData0;   // 0x00
            uint64_t uiData1;   // 0x08
        };
    }

    class SaveModFunctor_14004d570
    {
    public:
        BSStreamer::ScrapStreamer* pStreamer;   // 0x00

        BSContainer::ForEachResult_14004d570 operator()(const Property::Mod_14004d570& arMod) const
        {
            arMod.FUN_1402fc160(*pStreamer);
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
        BSContainer::ForEachResult_14004d570 FUN_14004d4d0(const SaveModFunctor_14004d570& arFunctor) const;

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

BSContainer::ForEachResult_14004d570 BGSMod::Container::FUN_14004d4d0(const SaveModFunctor_14004d570& arFunctor) const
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
}   // namespace f4m_14004d4d0

// @f4 0x14004d570
namespace f4m_14004d570 {
// addr: 0x14004d570
// src: reasoned, PC_PDB_2019 0x14004d570
// BGSMod::Container::ForEachPropertyMod, instantiated for the mod-saving functor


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
    void* data;             // 0x00
    uint32_t uiCapacity;    // 0x08
    uint32_t uiUnknown;     // 0x0c
};

namespace BGSMod
{
    namespace Property
    {
        class Mod_14004d570
        {
        public:
            void FUN_1402fbf80(BSStreamer::ScrapStreamer& arStreamer) const;
            uint64_t uiData0;   // 0x00
            uint64_t uiData1;   // 0x08
        };
    }

    class SaveModFunctor_14004d570
    {
    public:
        BSStreamer::ScrapStreamer* pStreamer;   // 0x00

        BSContainer::ForEachResult_14004d570 operator()(const Property::Mod_14004d570& arMod) const
        {
            arMod.FUN_1402fbf80(*pStreamer);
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
        BSContainer::ForEachResult_14004d570 FUN_14004d570(const SaveModFunctor_14004d570& arFunctor) const;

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

BSContainer::ForEachResult_14004d570 BGSMod::Container::FUN_14004d570(const SaveModFunctor_14004d570& arFunctor) const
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
}   // namespace f4m_14004d570

// @f4 0x14004d610
namespace f4m_14004d610 {
// Shared/FormComponents/BGSMod_Container.cpp

namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 1
    };
}

class BSDataBufferHeapAllocator
{
};

// a growable byte buffer
template <unsigned int NUM_DESCRIPTORS, class Allocator>
class BSTDataBuffer : public Allocator
{
public:
    unsigned char* m_pvBuffer;  // 0x00
    unsigned int   m_uiLength;  // 0x08
};

// walks the property mods of a mod container
class BGSModPropertyModReader
{
public:
    struct Entry
    {
        union
        {
            void*         pForm;    // 0x00
            struct
            {
                unsigned int  uiFormLo;   // 0x00
                unsigned int  uiFormHi;   // 0x04
            };
        };
        unsigned int  uiFlags;  // 0x08
        unsigned int  uiValue;  // 0x0c

        bool IsEmpty() const
        {
            return (uiFlags & 0xE000) == 0 && uiFormLo >= 0xFFFFFFFF && uiFormHi >= 0xFFFFFFFF;
        }
    };

    void Skip()
    {
        m_pEntry += 1;
    }

    Entry* m_pEntry;
};

// copies the next used property mod out of the reader
struct BGSModPropertyModCopyFunctor
{
    void operator()(BGSModPropertyModReader::Entry& arEntry) const
    {
        while (m_pReader->m_pEntry->IsEmpty())
            m_pReader->m_pEntry += 1;

        arEntry = *m_pReader->m_pEntry;
        m_pReader->Skip();
    }

    BGSModPropertyModReader* m_pReader;
};

namespace BGSMod
{
    class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
    {
    public:
        // four bytes at the end of the buffer: the size of a block and its type
        struct Descriptor
        {
            unsigned int uiSize : 24;
            unsigned int uiType : 8;
        };

        // the descriptor of the property mod block: the number of mods
        struct PropertyModDescriptor
        {
            unsigned int uiUnknown : 4;
            unsigned int uiCount : 20;
            unsigned int uiType : 8;
        };

        template <class Functor>
        BSContainer::ForEachResult ForEachPropertyMod(const Functor& arFunctor) const;
    };

    template <class Functor>
    // src: PC_PDB_2019 0x14004d610
    BSContainer::ForEachResult Container::ForEachPropertyMod(const Functor& arFunctor) const
    {
        BGSModPropertyModReader::Entry* pMods = 0;
        unsigned int uiCount = 0;
        bool bFound = false;
        Descriptor* pDescriptor;
        if (m_pvBuffer != 0)
            pDescriptor = (Descriptor*)(m_pvBuffer + m_uiLength);
        else
            pDescriptor = 0;
        if (pDescriptor != 0)
        {
            unsigned int uiOffset = 0;
            for (unsigned int uiIndex = 0; uiIndex < 2; ++uiIndex, ++pDescriptor)
            {
                if (pDescriptor->uiType == 1)
                {
                    pMods = (BGSModPropertyModReader::Entry*)(m_pvBuffer + uiOffset);
                    uiCount = ((PropertyModDescriptor*)pDescriptor)->uiCount;
                    bFound = true;
                    break;
                }
                if (pDescriptor->uiType == 0xFF)
                    break;

                uiOffset += pDescriptor->uiSize;
            }
        }

        if (!bFound)
        {
            pMods = 0;
            uiCount = 0;
        }

        unsigned int uiIndex = 0;
        bool bDone = false;
        while (!bDone)
        {
            if (uiIndex >= uiCount)
            {
                bDone = true;
                break;
            }

            const unsigned int uiElement = uiIndex;
            arFunctor(pMods[uiElement]);
            ++uiIndex;
        }

        return BSContainer::kContinue;
    }

    template BSContainer::ForEachResult Container::ForEachPropertyMod<BGSModPropertyModCopyFunctor>(const BGSModPropertyModCopyFunctor&) const;
}
}   // namespace f4m_14004d610

// @f4 0x14004d750
namespace f4m_14004d750 {
class TESFile;

class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);
};

namespace BGSMod {
namespace Attachment {
class Mod : public TESForm {
};
}
}

union FUN_14004d750_Slot {
    uint32_t formId;
    BGSMod::Attachment::Mod* mod;
};

TESForm* FUN_140152c90(uint32_t formId);

// Resolves a stored form id into a mod form, remapping the id through the owning file's compile index first.
bool FUN_14004d750(FUN_14004d750_Slot* slot, uint32_t* resolvedId, TESForm* owner)
{
    uint32_t formId = slot->formId;
    *resolvedId = formId;
    if (formId && owner) {
        TESForm::AddCompileIndex(*resolvedId, owner->GetFile(-1));
        BGSMod::Attachment::Mod* mod = dynamic_cast<BGSMod::Attachment::Mod*>(FUN_140152c90(*resolvedId));
        slot->mod = mod;
        return mod ? true : false;
    }
    return true;
}
}   // namespace f4m_14004d750

// @f4 0x14004d7e0
namespace f4m_14004d7e0 {
struct Resource;
struct ArrayAllocator;

void FUN_141b10d10(uint32_t* count, Resource** entries, uint32_t destination,
                   uint32_t source, uint32_t length, uint32_t entrySize);

struct ResourceArray
{
    ArrayAllocator* allocator;
    Resource** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int32_t Find(Resource* const& resource) const
    {
        int32_t found = -1;
        uint32_t index = 0;
        if (count)
        {
            size_t offset = 0;
            do
            {
                if (found != -1)
                    break;
                const char* bytes = reinterpret_cast<const char*>(entries);
                if (*reinterpret_cast<Resource* const*>(bytes + offset) == resource)
                    found = index;
                ++index;
                offset += sizeof(*entries);
            } while (index < count);
        }
        return found;
    }

    void Erase(uint32_t index)
    {
        if (count == 1)
        {
            if (entries)
                count = 0;
        }
        else
        {
            FUN_141b10d10(&count, entries, index, index + 1, count - index - 1, sizeof(*entries));
            --count;
        }
    }

    bool FUN_14004d7e0(Resource* const& resource);
};

bool ResourceArray::FUN_14004d7e0(Resource* const& resource)
{
    const int32_t found = Find(resource);
    if (found != -1)
        Erase(found);
    return found != -1;
}
}   // namespace f4m_14004d7e0

// @f4 0x14004d890
namespace f4m_14004d890 {
// Ordered erase: finds the first element equal to the value, then shifts the
// rest down by one and shrinks the array.
// src: reasoned name (ordered erase by value)

struct PointerList_14004d890 {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

bool FUN_14004d890(PointerList_14004d890* list, void** value)
{
    uint32_t count = list->base.size;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        if (static_cast<void**>(list->allocator.data)[i] == *value)
            index = i;
    }

    if (index != ~0u) {
        if (list->base.size == 1) {
            if (list->allocator.data != 0)
                list->base.size = 0;
        } else {
            list->base.MoveItems(list->allocator.data, index, index + 1,
                                 list->base.size - index - 1, sizeof(void*));
            --list->base.size;
        }
    }

    return index != ~0u;
}
}   // namespace f4m_14004d890

// @f4 0x14004d960
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14004d960 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_14004d960(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 4);
    return storage;
}
}   // namespace f4m_14004d960
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14004d9d0
namespace f4m_14004d9d0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14004d9d0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14004d9d0* FUN_14004d9d0();
};

extern void FUN_141b10d00(void*);

Cls14004d9d0* Cls14004d9d0::FUN_14004d9d0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14004d9d0

// @f4 0x14004da00
namespace f4m_14004da00 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14004da00 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14004da00* FUN_14004da00();
};

extern void FUN_141b10d00(void*);

Cls14004da00* Cls14004da00::FUN_14004da00()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14004da00

// @f4 0x14004da30
namespace f4m_14004da30 {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t count, uint32_t itemSize);

// An array of 32-bit items taken from a scrap heap.
class UintScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for count items and returns it.
UintScrapBSTArray* FUN_14004da30(UintScrapBSTArray* array, uint32_t count)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    FUN_141b10d00(static_cast<BSTArrayBase*>(array));
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    FUN_141b10d50(static_cast<BSTArrayBase*>(array), &functor, count, sizeof(uint32_t));
    return array;
}
}   // namespace f4m_14004da30

// @f4 0x14004daa0
namespace f4m_14004daa0 {
struct ScrapArrayAllocator
{
    void* heap;
    void* entries;
    uint32_t capacity;
};

struct ArrayCount
{
    uint32_t count;
};

ArrayCount* FUN_141b10d00(ArrayCount* size);

struct ScrapArray
{
    ScrapArrayAllocator allocator;
    ArrayCount size;

    ScrapArray* FUN_14004daa0();
};

ScrapArray* ScrapArray::FUN_14004daa0()
{
    allocator.heap = 0;
    allocator.entries = 0;
    allocator.capacity = 0;
    FUN_141b10d00(&size);
    return this;
}
}   // namespace f4m_14004daa0

// @f4 0x14004dad0
namespace f4m_14004dad0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14004dad0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14004dad0* FUN_14004dad0();
};

extern void FUN_141b10d00(void*);

Cls14004dad0* Cls14004dad0::FUN_14004dad0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14004dad0

// @f4 0x14004db00
namespace f4m_14004db00 {
extern "C" void FUN_14004eb70(void*);
struct S { uint64_t f00; uint32_t f08; };
S* FUN_14004db00(S* self)
{
    self->f00 = 0;
    self->f08 = 0;
    FUN_14004eb70(self);
    return self;
}
}   // namespace f4m_14004db00

// @f4 0x14004db20
namespace f4m_14004db20 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_14004db20(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_14004db20

// @f4 0x14004db80
namespace f4m_14004db80 {
extern "C" {
    extern void* DAT_142c4a918[];
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void __fastcall FUN_1400240b0();
}

struct _14004db80_Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" _14004db80_Coll* DAT_1458e1030;

struct _14004db80_Setting {
    void* vtbl;
    uint32_t name;
    uint32_t pad0c;
    void* defVal;

    // src: reasoned name
    _14004db80_Setting(void* a2, uint32_t a3);
};

_14004db80_Setting::_14004db80_Setting(void* a2, uint32_t a3)
    : defVal(a2), name(a3), vtbl(DAT_142c4a918)
{
    uint32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Register(this);
    DAT_146a8c9c0 = saved;
}
}   // namespace f4m_14004db80

// @f4 0x14004dca0
namespace f4m_14004dca0 {
struct Obj_14004dca0
{
    char pad00[8];
    uint32_t index : 11;    // 0x08
    uint32_t extra : 5;
    uint32_t high : 16;
    uint16_t word0c;        // 0x0c
};

void FUN_1402fc3c0(Obj_14004dca0* self);

Obj_14004dca0* FUN_14004dca0(Obj_14004dca0* self, uint32_t value)
{
    self->index = value;
    self->extra = 0;
    self->word0c = 0;
    FUN_1402fc3c0(self);
    return self;
}
}   // namespace f4m_14004dca0

// @f4 0x14004dd10
namespace f4m_14004dd10 {
struct BSTTupleBGSKeywordUint;  // BSTTuple<BGSKeyword*,uint>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_14004dd10();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleBGSKeywordUintArrayScrap::FUN_14004dd10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_14004dd10

// @f4 0x14004dd40
namespace f4m_14004dd40 {
struct BGSMod_Attachment_Instance;  // BGSMod::Attachment::Instance
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BGSMod::Attachment::Instance, BSScrapArrayAllocator>
struct BGSMod_Attachment_InstanceArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_14004dd40();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSMod_Attachment_InstanceArrayScrap::FUN_14004dd40()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_14004dd40

// @f4 0x14004dd70
namespace f4m_14004dd70 {
extern "C" void FUN_141b114b0(void*);
extern "C" void FUN_141b10fc0(void*);
struct S { char pad00[8]; void* field08; char pad10[8]; uint32_t field18; };
void FUN_14004dd70(S* self)
{
    if (self->field08) {
        FUN_141b114b0(self);
        self->field18 = 0;
    }
    return FUN_141b10fc0(&self->field18);
}
}   // namespace f4m_14004dd70

// @f4 0x14004dda0
namespace f4m_14004dda0 {
extern "C" void FUN_141b114b0(void*);
extern "C" void FUN_141b10fc0(void*);
struct S { char pad00[8]; void* field08; char pad10[8]; uint32_t field18; };
void FUN_14004dda0(S* self)
{
    if (self->field08) {
        FUN_141b114b0(self);
        self->field18 = 0;
    }
    return FUN_141b10fc0(&self->field18);
}
}   // namespace f4m_14004dda0

// @f4 0x14004dde0
namespace f4m_14004dde0 {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_14004dde0(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_14004dde0

// @f4 0x14004dfe0
namespace f4m_14004dfe0 {
class TESForm { public: virtual void f() {} };
namespace BGSMod { namespace Attachment { class Mod : public TESForm { public: virtual void g() {} }; } }
extern void* FUN_140152c90(uint32_t);
BGSMod::Attachment::Mod* FUN_14004dfe0(void* a, uint32_t* p)
{
    TESForm* obj = (TESForm*)FUN_140152c90(*p);
    return dynamic_cast<BGSMod::Attachment::Mod*>(obj);
}
}   // namespace f4m_14004dfe0
