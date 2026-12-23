// src/f4staging/f4blk_141b70000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <cstdint>
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <type_traits>
#include <stddef.h>
#include "BSTArray.h"

// @f4 0x141b72000
namespace f4m_141b72000 {
struct TreeEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct TreeNode
{
    TreeEntry entries[102];
    uint32_t unkFF0;
    uint32_t unkFF4;
    uint32_t unkFF8;
    uint32_t countAndFlag;

    uint32_t Count() const { return countAndFlag & 0x7FFFFFFF; }
};

struct TreeLevel
{
    TreeNode* node;
    uint64_t unk08;
};

struct TreeRoot
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t depth;
};

struct TreeOwner;

struct TreeCursor
{
    TreeLevel levels[16];
    uint32_t indices[16];
    uint32_t depth;
    uint32_t unk144;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    TreeOwner* owner;

    bool GetEntry(uint32_t level, TreeEntry*& entry) const
    {
        TreeNode* node = levels[level].node;
        uint32_t index = indices[level];
        bool valid = index < node->Count();
        if (valid)
            entry = &node->entries[index];
        return valid;
    }
};

bool FUN_141b77a90(void* tree, TreeCursor* cursor, void* key);
void FUN_141b75ac0(void* out, TreeEntry* entry);

struct TreeOwner
{
    uint8_t* GetTree() { return reinterpret_cast<uint8_t*>(this) + 0x1C38; }
};

bool FUN_141b72000(TreeCursor* cursor, void* key)
{
    bool found = FUN_141b77a90(cursor->owner->GetTree(), cursor, key);
    if (found)
    {
        uint32_t treeDepth = reinterpret_cast<TreeRoot*>(cursor->owner->GetTree())->depth;
        if (cursor->depth == treeDepth)
        {
            uint32_t level = treeDepth - 1;
            TreeEntry* entry;
            if (cursor->GetEntry(level, entry))
                FUN_141b75ac0(&cursor->unk148, entry);
        }
    }
    return found;
}
}   // namespace f4m_141b72000

// @f4 0x141b720d0
namespace f4m_141b720d0 {

class BSFixedString
{
public:
    const char* QString() const;
    uint32_t uiData;
};

namespace BSResource
{
enum ErrorCode { RC_OK = 0 };

struct Info
{
    Info() { uiFileSize = 0; memset(&uiModifyTime, 0, sizeof(uiModifyTime)); memset(&uiCreateTime, 0, sizeof(uiCreateTime)); }
    uint64_t uiModifyTime;
    uint64_t uiCreateTime;
    uint64_t uiFileSize;
};

class Location
{
public:
    virtual ~Location();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual ErrorCode DoGetInfo(const char* apName, Info& arInfo, Location* apLocation);
};

namespace Archive2
{
class Index
{
public:
    class Entry
    {
    public:
        const Entry& operator=(const Entry& arOther);
        uint8_t unk00[0xe];
        uint16_t usDataFileIndex;
        Location* pLocation;
        BSFixedString Name;
        uint32_t uiSize;
        uint64_t unk20;
    };

    struct NameBlock
    {
        Entry Entries[102];
        uint8_t unkFF0[0xc];
        uint32_t uiCount;
        uint32_t QCount() const { return uiCount & 0x7FFFFFFF; }
        bool IsValidIndex(uint32_t auiPos) const { if (auiPos >= QCount()) return false; return true; }
    };

    struct BlockRef
    {
        NameBlock* pBlock;
        uint64_t unk08;
    };

    class CursorWithEntry
    {
    public:
        BlockRef Blocks[16];
        uint32_t uiPos[16];
        uint32_t uiDepth;
        Entry CurrentEntry;
    };

    uint8_t unk0000[0x1c54];
    uint32_t uiDepth;
};
}

namespace SDirectory2
{
class Cursor : public Archive2::Index::CursorWithEntry
{
public:
    Archive2::Index* pIndex;
};

unsigned int QSize(Cursor& arCursor);
}
}

// src: PC_PDB_2019 0x141b720d0
unsigned int BSResource::SDirectory2::QSize(Cursor& arCursor)
{
    bool bValid = false;
    uint32_t uiDepth = arCursor.pIndex->uiDepth;
    uint32_t uiLevel;
    Archive2::Index::NameBlock* pBlock;
    if (arCursor.uiDepth == uiDepth)
    {
        uiLevel = uiDepth - 1;
        pBlock = arCursor.Blocks[uiLevel].pBlock;
        bValid = arCursor.uiPos[uiLevel] < pBlock->QCount();
    }
    if (bValid)
    {
        arCursor.CurrentEntry = pBlock->Entries[arCursor.uiPos[uiLevel]];
        if (arCursor.CurrentEntry.usDataFileIndex == 0)
        {
            Info info;
            const char* pName = arCursor.CurrentEntry.Name.QString();
            if (arCursor.CurrentEntry.pLocation->DoGetInfo(pName, info, 0) == RC_OK)
                return (uint32_t)info.uiFileSize;
        }
        else
        {
            return arCursor.CurrentEntry.uiSize;
        }
    }
    return 0;
}
}   // namespace f4m_141b720d0

