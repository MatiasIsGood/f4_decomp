// src/f4staging/f4blk_1406b0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1406b1110
namespace f4m_1406b1110 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406b1110(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406b1110

// @f4 0x1406b1160
namespace f4m_1406b1160 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1406b1160(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406b1160

// @f4 0x1406b11c0
namespace f4m_1406b11c0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406b11c0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406b11c0

// @f4 0x1406b11f0
namespace f4m_1406b11f0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406b11f0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406b11f0

// @f4 0x1406b1210
namespace f4m_1406b1210 {
// Private declarations: the shared headers do not define these yet.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    volatile long refCount;
};

class ExtraDataList;
class BGSPrimitive;

class TESForm {
public:
    virtual ~TESForm();
    uint32_t formFlags;
    uint32_t formID;
    uint64_t sourceFiles;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t formPad;
    uint32_t formExtra;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint64_t fields_30[26];
    ExtraDataList* extraDataList;
};

class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
};

class TESQuest;
class BGSPackageDataList;

struct AIWorldLocationContext {
    TESObjectREFR* rUser;
    const BGSPackageDataList* rPackageData;
    const TESQuest* pQuest;
};

struct AITargetContext {
    TESObjectREFR* rUser;
    const TESQuest* pQuest;
};

struct ObjectHandle {
    uint32_t value;
    ObjectHandle() throw() : value(0) {}
};

struct SmartRef {
    TESObjectREFR* ptr;
    SmartRef() throw() : ptr(0) {}
    explicit SmartRef(TESObjectREFR* p) throw() : ptr(p)
    {
        if (ptr) _InterlockedIncrement(&static_cast<BSHandleRefObject*>(ptr)->refCount);
    }
    ~SmartRef() throw()
    {
        if (ptr) {
            BSHandleRefObject* object = ptr;
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0) object->DeleteThis();
        }
    }
    explicit SmartRef(const ObjectHandle& handle) throw();
    operator bool() const { return ptr != 0; }
};


bool FUN_14000ac90(const ObjectHandle& handle, SmartRef& out) throw();

inline SmartRef::SmartRef(const ObjectHandle& handle) throw() : ptr(0) { FUN_14000ac90(handle, *this); }

class PackageTarget {
public:
    ObjectHandle FUN_1407293f0(AITargetContext& context) const throw();
};


BGSPrimitive* FUN_140093a10(const ExtraDataList* list) throw();
IAIWorldLocation* FUN_140009570(const SmartRef& ref) throw();
IAIWorldLocation* FUN_14000be80(const SmartRef& ref, float radius) throw();

class BGSPackageDataRef {
public:
    uint64_t fields_08[2];
    PackageTarget* target;
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext& arContext) const;
};

extern float DAT_14371b438;
float FUN_14047e610(const TESObjectREFR* ref) throw();

// Files allocations under a memory context for the lifetime of the object.
struct MemoryContextScope {
    uint32_t previous;
    explicit MemoryContextScope(uint32_t context) throw() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() throw() { DAT_146a8c9c0 = previous; }
};

// src: PC_PDB_2019 0x1406b1210
const IAIWorldLocation* BGSPackageDataRef::AllocateLocation(AIWorldLocationContext& arContext) const
{
    MemoryContextScope memoryContext(0x70);
    SmartRef spUser(arContext.rUser);
    AITargetContext targContext = { arContext.rUser, arContext.pQuest };
    SmartRef spRef(target->FUN_1407293f0(targContext));
    float radius = DAT_14371b438;
    IAIWorldLocation* result;
    if (spRef) {
        TESObjectREFR* ref = spRef.ptr->formType == 0x41 ? spRef.ptr : 0;
        if (ref) radius += FUN_14047e610(spRef.ptr);
    }
    if (spRef && FUN_140093a10(spRef.ptr->extraDataList)) {
        result = FUN_140009570(spRef);
    } else {
        const SmartRef& location = spRef ? spRef : spUser;
        result = FUN_14000be80(location, radius);
    }
    return result;
}
}   // namespace f4m_1406b1210

