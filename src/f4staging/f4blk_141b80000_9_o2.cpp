// src/f4staging/f4blk_141b80000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"

// @f4 0x141b890e0
namespace f4m_141b890e0 {
typedef unsigned __int64 ByteCount;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
  T *p;

public:
  T *operator->() const { return p; }
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *at(uint32_t i) {
    if (!size)
      return 0;
    return static_cast<T *>(this->data) + i;
  }
  T *begin() { return at(0); }
  T *end() { return at(size); }
  void Remove(uint32_t aiIndex, uint32_t aiHowMany);
};
class BSFixedString {
  const char *data;

public:
  const char *QString() const;
};
namespace BSResource {
class Location {
public:
  virtual ~Location();
  virtual int DoMount();
  virtual void DoUnmount();
  virtual int DoCreateStream();
  virtual int DoCreateAsyncStream();
  virtual int DoTraversePrefix();
  virtual int DoGetInfo1();
  virtual int DoGetInfo2();
  virtual int DoDelete();
  virtual const char *DoGetName() const;
  virtual uint32_t DoQBufferHint() const;
  virtual uint32_t DoGetMinimumAsyncPacketSize() const;
  uint32_t QBufferHint() const { return DoQBufferHint(); }
  uint32_t GetMinimumAsyncPacketSize() const { return DoGetMinimumAsyncPacketSize(); }
};
class LooseFileLocation;
class CacheDrive {
public:
  static void VMessage(const char *apLogMessage, ...);
  class Op {
  public:
    void *vfptr;
    uint32_t refCount;
    ByteCount uiFileSize;
    BSFixedString Path;
    void *spAsyncSource;
    void *spSource;
    Location *pSourceLocation;
    LooseFileLocation *pDestLocation;
    uint32_t uiPriority;
  };
  class Task {
  public:
    struct ValidateContext {
      ByteCount uiFreeSpace[2];
      LooseFileLocation *pLocation[2];
      ByteCount uiUnknown20;
      ByteCount uiTotalSize;
      ByteCount uiUnknown30;
      uint32_t uiUnknown38;
      uint32_t uiNumDrives;
    };
    virtual ~Task();
    virtual void Run();
    virtual void Unk2();
    virtual void Unk3();
    virtual void Sort();
    uint32_t refCount;
    BSTArray<BSTSmartPointer<Op, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> Ops;
    const char *pCleanFilesList;
    uint32_t uiMaximumPacketAlign;
    uint32_t uiMaximumBufferSize;
    bool bCancel;
    bool bInitialCachingCompleted;
    bool ValidateSpace(ValidateContext &arCtx);
  };
};

} // namespace BSResource
using namespace BSResource;
typedef BSTSmartPointer<CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> OpPtr;

// src: PC_PDB_2019 0x141b890e0
bool CacheDrive::Task::ValidateSpace(ValidateContext &arCtx) {
  OpPtr *it = Ops.begin();
  while (it != Ops.end()) {
    ByteCount uiSize = (*it)->uiFileSize;
    ByteCount uiBestFree = (ByteCount)-1;
    unsigned __int64 iBest = (unsigned __int64)-1;
    for (uint32_t i = 0; i < arCtx.uiNumDrives; ++i) {
      if (arCtx.uiFreeSpace[i] >= uiSize && arCtx.uiFreeSpace[i] < uiBestFree) {
        uiBestFree = arCtx.uiFreeSpace[i];
        iBest = i;
      }
    }
    if (iBest != (unsigned __int64)-1) {
      LooseFileLocation *pDest = arCtx.pLocation[iBest];
      arCtx.uiFreeSpace[iBest] -= uiSize;
      if (pDest) {
        VMessage(">>>>>>>- VALIDATE: ReadyToCache: '%s'\r\n", (*it)->Path.QString());
        Location *pSource = (*it)->pSourceLocation;
        if (pSource->GetMinimumAsyncPacketSize() > uiMaximumPacketAlign)
          uiMaximumPacketAlign = pSource->GetMinimumAsyncPacketSize();
        if (pSource->QBufferHint() > uiMaximumBufferSize)
          uiMaximumBufferSize = pSource->QBufferHint();
        (*it)->pDestLocation = pDest;
        ++it;
        continue;
      }
    }
    VMessage(">>>>>>>- VALIDATE: NoFreeSpace:  '%s'\r\n", (*it)->Path.QString());
    arCtx.uiTotalSize -= (*it)->uiFileSize;
    uint32_t uiIndex = (uint32_t)(it - static_cast<OpPtr *>(Ops.data));
    Ops.Remove(uiIndex, 1);
    it = Ops.at(uiIndex);
  }
  Sort();
  return Ops.size != 0;
}
}   // namespace f4m_141b890e0

