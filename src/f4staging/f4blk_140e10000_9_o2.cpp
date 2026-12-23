// src/f4staging/f4blk_140e10000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140e19040
namespace f4m_140e19040 {
struct BSTEventSinkSpellsLearned_Event;  // BSTEventSink<SpellsLearned::Event>

// BSTArray<BSTEventSink<SpellsLearned::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellsLearned_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkSpellsLearned_EventPtrArray& array, BSTEventSinkSpellsLearned_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkSpellsLearned_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140e19040

// @f4 0x140e190a0
namespace f4m_140e190a0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140e190a0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140e190a0

// @f4 0x140e190c0
namespace f4m_140e190c0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140e190c0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140e190c0

// @f4 0x140e19160
namespace f4m_140e19160 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140E19160 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140E19160();
};

// Starts unlocked with empty lists.
LockedLists140E19160::LockedLists140E19160() : flag(false)
{
}
}   // namespace f4m_140e19160

// @f4 0x140e191d0
namespace f4m_140e191d0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140E191D0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140E191D0();
};

// Starts unlocked with empty lists.
LockedLists140E191D0::LockedLists140E191D0() : flag(false)
{
}
}   // namespace f4m_140e191d0

// @f4 0x140e19350
namespace f4m_140e19350 {
// Initialises the base object.  src: reasoned name
extern "C" void FUN_1402f7bf0(void* aSelf, void* a2);

// The value passed by value.  src: reasoned name
struct IntRef
{
    int m_iValue;
};

// The object being initialised.  src: reasoned name
struct Owner
{
    char pad000[0x10];
    int m_i10;    // 0x10
    char pad014[0x04];
    void* m_p18;  // 0x18
};

// Initialises the object.  src: reasoned name
Owner* FUN_140e19350(Owner* self, void* a2, IntRef a3)
{
    FUN_1402f7bf0(self, a2);
    self->m_i10 = a3.m_iValue;
    self->m_p18 = NULL;
    return self;
}
}   // namespace f4m_140e19350

// @f4 0x140e19380
namespace f4m_140e19380 {
// A 32-bit id passed by value.
struct Id_140e19380
{
    int32_t value;
};

struct Object_140e19380;
void FUN_1402f7bf0(Object_140e19380* object, void* a, Id_140e19380 b, void* c); // base constructor

struct Object_140e19380
{
    Object_140e19380* FUN_140e19380(void* a, Id_140e19380 b, void* c); // constructor

    uint8_t unk00[0x10];
    Id_140e19380 unk10; // 0x10
    void*   unk18; // 0x18
    void*   unk20; // 0x20
};

Object_140e19380* Object_140e19380::FUN_140e19380(void* a, Id_140e19380 b, void* c)
{
    FUN_1402f7bf0(this, a, b, c);
    unk18 = NULL;
    unk20 = c;
    unk10 = b;
    return this;
}
}   // namespace f4m_140e19380