// @f4 0x1406b1380
namespace f4m_1406b1380 {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

void FUN_1407293f0(unsigned __int64);

unsigned __int64 FUN_1406b1380(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1407293f0(apThis->u18);
	return auiArg1;
}
}   // namespace f4m_1406b1380

// @f4 0x1406b1430
namespace f4m_1406b1430 {
// src: RTTI .?AVBGSPackageDataRef@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRef {
public:
    virtual uint32_t FUN_1406b1430();  // vtable slot 6
    virtual bool FUN_1406b14c0();  // vtable slot 8
    virtual void FUN_1406b14d0();  // vtable slot 9
    virtual uint32_t FUN_1406b14e0();  // vtable slot 10
};

// Returns the constant 1 for this class.
uint32_t BGSPackageDataRef::FUN_1406b1430()
{
    return 1;
}
}   // namespace f4m_1406b1430

// @f4 0x1406b1440
namespace f4m_1406b1440 {
struct Handle {
    uint32_t value;
};

struct HandleRefCount {
    virtual ~HandleRefCount();
    virtual void DeleteThis();

    volatile long count;

    void Release()
    {
        if (!(_InterlockedDecrement(&count) & 0x3ff))
            DeleteThis();
    }
};

struct Reference {
    uint64_t formState[4];
    HandleRefCount handleRefCount;
};

struct ReferencePointer {
    Reference* object;

    void Release()
    {
        if (object)
            object->handleRefCount.Release();
    }
};

struct Alias;
struct AliasContext;

struct AliasCondition {
    void* conditionType;
    void* conditionData;
    void* next;
    Alias* alias;
};

const Handle* FUN_1407293f0(const Alias*, Handle*, const AliasContext*);
bool FUN_14000ac90(const Handle*, ReferencePointer*);

bool FUN_1406b1440(const AliasCondition* condition, const AliasContext* context, const Reference* expected)
{
    Handle handleStorage;
    const Handle* handle = FUN_1407293f0(condition->alias, &handleStorage, context);
    ReferencePointer resolved = {0};
    FUN_14000ac90(handle, &resolved);
    ReferencePointer reference = resolved;
    const bool matches = reference.object && reference.object == expected;
    reference.Release();
    return matches;
}
}   // namespace f4m_1406b1440

// @f4 0x1406b14c0
namespace f4m_1406b14c0 {
// src: RTTI .?AVBGSPackageDataRef@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRef {
public:
    virtual uint32_t FUN_1406b1430();  // vtable slot 6
    virtual bool FUN_1406b14c0();  // vtable slot 8
    virtual void FUN_1406b14d0();  // vtable slot 9
    virtual uint32_t FUN_1406b14e0();  // vtable slot 10
};

// Always answers false for this class.
bool BGSPackageDataRef::FUN_1406b14c0()
{
    return false;
}
}   // namespace f4m_1406b14c0

// @f4 0x1406b14d0
namespace f4m_1406b14d0 {
// src: RTTI .?AVBGSPackageDataRef@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRef {
public:
    virtual uint32_t FUN_1406b1430();  // vtable slot 6
    virtual bool FUN_1406b14c0();  // vtable slot 8
    virtual void FUN_1406b14d0();  // vtable slot 9
    virtual uint32_t FUN_1406b14e0();  // vtable slot 10
};

// Does nothing in this class.
void BGSPackageDataRef::FUN_1406b14d0()
{
}
}   // namespace f4m_1406b14d0

// @f4 0x1406b14e0
namespace f4m_1406b14e0 {
// src: RTTI .?AVBGSPackageDataRef@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRef {
public:
    virtual uint32_t FUN_1406b1430();  // vtable slot 6
    virtual bool FUN_1406b14c0();  // vtable slot 8
    virtual void FUN_1406b14d0();  // vtable slot 9
    virtual uint32_t FUN_1406b14e0();  // vtable slot 10
};

