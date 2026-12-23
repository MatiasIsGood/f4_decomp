// src/f4staging/f4blk_140f00000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"

// @f4 0x140f07000
namespace f4m_140f07000 {
// src: PC_PDB_2019 0x140f07000
// Walks one process-level actor-handle array and runs the operator on each loaded actor.

class HandleManager;

class TESForm {
public:
	virtual ~TESForm();
	char _pad8[8];
	unsigned int formFlags;
	char _pad14[0xc];
};

class BSHandleRefObject {
public:
	virtual ~BSHandleRefObject();
	virtual void DeleteThis();

	unsigned int m_uiRefCount;
};

class TESObjectREFR : public TESForm {
public:
	BSHandleRefObject handleRef;
};

class Actor : public TESObjectREFR {
};

static_assert(offsetof(TESForm, formFlags) == 0x10, "formFlags");
static_assert(offsetof(TESObjectREFR, handleRef) == 0x20, "handleRef");

template <class T>
class NiPointer {
public:
	T* m_pObject;
};

template <unsigned int FREE, unsigned int AGE>
class BSUntypedPointerHandle {
public:
	BSUntypedPointerHandle() {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_bits(other.m_bits) {}

	unsigned int m_bits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
	BSPointerHandle() {}
	BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
	static bool GetSmartPointer(
		BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
		NiPointer<T>& aspPointer);
};

class BSTArrayIteratorBase {
public:
	~BSTArrayIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase {
public:
	BSTArrayIterator() : p(0) {}
	explicit BSTArrayIterator(T* ap) : p(ap) {}

	bool operator!=(const BSTArrayIterator& aRhs) const { return p != aRhs.p; }
	BSTArrayIterator& operator++()
	{
		++p;
		return *this;
	}
	T& operator*() const { return *p; }

	T* p;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
	__forceinline BSTArrayIterator<T> begin()
	{
		T* first = 0;
		if (size) {
			first = static_cast<T*>(data);
		}
		return BSTArrayIterator<T>(first);
	}

	__forceinline BSTArrayIterator<T> end()
	{
		T* last;
		if (!size) {
			last = 0;
		} else {
			last = static_cast<T*>(data) + size;
		}
		return BSTArrayIterator<T>(last);
	}
};

class MobIterOperator {
public:
	virtual ~MobIterOperator();
	virtual void Operate(Actor* apActor);

	int iProcessLevel;
};

class ProcessLists {
public:
	char _pad[0xa0];
	BSTArray<unsigned int>* AllProcessArrays[4];

	void IterateMobs(MobIterOperator& arIterOp);
};

static_assert(offsetof(ProcessLists, AllProcessArrays) == 0xa0, "AllProcessArrays");
static_assert(offsetof(MobIterOperator, iProcessLevel) == 0x8, "iProcessLevel");

void ProcessLists::IterateMobs(MobIterOperator& arIterOp)
{
	BSTArray<unsigned int>& arr = *AllProcessArrays[arIterOp.iProcessLevel];
	for (unsigned int& bits : arr) {
		BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hactor;
		hactor.m_bits = bits;
		NiPointer<Actor> spactor;
		spactor.m_pObject = 0;
		BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
		Actor* pActor = spactor.m_pObject;
		if (pActor) {
			unsigned char stillLoading = static_cast<unsigned char>(pActor->formFlags >> 21);
			if ((stillLoading & 1) == 0) {
				arIterOp.Operate(pActor);
			}

			BSHandleRefObject* pRef = &pActor->handleRef;
			unsigned int uiNewRefCount = static_cast<unsigned int>(
				_InterlockedDecrement(reinterpret_cast<long*>(&pRef->m_uiRefCount)));
			if ((uiNewRefCount & 0x3FF) == 0) {
				pRef->DeleteThis();
			}
		}
	}
}
}   // namespace f4m_140f07000

// @f4 0x140f07bb0
namespace f4m_140f07bb0 {
// src: PC_PDB_2019 0x140f07bb0

// Walks the seven global crime lists. A crime whose criminal or victim is the
// given reference is unlinked and deleted; otherwise the reference, when it is
// an actor, is dropped from the crime's know list and its pending reaction.

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* apHeap, int* apInitState) throw();

static inline void HeapFree(void* apMemory)
{
    MemoryManager* pheap = &DAT_1438cc980;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(pheap, &DAT_1438cce00);
    pheap->Deallocate(apMemory, false);
}

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd((long*)&uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

    uint32_t uiRefCount;
};

class TESForm
{
public:
    virtual ~TESForm() throw();

    uint8_t GetFormType() const { return cFormType; }

    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t cFormType;                // +0x1a
    uint8_t unk1b;
    uint32_t unk1c;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Crime;

class AIProcess
{
public:
    Crime* GetCrimeReaction() throw();
    void SetCrimeReaction(Crime* apCrime) throw();
};

class Actor : public TESObjectREFR
{
public:
    uint8_t unk030[0x2d0];
    AIProcess* currentProcess;        // +0x300
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pold = m_pObject;
            m_pObject = apObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

struct HandleTableEntry
{
    uint32_t uiState;
    BSHandleRefObject* pObject;
};

extern HandleTableEntry DAT_1438cd030[];
extern BSPointerHandle<Actor> DAT_1438cce04;

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject) throw();