// @f4 0x140e19480
namespace f4m_140e19480 {
struct BSTEventSinkSoulsTrapped_Event;  // BSTEventSink<SoulsTrapped::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<SoulsTrapped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSoulsTrapped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140e19480();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkSoulsTrapped_EventPtrArray::FUN_140e19480()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140e19480

// @f4 0x140e194c0
namespace f4m_140e194c0 {
struct BSTEventSinkSpellsLearned_Event;  // BSTEventSink<SpellsLearned::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<SpellsLearned::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellsLearned_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140e194c0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkSpellsLearned_EventPtrArray::FUN_140e194c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140e194c0

// @f4 0x140e19580
namespace f4m_140e19580 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140e19580(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140e19580

// @f4 0x140e19620
namespace f4m_140e19620 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140e19620(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140e19620

// @f4 0x140e198b0
namespace f4m_140e198b0 {
// Test whether the owner's link passes the target filter, caching the answer on the owner.
bool FUN_14007ba40(void* first, void* second);

struct FilterTarget {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* link;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint32_t unk80;
    uint32_t reservedBits : 8;
    uint32_t enabled : 1;
    uint32_t otherBits : 23;
};

struct LinkOwner {
    void* entry;
    uint8_t cachedResult;
};

int FUN_140e198b0(LinkOwner* owner, FilterTarget** target)
{
    FilterTarget* p = *target;
    int result = (p && ((bool)p->enabled) && FUN_14007ba40(owner->entry, p->link)) ? 0 : 1;
    uint8_t answer = (uint8_t)result;
    owner->cachedResult = answer;
    return answer != 0;
}
}   // namespace f4m_140e198b0

// @f4 0x140e19900
namespace f4m_140e19900 {
// addr: 0x140e19900
// src: PC_PDB_2019 0x140e19900
// src: public symbol name, PC_PDB_2019 0x140e19900

// scatter table entry keyed by reference alias
struct AliasEntry_140e19900
{
    void* pKey;
    void* pValue;
    AliasEntry_140e19900* pNext;
};

extern AliasEntry_140e19900* DAT_1437141e8;
extern unsigned int DAT_1437141cc;
extern AliasEntry_140e19900* DAT_1437141d8;

// alias spell list lookup
void* FUN_140e1add0(void* apAlias);

// BSTArray<SpellItem*>::ForEach<CastPermanentMagicFunctor>
void FUN_140e17f10(void* apSpells, void* apFunctor);

// alias to spell list map
struct AliasSpellMap_140e19900
{
    static AliasEntry_140e19900* Find(void* apKey)
    {
        AliasEntry_140e19900* pTable = DAT_1437141e8;
        if (!pTable)
            return 0;
        AliasEntry_140e19900* pEntry = &pTable[(unsigned int)((unsigned long long)apKey >> 3) & (unsigned long long)(DAT_1437141cc - 1)];
        if (!pEntry || !pEntry->pNext)
            return 0;
        AliasEntry_140e19900* pSentinel = DAT_1437141d8;
        while (pEntry && pEntry->pKey != apKey)
        {
            pEntry = pEntry->pNext;
            if (!pEntry)
                break;
            if (pEntry == pSentinel)
                pEntry = 0;
        }
        return pEntry;
    }
};

// CastAliasSpellVisitor
struct CastAliasSpellVisitor_140e19900
{
    void* pActor;
    void* pFunctor;

    // operator()
    int FUN_140e19900(void* arRefAlias);
};

int CastAliasSpellVisitor_140e19900::FUN_140e19900(void* arRefAlias)
{
    AliasEntry_140e19900* pEntry = AliasSpellMap_140e19900::Find(arRefAlias);
    if (pEntry && pEntry->pValue)
    {
        FUN_140e17f10(FUN_140e1add0(arRefAlias), pFunctor);
    }
    return 1;
}
}   // namespace f4m_140e19900

// @f4 0x140e19990
namespace f4m_140e19990 {
class DispatchInterface140e19990_30 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t, uint32_t, uint64_t, uint8_t) = 0;
};

bool FUN_140e19990(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value171 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint8_t value241 = *reinterpret_cast<const uint8_t*>(arg1 + 0x9);
        const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult481 = reinterpret_cast<DispatchInterface140e19990_30*>(arg2)->Invoke(value291, static_cast<uint32_t>(value241), 0, value171, 0);
        *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(callResult481);
    }
    const uint8_t value571 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
    return value571 == static_cast<uint8_t>(0);
}
}   // namespace f4m_140e19990

// @f4 0x140e199e0
namespace f4m_140e199e0 {
// addr: 0x140e199e0
// src: Fallout 4 PC_PDB_2019 0x140e199e0 (anonymous namespace CheckSummonedActorEffect::operator())

struct EffectSetting_140e199e0 {
    char pad00[0xd0];
    int32_t archetype;
};

struct BSPointerHandle_140e199e0 {
    uint32_t m_handle;
};

extern BSPointerHandle_140e199e0 DAT_1438cce04;

struct ActiveEffect_140e199e0 {
    char pad00[0xb0];
    BSPointerHandle_140e199e0 hCaster;
};

struct BSHandleRefObject_140e199e0 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct Actor_140e199e0 {
    char pad00[0x20];
    BSHandleRefObject_140e199e0 handleRef;
};

template <class T>
struct NiPointer_140e199e0 {
    T* m_pObject;

