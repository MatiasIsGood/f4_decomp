// src/f4staging/f4blk_140f00000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"

// @f4 0x140f05460
namespace f4m_140f05460 {
// src: PC_PDB_2019 0x140f05460
// Walks HighActorHandleArray and skips fade-in on each actor's AI process.

class HandleManager;

class TESForm {
public:
	virtual ~TESForm();
};

class BSHandleRefObject {
public:
	virtual ~BSHandleRefObject();
	virtual void DeleteThis();

	unsigned int m_uiRefCount;
};

class TESObjectREFR : public TESForm {
public:
	char _pad[0x18];
	BSHandleRefObject handleRef;
};

class Actor;

class AIProcess {
public:
	void SkipFadeIn(Actor* apActor);
};

class Actor : public TESObjectREFR {
public:
	char _pad_actor[0x300 - 0x30];
	AIProcess* pCurrentProcess;
};

static_assert(offsetof(TESObjectREFR, handleRef) == 0x20, "handleRef");
static_assert(offsetof(Actor, pCurrentProcess) == 0x300, "pCurrentProcess");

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
	BSTArrayIterator<T> begin()
	{
		T* first = 0;
		if (size) {
			first = static_cast<T*>(data);
		}
		return BSTArrayIterator<T>(first);
	}

	BSTArrayIterator<T> end()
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

class ProcessLists {
public:
	char _pad[0x40];
	BSTArray<unsigned int> HighActorHandleArray;

	void SkipHighListFadeIn();
};

static_assert(offsetof(ProcessLists, HighActorHandleArray) == 0x40, "HighActorHandleArray");

void ProcessLists::SkipHighListFadeIn()
{
	for (unsigned int& bits : HighActorHandleArray) {
		BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hactor;
		hactor.m_bits = bits;
		NiPointer<Actor> spactor;
		spactor.m_pObject = 0;
		BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
		Actor* pActor = spactor.m_pObject;
		if (pActor) {
			pActor->pCurrentProcess->SkipFadeIn(pActor);

			BSHandleRefObject* pRef = &pActor->handleRef;
			unsigned int uiNewRefCount = static_cast<unsigned int>(
				_InterlockedDecrement(reinterpret_cast<long*>(&pRef->m_uiRefCount)));
			if ((uiNewRefCount & 0x3FF) == 0) {
				pRef->DeleteThis();
			}
		}
	}
}
}   // namespace f4m_140f05460