// Returns the constant 1 for this class.
uint32_t BGSPackageDataRef::FUN_1406b14e0()
{
    return 1;
}
}   // namespace f4m_1406b14e0

// @f4 0x1406b14f0
namespace f4m_1406b14f0 {
class TESObjectREFR;
class TESQuest;

extern const uint32_t DAT_1438cce04;    // invalid handle

struct HandleEntry
{
    uint32_t flags;         // bit 26 = in use, bits 21..25 = serial
    uint32_t pad;
    struct HandleObject* object;
};

struct HandleObject
{
    char pad00[8];
    uint32_t refCountAndIndex;  // 0x08: handle index in the upper bits
};

extern HandleEntry DAT_1438cd030[];

template <unsigned A, unsigned B>
class BSUntypedPointerHandle
{
public:
    uint32_t iBits;
};

template <class T, class Base>
class BSPointerHandle : public Base
{
public:
    BSPointerHandle() { this->iBits = DAT_1438cce04; }
    BSPointerHandle(const BSPointerHandle& o) { this->iBits = o.iBits; }
};

inline bool IsHandleValid(uint32_t handle)
{
    uint32_t index = handle & 0x1FFFFF;
    const HandleEntry* entry = &DAT_1438cd030[index];
    uint32_t flags = entry->flags;
    bool valid = false;
    if (((flags >> 26) & 1) && !((handle ^ flags) & 0x3E00000))
        valid = (entry->object->refCountAndIndex >> 11) == index;
    return valid;
}

class BGSPackageDataValidationContext
{
public:
    TESObjectREFR* rUser;
    const TESQuest* pQuest;
};

class AITargetContext
{
public:
    TESObjectREFR* rUser;
    const TESQuest* pQuest;
};

class PackageTarget
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetRef(AITargetContext& arContext) const;
};

class BGSPackageData
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual bool Validate(BGSPackageDataValidationContext& arContext) const;
};

class BGSPackageDataRef : public BGSPackageData
{
public:
    // src: PC_PDB_2019 0x1406b14f0
    virtual bool Validate(BGSPackageDataValidationContext& arContext) const;

    char pad08[8];
    PackageTarget* pData;       // 0x10
};

bool BGSPackageDataRef::Validate(BGSPackageDataValidationContext& arContext) const
{
    AITargetContext context;
    context.rUser = arContext.rUser;
    context.pQuest = arContext.pQuest;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href = pData->GetRef(context);
    return IsHandleValid(href.iBits);
}
}   // namespace f4m_1406b14f0

// @f4 0x1406b1570
namespace f4m_1406b1570 {
struct Object;
struct Arg3;
struct Local8;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Arg3
{
	unsigned int u0;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

unsigned int FUN_140729520(unsigned __int64);
unsigned int FUN_1407295b0(unsigned __int64);
void FUN_140729620(unsigned __int64, unsigned int);
void FUN_1407296f0(unsigned __int64, void*);

void FUN_1406b1570(Object* apThis, unsigned int auiArg1, void*, Arg3* apArg3)
{
	Local8 kLocal8;
	unsigned int r0 = FUN_140729520(apThis->u10);
	if ((unsigned int)r0 == 5)
	{
	unsigned int r1 = FUN_1407295b0(apThis->u10);
	if ((unsigned int)r1 == (unsigned int)auiArg1)
	{
	FUN_140729620(apThis->u10, 0);
	unsigned __int64 v0 = apThis->u10;
	kLocal8.u0 = apArg3->u0;
	FUN_1407296f0(v0, &kLocal8);
	}
	}
}
}   // namespace f4m_1406b1570

// @f4 0x1406b1720
namespace f4m_1406b1720 {
struct Part;
void FUN_140729bc0(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_1406b1720();
};

// Hands the part on when there is one.
void Owner::FUN_1406b1720()
{
    if (part)
        FUN_140729bc0(part);
}
}   // namespace f4m_1406b1720

// @f4 0x1406b1740
namespace f4m_1406b1740 {
// FUN_1406b1740: passes the call on to the object held at +0x10.
// src: reasoned (name unknown)
struct Inner_1406b1740 {
    uint64_t unk00;  // 00

