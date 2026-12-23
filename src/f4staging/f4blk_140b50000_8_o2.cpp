// src/f4staging/f4blk_140b50000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "MemoryManager.h"
#include <vector>

// @f4 0x140b58160
namespace f4m_140b58160 {
void FUN_14256c360(void* entry, void* context);

struct Entry64
{
    uint8_t unk00[0x40];
};

struct EntryTable
{
    Entry64* entries;
};

void FUN_140b58160(EntryTable* table, uint32_t index, uint32_t count, void* context)
{
    Entry64* entry = &table->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry != 0)
            FUN_14256c360(entry, context);
        ++entry;
    }
}
}   // namespace f4m_140b58160

// @f4 0x140b581b0
namespace f4m_140b581b0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b581b0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The size of an element.
const uint64_t kUnknown140b581b0ItemSize = 0x108;

// An element of 0x108 bytes.
struct Unknown140b581b0Item {
    void FUN_14256f4a0(const Unknown140b581b0Item* other);
};

// A position in an Unknown140b581b0Array.
struct Unknown140b581b0Iterator {
    explicit Unknown140b581b0Iterator(Unknown140b581b0Item* item) : item(item) {}
    Unknown140b581b0Item*& Get() { return item; }
    Unknown140b581b0Item& operator*() const { return *item; }
    Unknown140b581b0Iterator& operator++()
    {
        Get() = reinterpret_cast<Unknown140b581b0Item*>(reinterpret_cast<char*>(item) + kUnknown140b581b0ItemSize);
        return *this;
    }
    bool operator!=(const Unknown140b581b0Iterator& other) const { return item != other.item; }

    Unknown140b581b0Item* item;
};

// A BSTArray of Unknown140b581b0Item on the heap allocator.
struct Unknown140b581b0Array {
    Unknown140b581b0Item* At(uint32_t index) const
    {
        return reinterpret_cast<Unknown140b581b0Item*>(static_cast<char*>(allocator.data) + index * kUnknown140b581b0ItemSize);
    }
    Unknown140b581b0Iterator begin() const
    {
        Unknown140b581b0Item* first = nullptr;
        if (base.size) {
            first = static_cast<Unknown140b581b0Item*>(allocator.data);
        }
        return Unknown140b581b0Iterator(first);
    }
    Unknown140b581b0Iterator end() const
    {
        Unknown140b581b0Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = At(base.size);
        }
        return Unknown140b581b0Iterator(last);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140b5dcf0(Unknown140b581b0Array* array, uint32_t count);
bool FUN_141b10f40(BSTArrayBase* base, Unknown140b581b0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void FUN_140b57ec0(Unknown140b581b0Array* array, uint32_t index, uint32_t count, const Unknown140b581b0Item* item);

// Copies source into dest: assigns over dest's items when it already holds enough of them, otherwise reserves room,
// assigns over the items dest has and appends the rest. Returns false when the room cannot be had.
bool FUN_140b581b0(const Unknown140b581b0Array* source, Unknown140b581b0Array* dest)
{
    if (dest->base.size >= source->base.size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            dest->At(i++)->FUN_14256f4a0(&item);
        }
        FUN_140b5dcf0(dest, source->base.size);
        return true;
    }
    if (dest->allocator.capacity < source->base.size) {
        Unknown140b581b0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &dest->allocator;
        if (!FUN_141b10f40(&dest->base, functor, dest->allocator.capacity, source->base.size, 0x108)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t size = dest->base.size;
    for (auto& item : *source) {
        if (i < size) {
            dest->At(i++)->FUN_14256f4a0(&item);
        } else {
            Unknown140b581b0Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &dest->allocator;
            uint32_t index = dest->base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), dest->allocator.capacity, 0x108);
            functor.vtable = DAT_142c496c8;
            if (index != 0xffffffff) {
                FUN_140b57ec0(dest, index, 1, &item);
            }
        }
    }
    return true;
}
}   // namespace f4m_140b581b0

