// src/f4staging/f4blk_141370000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include <memory>

// @f4 0x1413773f0
namespace f4m_1413773f0 {
struct BSStorage;
struct Queue;
template <typename T> struct BSScrapArray;

struct GameVM {
    unsigned char unk0[0x8720];
    BSSpinLock kRenderSafeQueueLock;
    Queue* pRenderSafeQueueToReadFrom;
    Queue* pRenderSafeQueueToWriteTo;
    BSSpinLock kPostRenderQueueLock;
    Queue* pPostRenderQueueToReadFrom;
    Queue* pPostRenderQueueToWriteTo;

    bool LoadDelayedFunctors(const BSStorage& aStorage, unsigned short aLoadedVersion, BSScrapArray<unsigned int>& arFailedLatents, bool& arDataValid);
};

extern bool FUN_141377af0(GameVM* vm, const BSStorage& aStorage, unsigned short aLoadedVersion, Queue* q, BSScrapArray<unsigned int>& arFailedLatents, bool& arDataValid);

// src: PC_PDB_2019 0x1413773f0
bool GameVM::LoadDelayedFunctors(const BSStorage& aStorage, unsigned short aLoadedVersion, BSScrapArray<unsigned int>& arFailedLatents, bool& arDataValid) {
    bool ok = false;
    kRenderSafeQueueLock.Lock();
    ok = FUN_141377af0(this, aStorage, aLoadedVersion, pRenderSafeQueueToReadFrom, arFailedLatents, arDataValid) &&
         FUN_141377af0(this, aStorage, aLoadedVersion, pRenderSafeQueueToWriteTo, arFailedLatents, arDataValid);
    if (&kRenderSafeQueueLock) {
        kRenderSafeQueueLock.Unlock();
    }
    kPostRenderQueueLock.Lock();
    ok = ok &&
         FUN_141377af0(this, aStorage, aLoadedVersion, pPostRenderQueueToReadFrom, arFailedLatents, arDataValid) &&
         FUN_141377af0(this, aStorage, aLoadedVersion, pPostRenderQueueToWriteTo, arFailedLatents, arDataValid);
    if (&kPostRenderQueueLock) {
        kPostRenderQueueLock.Unlock();
    }
    return ok;
}
}   // namespace f4m_1413773f0

// @f4 0x1413775f0
namespace f4m_1413775f0 {
struct Handler_1413775f0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual uint64_t GetCurrent();      // slot 6 (0x30)
};

struct Listener_1413775f0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void Changed(uint64_t first, uint64_t second);  // slot 0x20 (0x100)
};

struct Controller_1413775f0 {
    uint8_t unk000[0xb0];
    Listener_1413775f0* listener;       // 0xB0
    uint8_t unkB8[0x128];
    Handler_1413775f0 handler;          // 0x1E0
    uint8_t unk1E8[0x308];
    uint8_t tracker[0x10];              // 0x4F0
};

extern void* DAT_145adcbb0;
extern void* DAT_1459da220;
extern void* DAT_1459da228;

void FUN_141343830(void* tracker, uint64_t first, uint64_t second);
void FUN_1412ebfa0(void* target, uint64_t first, uint64_t second);
void FUN_14147ae90(void* target, uint64_t first, uint64_t second);
void FUN_141330c50(void* target, uint64_t first, uint64_t second);

void FUN_1413775f0(Controller_1413775f0* controller, uint64_t first, uint64_t second)
{
    if (first == controller->handler.GetCurrent())
        return;
    if (second == controller->handler.GetCurrent())
        return;
    FUN_141343830(controller->tracker, first, second);
    controller->listener->Changed(first, second);
    FUN_1412ebfa0(DAT_145adcbb0, first, second);
    FUN_14147ae90(DAT_1459da220, first, second);
    FUN_141330c50(DAT_1459da228, first, second);
}
}   // namespace f4m_1413775f0

// @f4 0x141377980
namespace f4m_141377980 {
// Returns the current game-time value in seconds.  src: traced callee
extern "C" float FUN_140d1db20(void* pObject);

// The global timing object.  src: data in the executable
extern "C" void* DAT_1458d0ac0;

// Milliseconds per second.  src: data in the executable (1000.0f)
extern "C" const float DAT_142c54438;

// The object holding the converted time.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x614];
    int32_t m_iField614;   // +0x614
};

// Stores the current game time in milliseconds.  src: reasoned name
//
// The conversion goes through int64_t so cl keeps the game's 64-bit
// `cvttss2si rax, xmm0` and then stores the low dword.  Keeping the
// multiplication inside the assignment lets cl fold the constant into the
// `mulss xmm0, [DAT_142c54438]` memory operand.
void FUN_141377980(Self* self)
{
    self->m_iField614 =
        (int32_t)(int64_t)(FUN_140d1db20(DAT_1458d0ac0) * DAT_142c54438);
}
}   // namespace f4m_141377980

// @f4 0x1413779c0
namespace f4m_1413779c0 {
// GameVM::SaveDelayFunctorQueue (0x1413779c0): counts and serializes a queue of delayed script functors.

// src: PC_PDB_2019 (BSStorageDefs::ErrorCode, BSStorageDefs::StreamBuffer)
namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };

    class StreamBuffer
    {
    public:
        unsigned char* pBuffer;
        unsigned __int64 uiSize;
        unsigned char* pCurrent;
    };
}

// src: PC_PDB_2019 (BSStorage)
class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, int aeSeekMode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiBytes, unsigned char* apBuffer) const = 0;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiBytes, const unsigned char* apBuffer) = 0;

    // Writes a POD value through the stream buffer when active, falling back to virtual Write.
    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue)
    {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
                *reinterpret_cast<T*>(pBuffer->pCurrent) = aValue;
                pBuffer->pCurrent += sizeof(T);
            }
        }
        else
        {
            eResult = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
        }
        return eResult;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiBytes);

    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

