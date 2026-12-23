// src/f4staging/f4blk_141b50000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141b544c0
namespace f4m_141b544c0 {
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* address, size_t size, uint32_t freeType);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

struct CriticalSection_141b544c0 {
    uint64_t unk00, unk08, unk10, unk18, unk20;
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* block, bool aligned);

struct Pending_141b544c0 {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

void FUN_141b59630(Pending_141b544c0* pending);
void FUN_141b47090(void* base);

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CriticalSection_141b544c0* section);

namespace BSFile {
class PageCache {
public:
    // src: RTTI
    class PhysReadType {
    public:
        virtual ~PhysReadType() { FUN_141b47090(this); }
    };
};
}

struct PageSource_141b544c0 {
    uint64_t unk00;
    BSFile::PageCache::PhysReadType readType;
    uint64_t unk10, unk18, unk20, unk28, unk30, unk38;
    CriticalSection_141b544c0 lock;
    void* handle;
    uint64_t unk70;
    void* pages;
    void* flags;
    Pending_141b544c0 pending;
    void* counts;
};

static inline void ReleaseBlock(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}

void FUN_141b544c0(PageSource_141b544c0* self)
{
    VirtualFree(self->pages, 0, 0x8000);
    ReleaseBlock(self->flags);
    ReleaseBlock(self->counts);
    FUN_141b59630(&self->pending);
    CloseHandle(self->handle);
    DeleteCriticalSection(&self->lock);
    self->readType.PhysReadType::~PhysReadType();
}
}   // namespace f4m_141b544c0

// @f4 0x141b54590
namespace f4m_141b54590 {
struct FileCriticalSection {
  void *debugInfo;
  int32_t lockCount, recursionCount;
  void *owningThread, *semaphore;
  uintptr_t spinCount;
};
extern "C" __declspec(dllimport) void
EnterCriticalSection(FileCriticalSection *);
extern "C" __declspec(dllimport) void
LeaveCriticalSection(FileCriticalSection *);
extern "C" __declspec(dllimport) unsigned long
WaitForSingleObjectEx(void *, unsigned long, int);
struct FilePageLock {
  FileCriticalSection *section;
  FilePageLock(FileCriticalSection &s) : section(&s) {
    EnterCriticalSection(section);
  }
  void release() {
    if (section)
      LeaveCriticalSection(section);
  }
};
struct FilePageSlot {
  FilePageSlot *next, *prev;
  unsigned state, key;
};
struct FilePageIndex {
  FilePageSlot *unused, *active, **buckets, *entries;
  unsigned bucketCount;
  size_t allocationSize;
  char *buffer;
};
struct FilePageRead {
  size_t transferred, key;
  volatile unsigned completed;
  unsigned requested;
};
struct FilePageCache {
  char state[8];
  char operation[0x30];
  size_t bytesRead;
  FileCriticalSection lock;
  void *event;
  unsigned pages;
  void *pageStorage;
  void *indexStorage;
  FilePageIndex index;
  unsigned indexPageCount;
  FilePageRead *reads;
};
bool FUN_141b59640(FilePageIndex *, FilePageSlot **, size_t, size_t *, size_t *,
                   size_t);
void FUN_141b59900(FilePageIndex *, FilePageSlot **);

struct PageSource {
  unsigned flags;
  unsigned setStatus(unsigned status) {
    flags = (flags & 0x80000000u) | status;
    return status;
  }
};
unsigned FUN_141b47b80(PageSource *, char *, size_t, size_t, void *);
bool FUN_141b47ea0(void *);
unsigned FUN_141b47850(PageSource *, char *, size_t, size_t, FilePageRead *);
extern "C" __declspec(dllimport) int memcpy_s(void *, size_t, const void *,
                                              size_t);
unsigned FUN_141b54590(FilePageCache *cache, PageSource *source,
                       unsigned char stream, void *output, size_t bytes,
                       size_t offset, size_t &transferred) {
  unsigned error = 0;
  size_t total = 0, existing = 0, oldKey = 0;
  size_t prefix = size_t(stream) << 24;
  size_t page = offset >> 16;
  offset &= 0xffff;
  char *destination = static_cast<char *>(output);
  while (bytes && !error) {
    size_t chunk = 65536 - offset;
    if (bytes < chunk)
      chunk = bytes;
    FilePageLock lock(cache->lock);
    FilePageIndex *index = &cache->index;
    FilePageSlot *entry = 0;
    char *buffer =
        FUN_141b59640(index, &entry, (prefix | page) + 1, &oldKey, &existing, 1)
            ? index->buffer + ((entry - index->entries) << 16)
            : 0;
    size_t slot = (size_t(buffer) - size_t(index->buffer)) >> 16;
    FilePageSlot *record = index->entries + slot;
    ptrdiff_t i = record - cache->index.entries;
    FilePageRead *const &reads = cache->reads;
    while (reads[i].completed != reads[i].requested)
      WaitForSingleObjectEx(cache->event, ~0UL, 0);
    if (!existing) {
      if (static_cast<unsigned char>(source->flags >> 31) & 1) {
        unsigned status =
            FUN_141b47b80(source, buffer, 65536, page << 16, cache->operation);
        source->setStatus(status);
        while (!FUN_141b47ea0(cache->operation))
          WaitForSingleObjectEx(cache->event, ~0UL, 1);
        reads[i].transferred = cache->bytesRead;
      } else {
        error = source->setStatus(
            FUN_141b47850(source, buffer, 65536, page << 16, &reads[i]));
      }
    }
    size_t copy = reads[i].transferred < chunk ? reads[i].transferred : chunk;
    memcpy_s(destination, copy, buffer + offset, copy);
    bytes -= chunk;
    total += copy;
    destination += copy;
    offset = 0;
    FilePageSlot *release =
        index->entries + ((size_t(buffer) - size_t(index->buffer)) >> 16);
    FUN_141b59900(index, &release);
    lock.release();
    ++page;
  }
  transferred = total;
  return error;
}
}   // namespace f4m_141b54590

