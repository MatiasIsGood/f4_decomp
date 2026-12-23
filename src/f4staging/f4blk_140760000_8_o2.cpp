// src/f4staging/f4blk_140760000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>

// @f4 0x140768100
namespace f4m_140768100 {
uint64_t FUN_1424c2220();
uint64_t FUN_140772d70(uint64_t);
uint64_t FUN_140771970(uint64_t, uint64_t, uint8_t);
uint64_t FUN_1425187d0(uint64_t);
uint64_t FUN_14248c830(uint64_t);

extern unsigned char DAT_142cff5d8[];
extern unsigned char DAT_142cff638[];
extern unsigned char DAT_142cff698[];
extern unsigned char DAT_140775420[];
extern unsigned char DAT_142cff5b8[];
extern unsigned char DAT_142cff558[];
extern uint64_t DAT_145a060e0;
extern uint64_t DAT_1458cd038;

uint64_t FUN_140768100(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cff5d8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = reinterpret_cast<uintptr_t>(DAT_142cff638);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = reinterpret_cast<uintptr_t>(DAT_142cff698);
    FUN_1424c2220();
    FUN_140772d70(arg1 + 0xc0);
    FUN_140771970(arg1 + 0x98, reinterpret_cast<uintptr_t>(DAT_140775420), 1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = reinterpret_cast<uintptr_t>(DAT_142cff5b8);
    FUN_1425187d0(arg1 + 0x50);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = reinterpret_cast<uintptr_t>(DAT_142cff558);
    DAT_145a060e0 = 0;
    const uint64_t callResult5 = FUN_14248c830(arg1);
    DAT_1458cd038 = 0;
    return callResult5;
}
}   // namespace f4m_140768100

// @f4 0x1407681a0
namespace f4m_1407681a0 {
// FUN_1407681a0: hands a functor made from the given context to FUN_1407716c0 for the global manager's current entry (through
// FUN_1403b1690) when there is one, otherwise for every entry of the manager's list that FUN_1403b1690 resolves;
// always returns true. The first argument is not used. The manager, its entries and the functor are private stand-ins
// in own words.

struct ListEntry;
struct ResolvedEntry;

struct EntryFunctor
{
    void* context;
};

ResolvedEntry* FUN_1403b1690(ListEntry* entry);
void FUN_1407716c0(ResolvedEntry* entry, EntryFunctor& functor);

struct EntryManager
{
    uint32_t FUN_1400fcf00();   // the number of entries in the list

    uint8_t unknown000[0x58];
    ListEntry* current;
    uint8_t unknown060[0x8];
    ListEntry** entries;
};

extern EntryManager* DAT_145aa4288;

bool FUN_1407681a0(void* unused, void* context)
{
    EntryFunctor functor = { context };
    EntryManager* manager = DAT_145aa4288;
    if (manager->current)
    {
        if (ResolvedEntry* resolved = FUN_1403b1690(manager->current))
            FUN_1407716c0(resolved, functor);
        return true;
    }
    uint32_t count = manager->FUN_1400fcf00();
    for (uint32_t i = 0; i < count; ++i)
    {
        ListEntry* entry = DAT_145aa4288->entries[i];
        if (entry)
        {
            if (ResolvedEntry* resolved = FUN_1403b1690(entry))
                FUN_1407716c0(resolved, functor);
        }
    }
    return true;
}
}   // namespace f4m_1407681a0

// @f4 0x140768240
namespace f4m_140768240 {
uint32_t FUN_140771290(void* const* value);

// Reasoned: FUN_140771290 of a value passed by address (the owner is not used).
struct FUN_140768240_Owner
{
    uint32_t FUN_140768240(void* value);
};

uint32_t FUN_140768240_Owner::FUN_140768240(void* value)
{
    void* copy = value;
    return FUN_140771290(&copy);
}
}   // namespace f4m_140768240

// @f4 0x140768260
namespace f4m_140768260 {
// FUN_140768260: hands a functor made from the given context to FUN_140771570 for the global manager's current entry (through
// FUN_1403b1690) when there is one, otherwise for every entry of the manager's list that FUN_1403b1690 resolves;
// always returns true. The first argument is not used. The manager, its entries and the functor are private stand-ins
// in own words.

struct ListEntry;
struct ResolvedEntry;

struct EntryFunctor
{
    void* context;
};

ResolvedEntry* FUN_1403b1690(ListEntry* entry);
void FUN_140771570(ResolvedEntry* entry, EntryFunctor& functor);

struct EntryManager
{
    uint32_t FUN_1400fcf00();   // the number of entries in the list

