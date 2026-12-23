// src/f4staging/f4blk_1411c0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x1411c1290
namespace f4m_1411c1290 {
// src: PC_PDB_2019 0x1411c1290
// CombatBehaviorAttackFromCover::ProcessEvent -- handle a suppressive fire request.

extern float DAT_1437214a0;
extern float DAT_145ac7a08;

class CombatController;
class Actor;
class CombatSuppressiveFireBehavior;
class CombatBehaviorContextCover;

struct CombatFlagsT {
    uint32_t value;
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <class T, class A>
class BSTArray {
public:
    template <class U, class V>
    uint32_t Add(U value, V controller);
};

class CombatSuppressiveFireRequest {
public:
    BSTArray<BSTTuple<float, CombatController*>, BSTArrayHeapAllocator> SuppressorArray;
    char gap0[0x18 - sizeof(BSTArray<BSTTuple<float, CombatController*>, BSTArrayHeapAllocator>)];
    Actor* pActor;
    char gap1[0x40 - 0x20];
    CombatSuppressiveFireBehavior* spBehavior;
    char gap2[4];
    CombatFlagsT Flags;
};

class CombatSuppressiveFireBehavior {
public:
    void StartedSuppression();
};

class CombatBehaviorContextCover {
public:
    bool StartSuppressiveFireBehavior(CombatSuppressiveFireRequest& arRequest);
    float CalculateSuppressiveFireScore(const CombatSuppressiveFireRequest& arRequest) const;
};

struct SuppressorEntry {
    float fScore;
    uint32_t uiPad;
    uint32_t uiOffset;
    uint32_t uiPad2;
};

struct SuppressorArray {
    void* pBase;
    uint32_t uiCount;
    uint32_t uiPad;
    uint32_t uiFlags;
    uint32_t uiPad2;
    SuppressorEntry* pEntries;
};

struct SuppressionOwner {
    char gap[0x68];
    CombatController* pController;
};

struct SuppressionState {
    char gap0[0x128];
    SuppressorArray* pArray;
    uint32_t uiIndex;
    char gap1[0x24];
    SuppressionOwner* pOwner;
};

extern __declspec(thread) SuppressionState* DAT_146a8c8f0;

class CombatBehaviorAttackFromCover {
public:
    void ProcessEvent(CombatSuppressiveFireRequest& arRequest);
private:
    char gap0[0xc];
    float fAttackTime;
    float fWaitTime;
};

void CombatBehaviorAttackFromCover::ProcessEvent(CombatSuppressiveFireRequest& arRequest)
{
    const bool suppress = ((arRequest.Flags.value >> 29) & 1) != 0;
    if (suppress) {
        SuppressionState* state = DAT_146a8c8f0;
        SuppressorArray* array = state->pArray;
        uint32_t index = state->uiIndex;
        SuppressorEntry* entries = (array->uiFlags & 0x80000000) ? (SuppressorEntry*)((char*)array + 0x18) : array->pEntries;
        CombatBehaviorContextCover* target = (CombatBehaviorContextCover*)((char*)array->pBase + entries[index].uiOffset);
        if (target->StartSuppressiveFireBehavior(arRequest)) {
            arRequest.spBehavior->StartedSuppression();
            const float wait = DAT_1437214a0;
            fAttackTime = DAT_145ac7a08;
            fWaitTime = wait;
        }
    } else {
        SuppressionState* state = DAT_146a8c8f0;
        SuppressorArray* array = state->pArray;
        uint32_t index = state->uiIndex;
        SuppressorEntry* entries = (array->uiFlags & 0x80000000) ? (SuppressorEntry*)((char*)array + 0x18) : array->pEntries;
        CombatBehaviorContextCover* target = (CombatBehaviorContextCover*)((char*)array->pBase + entries[index].uiOffset);
        const float score = target->CalculateSuppressiveFireScore(arRequest);
        if (score > 0.0f)
            arRequest.SuppressorArray.Add(score, DAT_146a8c8f0->pOwner->pController);
    }
}
}   // namespace f4m_1411c1290

// @f4 0x1411c15d0
namespace f4m_1411c15d0 {
extern "C" void FUN_140e8f060(void* self, void* arg);
extern "C" void FUN_14108bbf0(void* self, void* arg);

extern "C" void FUN_1411c15d0(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_140e8f060(p + 4, arg);
    FUN_140e8f060(p + 0xc, arg);
    FUN_14108bbf0(arg, *reinterpret_cast<void**>(p + 0x18));
}
}   // namespace f4m_1411c15d0

// @f4 0x1411c1620
namespace f4m_1411c1620 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two floats read from a source by FUN_140e8f110 (which then adjusts the first when it is out of range).
struct FloatPair
{
	float m_first;   // 0
	float m_second;  // 4
};

NiRefObject* FUN_14108b190(void* a_source);
void FUN_140e8f110(FloatPair* a_pair, void* a_source);

// Two float pairs at +4 and +0xc and a reference-counted pointer at +0x18, all set from one source by FUN_1411c1620.
struct PairsAndPointer_1411c1620
{
	int                    unk00;      // 00
	FloatPair              m_first;    // 04
	FloatPair              m_second;   // 0C
	NiPointer<NiRefObject> m_pointer;  // 18

