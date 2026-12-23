// src/f4staging/f4blk_140d20000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140d24b50
namespace f4m_140d24b50 {
class NiAVObject;
class NiLight;
class BGSProjectile;
class TESObjectWEAP;
class TESObjectREFR;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    uint32_t m_handle;
};

template <unsigned int N, unsigned int M>
class BSUntypedPointerHandle {};

class MuzzleFlash {
public:
    ~MuzzleFlash();

    bool bEnabled;
    bool bMPSEnabled;
    bool bUpdateLight;
    float fEnableTimer;
    float fDurationTimer;
    NiPointer<NiAVObject> spAVObject;
    NiPointer<NiAVObject> spFireNode;
    NiPointer<NiLight> spLight;
    BGSProjectile* pProjectile;
    TESObjectWEAP* pWeaponSource;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hParentReference;
};

template <class T, unsigned int N>
class QueueWithOverflow {
public:
    void Push(const T& arItem);
    uint64_t queueState[4];
};

extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

struct AutoMemContext {
    uint32_t savedContext;
    AutoMemContext(uint32_t aNewContext) : savedContext(DAT_146a8c9c0) {
        DAT_146a8c9c0 = aNewContext;
    }
    ~AutoMemContext() {
        DAT_146a8c9c0 = savedContext;
    }
};

struct MuzzleFlashCleanupQueue {
    uint64_t cleanupState[16];
    QueueWithOverflow<MuzzleFlash const*, 32> queue;
};

extern MuzzleFlashCleanupQueue* DAT_145a73d60;

struct PositionPlayerEvent;

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

class IDDQueueCollection {
public:
    virtual bool ShouldQueue();
};

namespace {
class DDQueueCollection : public BSTEventSink<PositionPlayerEvent>, public IDDQueueCollection {
public:
    void Add(MuzzleFlash const* apFlash);
};

// src: PC_PDB_2019 0x140d24b50
void DDQueueCollection::Add(MuzzleFlash const* apFlash) {
    if (!apFlash) {
        return;
    }
    MuzzleFlashCleanupQueue* pQueue = DAT_145a73d60;
    MuzzleFlash* pFlash = const_cast<MuzzleFlash*>(apFlash);
    if (ShouldQueue()) {
        AutoMemContext memCtx(0x56);
        pQueue->queue.Push(apFlash);
    } else {
        AutoMemContext memCtx(0x56);
        pFlash->~MuzzleFlash();
        MemoryManager::Instance().Deallocate(pFlash, false);
    }
}
}
}   // namespace f4m_140d24b50

// @f4 0x140d24e80
namespace f4m_140d24e80 {
class BSFixedString
{
public:
	BSFixedString(const char* apString);
	BSFixedString(const BSFixedString& arString);
	~BSFixedString();

	void* pData;
};

namespace DeferredDeleter
{
	class QueueStatusEvent
	{
	public:
		QueueStatusEvent(const BSFixedString& arName, uint32_t auiA, uint32_t auiB) : Name(arName), uiA(auiA), uiB(auiB) {}

		BSFixedString Name;
		uint32_t uiA;
		uint32_t uiB;
	};
}

template <class Event> class BSTEventSource
{
public:
	void Notify(const Event& arEvent);
	bool HasSinks() const { return Sinks.size > 0; }

	uint32_t Lock[2];
	struct Array : BSTArrayHeapAllocator, BSTArrayBase {} Sinks;
};

class IDeferredQueue
{
public:
	virtual ~IDeferredQueue();
	virtual void F08();
	virtual const char* GetName() const;
	virtual void F18();
	virtual uint32_t GetB() const;
	virtual uint32_t GetA() const;
};

struct QueueIter
{
	IDeferredQueue** p;
	QueueIter(IDeferredQueue** ap) : p(ap) {}
	bool operator!=(const QueueIter& r) const { return p != r.p; }
	void operator++() { ++p; }
	IDeferredQueue* operator*() const { return *p; }
};

struct QueueArray : BSTArrayHeapAllocator, BSTArrayBase
{
	QueueIter begin() const { return !size ? 0 : (IDeferredQueue**)data; }
	QueueIter end() const { return !size ? 0 : (IDeferredQueue**)data + size; }
};

class DDQueueCollection
{
public:
	void FUN_140d24e80();

	uint8_t pad00[0x10];
	QueueArray Queues;
	uint8_t pad28[0x8];
	BSTEventSource<DeferredDeleter::QueueStatusEvent> StatusSource;
};

// src: PC_PDB_2019 0x140d24e80
void DDQueueCollection::FUN_140d24e80()
{
	if (StatusSource.HasSinks())
	{
		for (QueueIter it = Queues.begin(), e = Queues.end(); it != e; ++it)
		{
			IDeferredQueue* q = *it;
			StatusSource.Notify(DeferredDeleter::QueueStatusEvent(BSFixedString(q->GetName()), q->GetA(), q->GetB()));
		}
	}
}
}   // namespace f4m_140d24e80
