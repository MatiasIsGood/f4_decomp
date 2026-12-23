// src/f4staging/f4blk_140d20000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "Actor.h"
#include <stdint.h>

// @f4 0x140d23000
namespace f4m_140d23000 {
struct Info_140d23000 {
    char pad[0x1a];
    uint8_t kind;
};

struct Elem_140d23000 {
    Info_140d23000* info;
    char pad[0x10];
    uint32_t id;
    char pad2[12];
};

struct Out_140d23000 {
    uint8_t* flag;
    void** src;
    uint8_t* done;
};

struct Functor_140d23000 {
    uint8_t* kind;
    Out_140d23000** out;
};

struct Array_140d23000 {
    Elem_140d23000* data;
    uint32_t pad;
    uint32_t pad2;
    uint32_t size;

    Elem_140d23000* begin() { return size == 0 ? 0 : data; }
    Elem_140d23000* end() { return size == 0 ? 0 : data + size; }
};

void* FUN_140e10f10(void* table, uint32_t id);

int FUN_140d23000(Array_140d23000* arr, Functor_140d23000* f)
{
    Elem_140d23000* it = arr->begin();
    Elem_140d23000* last = arr->end();
    int result = 1;
    for (; it != last; ++it)
    {
        if (it->info->kind == *f->kind)
        {
            Out_140d23000* o = *f->out;
            void* r = FUN_140e10f10(*o->src, it->id);
            *o->flag = r != 0;
            *o->done = 1;
            result = *o->flag != 0;
            if (result != 1)
                break;
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace f4m_140d23000

// @f4 0x140d230d0
namespace f4m_140d230d0 {
// addr: 0x140d230d0
// src: public symbol name, PC_PDB_2019 0x140d230d0
// BSTArray<EquippedItem>::ForEach with the lambda that filters equipped items by form type
// and clears the weapon enchantment that the effect had applied.

class EnchantmentItem;
class MagicItem;

class BGSEquipIndex_140d230d0
{
public:
    uint32_t uiIndex;
};

enum CastingSource_140d230d0
{
    kLeftHand_140d230d0 = 0
};

class Actor_140d230d0
{
public:
    // GetCurrentWeaponEnchantment
    EnchantmentItem* FUN_140e10f10(BGSEquipIndex_140d230d0 aIndex) const;
    // SetCurrentWeaponEnchantment
    void FUN_140e10ea0(EnchantmentItem* apEnchantment, BGSEquipIndex_140d230d0 aIndex);
    // SetSelectedSpell
    void FUN_140e13c90(CastingSource_140d230d0 aeSource, MagicItem* apSpell);
};

CastingSource_140d230d0 FUN_140e11740(Actor_140d230d0* apActor, BGSEquipIndex_140d230d0 aIndex);

struct TESForm_140d230d0
{
    char pad00[0x1a];
    uint8_t ucFormType;
};

struct EquippedItem_140d230d0
{
    TESForm_140d230d0* pObject;     // 0x00
    char pad08[0x10];
    BGSEquipIndex_140d230d0 equipIndex;       // 0x18
    char pad1c[0x0c];
};

enum ForEachResult_140d230d0
{
    kStop_140d230d0 = 0,
    kContinue_140d230d0 = 1
};

// captures of the inner lambda: the actor and the enchantment to remove
struct ClearEnchantLambda_140d230d0
{
    Actor_140d230d0** ppActor;
    EnchantmentItem** ppEnchantment;

    ForEachResult_140d230d0 operator()(EquippedItem_140d230d0& arItem) const
    {
        if ((*ppActor)->FUN_140e10f10(arItem.equipIndex) == *ppEnchantment)
        {
            (*ppActor)->FUN_140e10ea0(0, arItem.equipIndex);
            (*ppActor)->FUN_140e13c90(FUN_140e11740(*ppActor, arItem.equipIndex), 0);
        }
        return kContinue_140d230d0;
    }
};

// captures of the outer lambda: the form type filter and the inner functor
struct FormTypeLambda_140d230d0
{
    uint8_t* peFormType;
    ClearEnchantLambda_140d230d0** ppFunctor;

    ForEachResult_140d230d0 operator()(EquippedItem_140d230d0& arItem) const
    {
        if (arItem.pObject->ucFormType == *peFormType)
            return (**ppFunctor)(arItem);
        return kContinue_140d230d0;
    }
};

struct EquippedItemArray_140d230d0
{
    EquippedItem_140d230d0* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;

    EquippedItem_140d230d0* begin() { EquippedItem_140d230d0* r = 0; if (uiSize) r = pData; return r; }
    EquippedItem_140d230d0* end() { EquippedItem_140d230d0* r = 0; if (uiSize) r = pData + uiSize; return r; }
    ForEachResult_140d230d0 FUN_140d230d0(FormTypeLambda_140d230d0& arFunctor);
};

ForEachResult_140d230d0 EquippedItemArray_140d230d0::FUN_140d230d0(FormTypeLambda_140d230d0& arFunctor)
{
    EquippedItem_140d230d0* it = begin();
    EquippedItem_140d230d0* itEnd = end();
    for (; it != itEnd; ++it)
    {
        if (arFunctor(*it) == kStop_140d230d0)
            return kStop_140d230d0;
    }
    return kContinue_140d230d0;
}
}   // namespace f4m_140d230d0

// @f4 0x140d231a0
namespace f4m_140d231a0 {
// FUN_140d231a0: hands each item of an array whose object has the filter's type to FUN_140d22690 with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t FUN_140d22690(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? FUN_140d22690(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t FUN_140d231a0(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::FUN_140d231a0(TypeFilter& filter)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140d231a0

// @f4 0x140d23240
namespace f4m_140d23240 {
struct Info_140d23240 {
    char pad[0x1a];
    uint8_t kind;
};

struct Elem_140d23240 {
    Info_140d23240* info;
    char pad[0x10];
    uint32_t id;
    char pad2[12];
};

struct Out_140d23240 {
    uint8_t* flag;
    void** src;
};

struct Functor_140d23240 {
    uint8_t* kind;
    Out_140d23240** out;
};

struct Array_140d23240 {
    Elem_140d23240* data;
    uint32_t pad;
    uint32_t pad2;
    uint32_t size;

    Elem_140d23240* begin() { return size == 0 ? 0 : data; }
    Elem_140d23240* end() { return size == 0 ? 0 : data + size; }
};

void* FUN_140e10f10(void* table, uint32_t id);

int FUN_140d23240(Array_140d23240* arr, Functor_140d23240* f)
{
    Elem_140d23240* it = arr->begin();
    Elem_140d23240* last = arr->end();
    int result = 1;
    for (; it != last; ++it)
    {
        if (it->info->kind == *f->kind)
        {
            Out_140d23240* o = *f->out;
            void* r = FUN_140e10f10(*o->src, it->id);
            *o->flag = r == 0;
            result = *o->flag == 0;
            if (result != 1)
                break;
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace f4m_140d23240

// @f4 0x140d23300
namespace f4m_140d23300 {
// addr: 0x140d23300
// src: public symbol name, PC_PDB_2019 0x140d23300
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult_140d23300 : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct AIProcess_140d23300;

struct TESForm_140d23300 {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem_140d23300 {
	TESForm_140d23300* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray_140d23300 {
	EquippedItem_140d23300* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9_140d23300 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300* arFunctor;
};

BSSpinLock* __fastcall FUN_140e7ace0(AIProcess_140d23300* thisPtr);
EquippedItemArray_140d23300* __fastcall FUN_140e7ad00(AIProcess_140d23300* thisPtr);

BSContainer::ForEachResult_140d23300 __fastcall FUN_140d22690(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300* arFunctor,
	EquippedItem_140d23300* arItem);

BSContainer::ForEachResult_140d23300 __fastcall FUN_140d23300(
	AIProcess_140d23300* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9_140d23300& arFunctor)
{
	BSSpinLock* pLock = FUN_140e7ace0(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray_140d23300* pItems = FUN_140e7ad00(thisPtr);
	BSContainer::ForEachResult_140d23300 result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem_140d23300* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem_140d23300* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = FUN_140d22690(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace f4m_140d23300

// @f4 0x140d233f0
namespace f4m_140d233f0 {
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
uint32_t FUN_140d23240(void* object, PointerPair* pair);

uint32_t FUN_140d233f0(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_140d23240(target, &pair);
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
}   // namespace f4m_140d233f0

// @f4 0x140d234a0
namespace f4m_140d234a0 {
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
uint32_t FUN_140d23000(void* object, PointerPair* pair);

uint32_t FUN_140d234a0(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_140d23000(target, &pair);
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
}   // namespace f4m_140d234a0

// @f4 0x140d23550
namespace f4m_140d23550 {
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
uint32_t FUN_140d230d0(void* object, PointerPair* pair);

uint32_t FUN_140d23550(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_140d230d0(target, &pair);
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
}   // namespace f4m_140d23550

// @f4 0x140d23600
namespace f4m_140d23600 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140d23300(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140d23600(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140d23300(process, 0x2b, &slot);
}
}   // namespace f4m_140d23600

// @f4 0x140d23620
namespace f4m_140d23620 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140d23620 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_140d23240(void*, void**);

int FUN_140d23620(Rel140d23620* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140d23620* obj = (Rel140d23620*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_140d23240(t, pr);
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
}   // namespace f4m_140d23620

// @f4 0x140d236c0
namespace f4m_140d236c0 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140d236c0 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_140d230d0(void*, void**);

int FUN_140d236c0(Rel140d236c0* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140d236c0* obj = (Rel140d236c0*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_140d230d0(t, pr);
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
}   // namespace f4m_140d236c0

// @f4 0x140d23760
namespace f4m_140d23760 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140d23760 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_140d23000(void*, void**);

int FUN_140d23760(Rel140d23760* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140d23760* obj = (Rel140d23760*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_140d23000(t, pr);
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
}   // namespace f4m_140d23760

// @f4 0x140d23810
namespace f4m_140d23810 {
struct Object
{
	void** pVtable;
	char pad08[0xb0];
	void** pVtableb8;
	unsigned __int64 uc0;
};
extern void* DAT_142d3b158[];
void FUN_140c5ca40(Object* apThis);
extern void* DAT_142d3b280[];

Object* FUN_140d23810(Object* apThis)
{
	FUN_140c5ca40(apThis);
	apThis->pVtable = DAT_142d3b158;
	apThis->uc0 = 0;
	apThis->pVtableb8 = DAT_142d3b280;
	return apThis;
}
}   // namespace f4m_140d23810

// @f4 0x140d23880
namespace f4m_140d23880 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int32_t*);
void FUN_141b0f2e0(MemoryManager*, void*, bool);

struct ActorInventoryEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    BSTEventSink* FUN_140d23880(uint32_t deletionFlags);
};

template <>
BSTEventSink<ActorInventoryEvent>*
BSTEventSink<ActorInventoryEvent>::FUN_140d23880(uint32_t deletionFlags)
{
    this->BSTEventSink::~BSTEventSink();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140d23880

// @f4 0x140d238d0
namespace f4m_140d238d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Object
{
	char pad00[0xb8];
	void** pVtableb8;
};
extern void* DAT_142d3b138[];
void FUN_140c4e550(Object* apThis);

Object* FUN_140d238d0(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtableb8 = DAT_142d3b138;
	FUN_140c4e550(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140d238d0

// @f4 0x140d23940
namespace f4m_140d23940 {
// addr: 0x140d23940
// src: PC_PDB_2019 0x140d23940
// src: reasoned from the PDB name EnhanceWeaponEffect::CheckCast, field layout reasoned from use

unsigned int AppendPointerAndGetId(void* apPointer);

struct Actor_140d23940;
struct MagicCaster_140d23940
{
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
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual Actor_140d23940* GetCasterAsActor();
};

struct EnchantFunctor_140d23940
{
    bool* pAllEnchanted;
    Actor_140d23940** ppActor;
    bool* pFound;
};

struct InventoryList_140d23940;
void FUN_140d23760(InventoryList_140d23940* apList, EnchantFunctor_140d23940* apFunctor);

struct Actor_140d23940
{
    char pad0[0x134];
    unsigned int bFlag0 : 1;
    unsigned int uiState : 3;
    char pad1[0x300 - 0x138];
    InventoryList_140d23940* pInventory;
};

const char* FUN_140d23cc0();
const char* DAT_140d23ca0();

extern unsigned int DAT_14378aab4;
extern unsigned int DAT_14378aab0;

bool FUN_140d23940(MagicCaster_140d23940* apCaster, void* apItem, void* apEffect, unsigned int& auiReason)
{
    if (apCaster)
    {
        Actor_140d23940* pcasterActor = apCaster->GetCasterAsActor();
        if (pcasterActor && pcasterActor->pInventory)
        {
            bool bfound = false;
            bool ballEnchanted = true;
            EnchantFunctor_140d23940 functor;
            functor.pAllEnchanted = &ballEnchanted;
            functor.ppActor = &pcasterActor;
            functor.pFound = &bfound;
            FUN_140d23760(pcasterActor->pInventory, &functor);
            if (bfound && (int)pcasterActor->uiState >= 3)
            {
                if (ballEnchanted)
                {
                    if (DAT_14378aab4 == 0xFFFFFFFF)
                        DAT_14378aab4 = AppendPointerAndGetId((void*)&FUN_140d23cc0);
                    auiReason = DAT_14378aab4;
                    return false;
                }
                return true;
            }
            if (DAT_14378aab0 == 0xFFFFFFFF)
                DAT_14378aab0 = AppendPointerAndGetId((void*)&DAT_140d23ca0);
            auiReason = DAT_14378aab0;
        }
    }
    return false;
}
}   // namespace f4m_140d23940

// @f4 0x140d23a30
namespace f4m_140d23a30 {
class Actor;
class AIProcess;

class MagicTarget
{
public:
    Actor* GetTargetAsActor();
};

struct ActorInventoryEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class AIProcess
{
public:
    void FUN_140e79ae0(BSTEventSink<ActorInventoryEvent>* apSink);
};

class Actor
{
public:
    char pad[0x300];
    AIProcess* currentProcess;     // 0x300

    AIProcess* GetCurrentProcess() const { return currentProcess; }
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    char pad08[0x58 - 0x8];
    MagicTarget* pTarget;          // 0x58
    char pad60[0xb8 - 0x60];

    Actor* GetTargetActor() const { return pTarget ? pTarget->GetTargetAsActor() : 0; }
};

class ValueModifierEffect : public ActiveEffect
{
public:
    virtual void ClearTargetImpl();
};

class DualValueModifierEffect : public ValueModifierEffect
{
};

class ActorValueInfo;

class EnhanceWeaponEffect : public DualValueModifierEffect, public BSTEventSink<ActorInventoryEvent>
{
public:
    virtual void ClearTargetImpl();

    const ActorValueInfo* pSecondaryActorValue;   // 0xc0
};

// src: PC_PDB_2019 0x140d23a30
void EnhanceWeaponEffect::ClearTargetImpl()
{
    Actor* actor = GetTargetActor();
    AIProcess* process = actor ? actor->GetCurrentProcess() : 0;
    if (process)
        process->FUN_140e79ae0(this);
    ValueModifierEffect::ClearTargetImpl();
}
}   // namespace f4m_140d23a30

// @f4 0x140d23a80
namespace f4m_140d23a80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x78];
    Object2* m78;
};

struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
};

struct Object3
{
    uint8_t pad0[0x58];
    void* m58;
    void FUN_140d23a80();
};

struct Object4
{
    uint8_t pad0[0x300];
    void* m300;
};

struct StackObj20
{
    void* m0;
    void* __restrict m8;
};

Object* FUN_140c4eb80(void*);
Object4* FUN_140c6cc60(void*);
void* FUN_140d236c0(void*, void*);

void Object3::FUN_140d23a80()
{
    void* tmp2;
    void* tmp;
    StackObj20 tmp3;
    void* value5 = 0;
    if (((Object*)FUN_140c4eb80(this))->m78 != 0)
    {
        void* value4 = 0;
        if (((Object*)FUN_140c4eb80(this))->m78->m1a == 0x18)
        {
            Object* result3;
            result3 = (Object*)FUN_140c4eb80(this);
            value4 = result3->m78;
            value5 = value4;
        }
    }
    void* value6;
    value6 = this->m58;
    tmp = value5;
    if (value6 && value5 != 0)
    {
        Object4* result4 = (Object4*)FUN_140c6cc60(value6);
        tmp2 = result4;
        if (result4 != 0)
        {
            tmp3.m0 = &tmp2;
            tmp3.m8 = &tmp;
            FUN_140d236c0(result4->m300, &tmp3);
        }
    }
}
}   // namespace f4m_140d23a80

// @f4 0x140d23b10
namespace f4m_140d23b10 {
class TESForm
{
public:
    char pad00[0x1a];
    uint8_t formType;       // 0x1a
};

class EffectSetting
{
public:
    char pad00[0x78];
    TESForm* pAssociatedForm;   // 0x78
};

class MagicTarget
{
public:
    Actor* GetTargetAsActor();
};

template <class T> class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};
struct ActorInventoryEvent;

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Finish();
    EffectSetting* QEffectSetting() const;

    char pad08[0x58 - 0x8];
    MagicTarget* pTarget;       // 0x58
    char pad60[0xb8 - 0x60];
};

class ValueModifierEffect : public ActiveEffect
{
protected:
    virtual void Finish();
};

class DualValueModifierEffect : public ValueModifierEffect
{
};

void FUN_140e79ae0(AIProcess* apProcess, BSTEventSink<ActorInventoryEvent>* apSink);

struct EquippedWeaponFunctor_140d23b10
{
    Actor** ppActor;
    TESForm** ppForm;
};
void FUN_140d236c0(AIProcess* apProcess, EquippedWeaponFunctor_140d23b10* apFunctor);

static inline void ForEachEquippedWeapon(MagicTarget* apTarget, TESForm* apForm)
{
    if (apTarget && apForm)
    {
        Actor* pActor = apTarget->GetTargetAsActor();
        if (pActor)
        {
            EquippedWeaponFunctor_140d23b10 kFunctor;
            kFunctor.ppActor = &pActor;
            kFunctor.ppForm = &apForm;
            FUN_140d236c0(pActor->pCurrentProcess, &kFunctor);
        }
    }
}

class EnhanceWeaponEffect : public DualValueModifierEffect, public BSTEventSink<ActorInventoryEvent>
{
public:
    virtual void Finish();

    const void* pSecondaryActorValue;   // 0xc0
};

// src: PC_PDB_2019 0x140d23b10
void EnhanceWeaponEffect::Finish()
{
    Actor* pActor = pTarget ? pTarget->GetTargetAsActor() : 0;
    AIProcess* pProcess = pActor ? pActor->pCurrentProcess : 0;
    TESForm* pForm = 0;
    if (pProcess)
        FUN_140e79ae0(pProcess, this);

    if (QEffectSetting()->pAssociatedForm)
    {
        if (QEffectSetting()->pAssociatedForm->formType == 0x18)
            pForm = QEffectSetting()->pAssociatedForm;
    }

    ForEachEquippedWeapon(pTarget, pForm);
    ValueModifierEffect::Finish();
}
}   // namespace f4m_140d23b10

// @f4 0x140d23be0
namespace f4m_140d23be0 {
extern "C" bool FUN_140d23f40(void* self);
extern "C" void FUN_140c4ede0(void* self, bool flag);
extern "C" void FUN_140c4fa00(void* self, void* arg);

struct Cls_140d23be0 {
    uint8_t unk00[0x84];
    uint32_t flags84;
};

extern "C" void FUN_140d23be0(Cls_140d23be0* self, void* arg)
{
    uint8_t v = static_cast<uint8_t>(self->flags84 >> 0xf);
    uint8_t n = static_cast<uint8_t>(~v);
    if ((n & 1) != 0) {
        if (!FUN_140d23f40(self)) {
            FUN_140c4ede0(self, true);
            return;
        }
    }
    FUN_140c4fa00(self, arg);
}
}   // namespace f4m_140d23be0

// @f4 0x140d23c40
namespace f4m_140d23c40 {
struct Obj {
    char m_pad_0x0[0xc0];
    void* m_value;
};

void* FUN_140d23c40(Obj* self) { return self->m_value; }
}   // namespace f4m_140d23c40

// @f4 0x140d23c50
namespace f4m_140d23c50 {
uint64_t FUN_140c4eb80(uint64_t);

uint64_t FUN_140d23c50(uint64_t arg1)
{
    const uint64_t callResult91 = FUN_140c4eb80(arg1);
    const uint64_t value141 = *reinterpret_cast<const uint64_t*>(callResult91 + 0x78);
    if (!(value141 == 0)) {
        const uint64_t callResult241 = FUN_140c4eb80(arg1);
        const uint64_t value291 = *reinterpret_cast<const uint64_t*>(callResult241 + 0x78);
        const uint8_t value331 = *reinterpret_cast<const uint8_t*>(value291 + 0x1a);
        if (!(value331 != 0x18)) {
            const uint64_t callResult421 = FUN_140c4eb80(arg1);
            const uint64_t value471 = *reinterpret_cast<const uint64_t*>(callResult421 + 0x78);
            return value471;
        } else {
            return static_cast<uint64_t>(0);
        }
    } else {
        return static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_140d23c50

// @f4 0x140d23ca0
namespace f4m_140d23ca0 {
// Same code as 0x140043c10 (matched). Original name unknown.

extern void* DAT_143732188;

void* FUN_140d23ca0()
{
    return DAT_143732188;
}
}   // namespace f4m_140d23ca0

// @f4 0x140d23cb0
namespace f4m_140d23cb0 {
extern float DAT_142c48d60;

float FUN_140d23cb0()
{
    return DAT_142c48d60;
}
}   // namespace f4m_140d23cb0

// @f4 0x140d23cc0
namespace f4m_140d23cc0 {
extern void* DAT_1437321a0;

void* FUN_140d23cc0()
{
    return DAT_1437321a0;
}
}   // namespace f4m_140d23cc0

// @f4 0x140d23db0
namespace f4m_140d23db0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x40];
    void* m40;
    uint8_t pad48[0x70];
    void* mb8;
    uint8_t padc0[0x60];
    void* m120;
};

struct Object2
{
    int m0;
};

struct Object3
{
    uint8_t pad0[0x130];
    void* m130;
};

struct Object4
{
    void* m0;
    uint8_t pad8[0x108];
    void* m110;
};

struct Object5
{
    uint32_t m0;
};

struct Object6
{
    uint8_t pad0[0x300];
    void* m300;
};

extern "C" uint64_t FUN_140e11710(uint64_t, uint64_t);
extern "C" uint64_t FUN_1403fe540(uint64_t, uint64_t, uint64_t);
void* FUN_14006b1f0();
void FUN_140c4ede0(uint64_t, uint8_t);
Object6* FUN_140c6cc60(void*);
void FUN_140e10ea0(int64_t, uint64_t, uint32_t);
void FUN_140e13c90(int64_t, uint32_t, uint64_t);

int FUN_140d23db0(Object* apThis, Object2* apEvent, void* apSource)
{
    Object6* actor;
    Object4* sink;
    void* spell;
    Object3* instance;
    bool sameActorValue;
    uint64_t equipSlot;
    Object5* equipIndex;
    uint32_t equipIndexValue;
    uint64_t equipSlot2;
    Object5* equipIndex2;
    uint32_t equipIndexValue2;

    actor = (Object6*)FUN_140c6cc60(*(void**)((uint8_t*)apThis - 0x60));
    uint8_t* base = (uint8_t*)apThis;
    sink = (Object4*)(base - 0xb8);
    void* vtable = *(void**)sink;
    spell = ((void* (*)(void*))(*(void**)((uint8_t*)vtable + 0x110)))(sink);
    instance = (Object3*)FUN_14006b1f0();
    if ((*(void**)(base - 0x20) == instance->m130) ||
        ((spell != 0) && ((instance = (Object3*)FUN_14006b1f0(), spell == instance->m130))))
    {
        sameActorValue = true;
    }
    else
    {
        sameActorValue = false;
    }

    if (apEvent->m0)
    {
        if (apEvent->m0 != 2)
        {
            return 0;
        }
        if ((0 != actor) && (actor->m300 != 0))
        {
            uint32_t source0 = 0;
            uint32_t source1 = sameActorValue == 0 ? 1 : 0;
            FUN_140e13c90((int64_t)actor, source1, source0);
            equipSlot = FUN_140e11710((uint64_t)actor, source1);
            equipIndex = (Object5*)FUN_1403fe540((uint64_t)actor, (uint64_t)&equipIndexValue, equipSlot);
            FUN_140e10ea0((int64_t)actor, 0, equipIndex->m0);

            if (spell != 0)
            {
                uint32_t source2 = sameActorValue != 0 ? 1 : 0;
                FUN_140e13c90((int64_t)actor, source2, 0);
                equipSlot2 = FUN_140e11710((uint64_t)actor, source2);
                equipIndex2 = (Object5*)FUN_1403fe540((uint64_t)actor, (uint64_t)&equipIndexValue2, equipSlot2);
                FUN_140e10ea0((int64_t)actor, 0, equipIndex2->m0);
            }
        }
    }
    FUN_140c4ede0((uint64_t)sink, 1);
    return 0;
}
}   // namespace f4m_140d23db0

// @f4 0x140d23ee0
namespace f4m_140d23ee0 {
class Actor;
class AIProcess;

class MagicTarget
{
public:
    Actor* GetTargetAsActor();
};

struct ActorInventoryEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class AIProcess
{
public:
    void FUN_140e79ae0(BSTEventSink<ActorInventoryEvent>* apSink);
};

class Actor
{
public:
    char pad[0x300];
    AIProcess* currentProcess;     // 0x300

    AIProcess* GetCurrentProcess() const { return currentProcess; }
};

class BGSLoadFormBuffer;

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);

    char pad08[0x58 - 0x8];
    MagicTarget* pTarget;          // 0x58
    char pad60[0xb8 - 0x60];

    Actor* GetTargetActor() const { return pTarget ? pTarget->GetTargetAsActor() : 0; }
};

class ValueModifierEffect : public ActiveEffect
{
public:
    virtual void ClearTargetImpl();
};

class DualValueModifierEffect : public ValueModifierEffect
{
};

class ActorValueInfo;

class EnhanceWeaponEffect : public DualValueModifierEffect, public BSTEventSink<ActorInventoryEvent>
{
public:
    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);

    const ActorValueInfo* pSecondaryActorValue;   // 0xc0
};

// src: PC_PDB_2019 0x140d23ee0
void EnhanceWeaponEffect::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    ActiveEffect::Revert(apLoadGameBuffer);
    Actor* actor = GetTargetActor();
    AIProcess* process = actor ? actor->GetCurrentProcess() : 0;
    if (process)
        process->FUN_140e79ae0(this);
}
}   // namespace f4m_140d23ee0

// @f4 0x140d23f40
namespace f4m_140d23f40 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x78];
    Object2* m78; // +0x78
};

struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

struct Object3
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    uint8_t pad60[0x38];
    void* m98; // +0x98
    uint8_t pada0[0x20];
    void* mc0; // +0xc0
};

struct Object4
{
    uint8_t pad0[0x300];
    void* m300; // +0x300
};

struct Object5
{
    uint8_t pad0[0x130];
    void* m130; // +0x130
    uint8_t pad138[0x158];
    void* m290; // +0x290
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

Object5* FUN_14006b1f0();
Object* FUN_140c4eb80(void*);
Object4* FUN_140c6cc60(void*);
void* FUN_140d23300(void*, unsigned char, void*);

uint8_t FUN_140d23f40(Object3* apArg1)
{
    void* tmp;
    void* tmp2;
    int tmp3;
    void* tmp4;
    StackObj20 tmp5;
    void* value5 = 0;
    Object* result = (Object*)FUN_140c4eb80(apArg1);
    if ((&result->m78)[0] != 0)
    {
        Object* result2 = (Object*)FUN_140c4eb80(apArg1);
        void* value4 = 0;
        if (result2->m78->m1a == 0x18)
        {
            Object* result3 = (Object*)FUN_140c4eb80(apArg1);
            value4 = result3->m78;
            value5 = value4;
        }
    }
    void* value6 = apArg1->m58;
    tmp = value5;
    if (value6 != 0 && value5)
    {
        Object4* result4 = (Object4*)FUN_140c6cc60(value6);
        tmp2 = result4;
        if (result4 != 0)
        {
            tmp3 = 0;
            tmp5.m0 = &tmp2;
            tmp5.m8 = &tmp;
            tmp5.m10 = &tmp3;
            tmp4 = &tmp5;
            FUN_140d23300((&result4->m300)[0], 0x2b, &tmp4);
            if ((unsigned int)tmp3 > 1)
            {
                if ((tmp3 & 1) == 0)
                {
                    Object5* result6 = (Object5*)FUN_14006b1f0();
                    void* value10 = (&result6->m130)[0];
                    (&apArg1->mc0)[0] = 0;
                    apArg1->m98 = value10;
                    return true;
                }
            }
            if (1 == tmp3)
            {
                Object5* result7 = (Object5*)FUN_14006b1f0();
                void* value12 = result7->m290;
                apArg1->mc0 = 0;
                apArg1->m98 = value12;
                return true;
            }
            Object5* result8 = (Object5*)FUN_14006b1f0();
            void* value14 = (&result8->m130)[0];
            Object5* result9 = (Object5*)FUN_14006b1f0();
            void* value16 = result9->m290;
            apArg1->mc0 = value14;
            (&apArg1->m98)[0] = value16;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140d23f40
