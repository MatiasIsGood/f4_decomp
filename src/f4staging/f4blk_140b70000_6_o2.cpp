// src/f4staging/f4blk_140b70000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"
#include <new>

// @f4 0x140b760e0
namespace f4m_140b760e0 {
struct DirEntryIter_140b760e0 {
    uint64_t stateStorage[34];
    uint32_t fileAttributes;
    uint32_t metadataFields[10];
    char entryName[0x104];
    uint32_t tailFields[5];
    uint32_t errorCode;
    uint32_t alignTail;
};

struct DirPathBuf_140b760e0 {
    char inlineChars[0x108];
    const char* dataPtr;
    uint32_t length;
};

extern void FUN_141b56a10(DirEntryIter_140b760e0* self, const char* path);
extern uint32_t FUN_141b56b40(DirEntryIter_140b760e0* self, bool* outDone);
extern void FUN_141b56a40(DirEntryIter_140b760e0* self);
extern void FUN_141b456b0(const char* dir, const char* sub, DirPathBuf_140b760e0* outPath);
extern int FormatTextBuffer(char* dst, size_t dstSize, const char* fmt, ...);
extern int FUN_140b70130(void* ctx, const char* path);

static inline bool TestFileAttrBit(uint32_t attrs, uint32_t bit) {
    return ((attrs >> bit) & 1u) != 0;
}

// src: reasoned name (recursive directory entry walker with per-file callback)
int WalkDirectoryEntries_140b760e0(const char* dirPath, void* ctx, bool recurse) {
    int result = 1;
    DirEntryIter_140b760e0 iter;
    FUN_141b56a10(&iter, dirPath);
    if (iter.errorCode == 0) {
        bool done = false;
        while (result == 1 && !done && iter.errorCode == 0) {
            if (FUN_141b56b40(&iter, &done) == 0 && !done) {
                uint32_t attrs = iter.fileAttributes;
                if (TestFileAttrBit(attrs, 4) && recurse) {
                    if (_stricmp(iter.entryName, ".") != 0 && _stricmp(iter.entryName, "..") != 0) {
                        DirPathBuf_140b760e0 subBuf;
                        subBuf.dataPtr = 0;
                        subBuf.length = 0;
                        FUN_141b456b0(dirPath, iter.entryName, &subBuf);
                        const char* subPath = subBuf.dataPtr ? subBuf.dataPtr : "";
                        result = WalkDirectoryEntries_140b760e0(subPath, ctx, true);
                    }
                } else if ((attrs & 0x2a0) != 0) {
                    char fullPath[0x104];
                    FormatTextBuffer(fullPath, 0x104, "%s/%s", dirPath, iter.entryName);
                    result = FUN_140b70130(ctx, fullPath);
                }
            }
        }
    }
    FUN_141b56a40(&iter);
    return result;
}
}   // namespace f4m_140b760e0

// @f4 0x140b76290
namespace f4m_140b76290 {
struct DirEntryIter_140b76290 {
    uint64_t stateStorage[34];
    uint32_t fileAttributes;
    uint32_t metadataFields[10];
    char entryName[0x104];
    uint32_t tailFields[5];
    uint32_t errorCode;
    uint32_t alignTail;
};

struct DirPathBuf_140b76290 {
    char inlineChars[0x108];
    const char* dataPtr;
    uint32_t length;
};

extern void FUN_141b56a10(DirEntryIter_140b76290* self, const char* path);
extern uint32_t FUN_141b56b40(DirEntryIter_140b76290* self, bool* outDone);
extern void FUN_141b56a40(DirEntryIter_140b76290* self);
extern void FUN_141b456b0(const char* dir, const char* sub, DirPathBuf_140b76290* outPath);
extern int FormatTextBuffer(char* dst, size_t dstSize, const char* fmt, ...);
extern int FUN_140b749c0(void* ctx, const char* path);

static inline bool TestFileAttrBit(uint32_t attrs, uint32_t bit) {
    return ((attrs >> bit) & 1u) != 0;
}

// src: reasoned name (recursive directory entry walker with per-file callback)
int WalkDirectoryEntries_140b76290(const char* dirPath, void* ctx, bool recurse) {
    int result = 1;
    DirEntryIter_140b76290 iter;
    FUN_141b56a10(&iter, dirPath);
    if (iter.errorCode == 0) {
        bool done = false;
        while (result == 1 && !done && iter.errorCode == 0) {
            if (FUN_141b56b40(&iter, &done) == 0 && !done) {
                uint32_t attrs = iter.fileAttributes;
                if (TestFileAttrBit(attrs, 4) && recurse) {
                    if (_stricmp(iter.entryName, ".") != 0 && _stricmp(iter.entryName, "..") != 0) {
                        DirPathBuf_140b76290 subBuf;
                        subBuf.dataPtr = 0;
                        subBuf.length = 0;
                        FUN_141b456b0(dirPath, iter.entryName, &subBuf);
                        const char* subPath = subBuf.dataPtr ? subBuf.dataPtr : "";
                        result = WalkDirectoryEntries_140b76290(subPath, ctx, true);
                    }
                } else if ((attrs & 0x2a0) != 0) {
                    char fullPath[0x104];
                    FormatTextBuffer(fullPath, 0x104, "%s/%s", dirPath, iter.entryName);
                    result = FUN_140b749c0(ctx, fullPath);
                }
            }
        }
    }
    FUN_141b56a40(&iter);
    return result;
}
}   // namespace f4m_140b76290