    uint8_t unknown000[0x58];
    ListEntry* current;
    uint8_t unknown060[0x8];
    ListEntry** entries;
};

extern EntryManager* DAT_145aa4288;

bool FUN_140768260(void* unused, void* context)
{
    EntryFunctor functor = { context };
    EntryManager* manager = DAT_145aa4288;
    if (manager->current)
    {
        if (ResolvedEntry* resolved = FUN_1403b1690(manager->current))
            FUN_140771570(resolved, functor);
        return true;
    }
    uint32_t count = manager->FUN_1400fcf00();
    for (uint32_t i = 0; i < count; ++i)
    {
        ListEntry* entry = DAT_145aa4288->entries[i];
        if (entry)
        {
            if (ResolvedEntry* resolved = FUN_1403b1690(entry))
                FUN_140771570(resolved, functor);
        }
    }
    return true;
}
}   // namespace f4m_140768260

// @f4 0x140768300
namespace f4m_140768300 {
struct Handler;
struct Context;
struct UpdateData {
    void* target;
};

struct Controller {
    uint64_t state[11];
    Context* activeContext;
    uint64_t updateState;
    Context** contexts;

    uint32_t FUN_1400fcf00();
};

extern Controller* DAT_145aa4288;
Handler* FUN_1403b1690(Context*);
void FUN_140771420(Handler*, const UpdateData&);

bool FUN_140768300(void*, void* target)
{
    Controller* controller = DAT_145aa4288;
    UpdateData update = { target };
    if (Context* context = controller->activeContext) {
        if (Handler* handler = FUN_1403b1690(context))
            FUN_140771420(handler, update);
    } else {
        uint32_t count = controller->FUN_1400fcf00();
        if (count) {
            size_t remaining = count;
            size_t offset = 0;
            do {
                const char* entries = reinterpret_cast<const char*>(DAT_145aa4288->contexts);
                Context* context = *reinterpret_cast<Context* const*>(entries + offset);
                if (context) {
                    if (Handler* handler = FUN_1403b1690(context))
                        FUN_140771420(handler, update);
                }
                offset += sizeof(Context*);
            } while (--remaining);
        }
    }
    return true;
}
}   // namespace f4m_140768300

// @f4 0x1407683a0
namespace f4m_1407683a0 {
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class Key, class Value>
class BSTScrapHashMap;

class BSNavmesh;
class NavMesh;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

extern BSReadWriteLock DAT_145a05fd0;   // the lock NavMeshArray::ForEachNonDeleted takes for reading

namespace {
struct FetchNavmeshPtrIntoScrapMap {
    BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> >& rNavmeshes;   // field name is a guess
};
}

class NavMeshArray {
public:
    template <class Functor>
    struct NonDeletedWrapper {
        Functor& rFunctor;
    };

    template <class Functor>
    void ForEachNonDeleted(Functor& arFunctor);

    BSTArray<BSTSmartPointer<NavMesh> > NavMeshes;
};

// NavMeshArray::NonDeletedWrapper<FetchNavmeshPtrIntoScrapMap>::operator()
BSContainer::ForEachResult FUN_140773c70(NavMeshArray::NonDeletedWrapper<FetchNavmeshPtrIntoScrapMap>* apWrapper,
                                         BSTSmartPointer<NavMesh>& aspNavmesh);

template <class Functor>
inline void NavMeshArray::ForEachNonDeleted(Functor& arFunctor)
{
    NonDeletedWrapper<Functor> wrapper = { arFunctor };
    DAT_145a05fd0.LockForRead();
    for (BSTArray<BSTSmartPointer<NavMesh> >::iterator it = NavMeshes.begin(), itEnd = NavMeshes.end(); it != itEnd; ++it) {
        if (FUN_140773c70(&wrapper, *it) != BSContainer::Continue)
            break;
    }
    DAT_145a05fd0.UnlockRead();
}

class TESObjectCELL {
public:
    NavMeshArray* GetNavMeshArray();
};

class GridDistantArray;
class GridCellArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }
struct PositionPlayerEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
};

