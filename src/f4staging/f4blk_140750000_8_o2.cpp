// src/f4staging/f4blk_140750000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x140758280
namespace f4m_140758280 {
// Reasoned: moves the state at 0x2a8 to 2 when it is 0 or 1.
struct FUN_140758280_Object
{
    void FUN_140758280();

    uint8_t  unk000[0x2a8];
    uint32_t state; // 0x2a8
};

void FUN_140758280_Object::FUN_140758280()
{
    switch (state)
    {
    case 0:
        state = 2;
        break;
    case 1:
        state = 2;
        break;
    }
}
}   // namespace f4m_140758280

// @f4 0x1407582a0
namespace f4m_1407582a0 {
uint32_t FUN_1407582a0(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x2a8);
    if ((value1 + 0xfffffffeu) > 1) {
        return (value1 + 0xfffffffeu);
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x2a8) = 0;
    return (value1 + 0xfffffffeu);
}
}   // namespace f4m_1407582a0

// @f4 0x140758890
namespace f4m_140758890 {
class TESObjectREFR;
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};
extern "C" BSReadWriteLock DAT_145a06010;
class DoorArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    TESObjectREFR* const* Doors() const { return static_cast<TESObjectREFR* const*>(data); }
};
class NavMeshObstacleManager {
public:
    const DoorArray& Doors() const { return *reinterpret_cast<const DoorArray*>(reinterpret_cast<const char*>(this) + 0x140); }
    bool IsDoorInLists(TESObjectREFR* door) const;
};

// src: PC_PDB_2019 0x140758890
bool NavMeshObstacleManager::IsDoorInLists(TESObjectREFR* door) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(DAT_145a06010);
    const DoorArray& doors = Doors();
    unsigned int found = UINT32_MAX;
    for (unsigned int i = 0; i < doors.size && found == UINT32_MAX; ++i) {
        if (doors.Doors()[i] == door)
            found = i;
    }
    return found != UINT32_MAX;
}
}   // namespace f4m_140758890

// @f4 0x140758910
namespace f4m_140758910 {
class NiAVObject;

template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { if (!size) return 0; return static_cast<T*>(this->data); }
    T* end() { if (!size) return 0; return static_cast<T*>(this->data) + size; }
    void clear()
    {
        if (this->data) {
            T* items = static_cast<T*>(this->data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
};

class TESObjectREFR : public TESForm {
public:
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08A();
    virtual void Unk08B();
    virtual NiAVObject* Get3D() const;
    virtual void Unk08D();
    virtual void Unk08E();
    virtual void Unk08F();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09A();
    virtual void Unk09B();
    virtual void Unk09C();
    virtual void Unk09D();
    virtual void Unk09E();
    virtual void Unk09F();
    virtual void Unk0A0();
    virtual void Unk0A1();
    virtual void Unk0A2();
    virtual void Unk0A3();
    virtual void Unk0A4();
    virtual void Unk0A5();
    virtual void Unk0A6();
    virtual void Unk0A7();
    virtual void Unk0A8();
    virtual void Unk0A9();
    virtual void Unk0AA();
    virtual void Unk0AB();
    virtual void Unk0AC();
    virtual void Unk0AD();
    virtual void Unk0AE();
    virtual void Unk0AF();
    virtual void Unk0B0();
    virtual void Unk0B1();
    virtual void Unk0B2();
    virtual void Unk0B3();
    virtual void Unk0B4();
    virtual void Unk0B5();
    virtual void Unk0B6();
    virtual void Unk0B7();
    virtual void Unk0B8();
    virtual void Unk0B9();
    virtual void Unk0BA();
    virtual void Unk0BB();
    virtual void Unk0BC();
    virtual void Unk0BD();
    virtual void Unk0BE();
    virtual void Unk0BF();
    virtual bool IsDynamic(bool abCheck);

    float GetScale() const;
};

class bhkNPCollisionObject;

class BSNavmeshObstacleData : public NiRefObject {
public:
    const bhkNPCollisionObject* pCollisionObject;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    unsigned int uiFormID;
    float fScale;
    uint8_t unk120;
    uint8_t unk121;
    bool bActive;
};

class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    unsigned int uiFormID;
    float fScale;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstacleA;
};

class NavMeshObstacleManager {
public:
    static bool AddObstaclesForReference(TESObjectREFR* apRef, NiPointer<BSNavmeshReferenceObstacleArray>& arspOUTObstacleArray);
    template <class Allocator>
    static void GatherObstaclesForReference(const TESObjectREFR* const apRef, bool abFlag, BSTArray<NiPointer<BSNavmeshObstacleData>, Allocator>& arObstacleA);

private:
    void AddObstacleToUpdateList(const bhkNPCollisionObject* apColObj);
};

extern NavMeshObstacleManager* DAT_1458d0af8;

// src: PC_PDB_2019 0x140758910
bool NavMeshObstacleManager::AddObstaclesForReference(TESObjectREFR* apRef, NiPointer<BSNavmeshReferenceObstacleArray>& arspOUTObstacleArray)
{
    arspOUTObstacleArray->ObstacleA.clear();
    if (!apRef || !apRef->Get3D())
        return false;
    unsigned int uiFormID = apRef->iFormID;
    float fScale = apRef->GetScale();
    arspOUTObstacleArray->uiFormID = uiFormID;
    arspOUTObstacleArray->fScale = fScale;
    GatherObstaclesForReference<BSTArrayHeapAllocator>(apRef, false, arspOUTObstacleArray->ObstacleA);
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>& obstacles = arspOUTObstacleArray->ObstacleA;
    for (NiPointer<BSNavmeshObstacleData>* it = obstacles.begin(), *itEnd = obstacles.end(); it != itEnd; ++it) {
        (*it)->uiFormID = uiFormID;
        (*it)->fScale = fScale;
        if ((*it)->bActive)
            DAT_1458d0af8->AddObstacleToUpdateList((*it)->pCollisionObject);
    }
    return true;
}
}   // namespace f4m_140758910

// @f4 0x140758a50
namespace f4m_140758a50 {
class NiAVObject;
class TESObjectREFR;
class bhkNPCollisionObject;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&uiRefCount);
        if (lRefCount == 0)
            DeleteSelf();
        return lRefCount;
    }

    long uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // Guess: the assignment operator tests for self-assignment (the bytes need it).
    BSTArrayIterator& operator=(const BSTArrayIterator& aRhs) { if (this != &aRhs) pEntry = aRhs.pEntry; return *this; }
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

