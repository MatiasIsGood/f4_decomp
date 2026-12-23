// src/f4staging/f4blk_141030000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <string.h>

// @f4 0x141036050
namespace f4m_141036050 {
// src: PC_PDB_2019 0x141036050
// CombatGroup::ForEachActiveMemberT<<lambda_e6dfab52c738492c2e648bcaccb01e71> const >

class Actor;

template <class T, class M> class BSPointerHandleManagerInterface;
class HandleManager;
template <int Bits, int Shift> class BSUntypedPointerHandle {};
template <class T, class H> class BSPointerHandle { public: unsigned int handle; };

template <class T> class NiPointer {
public:
    NiPointer() : ptr(0) {}
    T* ptr;
    T* mirror;
};

template <class T, class M> class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

class BSHandleRefObject {
public:
    void** vptr;
    volatile long refCount;
    void DecRef() {
        const long r = _InterlockedExchangeAdd(&refCount, -1) - 1;
        if ((r & 0x3ff) == 0) {
            typedef void (*FreeFn)(BSHandleRefObject*);
            ((FreeFn)vptr[1])(this);
        }
    }
};

class Actor {
public:
    virtual void slot000() = 0;
    virtual void slot001() = 0;
    virtual void slot002() = 0;
    virtual void slot003() = 0;
    virtual void slot004() = 0;
    virtual void slot005() = 0;
    virtual void slot006() = 0;
    virtual void slot007() = 0;
    virtual void slot008() = 0;
    virtual void slot009() = 0;
    virtual void slot010() = 0;
    virtual void slot011() = 0;
    virtual void slot012() = 0;
    virtual void slot013() = 0;
    virtual void slot014() = 0;
    virtual void slot015() = 0;
    virtual void slot016() = 0;
    virtual void slot017() = 0;
    virtual void slot018() = 0;
    virtual void slot019() = 0;
    virtual void slot020() = 0;
    virtual void slot021() = 0;
    virtual void slot022() = 0;
    virtual void slot023() = 0;
    virtual void slot024() = 0;
    virtual void slot025() = 0;
    virtual void slot026() = 0;
    virtual void slot027() = 0;
    virtual void slot028() = 0;
    virtual void slot029() = 0;
    virtual void slot030() = 0;
    virtual void slot031() = 0;
    virtual void slot032() = 0;
    virtual void slot033() = 0;
    virtual void slot034() = 0;
    virtual void slot035() = 0;
    virtual void slot036() = 0;
    virtual void slot037() = 0;
    virtual void slot038() = 0;
    virtual void slot039() = 0;
    virtual void slot040() = 0;
    virtual void slot041() = 0;
    virtual void slot042() = 0;
    virtual void slot043() = 0;
    virtual void slot044() = 0;
    virtual void slot045() = 0;
    virtual void slot046() = 0;
    virtual void slot047() = 0;
    virtual void slot048() = 0;
    virtual void slot049() = 0;
    virtual void slot050() = 0;
    virtual void slot051() = 0;
    virtual void slot052() = 0;
    virtual void slot053() = 0;
    virtual void slot054() = 0;
    virtual void slot055() = 0;
    virtual void slot056() = 0;
    virtual void slot057() = 0;
    virtual void slot058() = 0;
    virtual void slot059() = 0;
    virtual void slot060() = 0;
    virtual void slot061() = 0;
    virtual void slot062() = 0;
    virtual void slot063() = 0;
    virtual void slot064() = 0;
    virtual void slot065() = 0;
    virtual void slot066() = 0;
    virtual void slot067() = 0;
    virtual void slot068() = 0;
    virtual void slot069() = 0;
    virtual void slot070() = 0;
    virtual void slot071() = 0;
    virtual void slot072() = 0;
    virtual void slot073() = 0;
    virtual void slot074() = 0;
    virtual void slot075() = 0;
    virtual void slot076() = 0;
    virtual void slot077() = 0;
    virtual void slot078() = 0;
    virtual void slot079() = 0;
    virtual void slot080() = 0;
    virtual void slot081() = 0;
    virtual void slot082() = 0;
    virtual void slot083() = 0;
    virtual void slot084() = 0;
    virtual void slot085() = 0;
    virtual void slot086() = 0;
    virtual void slot087() = 0;
    virtual void slot088() = 0;
    virtual void slot089() = 0;
    virtual void slot090() = 0;
    virtual void slot091() = 0;
    virtual void slot092() = 0;
    virtual void slot093() = 0;
    virtual void slot094() = 0;
    virtual void slot095() = 0;
    virtual void slot096() = 0;
    virtual void slot097() = 0;
    virtual void slot098() = 0;
    virtual void slot099() = 0;
    virtual void slot100() = 0;
    virtual void slot101() = 0;
    virtual void slot102() = 0;
    virtual void slot103() = 0;
    virtual void slot104() = 0;
    virtual void slot105() = 0;
    virtual void slot106() = 0;
    virtual void slot107() = 0;
    virtual void slot108() = 0;
    virtual void slot109() = 0;
    virtual void slot110() = 0;
    virtual void slot111() = 0;
    virtual void slot112() = 0;
    virtual void slot113() = 0;
    virtual void slot114() = 0;
    virtual void slot115() = 0;
    virtual void slot116() = 0;
    virtual void slot117() = 0;
    virtual void slot118() = 0;
    virtual void slot119() = 0;
    virtual void slot120() = 0;
    virtual void slot121() = 0;
    virtual void slot122() = 0;
    virtual void slot123() = 0;
    virtual void slot124() = 0;
    virtual void slot125() = 0;
    virtual void slot126() = 0;
    virtual void slot127() = 0;
    virtual void slot128() = 0;
    virtual void slot129() = 0;
    virtual void slot130() = 0;
    virtual void slot131() = 0;
    virtual void slot132() = 0;
    virtual void slot133() = 0;
    virtual void slot134() = 0;
    virtual void slot135() = 0;
    virtual void slot136() = 0;
    virtual void slot137() = 0;
    virtual void slot138() = 0;
    virtual void slot139() = 0;
    virtual void slot140() = 0;
    virtual void slot141() = 0;
    virtual void slot142() = 0;
    virtual void slot143() = 0;
    virtual void slot144() = 0;
    virtual void slot145() = 0;
    virtual void slot146() = 0;
    virtual void slot147() = 0;
    virtual void slot148() = 0;
    virtual void slot149() = 0;
    virtual void slot150() = 0;
    virtual void slot151() = 0;
    virtual void slot152() = 0;
    virtual void slot153() = 0;
    virtual void slot154() = 0;
    virtual void slot155() = 0;
    virtual void slot156() = 0;
    virtual void slot157() = 0;
    virtual void slot158() = 0;
    virtual void slot159() = 0;
    virtual void slot160() = 0;
    virtual void slot161() = 0;
    virtual void slot162() = 0;
    virtual void slot163() = 0;
    virtual void slot164() = 0;
    virtual void slot165() = 0;
    virtual void slot166() = 0;
    virtual void slot167() = 0;
    virtual void slot168() = 0;
    virtual void slot169() = 0;
    virtual void slot170() = 0;
    virtual void slot171() = 0;
    virtual void slot172() = 0;
    virtual void slot173() = 0;
    virtual void slot174() = 0;
    virtual void slot175() = 0;
    virtual void slot176() = 0;
    virtual void slot177() = 0;
    virtual void slot178() = 0;
    virtual void slot179() = 0;
    virtual void slot180() = 0;
    virtual void slot181() = 0;
    virtual void slot182() = 0;
    virtual void slot183() = 0;
    virtual void slot184() = 0;
    virtual void slot185() = 0;
    virtual void slot186() = 0;
    virtual void slot187() = 0;
    virtual void slot188() = 0;
    virtual void slot189() = 0;
    virtual void slot190() = 0;
    virtual void slot191() = 0;
    virtual bool slot192(int arg) = 0;
    bool IsInActiveCombat() const;
    char reserved[0x18];
    BSHandleRefObject handleRef;
};

extern "C" {
bool FUN_140dff2b0(Actor* actor);
bool FUN_1410b20d0(Actor* actor, Actor* target);
}

struct CombatMember { unsigned int handle; char reserved[20]; };
struct CombatGroup {
    char reserved[0x20];
    CombatMember* members;
    uint32_t capacity;
    uint32_t pad0;
    uint32_t count;
    uint32_t pad1;
};
struct ForEachFunctor { Actor** target; Actor** found; };

enum ForEachResult {
    kContinue = 1,
    kStop = 0
};

extern "C" ForEachResult FUN_141036050(const CombatGroup* group, const ForEachFunctor& functor, Actor* ignoreMember)
{
    ForEachResult result = kContinue;
    for (uint32_t i = 0; i < group->count; ++i) {
        if (result != kContinue) break;
        NiPointer<Actor> spmember;
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > handle;
        handle.handle = group->members[i].handle;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spmember);
        spmember.mirror = spmember.ptr;
        Actor* pMember = spmember.ptr;
        if (pMember) {
            if (pMember->IsInActiveCombat() && !pMember->slot192(0) && pMember != ignoreMember) {
                if (FUN_1410b20d0(pMember, *functor.target))
                    *functor.found = pMember;
                result = (*functor.found == 0) ? kContinue : kStop;
            }
            pMember->handleRef.DecRef();
        }
    }
    return result;
}
}   // namespace f4m_141036050

