// src/f4staging/f4blk_141030000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x1410302a0
namespace f4m_1410302a0 {
struct Actor;
struct CombatMember;
struct CombatGroupDetectionListener;

struct CombatTarget // src: PDB 1.10.155
{
    uint32_t handle;
    uint8_t unknown04[0xCC];
};

template <class T, class Allocator>
struct BSTArray // src: PDB 1.10.155
{
    Allocator allocator;
    BSTArrayBase base;
};

template <class T>
struct NiPointer // src: PDB 1.10.155
{
    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
struct BSUntypedPointerHandle // src: PDB 1.10.155
{
    uint32_t iBits;
};

template <class T, class Handle>
struct BSPointerHandle // src: PDB 1.10.155
{
    uint32_t iBits;
};

template <class T>
struct CombatHandlePtr // src: PDB 1.10.155
{
    NiPointer<T> spObject;
    T* pObject;
};

struct BSHandleRefObject // src: PDB 1.10.155
{
    virtual void ReleaseRef();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct Actor // src: PDB 1.10.155
{
    uint8_t unknown00[0x20];
    BSHandleRefObject handleRefObject;
};

struct CombatGroup // src: PDB 1.10.155
{
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
    NiPointer<CombatGroupDetectionListener> spDetectionListener;

    void AddDetectionListenerForMember(Actor* apMember) const;
};

extern "C" void FUN_140023740(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>* handle, NiPointer<Actor>* outPointer);
extern "C" int FUN_140daa3a0(Actor* listener, Actor* target, CombatGroupDetectionListener* detectionListener, int priority);
extern "C" int FUN_140db8920(Actor* actor);

// src: PC_PDB_2019 0x1410302a0
void CombatGroup::AddDetectionListenerForMember(Actor* apMember) const
{
    unsigned int i;
    unsigned int v5;
    CombatHandlePtr<Actor> sptarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> aHandle;
    Actor* m_pObject;
    BSHandleRefObject* pHandleRefObject;

    if (FUN_140db8920(apMember) == 0)
    {
        for (i = 0; i < TargetArray.base.size; ++i)
        {
            v5 = ((CombatTarget*)TargetArray.allocator.data)[i].handle;
            sptarget.spObject.m_pObject = nullptr;
            aHandle.iBits = v5;
            FUN_140023740(&aHandle, &sptarget.spObject);
            m_pObject = sptarget.spObject.m_pObject;
            sptarget.pObject = sptarget.spObject.m_pObject;
            if (sptarget.spObject.m_pObject != nullptr)
            {
                FUN_140daa3a0(apMember, sptarget.spObject.m_pObject, spDetectionListener.m_pObject, 3);
                pHandleRefObject = &m_pObject->handleRefObject;
                if ((_InterlockedDecrement(&pHandleRefObject->m_uiRefCount) & 0x3FF) == 0)
                    pHandleRefObject->DeleteThis();
            }
        }
    }
}
}   // namespace f4m_1410302a0

// @f4 0x141030370
namespace f4m_141030370 {
struct HandleRefObject                         // src: PDB 1.10.155
{
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;                    // 0x08
};

struct Actor                                   // src: PDB 1.10.155
{
    char pad00[0x20];
    HandleRefObject handleRef;                 // 0x20
};

struct NiPointerActor                          // src: PDB 1.10.155
{
    Actor* m_pObject;                          // 0x00
};

struct CombatHandlePtr                         // src: PDB 1.10.155
{
    NiPointerActor spObject;                   // 0x00
    Actor* pObject;                            // 0x08
};

struct CombatMember                            // src: PDB 1.10.155
{
    uint32_t handle;                           // 0x00
    char pad04[0x14];
};

struct CombatGroup                             // src: PDB 1.10.155
{
    char pad00[0x20];
    CombatMember* members;                     // 0x20
    char pad28[0x08];
    uint32_t count;                            // 0x30
    char pad34[0x04];
    Actor* listener;                           // 0x38
    char pad40[0x08];
};

extern "C" void __declspec(noalias) FUN_140023740(uint32_t* handle, NiPointerActor* out);
extern "C" int FUN_140db8920(Actor* actor);
extern "C" int FUN_140daa3a0(Actor* actor, Actor* target, Actor* listener, int priority);

// CombatGroup::AddDetectionListenerForTarget // src: PDB 1.10.155
void FUN_141030370(CombatGroup* group, Actor* target)
{
    uint32_t i;
    for (i = 0; i < group->count; ++i)
    {
        CombatHandlePtr spmember;
        spmember.spObject.m_pObject = nullptr;
        uint32_t handle = group->members[i].handle;
        FUN_140023740(&handle, &spmember.spObject);
        Actor* member = spmember.spObject.m_pObject;
        spmember.pObject = member;
        if (member)
        {
            if (FUN_140db8920(member) == 0)
                FUN_140daa3a0(member, target, group->listener, 3);
            HandleRefObject* ref = &member->handleRef;
            long newRefCount = _InterlockedDecrement(&ref->refCount);
            if ((newRefCount & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
}
}   // namespace f4m_141030370

// @f4 0x141030430
namespace f4m_141030430 {
// Finds the entry in the table whose id matches the id of the given object. Returns the entry or null.

struct Entry {
    uint32_t id;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

struct Table {
    uint8_t unk00[0x20];
    Entry* entries;  // +0x20
    uint8_t unk28[8];
    uint32_t count;  // +0x30
    Entry* Find(void* object);
};

uint32_t* FUN_140d89690(void* object, void* scratch);

// src: reasoned name from the call pattern
Entry* Table::Find(void* object)
{
    Entry* result = 0;
    if (object) {
        uint64_t scratch;
        uint32_t* key = FUN_140d89690(object, &scratch);
        uint32_t n = count;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < n && index == (uint32_t)-1; ++i) {
            if (entries[i].id == *key)
                index = i;
        }
        if (index < n)
            result = &entries[index];
    }
    return result;
}
}   // namespace f4m_141030430

// @f4 0x141030520
namespace f4m_141030520 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Finds the entry in the table whose id matches the id of the given object. Returns the entry or null.

struct Entry {
    uint32_t id;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

struct Table {
    uint8_t unk00[0x20];
    Entry* entries;  // +0x20
    uint8_t unk28[8];
    uint32_t count;  // +0x30
    Entry* Find_141030520(void* object);
};

uint32_t* FUN_140d89690(void* object, void* scratch);

// src: reasoned name from the call pattern
Entry* Table::Find_141030520(void* object)
{
    Entry* result = 0;
    if (object) {
        uint64_t scratch;
        uint32_t* key = FUN_140d89690(object, &scratch);
        uint32_t n = count;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < n && index == (uint32_t)-1; ++i) {
            if (entries[i].id == *key)
                index = i;
        }
        if (index < n)
            result = &entries[index];
    }
    return result;
}
}   // namespace f4m_141030520

// @f4 0x141030770
namespace f4m_141030770 {
// src: PC_PDB_2019 0x141030770

class Actor;
class HandleManager;
class CombatManager;

template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
    BSUntypedPointerHandle() : m_handle(0) {}
    BSUntypedPointerHandle(unsigned int h) : m_handle(h) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : m_handle(o.m_handle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& o) { m_handle = o.m_handle; return *this; }
};

typedef BSUntypedPointerHandle<21, 5> ActorHandle;

template <class T, class Handle = ActorHandle>
class BSPointerHandle {
public:
    Handle m_handle;
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
    BSPointerHandle& operator=(const BSPointerHandle& o) { m_handle = o.m_handle; return *this; }
};

typedef BSPointerHandle<Actor> ActorPtrHandle;

class NiRefObject {
public:
    virtual void ReleaseRef() throw();
    virtual void DecRef() throw();
    volatile long m_uiRefCount;
};

template <class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    NiPointer(const NiPointer& o) throw() : m_pObject(o.m_pObject) {}
    ~NiPointer() throw() {}
    NiPointer& operator=(const NiPointer& o) throw() { m_pObject = o.m_pObject; return *this; }
    operator T*() const throw() { return m_pObject; }
};

static inline void releaseActor(Actor* p) throw() {
    if (p) {
        NiRefObject* rc = (NiRefObject*)((char*)p + 0x20);
        long old = _InterlockedExchangeAdd(&rc->m_uiRefCount, -1);
        if (((old - 1) & 0x3ff) == 0)
            rc->DecRef();
    }
}

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ActorPtrHandle& handle, NiPointer<Actor>& out) throw();
};

struct CombatTarget {
    ActorPtrHandle hTarget;
    char m_pad[0xd0 - sizeof(ActorPtrHandle)];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArrayLocal : public Allocator, public BSTArrayBase {
public:
    __forceinline T* QData() { return (T*)Allocator::data; }
    __forceinline const T* QData() const { return (const T*)Allocator::data; }
    __forceinline uint32_t QSize() const { return size; }
    __forceinline T& operator[](uint32_t i) { return QData()[i]; }
    __forceinline void RemoveFast(uint32_t index, uint32_t count = 1) throw() {
        uint32_t tail = size - index - count;
        uint32_t moveCount = (tail < count) ? tail : count;
        uint32_t srcIndex = size - moveCount;
        MoveItems(QData(), index, srcIndex, moveCount, sizeof(T));
        size -= count;
    }
};

extern "C" void FUN_141085580(void* aManager, void* aGroup, Actor* aActor) throw();
extern "C" void* DAT_1459d9dc8;

class CombatGroup {
private:
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    BSTArrayLocal<CombatTarget> TargetArray;

