// src/f4staging/f4blk_142920000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x142927030
namespace f4m_142927030 {
class BSSystemMonitorMessage
{
public:
    enum TYPE
    {
        TYPE_None = 0
    };
    unsigned int uiEndianFlag;
    unsigned int uiMsgSize;
    TYPE eType;
};

class BSSystemMonitor
{
    unsigned __int64 ProcessSocketBuffer(const unsigned char* apSocketBufferC, unsigned __int64 auiSocketBufferSize);
    void ProcessClientMessage(const BSSystemMonitorMessage& arMsgC);
};

// src: PC_PDB_2019 0x142927030
unsigned __int64 BSSystemMonitor::ProcessSocketBuffer(const unsigned char* apSocketBufferC, unsigned __int64 auiSocketBufferSize)
{
    unsigned __int64 uiOriginalSize = auiSocketBufferSize;
    bool bMore = auiSocketBufferSize >= sizeof(BSSystemMonitorMessage);
    while (bMore)
    {
        const BSSystemMonitorMessage* pMessage = reinterpret_cast<const BSSystemMonitorMessage*>(apSocketBufferC);
        bMore = auiSocketBufferSize >= pMessage->uiMsgSize;
        if (bMore)
        {
            ProcessClientMessage(*pMessage);
            apSocketBufferC += pMessage->uiMsgSize;
            auiSocketBufferSize -= pMessage->uiMsgSize;
            bMore = auiSocketBufferSize >= sizeof(BSSystemMonitorMessage);
        }
    }
    return uiOriginalSize - auiSocketBufferSize;
}
}   // namespace f4m_142927030

// @f4 0x142927840
namespace f4m_142927840 {
extern "C" {
__declspec(dllimport) unsigned long __stdcall
WaitForSingleObjectEx(void *, unsigned long, int);
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
__declspec(dllimport) int __stdcall SetEvent(void *);
__declspec(dllimport) void __stdcall Sleep(unsigned long);
}
struct MemoryOperation {
  unsigned type;
  char payload[0x204];
  unsigned __int64 address, size;
  unsigned flags, status;
  MemoryOperation() : type(0), address(0), size(0), flags(0), status(2) {}
};
struct PacketHeader {
  unsigned version, size, kind, count;
  PacketHeader(unsigned bytes) {
    size = bytes;
    count = 0;
    kind = 31;
    version = 1;
  }
};
struct MemoryOperationPacket : PacketHeader {
  MemoryOperation records[256];
  MemoryOperationPacket() : PacketHeader(sizeof(*this)) {}
};
struct ScratchBuffer {
  void *data;
};
extern void FUN_141b0ecc0(ScratchBuffer *, size_t, size_t);
extern void FUN_141b0ed40(ScratchBuffer *);
struct RecordQueue {
  MemoryOperation *entries[2048];
  char cursors[0x200];
  MemoryOperation *FUN_1429295e0();
  void FUN_142929220(MemoryOperation *);
};
struct PacketWriter {
  virtual void send(unsigned &written, const void *data, unsigned size);
  char streamState[0x10];
};
struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else
      Sleep(1);
  }
};
inline void lockPacketWriter(BSSpinLock &lock) {
  unsigned thread = GetCurrentThreadId();
  long *count = (long*)&lock.lockCount;
  if (lock.owningThread == thread) {
    _InterlockedIncrement(count);
  } else {
    SpinWait wait;
    while (_InterlockedCompareExchange(count, 1, 0) != 0)
      wait.wait();
    lock.owningThread = thread;
    _mm_mfence();
  }
}
inline void unlockPacketWriter(BSSpinLock &lock) {
  long depth = lock.lockCount;
  long *count = (long*)&lock.lockCount;
  if (depth - 1 == 0) {
    lock.owningThread = 0;
    _mm_mfence();
    _InterlockedCompareExchange(count, 0, depth);
  } else {
    _InterlockedDecrement(count);
  }
}
struct BSSystemMonitor {
  void *thread;
  void *available, *returned;
  char workerState[0x58];
  PacketWriter writer;
  BSSpinLock writerLock;
  char control[0x50];
  volatile bool running;
  char eventState[0x1f];
  MemoryOperation pool[1024];
  RecordQueue pending, recycled;
  bool timedWait;
};
// src: BSSystemMonitor::MemOpsThread calls this routine on its monitor.
void FUN_142927840(BSSystemMonitor *worker) {
  ScratchBuffer storage;
  FUN_141b0ecc0(&storage, sizeof(MemoryOperationPacket), 8);
  MemoryOperationPacket *packet = new (storage.data) MemoryOperationPacket;
  while (worker->running) {
    WaitForSingleObjectEx(worker->available, worker->timedWait ? 1000 : ~0ul,
                          false);
    while (MemoryOperation *record = worker->pending.FUN_1429295e0()) {
      packet->records[packet->count] = *record;
      ++packet->count;
      worker->recycled.FUN_142929220(record);
      SetEvent(worker->returned);
      if (packet->count == 256) {
        unsigned written;
        lockPacketWriter(worker->writerLock);
        worker->writer.send(written, packet, packet->size);
        unlockPacketWriter(worker->writerLock);
        new (packet) MemoryOperationPacket;
      }
    }
    if (packet->count) {
      unsigned written;
      lockPacketWriter(worker->writerLock);
      worker->writer.send(written, packet, packet->size);
      unlockPacketWriter(worker->writerLock);
      new (packet) MemoryOperationPacket;
    }
  }
  FUN_141b0ed40(&storage);
}
}   // namespace f4m_142927840