// @f4 0x141b54900
namespace f4m_141b54900 {
struct FileCriticalSection {
  void *debugInfo;
  int32_t lockCount, recursionCount;
  void *owningThread, *semaphore;
  uintptr_t spinCount;
};
extern "C" __declspec(dllimport) void
EnterCriticalSection(FileCriticalSection *);
extern "C" __declspec(dllimport) void
LeaveCriticalSection(FileCriticalSection *);
extern "C" __declspec(dllimport) unsigned long
WaitForSingleObjectEx(void *, unsigned long, int);
struct FilePageLock {
  FileCriticalSection *section;
  FilePageLock(FileCriticalSection &s) : section(&s) {
    EnterCriticalSection(section);
  }
  void release() {
    if (section)
      LeaveCriticalSection(section);
  }
};
struct FilePageSlot {
  FilePageSlot *next, *prev;
  unsigned state, key;
};
struct FilePageIndex {
  FilePageSlot *unused, *active, **buckets, *entries;
  unsigned bucketCount;
  size_t allocationSize;
  char *buffer;
};
struct FilePageRead {
  size_t transferred, key;
  volatile unsigned completed;
  unsigned requested;
};
struct FilePageCache {
  char cacheState[0x40];
  FileCriticalSection lock;
  void *event;
  unsigned pages;
  void *pageStorage;
  void *indexStorage;
  FilePageIndex index;
  unsigned indexPageCount;
  FilePageRead *reads;
};
struct FileReadService;
struct FileRequest;
bool FUN_141b59640(FilePageIndex *, FilePageSlot **, size_t, size_t *, size_t *,
                   size_t);
void FUN_141b59900(FilePageIndex *, FilePageSlot **);
unsigned FUN_141b483f0(FileReadService *, FileRequest *, char *, size_t, size_t,
                       unsigned, volatile unsigned *, volatile unsigned *,
                       void **, bool, FilePageRead *);
// src: BSFile::PageCache physical-read functor RTTI and the prefetch caller
void FUN_141b54900(FilePageCache *cache, FileReadService *file,
                   unsigned char stream, FileRequest *request, size_t bytes,
                   size_t offset, unsigned priority) {
  size_t prefix = size_t(stream) << 24;
  size_t page = offset >> 16;
  size_t limit = size_t(cache->pages) << 15;
  unsigned error = 0;
  size_t existing = 0, oldKey = 0;
  size_t aligned = (bytes + 0xffff) & 0xffff0000U;
  size_t remaining = aligned < limit ? aligned : limit;
  while (remaining && !error) {
    FilePageLock lock(cache->lock);
    size_t key = (prefix | page) + 1;
    FilePageIndex *index = &cache->index;
    FilePageSlot *entry = 0;
    char *buffer = FUN_141b59640(index, &entry, key, &oldKey, &existing, 1)
                       ? index->buffer + ((entry - index->entries) << 16)
                       : 0;
    if (!existing) {
      size_t slot = (size_t(buffer) - size_t(index->buffer)) >> 16;
      FilePageSlot *record = index->entries + slot;
      ptrdiff_t i = record - cache->index.entries;
      FilePageRead *const &reads = cache->reads;
      while (reads[i].completed != reads[i].requested)
        WaitForSingleObjectEx(cache->event, ~0UL, 0);
      reads[i].key = key;
      reads[i].requested = 0;
      reads[i].completed = 0;
      reads[i].transferred = 0;
      FilePageRead *read = &reads[i];
      error = FUN_141b483f0(file, request, buffer, 65536, page << 16, priority,
                            &read->completed, &read->requested, &cache->event,
                            false, read);
    }
    FilePageSlot *release =
        index->entries + ((size_t(buffer) - size_t(index->buffer)) >> 16);
    FUN_141b59900(index, &release);
    lock.release();
    ++page;
    remaining -= 65536;
  }
}
}   // namespace f4m_141b54900