    void RemoveTarget(unsigned int auiIndex);
};

// src: PC_PDB_2019 0x141030770
void CombatGroup::RemoveTarget(unsigned int auiIndex)
{
    ActorPtrHandle hc = TargetArray[auiIndex].hTarget;
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hc, spactor);
    Actor* pActor = spactor;
    if (pActor)
        FUN_141085580(DAT_1459d9dc8, this, pActor);
    TargetArray.RemoveFast(auiIndex, 1);
    releaseActor(pActor);
}
}   // namespace f4m_141030770

// @f4 0x141030a10
namespace f4m_141030a10 {
// The actor.  src: PC_PDB_2019 0x141030a10
class Actor {
public:
    virtual void a0();   virtual void a1();   virtual void a2();   virtual void a3();
    virtual void a4();   virtual void a5();   virtual void a6();   virtual void a7();
    virtual void a8();   virtual void a9();   virtual void a10();  virtual void a11();
    virtual void a12();  virtual void a13();  virtual void a14();  virtual void a15();
    virtual void a16();  virtual void a17();  virtual void a18();  virtual void a19();
    virtual void a20();  virtual void a21();  virtual void a22();  virtual void a23();
    virtual void a24();  virtual void a25();  virtual void a26();  virtual void a27();
    virtual void a28();  virtual void a29();  virtual void a30();  virtual void a31();
    virtual void a32();  virtual void a33();  virtual void a34();  virtual void a35();
    virtual void a36();  virtual void a37();  virtual void a38();  virtual void a39();
    virtual void a40();  virtual void a41();  virtual void a42();  virtual void a43();
    virtual void a44();  virtual void a45();  virtual void a46();  virtual void a47();
    virtual void a48();  virtual void a49();  virtual void a50();  virtual void a51();
    virtual void a52();  virtual void a53();  virtual void a54();  virtual void a55();
    virtual void a56();  virtual void a57();  virtual void a58();  virtual void a59();
    virtual void a60();  virtual void a61();  virtual void a62();  virtual void a63();
    virtual void a64();  virtual void a65();  virtual void a66();  virtual void a67();
    virtual void a68();  virtual void a69();  virtual void a70();  virtual void a71();
    virtual void a72();  virtual void a73();  virtual void a74();  virtual void a75();
    virtual void a76();  virtual void a77();  virtual void a78();  virtual void a79();
    virtual void a80();  virtual void a81();  virtual void a82();  virtual void a83();
    virtual void a84();  virtual void a85();  virtual void a86();  virtual void a87();
    virtual void a88();  virtual void a89();  virtual void a90();  virtual void a91();
    virtual void a92();  virtual void a93();  virtual void a94();  virtual void a95();
    virtual void a96();  virtual void a97();  virtual void a98();  virtual void a99();
    virtual void a100(); virtual void a101(); virtual void a102(); virtual void a103();
    virtual void a104(); virtual void a105(); virtual void a106(); virtual void a107();
    virtual void a108(); virtual void a109(); virtual void a110(); virtual void a111();
    virtual void a112(); virtual void a113(); virtual void a114(); virtual void a115();
    virtual void a116(); virtual void a117(); virtual void a118(); virtual void a119();
    virtual void a120(); virtual void a121(); virtual void a122(); virtual void a123();
    virtual void a124(); virtual void a125(); virtual void a126(); virtual void a127();
    virtual void a128(); virtual void a129(); virtual void a130(); virtual void a131();
    virtual void a132(); virtual void a133(); virtual void a134(); virtual void a135();
    virtual void a136(); virtual void a137(); virtual void a138(); virtual void a139();
    virtual void a140(); virtual void a141(); virtual void a142(); virtual void a143();
    virtual void a144(); virtual void a145(); virtual void a146(); virtual void a147();
    virtual void a148(); virtual void a149(); virtual void a150(); virtual void a151();
    virtual void a152(); virtual void a153(); virtual void a154(); virtual void a155();
    virtual void a156(); virtual void a157(); virtual void a158(); virtual void a159();
    virtual void a160(); virtual void a161(); virtual void a162(); virtual void a163();
    virtual void a164(); virtual void a165(); virtual void a166(); virtual void a167();
    virtual void a168(); virtual void a169(); virtual void a170(); virtual void a171();
    virtual void a172(); virtual void a173(); virtual void a174(); virtual void a175();
    virtual void a176(); virtual void a177(); virtual void a178(); virtual void a179();
    virtual void a180(); virtual void a181(); virtual void a182(); virtual void a183();
    virtual void a184(); virtual void a185(); virtual void a186(); virtual void a187();
    virtual void a188(); virtual void a189(); virtual void a190(); virtual void a191();