// @f4 0x140b76440
namespace f4m_140b76440 {
// FUN_140b76440: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140b76440 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140b76440(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140b76440* FUN_140b76440(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140b76440) < a_count ||
               (block = HeapAllocate_140b76440(a_count * sizeof(Item_140b76440))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140b76440*>(block);
}
}   // namespace f4m_140b76440

// @f4 0x140b764b0
namespace f4m_140b764b0 {
// FUN_140b764b0: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140b764b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140b764b0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140b764b0* FUN_140b764b0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140b764b0) < a_count ||
               (block = HeapAllocate_140b764b0(a_count * sizeof(Item_140b764b0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140b764b0*>(block);
}
}   // namespace f4m_140b764b0

// @f4 0x140b76760
namespace f4m_140b76760 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b76760(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b76760

// @f4 0x140b76780
namespace f4m_140b76780 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b76780(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b76780

// @f4 0x140b767a0
namespace f4m_140b767a0 {
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern bool FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries_140b767a0(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    FUN_141b10fd0(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    FUN_141b10d50(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace f4m_140b767a0

// @f4 0x140b76800
namespace f4m_140b76800 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b76800(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b76800

// @f4 0x140b76820
namespace f4m_140b76820 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b76820Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown140b76820Functor& functor, uint32_t count, uint32_t itemSize);

// A heap string (BSStringT<char>).  src: PC_PDB_2019 (layout)
struct Unknown140b76820String {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

namespace BSPlatform {
namespace BSUserContent {

// The release notes of a piece of user content.  src: PC_PDB_2019 (layout)
class ReleaseNote {
public:
    Unknown140b76820String sDescription;
    Unknown140b76820String sVersionName;
    Unknown140b76820String sPublished;
    Unknown140b76820String sUpdated;
    Unknown140b76820String sId;
    int iVersion;
};

}
}

// A BSTArray<BSPlatform::BSUserContent::ReleaseNote> on the heap allocator.  src: PC_PDB_2019 0x140b76820
class Unknown140b76820 {
public:
    // The copy constructor.  src: PC_PDB_2019 0x140b76820
    Unknown140b76820* FUN_140b76820(const Unknown140b76820& aCopy);

    // ConstructItems: copy-constructs count items at index.  src: PC_PDB_2019 0x140b753a0
    void FUN_140b753a0(uint32_t index, uint32_t count, const BSPlatform::BSUserContent::ReleaseNote& item);

    const BSPlatform::BSUserContent::ReleaseNote* begin() const
    {
        const BSPlatform::BSUserContent::ReleaseNote* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const BSPlatform::BSUserContent::ReleaseNote*>(allocator.data);
        }
        return first;
    }
    const BSPlatform::BSUserContent::ReleaseNote* end() const
    {
        const BSPlatform::BSUserContent::ReleaseNote* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const BSPlatform::BSUserContent::ReleaseNote*>(allocator.data) + base.size;
        }
        return last;
    }

    void InitialReserve(uint32_t count)
    {
        Unknown140b76820Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(BSPlatform::BSUserContent::ReleaseNote));
    }

    void Add(const BSPlatform::BSUserContent::ReleaseNote& item)
    {
        Unknown140b76820Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSPlatform::BSUserContent::ReleaseNote));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            FUN_140b753a0(index, 1, item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown140b76820* Unknown140b76820::FUN_140b76820(const Unknown140b76820& aCopy)
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    InitialReserve(aCopy.base.size);
    const BSPlatform::BSUserContent::ReleaseNote* item = aCopy.begin();
    const BSPlatform::BSUserContent::ReleaseNote* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_140b76820

// @f4 0x140b76910
namespace f4m_140b76910 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b76910Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown140b76910;

void FUN_141b10fd0(Unknown140b76910* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10d50(BSTArrayBase* base, Unknown140b76910Functor& functor, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown140b76910Iterator {
public:
    explicit Unknown140b76910Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140b76910Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140b76910Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of 32-bit values on the heap allocator.
class Unknown140b76910 {
public:
    Unknown140b76910(const Unknown140b76910& other);

    Unknown140b76910Iterator<const uint32_t> begin() const
    {
        const uint32_t* first = nullptr;
        if (base.size) {
            first = static_cast<const uint32_t*>(allocator.data);
        }
        return Unknown140b76910Iterator<const uint32_t>(first);
    }
    Unknown140b76910Iterator<const uint32_t> end() const
    {
        const uint32_t* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const uint32_t*>(allocator.data) + base.size;
        }
        return Unknown140b76910Iterator<const uint32_t>(last);
    }

    void Reserve(uint32_t count)
    {
        Unknown140b76910Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, 4);
        functor.vtable = DAT_142c496c8;
    }

    void Push(const uint32_t& item)
    {
        Unknown140b76910Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 4);
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<uint32_t*>(allocator.data) + index) uint32_t(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies another array: reserves its count, then adds its items one by one.
Unknown140b76910::Unknown140b76910(const Unknown140b76910& other)
{
    FUN_141b10fd0(this);
    FUN_141b10d00(&base);
    Reserve(other.base.size);
    for (auto& item : other) {
        Push(item);
    }
}
}   // namespace f4m_140b76910

// @f4 0x140b76a00
namespace f4m_140b76a00 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b76a00Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown140b76a00;

void FUN_141b10fd0(Unknown140b76a00* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10d50(BSTArrayBase* base, Unknown140b76a00Functor& functor, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown140b76a00Iterator {
public:
    explicit Unknown140b76a00Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140b76a00Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140b76a00Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of 32-bit values on the heap allocator.
class Unknown140b76a00 {
public:
    Unknown140b76a00(const Unknown140b76a00& other);

    Unknown140b76a00Iterator<const uint32_t> begin() const
    {
        const uint32_t* first = nullptr;
        if (base.size) {
            first = static_cast<const uint32_t*>(allocator.data);
        }
        return Unknown140b76a00Iterator<const uint32_t>(first);
    }
    Unknown140b76a00Iterator<const uint32_t> end() const
    {
        const uint32_t* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const uint32_t*>(allocator.data) + base.size;
        }
        return Unknown140b76a00Iterator<const uint32_t>(last);
    }

    void Reserve(uint32_t count)
    {
        Unknown140b76a00Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, 4);
        functor.vtable = DAT_142c496c8;
    }

    void Push(const uint32_t& item)
    {
        Unknown140b76a00Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 4);
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<uint32_t*>(allocator.data) + index) uint32_t(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies another array: reserves its count, then adds its items one by one.
Unknown140b76a00::Unknown140b76a00(const Unknown140b76a00& other)
{
    FUN_141b10fd0(this);
    FUN_141b10d00(&base);
    Reserve(other.base.size);
    for (auto& item : other) {
        Push(item);
    }
}
}   // namespace f4m_140b76a00

// @f4 0x140b76af0
namespace f4m_140b76af0 {
extern "C" void FUN_141b10fd0(void* self);
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_141b10d50(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142c4a948;

struct BSTArray_1400a7ca0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
    void* allocator;
};

extern "C" BSTArray_1400a7ca0* FUN_140b76af0(BSTArray_1400a7ca0* self, uint32_t count)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->size);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &DAT_142c4a948;
    functor.allocator = self;
    FUN_141b10d50(&self->size, &functor, count, 4);
    return self;
}
}   // namespace f4m_140b76af0

// @f4 0x140b76d20
namespace f4m_140b76d20 {
struct CreationText {

  char *data;
  unsigned short length, capacity;
  void FUN_140044040(const char *value, unsigned length);
  CreationText(const CreationText &other) throw()
      : data(0), length(0), capacity(0) {
    FUN_140044040(other.data ? other.data : "", 0);
  }
};

struct CreationFileList {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  void FUN_140b59cf0(const CreationFileList &other);
  CreationFileList(const CreationFileList &other) throw() {
    FUN_140b59cf0(other);
  }
};
struct CreationCategoryList {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  void FUN_140b59bb0(const CreationCategoryList &other);
  CreationCategoryList(const CreationCategoryList &other) throw() {
    FUN_140b59bb0(other);
  }
};

struct CreationImageList {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  void FUN_140b76910(const CreationImageList &other);
  CreationImageList(const CreationImageList &other) throw() {
    FUN_140b76910(other);
  }
};
struct CreationAttachmentList {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  void FUN_140b76a00(const CreationAttachmentList &other);
  CreationAttachmentList(const CreationAttachmentList &other) throw() {
    FUN_140b76a00(other);
  }
};
struct CreationVersionList {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  void FUN_140b76820(const CreationVersionList &other);
  CreationVersionList(const CreationVersionList &other) throw() {
    FUN_140b76820(other);
  }
};

struct ReleaseInfo {
  CreationText version;
  unsigned __int64 published;
};
struct CreationEntry {
  unsigned char type;
  CreationText title;
  CreationText description;
  CreationText author;
  CreationText identifier;
  CreationText thumbnail;
  unsigned category;
  unsigned revision;
  bool enabled;
  bool available;
  bool featured;
  CreationText platform;
  unsigned rating;
  unsigned ratingCount;
  unsigned price;
  unsigned __int64 contentId;
  unsigned credits;
  unsigned size;
  unsigned downloads;
  unsigned endorsements;
  unsigned major;
  unsigned minor;
  unsigned patch;
  ReleaseInfo release;
  CreationFileList files;
  CreationImageList images;
  CreationCategoryList categories;
  CreationCategoryList tags;
  CreationAttachmentList attachments;
  CreationVersionList versions;
  CreationEntry(const CreationEntry &);
};
// src: REASONED, creation catalog entry with version and publication metadata.
CreationEntry::CreationEntry(const CreationEntry &other)
    : type(other.type), title(other.title), description(other.description),
      author(other.author), identifier(other.identifier),
      thumbnail(other.thumbnail), category(other.category),
      revision(other.revision), enabled(other.enabled),
      available(other.available), featured(other.featured),
      platform(other.platform), rating(other.rating),
      ratingCount(other.ratingCount), price(other.price),
      contentId(other.contentId), credits(other.credits), size(other.size),
      downloads(other.downloads), endorsements(other.endorsements),
      major(other.major), minor(other.minor), patch(other.patch),
      release(other.release), files(other.files), images(other.images),
      categories(other.categories), tags(other.tags),
      attachments(other.attachments), versions(other.versions) {}
}   // namespace f4m_140b76d20

// @f4 0x140b76f90
namespace f4m_140b76f90 {
struct ArrayHeap;
struct ArrayCount;
struct Query;
struct Callback;
void FUN_141b10fd0(ArrayHeap* heap) throw();
void FUN_141b10d00(ArrayCount* count) throw();

// src: RTTI ModManager::CategorySearchRequest
extern void* DAT_142d204c8[];

// src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { FUN_141b10fd0(this); }
};

// src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { FUN_141b10d00(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// The base request: query, category, request code and callback.  src: reasoned name
struct Request {
    void** vtable;
    Query* query;
    int category;
    uint32_t code;
    Callback* callback;
    Request(int c, Query* q, Callback* cb) : query(q), category(c), code(0x145), callback(cb) {}
};

// src: RTTI ModManager::CategorySearchRequest
struct CategorySearchRequestHead : Request {
    CategorySearchRequestHead(int c, Query* q, Callback* cb) : Request(c, q, cb) { vtable = DAT_142d204c8; }
};

// src: RTTI ModManager::CategorySearchRequest
struct CategorySearchRequest : CategorySearchRequestHead {
    uint32_t page;
    Array results;

    CategorySearchRequest(int category, Query* query, Callback* callback);
};

CategorySearchRequest::CategorySearchRequest(int category, Query* query, Callback* callback)
    : CategorySearchRequestHead(category, query, callback), page(0)
{
}
}   // namespace f4m_140b76f90