// @f4 0x141b54c40
namespace f4m_141b54c40 {
// src: RTTI
class BSFile {
public:
    class PageCache {
    public:
        // src: RTTI
        class PhysReadType {
        public:
            // src: RTTI (vtable)
            virtual void FUN_141b54c40(uint64_t a, void* b);

            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            void* unk30;
        };
    };
};

void BSFile::PageCache::PhysReadType::FUN_141b54c40(uint64_t a, void* b) {
    unk30 = b;
}
}   // namespace f4m_141b54c40

// @f4 0x141b54da0
namespace f4m_141b54da0 {
extern "C" void FUN_141b54f60(void* self);
extern "C" void FUN_141b48800(void* self);
extern "C" void FUN_141b544c0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_141b3e8f0(void* self);
extern "C" void* DAT_142e0f708;
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct RefCounted_141b54da0 {
    volatile long refCount;
};

struct Cls_141b54da0 {
    void* vtable;
    uint8_t unk08[0x190];
    RefCounted_141b54da0* unk_198;
    uint8_t unk_1a0[0x10];
};

extern "C" void FUN_141b54da0(Cls_141b54da0* self)
{
    self->vtable = &DAT_142e0f708;
    FUN_141b54f60(self);
    FUN_141b48800(&self->unk_1a0);
    RefCounted_141b54da0* rbx = self->unk_198;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            FUN_141b544c0(rbx);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
        }
    }
    FUN_141b3e8f0(self);
}
}   // namespace f4m_141b54da0