    virtual bool Check(int auiFlags) const;   // slot 0xc0

    uint8_t m_pad008[8];
    uint32_t m_uFlags10;                       // +0x10
    uint8_t m_pad014[0x130 - 0x14];
    uint32_t m_uFlags130;                      // +0x130
};

// A group of actors fighting together.  src: PC_PDB_2019 0x141030a10
class CombatGroup {
public:
    bool IsTargetValid(Actor* apTarget) const;   // private in the game
};

bool CombatGroup::IsTargetValid(Actor* apTarget) const
{
    if (apTarget && (apTarget->m_uFlags130 & 0x1e0000) != 0x60000)
    {
        uint32_t f = apTarget->m_uFlags10;
        if (!((uint8_t)(f >> 0xb) & 1) && !((uint8_t)(f >> 5) & 1) && !apTarget->Check(0))
            return true;
    }

    return false;
}
}   // namespace f4m_141030a10

// @f4 0x141030a70
namespace f4m_141030a70 {
struct RefCounted
{
    void** vtable;
    long refCount;
};

struct Actor
{
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCounted ref;
    uint8_t pad30[0x2f8];
    void* controller;
};

struct CombatMember
{
    uint32_t hMember;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

struct PairHolder
{
    Actor* found;
    Actor* volatile copy;
};

struct CombatController
{
    uint8_t pad0[0x48];
    uint8_t* state;
};

struct CombatGroup
{
    uint8_t pad0[0x20];
    CombatMember* MemberArray;
    uint64_t unk28;
    uint32_t MemberCount;
    uint8_t pad34[0xdc];
    uint32_t uiInitializedMemberCount;
    uint32_t uiFleeingMemberCount;
    uint32_t uiNonFleeingMemberCount;