// @f4 0x141036160
namespace f4m_141036160 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x40];
    Member member;

    void FUN_141036160(Arg* arg);
};

void FUN_141035840(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void Owner::FUN_141036160(Arg* arg)
{
    Arg* copy = arg;
    FUN_141035840(&member, &copy);
}
}   // namespace f4m_141036160

// @f4 0x141036180
namespace f4m_141036180 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x40];
    Member member;

    void FUN_141036180(Arg* arg);
};

void FUN_141035390(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void Owner::FUN_141036180(Arg* arg)
{
    Arg* copy = arg;
    FUN_141035390(&member, &copy);
}
}   // namespace f4m_141036180

// @f4 0x141036210
namespace f4m_141036210 {
namespace BSContainer
{
enum ForEachResult
{
    kContinue = 1
};
}

class CombatCluster;

struct CombatMember_036210
{
    uint8_t pad00[0x10];
    const CombatCluster* spCluster;
};

class lambda_80bedc4142502cd45a70591b3b570531
{
};

BSContainer::ForEachResult FUN_141031910(const lambda_80bedc4142502cd45a70591b3b570531& arFunctor, const CombatMember_036210& arMember);

struct CombatMemberArray
{
    BSTArrayHeapAllocator items;
    BSTArrayBase itemCount;

