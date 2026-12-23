// src/f4staging/f4blk_141b70000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <atomic>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141b740c0
namespace f4m_141b740c0 {
struct ArchiveStream;
struct ArchiveStreamMethods {
  void *lifetimeAndOpen[6];
  unsigned (*read)(ArchiveStream *, void *, size_t, size_t *);
  void *writeAndPosition[2];
  unsigned (*seek)(ArchiveStream *, size_t, unsigned, size_t *);
};
struct ArchiveStream {
  ArchiveStreamMethods *methods;
  unsigned size, flags;
  unsigned read(void *buffer, size_t length, size_t &actual) {
    return flags & 1 ? 8 : methods->read(this, buffer, length, &actual);
  }
};
struct ArchiveBuffer {
  char *data;
  void FUN_141b0ec90();
  void FUN_141b0ecc0(size_t, unsigned);
  void FUN_141b0ed40();
  void swap(ArchiveBuffer &other) {
    char *old = data;
    data = other.data;
    other.data = old;
  }
};
struct FolderRecord {
  unsigned __int64 hash;
  unsigned fileCount, offset;
};
struct ArchiveDirectory {
  unsigned signature, version, offset, flags, folderCount, fileCount;
  unsigned folderNameSize, fileNameSize;
  unsigned short archiveType, reserved;
  unsigned GetFileNamesLength() const { return fileNameSize; }
  void *owner;
  ArchiveBuffer folders, names;
  FolderRecord *folderList;
  char *folderNames, *fileNames, *fileRecords;
  unsigned result;
  ArchiveDirectory *FUN_141b740c0(ArchiveStream **, bool);
  void FUN_141b69a30();
};
ArchiveDirectory *ArchiveDirectory::FUN_141b740c0(ArchiveStream **input,
                                                  bool namesOnly) {
  ArchiveDirectory *directory = this;
  directory->FUN_141b69a30();
  directory->owner = 0;
  directory->folders.FUN_141b0ec90();
  directory->names.FUN_141b0ec90();
  directory->folderList = 0;
  directory->folderNames = 0;
  directory->fileNames = 0;
  directory->fileRecords = 0;
  size_t actual = 0;
  (*input)->methods->seek(*input, 0, 0, &actual);
  unsigned result = (*input)->read(directory, 36, actual);
  if (!result) {
    ArchiveBuffer folders;
    folders.FUN_141b0ecc0(sizeof(FolderRecord) * directory->folderCount, 8);
    result = (*input)->flags & 1
                 ? 8
                 : (*input)->methods->read(
                       *input, folders.data,
                       sizeof(FolderRecord) * directory->folderCount, &actual);
    if (!result) {
      directory->folderList = reinterpret_cast<FolderRecord *>(folders.data);
      size_t bytes =
          directory->folderNameSize + directory->GetFileNamesLength();
      if (!namesOnly)
        for (unsigned i = 0; i < directory->folderCount; ++i)
          bytes += 20ull * directory->folderList[i].fileCount;
      ArchiveBuffer names;
      names.FUN_141b0ecc0(bytes, 8);
      char *folder = names.data;
      char *fileNames = folder + directory->folderNameSize;
      char *files = 0;
      directory->folderNames = folder;
      directory->fileNames = fileNames;
      if (!namesOnly)
        files = directory->fileRecords =
            directory->fileNames + directory->GetFileNamesLength();
      for (unsigned i = 0; i < directory->folderCount && !result; ++i) {
        unsigned char length = 0;
        result = (*input)->read(&length, sizeof(length), actual);
        if (!result) {
          result = (*input)->read(folder, length, actual);
          if (!result) {
            folder += length;
            ArchiveStream *stream = *input;
            if (namesOnly) {
              size_t span = 16ull * directory->folderList[i].fileCount;
              result = stream->methods->seek(stream, span, 1, &actual);
            } else {
              result = stream->read(
                  files, 16ull * directory->folderList[i].fileCount, actual);
              files += 16ull * directory->folderList[i].fileCount;
            }
          }
        }
      }
      if (!result) {
        result = (*input)->flags & 1
                     ? 8
                     : (*input)->methods->read(*input, directory->fileNames,
                                               directory->GetFileNamesLength(),
                                               &actual);
        if (!result) {
          names.swap(directory->names);
          folders.swap(directory->folders);
        }
      }
      names.FUN_141b0ed40();
    }
    folders.FUN_141b0ed40();
  }
  directory->result = result;
  return directory;
}
}   // namespace f4m_141b740c0