class BSNavmeshObstacleData : public NiRefObject
{
public:
    const bhkNPCollisionObject* pCollisionObject;   // inferred: passed to AddObstacleToUpdateList
    NiPointer<NiRefObject> spUnknown18;   // meaning unknown; cleared before the obstacle is updated
    // Fields +0x20..+0x110: meaning unknown.
    uint64_t uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48;
    uint64_t uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;
    uint64_t uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8, uiUnknownC0, uiUnknownC8;
    uint64_t uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0, uiUnknownF8, uiUnknown100, uiUnknown108;
    uint64_t uiUnknown110;
    int iUnknown118;      // meaning unknown; reset to -1
    float fUnknown11C;    // meaning unknown; reset to 1
    bool bUnknown120;     // meaning unknown
    bool bUnknown121;     // meaning unknown; cleared for 3D without a reference
    bool bUnknown122;     // meaning unknown; the obstacle goes to the update list when set
};

class BSNavmeshReferenceObstacleArray : public NiRefObject
{
public:
    int iUnknown10;       // meaning unknown; reset to -1
    float fUnknown14;     // meaning unknown; reset to 1
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstaclesA;   // name is a guess
};

class TESObjectREFR
{
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* ap3D);
};

bool FUN_14075d310(NiAVObject* ap3D);

class NavMeshObstacleManager
{
public:
    static bool AddObstaclesFor3D(NiAVObject* ap3D, NiPointer<BSNavmeshReferenceObstacleArray>& arspOUTObstacleArray);
    template <class A>
    static void GatherObstaclesForReference(const TESObjectREFR* const apRef, bool abForceObstacleCreation,
        BSTArray<NiPointer<BSNavmeshObstacleData>, A>& arOUTspObstaclesA);

private:
    void AddObstacleToUpdateList(const bhkNPCollisionObject* apCollisionObject);
    static bool UpdateObstacleData(BSNavmeshObstacleData* apObstacle);
    template <class A>
    static void GatherObstaclesFor3DRecursive(NiAVObject* ap3D, bool abForceObstacleCreation,
        BSTArray<NiPointer<BSNavmeshObstacleData>, A>& arOUTspObstaclesA);
};

extern NavMeshObstacleManager* DAT_1458d0af8;   // the manager instance