// @f4 0x141b89a30
namespace f4m_141b89a30 {
// A reference-counted pointer; the count lives at offset 8 of the object.
template <class T>
struct RefPointer
{
    RefPointer(const RefPointer& other) : object(other.object)
    {
        if (other.object)
            _InterlockedIncrement(&other.object->refCount);
    }

    T* operator->() const { return object; }

    T* object;
};

// The engine's dynamic array, built on the shared allocator and base types.
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void push_back(const T& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF)
            new (&static_cast<T*>(data)[index]) T(item);
    }
};

struct OpName;

struct QueuedOp
{
    void*         vtable;
    volatile long refCount; // 0x08
    uint64_t      unk10;
    OpName*       name;     // 0x18, passed by address to the string accessor
    uint64_t      unk20[4];
    uint32_t      order;    // 0x40
};

const char* FUN_141b41fe0(OpName** name);
void        FUN_141b886c0(const char* format, ...);

struct OpQueue
{
    void FUN_141b89a30(RefPointer<QueuedOp>& op, uint32_t order);

    uint64_t                        unk00[2];
    BSTArray<RefPointer<QueuedOp> > ops; // 0x10
};

// Stamps the operation with its order, logs it and appends it to the queue.
void OpQueue::FUN_141b89a30(RefPointer<QueuedOp>& op, uint32_t order)
{
    op->order = order;
    FUN_141b886c0(">>>>>>>- AddOp: '%s'\r\n", FUN_141b41fe0(&op->name));
    ops.push_back(op);
}
}   // namespace f4m_141b89a30

// @f4 0x141b89ad0
namespace f4m_141b89ad0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct Thread_141b89ad0 {
    char unk00[0x39];
    volatile bool started;  // 39
};

// src: Windows import (Sleep); waits in 20 ms steps until the thread reports it started. Name unknown.
void FUN_141b89ad0(Thread_141b89ad0* thread)
{
    while (!thread->started) {
        Sleep(20);
    }
}
}   // namespace f4m_141b89ad0

// @f4 0x141b89b00
namespace f4m_141b89b00 {
class Object_141b89b00 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    char unk08[0x31];
    bool started;  // 39
};

// src: reasoned; runs vtable slot 7 once and marks the object started. Name unknown.
void FUN_141b89b00(Object_141b89b00* object)
{
    if (!object->started) {
        object->Slot07();
        object->started = true;
    }
}
}   // namespace f4m_141b89b00

// @f4 0x141b89b70
namespace f4m_141b89b70 {
// Does nothing (an empty override or callback).
void FUN_141b89b70()
{
}
}   // namespace f4m_141b89b70

// @f4 0x141b89b80
namespace f4m_141b89b80 {
// Does nothing (an empty override or callback).
void FUN_141b89b80()
{
}
}   // namespace f4m_141b89b80

// @f4 0x141b89b90
namespace f4m_141b89b90 {
// Does nothing (an empty override or callback).
void FUN_141b89b90()
{
}
}   // namespace f4m_141b89b90

// @f4 0x141b89ba0
namespace f4m_141b89ba0 {
// Does nothing (an empty override or callback).
void FUN_141b89ba0()
{
}
}   // namespace f4m_141b89ba0

// @f4 0x141b89bb0
namespace f4m_141b89bb0 {
// Does nothing (an empty override or callback).
void FUN_141b89bb0()
{
}
}   // namespace f4m_141b89bb0

// @f4 0x141b89bc0
namespace f4m_141b89bc0 {
// Does nothing (an empty override or callback).
void FUN_141b89bc0()
{
}
}   // namespace f4m_141b89bc0