    void FUN_140729fe0();
};

struct Object_1406b1740 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1406b1740* inner;  // 10

    void FUN_1406b1740();
};

void Object_1406b1740::FUN_1406b1740()
{
    inner->FUN_140729fe0();
}
}   // namespace f4m_1406b1740

// @f4 0x1406b1750
namespace f4m_1406b1750 {
// FUN_1406b1750: passes the call on to the object held at +0x10.
// src: reasoned (name unknown)
struct Inner_1406b1750 {
    uint64_t unk00;  // 00

    void FUN_14072a110();
};

struct Object_1406b1750 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1406b1750* inner;  // 10

    void FUN_1406b1750();
};

void Object_1406b1750::FUN_1406b1750()
{
    inner->FUN_14072a110();
}
}   // namespace f4m_1406b1750

// @f4 0x1406b1760
namespace f4m_1406b1760 {
// FUN_1406b1760: passes the call on to the object held at +0x10.
// src: reasoned (name unknown)
struct Inner_1406b1760 {
    uint64_t unk00;  // 00

    void FUN_14072a110();
};

struct Object_1406b1760 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1406b1760* inner;  // 10

    void FUN_1406b1760();
};

void Object_1406b1760::FUN_1406b1760()
{
    inner->FUN_14072a110();
}
}   // namespace f4m_1406b1760

// @f4 0x1406b1770
namespace f4m_1406b1770 {
struct SaveRecord;

struct LegacyPackedValue
{
    uint32_t kind;
    uint32_t value;
    uint32_t auxiliary;
};

struct PackedValue
{
    uint32_t kind;
    uint32_t value;
    uint32_t auxiliary;
    uint32_t additionalData;
};

struct DecodedValue
{
    uint64_t kind;
    uint64_t value;
    uint64_t auxiliary;
};

struct ValueReader
{
    void* dispatch;
    SaveRecord* record;
    void* context;
    DecodedValue* value;
};

uint32_t FUN_1401316e0(SaveRecord* record);
void FUN_140131730(SaveRecord* record);
bool FUN_1401317f0(SaveRecord* record, void* data, uint32_t size);
DecodedValue* FUN_140729300(DecodedValue* value, const LegacyPackedValue* packed);
DecodedValue* FUN_140729220(DecodedValue* value, const PackedValue* packed);
void FUN_1407293e0(DecodedValue* value);

void FUN_1406b1770(ValueReader* reader, SaveRecord* record)
{
    DecodedValue temporary;

    const uint32_t tag = FUN_1401316e0(record);
    if (tag == 'ADTP')
    {
        LegacyPackedValue packed = {};
        FUN_1401317f0(record, &packed, sizeof(packed));
        FUN_140131730(record);
        *reader->value = *FUN_140729300(&temporary, &packed);
    }
    else if (tag == 'TDTP')
    {
        PackedValue packed = {};
        FUN_1401317f0(record, &packed, sizeof(packed));
        FUN_140131730(record);
        *reader->value = *FUN_140729220(&temporary, &packed);
    }
    else
    {
        return;
    }

    FUN_1407293e0(&temporary);
}
}   // namespace f4m_1406b1770