// @f4 0x142927c10
namespace f4m_142927c10 {
struct Object_142927c10 {
    char pad00[0x50];
    void* worker;  // 50
};
void FUN_141b14810(uint32_t size);
void FUN_142927590(void* worker);

// Reserves 1 MB through FUN_141b14810, then runs FUN_142927590 on the worker at +0x50; answers 0.
uint32_t FUN_142927c10(Object_142927c10* object)
{
    FUN_141b14810(0x100000);
    FUN_142927590(object->worker);
    return 0;
}
}   // namespace f4m_142927c10

// @f4 0x142927c40
namespace f4m_142927c40 {
void FUN_141b14810(uint32_t size);
void FUN_142927840(void* arg);

// src: RTTI (BSSystemMonitor::MemOpsThread)
namespace BSSystemMonitor {
class MemOpsThread
{
public:
    virtual void v0();
    virtual int FUN_142927c40();

    char pad08[0x50 - 0x8];
    void* data;
};

int MemOpsThread::FUN_142927c40()
{
    FUN_141b14810(0x100000);
    FUN_142927840(data);
    return 0;
}
}
}   // namespace f4m_142927c40

// @f4 0x142927ce0
namespace f4m_142927ce0 {
class DispatchInterface142927ce0_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t FUN_142927ce0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142927ce0_f*>(arg2)->Invoke();
    if (!(callResult1 == 0)) {
        const uint16_t value3 = *reinterpret_cast<const uint16_t*>(callResult1 + 0x164);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint64_t*>(value4 + 0x110) = (*reinterpret_cast<const uint64_t*>(value4 + 0x110) + static_cast<uint64_t>(static_cast<uint32_t>(value3)));
        const uint32_t value6 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x160);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint64_t*>(value7 + 0x118) = (*reinterpret_cast<const uint64_t*>(value7 + 0x118) + static_cast<uint64_t>(value6));
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint32_t*>(value9 + 0x120) = (*reinterpret_cast<const uint32_t*>(value9 + 0x120) + 1);
        return 0;
    }
    return 0;
}
}   // namespace f4m_142927ce0

// @f4 0x142927d40
namespace f4m_142927d40 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void FUN_14010d0b0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_142927d40(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_142927d40

// @f4 0x142927dc0
namespace f4m_142927dc0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_142927dc0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_142927dc0

// @f4 0x142927e50
namespace f4m_142927e50 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_142927e50(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142927e50

// @f4 0x142927e70
namespace f4m_142927e70 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_142927e70(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142927e70

// @f4 0x142927ec0
namespace f4m_142927ec0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_142927ec0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_142927ec0

// @f4 0x142927f10
namespace f4m_142927f10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_142927f10(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_142927f10

// @f4 0x142927f90
namespace f4m_142927f90 {
void FUN_140195840(void* apA, void* apB);
void FUN_142928f60(void* apA, void* apB, void* apC);

void FUN_142927f90(void** apThis, void* apA, void* apB)
{
	FUN_140195840(apThis[1], apB);
	FUN_142928f60(apThis[0], apA, apThis[1]);
}
}   // namespace f4m_142927f90

// @f4 0x142927fd0
namespace f4m_142927fd0 {
// src: PC_PDB_2019 0x142927fd0
//
// Release an entry from inside a read-locked visit: build a {entry, out} query, run it
// under the holder's read lock so the database resolves the entry, then if one came back
// and the release action accepts it, push it onto the tail of the release queue. Buckets
// are 24 bytes each and the live count follows the 512-bucket array, so the bucket is
// chosen from the count and releases cycle through the ring.

struct Entry;
struct Query;

extern "C" bool FUN_141b6e100(Entry *apEntry);
extern "C" void FUN_14000e6f0(void *apBucket, Entry *apEntry);
extern "C" void FUN_142928130(void *apLock, Query *apQuery);

extern "C" void *DAT_1458cd0a0;

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[512];        // +0x0000
    unsigned int m_uiCount;             // +0x3000
};

struct EntryDBBase
{
    char             m_pad00[0x88700];
    EntryBucketQueue ReleaseQueue;      // +0x88700
};

struct Query
{
    Entry  *m_pEntry;                   // +0x00
    Entry **m_ppOut;                    // +0x08
};

struct Lock
{
    char m_pad[0x80];
};

struct HolderB
{
    char  m_pad00[0x80];
    Lock  m_lock;                       // +0x80

    void Release(Entry *apEntry);
};

void HolderB::Release(Entry *apEntry)
{
    Entry *found = 0;

    Query query;
    query.m_pEntry = apEntry;
    query.m_ppOut  = &found;

    FUN_142928130(&m_lock, &query);

    if (found)
    {
        Entry *entry = found;
        EntryDBBase *db = (EntryDBBase *)DAT_1458cd0a0;

        if (FUN_141b6e100(entry))
        {
            EntryBucketQueue &queue = db->ReleaseQueue;

            unsigned int a[1];
            a[0] = queue.m_uiCount + 511;

            Bucket *bucket = &queue.m_Buckets[a[0] & 511];
            FUN_14000e6f0(bucket, entry);
        }
    }
}
}   // namespace f4m_142927fd0