    struct Iterator
    {
        CombatMember_036210* current;
        Iterator(CombatMember_036210* at) : current(at) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        void operator++() { ++current; }
        CombatMember_036210* operator*() const { return current; }
    };

    Iterator begin() { return Iterator(itemCount.size == 0 ? 0 : static_cast<CombatMember_036210*>(items.data)); }
    Iterator end() { return Iterator(itemCount.size == 0 ? 0 : static_cast<CombatMember_036210*>(items.data) + itemCount.size); }
};

class CombatGroup_036210
{
public:
    uint8_t pad00[0x20];
    CombatMemberArray MemberArray;

    BSContainer::ForEachResult ForEachCombatMemberInCluster(const CombatCluster& arCluster, const lambda_80bedc4142502cd45a70591b3b570531& arFunctor);
};

// src: PC_PDB_2019 0x141036210
BSContainer::ForEachResult CombatGroup_036210::ForEachCombatMemberInCluster(const CombatCluster& arCluster, const lambda_80bedc4142502cd45a70591b3b570531& arFunctor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (CombatMemberArray::Iterator it = MemberArray.begin(), end = MemberArray.end(); it != end; ++it)
    {
        if ((*it)->spCluster == &arCluster)
        {
            result = FUN_141031910(arFunctor, **it);
            if (result != BSContainer::kContinue)
                break;
        }
        else
        {
            result = BSContainer::kContinue;
        }
    }
    return result;
}
}   // namespace f4m_141036210

