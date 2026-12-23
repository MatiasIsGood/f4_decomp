// src/f4staging/f4blk_1406c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"

// @f4 0x1406cc010
namespace f4m_1406cc010 {
extern "C" void FUN_140d09aa0(void* self, void* data, uint32_t a);
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Cls_1406cc010 {
    uint8_t unk00[8];
    void* unk08;
    uint32_t unk10;
    uint8_t unk14;
    uint8_t unk15;
};

struct Buf_1406cc010 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t unk14;
};

extern "C" void FUN_1406cc010(Cls_1406cc010* self, Buf_1406cc010* buf)
{
    FUN_140d09aa0(buf, self->unk08, 0);

    uint32_t edi = buf->unk14 + 4;
    uint32_t ebp = self->unk10;
    if (edi > buf->capacity) {
        FUN_140d0a110(buf, edi);
    }
    *reinterpret_cast<uint32_t*>(buf->data + buf->unk14) = ebp;
    buf->unk14 = edi;

    uint8_t b1 = self->unk14;
    ++edi;
    if (edi > buf->capacity) {
        FUN_140d0a110(buf, edi);
    }
    buf->data[buf->unk14] = b1;
    buf->unk14 = edi;

    uint8_t b2 = self->unk15;
    ++edi;
    if (edi > buf->capacity) {
        FUN_140d0a110(buf, edi);
    }
    buf->data[buf->unk14] = b2;
    buf->unk14 = edi;
}
}   // namespace f4m_1406cc010

// @f4 0x1406cc0c0
namespace f4m_1406cc0c0 {
class BGSLoadFormBuffer;

class TESBoundObject : public TESForm
{
};

struct BGSProcedureEatExecState {
    void* vtable;
    TESBoundObject* food;
    uint32_t count;
    bool started;
    bool finished;

    void LoadGame(BGSLoadFormBuffer* buffer);
};

void FUN_140d06bc0(BGSLoadFormBuffer* buffer, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);
void FUN_140d06e20(BGSLoadFormBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);

inline TESForm* ReadFormFromBuffer(BGSLoadFormBuffer* buffer)
{
    uint32_t formID = 0;
    FUN_140d06bc0(buffer, &formID);
    return FUN_140152c90(formID);
}

// src: RTTI (BGSProcedureEatExecState vtable slot 7; reads the saved food form and state fields)
void BGSProcedureEatExecState::LoadGame(BGSLoadFormBuffer* buffer)
{
    food = dynamic_cast<TESBoundObject*>(ReadFormFromBuffer(buffer));
    FUN_140d06e20(buffer, &count, 4, 4);
    FUN_140d06e20(buffer, &started, 1, 1);
    FUN_140d06e20(buffer, &finished, 1, 1);
}
}   // namespace f4m_1406cc0c0

// @f4 0x1406cc170
namespace f4m_1406cc170 {
// src: RTTI .?AVBGSProcedureEatExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureEatExecState {
public:
    virtual void FUN_1406cc170();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureEatExecState::FUN_1406cc170()
{
}
}   // namespace f4m_1406cc170

// @f4 0x1406cc4e0
namespace f4m_1406cc4e0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406cc4e0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406cc4e0