extern TES* DAT_145aa4288;                 // the TES singleton
uint32_t FUN_1400fcf00(TES* pTES);         // TES::GetInteriorBufferSize

class Pathing {
public:
    virtual bool GetAllLoadedNavmeshes(BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> >& arRetNavMeshes);
};

// src: PC_PDB_2019 0x1407683a0
bool Pathing::GetAllLoadedNavmeshes(BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> >& arRetNavMeshes)
{
    FetchNavmeshPtrIntoScrapMap functor = { arRetNavMeshes };
    TESObjectCELL* pInterior = DAT_145aa4288->pInteriorCell;
    if (pInterior) {
        NavMeshArray* pNavMeshes = pInterior->GetNavMeshArray();
        if (pNavMeshes)
            pNavMeshes->ForEachNonDeleted(functor);
    } else {
        uint32_t uiCount = FUN_1400fcf00(DAT_145aa4288);
        for (uint32_t i = 0; i < uiCount; ++i) {
            TESObjectCELL* pCell = DAT_145aa4288->pExteriorBuffer[i];
            if (pCell) {
                NavMeshArray* pNavMeshes = pCell->GetNavMeshArray();
                if (pNavMeshes)
                    pNavMeshes->ForEachNonDeleted(functor);
            }
        }
    }
    return true;
}
}   // namespace f4m_1407683a0

// @f4 0x140768570
namespace f4m_140768570 {
// Reference-counted object: virtual release at vtable slot 0, count at +8.
struct RefCounted {
    virtual void DeleteThis(int aFree);
    long refCount;
};

// Values handed back to the caller.
struct Settings {
    float minX;
    float minY;
    float minZ;
    void* p10;
    void* p18;
    RefCounted* owner;
    uint16_t formId;
    uint8_t flags;
    uint8_t pad2b;
};

// Source block copied into the settings.
struct OriginBlock {
    float x;
    float y;
    float z;
};

struct OwnerClass {
    uint8_t pad00[0xd0];
    OriginBlock origin;
    uint8_t pad0dc[0x300 - 0xdc];
    void* p300;
};

Settings* FUN_142488da0(Settings* self);
Settings* FUN_142488fd0(Settings* self, OriginBlock* origin, RefCounted** owner);
Settings* FUN_1424891f0(Settings* self, const Settings* source);
void FUN_1424891c0(Settings* self);
bool FUN_140daf770(OwnerClass* owner, Settings* settings);
void FUN_14076c070(void* a1, OwnerClass* owner, RefCounted** out);

Settings* FUN_140768570(void* a1, Settings* settings, OwnerClass* owner)
{
    FUN_142488da0(settings);
    if (!FUN_140daf770(owner, settings)) {
        RefCounted* found = 0;
        FUN_14076c070(a1, owner, &found);
        {
            Settings built;
            FUN_1424891f0(settings, FUN_142488fd0(&built, &owner->origin, &found));
            FUN_1424891c0(&built);
        }
        RefCounted* keep = found;
        if (keep && _InterlockedDecrement(&keep->refCount) == 0)
            keep->DeleteThis(1);
    }
    return settings;
}
}   // namespace f4m_140768570

// @f4 0x140768620
namespace f4m_140768620 {
uint64_t FUN_14076c070(uint64_t, uint64_t, uint64_t);
uint64_t FUN_142488fd0(uint64_t, uint64_t, uint64_t);
class DispatchInterface140768620_52 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_140768620(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    FUN_14076c070(arg1, arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    FUN_142488fd0(arg2, arg3 + 0xd0, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value581 = outputValue1;
    if (!(value581 == 0)) {
        const uint32_t atomicValue681 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value581 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue681 != 0)) {
            const uint64_t value741 = *reinterpret_cast<const uint64_t*>(value581);
            reinterpret_cast<DispatchInterface140768620_52*>(value581)->Invoke(1);
        }
    }
    return arg2;
}
}   // namespace f4m_140768620