// @f4 0x1410362a0
namespace f4m_1410362a0 {
struct Entry_1410362a0
{
    char bytes[0xd0];
};

struct Context_1410362a0
{
    void* handler;
};

struct Source_1410362a0
{
    Context_1410362a0* context;
};

void FUN_141025e60(void* handler, Entry_1410362a0* entry);

struct EntryList_1410362a0
{
    int FUN_1410362a0(Source_1410362a0* source);

    void* unknown00;
    Entry_1410362a0* data;      // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;
    uint32_t size;              // 0x18

    Entry_1410362a0* begin() { return size == 0 ? 0 : data; }
    Entry_1410362a0* end() { return size == 0 ? 0 : data + size; }
};

int EntryList_1410362a0::FUN_1410362a0(Source_1410362a0* source)
{
    Entry_1410362a0* it = begin();
    Entry_1410362a0* last = end();
    for (; it != last; ++it)
        FUN_141025e60(source->context->handler, it);
    return 1;
}
}   // namespace f4m_1410362a0

// @f4 0x141036330
namespace f4m_141036330 {
struct Entry {
    uint32_t key;
    uint32_t field_4;
    void* value;
};

struct Table {
    uint32_t field_0;
    uint32_t bucket_count;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

static bool IsEmpty(const Entry* entry, const Entry* scan_end) { return entry < scan_end && entry->value == nullptr; }

struct Sub {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};

struct Node {
    uint64_t field_0;
    Sub sub;
};

struct Holder {
    Node* node;
};

void FUN_141b107a0(int* result, uint32_t key, int flag);
bool FUN_141037a30(Sub* sub, uint64_t field, int index, Entry* entry, Entry* entry_copy, uint8_t* out);
void FUN_14103c0a0(Sub* sub);

// Walks the occupied entries of a table and retries a step for each one until it succeeds.
void FUN_141036330(Table* table, Holder* const& holder) {
    Entry* entry = nullptr;
    Entry* scan_end = nullptr;
    if (table->entries != nullptr) {
        entry = table->entries;
        scan_end = table->entries + table->bucket_count;
        while (IsEmpty(entry, scan_end))
            ++entry;
    }
    Entry* end = nullptr;
    if (table->entries != nullptr) {
        end = table->entries + table->bucket_count;
    }
    while (entry != end) {
        Sub* sub = &holder->node->sub;
        int slot;
        FUN_141b107a0(&slot, entry->key, 0);
        int index = slot;
        uint8_t out;
        while (!FUN_141037a30(sub, sub->field_20, index, entry, entry, &out)) {
            FUN_14103c0a0(sub);
        }
        do {
            ++entry;
        } while (entry < scan_end && entry->value == nullptr);
    }
}
}   // namespace f4m_141036330

// @f4 0x141036540
namespace f4m_141036540 {
struct Entry {
    uint32_t key;
    uint32_t field_4;
    void* value;
};

struct Table {
    uint32_t field_0;
    uint32_t bucket_count;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

static bool IsEmpty(const Entry* entry, const Entry* scan_end) { return entry < scan_end && entry->value == nullptr; }

struct Sub {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};

struct Node {
    uint64_t field_0;
    Sub sub;
};

struct Holder {
    Node* node;
};

void FUN_141b107a0(int* result, uint32_t key, int flag);
bool FUN_141037a30(Sub* sub, uint64_t field, int index, Entry* entry, Entry* entry_copy, uint8_t* out);
void FUN_14103c0a0(Sub* sub);

// Walks the occupied entries of a table and retries a step for each one until it succeeds.
void FUN_141036540(Table* table, Holder* const& holder) {
    Entry* entry = nullptr;
    Entry* scan_end = nullptr;
    if (table->entries != nullptr) {
        entry = table->entries;
        scan_end = table->entries + table->bucket_count;
        while (IsEmpty(entry, scan_end))
            ++entry;
    }
    Entry* end = nullptr;
    if (table->entries != nullptr) {
        end = table->entries + table->bucket_count;
    }
    while (entry != end) {
        Sub* sub = &holder->node->sub;
        int slot;
        FUN_141b107a0(&slot, entry->key, 0);
        int index = slot;
        uint8_t out;
        while (!FUN_141037a30(sub, sub->field_20, index, entry, entry, &out)) {
            FUN_14103c0a0(sub);
        }
        do {
            ++entry;
        } while (entry < scan_end && entry->value == nullptr);
    }
}
}   // namespace f4m_141036540

// @f4 0x141036680
namespace f4m_141036680 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Member member;