// @f4 0x141b743b0
namespace f4m_141b743b0 {
struct Pair10 {
    uint64_t a;
    uint64_t b;
    Pair10() : a(0), b(0) {}
};

struct Cursor16 {
    Pair10 slots[16];
    uint64_t vals[8];
    uint32_t depth140;
    Cursor16();
};

// src: PC_PDB_2019 0x141b743b0
Cursor16::Cursor16() : depth140(0) {
    memset(vals, 0, sizeof(vals));
}
}   // namespace f4m_141b743b0

// @f4 0x141b74420
namespace f4m_141b74420 {
extern "C" void FUN_141b743b0(void* self);

// The base part of the object.  src: reasoned name
struct BaseObject {
    unsigned char unknown000[0x148];  // 0x000

    BaseObject();
};

// The counter block at 0x148.  src: reasoned name
struct Counters {
    uint64_t first;   // 0x00
    uint32_t second;  // 0x08
    uint32_t flags;   // 0x0c
};

// The small object constructed at 0x168 into the owning object.  src: reasoned name
struct Member168 {
    void* unknown00;  // 0x00
};

extern "C" void FUN_141b41ca0(Member168* member);

inline BaseObject::BaseObject()
{
    FUN_141b743b0(this);
}

// Clears the running counters of the block.  src: reasoned name
inline void ClearCounters(Counters& counters)
{
    counters.first = 0;
    counters.second = 0;
}

// The object being built.  src: reasoned name
struct BuilderObject : BaseObject {
    Counters counters;               // 0x148
    unsigned char unknown158[0x10];  // 0x158
    Member168 member168;             // 0x168
    void* arg170;                    // 0x170

    BuilderObject(void* arg);
};

// Builds the object: clears the counters, sets the default flags, builds the member
// and stores the argument.  src: reasoned name
BuilderObject::BuilderObject(void* arg)
{
    ClearCounters(counters);
    counters.flags = 0x100000;
    FUN_141b41ca0(&member168);
    arg170 = arg;
}
}   // namespace f4m_141b74420

// @f4 0x141b74470
namespace f4m_141b74470 {
struct Member168
{
	char data[0x8];
};

struct Object
{
	char pad00[0x148];
	volatile unsigned __int64 u148;
	volatile unsigned int u150;
	volatile unsigned int u154;
	char pad158[0x10];
	Member168 k168;
};
void FUN_141b743b0(Object* apThis);
void FUN_141b41ca0(void* apThis);

Object* FUN_141b74470(Object* apThis)
{
	FUN_141b743b0(apThis);
	apThis->u148 = 0;
	apThis->u150 = 0;
	apThis->u154 = 0x100000;
	FUN_141b41ca0(&apThis->k168);
	return apThis;
}
}   // namespace f4m_141b74470

// @f4 0x141b744b0
namespace f4m_141b744b0 {
extern "C" void FUN_141b0ecc0(void* self, uint32_t size, uint32_t align);

struct FUN_141b744b0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" FUN_141b744b0_Struct* FUN_141b744b0(FUN_141b744b0_Struct* self, uint64_t param)
{
    FUN_141b0ecc0(self, 0x100000, 8);
    self->unk08 = 0;
    self->unk10 = param;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk18 = param;
    self->unk20 = 0;
    self->unk28 = 0;
    return self;
}
}   // namespace f4m_141b744b0

// @f4 0x141b74590
namespace f4m_141b74590 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct Cls_141b74590 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint16_t unk0e;
    uint8_t unk10[0x10];
    uint8_t unk20[0x10];
};

extern "C" Cls_141b74590* FUN_141b74590(Cls_141b74590* self, const Cls_141b74590* other)
{
    self->unk00 = other->unk00;
    self->unk04 = other->unk04;
    self->unk08 = other->unk08;
    self->unk0c = other->unk0c;
    self->unk0d = other->unk0d;
    self->unk0e = other->unk0e;
    FUN_141b41d70(&self->unk20, &other->unk20);
    if (other->unk0e != 0) {
        uint8_t* dst = self->unk10;
        if (dst != nullptr) {
            *reinterpret_cast<uint64_t*>(dst) = *reinterpret_cast<const uint64_t*>(other->unk10);
            *reinterpret_cast<uint64_t*>(dst + 8) = *reinterpret_cast<const uint64_t*>(other->unk10 + 8);
        }
    } else {
        uint8_t* dst = self->unk10;
        if (dst != nullptr) {
            *reinterpret_cast<uint64_t*>(dst) = *reinterpret_cast<const uint64_t*>(other->unk10);
            FUN_141b41d70(dst + 8, other->unk10 + 8);
        }
    }
    return self;
}
}   // namespace f4m_141b74590

