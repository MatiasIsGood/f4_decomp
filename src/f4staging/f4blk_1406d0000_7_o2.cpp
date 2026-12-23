// src/f4staging/f4blk_1406d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1406d7350
namespace f4m_1406d7350 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406d7350(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406d7350

// @f4 0x1406d7380
namespace f4m_1406d7380 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406d7380(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406d7380

// @f4 0x1406d7580
namespace f4m_1406d7580 {
struct SmartPtr_14000ac90 {
    void* ptr;
};

bool ResolveHandle_14000ac90(const unsigned int* handle, SmartPtr_14000ac90& out);

struct RefCountBase {
    void** vtable;
    uint32_t refCount;
};

template <int N>
struct VTablePad : VTablePad<N - 1> {
    virtual void pad(char (*)[N]) {}
};

template <>
struct VTablePad<0> {
    virtual void pad() {}
};

struct TESForm : VTablePad<191> {
    uint64_t field08;
    uint32_t flags;
    uint32_t field14;
    uint64_t field18;
    RefCountBase refBase;

    virtual bool ShouldRemove(bool arg);

    bool IsDisabled() const { return (flags >> 0xB) & 1; }
    bool IsDeleted() const { return (flags >> 0x5) & 1; }
};

struct FleeProcedure {
    uint64_t field00[12];
    uint16_t field60;
    uint8_t flag62;
};

struct FleeFleeLambda {
    FleeProcedure* procedure;

    int FUN_1406d7580(const unsigned int* arIter, bool& abRemove);
};

int FleeFleeLambda::FUN_1406d7580(const unsigned int* arIter, bool& abRemove)
{
    int remove = 0;
    SmartPtr_14000ac90 spref;
    spref.ptr = nullptr;

    ResolveHandle_14000ac90(arIter, spref);
    TESForm* form = static_cast<TESForm*>(spref.ptr);
    if (!form || form->IsDisabled())
        remove = 1;
    else if ((procedure->flag62 != 0 && form->ShouldRemove(false)) || form->IsDeleted())
        remove = 1;
    abRemove = *reinterpret_cast<bool*>(&remove);

    if (form) {
        RefCountBase* ref = &form->refBase;
        long previous = _InterlockedExchangeAdd(reinterpret_cast<long*>(&ref->refCount), -1);
        uint32_t remaining = static_cast<uint32_t>(previous) - 1;
        if ((remaining & 0x3FF) == 0) {
            typedef void(__cdecl* DestructorFn)(RefCountBase*);
            DestructorFn destroy = reinterpret_cast<DestructorFn>(ref->vtable[1]);
            destroy(ref);
        }
    }
    return 1;
}
}   // namespace f4m_1406d7580

// @f4 0x1406d7640
namespace f4m_1406d7640 {
struct BSFixedString_1406d7640 {
    const char* data;
};

struct _Obj_1406d7640 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406d7640 {
    void** vtbl;
    _Obj_1406d7640* GetObj() {
        typedef _Obj_1406d7640* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406d7640 {
    const char* key;
    _Val_1406d7640* val;
    _Entry_1406d7640* next;
};

extern "C" {
    extern BSFixedString_1406d7640 DAT_145a03110;
    void FUN_141b10830(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406d7640 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406d7640* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406d7640* entries;

    _Entry_1406d7640* Find(uint32_t h, const BSFixedString_1406d7640& key) {
        _Entry_1406d7640* res = 0;
        if (entries) {
            _Entry_1406d7640* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" _Table_1406d7640* FUN_140012080();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406d7640() {
    _Table_1406d7640* tbl = FUN_140012080();
    const BSFixedString_1406d7640& k = DAT_145a03110;
    uint32_t h;
    FUN_141b10830(&h, k.data, 0);
    _Entry_1406d7640* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406d7640* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406d7640

// @f4 0x1406d7700
namespace f4m_1406d7700 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406d7700(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406d7700

// @f4 0x1406d7780
namespace f4m_1406d7780 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406d7780(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406d7780

// @f4 0x1406d7830
namespace f4m_1406d7830 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406d7830(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1406d7830

// @f4 0x1406d7880
namespace f4m_1406d7880 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406d7880(ManagedObject* const& object)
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
}   // namespace f4m_1406d7880

// @f4 0x1406d7900
namespace f4m_1406d7900 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406d7900(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406d7900

// @f4 0x1406d7920
namespace f4m_1406d7920 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406d7920(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406d7920

// @f4 0x1406d79b0
namespace f4m_1406d79b0 {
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
int FUN_1406d79b0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406d79b0

// @f4 0x1406d79f0
namespace f4m_1406d79f0 {
void FUN_1400115b0(void* apArg1);

int FUN_1406d79f0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1406d79f0

// @f4 0x1406d7a30
namespace f4m_1406d7a30 {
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
int FUN_1406d7a30(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406d7a30

// @f4 0x1406d7a60
namespace f4m_1406d7a60 {
extern "C" long _InterlockedIncrement(long* value);
extern "C" long _InterlockedDecrement(long* value);

struct SharedObject
{
    virtual void unknown000(int flag);
    long refCount;
};

struct SharedPointer
{
    SharedObject* object;
};

SharedPointer* FUN_1406d7a60(SharedPointer* destination, SharedPointer* source)
{
    SharedObject* newObject = source->object;
    SharedObject* oldObject = destination->object;
    if (newObject)
        _InterlockedIncrement(&newObject->refCount);
    destination->object = newObject;
    if (oldObject)
    {
        if (_InterlockedDecrement(&oldObject->refCount) == 0)
            oldObject->unknown000(1);
    }
    return destination;
}
}   // namespace f4m_1406d7a60

// @f4 0x1406d7aa0
namespace f4m_1406d7aa0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** FUN_1406d7aa0(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->iRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace f4m_1406d7aa0

// @f4 0x1406d7ce0
namespace f4m_1406d7ce0 {
extern "C" int FUN_1406d73c0(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array_1406d7ce0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter_1406d7ce0 {
    uint32_t* ptr;
    UInt32EndIter_1406d7ce0(const UInt32Array_1406d7ce0* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter_1406d7ce0() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt32Array_1406d7ce0::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter_1406d7ce0(this).ptr && result == 1) {
        removeItem = false;
        result = FUN_1406d73c0(ctx, it, &removeItem);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_1406d7ce0

// @f4 0x1406d7e50
namespace f4m_1406d7e50 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142cf41b8[];
extern const void* const DAT_142cf41d8[];

struct FixedString1406d7e50 {
    const char* data;
};

struct FactoryManager1406d7e50 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager1406d7e50* FUN_140012080();
// Register a creator under a name.
void FUN_140012820(void* factories, const FixedString1406d7e50& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1406d7e50 {
    const void* const* vftable;

    AutoRegisterCreator1406d7e50* FUN_1406d7e50(const FixedString1406d7e50& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1406d7e50* AutoRegisterCreator1406d7e50::FUN_1406d7e50(const FixedString1406d7e50& name)
{
    vftable = DAT_142cf41b8;
    void* self = this;
    FUN_140012820(FUN_140012080()->factories, name, self);
    vftable = DAT_142cf41d8;
    return this;
}
}   // namespace f4m_1406d7e50

// @f4 0x1406d7ea0
namespace f4m_1406d7ea0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf41b8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_140012080(AutoRegisterFactory* object);
void FUN_140012820(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406d7ea0(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf41b8;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_140012080(object);
    FUN_140012820(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406d7ea0

// @f4 0x1406d7ef0
namespace f4m_1406d7ef0 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureFleeParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406d7ef0 {
    ParamArray_1406d7ef0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_1406d7ef0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406d7ef0 {
    ParamList_1406d7ef0() { flag = false; }

    ParamArray_1406d7ef0 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406d7ef0  params;  // 08
    uint32_t             unk28;   // 28
    uint64_t             unk30;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406d7ef0

// @f4 0x1406d7fa0
namespace f4m_1406d7fa0 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureFlee)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureFlee : public BGSProcedureBase
{
public:
    BGSProcedureFlee();
};

BGSProcedureFlee::BGSProcedureFlee()
{
}
}   // namespace f4m_1406d7fa0