    static __forceinline bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        uint32_t uihandle = ahHandle.uiHandle;
        if (uihandle) {
            uint32_t uiindex = uihandle & 0x1fffff;
            uint32_t uiage = uihandle & 0x3e00000;
            HandleTableEntry& rentry = DAT_1438cd030[uiindex];
            aspObject = static_cast<T*>(rentry.pObject);
            if (!(rentry.uiState & 0x4000000) || (rentry.uiState & 0x3e00000) != uiage
                || (aspObject->uiRefCount >> 11) != uiindex)
                aspObject = 0;
        }
        return aspObject != 0;
    }
};

inline BSPointerHandle<Actor> GetActorHandle(Actor* apActor)
{
    if (!(apActor->uiRefCount & 0x3ff))
        return DAT_1438cce04;
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
}

class Crime
{
public:
    ~Crime() throw();
    static void operator delete(void* apMemory) { HeapFree(apMemory); }

    void RemoveActorKnowList(BSPointerHandle<Actor> ahActor) throw();

    uint64_t unk00;
    BSPointerHandle<Actor> hVictim;   // +0x08
    BSPointerHandle<Actor> hCriminal; // +0x0c
};

void FUN_1400aa840(BSSimpleList<Crime*>* apNode) throw();

static inline void DeleteNode(BSSimpleList<Crime*>* apNode)
{
    FUN_1400aa840(apNode);
    HeapFree(apNode);
}

static inline bool IsEmpty(const BSSimpleList<Crime*>* apList)
{
    return !apList->m_pkNext && !apList->m_item;
}

// Drops the first node of the list by pulling the second one into it.
static __forceinline void RemoveHead(BSSimpleList<Crime*>* apList)
{
    BSSimpleList<Crime*>* pnext = apList->m_pkNext;
    if (pnext) {
        apList->m_pkNext = pnext->m_pkNext;
        apList->m_item = pnext->m_item;
        pnext->m_pkNext = 0;
        DeleteNode(pnext);
    } else {
        apList->m_item = 0;
    }
}

static __forceinline void Remove(BSSimpleList<Crime*>* apList, Crime* apItem)
{
    if (IsEmpty(apList))
        return;
    BSSimpleList<Crime*>* pnode = apList;
    BSSimpleList<Crime*>* pprev = apList;
    do {
        if (pnode->m_item == apItem) {
            if (pnode == apList) {
                RemoveHead(apList);
            } else {
                pprev->m_pkNext = pnode->m_pkNext;
                pnode->m_pkNext = 0;
                DeleteNode(pnode);
            }
            return;
        }
        pprev = pnode;
        pnode = pnode->m_pkNext;
    } while (pnode);
}

struct PositionPlayerEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() throw() {}
};

class ProcessLists : public BSTEventSink<PositionPlayerEvent>
{
public:
    void NullOutActorInCrimeList(TESObjectREFR* apRef);

    uint8_t unk08[0xb8];
    BSSimpleList<Crime*>* GlobalCrimeListArray[7]; // +0xc0
};

void ProcessLists::NullOutActorInCrimeList(TESObjectREFR* apRef)
{
    BSSimpleList<Crime*>** pit = GlobalCrimeListArray;
    BSSimpleList<Crime*>** pend = pit + 7;
    for (; pit != pend; ++pit) {
        BSSimpleList<Crime*>* pprev = 0;
        BSSimpleList<Crime*>* pnode = *pit;
        while (pnode) {
            if (IsEmpty(pnode))
                break;
            Crime* pcrime = pnode->m_item;
            if (pcrime) {
                NiPointer<Actor> spcriminal;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pcrime->hCriminal, spcriminal);
                NiPointer<Actor> spvictim;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pcrime->hVictim, spvictim);
                if (spcriminal == apRef || spvictim == apRef) {
                    if (pprev) {
                        Remove(pprev, pcrime);
                        pnode = pprev->m_pkNext;
                    } else {
                        RemoveHead(pnode);
                    }
                    delete pcrime;
                } else {
                    if (apRef) {
                        Actor* pactor = apRef->GetFormType() == 0x41 ? static_cast<Actor*>(apRef) : 0;
                        if (pactor) {
                            if (pactor->currentProcess && pactor->currentProcess->GetCrimeReaction() == pcrime)
                                pactor->currentProcess->SetCrimeReaction(0);
                            pcrime->RemoveActorKnowList(GetActorHandle(pactor));
                        }
                    }
                    pprev = pnode;
                    pnode = pnode->m_pkNext;
                }
            } else if (pprev) {
                pnode = pprev->m_pkNext;
            } else {
                RemoveHead(pnode);
            }
        }
    }
}
}   // namespace f4m_140f07bb0