// @f4 0x141b74630
namespace f4m_141b74630 {
extern "C" void FUN_141b41ca0(void* self);

struct Cls_141b74630 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" Cls_141b74630* FUN_141b74630(Cls_141b74630* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x20;
    *reinterpret_cast<void**>(p - 0x20) = nullptr;
    *reinterpret_cast<uint32_t*>(p - 0x18) = 0;
    *reinterpret_cast<uint32_t*>(p - 0x14) = 0x100000;
    FUN_141b41ca0(p);
    return self;
}
}   // namespace f4m_141b74630

// @f4 0x141b746e0
namespace f4m_141b746e0 {
extern "C" const uint8_t DAT_142e136d0[];
extern "C" const uint8_t DAT_142e136e8[];

class BSReadWriteLock {
public:
    BSReadWriteLock() throw();
    volatile uint32_t uiThread;
    volatile uint32_t uiLockCount;
};

class BSBTreeFile {
public:
    class MemoryPager {
    public:
        bool AcquireRoot(void*& arpRoot, uint64_t& aruiOffset, uint32_t& aruiCreated) throw();
    };
};

enum EventResult { kContinue = 0, kStop = 1 };

template <class Traits>
class BSTSmallIndexScatterTable {
public:
    BSTSmallIndexScatterTable(unsigned short ausSize) throw();
    uint8_t data[0x20];
};

template <class T, class Policy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    T* pObject;
};
struct BSTSmartPointerIntrusiveRefCount {};

template <class A, class B>
struct BSTSmallIndexScatterTableTraits {};

namespace BSResource {

struct Stream;
class AsyncStream;

struct ID {
public:
    ID() : file(0), ext(0), dir(0) {}
    uint32_t file;
    uint32_t ext;
    uint32_t dir;
};

namespace Archive2 {

class RegisteredEvent {};
struct ClearRegistryEvent {};

struct IndexVtblBase {
    void* Vtbl[2];
    IndexVtblBase() throw()
    {
        Vtbl[0] = (void*)DAT_142e136d0;
        Vtbl[1] = (void*)DAT_142e136e8;
    }
};

class Index : public IndexVtblBase {
public:
    class Pager : public BSBTreeFile::MemoryPager {
    public:
        uint32_t unk;
    };

    struct NameIDAccess {};

    struct Tree {
        Pager* pPager;
        void* pRoot;
        uint64_t uiRootOffset;
        uint32_t uiUnk;
        uint32_t uiHeight;

        Tree(Pager* apPager)
        {
            pPager = apPager;
            (&pRoot)[0] = 0;
            uiRootOffset = 0;
            uiUnk = 0;
            uiHeight = 0;
            void* root = 0;
            uint32_t created = 0;
            bool acquired = pPager->AcquireRoot(root, uiRootOffset, created);
            pRoot = root;
            if (created) {
                *(uint32_t*)((char*)root + 0xFFC) = 0x80000000;
            }
            uiHeight += acquired;
        }
    };

    Index(Pager* apPager);

    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<ID*, NameIDAccess> > NameTable;
    BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> DataFileA[256];
    BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount> AsyncDataFileA[256];
    ID DataFileNameIDA[256];
    uint32_t DataFileCount;
    Tree Tr;
    BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x141b746e0
Index::Index(Pager* apPager)
    : NameTable(512)
    , DataFileCount(0)
    , Tr(apPager)
    , Lock()
{
    (void)*(uint64_t*)&Lock;
}

}
}
}   // namespace f4m_141b746e0

// @f4 0x141b74860
namespace f4m_141b74860 {
struct Arg1;
struct Object;

struct Member8_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	Member8_Arg1 k8;
};

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
};

void FUN_141b41e40(void*, void*);

Object* FUN_141b74860(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	FUN_141b41e40(&apThis->k8, &apArg1->k8);
	apArg1->u0 = 0;
	return apThis;
}
}   // namespace f4m_141b74860

// @f4 0x141b748a0
namespace f4m_141b748a0 {
// Reference-counted pointer member: its assignment operator keeps the count in
// the header ahead of the pointee.
struct RefPtr {
    void* pointee;
};

// Assigns the reference-counted pointer member at offset 8 from another object.
void FUN_141b41d70(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
RefCountedHolder* FUN_141b748a0(RefCountedHolder* self, const RefCountedHolder* rhs)
{
    self->unk00 = rhs->unk00;
    FUN_141b41d70(&self->unk08, &rhs->unk08);
    return self;
}
}   // namespace f4m_141b748a0

// @f4 0x141b748d0
namespace f4m_141b748d0 {
void FUN_141b41d70(void*, void*);

void* FUN_141b748d0(void* apArg1, void* apArg2, void* apArg3)
{
    *reinterpret_cast<void**>(apArg1) = apArg2;
    void* temp = apArg1;
    apArg1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    apArg2 = apArg3;
    FUN_141b41d70(apArg1, apArg2);
    return temp;
}
}   // namespace f4m_141b748d0

// @f4 0x141b74900
namespace f4m_141b74900 {
void FUN_141b10fd0(BSTArrayHeapAllocator*) throw();
void FUN_141b10d00(BSTArrayBase*) throw();

struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    void Initialize() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&entries);
    }
};