    NiPointer_140e199e0() throw() : m_pObject(0) {}
    ~NiPointer_140e199e0() throw() {
        if (m_pObject) {
            BSHandleRefObject_140e199e0* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct BSTSmartPointer_140e199e0 {
    ActiveEffect_140e199e0* m_pObject;
};


// ActiveEffect::QEffectSetting
EffectSetting_140e199e0* FUN_140c4eb80(ActiveEffect_140e199e0* effect) throw();
// EffectArchetypes::GetAssociatedFormType
int FUN_14006c410(int32_t archetype) throw();
// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool FUN_140023740(BSPointerHandle_140e199e0& handle, Actor_140e199e0*& out) throw();
// ActiveEffect::Dispel
void FUN_140c4ede0(ActiveEffect_140e199e0* effect, bool force) throw();

enum ForEachResult_140e199e0 {
    kContinue_140e199e0,
    kStop_140e199e0
};

struct CheckSummonedActorEffect_140e199e0 {
    ActiveEffect_140e199e0* pFoundEffect;
    Actor_140e199e0* pSummonedActor;
    bool bDispel;

    ForEachResult_140e199e0 operator()(const BSTSmartPointer_140e199e0& arspEffect) throw();
};

ForEachResult_140e199e0 CheckSummonedActorEffect_140e199e0::operator()(const BSTSmartPointer_140e199e0& arspEffect) throw()
{
    if (arspEffect.m_pObject && FUN_14006c410(FUN_140c4eb80(arspEffect.m_pObject)->archetype) == 0x2d) {
        BSPointerHandle_140e199e0 hsummonedActor = arspEffect.m_pObject ? BSPointerHandle_140e199e0(arspEffect.m_pObject->hCaster) : BSPointerHandle_140e199e0(DAT_1438cce04);
        Actor_140e199e0* pActor = 0;
        FUN_140023740(hsummonedActor, pActor);
        NiPointer_140e199e0<Actor_140e199e0> psummonedActor;
        psummonedActor.m_pObject = pActor;
        if (psummonedActor.m_pObject == pSummonedActor) {
            if (bDispel) {
                FUN_140c4ede0(arspEffect.m_pObject, true);
            }
            pFoundEffect = arspEffect.m_pObject;
        }
    }
    return static_cast<ForEachResult_140e199e0>(pFoundEffect == 0);
}
}   // namespace f4m_140e199e0

// @f4 0x140e19ac0
namespace f4m_140e19ac0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class BGSRefAlias;
class MagicItem;
class ActiveEffect;
class Actor;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

extern const BSPointerHandle<Actor> DAT_1438cce04;    // the invalid actor handle

// src: PC_PDB_2019 (MagicTarget::Dispel)
class MagicTarget
{
public:
    bool Dispel(const MagicItem* apSpell, BSPointerHandle<Actor> aCaster, ActiveEffect* apEffect);
};

// src: PC_PDB_2019 (Actor; its MagicTarget base sits at 0x110)
class Actor
{
public:
    char cBase[0x110];
    MagicTarget kMagicTarget;
};

template <class T>
struct SpellList
{
    T* pData;
    unsigned int uiCapacity;
    unsigned int uiPad0C;
    unsigned int uiSize;
};

SpellList<MagicItem*>* FUN_140e1add0(const BGSRefAlias& arRefAlias);   // the spells an alias adds

// The scatter table behind BSTHashMap.  src: modding community (layout)
template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;
        Value value;
        Entry* pNext;
    };

    unsigned long long uiHashPolicy;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiFreeIndex;
    Entry* pSentinel;
    unsigned long long uiAllocatorPad;
    Entry* pEntries;

    Entry* Find(const Key& aKey) const
    {
        Entry* pFound = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[(unsigned int)((unsigned long long)aKey >> 3) & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }
};

struct AliasSpellData;
extern BSTHashMap<const BGSRefAlias*, AliasSpellData*> DAT_1437141c0;   // spells added by each alias

namespace
{
    class DispelAliasSpellVisitor
    {
    public:
        virtual ~DispelAliasSpellVisitor();
        virtual BSContainer::ForEachResult operator()(const BGSRefAlias& arRefAlias);

        Actor* pActor;
    };

