// src/f4staging/f4blk_141050000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141052050
namespace f4m_141052050 {
struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned int u38;
};

struct Source
{
	char pad00[0x38];
	unsigned int u38;
};

void FUN_14104da80(Object* apThis, Source* apOther);
extern void* DAT_142d5c4e8[];

Object* FUN_141052050(Object* apThis, Source* apOther)
{
	FUN_14104da80(apThis, apOther);
	apThis->pVtable = DAT_142d5c4e8;
	apThis->u38 = apOther->u38;
	return apThis;
}
}   // namespace f4m_141052050

// @f4 0x141052090
namespace f4m_141052090 {
// CombatInventoryItemShield default constructor (src: RTTI)

extern long DAT_145c08e70;  // live NiRefObject count

class NiRefObject;
class TESObjectREFR;

// Sets up the owner/caster reference pair at the start of a combat inventory item.
void* FUN_1402f7b50(void* a_pair, TESObjectREFR* a_owner, NiRefObject* a_caster) throw();

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    long refCount;  // 08
};

struct CombatItemOwner_141052090
{
    CombatItemOwner_141052090() { FUN_1402f7b50(this, 0, 0); }

    TESObjectREFR* owner;  // 00
    NiRefObject* caster;   // 08
};

struct CombatItemTarget_141052090
{
    CombatItemTarget_141052090() : count(0), target(0) {}

    unsigned int slot;   // 00
    unsigned int count;  // 04
    void* target;        // 08
};

class CombatInventoryItem : public NiRefObject
{
public:
    CombatInventoryItem() { unk30 = 0; }
    virtual ~CombatInventoryItem();

    CombatItemOwner_141052090 itemOwner;  // 10
    CombatItemTarget_141052090 target;    // 20
    unsigned int unk30;         // 30
    unsigned int unk34;         // 34
};

class CombatInventoryItemShield : public CombatInventoryItem
{
public:
    CombatInventoryItemShield();
    virtual ~CombatInventoryItemShield();
};

CombatInventoryItemShield::CombatInventoryItemShield()
{
}
}   // namespace f4m_141052090

// @f4 0x1410520f0
namespace f4m_1410520f0 {
// The three base-class vtables this constructor re-tags.  src: RTTI
extern "C" char DAT_142d5c0f8[];   // ??_7CombatInventoryItemComposite@@6B@
extern "C" char DAT_142d5c278[];   // ??_7CombatInventoryItemRanged@@6B@
extern "C" char DAT_142d5c348[];   // ??_7CombatInventoryItemThrown@@6B@

// The base constructor this chains to.  src: reasoned name
extern "C" void FUN_14104da80(void* self, const void* pSrc);

// Builds a thrown item from another combat inventory item.  src: reasoned name
void* FUN_1410520f0(void* self, const void* pSrc)
{
    FUN_14104da80(self, pSrc);

    *(void**)self = DAT_142d5c0f8;
    *(void**)((char*)self + 0x38) = *(void**)((char*)pSrc + 0x38);
    *(void**)self = DAT_142d5c278;
    *(void**)((char*)self + 0x40) = *(void**)((char*)pSrc + 0x40);
    *(uint32_t*)((char*)self + 0x48) = *(uint32_t*)((char*)pSrc + 0x48);
    *(void**)self = DAT_142d5c348;

    return self;
}
}   // namespace f4m_1410520f0