// src: PC_PDB_2019 0x140758a50
bool NavMeshObstacleManager::AddObstaclesFor3D(NiAVObject* ap3D, NiPointer<BSNavmeshReferenceObstacleArray>& arspOUTObstacleArray)
{
    if (ap3D)
    {
        arspOUTObstacleArray->iUnknown10 = -1;
        arspOUTObstacleArray->fUnknown14 = 1.0f;
        TESObjectREFR* pRef = TESObjectREFR::FindReferenceFor3D(ap3D);
        if (pRef)
        {
            GatherObstaclesForReference(pRef, false, arspOUTObstacleArray->ObstaclesA);
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>& rObstacles = arspOUTObstacleArray->ObstaclesA;
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator it(0), itEnd(0);
            for (it = rObstacles.begin(), itEnd = rObstacles.end(); it != itEnd; ++it)
            {
                NiPointer<BSNavmeshObstacleData>& spObstacle = *it;
                spObstacle->iUnknown118 = -1;
                spObstacle->fUnknown11C = 1.0f;
                if (spObstacle->bUnknown122)
                    DAT_1458d0af8->AddObstacleToUpdateList(spObstacle->pCollisionObject);
            }
        }
        else
        {
            bool bForce = !FUN_14075d310(ap3D);   // name is a guess
            GatherObstaclesFor3DRecursive(ap3D, bForce, arspOUTObstacleArray->ObstaclesA);
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>& rObstacles = arspOUTObstacleArray->ObstaclesA;
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator it(0), itEnd(0);
            for (it = rObstacles.begin(), itEnd = rObstacles.end(); it != itEnd; ++it)
            {
                NiPointer<BSNavmeshObstacleData>& spObstacle = *it;
                spObstacle->bUnknown121 = false;
                spObstacle->bUnknown122 = true;
                spObstacle->spUnknown18 = 0;
                spObstacle->iUnknown118 = -1;
                spObstacle->fUnknown11C = 1.0f;
                UpdateObstacleData(spObstacle.m_pObject);
                DAT_1458d0af8->AddObstacleToUpdateList(spObstacle->pCollisionObject);
            }
        }
    }
    return arspOUTObstacleArray->ObstaclesA.size > 0;
}
}   // namespace f4m_140758a50

// @f4 0x140758bf0
namespace f4m_140758bf0 {
// Stand-in for the form record resolved from a form handle.  src: call site — the only
// virtual slot reached is byte offset 0x198 (slot 51); the class is never constructed, so
// no vftable is emitted and the dispatch stays a plain `call [vptr+0x198]`.
class TESForm {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void* v51();   // 0x198
};

// Stand-in for the item collection forwarded through to the callee.
struct ItemList;

// Placeholder callees (Q9): signatures inferred from this call site and the callees' prologues.
extern TESForm* FUN_140152c90(uint32_t handle);
extern void FUN_14075ffc0(void* target, bool flag, ItemList* items);

// Resolves a form handle, asks the form for the target object (vtable slot 0x198), then
// forwards the target, the flag and the item list to the worker.  Each failed lookup is a
// silent no-op.
void FUN_140758bf0(uint32_t handle, bool flag, ItemList* items)
{
    TESForm* form = FUN_140152c90(handle);
    if (form == 0)
        return;
    void* target = form->v51();
    if (target == 0)
        return;
    FUN_14075ffc0(target, flag, items);
}
}   // namespace f4m_140758bf0

// @f4 0x140758c40
namespace f4m_140758c40 {
extern __declspec(thread) char DAT_146a8d539;      // thread already holds the world lock

void FUN_141d6d890(void* target) throw();   // lock for read
void FUN_141d6d8b0(void* target) throw();   // unlock read
void FUN_141d6d8f0(void* target) throw();   // unlock write

struct Table_140758c40;

struct LockTarget_140758c40
{
    char pad00[0x4e0];
    Table_140758c40* table;     // 0x4e0 (address taken)
};

struct World_140758c40
{
    char pad00[0x60];
    LockTarget_140758c40* lockTarget;   // 0x60
};

// Holds the world lock for reading unless this thread already holds it.
struct WorldLock_140758c40
{
    void* target;
    int mode;

    explicit WorldLock_140758c40(World_140758c40* world) throw()
    {
        mode = 1;
        if (!DAT_146a8d539)
        {
            if (world)
            {
                target = world->lockTarget;
                if (target)
                    FUN_141d6d890(target);
            }
            else
                target = 0;
        }
        else
        {
            mode = 2;
            target = 0;
        }
    }

    ~WorldLock_140758c40() throw()
    {
        if (target)
        {
            if (mode == 0)
                FUN_141d6d8f0(target);
            else
                FUN_141d6d8b0(target);
        }
    }
};

class NavMeshObstacleManager_140758c40;

struct Callback_140758c40
{
    void (*function)(NavMeshObstacleManager_140758c40* manager);
    int flags;
};

void FUN_14075bed0(NavMeshObstacleManager_140758c40* manager);
void FUN_140761730(Table_140758c40** table, NavMeshObstacleManager_140758c40* manager, Callback_140758c40 callback, const char* name) throw();

class NavMeshObstacleManager_140758c40
{
public:
    void FUN_140758c40(World_140758c40* world);
};

void NavMeshObstacleManager_140758c40::FUN_140758c40(World_140758c40* world)
{
    WorldLock_140758c40 lock(world);
    Callback_140758c40 callback = { FUN_14075bed0, 0 };
    FUN_140761730(&world->lockTarget->table, this, callback, "NavMeshObstacleManager");
}
}   // namespace f4m_140758c40