    void FUN_141030a70();
};

extern "C" bool FUN_140023740(uint32_t* id, Actor** result);
extern "C" bool FUN_14089e260(CombatController* controller);
extern "C" void FUN_141030610(CombatGroup* group, uint32_t index);
extern "C" bool FUN_14108e3a0(void* state);

static inline Actor* GetSmartPointer(uint32_t handle)
{
    PairHolder holder;
    holder.found = 0;
    FUN_140023740(&handle, &holder.found);
    Actor* spmember = holder.found;
    holder.copy = spmember;
    return spmember;
}

void CombatGroup::FUN_141030a70()
{
    uiInitializedMemberCount = 0;
    uiFleeingMemberCount = 0;
    uiNonFleeingMemberCount = 0;

    for (uint32_t index = 0; index < MemberCount; ++index)
    {
        Actor* spmember = GetSmartPointer(MemberArray[index].hMember);
        if (spmember == 0)
        {
            FUN_141030610(this, index);
            --index;
        }
        else
        {
            CombatController* controller = (CombatController*)spmember->controller;
            if (controller != 0)
            {
                if (controller->state[0x6c] == 0)
                {
                    ++uiInitializedMemberCount;
                }
                if (FUN_14089e260(controller) && FUN_14108e3a0(controller->state))
                {
                    ++uiFleeingMemberCount;
                }
                else
                {
                    ++uiNonFleeingMemberCount;
                }
            }

            RefCounted* ref = &spmember->ref;
            if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            {
                ((void (*)(RefCounted*))ref->vtable[1])(ref);
            }
        }
    }
}
}   // namespace f4m_141030a70

// @f4 0x141030b80
namespace f4m_141030b80 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiBits == arOther.kHandle.uiBits; }

    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (Actor: a handle-reachable reference, its BSHandleRefObject at 0x20, its combat target at 0x380)
class Actor
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cData30[0x380 - 0x30];
    BSPointerHandle<Actor> hCurrentCombatTarget;   // 0x380
};