// @f4 0x141b72590
namespace f4m_141b72590 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);
void FUN_141b13f70(void*, uint32_t, uint32_t);

void FUN_141b72590(void*, uint32_t value2, uint32_t value3)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), value2 * value3, 8);
}
}   // namespace f4m_141b72590

// @f4 0x141b725f0
namespace f4m_141b725f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_141b725f0(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_141b725f0

// @f4 0x141b72650
namespace f4m_141b72650 {
struct Inner_141b72650 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual int unk38(int8_t* success, int count, uint64_t value, uint64_t* outValue) = 0;
    uint32_t unk08Data; 
    uint8_t state; 
};

struct Object_141b72650 {
    uint64_t unk00; 
    uint64_t unk08; 
    Inner_141b72650* inner; 
    uint64_t unk18; 
    uint64_t data; 
    uint64_t unk28; 
    uint32_t index; 
};

struct Context_141b72650 {
    Object_141b72650* object; 
};

int FUN_141b72650(Context_141b72650* context)
{
    Object_141b72650* object = context->object;
    uint64_t outValue = 0;
    int8_t success = 0;
    uint64_t value = object->index + object->data;
    Inner_141b72650* inner = object->inner;
    int result;
    if (inner->state & 1)
        result = 8;
    else
        result = inner->unk38(&success, 1, value, &outValue);
    context->object->index += success + 1;
    return result;
}
}   // namespace f4m_141b72650

// @f4 0x141b726e0
namespace f4m_141b726e0 {
struct Sub_141b726e0
{
    virtual void unk00() = 0;                                                                       
    virtual void unk08() = 0;                                                                       
    virtual void unk10() = 0;                                                                       
    virtual void unk18() = 0;                                                                       
    virtual void unk20() = 0;                                                                       
    virtual void unk28() = 0;                                                                       
    virtual void unk30() = 0;                                                                       
    virtual uint32_t unk38(uint32_t* value, int count, uint64_t offset, uint64_t* resultCount) = 0; 
    uint32_t unk08Value;                                                                             
    uint8_t flags;                                                                                  
};

struct Object_141b726e0
{
    uint64_t unk00;                    
    uint32_t field08;                  
    uint32_t unk0c;                    
    Sub_141b726e0* sub;                
    uint64_t unk18;                    
    uint64_t base;                     
    uint64_t unk28;                    
    uint32_t position;                 
    uint32_t remaining;                
    uint32_t field38;                  
};

struct Context_141b726e0
{
    Object_141b726e0* object;          
};

uint32_t FUN_141b726e0(Context_141b726e0* context)
{
    uint64_t resultCount = 0;
    uint32_t result;
    Sub_141b726e0* sub = context->object->sub;
    uint64_t offset = (uint64_t)context->object->position + context->object->base;
    uint32_t* value = &context->object->field38;

    if (sub->flags & 1)
        result = 8;
    else
        result = sub->unk38(value, 4, offset, &resultCount);

    context->object->position += 4;
    context->object->remaining -= context->object->position;
    context->object->field08 = context->object->field38;
    return result;
}
}   // namespace f4m_141b726e0

// @f4 0x141b72750
namespace f4m_141b72750 {
struct BSReadWriteLock {
    uint32_t data[2];
};

extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct Sub170 {
    uint8_t unk00[0x1c58];
    BSReadWriteLock lock1c58;
};

struct Entry10 {
    void* ptr00;
    void* ptr08;
};

struct StateObj {
    uint8_t unk00[8];
    Entry10 entries[15];
    uint8_t unkF8[8];
    uint32_t arr100[16];
    uint32_t count140;
    uint8_t unk144[0x2c];
    Sub170* sub170;
};

extern void* DAT_145c05ff0;
extern StateObj* FUN_141b78800(void* mgr);
extern bool FUN_141b71d90(StateObj* s, void* a1, void* a2);

// src: PC_PDB_2019 0x141b72750
bool fn_141b72750(void* a1, void* a2) {
    StateObj* s = FUN_141b78800(DAT_145c05ff0);
    FUN_141b10930(&s->sub170->lock1c58);
    bool ok = FUN_141b71d90(s, a1, a2);
    uint32_t n = s->count140;
    if (n != 0) {
        uint32_t i = n - 1;
        do {
            s->entries[i].ptr00 = nullptr;
            s->arr100[i] = 0;
        } while (i-- != 0);
        s->count140 = 0;
    }
    FUN_141b10bf0(&s->sub170->lock1c58);
    return ok;
}
}   // namespace f4m_141b72750