// @f4 0x140768690
namespace f4m_140768690 {
uint64_t FUN_14076c130(uint64_t, uint64_t, uint64_t);
uint64_t FUN_142488fd0(uint64_t, uint64_t, uint64_t);
class DispatchInterface140768690_4e {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_140768690(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    FUN_14076c130(arg1, arg4, reinterpret_cast<uintptr_t>(&outputValue1));
    FUN_142488fd0(arg2, arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value541 = outputValue1;
    if (!(value541 == 0)) {
        const uint32_t atomicValue641 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value541 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue641 != 0)) {
            const uint64_t value701 = *reinterpret_cast<const uint64_t*>(value541);
            reinterpret_cast<DispatchInterface140768690_4e*>(value541)->Invoke(1);
        }
    }
    return arg2;
}
}   // namespace f4m_140768690

// @f4 0x140768700
namespace f4m_140768700 {
class TESObjectREFR;
class TESWorldSpace;
uint8_t * FUN_140768700(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3);
class TESObjectREFR {
public:
    TESWorldSpace * GetWorldSpace() const;
};

bool FUN_14076c2b0(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *);
uint64_t FUN_142488fd0(uint8_t *, uint8_t *, uint8_t *);

inline void decref_12(int * v1, uint64_t * home_10)
{
    if (_InterlockedDecrement((long *)&*v1) == 0) {
        (*(void (**)(uint64_t *, uint64_t))*home_10)(home_10,1);
    }
}

uint8_t * FUN_140768700(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3)
{
    int *v1;
    uint8_t *v2;
    uint64_t *home_10;

    v2 = *(uint8_t **)(a3 + 0xb8);
    home_10 = (uint64_t *)0x0;
    FUN_14076c2b0(self,a2,v2,(((uint8_t *)(((TESObjectREFR *)(a3))->GetWorldSpace()))), (uint8_t *)&home_10);
    FUN_142488fd0(a1,a2, (uint8_t *)&home_10) ;
    if (home_10 != (uint64_t *)0x0) {
        v1 = (int *)(home_10 + 1);
        decref_12(v1, home_10);
    }
    return a1;
}
}   // namespace f4m_140768700

// @f4 0x1407687a0
namespace f4m_1407687a0 {
// The thread-local marker that records the active work kind.  Its address is the thread-local slot at
// .tls + 0x9c0, so the shared-symbol placeholder keeps the real address.  src: reasoned name
extern "C" __declspec(thread) int32_t DAT_146a8c9c0;

// Hashes the source into the second half of the lookup key.  src: reasoned name
extern "C" int32_t FUN_140493d80(void* key);

// Looks the key up in the container and hands back the found object.  src: reasoned name
extern "C" void FUN_14076c470(void* self, const void* key, void** result);

// Copies the source's data into the target.  src: reasoned name
extern "C" void FUN_142488fd0(void* self, void* source, void** result);

// The eight-byte lookup key: the caller's id and the hash of the source.  src: reasoned name
struct LookupKey {
    uint32_t first;   // 0x00
    uint32_t second;  // 0x04
};

// The object that supplies the first key half at 0x14.  src: reasoned name
struct KeySource {
    char pad00[0x14];
    uint32_t field14;  // 0x14
};

// A reference-counted result object: vtable first, count at 0x08.  src: reasoned name
class ResultObject {
public:
    virtual void Release(int flags);  // 0x00
    volatile long refCount;           // 0x08
};

// Looks up the keyed object, copies it into the target and drops the temporary reference.  src: reasoned name
void* Lookup_AndAssign(void* lookupOwner, void* target, void* source, KeySource* keySource)
{
    // The result slot is established first so the null value is shared with the key's zero half.
    void* result = NULL;

    int32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x47;

    LookupKey key = { keySource->field14, 0 };
    key.second = (uint32_t)FUN_140493d80(source);

    FUN_14076c470(lookupOwner, &key, &result);

    DAT_146a8c9c0 = saved;

    FUN_142488fd0(target, source, &result);

    ResultObject* object = (ResultObject*)result;
    if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
        object->Release(1);

    return target;
}
}   // namespace f4m_1407687a0

