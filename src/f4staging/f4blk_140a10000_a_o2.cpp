// src/f4staging/f4blk_140a10000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140a1a0e0
namespace f4m_140a1a0e0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a1a0e0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a1a0e0

// @f4 0x140a1a160
namespace f4m_140a1a160 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a1a160(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a1a160

// @f4 0x140a1a1f0
namespace f4m_140a1a1f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a1a1f0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a1a1f0

// @f4 0x140a1a240
namespace f4m_140a1a240 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a1a240(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a1a240

// @f4 0x140a1a2c0
namespace f4m_140a1a2c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a1a2c0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a1a2c0

// @f4 0x140a1a2e0
namespace f4m_140a1a2e0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a1a2e0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a1a2e0

// @f4 0x140a1a350
namespace f4m_140a1a350 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140a1a350(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140a1a350

// @f4 0x140a1a390
namespace f4m_140a1a390 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t FUN_140a1a390(VisitedItem* const* const& holder)
{
    FUN_1400115b0(*holder);
    return 1;
}
}   // namespace f4m_140a1a390

// @f4 0x140a1a3c0
namespace f4m_140a1a3c0 {
struct Frame
{
    __int64 q[2];
};

extern unsigned char DAT_145aa4388[];
void FUN_140a1a800(__int64, __int64, __int64, __int64);

int FUN_140a1a3c0(__int64 a0, __int64 a1)
{
    __int64 ammo = (__int64)(*(__int64*)((char*)((__int64)(a1))));
    __int64 inner = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    uint32_t type = (uint32_t)(*(unsigned char*)((char*)((__int64)(ammo)) + 719));
    uint8_t delta = (uint8_t)((uint8_t)(type) - (uint8_t)10);
    if (delta <= (uint8_t)1)
    {
        Frame frame;
        uint32_t flagValue = (uint32_t)0;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        flagValue = (uint32_t)(*(unsigned char*)((char*)((__int64)(ammo)) + 719) != (uint32_t)10);
        *(__int64*)((char*)((__int64)&frame)) = (__int64)((__int64)(a1));
        __int64 addr = (__int64)((__int64)&frame);
        *(int*)(*(__int64*)((char*)((__int64)(inner)))) = (int)(flagValue + (uint32_t)1);
        __int64 target2 = (__int64)(*(__int64*)((char*)((__int64)(inner))));
        __int64 global = (__int64)((__int64)(*(__int64*)DAT_145aa4388));
        *(__int64*)((char*)((__int64)&frame) + 8) = (__int64)((__int64)(target2));
        FUN_140a1a800((__int64)(global), (__int64)(addr), (__int64)(ammo), (__int64)(inner));
        return 0;
    }
    return 1;
}
}   // namespace f4m_140a1a3c0

// @f4 0x140a1a440
namespace f4m_140a1a440 {
namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

class TESBoundObject;

class BGSInventoryItem {
public:
    class Stack {
    public:
        uint64_t m_ullVtable;
        uint64_t m_ullExtraData;
        Stack* m_pNext;
        uint64_t m_ullUnk18;
        uint32_t m_uiCount;
    };

    TESBoundObject* m_pObject;
    Stack* m_pStack;

    bool IsEquipped(unsigned int auiStackID) const;

    template <class Functor>
    BSContainer::ForEachResult ForEachStack(Functor arFunctor) const {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        const Stack* pStack = m_pStack;
        do {
            if (!pStack) {
                break;
            }
            eResult = arFunctor(*pStack);
            pStack = pStack->m_pNext;
        } while (eResult == BSContainer::kContinue);
        return eResult;
    }
};

struct AmmoTotal {
    uint32_t m_uiUnk00;
    uint32_t m_uiTotal;
};

struct HUDAmmoCountData {
    BGSInventoryItem* m_pEquippedItem;
    AmmoTotal* m_pTotal;
};

struct lambda_a69386e269afbc3f7e6d92f89a32be26 {
    HUDAmmoCountData* m_pData;

    // src: PC_PDB_2019 0x140a1a440
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const;
};

// src: PC_PDB_2019 0x140a1a440
BSContainer::ForEachResult lambda_a69386e269afbc3f7e6d92f89a32be26::operator()(const BGSInventoryItem& arItem) const {
    if (arItem.IsEquipped(0)) {
        HUDAmmoCountData* pData = m_pData;
        if (arItem.m_pObject == pData->m_pEquippedItem->m_pObject) {
            AmmoTotal* pTotal = pData->m_pTotal;
            arItem.ForEachStack([pTotal](const BGSInventoryItem::Stack& arStack) -> BSContainer::ForEachResult {
                pTotal->m_uiTotal += arStack.m_uiCount;
                return BSContainer::kContinue;
            });
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140a1a440

// @f4 0x140a1a4c0
namespace f4m_140a1a4c0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140a1a4c0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140a1a4c0

// @f4 0x140a1a520
namespace f4m_140a1a520 {
extern "C" unsigned __int64 DAT_145aa4388;
extern "C" void FUN_140a1a800(void* player, void* functor);

struct TESForm {
    void* vftable;
    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

struct EquippedWeapon {
    TESForm* pObject;
};

struct HUDExplosiveAmmoCounterData {
    int Type;
    unsigned int Count;
};

struct InnerFunctor {
    HUDExplosiveAmmoCounterData* data;
};

struct MidFunctor {
    InnerFunctor* inner;
};

struct CallFunctor {
    const EquippedWeapon* weapon;
    HUDExplosiveAmmoCounterData* data;
};

struct EquippedItemVisitor {
    unsigned char* formType;
    MidFunctor* functor;
};

// <lambda_2c0bdafe68678cb3d8bdd5788888d4ce>::operator()  // src: PC_PDB_2019 0x140a1a520
int FUN_140a1a520(EquippedItemVisitor* self, const EquippedWeapon* weapon)
{
    TESForm* object = weapon->pObject;
    if (object->formType == *self->formType)
    {
        InnerFunctor* inner = self->functor->inner;
        int result = 1;
        unsigned char ammoType = *(unsigned char*)((char*)weapon->pObject + 0x2cf);
        HUDExplosiveAmmoCounterData* data = inner->data;
        if ((unsigned char)(ammoType - 10) <= 1)
        {
            result = 0;
            bool isExplosive = (*(unsigned char*)((char*)object + 0x2cf) != 10);
            CallFunctor callFunctor;
            data->Type = isExplosive + 1;
            callFunctor.weapon = weapon;
            callFunctor.data = inner->data;
            FUN_140a1a800((void*)DAT_145aa4388, &callFunctor);
        }
        return result;
    }
    return 1;
}
}   // namespace f4m_140a1a520

// @f4 0x140a1a5a0
namespace f4m_140a1a5a0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a ready flag at +0x10 under its spin lock at +0x14.
struct LockedReadyOwner_14_10 {
    char unk000[0x10];
    bool ready;  // 10
    char unk011[0x3];
    BSSpinLock lock;  // 14
};

void FUN_140a1ad50(LockedReadyOwner_14_10* owner) throw();  // does the work

// src: reasoned name (one instance of a template). Unless checking is asked for and the ready flag (read under the
// lock) is clear, does the work and returns true; otherwise returns false.
bool FUN_140a1a5a0(LockedReadyOwner_14_10* owner, int32_t check)
{
    if (check) {
        bool ready;
        {
            BSAutoSpinLock locker(&owner->lock);
            ready = owner->ready;
        }
        if (!ready) {
            return false;
        }
    }
    FUN_140a1ad50(owner);
    return true;
}
}   // namespace f4m_140a1a5a0

// @f4 0x140a1a610
namespace f4m_140a1a610 {
void FUN_140a1b430(void* first, void* second, uint32_t mode);  // the mode-0 step
bool FUN_140a1b500(void* first, void* second, uint32_t mode);  // every other mode

// src: reasoned name (one instance of a template). Mode 0 runs 0x140a1b430 and succeeds; other modes go to 0x140a1b500.
bool FUN_140a1a610(void* first, void* second, uint32_t mode)
{
    if (mode == 0) {
        FUN_140a1b430(first, second, mode);
        return true;
    }
    return FUN_140a1b500(first, second, mode);
}
}   // namespace f4m_140a1a610

// @f4 0x140a1a630
namespace f4m_140a1a630 {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class TESObjectREFR;

class TESForm {
public:
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint16_t f18;
    uint8_t formType;
};

struct WeapPad64 {
    uint64_t a, b, c, d, e, f, g, h;
};

class TESObjectWEAP : public TESForm {
public:
    WeapPad64 p020;
    WeapPad64 p060;
    WeapPad64 p0a0;
    WeapPad64 p0e0;
    WeapPad64 p120;
    WeapPad64 p160;
    WeapPad64 p1a0;
    WeapPad64 p1e0;
    WeapPad64 p220;
    WeapPad64 p260;
    uint64_t p2a0;
    uint64_t p2a8;
    uint64_t p2b0;
    uint64_t p2b8;
    uint64_t p2c0;
    uint32_t p2c8;
    uint16_t p2cc;
    uint8_t p2ce;
    uint8_t weaponType;
};

struct EquippedItem {
    TESForm* pObject;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct HUDAmmoCountModel {
    int* pThrownType;
};

struct HUDThrownAmmoCountFunctor {
    HUDThrownAmmoCountFunctor(const EquippedItem& rItem, int* apThrownType)
        : pItem(&rItem), pThrownType(apThrownType) {}
    const EquippedItem* pItem;
    int* pThrownType;
};

extern TESObjectREFR* DAT_145aa4388;
void FUN_140a1a800(TESObjectREFR* apRef, const HUDThrownAmmoCountFunctor& arFunctor);

struct HUDFindThrownWeaponFunctor {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->formType != rFormType)
            return BSContainer::kContinue;
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        HUDAmmoCountModel* pModel = rpModel;
        const TESObjectWEAP* pWeap = static_cast<const TESObjectWEAP*>(arItem.pObject);
        if (pWeap->weaponType >= 10 && pWeap->weaponType <= 11) {
            eResult = BSContainer::kStop;
            *pModel->pThrownType = (static_cast<const TESObjectWEAP*>(arItem.pObject)->weaponType == 10) ? 1 : 2;
            FUN_140a1a800(DAT_145aa4388, HUDThrownAmmoCountFunctor(arItem, pModel->pThrownType));
        }
        return eResult;
    }
    const uint8_t& rFormType;
    HUDAmmoCountModel*& rpModel;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator(const T* apElement) : pElement(apElement) {}
        const T& operator*() const { return *pElement; }
        const_iterator& operator++() { ++pElement; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pElement != arOther.pElement; }
        const T* pElement;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 0x140a1a630
template <>
template <>
BSContainer::ForEachResult BSTArray<EquippedItem, BSTArrayHeapAllocator>::ForEach<HUDFindThrownWeaponFunctor>(const HUDFindThrownWeaponFunctor& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140a1a630

// @f4 0x140a1a720
namespace f4m_140a1a720 {
// addr: 0x140a1a720
// src: public symbol name, PC_PDB_2019 0x140a1a720
// BSTArray<BGSInventoryItem>::ForEach with the ammo count lambda from HUDAmmoCountModel

enum ForEachResult_140a1a720
{
    kStop_140a1a720 = 0,
    kContinue_140a1a720 = 1
};

// BGSInventoryItem::Stack, only the fields used here.
class Stack_140a1a720
{
public:
    char m_pad00[0x10];
    Stack_140a1a720* m_pNextStack;  // 0x10
    void* m_pExtra;                 // 0x18
    uint32_t m_uiCount;             // 0x20
};

class BGSInventoryItem_140a1a720
{
public:
    void* m_pObject;                 // 0x00
    Stack_140a1a720* m_pStackData;   // 0x08
};

struct AmmoCount_140a1a720
{
    uint32_t m_uiUnk00;
    uint32_t m_uiCount;   // 0x04
};

// Captures of the lambda, all by reference.
struct Captures_140a1a720
{
    void** m_ppAmmo;
    AmmoCount_140a1a720* m_pCount;
};

struct Lambda_140a1a720
{
    Captures_140a1a720* m_pCaptures;
};

struct StackCounter_140a1a720
{
    AmmoCount_140a1a720* m_pCount;
};

struct ItemArray_140a1a720
{
    BGSInventoryItem_140a1a720* m_pData;  // 0x00
    uint32_t m_uiCapacity;                // 0x08
    uint32_t m_uiPad0C;
    uint32_t m_uiSize;                    // 0x10
};

bool HasIndexedStackActivity(const void* apItem, unsigned int aiIndex);

ForEachResult_140a1a720 FUN_140a1a720(const ItemArray_140a1a720* apArray, Lambda_140a1a720& arFunctor)
{
    ForEachResult_140a1a720 eResult = kContinue_140a1a720;
    BGSInventoryItem_140a1a720* pIter = apArray->m_uiSize == 0 ? 0 : apArray->m_pData;
    BGSInventoryItem_140a1a720* pEnd = apArray->m_uiSize == 0 ? 0 : apArray->m_pData + apArray->m_uiSize;
    for (; pIter != pEnd; ++pIter)
    {
        eResult = kContinue_140a1a720;
        if (HasIndexedStackActivity(pIter, 0))
        {
            Captures_140a1a720& rCap = *arFunctor.m_pCaptures;
            if (pIter->m_pObject == *rCap.m_ppAmmo)
            {
                StackCounter_140a1a720 kCounter = { rCap.m_pCount };
                bool bContinue = true;
                for (Stack_140a1a720* pStack = pIter->m_pStackData; bContinue && pStack; pStack = pStack->m_pNextStack)
                {
                    kCounter.m_pCount->m_uiCount += pStack->m_uiCount;
                    bContinue = true;
                }
            }
        }
        if (eResult != kContinue_140a1a720)
            break;
    }
    return eResult;
}
}   // namespace f4m_140a1a720

// @f4 0x140a1a7b0
namespace f4m_140a1a7b0 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void FUN_140a1a720(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void FUN_140a1a7b0(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    FUN_140a1a720(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_140a1a7b0

// @f4 0x140a1a8c0
namespace f4m_140a1a8c0 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* FUN_140e7ace0(void* object);
void* FUN_140e7ad00(void* object);
void FUN_1400244d0(BSSpinLock* lock, const char* name);
uint32_t FUN_140a1a630(void* object, PointerPair* pair);

uint32_t FUN_140a1a8c0(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_140a1a630(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140a1a8c0

// @f4 0x140a1a970
namespace f4m_140a1a970 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140a1a970 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_140a1a630(void*, void**);

int FUN_140a1a970(Rel140a1a970* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140a1a970* obj = (Rel140a1a970*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_140a1a630(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_140a1a970

// @f4 0x140a1aa30
namespace f4m_140a1aa30 {
struct Manager140a1aa30 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a1aa30 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a1aa30* DAT_145a60558;
extern Source140a1aa30* DAT_1458cec18;
extern char DAT_145a605a0[];
Manager140a1aa30* FUN_140a12710(void* storage, void* source);
void FUN_140a1add0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a1aa30(void* item)
{
    Manager140a1aa30* manager = DAT_145a60558;
    if (manager == NULL)
    {
        manager = FUN_140a12710(DAT_145a605a0, DAT_1458cec18->data);
        DAT_145a60558 = manager;
    }
    FUN_140a1add0(manager->items, item);
}
}   // namespace f4m_140a1aa30

// @f4 0x140a1aa80
namespace f4m_140a1aa80 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a60560;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a60610;
Owner* FUN_140a12a80(Pool* pool, Part* part);
void FUN_140a1b0d0(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140a1aa80(Item* item)
{
    if (!DAT_145a60560)
        DAT_145a60560 = FUN_140a12a80(&DAT_145a60610, &DAT_1458cec18->part);
    FUN_140a1b0d0(&DAT_145a60560->part, item);
}
}   // namespace f4m_140a1aa80

// @f4 0x140a1ad50
namespace f4m_140a1ad50 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSource<Event> for an eight-byte event, seen as its fields: the held value, its
// flag and the lock guarding them.
struct ValueSourceFields8 {
    void* vtable;      // 00
    uint64_t value;    // 08
    bool present;      // 10
    char pad11[3];     // 11
    BSSpinLock lock;   // 14
};

void FUN_140a1ac80(ValueSourceFields8* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void FUN_140a1ad50(ValueSourceFields8* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    FUN_140a1ac80(source);
}
}   // namespace f4m_140a1ad50

// @f4 0x140a1add0
namespace f4m_140a1add0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a1add0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a1add0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a1add0;
class Unknown140a1add0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a1add0 {
public:
    virtual ~UnknownSink140a1add0();
    virtual int ProcessEvent(const UnknownEvent140a1add0* event, Unknown140a1add0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a1add0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a1add0*> sinks;
    BSTArray<UnknownSink140a1add0*> pendingRegisters;
    BSTArray<UnknownSink140a1add0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a1add0(const UnknownEvent140a1add0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a1add0::FUN_140a1add0(const UnknownEvent140a1add0* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a1add0