// @f4 0x140758fc0
namespace f4m_140758fc0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

class TESObjectREFR;
class bhkNPCollisionObject;

extern void FUN_141b10d00(BSTArrayBase*) throw();
extern void FUN_141b10fc0(BSTArrayBase*) throw();

class BSScrapArrayAllocator {
public:
    void* heap;
    void* data;
    unsigned capacity;
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate() throw();
};

template <class T> class ArrayIterator {
    T* current;
public:
    ArrayIterator(T* p) : current(p) {}
    T& operator*() const { return *current; }
    void operator++() { ++current; }
    bool operator!=(const ArrayIterator& rhs) const { return current != rhs.current; }
};

template <class T> class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ScrapArray() throw() { FUN_141b10d00(this); }
    ~ScrapArray() throw() {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    bool empty() const { return size == 0; }
    ArrayIterator<T> begin() const { return empty() ? 0 : static_cast<T*>(data); }
    ArrayIterator<T> end() const { return empty() ? 0 : static_cast<T*>(data) + size; }
};

extern void FUN_140764bd0(const bhkNPCollisionObject* const& arg0, const bhkNPCollisionObject* const& arg1) throw();

struct CollisionObjectSet {
    struct Entry {
        const bhkNPCollisionObject* key;
        Entry* next;
    };
    static bool AtOccupiedOrEnd(const Entry* e, const Entry* l) { return e >= l || e->next; }
    struct iterator {
        Entry* current;
        Entry* last;
        iterator(Entry* e, Entry* l) : current(e), last(l) {}
        const bhkNPCollisionObject* operator*() const { return current->key; }
        void operator++() {
            do {
                ++current;
            } while (current < last && !current->next);
        }
        bool operator!=(const iterator& rhs) const { return current != rhs.current; }
    };
    char policy[12];
    unsigned capacity;
    unsigned free;
    unsigned lastFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;

    iterator begin() {
        Entry* e = 0;
        Entry* l = 0;


        if (entries) {
            l = entries + capacity;
            e = entries;
            while (!AtOccupiedOrEnd(e, l))
                ++e;








        }
        return iterator(e, l);
    }
    iterator end() {
        Entry* l = entries ? entries + capacity : 0;
        return iterator(l, l);
    }
    void clear() {
        if (entries) {
            Entry* e = entries;
            unsigned n = capacity;
            while (n--) {
                if (e->next) {
                    FUN_140764bd0(e->key, e->key);
                    e->next = 0;
                }
                ++e;
            }
        } else {
            capacity = 0;
        }
        free = capacity;
        lastFree = capacity;
    }
};

extern char DAT_145a06018[];

class NavMeshObstacleManager;
struct CollectLostRefs {
    NavMeshObstacleManager* pManager;
    ScrapArray<TESObjectREFR*>* pRefsToRemoveA;
};
extern int FUN_14075dcd0(CollectLostRefs* self, const bhkNPCollisionObject* apObject) throw();

class NavMeshObstacleManager {
public:
    char managerData[0x110];
    CollisionObjectSet LostCollisionObjectSet;
    void RemoveObstacleForReference(TESObjectREFR* apRef) throw();
    void ProcessLostCollisionObjects();
};

// src: PC_PDB_2019 0x140758fc0
void NavMeshObstacleManager::ProcessLostCollisionObjects()
{
    ScrapArray<TESObjectREFR*> refsToRemoveA;
    EnterCriticalSection(DAT_145a06018);
    CollectLostRefs functor = { this, &refsToRemoveA };
    CollisionObjectSet::iterator it = LostCollisionObjectSet.begin();
    CollisionObjectSet::iterator last = LostCollisionObjectSet.end();
    int eResult = 1;
    for (; it != last && eResult == 1; ++it)


        eResult = FUN_14075dcd0(&functor, *it);
    LostCollisionObjectSet.clear();
    LeaveCriticalSection(DAT_145a06018);
    for (ArrayIterator<TESObjectREFR*> it = refsToRemoveA.begin(), last = refsToRemoveA.end(); it != last; ++it)
        RemoveObstacleForReference(*it);
}
}   // namespace f4m_140758fc0