// @f4 0x141b89bd0
namespace f4m_141b89bd0 {
struct RefCounted;

// Entry of the candidate table: 0x20 bytes, laid out by value in the table.
struct Candidate
{
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    // Checks the entry against the caller's data; returns 0 when it matches and fills both outputs.
    virtual int32_t Unk018(void* data, RefCounted** first, RefCounted** second, bool flag, void* context);

    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

// Shared state the owning object keeps at 0x18 and hands to the archive helpers.
struct OwnerState
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

// The object the entry point works through, reached from its first argument.
struct Owner
{
    virtual void Unk000();
    virtual void Unk008(struct CandidateList* source);
    virtual void Unk010();
    virtual void Unk018(void* data, RefCounted** first, RefCounted** second, bool flag, void* context);

    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    OwnerState state;    // 18
    Candidate* found;    // 38
};

// First argument: holds the owner.
struct Holder
{
    Owner* owner;
};

// Second argument: the table of candidates to search.
struct CandidateList
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    Candidate* entries;  // 20
    uint32_t count;      // 28
};

// Argument block for the job submitted at the end.
struct JobArgs
{
    uint32_t unk00;
    uint32_t unk04;
    OwnerState* state;   // 08
    float unk10;
    void* unk18;
};

// Object whose word at 0x0C counts references in its upper 20 bits.
struct RefCounted
{
    virtual ~RefCounted();

    // Drops one reference and deletes the object when none are left.
    void DecRef()
    {
        long current = refCountAndFlags;
        long expected;
        long released;
        do {
            expected = current;
            released = expected - 0x1000;
            current = _InterlockedCompareExchange(&refCountAndFlags, released, expected);
        } while (current != expected);
        if ((released & 0xFFFFF000) == 0) {
            delete this;
        }
    }

    uint32_t unk08;
    volatile long refCountAndFlags;  // 0C
};

extern char DAT_142e13e28;
extern char DAT_142c4bb83;
extern char DAT_142b57d10;
extern char DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern char DAT_145c08c90;
extern float DAT_142c4b7a8;

void* FUN_141b41fe0(OwnerState* state);
void FUN_141b41d40(void* storage, void* param);
void FUN_141b7d8a0(void* data, Candidate* found);
void FUN_141b886c0(void* manager, void* data);
void FUN_142936bcc(void* param);
void FUN_141b8c2f0(void* system, JobArgs* args);

// Checks one candidate against the owner's data; 2 when there is no data.
inline int32_t TestCandidate(Candidate* candidate, void* data, RefCounted** first)
{
    RefCounted* second = 0;
    if (!data)
        return 2;
    return candidate->Unk018(data, first, &second, false, 0);
}

// Tries each candidate in turn until one matches the owner's data, and remembers the match.
inline int32_t FindCandidate(Owner* owner, CandidateList* source, RefCounted** first)
{
    void* data = FUN_141b41fe0(&owner->state);
    uint32_t remaining = source->count;
    Candidate* entry = source->entries;
    RefCounted* spare;
    int32_t result = 1;
    if (remaining != 0) {
        do {
            --remaining;
            if (result == 0)
                break;
            if (data != 0) {
                result = entry->Unk018(data, first, &spare, false, 0);
                if (result == 0)
                    owner->found = entry;
            } else {
                result = 2;
            }
            ++entry;
        } while (remaining != 0);
    }
    return result;
}

// Picks the candidate that matches the caller's data, then submits the follow-up job for it.
void FUN_141b89bd0(Holder* holder, CandidateList* source)
{
    Owner* owner = holder->owner;
    RefCounted* first = 0;
    int32_t result;

    if (owner->found != 0) {
        void* data = FUN_141b41fe0(&owner->state);
        result = TestCandidate(holder->owner->found, data, &first);
    } else {
        result = FindCandidate(owner, source, &first);
    }

    if (result == 0) {
        FUN_141b7d8a0(FUN_141b41fe0(&holder->owner->state), holder->owner->found);
    }

    FUN_141b886c0(&DAT_142e13e28, FUN_141b41fe0(&holder->owner->state));
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }
    JobArgs args;
    args.unk00 = 1;
    args.unk10 = DAT_142c4b7a8;
    args.state = &holder->owner->state;
    args.unk18 = &DAT_1458d4170;
    FUN_141b8c2f0(&DAT_145c08c90, &args);
    holder->owner->Unk008(source);
    if (first != 0)
        first->DecRef();
}
}   // namespace f4m_141b89bd0