	void FUN_1411c1620(void* a_source);
};

void PairsAndPointer_1411c1620::FUN_1411c1620(void* a_source)
{
	FUN_140e8f110(&m_first, a_source);
	FUN_140e8f110(&m_second, a_source);
	NiRefObject* object = FUN_14108b190(a_source);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace f4m_1411c1620

// @f4 0x1411c1690
namespace f4m_1411c1690 {
// src: PC_PDB_2019 0x1411c1690
// void CombatBehaviorBlindFireFromCover::Enter() (Game/AI/Combat/CombatBehaviorUseCover.cpp): clears one of the
// thread's current combat attacker's state bits and starts the behavior's two timers from their globals.

// src: RTTI (BSHandleRefObject: NiRefObject whose low 10 count bits are the reference count)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();

    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;  // 08
};

// src: RTTI (Actor; its BSHandleRefObject base sits at +0x20)
class Actor
{
public:
    void* vtable;                  // 00
    void* formData[3];             // 08
    BSHandleRefObject handleRef;   // 20
    char unk30[0x43c - 0x30];
    uint32_t uiBoolBits;           // 43C
};

// src: PC_PDB_2019 (BSPointerHandle<Actor>)
struct ActorHandle
{
    ActorHandle(const ActorHandle& rhs) : handle(rhs.handle) {}
    operator bool() const { return handle != 0; }

    uint32_t handle;
};

extern const ActorHandle DAT_1438cce04;   // the empty handle

// src: PC_PDB_2019 (NiPointer<Actor>, released through the handle ref count)
struct ActorPtr
{
    ActorPtr() throw() : ptr(0) {}
    ActorPtr& operator=(ActorPtr&& rhs) throw() { Actor* p = rhs.ptr; rhs.ptr = 0; ptr = p; return *this; }
    ~ActorPtr() throw()
    {
        if (ptr)
            ptr->handleRef.DecRefCount();
    }

    Actor* ptr;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer)
bool FUN_140023870(const ActorHandle& ahHandle, ActorPtr& aspSmartPointerOut) throw();

// Reasoned: a cached actor pointer, or the handle to look it up through when nothing is cached.
struct CachedActorReference
{
    CachedActorReference(Actor* apActor, ActorHandle ahActor) : pActor(apActor), hActor(apActor ? DAT_1438cce04 : ahActor) {}

    Actor* pActor;          // 00
    ActorHandle hActor;     // 08
};

// Reasoned: resolves a CachedActorReference: the looked-up actor (kept alive) or the cached one.
struct ActorLookup
{
    ActorLookup(const CachedActorReference& arReference)
    {
        if (arReference.hActor) {
            FUN_140023870(arReference.hActor, spActor);
            pActor = spActor.ptr;
        } else {
            pActor = arReference.pActor;
        }
    }

    ActorPtr spActor;   // 00
    Actor* pActor;      // 08
};

// Reasoned: keeps the actor of a CachedActorReference alive while it is used.
struct ActorReferenceLock
{
    ActorReferenceLock(const CachedActorReference& arReference)
    {
        ActorLookup lookup(arReference);
        pActor = lookup.pActor;
        spActor = static_cast<ActorPtr&&>(lookup.spActor);
    }

    ActorPtr spActor;   // 00
    Actor* pActor;      // 08
};

// Reasoned: the combat controller of the actor whose behavior tree runs on this thread.
struct CombatController
{
    CachedActorReference GetAttacker() const { return CachedActorReference(pAttacker, hAttacker); }

    char unk000[0x68];
    ActorHandle hAttacker;      // 068
    char unk06c[0x178 - 0x6c];
    Actor* pAttacker;           // 178
};

struct CombatBehaviorTreeData
{
    char unk00[0x68];
    CombatController* pCombatController;   // 68
};

struct CombatBehaviorThread
{
    char unk000[0x158];
    CombatBehaviorTreeData* pTreeData;     // 158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;   // the thread's current behavior-tree run

extern float DAT_145ac7a08;   // starting value of the first timer
extern float DAT_143720c78;   // starting value of the second timer

// src: PC_PDB_2019 (CombatBehaviorAttackFromCover / CombatBehaviorBlindFireFromCover; 32 bytes)
class CombatBehaviorBlindFireFromCover
{
public:
    enum
    {
        kActorBoolBitBlindFire = 0x100000   // reasoned: the attacker state bit this behavior clears
    };

    void Enter() throw();

    uint32_t uiState;     // 00
    float fTimer;         // 04
    float fDuration;      // 08
};

void CombatBehaviorBlindFireFromCover::Enter() throw()
{
    ActorReferenceLock spattacker(DAT_146a8c8f0->pTreeData->pCombatController->GetAttacker());
    spattacker.pActor->uiBoolBits &= ~kActorBoolBitBlindFire;
    float duration = DAT_143720c78;
    fTimer = DAT_145ac7a08;
    fDuration = duration;
}
}   // namespace f4m_1411c1690

// @f4 0x1411c1f20
namespace f4m_1411c1f20 {
extern float DAT_145ac7a08;
extern const float DAT_1437214b8;
extern const float DAT_1437214d0;

class Actor;
class CombatController;
class CombatAimController;
class CombatPath;

template <class T>
class NiPointer {
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray {
public:
    template <class A, class B>
    unsigned int Add(A a, B b);

    T* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
    uint32_t pad14;
};

struct AITimer {
    float fStartTime;
    float fTimer;

    void Start(float afDuration) {
        fStartTime = DAT_145ac7a08;
        fTimer = afDuration;
    }
};

template <class T>
struct CombatFlagsT {
    T iFlags;

    bool IsFlagSet(T aiFlag) const { return (static_cast<uint32_t>(iFlags) >> aiFlag) & 1; }
};

class CombatSuppressiveFireBehavior {
public:
    uint8_t unk00[0x30];
    CombatFlagsT<int> Flags; // +0x30
};

class CombatSuppressiveFireRequest {
public:
    BSTArray<BSTTuple<float, CombatController*>, BSTArrayHeapAllocator> SuppressorArray; // +0x00
    Actor* pActor;                                     // +0x18
    NiPoint3 ActorLocation;                            // +0x20
    NiPoint3 ThreatLocation;                           // +0x2c
    float fActorThreatAngle;                           // +0x38
    NiPointer<CombatSuppressiveFireBehavior> spBehavior; // +0x40
    int eType;                                         // +0x48
    CombatFlagsT<int> Flags;                           // +0x4c
};

class CombatBehaviorContextCover {
public:
    bool StartSuppressiveFireBehavior(CombatSuppressiveFireRequest& arRequest);
    float CalculateSuppressiveFireScore(const CombatSuppressiveFireRequest& arRequest) const;
};

struct CombatBehaviorStackFrame {
    uint64_t unk00;
    uint32_t uiContextOffset; // +0x08
    uint32_t pad0c;
};

struct CombatBehaviorStack {
    char* pBuffer;                   // +0x00
    uint64_t unk08;
    uint32_t uiCapacity;             // +0x10, high bit = local storage
    uint32_t pad14;
    union {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame Local[1];
    };                               // +0x18

    CombatBehaviorStackFrame* GetFrames() {
        return (uiCapacity & 0x80000000) ? Local : pHeap;
    }
};

class CombatBehaviorController {
public:
    uint8_t unk00[0x68];
    CombatController* pCombatController; // +0x68
};

class CombatBehaviorThread {
public:
    uint8_t unk00[0x128];
    CombatBehaviorStack* pStack;          // +0x128
    uint32_t uiFrame;                     // +0x130
    uint8_t unk134[0x158 - 0x134];
    CombatBehaviorController* pController; // +0x158
};

// behavior thread running on this thread
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

template <class T>
class CombatBehaviorContextAction {
public:
    T* GetContext() {
        CombatBehaviorThread* pThread = DAT_146a8c8f0;
        uint32_t uiFrame = pThread->uiFrame;
        CombatBehaviorStack* pStack = pThread->pStack;
        return reinterpret_cast<T*>(pStack->pBuffer + pStack->GetFrames()[uiFrame].uiContextOffset);
    }
};

template <class T, class E>
class CombatBehaviorEventSink {
};

class CombatBehaviorWaitBehindCover
    : public CombatBehaviorContextAction<CombatBehaviorContextCover>
    , public CombatBehaviorEventSink<CombatBehaviorWaitBehindCover, CombatSuppressiveFireRequest> {
public:
    void ProcessEvent(CombatSuppressiveFireRequest& arRequest);

    NiPointer<CombatAimController> spAimController; // +0x08
    NiPointer<CombatPath> spPath;                   // +0x10
    AITimer WaitTimer;                              // +0x18
};

// src: PC_PDB_2019 0x1411c1f20
void CombatBehaviorWaitBehindCover::ProcessEvent(CombatSuppressiveFireRequest& arRequest) {
    if (arRequest.Flags.IsFlagSet(29)) {
        if (GetContext()->StartSuppressiveFireBehavior(arRequest)) {
            float fDuration;
            CombatSuppressiveFireBehavior* pBehavior = arRequest.spBehavior;
            if (pBehavior->Flags.IsFlagSet(0)) {
                if (pBehavior->Flags.IsFlagSet(2)) {
                    fDuration = DAT_1437214b8;
                } else {
                    fDuration = 0.0f;
                }
            } else {
                fDuration = DAT_1437214d0;
            }
            WaitTimer.Start(fDuration);
        }
    } else {
        float fScore = GetContext()->CalculateSuppressiveFireScore(arRequest);
        if (fScore > 0.0f) {
            arRequest.SuppressorArray.Add(fScore, DAT_146a8c8f0->pController->pCombatController);
        }
    }
}
}   // namespace f4m_1411c1f20