// @f4 0x140b58330
namespace f4m_140b58330 {
namespace BSPlatform {
    // A legal document shown by the platform service.
    class BSLegalDocument
    {
    public:
        BSLegalDocument& operator=(const BSLegalDocument& arRHS);
        uint8_t reserved[0x40];
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140b58330
template <>
template <>
bool BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>::CopyTo<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>(BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray[uiIndex++] = *it;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSPlatform::BSLegalDocument))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = *it;
                else
                    arDestArray.Add(*it);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140b58330

// @f4 0x140b58450
namespace f4m_140b58450 {
struct Entry
{
    uint8_t unknown000[8];
    void* value;
};

struct SearchArray
{
    Entry** entries;
    uint8_t unknown008[8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int FUN_140b58450(SearchArray* array, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint64_t index = startIndex; startIndex < count; ++startIndex, ++index)
    {
        if (found != -1)
            break;
        Entry* entry = array->entries[index];
        if (entry->value == target->value)
            found = (int)startIndex;
    }
    return found;
}
}   // namespace f4m_140b58450

// @f4 0x140b584a0
namespace f4m_140b584a0 {
struct Entry
{
    uint8_t unknown000[8];
    void* value;
};

struct SearchArray
{
    Entry** entries;
    uint8_t unknown008[8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int FUN_140b584a0(SearchArray* array, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint64_t index = startIndex; startIndex < count; ++startIndex, ++index)
    {
        if (found != -1)
            break;
        Entry* entry = array->entries[index];
        if (entry->value == target->value)
            found = (int)startIndex;
    }
    return found;
}
}   // namespace f4m_140b584a0

// @f4 0x140b584f0
namespace f4m_140b584f0 {
// An 8-byte identifier used to look up an entry.
struct SearchKey {
    uint64_t id;
};

// The element type held by the searched array; its identifier is at +0x8.
struct SearchEntry {
    void* link;     // +0x00
    uint64_t id;    // +0x08
};

// The array object: the entry-pointer vector lives at +0x00 and the element
// count at +0x10.
struct SearchArray {
    SearchEntry** entries;  // +0x00
    uint32_t capacity;      // +0x08
    uint32_t reserved;      // +0x0C
    uint32_t count;         // +0x10
};

// FUN_140b584f0: linear search for the first entry whose identifier matches
// the key, starting at startIndex.  Returns -1 when nothing matches.
int FUN_140b584f0(const SearchArray* array, const SearchKey* key, uint32_t startIndex) {
    const uint32_t count = array->count;
    int found = -1;
    for (uint32_t i = startIndex; i < count && found == -1; ++i) {
        if (array->entries[i]->id == key->id) {
            found = static_cast<int>(i);
        }
    }
    return found;
}
}   // namespace f4m_140b584f0

// @f4 0x140b58540
namespace f4m_140b58540 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140b58540(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b58540

// @f4 0x140b58590
namespace f4m_140b58590 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140b58590(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b58590

// @f4 0x140b585e0
namespace f4m_140b585e0 {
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

    uint32_t FUN_140b585e0();

    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_140b585e0()
{
    for (Item* item : *this)
    {
        if (item != 0)
            item->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_140b585e0

// @f4 0x140b58640
namespace f4m_140b58640 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abAlignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

namespace Scaleform {
    namespace GFx {
        // src: PC_PDB_2019 (class and member names)
        class Value {
        public:
            class ObjectInterface {
            public:
                void ObjectRelease(Value* val, void* pobj);
            };

            ~Value()
            {
                if (IsManagedValue()) {
                    ReleaseManagedValue();
                }
                Type = 0;
            }
            bool IsManagedValue() const { return (Type >> 6) & 1; }
            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue);
                pObjectInterface = nullptr;
            }

            ObjectInterface* pObjectInterface;
            unsigned int Type;
            void* mValue;
        };
    }
}

namespace CreationClub {
    // src: PC_PDB_2019 (struct name).  Reasoned: the leading Scaleform value is the only member with a destructor.
    struct DownloadCreationData {
        static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

        Scaleform::GFx::Value kValue;
    };
}

namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };

    // src: PC_PDB_2019 (struct name)
    template <class T>
    struct ArrayElementDeleter {
        ForEachResult operator()(T*& apElement) const
        {
            delete apElement;
            return Continue;
        }
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apItem) : pCurrent(apItem) {}
    T& operator*() const { return *pCurrent; }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? nullptr : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? nullptr : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 0x140b58640
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    const auto first = begin();
    const auto last = end();
    for (auto item = first; item != last; ++item) {
        if (functor(*item) == BSContainer::Stop) {
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}

template BSContainer::ForEachResult
BSTArray<CreationClub::DownloadCreationData*, BSTArrayHeapAllocator>::ForEach(
    BSContainer::ArrayElementDeleter<CreationClub::DownloadCreationData>& functor);
}   // namespace f4m_140b58640

// @f4 0x140b588b0
namespace f4m_140b588b0 {
struct DirEntryIter_140b588b0 {
    uint64_t stateStorage[34];
    uint32_t fileAttributes;
    uint32_t metadataFields[10];
    char entryName[0x104];
    uint32_t tailFields[5];
    uint32_t errorCode;
    uint32_t alignTail;
};

struct DirPathBuf_140b588b0 {
    char inlineChars[0x108];
    const char* dataPtr;
    uint32_t length;
};

extern void FUN_141b56a10(DirEntryIter_140b588b0* self, const char* path);
extern uint32_t FUN_141b56b40(DirEntryIter_140b588b0* self, bool* outDone);
extern void FUN_141b56a40(DirEntryIter_140b588b0* self);
extern void FUN_141b456b0(const char* dir, const char* sub, DirPathBuf_140b588b0* outPath);
extern int FormatTextBuffer(char* dst, size_t dstSize, const char* fmt, ...);
extern int FUN_140b54f60(void* ctx, const char* path);

static inline bool TestFileAttrBit(uint32_t attrs, uint32_t bit) {
    return ((attrs >> bit) & 1u) != 0;
}

// src: reasoned name (recursive directory entry walker with per-file callback)
int WalkDirectoryEntries_140b588b0(const char* dirPath, void* ctx, bool recurse) {
    int result = 1;
    DirEntryIter_140b588b0 iter;
    FUN_141b56a10(&iter, dirPath);
    if (iter.errorCode == 0) {
        bool done = false;
        while (result == 1 && !done && iter.errorCode == 0) {
            if (FUN_141b56b40(&iter, &done) == 0 && !done) {
                uint32_t attrs = iter.fileAttributes;
                if (TestFileAttrBit(attrs, 4) && recurse) {
                    if (_stricmp(iter.entryName, ".") != 0 && _stricmp(iter.entryName, "..") != 0) {
                        DirPathBuf_140b588b0 subBuf;
                        subBuf.dataPtr = 0;
                        subBuf.length = 0;
                        FUN_141b456b0(dirPath, iter.entryName, &subBuf);
                        const char* subPath = subBuf.dataPtr ? subBuf.dataPtr : "";
                        result = WalkDirectoryEntries_140b588b0(subPath, ctx, true);
                    }
                } else if ((attrs & 0x2a0) != 0) {
                    char fullPath[0x104];
                    FormatTextBuffer(fullPath, 0x104, "%s/%s", dirPath, iter.entryName);
                    result = FUN_140b54f60(ctx, fullPath);
                }
            }
        }
    }
    FUN_141b56a40(&iter);
    return result;
}
}   // namespace f4m_140b588b0

// @f4 0x140b58a60
namespace f4m_140b58a60 {
struct DirEntryIter_140b58a60 {
    uint64_t stateStorage[34];
    uint32_t fileAttributes;
    uint32_t metadataFields[10];
    char entryName[0x104];
    uint32_t tailFields[5];
    uint32_t errorCode;
    uint32_t alignTail;
};

struct DirPathBuf_140b58a60 {
    char inlineChars[0x108];
    const char* dataPtr;
    uint32_t length;
};

extern void FUN_141b56a10(DirEntryIter_140b58a60* self, const char* path);
extern uint32_t FUN_141b56b40(DirEntryIter_140b58a60* self, bool* outDone);
extern void FUN_141b56a40(DirEntryIter_140b58a60* self);
extern void FUN_141b456b0(const char* dir, const char* sub, DirPathBuf_140b58a60* outPath);
extern int FormatTextBuffer(char* dst, size_t dstSize, const char* fmt, ...);
extern int FUN_140b56fc0(void* ctx, const char* path);

static inline bool TestFileAttrBit(uint32_t attrs, uint32_t bit) {
    return ((attrs >> bit) & 1u) != 0;
}

// src: reasoned name (recursive directory entry walker with per-file callback)
int WalkDirectoryEntries_140b58a60(const char* dirPath, void* ctx, bool recurse) {
    int result = 1;
    DirEntryIter_140b58a60 iter;
    FUN_141b56a10(&iter, dirPath);
    if (iter.errorCode == 0) {
        bool done = false;
        while (result == 1 && !done && iter.errorCode == 0) {
            if (FUN_141b56b40(&iter, &done) == 0 && !done) {
                uint32_t attrs = iter.fileAttributes;
                if (TestFileAttrBit(attrs, 4) && recurse) {
                    if (_stricmp(iter.entryName, ".") != 0 && _stricmp(iter.entryName, "..") != 0) {
                        DirPathBuf_140b58a60 subBuf;
                        subBuf.dataPtr = 0;
                        subBuf.length = 0;
                        FUN_141b456b0(dirPath, iter.entryName, &subBuf);
                        const char* subPath = subBuf.dataPtr ? subBuf.dataPtr : "";
                        result = WalkDirectoryEntries_140b58a60(subPath, ctx, true);
                    }
                } else if ((attrs & 0x2a0) != 0) {
                    char fullPath[0x104];
                    FormatTextBuffer(fullPath, 0x104, "%s/%s", dirPath, iter.entryName);
                    result = FUN_140b56fc0(ctx, fullPath);
                }
            }
        }
    }
    FUN_141b56a40(&iter);
    return result;
}
}   // namespace f4m_140b58a60

// @f4 0x140b58c10
namespace f4m_140b58c10 {
struct DirEntryIter_140b58c10 {
    uint64_t stateStorage[34];
    uint32_t fileAttributes;
    uint32_t metadataFields[10];
    char entryName[0x104];
    uint32_t tailFields[5];
    uint32_t errorCode;
    uint32_t alignTail;
};

struct DirPathBuf_140b58c10 {
    char inlineChars[0x108];
    const char* dataPtr;
    uint32_t length;
};

extern void FUN_141b56a10(DirEntryIter_140b58c10* self, const char* path);
extern uint32_t FUN_141b56b40(DirEntryIter_140b58c10* self, bool* outDone);
extern void FUN_141b56a40(DirEntryIter_140b58c10* self);
extern void FUN_141b456b0(const char* dir, const char* sub, DirPathBuf_140b58c10* outPath);
extern int FormatTextBuffer(char* dst, size_t dstSize, const char* fmt, ...);
extern int FUN_140b57310(void* ctx, const char* path);

static inline bool TestFileAttrBit(uint32_t attrs, uint32_t bit) {
    return ((attrs >> bit) & 1u) != 0;
}

// src: reasoned name (recursive directory entry walker with per-file callback)
int WalkDirectoryEntries_140b58c10(const char* dirPath, void* ctx, bool recurse) {
    int result = 1;
    DirEntryIter_140b58c10 iter;
    FUN_141b56a10(&iter, dirPath);
    if (iter.errorCode == 0) {
        bool done = false;
        while (result == 1 && !done && iter.errorCode == 0) {
            if (FUN_141b56b40(&iter, &done) == 0 && !done) {
                uint32_t attrs = iter.fileAttributes;
                if (TestFileAttrBit(attrs, 4) && recurse) {
                    if (_stricmp(iter.entryName, ".") != 0 && _stricmp(iter.entryName, "..") != 0) {
                        DirPathBuf_140b58c10 subBuf;
                        subBuf.dataPtr = 0;
                        subBuf.length = 0;
                        FUN_141b456b0(dirPath, iter.entryName, &subBuf);
                        const char* subPath = subBuf.dataPtr ? subBuf.dataPtr : "";
                        result = WalkDirectoryEntries_140b58c10(subPath, ctx, true);
                    }
                } else if ((attrs & 0x2a0) != 0) {
                    char fullPath[0x104];
                    FormatTextBuffer(fullPath, 0x104, "%s/%s", dirPath, iter.entryName);
                    result = FUN_140b57310(ctx, fullPath);
                }
            }
        }
    }
    FUN_141b56a40(&iter);
    return result;
}
}   // namespace f4m_140b58c10

// @f4 0x140b58dc0
namespace f4m_140b58dc0 {
// FUN_140b58dc0: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140b58dc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140b58dc0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140b58dc0* FUN_140b58dc0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140b58dc0) < a_count ||
               (block = HeapAllocate_140b58dc0(a_count * sizeof(Item_140b58dc0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140b58dc0*>(block);
}
}   // namespace f4m_140b58dc0

// @f4 0x140b58e30
namespace f4m_140b58e30 {
// FUN_140b58e30: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140b58e30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140b58e30(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140b58e30* FUN_140b58e30(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140b58e30) < a_count ||
               (block = HeapAllocate_140b58e30(a_count * sizeof(Item_140b58e30))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140b58e30*>(block);
}
}   // namespace f4m_140b58e30

// @f4 0x140b58ea0
namespace f4m_140b58ea0 {
// FUN_140b58ea0: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140b58ea0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140b58ea0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140b58ea0* FUN_140b58ea0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140b58ea0) < a_count ||
               (block = HeapAllocate_140b58ea0(a_count * sizeof(Item_140b58ea0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140b58ea0*>(block);
}
}   // namespace f4m_140b58ea0

// @f4 0x140b58f10
namespace f4m_140b58f10 {
// FUN_140b58f10: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140b58f10 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140b58f10(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140b58f10* FUN_140b58f10(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140b58f10) < a_count ||
               (block = HeapAllocate_140b58f10(a_count * sizeof(Item_140b58f10))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140b58f10*>(block);
}
}   // namespace f4m_140b58f10

// @f4 0x140b58f80
namespace f4m_140b58f80 {
// FUN_140b58f80: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140b58f80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140b58f80(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140b58f80* FUN_140b58f80(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140b58f80) < a_count ||
               (block = HeapAllocate_140b58f80(a_count * sizeof(Item_140b58f80))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140b58f80*>(block);
}
}   // namespace f4m_140b58f80

// @f4 0x140b58ff0
namespace f4m_140b58ff0 {
// FUN_140b58ff0: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140b58ff0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140b58ff0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140b58ff0* FUN_140b58ff0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140b58ff0) < a_count ||
               (block = HeapAllocate_140b58ff0(a_count * sizeof(Item_140b58ff0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140b58ff0*>(block);
}
}   // namespace f4m_140b58ff0