// @f4 0x141052150
namespace f4m_141052150 {
// addr: 0x141052150
// src: RTTI CombatInventoryItemThrown, PC_PDB_2019 0x141052150
// CombatInventoryItemThrown::CombatInventoryItemThrown()

extern volatile long DAT_145c08e70; // NiRefObject::ms_uiObjects
extern void* DAT_142c4cc38[];       // NiRefObject vftable
extern void* DAT_142d5c048[];       // CombatInventoryItem vftable
extern void* DAT_142d5c348[];       // CombatInventoryItemThrown vftable

class TESForm_141052150;
class TBO_InstanceData_141052150;

struct BGSObjectInstance_141052150;

// BGSObjectInstance::BGSObjectInstance(TESForm*, TBO_InstanceData*)
extern void FUN_1402f7b50(BGSObjectInstance_141052150* self, TESForm_141052150* apObject, TBO_InstanceData_141052150* apInstanceData);

struct BGSObjectInstance_141052150
{
    __forceinline BGSObjectInstance_141052150(TESForm_141052150* apObject, TBO_InstanceData_141052150* apInstanceData) { FUN_1402f7b50(this, apObject, apInstanceData); }
    TESForm_141052150* pObject;
    TBO_InstanceData_141052150* pInstanceData;
};

struct ZeroInt_141052150
{
    __forceinline ZeroInt_141052150() : v(0) {}
    int v;
};

struct ZeroPtr_141052150
{
    __forceinline ZeroPtr_141052150() : p(0) {}
    void* p;
};

struct NiRefObject_141052150
{
    __forceinline NiRefObject_141052150(void** apVtbl) : vftable(DAT_142c4cc38), m_uiRefCount(0)
    {
        _InterlockedIncrement(&DAT_145c08e70);
        vftable = apVtbl;
    }
    void** vftable;                      // 0x00
    unsigned int m_uiRefCount;           // 0x08
};

struct CombatInventoryItem_141052150 : NiRefObject_141052150
{
    __forceinline CombatInventoryItem_141052150() : NiRefObject_141052150(DAT_142d5c048), kItem(0, 0) {}
    BGSObjectInstance_141052150 kItem;   // 0x10
    float fValue;                        // 0x20
    ZeroInt_141052150 iSlot;             // 0x24
    ZeroPtr_141052150 pSource;           // 0x28
    ZeroInt_141052150 iCount;            // 0x30
    int pad34;
    void* pad38;
    ZeroPtr_141052150 pTarget;           // 0x40
    void* pad48;
};

struct CombatInventoryItemThrown_141052150 : CombatInventoryItem_141052150
{
    CombatInventoryItemThrown_141052150();
};

CombatInventoryItemThrown_141052150::CombatInventoryItemThrown_141052150()
{
    vftable = DAT_142d5c348;
}
}   // namespace f4m_141052150

// @f4 0x1410521c0
namespace f4m_1410521c0 {
struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned int u38;
};

struct Source
{
	char pad00[0x38];
	unsigned int u38;
};

void FUN_14104da80(Object* apThis, Source* apOther);
extern void* DAT_142d5c698[];

Object* FUN_1410521c0(Object* apThis, Source* apOther)
{
	FUN_14104da80(apThis, apOther);
	apThis->pVtable = DAT_142d5c698;
	apThis->u38 = apOther->u38;
	return apThis;
}
}   // namespace f4m_1410521c0

// @f4 0x141052200
namespace f4m_141052200 {
// CombatInventoryItemTorch default constructor (src: RTTI)

extern long DAT_145c08e70;  // live NiRefObject count

class NiRefObject;
class TESObjectREFR;

// Sets up the owner/caster reference pair at the start of a combat inventory item.
void* FUN_1402f7b50(void* a_pair, TESObjectREFR* a_owner, NiRefObject* a_caster) throw();

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    long refCount;  // 08
};

struct CombatItemOwner_141052200
{
    CombatItemOwner_141052200() { FUN_1402f7b50(this, 0, 0); }

    TESObjectREFR* owner;  // 00
    NiRefObject* caster;   // 08
};

struct CombatItemTarget_141052200
{
    CombatItemTarget_141052200() : count(0), target(0) {}

    unsigned int slot;   // 00
    unsigned int count;  // 04
    void* target;        // 08
};

class CombatInventoryItem : public NiRefObject
{
public:
    CombatInventoryItem() { unk30 = 0; }
    virtual ~CombatInventoryItem();

    CombatItemOwner_141052200 itemOwner;  // 10
    CombatItemTarget_141052200 target;    // 20
    unsigned int unk30;         // 30
    unsigned int unk34;         // 34
};

class CombatInventoryItemTorch : public CombatInventoryItem
{
public:
    CombatInventoryItemTorch();
    virtual ~CombatInventoryItemTorch();
};

CombatInventoryItemTorch::CombatInventoryItemTorch()
{
}
}   // namespace f4m_141052200

// @f4 0x141052440
namespace f4m_141052440 {
struct RefCounted
{
    virtual ~RefCounted();
    long refCount;
};

struct Owner
{
    uint8_t unknown000[0x18];
    RefCounted* refCounted;
};

void FUN_14108a530(Owner* object);

void FUN_141052440(Owner* object)
{
    RefCounted* target = object->refCounted;
    if (target != NULL && _InterlockedDecrement(&target->refCount) == 0)
        delete target;
    FUN_14108a530(object);
}
}   // namespace f4m_141052440