// @f4 0x140f05580
namespace f4m_140f05580 {
class Actor;
class AIProcess;
class TESObjectREFR;
class HandleManager;

inline bool IsBitSet(unsigned int auiFlags, unsigned int auiBit)
{
    return ((auiFlags >> auiBit) & 1) != 0;
}

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    void reset() {
        if (m_pObject) {
            NiPointer previous;
            previous.m_pObject = m_pObject;
            m_pObject = nullptr;
        }
    }
    NiPointer& operator=(const NiPointer& arOther) { return *this = arOther.m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut.reset();
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
struct BSTArrayIterator : BSTArrayIteratorBase {
    T* pCurrent;
    explicit BSTArrayIterator(T* p) : pCurrent(p) {}
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin()
    {
        return Iterator(!size ? 0 : static_cast<T*>(data));
    }
    Iterator end() { return Iterator(!size ? 0 : static_cast<T*>(data) + size); }
    T& operator[](unsigned i) { return static_cast<T*>(data)[i]; }
    int Find(const T& item) {
        int index = -1;
        const unsigned numItems = size;
        for (unsigned i = 0; i < numItems && index == -1; ++i) {
            if ((*this)[i].iBits == item.iBits) index = i;
        }
        return index;
    }
    void RemoveFast(unsigned index) {
        unsigned remaining = size - index - 1;
        unsigned count = remaining < 1 ? remaining : 1;
        MoveItems(data, index, size - count, count, sizeof(T));
        --size;
    }
};
class ActorValueInfo;
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&);
};
class ActorValue {
public:
    char attributes[0xd8];
    ActorValueInfo* pHEALTH;
};
template<class T> class BSTSingletonImplicit { public: static T& QInstance(); };
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char eventSinks[0x58-0x30];
    ActorValueOwner actorValues;
    char referenceState[0xe0-0x60];
    TESBoundObject* pObjectReference;
};
class Actor : public TESObjectREFR {
public:
    char actorState[0x300-0xe8];
    AIProcess* pCurrentProcess;
    ActorHandle GetActorHandle();
    void InitPackageLocations(bool);
    void SetLifeState(int state) {
        struct Dispatch {
            void (*preceding[261])();
            void (*SetLifeState)(Actor*, int);
        };
        (*reinterpret_cast<Dispatch* const*>(this))->SetLifeState(this, state);
    }
    bool HasUsableBase() const { return !IsBitSet(iFormFlags,5) && pObjectReference; }
    float Health() {
        const ActorValueInfo& health = *BSTSingletonImplicit<ActorValue>::QInstance().pHEALTH;
        return actorValues.GetActorValue(health);
    }
};
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern BSSpinLock DAT_145ac8ed0;
static __forceinline void LockProcessList(BSSpinLock& lock) {
    unsigned thread = GetCurrentThreadId();
    if (lock.owningThread == thread)
        _InterlockedIncrement(reinterpret_cast<long*>(const_cast<unsigned*>(&lock.lockCount)));
    else {
        unsigned attempts = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<unsigned*>(&lock.lockCount)),1,0) != 0) {
            if (attempts < 10000) { ++attempts; Sleep(0); }
            else Sleep(1);
        }
        lock.owningThread = thread;
        _mm_mfence();
    }
}
class ProcessLists {
public:
    char actorListState[0xa0];
    BSTArray<ActorHandle>* AllProcessArrays[4];
    void InitPackageLocations();
    __forceinline void RemoveLowActor(const ActorHandle& handle) {
        LockProcessList(DAT_145ac8ed0);
        BSTArray<ActorHandle>* list = AllProcessArrays[3];
        int index = list->Find(handle);
        if (index != -1) AllProcessArrays[3]->RemoveFast(index);
        DAT_145ac8ed0.Unlock();
    }
};
enum CALENDAR_MONTH {};
class Calendar { public: unsigned GetYear() const; CALENDAR_MONTH GetMonth() const; };
extern Calendar *DAT_1458d0ac0;
extern float DAT_145ac73e4;
extern unsigned DAT_145ac73ec;
extern int DAT_145ac73e8;
extern unsigned char DAT_145ac73e1;
extern float FUN_140d1dae0(const Calendar *);
extern unsigned char FUN_140d1dac0(const Calendar *);

// src: PC_PDB_2019 0x140f05580
void ProcessLists::InitPackageLocations() {
    DAT_145ac73e4 = FUN_140d1dae0(DAT_1458d0ac0);
    DAT_145ac73ec = DAT_1458d0ac0->GetYear();
    DAT_145ac73e8 = DAT_1458d0ac0->GetMonth();
    DAT_145ac73e1 = FUN_140d1dac0(DAT_1458d0ac0);
    for (BSTArray<ActorHandle>* list : AllProcessArrays) {
        if (!list) continue;
        for (ActorHandle hactor : *list) {
            NiPointer<Actor> spactor;
            ActorManager::GetSmartPointer(hactor, spactor);
            if (spactor) {
                if (spactor->HasUsableBase() && spactor->Health() > 0.0f)
                    spactor->InitPackageLocations(false);
                else {
                    if (spactor->HasUsableBase() && !(spactor->Health() > 0.0f))
                        spactor->SetLifeState(2);
                    if (spactor->pCurrentProcess)
                        RemoveLowActor(spactor->GetActorHandle());
                }
            }
        }
    }
}
}   // namespace f4m_140f05580