    // Removes the spells an alias gave the actor.
    // src: PC_PDB_2019 0x140e19ac0
    BSContainer::ForEachResult DispelAliasSpellVisitor::operator()(const BGSRefAlias& arRefAlias)
    {
        const BGSRefAlias* pAlias = &arRefAlias;
        BSTHashMap<const BGSRefAlias*, AliasSpellData*>::Entry* pEntry = DAT_1437141c0.Find(pAlias);
        if (pEntry && pEntry->value && pActor)
        {
            const unsigned int uiCount = FUN_140e1add0(arRefAlias)->uiSize;
            for (unsigned int i = 0; i < uiCount; ++i)
            {
                pActor->kMagicTarget.Dispel(FUN_140e1add0(arRefAlias)->pData[i], DAT_1438cce04, 0);
            }
        }
        return BSContainer::Continue;
    }
}
}   // namespace f4m_140e19ac0

// @f4 0x140e19be0
namespace f4m_140e19be0 {
struct Object;
struct Type1_10;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
	unsigned __int64 u18;
};

struct Member110_Type1_10
{
	char data[0x8];
};

struct Type1_10
{
	char pad00[0x110];
	Member110_Type1_10 k110;
};

void FUN_140c6b580(void*, unsigned __int64, unsigned __int64, unsigned int, unsigned char);

unsigned int FUN_140e19be0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140c6b580(&apThis->p10->k110, auiArg1, apThis->u18, 0, 1);
	return 1;
}
}   // namespace f4m_140e19be0

// @f4 0x140e19c10
namespace f4m_140e19c10 {
// Smart-pointer-like handle to the node's key object.
struct KeyPtr {
    void* p;
    operator void*() const { return p; }
};

struct Node {
    char pad[0x18];
    KeyPtr key;     // 0x18
};

struct Item {
    void* context;  // 0x00
    Node* node;     // 0x08
};

// Functor passed to the search; sets *flag when something is found.
struct FlagRef {
    FlagRef(bool* f) : flag(f) {}
    bool* flag;
};

extern void* FUN_14008a430(void* key);
extern void FUN_140e18460(void* context, void* key, void* other, const FlagRef& ref);
extern void FUN_140c6b2c0(void* a, void* b, uint32_t c);

struct Closure {
    void* target;
    bool enable;

    int FUN_140e19c10(Item* item);
};

int Closure::FUN_140e19c10(Item* item)
{
    bool found = false;
    void* other = FUN_14008a430(item->node->key);
    void* key = item->node->key;
    FUN_140e18460(item->context, key, other, FlagRef(&found));
    if (found)
        FUN_140c6b2c0(target, item->context, enable);
    return 1;
}
}   // namespace f4m_140e19c10

// @f4 0x140e19cb0
namespace f4m_140e19cb0 {
// One node of a hash table chain as seen by the lookup helpers: the key
// compared here lives at offset zero.
struct HashLookupResult {
    void* key;
};

void FUN_140e18e30(HashLookupResult* entry, HashLookupResult* query);

// Compares the keys of two lookup results. When they agree, the query result
// is completed from the other entry; a mismatch leaves the query untouched.
int FUN_140e19cb0(HashLookupResult* query, HashLookupResult* entry)
{
    if (entry->key == query->key)
    {
        FUN_140e18e30(entry, query);
        return 0;
    }
    return 1;
}
}   // namespace f4m_140e19cb0

// @f4 0x140e19ce0
namespace f4m_140e19ce0 {
struct TESForm;
struct OwnerForm;
OwnerForm* FUN_14008a430(TESForm* form);

struct FormItem {
    uint8_t unk00[0x18];
    TESForm* form;
    uint32_t unk20;
    uint16_t flags;
};

struct OwnedFormFinder {
    bool FUN_140e19ce0(FormItem* item);

    uint64_t unk00;
    OwnerForm* owner;
    uint32_t flag;
    uint32_t unk14;
    TESForm* found;
};

// Remembers item's form when it belongs to the owner and has the flag; continues while nothing is found.
bool OwnedFormFinder::FUN_140e19ce0(FormItem* item) {
    OwnerForm* expected = owner;
    if (FUN_14008a430(item->form) == expected && (item->flags & (1 << flag))) {
        found = item->form;
    }
    return found == 0;
}
}   // namespace f4m_140e19ce0

// @f4 0x140e19d40
namespace f4m_140e19d40 {
struct FUN_140e19d40_Object {
    void* first;
    char unknown8[0x10];
    void* pending;

    bool FUN_140e19d40(FUN_140e19d40_Object* other);
};

void FUN_140e18ea0(FUN_140e19d40_Object* other, FUN_140e19d40_Object* owner);

// Lets the other object merge when it shares the first pointer, then reports whether nothing is pending.
bool FUN_140e19d40_Object::FUN_140e19d40(FUN_140e19d40_Object* other)
{
    if (other->first == first) {
        FUN_140e18ea0(other, this);
    }
    return pending == 0;
}
}   // namespace f4m_140e19d40