struct IndexSet {
    union { volatile BSSpinLock lock; volatile uint64_t lockState; };

    ArrayStorage readers;
    ArrayStorage requests;
    ArrayStorage entries;
    bool active;

    IndexSet() {
        lock.owningThread = 0;
        lock.lockCount = 0;
        (void)lockState;
        readers.Initialize();
        requests.Initialize();
        entries.Initialize();
        active = false;
    }
};

struct CacheInterface {
    void* state;
};

struct ArchiveContext {
    void* state;
    CacheInterface cache;
    unsigned char data[0x1c50];
};

void FUN_141b59d90(uint32_t*, uint32_t, uint32_t);
void FUN_141b746e0(ArchiveContext*, uint32_t*);
void FUN_141b7b0a0(IndexSet*, ArchiveContext*);
void FUN_141b7aef0(IndexSet*, CacheInterface*);
extern const char DAT_1436f1284[], DAT_142e13768[];

namespace BSResource {
namespace Archive2 {
class Manager;
}
}

extern BSResource::Archive2::Manager* DAT_145c05fe8;

class __declspec(novtable) CacheLocationBase_FUN_141b8ced0 {
public:
    CacheLocationBase_FUN_141b8ced0(const char*) throw();
    virtual void Open() = 0;
};

namespace BSResource {
namespace Archive2 {
struct ArchivePrefix {
    ArchivePrefix(Manager* owner) {
        DAT_145c05fe8 = owner;
        FUN_141b59d90(&limit, 0, 4096);
        FUN_141b746e0(&context, &limit);
    }

    unsigned char state[4];
    uint32_t limit;
    ArchiveContext context;
};

struct CacheData {
    CacheData() {
        cachePath = DAT_1436f1284;
        cacheOffsets[0] = cacheOffsets[1] = 0;
        cacheOffsets[2] = 0;
        cacheOwner = 0;
        cacheEntries.Initialize();
    }

    unsigned char cacheState[0xc];
    uint32_t cacheOffsets[3];
    const char* cachePath;
    unsigned char locationState[8];
    void* cacheOwner;
    ArrayStorage cacheEntries;
};

class Manager : private ArchivePrefix { // src: nested MemoryCacheLocation vtable
public:
    Manager();

private:
    class MemoryCacheLocation : public CacheLocationBase_FUN_141b8ced0 {
    public:
        MemoryCacheLocation(const char* name) throw() : CacheLocationBase_FUN_141b8ced0(name) {}
        virtual void Open();
    };

    IndexSet primary;
    IndexSet secondary;
    IndexSet deferred;
    IndexSet cached;
    CacheData cacheData;
    MemoryCacheLocation cacheLocation;
};

Manager::Manager() : ArchivePrefix(this), cacheLocation(DAT_142e13768) {
    FUN_141b7b0a0(&primary, &context);
    ArchiveContext* archive = &context;
    FUN_141b7aef0(&cached, archive ? &context.cache : 0);
}
}
}
}   // namespace f4m_141b74900

// @f4 0x141b74b40
namespace f4m_141b74b40 {
struct Object;

struct Object
{
	void** pVtable;
};

extern char DAT_142e13768[];
extern void* DAT_142e13708[];
void FUN_141b8ced0(Object*, void*);

Object* FUN_141b74b40(Object* apThis)
{
	FUN_141b8ced0(apThis, DAT_142e13768);
	apThis->pVtable = DAT_142e13708;
	return apThis;
}
}   // namespace f4m_141b74b40

// @f4 0x141b74bc0
namespace f4m_141b74bc0 {
void FUN_141b59d90(void*, void*, int);

void* FUN_141b74bc0(void* apArg1, void* apArg2)
{
    FUN_141b59d90(apArg1, apArg2, 0x1000);
    return apArg1;
}
}   // namespace f4m_141b74bc0