// @f4 0x140768860
namespace f4m_140768860 {
uint64_t FUN_14076c2b0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_142488fd0(uint64_t, uint64_t, uint64_t);
class DispatchInterface140768860_5e {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_140768860(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    FUN_14076c2b0(arg1, arg3, arg4, arg5, reinterpret_cast<uintptr_t>(&outputValue1));
    FUN_142488fd0(arg2, arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value701 = outputValue1;
    if (!(value701 == 0)) {
        const uint32_t atomicValue801 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value701 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue801 != 0)) {
            const uint64_t value861 = *reinterpret_cast<const uint64_t*>(value701);
            reinterpret_cast<DispatchInterface140768860_5e*>(value701)->Invoke(1);
        }
    }
    return arg2;
}
}   // namespace f4m_140768860

// @f4 0x1407688e0
namespace f4m_1407688e0 {
extern "C" void FUN_14076c3b0(void* owner, const void* keys, void** found);
extern "C" void FUN_142488fd0(void* dst, const void* keys, void** found);

// The lookup key.  src: reasoned name
struct LookupKeys
{
    uint32_t m_uField00;  // 0x00
    uint32_t m_uField04;  // 0x04
    uint32_t m_uField08;  // 0x08
};

// The reference-counted value the lookup resolves to.  src: reasoned name
struct RefObject
{
    virtual void m_vfunc00(uint32_t mode);
    virtual void m_vfunc08();

    volatile long m_uRefCount;  // 0x08
};

// src: reasoned name — builds the entry for the key and releases the lookup result.
void* FUN_1407688e0(void* owner, void* result, const LookupKeys* keys)
{
    void* found = NULL;
    FUN_14076c3b0(owner, keys, &found);
    FUN_142488fd0(result, keys, &found);

    if (found)
    {
        RefObject* value = (RefObject*)found;
        if (_InterlockedDecrement(&value->m_uRefCount) == 0)
            value->m_vfunc00(1);
    }

    return result;
}
}   // namespace f4m_1407688e0

// @f4 0x140768950
namespace f4m_140768950 {
struct Arg1;

struct Arg1
{
	char pad00[0x14];
	unsigned int u14;
};

extern unsigned __int64 DAT_145aa4288;
unsigned __int64 FUN_140776490(Arg1*);
unsigned __int64 FUN_1400fde70(unsigned __int64);
void FUN_140750a60(unsigned __int64, unsigned __int64);
unsigned __int64 FUN_140776450(Arg1*);
void FUN_140750b00(unsigned __int64, unsigned __int64, unsigned int);

void FUN_140768950(void*, Arg1* apArg1)
{
	unsigned __int64 r0 = FUN_140776490(apArg1);
	if (r0)
	{
	unsigned __int64 r1 = FUN_140776490(apArg1);
	unsigned __int64 v0 = r1;
	unsigned __int64 r2 = FUN_1400fde70(DAT_145aa4288);
	FUN_140750a60(r2, v0);
	return;
	}
	unsigned int v1 = apArg1->u14;
	unsigned __int64 r4 = FUN_140776450(apArg1);
	unsigned __int64 v2 = r4;
	unsigned __int64 r5 = FUN_1400fde70(DAT_145aa4288);
	FUN_140750b00(r5, v2, v1);
}
}   // namespace f4m_140768950

// @f4 0x1407689d0
namespace f4m_1407689d0 {
extern void* DAT_145aa4288;

void* FUN_1400fde70(void*);
void FUN_140750a60(void*, void*);

void FUN_1407689d0(void*, void* object)
{
    FUN_140750a60(FUN_1400fde70(DAT_145aa4288), object);
}
}   // namespace f4m_1407689d0