// @f4 0x140e19d70
namespace f4m_140e19d70 {
extern "C" void* FUN_14008a430(void* self);

struct Cls_140e19d70 {
    uint8_t unk00[8];
    void* f08;
    uint32_t f10;
    uint8_t unk14[4];
    void* f18;
    void* (*f20)(Cls_140e19d70*, void*);
};

struct Cls_140e19d70_arg {
    uint8_t unk00[0x18];
    void* f18;
    uint8_t unk20[4];
    uint16_t f24;
};

extern "C" bool FUN_140e19d70(Cls_140e19d70* self, Cls_140e19d70_arg* arg)
{
    void* rbx = self->f08;
    void* rax = FUN_14008a430(arg->f18);
    if (rax == rbx) {
        uint32_t r8d = self->f10;
        uint16_t eax = arg->f24;
        if ((eax & (1U << r8d)) != 0) {
            void* result = self->f20(self, arg);
            self->f18 = result;
        }
    }
    return self->f18 == nullptr;
}
}   // namespace f4m_140e19d70

// @f4 0x140e19dd0
namespace f4m_140e19dd0 {
struct FUN_140e19dd0_Item;

struct FUN_140e19dd0_Visitor {
    uint8_t base[8];
    FUN_140e19dd0_Item* target;
    bool found;
};

// Visitor callback: records whether the item is the target and asks to continue while it has not been found.
int FUN_140e19dd0(FUN_140e19dd0_Visitor* visitor, FUN_140e19dd0_Item* item)
{
    bool found = item == visitor->target;
    visitor->found = found;
    return !found;
}
}   // namespace f4m_140e19dd0

// @f4 0x140e19df0
namespace f4m_140e19df0 {
extern "C" {
    void FUN_140c63910(void* param_rcx, uint8_t param_rdx);
}

struct TargetObject {
    uint8_t unk00;
};

uint8_t FUN_140e19df0(TargetObject* self, void* value) {
    if (value != nullptr) {
        FUN_140c63910(value, self->unk00);
    }

    return 1;
}
}   // namespace f4m_140e19df0

// @f4 0x140e19e10
namespace f4m_140e19e10 {
struct SlotOwner_140e19e10;

struct SlotOwner_140e19e10_Base_140e19e10 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual int  unkb0();
};

struct SlotOwner_140e19e10_Target_140e19e10 {
    uint8_t unk00[0x28];
    void*   unk28;
    int     unk30;
};

struct SlotState_140e19e10 {
    void*   unk00;
    uint8_t flagA;
    uint8_t flagB;
    uint8_t dirtyMask;
};

bool FUN_140e19e10(SlotState_140e19e10* state, SlotOwner_140e19e10_Target_140e19e10* target)
{
    if (target != 0) {
        SlotOwner_140e19e10_Base_140e19e10* owner = (SlotOwner_140e19e10_Base_140e19e10*)target;
        int index = owner->unkb0();

        void* targetSlot = target->unk28;
        if (targetSlot != 0) {
            if (state->flagA == 0 || target->unk30 != 3) {
                void* current = state->unk00;
                if (current == 0 || targetSlot == current) {
                    state->dirtyMask |= (uint8_t)(1 << index);
                }
            }
        }
    }

    if (state->flagB == 0 && state->dirtyMask != 0)
        return false;
    return true;
}
}   // namespace f4m_140e19e10

// @f4 0x140e19e90
namespace f4m_140e19e90 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void* FUN_14008a430(void*, Object*);
void FUN_140e18390(void*, void*, void*, void*);

int FUN_140e19e90(void* apThis, Object* arItem)
{
    __int64 tmp;
    auto t1 = arItem->m8->m18;
    FUN_140e18390(arItem->m0, arItem->m8->m18, (FUN_14008a430(t1, arItem)), &tmp);
    return 1;
}
}   // namespace f4m_140e19e90

// @f4 0x140e19ed0
namespace f4m_140e19ed0 {
extern "C" {
    void FUN_140c54400(void* param_rcx, void* param_rdx);
}

struct TargetObject {
    void* unk00;
};

uint8_t FUN_140e19ed0(TargetObject* self, void* value) {
    if (value != nullptr) {
        FUN_140c54400(value, self->unk00);
    }

    return 1;
}
}   // namespace f4m_140e19ed0