// @f4 0x141b74be0
namespace f4m_141b74be0 {
extern "C" void* FUN_141b486e0(void* self);
extern "C" void* FUN_142936d38(void* dst, int val, size_t size);

struct Cls_141b74be0 {
    uint8_t unk00[0x58];
    void* unk58;
    void* unk60;
    void* unk68;
    uint8_t unk70[8];
    void* unk78;
    void* unk80;
    void* unk88;
    uint32_t unk90;
    uint32_t unk94;
    uint32_t unk98;
    uint32_t unk9c;
    uint32_t unka0;
    uint32_t unka4;
    uint32_t unka8;
    uint32_t unkac;
};

extern "C" Cls_141b74be0* FUN_141b74be0(Cls_141b74be0* self, void* ptr, uint32_t width, uint32_t height, uint32_t a5, uint32_t a6)
{
    uint32_t r10d = width * height;
    self->unk68 = static_cast<uint8_t*>(ptr) + r10d;
    self->unk78 = FUN_141b486e0(self);
    self->unk90 = width;
    self->unk94 = a5;
    self->unk98 = 0;
    self->unk9c = a6;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unka0 = a6;
    self->unka4 = 0;
    self->unka8 = 0;
    self->unkac = 0;
    self->unk58 = ptr;
    void* rax = nullptr;
    if (height != 1) {
        rax = static_cast<uint8_t*>(ptr) + width;
    }
    self->unk80 = nullptr;
    self->unk88 = nullptr;
    self->unk60 = rax;
    FUN_142936d38(self, 0, 0x58);
    return self;
}
}   // namespace f4m_141b74be0

// @f4 0x141b74d30
namespace f4m_141b74d30 {
// BSResource::Archive2::DataReader::StringLoader constructor.
// src: PDB 1.10.155 (StringLoader::StringLoader)

namespace MemoryManager {
class AutoScrapBuffer {
public:
    AutoScrapBuffer(unsigned __int64 size, unsigned __int64 alignment);
    void* buffer;
};
}

namespace BSResource {

class Stream;

enum ErrorCode {
    kErrorCode_None = 0,
};

}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    T* pointer;
};

namespace BSResource {
namespace Archive2 {
namespace DataReader {

class StringLoader {
public:
    StringLoader(const BSTSmartPointer<Stream>& stream, void* data, unsigned int size);
    ErrorCode NextString(const BSTSmartPointer<Stream>& stream);

    MemoryManager::AutoScrapBuffer buffer;  // 0x0000
    BSTSmartPointer<Stream> streamData;     // 0x0008
    void* begin;                            // 0x0010
    void* cursor;                           // 0x0018
    unsigned __int64 unknown20;             // 0x0020
    unsigned __int64 unknown28;             // 0x0028
    unsigned char unknown30[0x104];         // 0x0030
    unsigned int size;                      // 0x0134
    unsigned int unknown138;                // 0x0138
};

}
}
}

BSResource::Archive2::DataReader::StringLoader::StringLoader(
    const BSTSmartPointer<BSResource::Stream>& a_stream, void* a_data, unsigned int a_size)
    : buffer(0x100000, 8)
{
    begin = a_data;
    cursor = a_data;
    unknown20 = 0;
    unknown28 = 0;
    size = a_size;
    unknown138 = 0;
    NextString(a_stream);
}
}   // namespace f4m_141b74d30

// @f4 0x141b74e70
namespace f4m_141b74e70 {
struct BSTEventSinkBSResource_ArchiveRegisteredEvent;  // BSTEventSink<BSResource::ArchiveRegisteredEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141b74e70();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray::FUN_141b74e70()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141b74e70

// @f4 0x141b74eb0
namespace f4m_141b74eb0 {
struct BSTEventSinkBSResource_Archive2_ClearRegistryEvent;  // BSTEventSink<BSResource::Archive2::ClearRegistryEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141b74eb0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray::FUN_141b74eb0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141b74eb0

// @f4 0x141b74ef0
namespace f4m_141b74ef0 {
struct BSTEventSinkBSResource_Archive2_RegisteredEvent;  // BSTEventSink<BSResource::Archive2::RegisteredEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141b74ef0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray::FUN_141b74ef0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141b74ef0

// @f4 0x141b74f30
namespace f4m_141b74f30 {
struct BSTEventSinkBSResource_Archive2_StreamOpenedEvent;  // BSTEventSink<BSResource::Archive2::StreamOpenedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141b74f30();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray::FUN_141b74f30()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141b74f30

// @f4 0x141b74f70
namespace f4m_141b74f70 {
struct BSResource_SDirectory2_Cursor;  // BSResource::SDirectory2::Cursor
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSResource::SDirectory2::Cursor*, BSTArrayHeapAllocator>
struct BSResource_SDirectory2_CursorPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141b74f70();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSResource_SDirectory2_CursorPtrArray::FUN_141b74f70()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141b74f70