    void FUN_141036680(Arg* arg);
};

void FUN_1410356b0(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void Owner::FUN_141036680(Arg* arg)
{
    Arg* copy = arg;
    FUN_1410356b0(&member, &copy);
}
}   // namespace f4m_141036680

// @f4 0x1410366b0
namespace f4m_1410366b0 {
// src: PC_PDB_2019 0x1410366b0

class Actor;
struct BSHandleRefObject { void** m_vtable; volatile long m_refCount; };
class Actor {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject m_refObject;
    uint8_t pad1[0x60];
    float m_f0x90;
    float m_f0x94;
};
template <class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    T* m_pSecond;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};
static inline void releaseActor(Actor* p) throw() {
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}
struct BSPointerHandle { unsigned int m_bits; };
extern "C" {
    bool FUN_140023740(BSPointerHandle& aHandle, NiPointer<Actor>& aOut);
    void FUN_140dfe540(Actor* aThis, int state);
}
struct CombatMember {
    BSPointerHandle m_handle;
    uint8_t pad[0x14];
};
struct MemberArray {
    CombatMember* m_pData;
    uint8_t pad[8];
    uint32_t m_uiCount;
};
struct CombatGroup {
    uint8_t pad0[0x20];
    MemberArray m_Members;
};

struct ActorRef { Actor* p; };

// src: PC_PDB_2019 0x1410366b0
int FUN_1410366b0(CombatGroup const* aGroup, void const* arFunctor, Actor* apIgnoreMember)
{
    unsigned int i = 0;
    for (; i < aGroup->m_Members.m_uiCount; ++i)
    {
        BSPointerHandle handle = aGroup->m_Members.m_pData[i].m_handle;
        {
            NiPointer<Actor> spmember;
            FUN_140023740(handle, spmember);
            spmember.m_pSecond = spmember.m_pObject;
            ActorRef ar = { spmember.m_pObject };
            if (ar.p)
            {
                if (ar.p != apIgnoreMember)
                    FUN_140dfe540(ar.p, 1);
                releaseActor(ar.p);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1410366b0

// @f4 0x141036770
namespace f4m_141036770 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiMoveCount = (size - auiIndex - auiCount) < auiCount ? (size - auiIndex - auiCount) : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }
};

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

    T* m_pObject;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

enum ACTOR_COMBAT_STATE
{
    ACTOR_COMBAT_STATE_NONE = 0,
    ACTOR_COMBAT_STATE_COMBAT = 1,
    ACTOR_COMBAT_STATE_SEARCHING = 2,
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    void NotifyCombatStateChanged(ACTOR_COMBAT_STATE aeState) throw();
    bool IsInCombatWithActor(Actor* apOther) const throw();
};

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject) throw();
};

// An actor looked up from its handle, kept alive while held.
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

// src: PC_PDB_2019 (CombatMember, 24 bytes: the actor handle first)
struct CombatMember
{
    BSPointerHandle<Actor> hActor;
    char cData04[0x14];
};

// The lambda of this instance: stops at the first member the actor is in combat with.
struct InCombatWithMemberLambda
{
    BSContainer::ForEachResult operator()(Actor* apMember) const
    {
        return pActor->IsInCombatWithActor(apMember) ? BSContainer::Stop : BSContainer::Continue;
    }