// @f4 0x140e19ef0
namespace f4m_140e19ef0 {
// Stand-in declarations for the types this function needs; include/ does not define them yet.

namespace BSContainer
{
enum ForEachResult
{
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

class Actor;
class MagicItem;
class EffectSetting;

// src: PC_PDB_2019 (MagicItemTraversalFunctor)
class MagicItemTraversalFunctor
{
public:
    MagicItemTraversalFunctor() : uiIndex(0), uiCount(0) {}

    virtual BSContainer::ForEachResult operator()(class EffectItem* apEffect) = 0;

    unsigned int uiIndex;   // 0x08
    unsigned int uiCount;   // 0x0c
};

// src: PC_PDB_2019 (MagicItem), the member this function uses
class MagicItem
{
public:
    void Traverse(MagicItemTraversalFunctor& arFunctor) const;
};

// src: PC_PDB_2019 (EffectSetting), the field this function uses
class EffectSetting
{
public:
    unsigned char pad000[0x148];
    MagicItem* pEquipAbility;   // 0x148
};

// src: PC_PDB_2019 (EffectItem)
class EffectItem
{
public:
    unsigned char data[0x10];        // 0x00: EffectItemData
    EffectSetting* pEffectSetting;   // 0x10
    float fRawCost;                  // 0x18
};

// src: PC_PDB_2019 (MagicCaster), the member this function uses
class MagicCaster
{
public:
    void CastAbility(MagicItem* apAbility, bool abSkipConditions);
};

namespace MagicSystem
{
enum CastingSource
{
    CS_LEFT_HAND = 0,
    CS_RIGHT_HAND = 1,
    CS_OTHER = 2,
    CS_INSTANT = 3
};
}

// src: PC_PDB_2019 (Actor), up to the virtual this function uses
class Actor
{
public:
    virtual void Unused000();
    virtual void Unused001();
    virtual void Unused002();
    virtual void Unused003();
    virtual void Unused004();
    virtual void Unused005();
    virtual void Unused006();
    virtual void Unused007();
    virtual void Unused008();
    virtual void Unused009();
    virtual void Unused00a();
    virtual void Unused00b();
    virtual void Unused00c();
    virtual void Unused00d();
    virtual void Unused00e();
    virtual void Unused00f();
    virtual void Unused010();
    virtual void Unused011();
    virtual void Unused012();
    virtual void Unused013();
    virtual void Unused014();
    virtual void Unused015();
    virtual void Unused016();
    virtual void Unused017();
    virtual void Unused018();
    virtual void Unused019();
    virtual void Unused01a();
    virtual void Unused01b();
    virtual void Unused01c();
    virtual void Unused01d();
    virtual void Unused01e();
    virtual void Unused01f();
    virtual void Unused020();
    virtual void Unused021();
    virtual void Unused022();
    virtual void Unused023();
    virtual void Unused024();
    virtual void Unused025();
    virtual void Unused026();
    virtual void Unused027();
    virtual void Unused028();
    virtual void Unused029();
    virtual void Unused02a();
    virtual void Unused02b();
    virtual void Unused02c();
    virtual void Unused02d();
    virtual void Unused02e();
    virtual void Unused02f();
    virtual void Unused030();
    virtual void Unused031();
    virtual void Unused032();
    virtual void Unused033();
    virtual void Unused034();
    virtual void Unused035();
    virtual void Unused036();
    virtual void Unused037();
    virtual void Unused038();
    virtual void Unused039();
    virtual void Unused03a();
    virtual void Unused03b();
    virtual void Unused03c();
    virtual void Unused03d();
    virtual void Unused03e();
    virtual void Unused03f();
    virtual void Unused040();
    virtual void Unused041();
    virtual void Unused042();
    virtual void Unused043();
    virtual void Unused044();
    virtual void Unused045();
    virtual void Unused046();
    virtual void Unused047();
    virtual void Unused048();
    virtual void Unused049();
    virtual void Unused04a();
    virtual void Unused04b();
    virtual void Unused04c();
    virtual void Unused04d();
    virtual void Unused04e();
    virtual void Unused04f();
    virtual void Unused050();
    virtual void Unused051();
    virtual void Unused052();
    virtual void Unused053();
    virtual void Unused054();
    virtual void Unused055();
    virtual void Unused056();
    virtual void Unused057();
    virtual void Unused058();
    virtual void Unused059();
    virtual void Unused05a();
    virtual void Unused05b();
    virtual void Unused05c();
    virtual void Unused05d();
    virtual void Unused05e();
    virtual void Unused05f();
    virtual void Unused060();
    virtual void Unused061();
    virtual void Unused062();
    virtual void Unused063();
    virtual void Unused064();
    virtual void Unused065();
    virtual void Unused066();
    virtual void Unused067();
    virtual void Unused068();
    virtual void Unused069();
    virtual void Unused06a();
    virtual void Unused06b();
    virtual void Unused06c();
    virtual void Unused06d();
    virtual void Unused06e();
    virtual void Unused06f();
    virtual void Unused070();
    virtual void Unused071();
    virtual void Unused072();
    virtual void Unused073();
    virtual void Unused074();
    virtual void Unused075();
    virtual void Unused076();
    virtual void Unused077();
    virtual void Unused078();
    virtual void Unused079();
    virtual void Unused07a();
    virtual void Unused07b();
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource aeSource);   // 0x3e0
};

namespace
{
// Dispels the first active effect of an ability on an actor.
class DispelFirstOnlyFunctor : public MagicItemTraversalFunctor
{
public:
    DispelFirstOnlyFunctor(Actor* apActor, MagicItem* apAbility) : pActor(apActor), pAbility(apAbility) {}
    virtual BSContainer::ForEachResult operator()(EffectItem* apEffect);