namespace GameScript
{
    // src: PC_PDB_2019 (GameScript::DelayFunctor)
    class DelayFunctor
    {
    public:
        bool Save(BSStorage& arkStorage) const;
    };
}

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount, BSTSmartPointer)
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}

template <class T>
class BSTFreeList;

// src: PC_PDB_2019 (BSTFreeListElem)
template <class T>
struct BSTFreeListElem
{
    T RawElem;
    BSTFreeListElem<T>* pNext;
};

// src: PC_PDB_2019 (BSTMessageQueue, BSTCommonMessageQueue, BSTCommonLLMessageQueue)
template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& arMessage) = 0;
    virtual bool TryPush(const T& arMessage) = 0;
    virtual bool Pop(T& arMessage) = 0;
    virtual bool TryPop(T& arMessage) = 0;
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T>
{
public:
    bool TryLockQueue() const
    {
        bool bLocked = (_InterlockedCompareExchange(&uiLock, 1, 0) == 0);
        if (bLocked)
            _mm_mfence();
        return bLocked;
    }

    void UnlockQueue() const
    {
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }

    mutable volatile long uiLock;
};

template <class T>
class BSTCommonLLMessageQueue : public BSTCommonMessageQueue<T>
{
public:
    // Walks all queued elements under the queue lock until the functor returns kAbort.
    template <class Functor>
    void ForEach(Functor& arFunctor) const
    {
        while (!this->TryLockQueue())
        {
        }
        for (const BSTFreeListElem<T>* pElem = pHead; pElem; pElem = pElem->pNext)
        {
            if (arFunctor(pElem->RawElem) == BSContainer::kAbort)
                break;
        }
        this->UnlockQueue();
    }

    BSTFreeList<T>* pFreeList;
    BSTFreeListElem<T>* pHead;
    BSTFreeListElem<T>** ppTail;
};

namespace
{
    // src: PC_PDB_2019 (SaveDelayedFunctorsFunctor)
    class SaveDelayedFunctorsFunctor
    {
    public:
        explicit SaveDelayedFunctorsFunctor(BSStorage& arkStorage)
            : bSuccess(true), rkStorage(arkStorage)
        {
        }

        BSContainer::ForEachResult operator()(const BSTSmartPointer<GameScript::DelayFunctor>& arFunctor)
        {
            bSuccess = bSuccess && arFunctor->Save(rkStorage);
            return bSuccess ? BSContainer::kContinue : BSContainer::kAbort;
        }

        bool bSuccess;
        BSStorage& rkStorage;
    };

    class CountFunctor
    {
    public:
        CountFunctor() : uiCount(0) {}

        BSContainer::ForEachResult operator()(const BSTSmartPointer<GameScript::DelayFunctor>&)
        {
            ++uiCount;
            return BSContainer::kContinue;
        }

        unsigned int uiCount;
    };
}

// src: PC_PDB_2019 (GameVM)
class GameVM
{
private:
    // src: PC_PDB_2019 0x1413779c0
    bool SaveDelayFunctorQueue(
        BSStorage& arkStorage,
        const BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> >* apQueue) const;
};

// src: PC_PDB_2019 0x1413779c0
bool GameVM::SaveDelayFunctorQueue(
    BSStorage& arkStorage,
    const BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> >* apQueue) const
{
    CountFunctor kCounter;
    apQueue->ForEach(kCounter);

    bool bSuccess = (arkStorage.Write(kCounter.uiCount) == BSStorageDefs::kSuccess);
    if (bSuccess)
    {
        SaveDelayedFunctorsFunctor kSaver(arkStorage);
        apQueue->ForEach(kSaver);
        bSuccess = kSaver.bSuccess;
    }

    return bSuccess;
}
}   // namespace f4m_1413779c0

// @f4 0x141377f20
namespace f4m_141377f20 {
namespace BSStorageDefs {
enum ErrorCode { OK = 0 };
struct StreamBuffer {
    uint64_t Capacity;
    void* Buffer;
    uint8_t* pHead;
};
}
class BSStorage {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Method4();
    virtual int WriteBytes(uint64_t count, const void* data);
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t count);
public:
    uint32_t refCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
    template <class T> int Write(T code) {
        int error;
        if (UseStreamBuffer && upStreamBuffer) {
            error = PrepareStreamBuffer(sizeof(T));
            if (error == 0) {
                BSStorageDefs::StreamBuffer* stream = upStreamBuffer;
                memcpy(stream->pHead, &code, sizeof(T));
                stream->pHead += sizeof(T);
            }
        } else {
            error = WriteBytes(sizeof(T), &code);
        }
        return error;
    }
};
int FUN_1404447e0(BSStorage* storage, unsigned int value);
namespace {
class BaseCallbackAdapter {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Method4();
    virtual void Method5();
    virtual void Method6();
    virtual int GetType() const;
    virtual bool HasCallback() const;
    virtual bool SaveCallback(BSStorage& storage) const;
    uint64_t field08;
    uint64_t field10;
    uint32_t data;
    bool Save(BSStorage& storage) const;
};
// src: PC_PDB_2019 0x141377f20
bool BaseCallbackAdapter::Save(BSStorage& storage) const
{
    int type = HasCallback() ? GetType() : 0;
    uint8_t code = (uint8_t)type;
    bool result = storage.Write(code) == 0;
    if (result && type) {
        result = SaveCallback(storage) && FUN_1404447e0(&storage, data) == 0;
    }
    return result;
}
}
}   // namespace f4m_141377f20