    Actor* pActor;
};

// src: PC_PDB_2019 (CombatGroup, 296 bytes: TargetArray at 0x08, MemberArray at 0x20)
class CombatGroup
{
public:
    // CombatGroup::ForEachMemberT<lambda_22b9f7265fb9ea6b6276507ee0e33a30 const>; the map has no name for this instance.
    BSContainer::ForEachResult FUN_141036770(const InCombatWithMemberLambda& arFunctor, Actor* apIgnoreMember) const;

    unsigned int uiGroupID;                       // 0x00
    unsigned int uiGroupNum;                      // 0x04
    char cTargetArray[0x18];                      // 0x08 BSTArray<CombatTarget>
    BSTArray<CombatMember> MemberArray;           // 0x20
};

// Runs the functor on every member actor but the ignored one, until it says stop.
// src: PC_PDB_2019 0x141036770
BSContainer::ForEachResult CombatGroup::FUN_141036770(const InCombatWithMemberLambda& arFunctor, Actor* apIgnoreMember) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (uint32_t i = 0; i < MemberArray.size && eResult == BSContainer::Continue; ++i)
    {
        ActorPtr spmember(const_cast<BSTArray<CombatMember>&>(MemberArray)[i].hActor);
        if (spmember && spmember != apIgnoreMember)
            eResult = arFunctor(spmember);
    }
    return eResult;
}
}   // namespace f4m_141036770

// @f4 0x141036850
namespace f4m_141036850 {
struct Actor;

// The handle reference object of a reference: a NiRefObject whose release only
// frees the object when the low 10 handle bits are clear.
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

struct Actor
{
    char pad00[0x20];
    BSHandleRefObject refObj;   // 0x20
    char pad30[0x400];
};

struct CombatMember
{
    uint32_t handle;     // 0x00
    uint32_t unk04;      // 0x04
    uint64_t unk08;      // 0x08
    uint64_t unk10;      // 0x10
};

struct CombatHandlePtr
{
    Actor* spObject;   // 0x00
    Actor* pObject;    // 0x08
};

bool __declspec(noalias) FUN_140023740(uint32_t* pHandle, Actor** ppOut);
bool FUN_1403f4d70(Actor* pMember);

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct lambda_509375cc0e7aa36f11a4391f60f01685
{
};

struct CombatGroup
{
    char pad00[0x20];
    CombatMember* pMembers;   // 0x20
    char pad28[0x08];
    uint32_t uiMemberCount;   // 0x30

    template <class F>
    BSContainer::ForEachResult ForEachMemberT(const F& arFunctor, Actor* apIgnoreMember) const;
};

// src: PC_PDB_2019 0x141036850
template <>
BSContainer::ForEachResult CombatGroup::ForEachMemberT<lambda_509375cc0e7aa36f11a4391f60f01685>(
    const lambda_509375cc0e7aa36f11a4391f60f01685& arFunctor, Actor* apIgnoreMember) const
{
    int iResult = 1;
    for (uint32_t i = 0; i < uiMemberCount && iResult == 1; ++i)
    {
        uint32_t uiHandle = pMembers[i].handle;
        CombatHandlePtr spmember;
        spmember.spObject = nullptr;
        FUN_140023740(&uiHandle, &spmember.spObject);
        Actor* pMember = spmember.spObject;
        spmember.pObject = spmember.spObject;
        if (pMember)
        {
            if (pMember != apIgnoreMember)
                iResult = !FUN_1403f4d70(pMember);
            pMember->refObj.DecRefCount();
        }
    }
    return (BSContainer::ForEachResult)iResult;
}
}   // namespace f4m_141036850

