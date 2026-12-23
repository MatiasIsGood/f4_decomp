// src/f4staging/f4blk_1400a0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include <intrin.h>
#include <new>

// @f4 0x1400a2110
namespace f4m_1400a2110 {
// The primitive an ExtraPrimitive owns (deleted through its virtual destructor).
struct ExtraPrimitiveShape
{
	virtual ~ExtraPrimitiveShape();
};

// The vtables of ExtraPrimitive and of its base BSExtraData.
extern const void* DAT_142c525c8;
extern const void* DAT_142c4bdf0;

// ExtraPrimitive's layout: BSExtraData (vtable, next, type) then the owned primitive at +0x18.
struct ExtraPrimitiveLayout
{
	const void* m_vtable;
	void* m_next;
	void* m_type;
	ExtraPrimitiveShape* m_primitive;

	void FUN_1400a2110();
};

// ExtraPrimitive's destructor, written out because the target must carry the FUN_ name: deletes the owned
// primitive, then leaves the object as a BSExtraData.
void ExtraPrimitiveLayout::FUN_1400a2110()
{
	m_vtable = &DAT_142c525c8;
	delete m_primitive;
	m_vtable = &DAT_142c4bdf0;
}
}   // namespace f4m_1400a2110

// @f4 0x1400a2160
namespace f4m_1400a2160 {
struct I { virtual void f0() = 0; virtual void f1(void*) = 0; };

bool FUN_1400a2160(void** a, I* b)
{
    b->f1(*a);
    return true;
}
}   // namespace f4m_1400a2160

// @f4 0x1400a2190
namespace f4m_1400a2190 {
// The object handed to the visitor (stand-in).
struct VisitTarget;

// A visitor whose third virtual takes the target.
struct TargetVisitor
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Visit(VisitTarget* a_target);
};

// A functor holding one target: hands it to the visitor and carries on.
struct VisitTargetFunctor
{
	VisitTarget* m_target;

	bool FUN_1400a2190(TargetVisitor& a_visitor);
};

bool VisitTargetFunctor::FUN_1400a2190(TargetVisitor& a_visitor)
{
	a_visitor.Visit(m_target);
	return true;
}
}   // namespace f4m_1400a2190

// @f4 0x1400a21c0
namespace f4m_1400a21c0 {
// The object handed to the visitor (stand-in).
struct VisitTarget;

// A visitor whose sixth virtual takes the target.
struct TargetVisitor
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual void Unk20();
	virtual void Visit(VisitTarget* a_target);
};

// A functor holding one target: hands it to the visitor and carries on.
struct VisitTargetFunctor
{
	VisitTarget* m_target;

	bool FUN_1400a21c0(TargetVisitor& a_visitor);
};

bool VisitTargetFunctor::FUN_1400a21c0(TargetVisitor& a_visitor)
{
	a_visitor.Visit(m_target);
	return true;
}
}   // namespace f4m_1400a21c0

// @f4 0x1400a21e0
namespace f4m_1400a21e0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1400a21e0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1400a21e0

