// src/f4staging/f4blk_140010000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>
#include <utility>
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x140013170
namespace f4m_140013170 {
// BGSProcedurePlayIdleExecState constructor  // src: PDB 1.10.155

struct BGSProcedurePlayIdleExecState {
    void* _vftable;
    void* _vftable_eventSink;
    int hActorRef_iBits;
    const void* pCurrentIdle;
    unsigned int uiIdlesPlayed;
};

extern const unsigned char DAT_142c4a208[];
extern const unsigned char DAT_142c4a258[];
extern void FUN_140438340(void* aSink);

BGSProcedurePlayIdleExecState* __fastcall FUN_140013170(BGSProcedurePlayIdleExecState* aThis)
{
    void** pEventSink = &aThis->_vftable_eventSink;
    aThis->_vftable = (void*)DAT_142c4a208;
    *pEventSink = (void*)DAT_142c4a258;
    aThis->hActorRef_iBits = 0;
    aThis->pCurrentIdle = nullptr;
    aThis->uiIdlesPlayed = 0;
    FUN_140438340(pEventSink);
    return aThis;
}
}   // namespace f4m_140013170

// @f4 0x1400131c0
namespace f4m_1400131c0 {
extern "C" {
extern uint8_t DAT_142c4a208;
extern uint8_t DAT_142c4a258;
extern uint8_t DAT_142c4a1e8;
extern uint8_t DAT_142c49808;
void FUN_140438370(void* sink);
}

void FUN_140438370_placeholder();

void FUN_1400131c0(void** self)
{
    self[0] = &DAT_142c4a208;
    self[1] = &DAT_142c4a258;
    FUN_140438370(self + 1);
    self[1] = &DAT_142c4a1e8;
    self[0] = &DAT_142c49808;
}
}   // namespace f4m_1400131c0

// @f4 0x140013220
namespace f4m_140013220 {
extern "C" void FUN_140e358c0(void* p, void* inner, int zero, bool one);

struct Outer
{
    void* data;
};

struct Inner
{
    uint8_t pad[0x300];
    void* obj;
};

class Caller
{
public:
    void FUN_140013220(Outer* arg2);
};

void Caller::FUN_140013220(Outer* arg2)
{
    Inner* inner = reinterpret_cast<Inner*>(arg2->data);
    void* p = inner->obj;
    if (!p)
        return;
    FUN_140e358c0(p, inner, 0, true);
}
}   // namespace f4m_140013220

// @f4 0x140013250
namespace f4m_140013250 {
// Does nothing (an empty override or callback).
void FUN_140013250()
{
}
}   // namespace f4m_140013250

// @f4 0x140013260
namespace f4m_140013260 {
// BGSProcedurePlayIdleExecState::ProcessEvent  // src: PDB 1.10.155

struct TESObjectREFR;
struct TESIdleForm;

struct NiPointerTESObjectREFR {
    TESObjectREFR* m_pObject;
};

struct TESPickNewIdleEvent {
    NiPointerTESObjectREFR spSubject;
};

struct NiRefObject {
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct TESObjectREFRRefObject {
    char pad[0x20];
    NiRefObject handleRefObject;
};

struct BGSProcedurePlayIdleExecState {
    void* m_vtable;
    unsigned int hActorRefBits;
    unsigned int m_pad0;
    TESIdleForm* pCurrentIdle;
    unsigned int uiIdlesPlayed;
    unsigned int m_pad1;