// @f4 0x1406cc510
namespace f4m_1406cc510 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406cc510(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406cc510

// @f4 0x1406cc530
namespace f4m_1406cc530 {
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
int FUN_1406cc530(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1406cc530

// @f4 0x1406cc560
namespace f4m_1406cc560 {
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
int FUN_1406cc560(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1406cc560

// @f4 0x1406cc5b0
namespace f4m_1406cc5b0 {
struct Inner {
    void* unk00;
    uint64_t key;
};

struct Outer {
    Inner* inner;
    uint8_t* flag;
};

uint8_t FUN_14071e0c0(uint64_t value, int kind);

bool FUN_1406cc5b0(Outer* obj, uint64_t* other)
{
    Inner* inner = obj->inner;
    if (inner->key && *other == inner->key || !inner->key && FUN_14071e0c0(*other, *(int*)((uint8_t*)inner + 0x10)))
        *obj->flag = 1;
    return *obj->flag == 0;
}
}   // namespace f4m_1406cc5b0

// @f4 0x1406cc600
namespace f4m_1406cc600 {
struct BSFixedString_1406cc600 {
    const char* data;
};

struct _Obj_1406cc600 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406cc600 {
    void** vtbl;
    _Obj_1406cc600* GetObj() {
        typedef _Obj_1406cc600* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406cc600 {
    const char* key;
    _Val_1406cc600* val;
    _Entry_1406cc600* next;
};

extern "C" {
    extern BSFixedString_1406cc600 DAT_145a030e0;
    void FUN_141b10830(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406cc600 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406cc600* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406cc600* entries;

    _Entry_1406cc600* Find(uint32_t h, const BSFixedString_1406cc600& key) {
        _Entry_1406cc600* res = 0;
        if (entries) {
            _Entry_1406cc600* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_1406cc600* FUN_140012080();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406cc600() {
    _Table_1406cc600* tbl = FUN_140012080();
    const BSFixedString_1406cc600& k = DAT_145a030e0;
    uint32_t h;
    FUN_141b10830(&h, k.data, 0);
    _Entry_1406cc600* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406cc600* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406cc600

// @f4 0x1406cc6c0
namespace f4m_1406cc6c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406cc6c0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406cc6c0

// @f4 0x1406cc740
namespace f4m_1406cc740 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406cc740(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406cc740

// @f4 0x1406cc7c0
namespace f4m_1406cc7c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406cc7c0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406cc7c0

// @f4 0x1406cc870
namespace f4m_1406cc870 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406cc870(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406cc870

// @f4 0x1406cc890
namespace f4m_1406cc890 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406cc890(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406cc890

// @f4 0x1406cc8e0
namespace f4m_1406cc8e0 {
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

bool FUN_1406cc8e0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406cc8e0

// @f4 0x1406cc930
namespace f4m_1406cc930 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406cc930(ManagedObject* const& object)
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
}   // namespace f4m_1406cc930

// @f4 0x1406cc990
namespace f4m_1406cc990 {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

// Receiver at 0x100 inside the dispatcher.
struct DispatchSink {
    uint32_t unk00;
};

// Global dispatcher; only the sink at 0x100 is used here.
struct Dispatcher {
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool FUN_1406cc990(void* unused, Record** recordSlot)
{
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406cc990

// @f4 0x1406cc9e0
namespace f4m_1406cc9e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406cc9e0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1406cc9e0

// @f4 0x1406cca60
namespace f4m_1406cca60 {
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
int FUN_1406cca60(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406cca60

// @f4 0x1406ccaa0
namespace f4m_1406ccaa0 {
void FUN_1400115b0(void* apArg1);

int FUN_1406ccaa0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1406ccaa0

// @f4 0x1406ccae0
namespace f4m_1406ccae0 {
// addr: 0x1406ccae0
// src: public symbols, PC_PDB_2019 0x1406ccae0

class TESForm;

enum PACKAGE_OBJECT_TYPE_1406ccae0
{
    PACKAGE_OBJECT_TYPE_NONE_1406ccae0 = 0
};

bool FUN_14071e0c0(TESForm* apForm, PACKAGE_OBJECT_TYPE_1406ccae0 aeType);

struct EatStackData_1406ccae0
{
    char pad00[0x20];
    unsigned int uiCount;
};

struct EatItem_1406ccae0
{
    TESForm* pObject;
    EatStackData_1406ccae0* pStack;
};

struct EatTarget_1406ccae0
{
    void* pUnk00;
    TESForm* pForm;
    PACKAGE_OBJECT_TYPE_1406ccae0 eType;
};

struct EatContainerObject_1406ccae0
{
    unsigned int uiCount;
    TESForm* pForm;
};

struct EatMatchFunctor_1406ccae0
{
    EatTarget_1406ccae0* pTarget;
    bool* pbFound;
};

struct EatContainerFunctor_1406ccae0
{
    EatItem_1406ccae0* pItem;
    EatMatchFunctor_1406ccae0* pMatch;
};

unsigned int FUN_1406ccae0(EatContainerFunctor_1406ccae0* apThis, EatContainerObject_1406ccae0* apContObj)
{
    unsigned int uiResult = 1;
    if (apContObj) {
        EatItem_1406ccae0* pItem = apThis->pItem;
        unsigned int uiCount = apContObj->uiCount;
        pItem->pObject = apContObj->pForm;
        if (pItem->pStack)
            pItem->pStack->uiCount = uiCount < uiResult ? uiResult : uiCount;
        EatItem_1406ccae0* pItem2 = apThis->pItem;
        EatMatchFunctor_1406ccae0* pMatch = apThis->pMatch;
        EatTarget_1406ccae0* pTarget = pMatch->pTarget;
        if ((pTarget->pForm && pItem2->pObject == pTarget->pForm) || (!pTarget->pForm && FUN_14071e0c0(pItem2->pObject, pTarget->eType)))
            *pMatch->pbFound = true;
        uiResult = !*pMatch->pbFound;
    }
    return uiResult;
}
}   // namespace f4m_1406ccae0

// @f4 0x1406ccb90
namespace f4m_1406ccb90 {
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
int FUN_1406ccb90(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406ccb90

// @f4 0x1406ccbc0
namespace f4m_1406ccbc0 {
class TESForm;
bool FUN_14071e0c0(TESForm* form, uint32_t id);

struct Entry {
    TESForm* form;
    uint64_t unk08;
};

struct SearchTarget {
    uint64_t unk00;
    TESForm* form;
    uint32_t id;
};

struct FindVisitor {
    __forceinline uint32_t operator()(const Entry& entry) const {
        SearchTarget* current = target;
        if ((current->form && entry.form == current->form) || (!current->form && FUN_14071e0c0(entry.form, current->id))) {
            *found = true;
        }
        return *found == false;
    }

    SearchTarget* target;
    bool* found;
};

struct EntryArray {
    __forceinline Entry* begin() {
        return size == 0 ? 0 : data;
    }
    __forceinline Entry* end() {
        return size == 0 ? 0 : data + size;
    }

    uint32_t FUN_1406ccbc0(FindVisitor& visitor);

    Entry* data;
    uint64_t capacity;
    uint32_t size;
};

// Visits every entry until the visitor stops.
uint32_t EntryArray::FUN_1406ccbc0(FindVisitor& visitor) {
    uint32_t result = 1;
    Entry* it = begin();
    Entry* last = end();
    for (; it != last; ++it) {
        result = visitor(*it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1406ccbc0

// @f4 0x1406ccc70
namespace f4m_1406ccc70 {
struct ReadWriteLock
{
    uint64_t lockData;
};

void FUN_141b10930(ReadWriteLock* lock) throw();
void FUN_141b10bf0(ReadWriteLock* lock) throw();

// Holds a read lock for the scope.
struct ReadLocker
{
    explicit ReadLocker(ReadWriteLock* l) : lock(l) { FUN_141b10930(lock); }
    ~ReadLocker()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }

    ReadWriteLock* lock;
};

struct EntryVisitor;

// Table of entries guarded by a read/write lock.
struct GuardedTable
{
    uint8_t headerData[0x58];
    uint8_t entries[0x20];  // 0x58
    ReadWriteLock lock;     // 0x78

    void FUN_1406ccc70(EntryVisitor* visitor);
};

void FUN_1406ccbc0(void* entries, EntryVisitor* visitor) throw();

// Visits the entries while holding the read lock.
void GuardedTable::FUN_1406ccc70(EntryVisitor* visitor)
{
    ReadLocker locker(&lock);
    FUN_1406ccbc0(entries, visitor);
}
}   // namespace f4m_1406ccc70

// @f4 0x1406cccc0
namespace f4m_1406cccc0 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class TESForm;
enum PACKAGE_OBJECT_TYPE {};

class TESPackage {
public:
    static bool FormMatchesPackageObjectType(TESForm* apForm, PACKAGE_OBJECT_TYPE aeType);
};

struct ContainerObject {
    unsigned int uiCount;
    TESForm* pObj;
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;

    template <class T>
    BSContainer::ForEachResult ForEachContainerObject(const T& arFunc);
};

struct PackageObjectData {
    uint64_t pad0;
    TESForm* pForm;
    PACKAGE_OBJECT_TYPE eObjectType;
};

struct InventoryEntryStack {
    uint8_t pad0[0x20];
    unsigned int uiCount;
};

struct InventoryItemEntry {
    TESForm* pObject;
    InventoryEntryStack* pStack;
};

struct EatObjectMatchFunc {
    PackageObjectData* pData;
    bool* pbFound;

    BSContainer::ForEachResult operator()(const InventoryItemEntry& arItem) const {
        if ((pData->pForm && arItem.pObject == pData->pForm) ||
            (!pData->pForm && TESPackage::FormMatchesPackageObjectType(arItem.pObject, pData->eObjectType))) {
            *pbFound = true;
        }
        return *pbFound ? BSContainer::kStop : BSContainer::kContinue;
    }
};

struct EatContainerObjectFunc {
    InventoryItemEntry* pItem;
    const EatObjectMatchFunc* pInnerFunc;

    BSContainer::ForEachResult operator()(ContainerObject* apObj) const {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (apObj) {
            unsigned int uiCount = apObj->uiCount;
            InventoryItemEntry* pEntry = pItem;
            pEntry->pObject = apObj->pObj;
            if (pEntry->pStack) {
                pEntry->pStack->uiCount = (uiCount < 1u) ? 1u : uiCount;
            }
            eResult = (*pInnerFunc)(*pItem);
        }
        return eResult;
    }
};

// src: PC_PDB_2019 0x1406cccc0
template <class T>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const T& arFunc) {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i) {
        eResult = arFunc(pContainerObjectsA[i]);
        if (eResult != BSContainer::kContinue) {
            i = uiNumContainerObjects;
        }
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<EatContainerObjectFunc>(
    const EatContainerObjectFunc& arFunc);
}   // namespace f4m_1406cccc0

// @f4 0x1406cce20
namespace f4m_1406cce20 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142cf3220[];
extern const void* const DAT_142cf3240[];

struct FixedString1406cce20 {
    const char* data;
};

struct FactoryManager1406cce20 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager1406cce20* FUN_140012080();
// Register a creator under a name.
void FUN_140012820(void* factories, const FixedString1406cce20& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1406cce20 {
    const void* const* vftable;

    AutoRegisterCreator1406cce20* FUN_1406cce20(const FixedString1406cce20& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1406cce20* AutoRegisterCreator1406cce20::FUN_1406cce20(const FixedString1406cce20& name)
{
    vftable = DAT_142cf3220;
    void* self = this;
    FUN_140012820(FUN_140012080()->factories, name, self);
    vftable = DAT_142cf3240;
    return this;
}
}   // namespace f4m_1406cce20

// @f4 0x1406cce70
namespace f4m_1406cce70 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf3220;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_140012080(AutoRegisterFactory* object);
void FUN_140012820(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406cce70(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf3220;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_140012080(object);
    FUN_140012820(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406cce70

// @f4 0x1406ccec0
namespace f4m_1406ccec0 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureEatParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406ccec0 {
    ParamArray_1406ccec0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_1406ccec0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406ccec0 {
    ParamList_1406ccec0() { flag = false; }

    ParamArray_1406ccec0 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406ccec0  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406ccec0

// @f4 0x1406ccf20
namespace f4m_1406ccf20 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureEat)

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
class BGSProcedureEat : public BGSProcedureBase
{
public:
    BGSProcedureEat();
};

BGSProcedureEat::BGSProcedureEat()
{
}
}   // namespace f4m_1406ccf20

// @f4 0x1406ccfc0
namespace f4m_1406ccfc0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142c49d38[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct ProcedureCreator
{
    const void* const* dispatchTable;
};

ProcedureCreator* FUN_1406ccfc0(ProcedureCreator* creator, uint32_t deletionFlags)
{
    creator->dispatchTable = DAT_142c49d38;
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_1406ccfc0