// @f4 0x1400a2210
namespace f4m_1400a2210 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1400a2210(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1400a2210

// @f4 0x1400a2280
namespace f4m_1400a2280 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1400a2280(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1400a2280

// @f4 0x1400a22b0
namespace f4m_1400a22b0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1400a22b0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1400a22b0

// @f4 0x1400a22e0
namespace f4m_1400a22e0 {
extern "C" void FUN_14008e0d0(void* a, void* b, void* c, int d);
int FUN_1400a22e0(void** a, void* b, void* c) {
    FUN_14008e0d0(*a, c, b, 0);
    return 1;
}
}   // namespace f4m_1400a22e0

// @f4 0x1400a2310
namespace f4m_1400a2310 {
// src: reasoned name (the filter ExtraDataList::CompareListForContainer hands to CompareList)
// Tells whether this kind of extra data counts when two items in a container are compared.
bool ShouldCompareForContainer(const BSExtraData* extra)
{
    bool counts = true;
    if (extra->cEtype == 0x24 || extra->cEtype == 0x49 || extra->cEtype == 0x70)
        counts = false;
    return counts;
}
}   // namespace f4m_1400a2310

// @f4 0x1400a2330
namespace f4m_1400a2330 {
// src: reasoned name (the filter ExtraDataList::CompareListForUI hands to CompareList)
// Tells whether this kind of extra data counts when two items are compared for the menus.
bool ShouldCompareForUI(const BSExtraData* extra)
{
    if (!extra)
        return false;

    // these kinds never make two items look different
    switch (extra->cEtype)
    {
    case 0x0b:     // ExtraPersistentCell
    case 0x0c:     // ExtraKeywords
    case 0x0e:     // ExtraStartingPosition
    case 0x1c:     // ExtraReferenceHandles
    case 0x20:     // ExtraOriginalReference
    case 0x21:     // ExtraOwnership
    case 0x22:     // ExtraGlobal
    case 0x23:     // ExtraRank
    case 0x24:     // ExtraCount
    case 0x27:     // ExtraTimeLeft
    case 0x2e:     // ExtraLeveledItem
    case 0x2f:     // ExtraScale
    case 0x48:     // ExtraStartingWorldOrCell
    case 0x49:     // ExtraFavorite
    case 0x88:     // ExtraAliasInstanceArray
    case 0x8c:     // ExtraPromotedRef
    case 0x8e:     // ExtraOutfitItem
    case 0x95:     // ExtraFromAlias
    case 0x96:     // ExtraShouldWear
    case 0x9f:     // ExtraUniqueID
    case 0xa0:     // ExtraFlags
        return false;
    }

    // of the remaining kinds only these count
    switch (extra->cEtype)
    {
    case 0x0b:     // ExtraPersistentCell
    case 0x0c:     // ExtraKeywords
    case 0x0e:     // ExtraStartingPosition
    case 0x1c:     // ExtraReferenceHandles
    case 0x21:     // ExtraOwnership
    case 0x22:     // ExtraGlobal
    case 0x23:     // ExtraRank
    case 0x25:     // ExtraHealth
    case 0x27:     // ExtraTimeLeft
    case 0x28:     // ExtraCharge
    case 0x2e:     // ExtraLeveledItem
    case 0x2f:     // ExtraScale
    case 0x35:     // BGSObjectInstanceExtra
    case 0x3d:     // ExtraCannotWear
    case 0x3e:     // ExtraPoison
    case 0x46:
    case 0x48:     // ExtraStartingWorldOrCell
    case 0x49:     // ExtraFavorite
    case 0x88:     // ExtraAliasInstanceArray
    case 0x8c:     // ExtraPromotedRef
    case 0x8e:     // ExtraOutfitItem
    case 0x95:     // ExtraFromAlias
    case 0x96:     // ExtraShouldWear
    case 0x99:     // ExtraTextDisplayData
    case 0x9b:     // ExtraEnchantment
    case 0x9f:     // ExtraUniqueID
    case 0xa0:     // ExtraFlags
    case 0xba:     // ExtraInstanceData
    case 0xc9:     // ExtraModRank
        return true;
    case 0x91:     // ExtraLightData
        return false;
    }
    return false;
}
}   // namespace f4m_1400a2330

// @f4 0x1400a2500
namespace f4m_1400a2500 {
// Handle-counted base embedded in references at +0x20; the low 10 bits of the count are the reference count.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

class TESObjectREFR
{
public:
    uint8_t unk00[0x20];
    BSHandleRefObject handleRefObject;
};

struct ObjectRefPointer
{
    TESObjectREFR* object;

    void Release()
    {
        if (object)
            object->handleRefObject.DecRefCount();
    }
};

void FUN_14000ab60(const uint32_t& handle, ObjectRefPointer& out);
bool FUN_1403f4da0(TESObjectREFR* ref);

bool FUN_1400a2500(const uint32_t& handle)
{
    ObjectRefPointer ref = { 0 };
    FUN_14000ab60(handle, ref);
    ObjectRefPointer held = ref;
    bool result = !held.object || FUN_1403f4da0(held.object);
    held.Release();
    return result;
}
}   // namespace f4m_1400a2500

// @f4 0x1400a2800
namespace f4m_1400a2800 {
// The game's shared memory heap and its mode word. The heap object is only ever passed by
// address here; the mode word decides whether the heap needs a refresh before allocating.
struct MemHeap {
};
extern MemHeap DAT_1438cc980;
extern int DAT_1438cce00;

// Allocator and heap helpers, and the owner-side hooks this function calls.
void* FUN_141b0efd0(MemHeap* heap, int size, int a3, int a4);
void FUN_141b0f450(MemHeap* heap, int* state);

struct Owner;
struct ExtraPortalRefData;

ExtraPortalRefData* FUN_1400436a0(Owner* a1, unsigned char tag);
void FUN_140042fa0(Owner* a1, ExtraPortalRefData* obj);

// The shared fields every extra-data entry carries, initialized by the base constructor.
struct ExtraRefDataBase {
    void* field08;          // +0x08
    unsigned short field10; // +0x10
    unsigned char field12;  // +0x12
    ExtraRefDataBase();
};

// The portal-ref entry itself: its target-slot pointer and its own dispatch table.
struct ExtraPortalRefData : ExtraRefDataBase {
    virtual void V1();
    void* field18;          // +0x18
    ExtraPortalRefData();
};

ExtraPortalRefData::ExtraPortalRefData() : ExtraRefDataBase(), field18(0) {
}

ExtraRefDataBase::ExtraRefDataBase() : field08(0), field10(0), field12(0x73) {
}

// Returns the owner's portal-ref entry, creating it on the shared heap when missing: the
// entry is allocated, constructed, and handed to the owner. Then it makes sure the entry's
// target slot exists - an 8-byte block from the shared heap holding a null pointer, or nothing
// when the heap is out of memory - and returns whatever the slot holds.
void* FUN_1400a2800(Owner* a1) {
    ExtraPortalRefData* obj = FUN_1400436a0(a1, 0x73);
    if (obj == 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        obj = (ExtraPortalRefData*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
        if (obj != 0) {
            new ((void*)obj) ExtraPortalRefData();
        } else {
            obj = 0;
        }
        FUN_140042fa0(a1, obj);
    }
    void* target = obj->field18;
    if (target == 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        target = FUN_141b0efd0(&DAT_1438cc980, 8, 0, 0);
        if (target != 0) {
            *(void**)target = 0;
        } else {
            target = 0;
        }
        obj->field18 = target;
    }
    return target;
}
}   // namespace f4m_1400a2800

// @f4 0x1400a2ac0
namespace f4m_1400a2ac0 {
struct InventoryOwner;
struct InventoryEntry;
struct ExtraDataList;

struct ObjectReference
{
    uint8_t referenceState[0x100];
    ExtraDataList* extras;
};

struct ReferenceHandle
{
    uint32_t value;
};

struct InventoryVisitor
{
    InventoryOwner* owner;
    const ReferenceHandle* handle;

    uint32_t FUN_1400a2ac0(InventoryEntry* entry, ObjectReference* target);
};

ObjectReference* FUN_14008dc80(InventoryOwner* owner, InventoryEntry* entry, bool create);
void FUN_14008df50(ExtraDataList* extras, const ReferenceHandle* handle, InventoryEntry* entry);

uint32_t InventoryVisitor::FUN_1400a2ac0(InventoryEntry* entry, ObjectReference* target)
{
    if (target && FUN_14008dc80(owner, entry, true) != target)
    {
        ReferenceHandle copy = *handle;
        FUN_14008df50(target->extras, &copy, entry);
    }
    return 1;
}
}   // namespace f4m_1400a2ac0

// @f4 0x1400a2b40
namespace f4m_1400a2b40 {
struct LookupSource;
struct LookupKey;
struct EntryTarget;

// The object a visited entry belongs to; what is applied goes to the object at +0x100 (earlier fields not known here).
struct VisitedOwner
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	void* unk98;
	void* unkA0;
	void* unkA8;
	void* unkB0;
	void* unkB8;
	void* unkC0;
	void* unkC8;
	void* unkD0;
	void* unkD8;
	void* unkE0;
	void* unkE8;
	void* unkF0;
	void* unkF8;
	EntryTarget* m_target;
};

LookupKey* FUN_140411410(LookupSource* a_source, void** a_scratch);
void FUN_14008dda0(EntryTarget* a_target, LookupKey* a_key, void* a_value);

// A functor over (value, owner) pairs: for each owner, looks the key up from its source and applies the value to the
// owner's target; always carries on.
struct ApplyFunctor
{
	LookupSource* m_source;

	int FUN_1400a2b40(void* a_value, VisitedOwner* a_owner);
};

int ApplyFunctor::FUN_1400a2b40(void* a_value, VisitedOwner* a_owner)
{
	if (a_owner)
	{
		EntryTarget* target = a_owner->m_target;
		void* scratch;
		FUN_14008dda0(target, FUN_140411410(m_source, &scratch), a_value);
	}
	return 1;
}
}   // namespace f4m_1400a2b40

// @f4 0x1400a2c90
namespace f4m_1400a2c90 {
extern "C" {
void* FUN_140411410(void* source, void** result);
void FUN_14008df50(void* receiver, void* value, uint32_t flags);
}

// src: reasoned name
int ResolveAndApplyToReceiver(void** source, void*, const void* context)
{
    if (context) {
        void* result;
        void* receiver = *reinterpret_cast<void* const*>(
            static_cast<const uint8_t*>(context) + 0x100);
        void* value = FUN_140411410(*source, &result);
        FUN_14008df50(receiver, value, 0);
    }
    return 1;
}
}   // namespace f4m_1400a2c90

// @f4 0x1400a2d20
namespace f4m_1400a2d20 {
// The object whose 0x100 field is the dispatch target.
struct DispatchTarget {
    char pad[0x100];
    void* handler;
};

// Source object: a pointer-sized handle at offset zero.
struct SourceHandle {
    void* handle;
};

bool FUN_1400ba410(void* param);
void* FUN_140411410(void* self, void* out);
void FUN_14008df50(void* self, void* value, void* reserved);
void FUN_140098db0(void* self, void* handle);

// Executes or skips a deferred operation on the dispatch target.  src: reasoned name
int FUN_1400a2d20(SourceHandle* source, void* param, DispatchTarget* target)
{
    if (target == 0)
        return 1;

    if (!FUN_1400ba410(param)) {
        char scratch[8];
        void* handler = target->handler;
        void* result = FUN_140411410(source->handle, scratch);
        FUN_14008df50(handler, result, 0);
    }
    FUN_140098db0(target->handler, source->handle);
    return 1;
}
}   // namespace f4m_1400a2d20

// @f4 0x1400a2eb0
namespace f4m_1400a2eb0 {
extern void* FUN_140411410(void* context, void** value);
extern void FUN_14008dda0(void* owner, void* value, void* argument);

// src: reasoned name; resolves a context value and dispatches it through an optional object's owner.
int DispatchResolvedValueToObjectOwner(void** context, void* argument, void* object)
{
    if (object) {
        void* owner = *reinterpret_cast<void**>(static_cast<char*>(object) + 0x100);
        void* value;
        void* resolved = FUN_140411410(*context, &value);
        FUN_14008dda0(owner, resolved, argument);
    }
    return 1;
}
}   // namespace f4m_1400a2eb0

// @f4 0x1400a2f10
namespace f4m_1400a2f10 {
struct Reference
{
    virtual ~Reference();
    long references;
    uint32_t state;
    uint32_t handle;
};

struct OwnedReference
{
    Reference* object;

    void Release()
    {
        Reference* previous = object;
        if (previous && _InterlockedDecrement(&previous->references) == 0)
        {
            delete previous;
        }
    }
};

struct HandleOwner
{
    void* handleSource;
};

const uint32_t* FUN_140d89690(void* source, uint32_t* handle);
void FUN_140f1c950(Reference* object);

struct ReferenceVisitor
{
    HandleOwner* owner;
    uint32_t FUN_1400a2f10(OwnedReference& reference);
};

uint32_t ReferenceVisitor::FUN_1400a2f10(OwnedReference& reference)
{
    if (Reference* object = reference.object)
    {
        uint32_t currentHandle;
        const uint32_t referenceHandle = object->handle;
        if (referenceHandle == *FUN_140d89690(owner->handleSource, &currentHandle))
        {
            FUN_140f1c950(reference.object);
        }
    }
    reference.Release();
    return 1;
}
}   // namespace f4m_1400a2f10