// @f4 0x141036920
namespace f4m_141036920 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiMoveCount = (size - auiIndex - auiCount) < auiCount ? (size - auiIndex - auiCount) : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }
};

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

    T* m_pObject;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

enum ACTOR_COMBAT_STATE
{
    ACTOR_COMBAT_STATE_NONE = 0,
    ACTOR_COMBAT_STATE_COMBAT = 1,
    ACTOR_COMBAT_STATE_SEARCHING = 2,
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    void NotifyCombatStateChanged(ACTOR_COMBAT_STATE aeState) throw();
};

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject) throw();
};

// An actor looked up from its handle, kept alive while held.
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

// src: PC_PDB_2019 (CombatMember, 24 bytes: the actor handle first)
struct CombatMember
{
    BSPointerHandle<Actor> hActor;
    char cData04[0x14];
};

// The lambda of this instance: marks a member as searching.
struct MarkMemberSearchingLambda
{
    void operator()(Actor* apMember) const { apMember->NotifyCombatStateChanged(ACTOR_COMBAT_STATE_SEARCHING); }
};

// src: PC_PDB_2019 (CombatGroup, 296 bytes: TargetArray at 0x08, MemberArray at 0x20)
class CombatGroup
{
public:
    // CombatGroup::ForEachMemberT<lambda_9773eb9778d7d967ee7c993dc64e7363 const>; the map has no name for this instance.
    BSContainer::ForEachResult FUN_141036920(const MarkMemberSearchingLambda& arFunctor, Actor* apIgnoreMember) const;

    unsigned int uiGroupID;                       // 0x00
    unsigned int uiGroupNum;                      // 0x04
    char cTargetArray[0x18];                      // 0x08 BSTArray<CombatTarget>
    BSTArray<CombatMember> MemberArray;           // 0x20
};

// Runs the functor on every member actor but the ignored one.
// src: PC_PDB_2019 0x141036920
BSContainer::ForEachResult CombatGroup::FUN_141036920(const MarkMemberSearchingLambda& arFunctor, Actor* apIgnoreMember) const
{
    for (uint32_t i = 0; i < MemberArray.size; ++i)
    {
        ActorPtr spmember(const_cast<BSTArray<CombatMember>&>(MemberArray)[i].hActor);
        if (spmember && spmember != apIgnoreMember)
            arFunctor(spmember);
    }
    return BSContainer::Continue;
}
}   // namespace f4m_141036920