// @f4 0x140768a00
namespace f4m_140768a00 {
extern unsigned __int64 DAT_145aa4288;
unsigned __int64 FUN_1400fde70(unsigned __int64);
void FUN_140750b00(unsigned __int64, unsigned __int64, unsigned int);

void FUN_140768a00(void*, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	unsigned __int64 r0 = FUN_1400fde70(DAT_145aa4288);
	FUN_140750b00(r0, auiArg1, (unsigned int)auiArg2);
}
}   // namespace f4m_140768a00

// @f4 0x140768a40
namespace f4m_140768a40 {
extern void* DAT_145aa4288;

void* FUN_1400fde70(void*);
uint32_t FUN_140493d80(void*);
void FUN_140750b00(void*, void*, uint32_t);

void FUN_140768a40(void*, void* object, void* object2)
{
    FUN_140750b00(FUN_1400fde70(DAT_145aa4288), object, FUN_140493d80(object2));
}
}   // namespace f4m_140768a40

// @f4 0x140768a90
namespace f4m_140768a90 {
extern "C" void* FUN_14040f290(void* self);
extern "C" uint32_t FUN_140493d80(void* self);
extern "C" void* FUN_1400fde70(void* self);
extern "C" void FUN_140750b00(void* a, void* b, uint32_t c);
extern "C" void FUN_140750a60(void* a, void* b);
extern "C" void* DAT_145aa4288;

struct Cls_140768a90 {
    uint8_t unk00[0xb8];
    void* unk_b8;
    uint8_t unk_c0[0x10];
    uint8_t unk_d0;
};

extern "C" void FUN_140768a90(void* a, Cls_140768a90* self)
{
    void* rbx = self->unk_b8;
    if (rbx == nullptr) {
        void* world = FUN_14040f290(self);
        uint32_t v = FUN_140493d80(&self->unk_d0);
        void* mgr = FUN_1400fde70(DAT_145aa4288);
        FUN_140750b00(mgr, world, v);
        return;
    }
    void* mgr = FUN_1400fde70(DAT_145aa4288);
    FUN_140750a60(mgr, rbx);
}
}   // namespace f4m_140768a90

// @f4 0x140768b20
namespace f4m_140768b20 {
extern unsigned __int64 DAT_1458ceb18;
void FUN_140768b50(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_140768b20(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_140768b50(auiArg0, auiArg1, auiArg2, DAT_1458ceb18 + 8, auiArg3);
}
}   // namespace f4m_140768b20

// @f4 0x140768e70
namespace f4m_140768e70 {
struct Point3 { float x, y, z; };
struct CombatState;
struct WorldSpace;
struct HeightProvider;

struct PositionRecord
{
    uint8_t ownerData[0x10];
    Point3 position;
    uint8_t pathData[0x15c];
    float minimumDistance;
    float maximumDistance;
};

bool FUN_140768f60(CombatState* state, PositionRecord* const* source, Point3* destination);
float FUN_141b12f80();
float FUN_142936c7a(float heading); // Cosine
float FUN_142936c80(float heading); // Sine
float FUN_141b12e50(float minimum, float maximum);
WorldSpace* const* FUN_142489a50(const Point3* position);
HeightProvider* FUN_140776520(WorldSpace* world);
bool FUN_1403b4b60(HeightProvider* provider, const Point3* position, float* height);

void FUN_140768e70(CombatState* state, PositionRecord* const* source, Point3* destination)
{
    if (!FUN_140768f60(state, source, destination))
    {
        const float heading = FUN_141b12f80();
        const float distance = FUN_141b12e50((*source)->minimumDistance, (*source)->maximumDistance);
        const float xOffset = FUN_142936c7a(heading) * distance;
        const float yOffset = FUN_142936c80(heading) * distance;
        const Point3& origin = (*source)->position;
        const float x = xOffset + origin.x;
        const float y = yOffset + origin.y;
        const float z = origin.z;
        destination->x = x;
        destination->z = z;
        destination->y = y;

        HeightProvider* provider = FUN_140776520(*FUN_142489a50(&(*source)->position));
        float height;
        if (provider && FUN_1403b4b60(provider, destination, &height))
            destination->z = height;
    }
}
}   // namespace f4m_140768e70