// @f4 0x1406b1920
namespace f4m_1406b1920 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406b1920(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406b1920

// @f4 0x1406b19a0
namespace f4m_1406b19a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406b19a0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406b19a0

// @f4 0x1406b1a50
namespace f4m_1406b1a50 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1406b1a50(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406b1a50

// @f4 0x1406b1aa0
namespace f4m_1406b1aa0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406b1aa0(ManagedObject* const& object)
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
}   // namespace f4m_1406b1aa0

// @f4 0x1406b1b20
namespace f4m_1406b1b20 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406b1b20(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406b1b20

// @f4 0x1406b1b40
namespace f4m_1406b1b40 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406b1b40(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406b1b40

// @f4 0x1406b1b90
namespace f4m_1406b1b90 {
class TESForm;
class FormEntryArray;

struct FormEntry1406b1b90 {
    TESForm* form;
};

struct FormTypeCollector1406b1b90 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1406b1b90* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1406b1b90(FormTypeCollector1406b1b90* collector, const FormEntry1406b1b90& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1406b1b90

// @f4 0x1406b1bd0
namespace f4m_1406b1bd0 {
void FUN_1400115b0(void* apArg1);

int FUN_1406b1bd0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1406b1bd0

// @f4 0x1406b1c10
namespace f4m_1406b1c10 {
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
int FUN_1406b1c10(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406b1c10

// @f4 0x1406b1c40
namespace f4m_1406b1c40 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRef, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142cef3e8;
// vtable of AutoRegisterCreator<BGSPackageDataRef, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142cef408;

class BSFixedString;

void* FUN_1406a90b0();
void FUN_1406ae290(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataRef, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataRef(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cef3e8;
    const void* self = creator;
    FUN_1406ae290(static_cast<char*>(FUN_1406a90b0()) + 8, key, &self);
    *creator = &DAT_142cef408;
    return creator;
}
}   // namespace f4m_1406b1c40

// @f4 0x1406b1c90
namespace f4m_1406b1c90 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRef, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142cef3e8;

class BSFixedString;

void* FUN_1406a90b0();
void FUN_1406ae290(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRef, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataRef(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cef3e8;
    const void* self = creator;
    FUN_1406ae290(static_cast<char*>(FUN_1406a90b0()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406b1c90

// @f4 0x1406b1da0
namespace f4m_1406b1da0 {
struct Object
{
	void** pVtable;
	void** pVtable8;
};
extern void* DAT_142cef2d8[];
void FUN_1406b1ce0(Object* apThis);
extern void* DAT_142cef348[];

Object* FUN_1406b1da0(Object* apThis)
{
	FUN_1406b1ce0(apThis);
	apThis->pVtable = DAT_142cef2d8;
	apThis->pVtable8 = DAT_142cef348;
	return apThis;
}
}   // namespace f4m_1406b1da0

// @f4 0x1406b1df0
namespace f4m_1406b1df0 {
extern uint8_t DAT_142cee048[];
extern uint8_t DAT_142cee0b8[];
extern uint8_t DAT_142cee638[];
extern uint8_t DAT_142cee6a8[];
extern uint8_t DAT_142cef1f8[];
extern uint8_t DAT_142cef268[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_1407293e0(uint64_t);
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
void FUN_141b41e60(uint64_t);

void FUN_1406b1df0(uint64_t *argument1)

{
  int64_t value1;
  
  value1 = argument1[3];
  *argument1 = (uint64_t)DAT_142cef1f8;
  argument1[1] = (uint64_t)DAT_142cef268;
  if (value1 != 0) {
    FUN_1407293e0((uint64_t)(value1));
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
  }
  argument1[2] = argument1[2] & 0xfffffffffffffffc;
  *argument1 = (uint64_t)DAT_142cee638;
  argument1[1] = (uint64_t)DAT_142cee6a8;
  FUN_141b41e60((uint64_t)(argument1 + 2));
  argument1[1] = (uint64_t)DAT_142cee048;
  *argument1 = (uint64_t)DAT_142cee0b8;
  return;
}
}   // namespace f4m_1406b1df0

// @f4 0x1406b1ed0
namespace f4m_1406b1ed0 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataRef, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataRef_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b1ed0

// @f4 0x1406b1f20
namespace f4m_1406b1f20 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRef, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataRef_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b1f20

// @f4 0x1406b1f70
namespace f4m_1406b1f70 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1406b1df0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1406b1f70(void* object, uint32_t flags)
{
    FUN_1406b1df0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406b1f70

// @f4 0x1406b1fd0
namespace f4m_1406b1fd0 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSPackageDataRef, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataRef_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b1fd0