// @f4 0x1410369d0
namespace f4m_1410369d0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// Read-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoReadLock)
struct BSAutoReadLock
{
    BSAutoReadLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForRead(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockRead();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019 (vtable: dtor, then pure virtuals)
class CombatBlackboardMemberBase
{
public:
    virtual ~CombatBlackboardMemberBase();
    virtual uint32_t GetSize() const = 0;
    virtual uint32_t GetAlignment() const = 0;
    virtual void Construct(void* apData) const = 0;
    // Destroys the member's value stored at apData.  src: reasoned name
    virtual void Destroy(void* apData) const = 0;

    const char* pName;          // 08
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

class Actor;

// src: symbol map (BSUntypedPointerHandle<IndexBits, AgeBits>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle;

// src: symbol map (BSPointerHandle<T, Handle>)
template <class T, class Handle>
class BSPointerHandle;

// src: symbol map (BSTSet<Key, HashPolicy>)
template <class Key, template <class> class HashPolicy>
class BSTSet;

typedef BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTScatterTableDefaultHashPolicy> ActorHandleSet;

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    uint32_t Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const uint32_t uioffset = uiSize;
        uiSize = uinewSize;
        return uioffset;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    T* Get(const CombatBlackboardKey<T>& arKey) const;

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    mutable BSReadWriteLock Lock;   // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x1410369d0
template <>
ActorHandleSet* CombatBlackboard::Get<ActorHandleSet>(const CombatBlackboardKey<ActorHandleSet>& arKey) const
{
    BSAutoReadLock lock(&Lock);
    ActorHandleSet* pdata = 0;
    uint32_t uiOffset;
    if (Map.m_table.GetAt(&arKey, uiOffset) && !(uiOffset & 0xf0000000))
        pdata = (ActorHandleSet*)Stack.GetData(uiOffset);
    lock.Release();
    return pdata;
}
}   // namespace f4m_1410369d0

// @f4 0x141036af0
namespace f4m_141036af0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019 (vtable: dtor, then pure virtuals)
class CombatBlackboardMemberBase
{
public:
    virtual ~CombatBlackboardMemberBase();
    virtual uint32_t GetSize() const = 0;
    virtual uint32_t GetAlignment() const = 0;
    virtual void Construct(void* apData) const = 0;
    // Destroys the member's value stored at apData.  src: reasoned name
    virtual void Destroy(void* apData) const = 0;

    const char* pName;          // 08
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

class Actor;

// src: symbol map (BSUntypedPointerHandle<IndexBits, AgeBits>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle;

// src: symbol map (BSPointerHandle<T, Handle>)
template <class T, class Handle>
class BSPointerHandle;

// src: symbol map (BSTSet<Key, HashPolicy>)
template <class Key, template <class> class HashPolicy>
class BSTSet;

typedef BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTScatterTableDefaultHashPolicy> ActorHandleSet;

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // A value slot on a stack: the stack and the slot's offset.  src: reasoned name
    struct Handle
    {
        Handle(CombatBehaviorStack* apStack, uint32_t auiOffset) : pStack(apStack), uiOffset(auiOffset) {}
        // Address of the slot (0 without a stack).  src: reasoned name
        void* GetData() const
        {
            void* pdata = 0;
            if (pStack)
                pdata = pStack->GetData(uiOffset);
            return pdata;
        }

        CombatBehaviorStack* pStack;    // 00
        uint32_t uiOffset;              // 08
    };

    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    Handle Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const Handle handle(this, uiSize);
        uiSize = uinewSize;
        return handle;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    T& GetData(const CombatBlackboardKey<T>& arKey);

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    BSReadWriteLock Lock;           // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x141036af0
template <>
ActorHandleSet& CombatBlackboard::GetData<ActorHandleSet>(const CombatBlackboardKey<ActorHandleSet>& arKey)
{
    BSAutoWriteLock lock(&Lock);
    uint32_t uiOffset = 0;
    if (!Map.m_table.GetAt(&arKey, uiOffset) || (uiOffset & 0xf0000000)) {
        const uint32_t uiSize = arKey.GetSize();
        const CombatBehaviorStack::Handle handle = !(uiOffset & 0xf0000000) ? Stack.Allocate(uiSize)
                                                                             : CombatBehaviorStack::Handle(&Stack, uiOffset & 0x0fffffff);
        uiOffset = handle.uiOffset;
        void* pdata = handle.GetData();
        memset(pdata, 0, uiSize);
        arKey.Construct(pdata);
        Map.m_table.SetAt(&arKey, uiOffset);
    }
    ActorHandleSet& rdata = *(ActorHandleSet*)Stack.GetData(uiOffset);
    lock.Release();
    return rdata;
}
}   // namespace f4m_141036af0

// @f4 0x141036e10
namespace f4m_141036e10 {
int FUN_141034950(void* self, void* arg0, int arg1, void* arg2);

bool FUN_141036e10(void* self, void* arg0, void* arg2)
{
    return FUN_141034950(self, arg0, 0, arg2) != -1;
}
}   // namespace f4m_141036e10