extern Actor* DAT_145aa4388;   // the player

// An actor held through its handle: the looked-up smart pointer and the plain pointer.
class ActorPtr
{
public:
    explicit ActorPtr(BSPointerHandle<Actor> ahActor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
        pActor = spActor;
    }
    operator Actor*() const { return pActor; }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t i) { return static_cast<T*>(this->data)[i]; }
};

// src: PC_PDB_2019 (CombatGroup, 296 bytes: uiGroupID, uiGroupNum, TargetArray at 0x08, MemberArray at 0x20; element
// layouts assumed)
class CombatGroup
{
public:
    struct CombatTarget
    {
        BSPointerHandle<Actor> hTarget;      // 0x00
        char cData04[0xc8 - 0x04];
        unsigned short usAttackerCount;      // 0xc8
        char cDataCA[0xd0 - 0xca];
    };

    struct CombatMember
    {
        BSPointerHandle<Actor> hMember;      // 0x00
        char cData04[0x18 - 0x04];
    };

    void UpdateAttackerCounts();

    unsigned int uiGroupID;                  // 0x00
    unsigned int uiGroupNum;                 // 0x04
    BSTArray<CombatTarget> TargetArray;      // 0x08
    BSTArray<CombatMember> MemberArray;      // 0x20
};

// Counts, for each target, the members (other than the player) attacking it.
// src: PC_PDB_2019 0x141030b80
void CombatGroup::UpdateAttackerCounts()
{
    const uint32_t uiTargetCount = TargetArray.GetSize();
    const uint32_t uiMemberCount = MemberArray.GetSize();
    for (uint32_t i = 0; i < uiTargetCount; ++i)
    {
        CombatTarget& rTarget = TargetArray[i];
        rTarget.usAttackerCount = 0;
        for (uint32_t j = 0; j < uiMemberCount; ++j)
        {
            ActorPtr spMember(MemberArray[j].hMember);
            if (spMember && spMember != DAT_145aa4388 && spMember->hCurrentCombatTarget == rTarget.hTarget)
                ++rTarget.usAttackerCount;
        }
    }
}
}   // namespace f4m_141030b80