// @f4 0x141b54e30
namespace f4m_141b54e30 {
class Object;

struct Member6c_Object
{
	char data[0x134];
};

struct Member1a0_Object
{
	char data[0x4];
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7(unsigned __int64, unsigned int);
	char pad08[0x20];
	unsigned __int64 u28;
	char pad30[0x18];
	unsigned int u48;
	char pad4c[0x20];
	Member6c_Object k6c;
	Member1a0_Object k1a0;
	unsigned int u1a4;
	char pad1a8[0x1];
	unsigned char u1a9;
};

extern unsigned int DAT_142e0f0b0;
unsigned char FUN_141b48030();
void FUN_141b48100(void*, void*);

void FUN_141b54e30(Object* apThis, unsigned char auiArg1, unsigned int auiArg2)
{
	apThis->u1a4 = (unsigned int)auiArg2;
	if ((unsigned char)auiArg1 != apThis->u1a9)
	{
	if (!(unsigned char)auiArg1)
	{
	apThis->V7(apThis->u28, DAT_142e0f0b0);
	apThis->u1a9 = (unsigned char)((unsigned char)auiArg1);
	return;
	}
	if (!apThis->u48)
	{
	unsigned char r1 = FUN_141b48030();
	if ((unsigned char)r1)
	{
	FUN_141b48100(&apThis->k1a0, &apThis->k6c);
	apThis->u1a9 = (unsigned char)((unsigned char)auiArg1);
	}
	}
	}
}
}   // namespace f4m_141b54e30

// @f4 0x141b54eb0
namespace f4m_141b54eb0 {
extern "C" __declspec(dllimport) void* __stdcall FindFirstFileA(const char* name, void* data);
extern "C" __declspec(dllimport) int __stdcall FileTimeToSystemTime(const void* fileTime, void* systemTime);
extern "C" __declspec(dllimport) int __stdcall SystemTimeToTzSpecificLocalTime(const void* tz, const void* utc, void* local);
extern "C" __declspec(dllimport) int __stdcall FindClose(void* handle);

struct Cls_141b54eb0 {
    uint8_t unk00[0x38];
    uint32_t unk38;
    uint8_t unk3c[0x30];
    char unk6c[0x104];
};

struct Out_141b54eb0 {
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" Out_141b54eb0* FUN_141b54eb0(Cls_141b54eb0* self, Out_141b54eb0* out)
{
    out->unk00 = 0;
    out->unk08 = 0;
    uint32_t flags = self->unk38 & 0x3fffffffU;
    if (flags != 0 && flags != 3) {
        return out;
    }
    uint8_t findData[0x140];
    void* handle = FindFirstFileA(self->unk6c, findData);
    if (handle != reinterpret_cast<void*>(static_cast<intptr_t>(-1))) {
        uint64_t fileTime = *reinterpret_cast<uint64_t*>(findData + 0x14);
        uint8_t systemTime[0x10];
        FileTimeToSystemTime(&fileTime, systemTime);
        SystemTimeToTzSpecificLocalTime(nullptr, systemTime, out);
    }
    FindClose(handle);
    return out;
}
}   // namespace f4m_141b54eb0

// @f4 0x141b54f60
namespace f4m_141b54f60 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct StateGuard {
    uint64_t unk00;
    uint64_t unk08;
};
struct ScratchBuffer;
void FUN_141b3ed00(ScratchBuffer* buffer);
void FUN_141b473c0(StateGuard* guard, uint32_t* state);
void FUN_141b46fa0(StateGuard* guard);

struct ScratchBuffer {
    void FUN_141b54f60();

    uint8_t unk00[0x30];
    void* memory;
    uint32_t state;
    uint8_t unk3c[0x10];
    bool active;
};

// Releases the buffer.
void ScratchBuffer::FUN_141b54f60() {
    if (active) {
        uint32_t current = state & 0x3fffffff;
        if (current == 0 || current == 3) {
            FUN_141b3ed00(this);
        }
    }
    StateGuard guard;
    FUN_141b473c0(&guard, &state);
    FUN_141b46fa0(&guard);
    void* block = memory;
    if (block) {
        GetMemoryManager()->Deallocate(block, false);
        memory = 0;
    }
    active = false;
}
}   // namespace f4m_141b54f60