    __int64 FUN_140013260(const TESPickNewIdleEvent* arEvt, void* formal);
};

void FUN_14000ab60(unsigned int* handle, NiPointerTESObjectREFR* out);

__int64 BGSProcedurePlayIdleExecState::FUN_140013260(const TESPickNewIdleEvent* arEvt, void* formal)
{
    NiPointerTESObjectREFR spactor;
    spactor.m_pObject = nullptr;
    FUN_14000ab60(&hActorRefBits, &spactor);
    TESObjectREFR* actor = spactor.m_pObject;
    if (actor != nullptr)
    {
        if (actor == arEvt->spSubject.m_pObject)
        {
            ++uiIdlesPlayed;
            pCurrentIdle = nullptr;
        }
        NiRefObject* refObject = &((TESObjectREFRRefObject*)actor)->handleRefObject;
        if ((_InterlockedDecrement(&refObject->m_uiRefCount) & 0x3FF) == 0)
            refObject->DeleteThis();
    }
    return 0;
}
}   // namespace f4m_140013260

// @f4 0x140013370
namespace f4m_140013370 {
// src: RTTI
class TESIdleForm : public TESForm
{
public:
    virtual ~TESIdleForm();
};

struct Reader;

void FUN_140009f10(Reader* reader, uint64_t* destination);
void FUN_140d06bc0(Reader* reader, uint32_t* value);
TESForm* FUN_140152c90(uint32_t formID);

static inline TESForm* ReadForm_140013370(Reader* reader)
{
    uint32_t formID = 0;
    FUN_140d06bc0(reader, &formID);
    return FUN_140152c90(formID);
}

struct IdleLoadData_140013370
{
    uint64_t unk00;            
    uint64_t unk08;            
    uint64_t unk10;            
    TESIdleForm* idle;         
    uint32_t unk20;            
};

void FUN_140013370(IdleLoadData_140013370* data, Reader* reader)
{
    FUN_140009f10(reader, &data->unk10);
    data->idle = dynamic_cast<TESIdleForm*>(ReadForm_140013370(reader));
    return FUN_140d06bc0(reader, &data->unk20);
}
}   // namespace f4m_140013370

// @f4 0x1400133f0
namespace f4m_1400133f0 {
// Does nothing (an empty override or callback).
void FUN_1400133f0()
{
}
}   // namespace f4m_1400133f0

// @f4 0x140013400
namespace f4m_140013400 {
void* FUN_140013400(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140013400

// @f4 0x140013410
namespace f4m_140013410 {
void FUN_140011500(void*);

int FUN_140013410(void** p)
{
    FUN_140011500(*p);
    return 1;
}
}   // namespace f4m_140013410

// @f4 0x140013440
namespace f4m_140013440 {
void FUN_1400115b0(void*);

int FUN_140013440(void** p)
{
    FUN_1400115b0(*p);
    return 1;
}
}   // namespace f4m_140013440

// @f4 0x140013490
namespace f4m_140013490 {
struct BSFixedString_140013490 {
    const char* data;
};

struct _Obj_140013490 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_140013490 {
    void** vtbl;
    _Obj_140013490* GetObj() {
        typedef _Obj_140013490* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_140013490 {
    const char* key;
    _Val_140013490* val;
    _Entry_140013490* next;
};

extern "C" {
    extern BSFixedString_140013490 DAT_1458cea60;
    void FUN_141b10830(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_140013490 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_140013490* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_140013490* entries;

    _Entry_140013490* Find(uint32_t h, const BSFixedString_140013490& key) {
        _Entry_140013490* res = 0;
        if (entries) {
            _Entry_140013490* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_140013490* FUN_140012080();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_140013490() {
    _Table_140013490* tbl = FUN_140012080();
    const BSFixedString_140013490& k = DAT_1458cea60;
    uint32_t h;
    FUN_141b10830(&h, k.data, 0);
    _Entry_140013490* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_140013490* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_140013490

// @f4 0x140013550
namespace f4m_140013550 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140013550(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140013550

// @f4 0x1400135d0
namespace f4m_1400135d0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400135d0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400135d0

// @f4 0x140013680
namespace f4m_140013680 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140013680(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140013680

// @f4 0x1400136d0
namespace f4m_1400136d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400136d0(ManagedObject* const& object)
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
}   // namespace f4m_1400136d0

// @f4 0x140013750
namespace f4m_140013750 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_140013750(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140013750

// @f4 0x140013770
namespace f4m_140013770 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140013770(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140013770

// @f4 0x1400137c0
namespace f4m_1400137c0 {
class TESForm;
class FormEntryArray;

struct FormEntry1400137c0 {
    TESForm* form;
};

struct FormTypeCollector1400137c0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1400137c0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1400137c0(FormTypeCollector1400137c0* collector, const FormEntry1400137c0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1400137c0

// @f4 0x140013800
namespace f4m_140013800 {
void FUN_1400115b0(void* apArg1);

int FUN_140013800(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140013800

// @f4 0x140013840
namespace f4m_140013840 {
extern "C" void FUN_1400115b0(void*, void*, uint8_t, void*);
struct C { void* f0; void* f8; };
int FUN_140013840(C* self, void** ppB)
{
    uint8_t x = *(uint8_t*)self->f0;
    uint8_t* b = (uint8_t*)*ppB;
    if (b[0x1a] == x) {
        void* p = **(void***)self->f8;
        FUN_1400115b0(p, ppB, x, b);
    }
    return 1;
}
}   // namespace f4m_140013840

// @f4 0x140013900
namespace f4m_140013900 {
extern "C" bool FUN_140d06bc0(void*, uint32_t*);
class TESIdleForm : public TESForm { public: virtual ~TESIdleForm() {} };
extern "C" TESForm* FUN_140152c90(uint32_t);
bool FUN_140013900(void* self, TESIdleForm** out)
{
    uint32_t v = 0;
    bool ok = FUN_140d06bc0(self, &v);
    TESForm* form = FUN_140152c90(v);
    *out = dynamic_cast<TESIdleForm*>(form);
    return ok;
}
}   // namespace f4m_140013900

// @f4 0x140013960
namespace f4m_140013960 {
namespace BSRandom {
    uint32_t UnsignedInt(uint32_t max);
}

struct Array18 {
    uint64_t pad00;
    uint32_t* data;
    uint64_t pad10;
    uint32_t size;
};

extern "C" void FUN_140013960(Array18* self) {
    if (self->size > 1) {
        for (uint32_t i = self->size - 1; i > 0; --i) {
            uint32_t j = BSRandom::UnsignedInt(i + 1);
            uint32_t* a = &self->data[i];
            uint32_t* b = &self->data[j];
            uint32_t tmp = *a;
            *a = *b;
            *b = tmp;
        }
    }
}
}   // namespace f4m_140013960

// @f4 0x1400139c0
namespace f4m_1400139c0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c4a330;
// vtable of AutoRegisterCreator<BGSProcedurePlayIdle, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c4a350;

class BSFixedString;

void* FUN_140012080();
void FUN_140012820(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedurePlayIdle, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedure
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedurePlayIdle(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142c4a330;
    const void* self = creator;
    FUN_140012820(static_cast<char*>(FUN_140012080()) + 8, key, &self);
    *creator = &DAT_142c4a350;
    return creator;
}
}   // namespace f4m_1400139c0

// @f4 0x140013a10
namespace f4m_140013a10 {
class BSFixedString;
struct ProcedureFactoryTable;

struct PlayIdleFactory
{
    const void* dispatch;
};

struct ProcedureFactoryManager
{
    void* dispatch;

    ProcedureFactoryTable* Table()
    {
        return reinterpret_cast<ProcedureFactoryTable*>(this + 1);
    }
};

extern const uint8_t DAT_142c4a330[];

ProcedureFactoryManager* FUN_140012080();
void FUN_140012820(ProcedureFactoryTable* registry, const BSFixedString& name,
    PlayIdleFactory* const* factory);

PlayIdleFactory* FUN_140013a10(PlayIdleFactory* factory, const BSFixedString& name)
{
    factory->dispatch = DAT_142c4a330;
    PlayIdleFactory* entry = factory;
    ProcedureFactoryManager* manager = FUN_140012080();
    FUN_140012820(manager->Table(), name, &entry);
    return factory;
}
}   // namespace f4m_140013a10

// @f4 0x140013a70
namespace f4m_140013a70 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedurePlayIdleParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_140013a70 {
    ParamArray_140013a70()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_140013a70();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_140013a70 {
    ParamList_140013a70() { flag = false; }

    ParamArray_140013a70 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_140013a70  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes>::BGSProcedureTyped();
}   // namespace f4m_140013a70

// @f4 0x140013ad0
namespace f4m_140013ad0 {
void FUN_140013af0(void* object);

void* FUN_140013ad0(void* object)
{
    FUN_140013af0(object);
    return object;
}
}   // namespace f4m_140013ad0

// @f4 0x140013af0
namespace f4m_140013af0 {
struct ScrapUInt32Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

extern "C" {
void FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base,
                   BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t itemSize);
}

ScrapUInt32Array* FUN_140013af0(ScrapUInt32Array* self,
                               uint32_t capacity, uint32_t size)
{
    self->allocator.heap = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);

    self->base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&self->allocator);
    if (FUN_141b10d50(&self->base, allocator,
                     capacity > size ? capacity : size, sizeof(uint32_t)) && size) {
        self->base.size = size;
    }

    return self;
}
}   // namespace f4m_140013af0

// @f4 0x140013bc0
namespace f4m_140013bc0 {
extern "C" void FUN_141b41ca0(void *obj);

// src: reasoned name - constructs the two leading sub-objects and zeroes the trailing count/pointer fields.
struct ObjStub
{
    void *member0;
    void *member8;
    unsigned int field10;
    void *field18;
    void *field20;
    unsigned int field28;

    void *InitializeMembers();
};

void *ObjStub::InitializeMembers()
{
    FUN_141b41ca0(this);
    FUN_141b41ca0(&this->member8);
    this->field10 = 0;
    this->field18 = 0;
    this->field20 = 0;
    this->field28 = 0;
    return this;
}
}   // namespace f4m_140013bc0

// @f4 0x140013ce0
namespace f4m_140013ce0 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedurePlayIdle)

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
class BGSProcedurePlayIdle : public BGSProcedureBase
{
public:
    BGSProcedurePlayIdle();
};

BGSProcedurePlayIdle::BGSProcedurePlayIdle()
{
}
}   // namespace f4m_140013ce0

// @f4 0x140013d50
namespace f4m_140013d50 {
// addr: 0x140013d50
// src: reasoned constructor sequence with a staged subobject address

struct Sub_140013d50 { uint64_t data; };

struct TESActionData_140013d50 {
    void* vtable;
    uint64_t f08, f10, f18, f20;
    Sub_140013d50 sub28;
    Sub_140013d50 sub30;
    int f38;
    void* f40;
    void* f48;
    int f50;
    int f54;
    int f58;
};

extern void FUN_14016a990(void*, void*, void*, void*, void*, int);
extern void FUN_141b41ca0(void*);
extern void* DAT_142c4a2a8[];

TESActionData_140013d50* FUN_140013d50(TESActionData_140013d50* self, void* a, void* b, void* c, void* d, int e) {
    void* arr[1];
    arr[0] = (void*)((char*)self + 0x28);
    FUN_14016a990(self, a, b, c, d, e);
    FUN_141b41ca0(arr[0]);
    FUN_141b41ca0(&self->sub30);
    self->f38 = 0;
    self->f40 = 0;
    self->f48 = 0;
    self->f50 = 0;
    self->f58 = 0;
    self->vtable = DAT_142c4a2a8;
    return self;
}
}   // namespace f4m_140013d50

// @f4 0x140013e10
namespace f4m_140013e10 {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<uint, BSScrapArrayAllocator>
struct UintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140013e10();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void UintArrayScrap::FUN_140013e10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140013e10

// @f4 0x140013e40
namespace f4m_140013e40 {
struct Holder
{
    uint8_t unknown000[0x8];
    void* resource;
    uint8_t unknown010[0x8];
    uint32_t value;
};

void FUN_141b114b0(Holder* holder);
void FUN_141b10fc0(uint32_t* value);

void FUN_140013e40(Holder* holder)
{
    if (holder->resource != NULL)
    {
        FUN_141b114b0(holder);
        holder->value = 0;
    }
    FUN_141b10fc0(&holder->value);
}
}   // namespace f4m_140013e40

// @f4 0x140013eb0
namespace f4m_140013eb0 {
void FUN_141b41e60(void* object);

struct Object
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

void FUN_140013eb0(Object* object)
{
    FUN_141b41e60(&object->unknown008);
    FUN_141b41e60(object);
}
}   // namespace f4m_140013eb0

// @f4 0x140013f30
namespace f4m_140013f30 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString() throw();

    unsigned char m_pad_0000[8];
};

class ActionInput
{
public:
    virtual ~ActionInput();

    unsigned char m_pad_0008[0x20];                         // +0x08
};

class ActionOutput
{
public:
    BSFixedString m_first;                                  // +0x00
    BSFixedString m_second;                                 // +0x08
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    virtual ~BGSActionData()
    {
    }

    unsigned char m_pad_0038[0x58 - 0x38];                  // +0x38
    unsigned int uiFlags;                                   // +0x58
};

namespace FUN_140013f30
{
// src: PC_PDB_2019 0x140013f30
class TESActionData : public BGSActionData
{
public:
    ~TESActionData();
};

TESActionData::~TESActionData()
{
}
}
}   // namespace f4m_140013f30

// @f4 0x140013fd0
namespace f4m_140013fd0 {
class IProcedure;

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
//   AutoRegisterCreator<BGSProcedurePlayIdle, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedurePlayIdle_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140013fd0