// @f4 0x141b72800
namespace f4m_141b72800 {
// src: RTTI
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();

private:
    const char* data;
};

const char* FUN_141b41fe0(const char* const* name);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

namespace BSResource {

// src: RTTI
class StreamBase {
public:
    StreamBase(uint32_t size) : totalSize(size), flags(0) {}
    virtual ~StreamBase() throw();

    void IncRef()
    {
        long observed = flags;
        long previous;
        do {
            previous = observed;
            observed = _InterlockedCompareExchange(&flags, previous + 0x1000, previous);
        } while (observed != previous);
    }

    void DecRef()
    {
        long observed = flags;
        long previous;
        long updated;
        do {
            previous = observed;
            updated = previous - 0x1000;
            observed = _InterlockedCompareExchange(&flags, updated, previous);
        } while (observed != previous);

        if ((updated & 0xFFFFF000) == 0) {
            delete this;
        }
    }

    uint32_t totalSize;
    long flags;
};

// src: modding community
template <class T>
class StreamPtr {
public:
    StreamPtr(T* stream = nullptr) : stream(stream)
    {
        if (stream) {
            stream->IncRef();
        }
    }

    StreamPtr(const StreamPtr& other) : stream(other.stream)
    {
        if (other.stream) {
            other.stream->IncRef();
        }
    }

    void Attach(const StreamPtr& source)
    {
        if (source.stream) {
            stream = source.stream;
            stream->IncRef();
        }
    }

    T* stream;
};

// src: RTTI
class AsyncStream : public StreamBase {
public:
    AsyncStream(uint32_t size, uint32_t minPacketSize) : StreamBase(size), minPacketSize(minPacketSize) {}

    uint32_t minPacketSize;
};

// src: RTTI
class Stream : public StreamBase {
public:
    virtual void Open();
    virtual void Close();
    virtual void GetKey();
    virtual void GetInfo();
    virtual void CreateAsync(StreamPtr<AsyncStream>& result);
};

// src: reasoned names for the status values returned by stream creation
enum ErrorCode {
    kSuccess = 0,
    kNotFound = 2,
};

// src: RTTI
class Location {
public:
    virtual ~Location();
    virtual void Open();
    virtual void Close();
    virtual void CreateStream();
    virtual ErrorCode CreateAsyncStream(const char* name, StreamPtr<AsyncStream>& result, const void*& info,
                                        bool readOnly, const void* attributes);
};

namespace Archive2 {

// src: RTTI
class AsyncReaderStream : public AsyncStream {
public:
    AsyncReaderStream(const StreamPtr<AsyncStream>& archive, Location* location, uint32_t size, const BSFixedString& name)
        : AsyncStream(size, archive.stream->minPacketSize), archive(archive), location(location), position(0),
          name(name)
    {
    }

    void* operator new(size_t size)
    {
        MemoryManager* manager = &DAT_1438cc980;
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(manager, &DAT_1438cce00);
        }
        return manager->Allocate(size, 0, false);
    }

    ~AsyncReaderStream() throw();

private:
    StreamPtr<AsyncStream> archive;
    Location* location;
    uint64_t position;
    BSFixedString name;
};

// src: reasoned name for the archive table and its active entry count
class ArchiveTable {
public:
    struct ArchiveList {
        StreamPtr<Stream> GetArchive(uint32_t index)
        {
            StreamPtr<Stream> archive;
            if (index < count) {
                archive.Attach(entries[index]);
            }
            return archive;
        }

        StreamPtr<Stream> entries[640];
        uint32_t count;
    };

    uint32_t ArchiveCount() const
    {
        return archives.count;
    }