    Actor* pActor;          // 0x10
    MagicItem* pAbility;    // 0x18
};

// Starts or stops the equip abilities of an item's effects on an actor.
class StopStartEquipabilityFunctor : public MagicItemTraversalFunctor
{
public:
    virtual BSContainer::ForEachResult operator()(EffectItem* apEffect);

    Actor* pActor;   // 0x10
    bool bStart;     // 0x18
};

// src: PC_PDB_2019 0x140e19ef0 (Game/AI/Actor_Magic.cpp)
BSContainer::ForEachResult StopStartEquipabilityFunctor::operator()(EffectItem* apEffect)
{
    if (apEffect->pEffectSetting->pEquipAbility)
    {
        if (bStart)
        {
            MagicCaster* pCaster = pActor->GetMagicCaster(MagicSystem::CS_INSTANT);
            pCaster->CastAbility(apEffect->pEffectSetting->pEquipAbility, false);
        }
        else
        {
            MagicItem* pAbility = apEffect->pEffectSetting->pEquipAbility;
            DispelFirstOnlyFunctor functor(pActor, pAbility);
            pAbility->Traverse(functor);
        }
    }
    return BSContainer::FOR_EACH_CONTINUE;
}
}
}   // namespace f4m_140e19ef0

// @f4 0x140e19f80
namespace f4m_140e19f80 {
class TBO_InstanceData;
struct ExtraDataList {
  TBO_InstanceData* GetInstanceData() const;
};

extern void FUN_140e18530(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_140e19f80(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;
  uint64_t buffer10;
  ExtraDataList* list = (ExtraDataList*)*(uint64_t *)(argument2[1] + 0x18);

  value1 = (uint64_t)list->GetInstanceData();
  FUN_140e18530((uint64_t)(*argument2), (uint64_t)(*(uint64_t *)(argument2[1] + 0x18)), (uint64_t)(value1), (uint64_t)(&buffer10));
  return 1;
}
}   // namespace f4m_140e19f80

// @f4 0x140e19fc0
namespace f4m_140e19fc0 {
class DispatchInterface140e19fc0_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint8_t FUN_140e19fc0(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const float value1 = *reinterpret_cast<const float*>(arg1);
    reinterpret_cast<DispatchInterface140e19fc0_13*>(arg2)->Invoke(value1);
    return 1;
}
}   // namespace f4m_140e19fc0

// @f4 0x140e19fe0
namespace f4m_140e19fe0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIAliasFunctor@TESObjectREFRDef@@)
namespace TESObjectREFRDef {
    class IAliasFunctor {
    public:
        virtual ~IAliasFunctor() {}
    };
}

// src: RTTI (.?AVCastAliasSpellVisitor@?A0x90e80477@@; in an anonymous namespace in the original)
class CastAliasSpellVisitor : public TESObjectREFRDef::IAliasFunctor {
public:
    virtual ~CastAliasSpellVisitor() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of CastAliasSpellVisitor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* CastAliasSpellVisitor::ScalarDeletingDestructor(unsigned int flags)
{
    this->CastAliasSpellVisitor::~CastAliasSpellVisitor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140e19fe0