// @f4 0x141b89de0
namespace f4m_141b89de0 {

// src: PC_PDB_2019 0x141b89de0 (BSResource::CacheDrive::Task::CopyStreamASync, BSResource/BSResourceCacheDrive.cpp)

extern char DAT_142e13e48[];   // read failed
extern char DAT_142e13e80[];   // wait failed
extern char DAT_142e13ec8[];   // write failed
extern char DAT_142e13ef8[];   // copy failed
extern char DAT_142e13f18[];   // truncate failed
extern char DAT_142e13f48[];   // copy done

// src: reasoned (BSResource::AsyncStream: refcount at 8, state flags at 0xc)
class AsyncStream_141b89de0 {
public:
    virtual ~AsyncStream_141b89de0();
    virtual int GetStatus();                                                     // +0x08
    virtual void NotifyUnlocked();                                               // +0x10
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual int DoStartRead(void* apBuffer, uint64_t auiSize, uint64_t auiOffset);        // +0x30
    virtual void v38();
    virtual int DoStartWrite(const void* apBuffer, uint64_t auiSize, uint64_t auiOffset); // +0x40
    virtual int DoTruncate(uint64_t auiSize);                                    // +0x48
    virtual void v50();
    virtual int DoWait(uint64_t& auiBytes, bool abBlock);                        // +0x58

    int StartRead(void* apBuffer, uint64_t auiSize, uint64_t auiOffset)
    {
        int eresult;
        if (uiFlags & 1)
            eresult = 8;
        else
            eresult = DoStartRead(apBuffer, auiSize, auiOffset);
        return eresult;
    }
    int StartWrite(const void* apBuffer, uint64_t auiSize, uint64_t auiOffset)
    {
        int eresult;
        if (uiFlags & 1)
            eresult = DoStartWrite(apBuffer, auiSize, auiOffset);
        else
            eresult = 8;
        return eresult;
    }
    void Lock()
    {
        for (;;) {
            const long old = uiFlags;
            if (_InterlockedCompareExchange(&uiFlags, old | 8, old) == old)
                break;
        }
    }
    void Unlock()
    {
        for (;;) {
            const long old = uiFlags;
            if (_InterlockedCompareExchange(&uiFlags, old & 0xfffffff1, old) == old)
                break;
        }
        NotifyUnlocked();
    }

    uint32_t uiRefCount;           // 0x08
    long uiFlags;                  // 0x0c
};

// src: reasoned (BSTSmartPointer<AsyncStream>)
struct AsyncStreamPtr_141b89de0 {
    AsyncStream_141b89de0* operator->() const { return pObject; }
    AsyncStream_141b89de0* pObject;
};

// src: reasoned (BSResource::AsyncFunctor: the source stream, the bytes left and the read offset)
struct AsyncFunctor_141b89de0 {
    int WaitRead(uint64_t& aruiBytes) const
    {
        const int eresult = spStream->DoWait(aruiBytes, true);
        if (eresult == 0)
            uiOffset += aruiBytes;
        else
            aruiBytes = 0;
        return eresult;
    }

    AsyncStreamPtr_141b89de0 spStream;
    uint64_t uiSize;               // 0x08
    mutable uint64_t uiOffset;     // 0x10
};

class CacheDrive_141b89de0;

// src: reasoned (BSResource::CacheDrive::Op)
class Op_141b89de0 {
public:
    virtual ~Op_141b89de0();
    virtual void v08();
    virtual void Begin(CacheDrive_141b89de0* apDrive);                           // +0x10
    virtual void Progress(CacheDrive_141b89de0* apDrive, uint64_t auiBytes);     // +0x18
    virtual void Finish(CacheDrive_141b89de0* apDrive);                          // +0x20

    uint64_t pad08;
    uint64_t pad10;
    BSFixedString kName;           // 0x18
};

struct OpPtr_141b89de0 {
    Op_141b89de0* operator->() const { return pObject; }
    Op_141b89de0* pObject;
};

const char* FUN_141b41fe0(const BSFixedString* apString);   // BSFixedString::QString
void FUN_141b886c0(const char* apFormat, ...);          // BSResource::CacheDrive::VMessage
void FUN_141b8f5f0(CacheDrive_141b89de0* apDrive);       // BSResource::CacheDrive::FlushCache

// src: reasoned (BSResource::CacheDrive::CacheContext)
struct CacheContext_141b89de0 {
    void FUN_141b8ca80();                                // TestProgress
    CacheDrive_141b89de0* pDrive;  // 0x00
    uint64_t pad08;
    char* pBuffer;                 // 0x10
    uint32_t uiBufferSize;         // 0x18
};

// src: reasoned (BSResource::CacheDrive::Task)
class Task_141b89de0 {
public:
    virtual ~Task_141b89de0();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void ReportProgress(uint64_t auiBytes);      // +0x28