    std::aligned_storage<0x830, 8>::type tablePrefix;
    ArchiveList archives;
};

// src: RTTI
class ReaderStream {
public:
    bool OpenAsyncReader(StreamPtr<AsyncStream>& result);

private:
    std::aligned_storage<0x154, 4>::type streamPrefix;
    uint8_t archiveIndex;
    uint16_t archiveEntryKind;
    Location* location;
    union {
        const char* looseFileName;
        struct {
            uint32_t dataOffset;
            uint32_t dataSize;
        } entry;
    };
    BSFixedString name;
    ArchiveTable* archiveTable;
};

} // namespace Archive2
} // namespace BSResource

void FUN_141af8f30(BSResource::StreamPtr<BSResource::AsyncStream>* result, BSResource::AsyncStream* stream);

// src: reasoned name for opening a loose or archived resource as an async stream
bool BSResource::Archive2::ReaderStream::OpenAsyncReader(StreamPtr<AsyncStream>& result)
{
    bool opened = false;
    if (archiveEntryKind == 0) {
        const char* fileName = FUN_141b41fe0(&looseFileName);
        Location* source = location;
        const void* info = nullptr;
        opened = (fileName ? source->CreateAsyncStream(fileName, result, info, false, nullptr) : kNotFound) == kSuccess;
    } else {
        ArchiveTable* table = archiveTable;
        uint32_t index = archiveIndex;
        if (index < table->ArchiveCount()) {
            StreamPtr<AsyncStream> asyncArchive;
            StreamPtr<Stream> archive = table->archives.GetArchive(index);
            archive.stream->CreateAsync(asyncArchive);
            if (asyncArchive.stream) {
                AsyncReaderStream* reader = new AsyncReaderStream(asyncArchive, location, entry.dataSize, name);
                FUN_141af8f30(&result, reader);
                opened = true;
            }
            archive.stream->DecRef();
            if (asyncArchive.stream) {
                asyncArchive.stream->DecRef();
            }
        }
    }
    return opened;
}
}   // namespace f4m_141b72800

// @f4 0x141b72a90
namespace f4m_141b72a90 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();

    const char* data;
};

BSFixedString_FUN_141b41e60* FUN_141b41d40(BSFixedString_FUN_141b41e60* self, const char* string) throw();

struct Registry_141b72a90
{
    void FUN_140551010(const BSFixedString_FUN_141b41e60* a, const BSFixedString_FUN_141b41e60* b) throw();
};

struct Globals_141b72a90
{
    char pad000[0x1dd0];
    Registry_141b72a90 registry;    // 0x1dd0
};

extern Globals_141b72a90* DAT_145c05fe8;

void FUN_141b72a90(const char* name)
{
    Globals_141b72a90* globals = DAT_145c05fe8;
    BSFixedString_FUN_141b41e60 temporary;
    const BSFixedString_FUN_141b41e60* string = FUN_141b41d40(&temporary, name);
    globals->registry.FUN_140551010(string, string);
}
}   // namespace f4m_141b72a90

// @f4 0x141b72c40
namespace f4m_141b72c40 {
struct FixedString
{
    const char* text;
};

struct TableEntry
{
    void* object;
    uint32_t identifier;
    uint16_t kind;
    uint16_t nameFlags;
    void* metadata;
    FixedString optionalName;
    FixedString name;
};

struct InlineEntryTable
{
    TableEntry entries[102];
    uint32_t lookupState;
    uint32_t firstFreeIndex;
    uint32_t generation;
    uint32_t countAndFlags;
};

void FUN_141b41e60(FixedString* text);

void FUN_141b72c40(InlineEntryTable* table)
{
    const uint32_t emptyInlineTable = 0x80000000u;
    const uint32_t count = table->countAndFlags & ~emptyInlineTable;
    if (count > 0)
    {
        size_t remaining = count;
        const size_t optionalNameOffset = offsetof(TableEntry, optionalName) - offsetof(TableEntry, nameFlags);
        const size_t nameOffset = offsetof(TableEntry, name) - offsetof(TableEntry, nameFlags);
        uintptr_t flagCursor = reinterpret_cast<uintptr_t>(&table->entries[0].nameFlags);
        do
        {
            if (*reinterpret_cast<uint16_t*>(flagCursor) == 0)
                FUN_141b41e60(reinterpret_cast<FixedString*>(flagCursor + optionalNameOffset));
            FUN_141b41e60(reinterpret_cast<FixedString*>(flagCursor + nameOffset));
            flagCursor += sizeof(TableEntry);
        }
        while (--remaining);
    }
    table->countAndFlags = emptyInlineTable;
}
}   // namespace f4m_141b72c40

// @f4 0x141b72fe0
namespace f4m_141b72fe0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141b72fe0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b72fe0