// @f4 0x141052470
namespace f4m_141052470 {
// FUN_141052470: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_141052470 {
public:
    virtual ~Shared_141052470();

    volatile long refCount;  // 08
};

struct Object_141052470 {
    void FUN_14108a530();  // the base destructor
    void FUN_141052470();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_141052470* shared;  // 18
};

void Object_141052470::FUN_141052470()
{
    Shared_141052470* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_141052470

// @f4 0x1410524a0
namespace f4m_1410524a0 {
// FUN_1410524a0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_1410524a0 {
public:
    virtual ~Shared_1410524a0();

    volatile long refCount;  // 08
};

struct Object_1410524a0 {
    void FUN_14108a530();  // the base destructor
    void FUN_1410524a0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_1410524a0* shared;  // 18
};

void Object_1410524a0::FUN_1410524a0()
{
    Shared_1410524a0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_1410524a0

// @f4 0x1410524d0
namespace f4m_1410524d0 {
// FUN_1410524d0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_1410524d0 {
public:
    virtual ~Shared_1410524d0();

    volatile long refCount;  // 08
};

struct Object_1410524d0 {
    void FUN_14108a530();  // the base destructor
    void FUN_1410524d0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_1410524d0* shared;  // 18
};

void Object_1410524d0::FUN_1410524d0()
{
    Shared_1410524d0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_1410524d0

// @f4 0x141052500
namespace f4m_141052500 {
// FUN_141052500: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_141052500 {
public:
    virtual ~Shared_141052500();

    volatile long refCount;  // 08
};

struct Object_141052500 {
    void FUN_14108a530();  // the base destructor
    void FUN_141052500();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_141052500* shared;  // 18
};

void Object_141052500::FUN_141052500()
{
    Shared_141052500* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_141052500

// @f4 0x141052530
namespace f4m_141052530 {
// FUN_141052530: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_141052530 {
public:
    virtual ~Shared_141052530();

    volatile long refCount;  // 08
};

struct Object_141052530 {
    void FUN_14108a530();  // the base destructor
    void FUN_141052530();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_141052530* shared;  // 18
};

void Object_141052530::FUN_141052530()
{
    Shared_141052530* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_141052530

// @f4 0x141052560
namespace f4m_141052560 {
// FUN_141052560: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_141052560 {
public:
    virtual ~Shared_141052560();

    volatile long refCount;  // 08
};

struct Object_141052560 {
    void FUN_14108a530();  // the base destructor
    void FUN_141052560();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_141052560* shared;  // 18
};

void Object_141052560::FUN_141052560()
{
    Shared_141052560* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_141052560

// @f4 0x141052590
namespace f4m_141052590 {
// FUN_141052590: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_141052590 {
public:
    virtual ~Shared_141052590();

    volatile long refCount;  // 08
};

struct Object_141052590 {
    void FUN_14108a530();  // the base destructor
    void FUN_141052590();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_141052590* shared;  // 18
};

void Object_141052590::FUN_141052590()
{
    Shared_141052590* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_141052590

// @f4 0x1410525c0
namespace f4m_1410525c0 {
// FUN_1410525c0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_1410525c0 {
public:
    virtual ~Shared_1410525c0();

    volatile long refCount;  // 08
};

struct Object_1410525c0 {
    void FUN_14108a530();  // the base destructor
    void FUN_1410525c0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_1410525c0* shared;  // 18
};

void Object_1410525c0::FUN_1410525c0()
{
    Shared_1410525c0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_1410525c0

// @f4 0x1410525f0
namespace f4m_1410525f0 {
// FUN_1410525f0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_1410525f0 {
public:
    virtual ~Shared_1410525f0();

    volatile long refCount;  // 08
};

struct Object_1410525f0 {
    void FUN_14108a530();  // the base destructor
    void FUN_1410525f0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_1410525f0* shared;  // 18
};

void Object_1410525f0::FUN_1410525f0()
{
    Shared_1410525f0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_1410525f0

// @f4 0x141052620
namespace f4m_141052620 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemGrenade;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemGrenade@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemGrenade@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemGrenade> : public AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemGrenade>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemGrenade>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemGrenade>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052620

// @f4 0x141052670
namespace f4m_141052670 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMelee;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemMelee@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemMelee@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMelee> : public AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMelee>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMelee>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMelee>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052670

// @f4 0x1410526c0
namespace f4m_1410526c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemOneHandedBlock;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemOneHandedBlock@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemOneHandedBlock@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemOneHandedBlock> : public AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemOneHandedBlock>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemOneHandedBlock>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemOneHandedBlock>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410526c0

// @f4 0x141052710
namespace f4m_141052710 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemRanged;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemRanged@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemRanged@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemRanged> : public AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemRanged>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemRanged>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemRanged>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052710

// @f4 0x141052760
namespace f4m_141052760 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemShield;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemShield@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemShield@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemShield> : public AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemShield>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemShield>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemShield>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052760

// @f4 0x1410527b0
namespace f4m_1410527b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemThrown;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemThrown@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemThrown@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemThrown> : public AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemThrown>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemThrown>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemThrown>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410527b0

// @f4 0x141052800
namespace f4m_141052800 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemTorch;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemTorch@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemTorch@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemTorch> : public AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemTorch>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemTorch>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemTorch>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052800

// @f4 0x141052850
namespace f4m_141052850 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemGrenade;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemGrenade@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052850

// @f4 0x1410528a0
namespace f4m_1410528a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMelee;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemMelee@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410528a0

// @f4 0x1410528f0
namespace f4m_1410528f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemOneHandedBlock;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemOneHandedBlock@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410528f0

// @f4 0x141052940
namespace f4m_141052940 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemRanged;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemRanged@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052940

// @f4 0x141052990
namespace f4m_141052990 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemShield;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemShield@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052990

// @f4 0x1410529e0
namespace f4m_1410529e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemThrown;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemThrown@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410529e0

// @f4 0x141052a30
namespace f4m_141052a30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemTorch;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemTorch@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052a30

// @f4 0x141052a80
namespace f4m_141052a80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemGrenade;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052a80

// @f4 0x141052ad0
namespace f4m_141052ad0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMelee;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052ad0

// @f4 0x141052b20
namespace f4m_141052b20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemOneHandedBlock;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052b20

// @f4 0x141052b70
namespace f4m_141052b70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemRanged;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052b70

// @f4 0x141052bc0
namespace f4m_141052bc0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemShield;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052bc0

// @f4 0x141052c10
namespace f4m_141052c10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemThrown;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052c10

// @f4 0x141052c60
namespace f4m_141052c60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemTorch;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052c60

// @f4 0x141052cb0
namespace f4m_141052cb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemGrenade;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052cb0

// @f4 0x141052d00
namespace f4m_141052d00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMelee;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052d00

// @f4 0x141052d50
namespace f4m_141052d50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemOneHandedBlock;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052d50

// @f4 0x141052da0
namespace f4m_141052da0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemRanged;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052da0

// @f4 0x141052df0
namespace f4m_141052df0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemShield;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052df0

// @f4 0x141052e40
namespace f4m_141052e40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemThrown;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052e40

// @f4 0x141052e90
namespace f4m_141052e90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemTorch;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052e90

// @f4 0x141052ee0
namespace f4m_141052ee0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BGSLoadFormBuffer;

class BGSSaveFormBuffer;

class CombatFormObject;

class CombatObjectSaveLoadManager;

template <class T0, class T1, class T2, class T3> class CombatObjectT;

void FUN_14108a530(CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>* object);  // CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>'s destructor

// src: RTTI (slot 0 of CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>'s vtable, .?AV?$CombatObjectT@VCombatFormObject@@VCombatObjectSaveLoadManager@@VBGSSaveFormBuffer@@VBGSLoadFormBuffer@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>* object, unsigned int flags)
{
    FUN_14108a530(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052ee0

// @f4 0x141052f40
namespace f4m_141052f40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void FUN_14108a530(CombatFormObject* object);  // CombatFormObject's destructor

// src: RTTI (slot 0 of CombatFormObject's vtable, .?AVCombatFormObject@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatFormObject* object, unsigned int flags)
{
    FUN_14108a530(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052f40

// @f4 0x141052fa0
namespace f4m_141052fa0 {
struct RefCounted
{
    void** vtable;
    long   count;
};

struct ManagedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted* ref;
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void*, int*);
void FUN_141b0f2e0(void*, void*, bool);
void FUN_14108a530(ManagedObject*);

ManagedObject* FUN_141052fa0(ManagedObject* object, uint32_t flags)
{
    RefCounted* ref = object->ref;
    if (ref != nullptr)
    {
        if (_InterlockedDecrement(&ref->count) == 0)
            ((void (*)(RefCounted*, int))ref->vtable[0])(ref, 1);
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_141052fa0
