// src/f4staging/f4blk_140540000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"

// @f4 0x1405402d0
namespace f4m_1405402d0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) target->Unlock();
    }
    BSSpinLock* target;
};

struct Item1405402d0 {
    void** vt;
    uint8_t unk8[0x1a - 8];
    uint8_t b1a;
    uint8_t unk1b[0xb8 - 0x1b];
    void* pB8;

    void Call588(uint32_t a) {
        typedef void (__fastcall* Fn)(void*, uint32_t);
        reinterpret_cast<Fn>(vt[0x588 / 8])(this, a);
    }
};

struct Self1405402d0 {
    uint8_t unk0[0x70];
    Item1405402d0** arr;
    uint64_t unk78;
    uint32_t count;
    uint8_t unk84[0xc0 - 0x84];
    BSSpinLock lock;
};

extern void* DAT_145aa4288;
extern void* DAT_1458cee90;
extern bool FUN_1400f73a0(void* a, void* b, uint32_t c);
extern void FUN_1400e3d80(void* a, Item1405402d0* item, uint32_t b, uint32_t c);

int FUN_1405402d0(Self1405402d0* self) {
    LockGuard guard(&self->lock);
    for (int64_t i = static_cast<int32_t>(self->count) - 1; i >= 0; --i) {
        Item1405402d0* item = self->arr[i];
        if (item) {
            item->Call588(0);
            Item1405402d0* checked = (item->b1a == 0x41) ? item : 0;
            if (checked && FUN_1400f73a0(DAT_145aa4288, item->pB8, 0)) {
                FUN_1400e3d80(DAT_1458cee90, item, 2, 0);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1405402d0

// @f4 0x1405403c0
namespace f4m_1405403c0 {
// Holds the spin lock for its scope.
struct BSAutoLock_1405403c0
{
    explicit BSAutoLock_1405403c0(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_1405403c0() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

class Sub_1405403c0
{
public:
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void S4();
    virtual void S5();
    virtual void S6();
    virtual void S7();
    virtual void S8();
    virtual void S9();
    virtual void S10();
    virtual void S11();
    virtual void S12();
    virtual void S13();
    virtual void S14();
    virtual void S15();
    virtual void S16();
    virtual void S17();
    virtual void S18();
    virtual void S19();
    virtual void S20();
    virtual void S21();
    virtual void S22();
    virtual void S23();
    virtual void S24();
    virtual void S25();
    virtual void S26();
    virtual void S27();
    virtual void S28();
    virtual void S29();
    virtual void S30();
    virtual void S31();
    virtual void S32();
    virtual void S33();
    virtual void S34();
    virtual void S35();
    virtual void S36();
    virtual void S37();
    virtual void S38();
    virtual void S39();
    virtual void S40();
    virtual void S41();
    virtual void S42();
    virtual void S43();
    virtual void S44();
    virtual void SetFlag(bool value);
};

class Entry_1405403c0
{
public:
    virtual void E0();
    virtual void E1();
    virtual void E2();
    virtual void E3();
    virtual void E4();
    virtual void E5();
    virtual void E6();
    virtual void E7();
    virtual void E8();
    virtual void E9();
    virtual void E10();
    virtual void E11();
    virtual void E12();
    virtual void E13();
    virtual void E14();
    virtual void E15();
    virtual void E16();
    virtual void E17();
    virtual void E18();
    virtual void E19();
    virtual void E20();
    virtual void E21();
    virtual void E22();
    virtual void E23();
    virtual void E24();
    virtual void E25();
    virtual void E26();
    virtual void E27();
    virtual void E28();
    virtual void E29();
    virtual void E30();
    virtual void E31();
    virtual void E32();
    virtual void E33();
    virtual void E34();
    virtual void E35();
    virtual void E36();
    virtual void E37();
    virtual void E38();
    virtual void E39();
    virtual void E40();
    virtual void E41();
    virtual void E42();
    virtual void E43();
    virtual void E44();
    virtual void E45();
    virtual void E46();
    virtual void E47();
    virtual void E48();
    virtual void E49();
    virtual void E50();
    virtual void E51();
    virtual void E52();
    virtual void E53();
    virtual void E54();
    virtual void E55();
    virtual void E56();
    virtual void E57();
    virtual void E58();
    virtual void E59();
    virtual void E60();
    virtual void E61();
    virtual void E62();
    virtual void E63();
    virtual void E64();
    virtual void E65();
    virtual void E66();
    virtual void E67();
    virtual void E68();
    virtual void E69();
    virtual void E70();
    virtual void E71();
    virtual void E72();
    virtual void E73();
    virtual void E74();
    virtual void E75();
    virtual void E76();
    virtual void E77();
    virtual void E78();
    virtual void E79();
    virtual void E80();
    virtual void E81();
    virtual void E82();
    virtual void E83();
    virtual void E84();
    virtual void E85();
    virtual void E86();
    virtual void E87();
    virtual void E88();
    virtual void E89();
    virtual void E90();
    virtual void E91();
    virtual void E92();
    virtual void E93();
    virtual void E94();
    virtual void E95();
    virtual void E96();
    virtual void E97();
    virtual void E98();
    virtual void E99();
    virtual void E100();
    virtual void E101();
    virtual void E102();
    virtual void E103();
    virtual void E104();
    virtual void E105();
    virtual void E106();
    virtual void E107();
    virtual void E108();
    virtual void E109();
    virtual void E110();
    virtual void E111();
    virtual void E112();
    virtual void E113();
    virtual void E114();
    virtual void E115();
    virtual void E116();
    virtual void E117();
    virtual void E118();
    virtual void E119();
    virtual void E120();
    virtual void E121();
    virtual void E122();
    virtual void E123();
    virtual void E124();
    virtual void E125();
    virtual void E126();
    virtual void E127();
    virtual void E128();
    virtual void E129();
    virtual void E130();
    virtual void E131();
    virtual void E132();
    virtual void E133();
    virtual void E134();
    virtual void E135();
    virtual void E136();
    virtual void E137();
    virtual void E138();
    virtual void E139();
    virtual Sub_1405403c0* GetSub();

    Entry_1405403c0* AsType41() { return type == 0x41 ? this : 0; }

    char pad08[0x1a - 8];
    uint8_t type;               // 0x1a
};

struct Owner_1405403c0
{
    char pad00[0x70];
    Entry_1405403c0** data;     // 0x70
    char pad78[8];
    int32_t size;               // 0x80
    char pad84[0xc0 - 0x84];
    BSSpinLock lock;            // 0xc0

    int FUN_1405403c0(const uint8_t* flag);
};

int Owner_1405403c0::FUN_1405403c0(const uint8_t* flag)
{
    BSAutoLock_1405403c0 guard(&lock);
    for (int i = size - 1; i >= 0; --i)
    {
        Entry_1405403c0* e = data[i];
        if (e)
        {
            if (e->AsType41() && e->GetSub())
                e->GetSub()->SetFlag(*flag == 0);
        }
    }
    return 1;
}
}   // namespace f4m_1405403c0

// @f4 0x140540e60
namespace f4m_140540e60 {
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

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();
};

// Holds a read lock for its scope.
// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray: data at 0x00, size at 0x10)
template <class T>
class BSTArray
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : data); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : data + size); }

    const T& operator[](unsigned int auiIndex) const { return data[auiIndex]; }

    T* data;                  // 0x00
    unsigned int capacity;    // 0x08
    unsigned int pad0C;       // 0x0c
    unsigned int size;        // 0x10
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (ActorKnowledge)
class ActorKnowledge
{
public:
    void ClearDetectionState();
};

// An actor's knowledge of another actor, keyed by that actor's handle.
struct KnowledgeEntry
{
    BSPointerHandle<class Actor> hTarget;       // 0x00
    ActorKnowledge* pKnowledge;                 // 0x08
};

struct HighProcessData;

// src: PC_PDB_2019 (AIProcess: the high process data at 0x10)
class AIProcess
{
public:
    BSReadWriteLock* FUN_140e4ba40();                  // the high process knowledge lock (the map has no name for it)
    const BSTArray<KnowledgeEntry>& FUN_140e4ba60();   // the high process knowledge entries (the map has no name for it)

    void* pMiddleLow;          // 0x00
    void* pMiddleHigh;         // 0x08
    HighProcessData* pHigh;    // 0x10
};

// src: PC_PDB_2019 (Actor: the current process at 0x300)
class Actor : public TESObjectREFR
{
public:
    char cActorData30[0x300 - 0x30];
    AIProcess* pCurrentProcess;   // 0x300
};

// Clears what every high process actor knows about being detected; its work is written out in the
// ProcessLists::ForHighProcessArray specialization below, where the game has it inline.
struct ClearDetectionStatesFunctor
{
};

// src: PC_PDB_2019 (ProcessLists: the high process actor handles at 0x40)
class ProcessLists
{
public:
    template <class Functor>
    void ForHighProcessArray(Functor& arFunctor) const;

    char cData00[0x40];
    BSTArray<BSPointerHandle<Actor> > kHighActorHandles;   // 0x40
};

// Calls the functor on every actor in the high process list: clears every high process actor's detection states.
// src: PC_PDB_2019 0x140540e60
template <>
void ProcessLists::ForHighProcessArray<ClearDetectionStatesFunctor>(ClearDetectionStatesFunctor&) const
{
    for (unsigned int i = 0; i < kHighActorHandles.size; ++i)
    {
        BSPointerHandle<Actor> hActor = kHighActorHandles[i];
        NiPointer<Actor> spActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spActor);
        if (spActor)
        {
            AIProcess* pProcess = spActor->pCurrentProcess;
            if (pProcess && pProcess->pHigh)
            {
                BSAutoReadLock kLock(pProcess->FUN_140e4ba40());
                const BSTArray<KnowledgeEntry>& rEntries = pProcess->FUN_140e4ba60();
                BSTArray<KnowledgeEntry>::const_iterator it = rEntries.begin();
                BSTArray<KnowledgeEntry>::const_iterator& rit = it;   // Q14: the loop runs through a reference to the iterator, which keeps it in its stack slot as in the game
                for (BSTArray<KnowledgeEntry>::const_iterator itEnd = rEntries.end(); rit != itEnd; ++rit)
                    (*rit).pKnowledge->ClearDetectionState();
            }
        }
    }
}
}   // namespace f4m_140540e60
