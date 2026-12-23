// src/f4staging/f4blk_140de0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "TESObjectREFR.h"

// @f4 0x140de5030
namespace f4m_140de5030 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_140de5030(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_140de5030(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140de5030

// @f4 0x140de5070
namespace f4m_140de5070 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140de5070(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140de5070

// @f4 0x140de5890
namespace f4m_140de5890 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void FUN_140de5890(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace f4m_140de5890

// @f4 0x140de58b0
namespace f4m_140de58b0 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void FUN_140de58b0(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace f4m_140de58b0

// @f4 0x140de58d0
namespace f4m_140de58d0 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void FUN_140de58d0(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace f4m_140de58d0

// @f4 0x140de58f0
namespace f4m_140de58f0 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void FUN_140de58f0(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace f4m_140de58f0

// @f4 0x140de5910
namespace f4m_140de5910 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void FUN_140de5910(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace f4m_140de5910

// @f4 0x140de5930
namespace f4m_140de5930 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void FUN_140de5930(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace f4m_140de5930

// @f4 0x140de5950
namespace f4m_140de5950 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void FUN_140de5950(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace f4m_140de5950

// @f4 0x140de5970
namespace f4m_140de5970 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void FUN_140de5970(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace f4m_140de5970

// @f4 0x140de5990
namespace f4m_140de5990 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void FUN_140de5990(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace f4m_140de5990

// @f4 0x140de59b0
namespace f4m_140de59b0 {
class MovementMessagePathFailed;
class MovementMessageHandler_140de59b0;

template <int N>
struct ActorMovementMessageMap
{
    template <class Msg>
    struct MessageHandlerWrapper
    {
        virtual ~MessageHandlerWrapper() {}
        virtual void FUN_140de59b0(MovementMessageHandler_140de59b0* target, void* msg);

        void (MovementMessageHandler_140de59b0::*handler)(void*);
    };
};

class MovementBaseA_140de59b0 { public: virtual void a0(); };
class MovementBaseB_140de59b0 { public: virtual void b0(); };
class MovementMessageHandler_140de59b0 : public MovementBaseA_140de59b0, public MovementBaseB_140de59b0
{
public:
    virtual void v0();
};

template <int N>
template <class Msg>
void ActorMovementMessageMap<N>::MessageHandlerWrapper<Msg>::FUN_140de59b0(MovementMessageHandler_140de59b0* target, void* msg)
{
    (target->*handler)(msg);
}

template struct ActorMovementMessageMap<16>::MessageHandlerWrapper<MovementMessagePathFailed>;
}   // namespace f4m_140de59b0

// @f4 0x140de59d0
namespace f4m_140de59d0 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void FUN_140de59d0(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace f4m_140de59d0

// @f4 0x140de59f0
namespace f4m_140de59f0 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void FUN_140de59f0(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace f4m_140de59f0

// @f4 0x140de5a10
namespace f4m_140de5a10 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void FUN_140de5a10(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace f4m_140de5a10

// @f4 0x140de5a30
namespace f4m_140de5a30 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void FUN_140de5a30(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace f4m_140de5a30

// @f4 0x140de5a50
namespace f4m_140de5a50 {
// A bound callback: a function and the offset of the object it is called on, from a base address.
struct OffsetCallback
{
	void* m_unk00;
	void (*m_function)(void* a_object, void* a_argument);
	int32_t m_offset;

	void FUN_140de5a50(char* a_base, void* a_argument);
};

// Calls the function on the object at the stored offset from the base.
void OffsetCallback::FUN_140de5a50(char* a_base, void* a_argument)
{
	m_function(a_base + m_offset, a_argument);
}
}   // namespace f4m_140de5a50

// @f4 0x140de5a70
namespace f4m_140de5a70 {
struct UnkTyped_140de5a70
{
    void* type;  // 00
};

struct UnkOwner_140de5a70
{
    void* handler;  // 00
};

extern void* DAT_145b02e50;

UnkTyped_140de5a70* FUN_1416269a0(void* object);
int FUN_1408026e0(void* handler, void* object, UnkTyped_140de5a70* typed);
int FUN_140de5a70(UnkOwner_140de5a70* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140de5a70* typed = FUN_1416269a0(*object);
        if (typed->type == DAT_145b02e50)
        {
            result = FUN_1408026e0(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140de5a70

// @f4 0x140de5ad0
namespace f4m_140de5ad0 {
struct Container
{
    uint8_t unknown000[8];
    void* unknown008;
};

void FUN_140dd0520(void* object, void** value);

int FUN_140de5ad0(Container* object, void* value)
{
    if (value != nullptr)
    {
        FUN_140dd0520(object->unknown008, &value);
    }
    return 1;
}
}   // namespace f4m_140de5ad0

// @f4 0x140de5b00
namespace f4m_140de5b00 {
class TESPackage;
class BGSRefAlias;
class BSScrapArrayAllocator;
template<class T, class Allocator> class BSTArray;

template<class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() const { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() const { return size == 0 ? 0 : static_cast<T*>(data) + size; }
};

template<class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem);

typedef BSTArray<TESPackage*, BSTArrayHeapAllocator> PackageArray;
typedef BSTArray<TESPackage*, BSScrapArrayAllocator> ScrapPackages;
template<class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};
template<class Key, class Value, template<class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};
typedef BSTScatterTableEntry<const BGSRefAlias*, PackageArray*, BSTScatterTableDefaultKVStorage> AliasEntry;

extern AliasEntry* DAT_143714248;
extern uint32_t DAT_14371422c;
extern AliasEntry* DAT_143714238;
PackageArray* FUN_1400dac50(const BGSRefAlias* apAlias);

// Lookup in the alias-to-package table.
inline AliasEntry* FindEntry(const BGSRefAlias* alias)
{
    AliasEntry* found = 0;
    if (DAT_143714248) {
        uint32_t hash = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(alias) >> 3);
        AliasEntry* entry = &DAT_143714248[static_cast<size_t>(hash) & (DAT_14371422c - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == alias) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != DAT_143714238);
        }
    }
    return found;
}

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

namespace {
class AliasAddPackagesToListFunc
{
public:
    virtual ~AliasAddPackagesToListFunc();
    virtual BSContainer::ForEachResult operator()(const BGSRefAlias& arRefAlias);
    // Field names inferred from use.
    ScrapPackages& destination;
    TESPackage* wanted;
    bool found;
};

// src: PC_PDB_2019 0x140de5b00
BSContainer::ForEachResult AliasAddPackagesToListFunc::operator()(const BGSRefAlias& arRefAlias)
{
    const BGSRefAlias* alias = &arRefAlias;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    AliasEntry* entry = FindEntry(alias);
    PackageArray* array = entry ? entry->Value : 0;
    if (array) {
        PackageArray& packages = *array;
        TESPackage* requested = wanted;
        uint32_t index = UINT32_MAX;
        for (uint32_t i = 0; i < packages.size && index == UINT32_MAX; ++i) {
            if (static_cast<TESPackage**>(packages.data)[i] == requested)
                index = i;
        }
        if (index != UINT32_MAX) {
            found = true;
            ScrapPackages& output = destination;
            PackageArray& source = *FUN_1400dac50(alias);
            for (TESPackage* package : source) {
                if (package)
                    AddUnique(output, package);
            }
            result = BSContainer::kStop;
        }
    }
    return result;
}
}
}   // namespace f4m_140de5b00

// @f4 0x140de5c60
namespace f4m_140de5c60 {
namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

class TBO_InstanceData
{
public:
	virtual ~TBO_InstanceData();

	void DecRefCount()
	{
		if (!_InterlockedDecrement(&refCount))
		{
			delete this;
		}
	}

	volatile long refCount;
};

class TESBoundObject : public TESForm
{
};

class Actor;

template <class T>
class BSTSmartPointer
{
public:
	~BSTSmartPointer()
	{
		T* pObj = pObject;
		if (pObj && _InterlockedDecrement(&pObj->refCount) == 0)
		{
			delete pObj;
		}
	}

	T* pObject;
};

class BGSObjectInstance
{
public:
	BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData) throw();

	TESForm* pObject;
	BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

class BGSInventoryItem
{
public:
	TBO_InstanceData* GetInstanceData(unsigned auiStackIndex) const throw();
	unsigned GetEquippedCount() const throw();

	TESBoundObject* pObject;
	void* spStackData;
};

class TESWeightForm
{
public:
	static float GetFormWeight(const TESForm* apForm, const TBO_InstanceData* apInstanceData) throw();
};

class BGSEntryPoint
{
public:
	enum ENTRY_POINT
	{
		ENTRY_POINT_MOD_ARMOR_WEIGHT = 0x20
	};

	static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...) throw();
};

enum FormType
{
	FORM_TYPE_ARMO = 0x1D,
	FORM_TYPE_WEAP = 0x2B,
	FORM_TYPE_AMMO = 0x2C
};

class CalcEquippedWeightFunctor
{
public:
	BSContainer::ForEachResult operator()(const BGSInventoryItem& arEquippedItem);

	Actor* pOwner;
	float fTotal;
};

// src: PC_PDB_2019 0x140de5c60
BSContainer::ForEachResult CalcEquippedWeightFunctor::operator()(const BGSInventoryItem& arEquippedItem)
{
	const TESBoundObject* pItemObject = arEquippedItem.pObject;
	float fweight = TESWeightForm::GetFormWeight(pItemObject, arEquippedItem.GetInstanceData(0));
	TESBoundObject* pObject = arEquippedItem.pObject;
	unsigned count = 1;
	switch (pObject->cFormType)
	{
	case FORM_TYPE_ARMO:
		{
			BGSObjectInstance instance(pObject, arEquippedItem.GetInstanceData(0));
			BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_MOD_ARMOR_WEIGHT, pOwner, &instance, &fweight);
		}
		break;
	case FORM_TYPE_WEAP:
		count = arEquippedItem.GetEquippedCount();
		break;
	case FORM_TYPE_AMMO:
		count = 0;
		break;
	}
	fTotal += (float)count * fweight;
	return BSContainer::kContinue;
}
}   // namespace f4m_140de5c60

// @f4 0x140de5d50
namespace f4m_140de5d50 {
struct Context;
struct Arg;

// src: reasoned name
struct Object {
    char unknown000[0x18];
    uint32_t kind;
};

void FUN_140f5de90(Object* object);

// Handles objects of kind 4; always continues.
int FUN_140de5d50(Context* context, Arg* arg, Object** slot)
{
    Object* object = *slot;
    if (object->kind == 4)
        FUN_140f5de90(object);
    return 1;
}
}   // namespace f4m_140de5d50

// @f4 0x140de5d70
namespace f4m_140de5d70 {
struct RefCounted_140de5d70 {
    void** vtbl;
    long refCount;
};

struct Entry_140de5d70 {
    uint8_t pad00[0x18];
    uint32_t type;              // 0x18
    uint32_t bits;              // 0x1c
};

struct Manager_140de5d70;

struct Form_140de5d70 {
    uint8_t pad00[0x20];
    RefCounted_140de5d70 refObj;
    uint8_t pad30[0x300 - 0x30];
    Manager_140de5d70* manager; // 0x300
};

struct SmartRef_140de5d70 {
    Form_140de5d70* ptr;
};

struct Handle_140de5d70 {
    uint32_t handle;
};

extern "C" void __fastcall FUN_140023740(Handle_140de5d70* handle, SmartRef_140de5d70* out);
Entry_140de5d70* FUN_140e46370(Manager_140de5d70* manager, uint64_t key);
void FUN_140e3ce50(Manager_140de5d70* manager);
extern const float DAT_142c4b1f4;

union FloatBits_140de5d70 {
    float f;
    uint32_t u;
};

struct Source_140de5d70 {
    uint64_t key;               // 0x00

    bool FUN_140de5d70(Handle_140de5d70* handle);
};

bool Source_140de5d70::FUN_140de5d70(Handle_140de5d70* handle)
{
    SmartRef_140de5d70 ref;
    ref.ptr = 0;
    FUN_140023740(handle, &ref);
    Form_140de5d70* form = ref.ptr;
    if (form) {
        if (form->manager) {
            Entry_140de5d70* entry = FUN_140e46370(form->manager, key);
            if (entry) {
                FloatBits_140de5d70 v;
                v.f = DAT_142c4b1f4;
                entry->type = 4;
                entry->bits = v.u;
                FUN_140e3ce50(form->manager);
            }
        }
        RefCounted_140de5d70* rc = &form->refObj;
        if ((_InterlockedExchangeAdd(&rc->refCount, -1) - 1 & 0x3ff) == 0) {
            typedef void (__fastcall *Fn)(void*);
            (*(Fn**)rc)[1](rc);
        }
    }
    return true;
}
}   // namespace f4m_140de5d70

// @f4 0x140de5e40
namespace f4m_140de5e40 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140de5e40(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg1);
        (*reinterpret_cast<void (***)(char*)>(arg1))[16](arg1);
    }
    return true;
}
}   // namespace f4m_140de5e40

// @f4 0x140de5e60
namespace f4m_140de5e60 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned char u10;
};

unsigned __int64 FUN_14057e010(unsigned __int64);
unsigned char FUN_140dc6770(unsigned __int64, unsigned __int64);

unsigned int FUN_140de5e60(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = FUN_14057e010(auiArg1);
	unsigned __int64 v0 = r0;
	unsigned char r1 = FUN_140dc6770(v0, apThis->u8);
	apThis->u10 = apThis->u10 | (unsigned char)r1;
	return 1;
}
}   // namespace f4m_140de5e60

// @f4 0x140de5e90
namespace f4m_140de5e90 {
struct Source { char unknown000[0x1c]; uint32_t flags; };
struct Result { char unknown000[8]; bool enabled; };

// Enabled unless bit 21 is set; returns the result.
int FUN_140de5e90(Result* out, const Source* source) { out->enabled = !((source->flags >> 21) & 1); return out->enabled ? 1 : 0; }
}   // namespace f4m_140de5e90

// @f4 0x140de5eb0
namespace f4m_140de5eb0 {
// Forward declarations
struct Actor;

// BSTTuple<TESBoundObject*, SecondData> // src: PDB 1.10.155
struct BSTTuple_TESBoundObject_SecondData
{
	TESBoundObject* First;
	union SecondData
	{
		void* pExtra;
		unsigned int uiStackID;
	} Second;
};

// BGSObjectInstance // src: PDB 1.10.155
struct BGSObjectInstance
{
	void* pObject;
	void* spInstanceData; // BSTSmartPointer<TBO_InstanceData>, just the raw pointer
};

// TBO_InstanceData (minimal) // src: PDB 1.10.155
struct TBO_InstanceData
{
	void** __vftable;
	long refCount; // +0x08, BSIntrusiveRefCounted
};

// HandleOutfitItemsFunctor (base) // src: PDB 1.10.155
// Disassembly: [rbx+0x30] = rInventoryOwner pointer, [rbx+0x40] = bQueueItem byte
struct HandleOutfitItemsFunctor
{
	void* __vftable; // +0x00
	char pad8[0x28]; // OutfitObjectCollectionA
	TESObjectREFR* rInventoryOwner; // +0x30
	char pad38[0x8]; // uiStackIndex + uiOutfitID
};

// EquipActorOutfitItemsFunctor // src: PDB 1.10.155
struct EquipActorOutfitItemsFunctor : HandleOutfitItemsFunctor
{
	bool bQueueItem; // +0x40
};

// Extern declarations for callees
void FUN_1402f7b50(BGSObjectInstance* instance, TESBoundObject* object, void* extraData); // BGSObjectInstance ctor
void FUN_140e1bcd0( // ActorEquipManager::EquipObject
	void* pActorEquipManager,
	Actor* pInventoryOwner,
	BGSObjectInstance* pObject,
	unsigned int uiStackID,
	unsigned int count,
	void* a6,
	bool bQueueItem,
	bool a8,
	bool a9,
	bool a10,
	bool a11);

extern void* DAT_1459d75c8; // ActorEquipManager singleton pointer

// EquipActorOutfitItemsFunctor::operator() // src: PDB 1.10.155
__int64 __fastcall FUN_140de5eb0(
	EquipActorOutfitItemsFunctor* const thisPtr,
	const BSTTuple_TESBoundObject_SecondData* arTuple)
{
	BGSObjectInstance arObject;
	Actor* pInventoryOwner;

	FUN_1402f7b50(&arObject, arTuple->First, nullptr);
	pInventoryOwner = nullptr;
	if (thisPtr->rInventoryOwner->cFormType == 65)
		pInventoryOwner = (Actor*)thisPtr->rInventoryOwner;

	FUN_140e1bcd0(
		DAT_1459d75c8,
		pInventoryOwner,
		&arObject,
		arTuple->Second.uiStackID,
		1u,
		nullptr,
		thisPtr->bQueueItem,
		false,
		false,
		false,
		false);

	TBO_InstanceData* pPtr = (TBO_InstanceData*)arObject.spInstanceData;
	if (pPtr != nullptr && _InterlockedDecrement(&pPtr->refCount) == 0)
	{
		((void(__fastcall*)(TBO_InstanceData*, __int64))pPtr->__vftable[0])(pPtr, 1);
	}
	return 1;
}
}   // namespace f4m_140de5eb0

// @f4 0x140de5f50
namespace f4m_140de5f50 {
void FUN_140400fb0();

void FUN_140de5f50(void)
{
    FUN_140400fb0();
    return;
}
}   // namespace f4m_140de5f50

// @f4 0x140de5f60
namespace f4m_140de5f60 {
// src: PC_PDB_2019 0x140de5f60
// `anonymous namespace'::FindActorsToRespondToCrimeinHighListVisitor::operator() (Game/AI/Actor.cpp): for each
// high-process actor, an awake bystander that is not the criminal, not commanded and not otherwise excluded is told
// to detect the criminal (and the victim, when the victim is an actor) and is collected as a crime responder.

// src: PC_PDB_2019 (BSUntypedPointerHandle<21, 5>, BSPointerHandle<T>)
template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    bool operator==(const BSUntypedPointerHandle& arOther) const { return iBits == arOther.iBits; }

    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class Actor;

extern const BSPointerHandle<Actor> DAT_1438cce04;   // the null handle

// src: modding community (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;     // 08
};

// src: PC_PDB_2019 (BSHandleRefObject: the low 10 bits of the count are references)
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if ((count & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    // Takes over a reference the caller already holds.
    struct Adopted {
        explicit Adopted(T* apObject) : pObject(apObject) {}
        T* pObject;
    };
    NiPointer(Adopted aObject) : m_pObject(aObject.pObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm {
public:
    virtual ~TESForm();
    virtual void DeleteThis();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    virtual void VirtualSlot190();
    virtual void VirtualSlot191();
    virtual bool IsInFaction192(bool abCheck);     // slot 192 (reasoned: an exclusion test taking a flag)

    Actor* AsActor() { return cFormType == 0x41 ? (Actor*)this : 0; }
    bool IsDisabled() const { return ((uiFormFlags >> 11) & 1) != 0; }

    char unk08[0x10 - 0x08];
    uint32_t uiFormFlags;       // 10
    uint32_t uiFormID;          // 14
    uint16_t usInGameFormFlags; // 18
    uint8_t cFormType;          // 1a
};

enum DETECTION_PRIORITY {
    kDetectionPriority5 = 5
};

class AIProcess {
public:
    BSPointerHandle<Actor> GetCommandingActor() const;
};

// src: modding community (ActorState flags)
struct ActorStateFlags {
    uint32_t moveMode : 14;
    uint32_t flyState : 3;
    uint32_t lifeState : 4;
    uint32_t knockState : 4;
    uint32_t meleeAttackState : 3;
    uint32_t talkingToPlayer : 1;
    uint32_t forceRun : 1;
    uint32_t forceSneak : 1;
    uint32_t headTracking : 1;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor : public TESObjectREFR {
public:
    bool IsBeingRidden() const;
    int RequestDetectionLevel(Actor* apTarget, DETECTION_PRIORITY ePriority);

    bool GetBoolBit26() const { return ((uiBoolBits >> 26) & 1) != 0; }
    bool GetBoolBit31() const { return ((uiBoolBits >> 31) & 1) != 0; }

    char unk030[0x130 - 0x30];
    ActorStateFlags kStateFlags;    // 130
    char unk134[0x2d0 - 0x134];
    uint32_t uiBoolBits;            // 2d0
    char unk2d4[0x300 - 0x2d4];
    AIProcess* currentProcess;      // 300
};

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer: the out pointer receives a reference.
bool FUN_140023870(const BSPointerHandle<Actor>& arHandle, Actor*& arpActor) throw();

inline NiPointer<Actor>::Adopted LookupActor140de5f60(const BSPointerHandle<Actor>& arHandle)
{
    Actor* pActor = 0;
    FUN_140023870(arHandle, pActor);
    return NiPointer<Actor>::Adopted(pActor);
}

// BSTArray<BSPointerHandle<Actor>, BSScrapArrayAllocator>::Add
struct ActorHandleScrapArray;
unsigned int FUN_14054d9b0(ActorHandleScrapArray* apArray, const BSPointerHandle<Actor>& arHandle);

inline bool HasNoCommander140de5f60(const AIProcess* apProcess)
{
    BSPointerHandle<Actor> hCommander = apProcess->GetCommandingActor();
    return hCommander == DAT_1438cce04;
}

namespace {

struct FindActorsToRespondToCrimeinHighListVisitor {
    bool operator()(const BSPointerHandle<Actor>& hActor) throw();

    ActorHandleScrapArray* pResponders;    // 00
    Actor* pCriminal;                       // 08
    TESForm* pVictim;                       // 10
};

bool FindActorsToRespondToCrimeinHighListVisitor::operator()(const BSPointerHandle<Actor>& hActor) throw()
{
    NiPointer<Actor> spActor(LookupActor140de5f60(hActor));
    Actor* pActor = spActor.m_pObject;
    if (pActor) {
        if (!pActor->IsBeingRidden() && pActor->kStateFlags.lifeState != 3 && !pActor->GetBoolBit31() &&
            pActor != pCriminal && !pActor->IsInFaction192(false) && !pActor->IsDisabled() &&
            (!pActor->currentProcess || HasNoCommander140de5f60(pActor->currentProcess)) &&
            !pActor->GetBoolBit26()) {
            pActor->RequestDetectionLevel(pCriminal, kDetectionPriority5);
            if (pVictim->AsActor())
                pActor->RequestDetectionLevel(pVictim->AsActor(), kDetectionPriority5);
            FUN_14054d9b0(pResponders, hActor);
        }
    }
    return true;
}

}
}   // namespace f4m_140de5f60