    int CopyStreamASync(CacheContext_141b89de0& arCtx, const AsyncStreamPtr_141b89de0& arspDest,
                        const AsyncFunctor_141b89de0& arFunctor, const OpPtr_141b89de0& arspOp);

    uint8_t pad08[0x30];
    bool bCancel;                  // 0x38
    bool bNoProgress;              // 0x39
};

// src: PC_PDB_2019 0x141b89de0
int Task_141b89de0::CopyStreamASync(CacheContext_141b89de0& arCtx, const AsyncStreamPtr_141b89de0& arspDest,
                                    const AsyncFunctor_141b89de0& arFunctor, const OpPtr_141b89de0& arspOp)
{
    AsyncStream_141b89de0* psource = arFunctor.spStream.pObject;
    psource->Lock();
    int result = psource->GetStatus();
    if (result != 0)
        return result;

    char* pbuffers[2];
    uint64_t remaining = arFunctor.uiSize;
    uint64_t uiwritten = 0;
    uint64_t uibytesWritten = 0;
    uint32_t current = 0;
    bool bwriting = false;
    uint64_t uireadSize[2] = { 0, 0 };
    const uint64_t uihalfSize = arCtx.uiBufferSize >> 1;
    pbuffers[0] = arCtx.pBuffer;
    pbuffers[1] = arCtx.pBuffer + uihalfSize;

    arspOp->Begin(arCtx.pDrive);
    result = arFunctor.spStream->StartRead(pbuffers[0], uihalfSize, arFunctor.uiOffset);
    if (result == 0) {
        while (remaining) {
            if (result != 0 || bCancel)
                break;
            arCtx.FUN_141b8ca80();
            result = arFunctor.WaitRead(uireadSize[current]);
            remaining -= uireadSize[current];
            if (bwriting) {
                arCtx.FUN_141b8ca80();
                result = arspDest->DoWait(uiwritten, true);
                uibytesWritten += uireadSize[1 - current];
                if (!bNoProgress)
                    ReportProgress(uiwritten);
                arspOp->Progress(arCtx.pDrive, uiwritten);
            }
            if (result == 0) {
                if (remaining) {
                    result = arFunctor.spStream->StartRead(pbuffers[1 - current], uihalfSize, arFunctor.uiOffset);
                    if (result != 0)
                        FUN_141b886c0(DAT_142e13e48, FUN_141b41fe0(&arspOp->kName));
                }
                if (result == 0 && uireadSize[current] > 0) {
                    arCtx.FUN_141b8ca80();
                    result = arspDest->StartWrite(pbuffers[current], (uireadSize[current] + 0x1ff) & ~(uint64_t)0x1ff, uibytesWritten);
                    bwriting = true;
                    if (result == 0)
                        current = 1 - current;
                    else
                        FUN_141b886c0(DAT_142e13ec8, FUN_141b41fe0(&arspOp->kName));
                }
                if (result != 0) {
                    FUN_141b886c0(DAT_142e13ef8, FUN_141b41fe0(&arspOp->kName));
                    result = 3;
                }
            } else {
                if (remaining)
                    FUN_141b886c0(DAT_142e13e80, FUN_141b41fe0(&arspOp->kName));
                FUN_141b886c0(DAT_142e13ef8, FUN_141b41fe0(&arspOp->kName));
                result = 3;
            }
        }
        if (!bCancel) {
            arspDest->DoWait(uiwritten, true);
            if (uiwritten)
                arspOp->Progress(arCtx.pDrive, uiwritten);
            const uint64_t uiextra = uiwritten - uireadSize[1 - current];
            if (uiextra)
                result = arspDest->DoTruncate(uiextra);
            if (result != 0)
                FUN_141b886c0(DAT_142e13f18, FUN_141b41fe0(&arspOp->kName));
        }
        if (result == 0 && !bCancel) {
            FUN_141b886c0(DAT_142e13f48, FUN_141b41fe0(&arspOp->kName));
            FUN_141b8f5f0(arCtx.pDrive);
            arspOp->Finish(arCtx.pDrive);
        }
    }
    arspDest->Unlock();
    arFunctor.spStream->Unlock();
    return result;
}
}   // namespace f4m_141b89de0
