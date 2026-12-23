// src/f4staging/f4blk_140160000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"

// @f4 0x140162040
namespace f4m_140162040 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);
};

class TESBoundObject : public TESForm
{
};

void* FUN_14082f6b0(uint32_t formId);
TESForm* FUN_140152c90(uint32_t formId);

union FormRef_140162040
{
    uint32_t id;
    void* form;
};

class TESProduceForm
{
public:
    char pad00[8];
    FormRef_140162040 harvest;      // 0x08
    FormRef_140162040 bound;        // 0x10

    void FUN_140162040(TESForm* owner);
};

void TESProduceForm::FUN_140162040(TESForm* owner)
{
    uint32_t first = harvest.id;
    if (first) {
        uint32_t id = first;
        if (owner) {
            TESForm::AddCompileIndex(id, owner->GetFile(-1));
            harvest.form = FUN_14082f6b0(id);
        }
    }
    uint32_t second = bound.id;
    if (second) {
        uint32_t id = second;
        if (owner) {
            TESForm::AddCompileIndex(id, owner->GetFile(-1));
            bound.form = dynamic_cast<TESBoundObject*>(FUN_140152c90(id));
        }
    }
}
}   // namespace f4m_140162040

// @f4 0x1401626d0
namespace f4m_1401626d0 {
class NiRTTI;
class NiNode;
class NiAVObject;
class NiSwitchNode;
class TESObjectREFR;

class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI *GetRTTI() const;
    virtual const NiNode *IsNodeConst() const;
    virtual NiNode *IsNode();
};

class NiUpdateData {
public:
    float fTime;
    void *pCamera;
    void *pCallback;
    unsigned int uiFlags;
    NiUpdateData() : fTime(0.0f), pCamera(0), pCallback(0), uiFlags(0) {}
};

class NiAVObject : public NiObject {
public:
    void Update(NiUpdateData &arData);
};

class NiNode : public NiAVObject {
public:
    char pad08[0x128 - 8];
    NiAVObject **ppChildren;
    unsigned short usCapacity;
    unsigned short usSize;
    unsigned short usESize;
    unsigned short usGrowBy;
};

class NiSwitchNode : public NiNode {
public:
    NiAVObject *GetActiveChild() const;
    void SetIndex(int aIndex);
};

class TaskQueueInterface {
public:
    void QueueSetSwitchnodeIndex(TESObjectREFR *apRef, unsigned int aIndex);
};

enum ENUM_FORM_ID { kFORM_FLOR = 0x28, kFORM_TREE = 0x29 };
class TESForm {
public:
    ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)formType; }
    char pad00[0x10];
    unsigned int formFlags;
    char pad14[0x1a - 0x14];
    unsigned char formType;
    char pad1b[0x20 - 0x1b];
};

class TESObjectREFR : public TESForm {
public:
    char pad20[0xe0 - 0x20];
    TESForm *pObjectReference;
};

namespace {
struct FloraAlphaTestSetter {
    bool bAlphaTest;
};
struct VisitorA {
    bool bFlag;
};
struct VisitorB {
    bool bFlag;
};
}

extern const NiRTTI DAT_145c09000;          // NiSwitchNode::ms_RTTI
extern TaskQueueInterface *DAT_145ac64f0;   // TaskQueueInterface singleton
extern void *DAT_146721b70;
extern int FUN_1401633c0(NiAVObject *apAVObject, FloraAlphaTestSetter &arVisitor);
extern int FUN_140163220(NiAVObject *apAVObject, VisitorA &arVisitor);
extern int FUN_1401632f0(NiAVObject *apAVObject, VisitorB &arVisitor);

class TESProduceForm {
public:
    static void UpdateProduce3D(TESObjectREFR &arRef, NiAVObject *apRef3D, bool aDeferUpdate3D);
};

// src: PC_PDB_2019 0x1401626d0
void TESProduceForm::UpdateProduce3D(TESObjectREFR &arRef, NiAVObject *apRef3D, bool aDeferUpdate3D)
{
    FloraAlphaTestSetter alphaset;
    if (!apRef3D)
        return;
    ENUM_FORM_ID eType = arRef.pObjectReference->GetFormType();
    if (eType != kFORM_FLOR && eType != kFORM_TREE)
        return;
    NiNode *pNode = apRef3D->IsNode();
    if (!pNode)
        return;
    NiSwitchNode *pSwitch = 0;
    if (pNode->usSize > 0) {
        NiAVObject *pChild = pNode->ppChildren[0];
        if (pChild && pChild->GetRTTI() == &DAT_145c09000)
            pSwitch = static_cast<NiSwitchNode *>(pChild);
    }
    if (pSwitch) {
        if (pSwitch->usESize == 2) {
            unsigned int uiIndex = (arRef.formFlags >> 13) & 1;
            if (aDeferUpdate3D) {
                DAT_145ac64f0->QueueSetSwitchnodeIndex(&arRef, uiIndex);
            } else {
                VisitorA kVisitorA;
                VisitorB kVisitorB;
                void *pManager = DAT_146721b70;
                NiAVObject *pActive = pSwitch->GetActiveChild();
                if (pManager && pActive) {
                    kVisitorA = VisitorA();
                    FUN_140163220(pActive, kVisitorA);
                }
                pSwitch->SetIndex(uiIndex);
                pActive = pSwitch->GetActiveChild();
                if (pManager && pActive) {
                    kVisitorB = VisitorB();
                    FUN_1401632f0(pActive, kVisitorB);
                }
                NiUpdateData upd;
                pSwitch->Update(upd);
            }
        }
    } else {
        alphaset.bAlphaTest = (arRef.formFlags >> 13) & 1;
        FUN_1401633c0(pNode, alphaset);
    }
}
}   // namespace f4m_1401626d0

// @f4 0x140162870
namespace f4m_140162870 {
class ExtraDataList;
void* FUN_140154b60(ExtraDataList* list, uint32_t type);

class TESObjectREFR;
void FUN_1401540d0(TESObjectREFR* ref, bool flag);
void FUN_1401626d0(TESObjectREFR* ref, void* data, bool flag);
void* FUN_14040bc80(TESObjectREFR* ref);

struct ResetEvent {
    __forceinline ResetEvent(void* cell, TESObjectREFR* ref) : cell(cell), ref(ref), extra(0) {}

    void* cell;
    TESObjectREFR* ref;
    void* extra;
};

struct EventSource;
EventSource* FUN_140162970();
void FUN_140164020(EventSource* source, const ResetEvent& event);

class TESObjectREFR {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void ClearFlags(uint32_t flags);
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void* GetLinked();

    uint8_t unk08[0xd8];
    ExtraDataList* extraList;
};

// Resets the reference when it has the reset data; returns whether it did.
bool FUN_140162870(TESObjectREFR* ref, bool flag) {
    if (ref && FUN_140154b60(ref->extraList, 0x44525043)) {
        ref->ClearFlags(0x200000);
        FUN_1401540d0(ref, flag);
        if (ref->GetLinked()) {
            FUN_1401626d0(ref, ref->GetLinked(), true);
        }
        ResetEvent event(FUN_14040bc80(ref), ref);
        FUN_140164020(FUN_140162970(), event);
        return true;
    }
    return false;
}
}   // namespace f4m_140162870

// @f4 0x140162970
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140162970 {
extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1458d4260;
extern uint32_t DAT_1458d42b8;
extern void FUN_142b58280();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140162970()
{
    const uint32_t initialized = 1;
    if ((DAT_1458d42b8 & initialized) == 0) {
        DAT_1458d42b8 |= initialized;
        DAT_1458d4260.Initialize();
        FUN_142936bcc(&FUN_142b58280);
    }
    return &DAT_1458d4260;
}
}   // namespace f4m_140162970
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140162a10
namespace f4m_140162a10 {
uint64_t FUN_140162970();
void FUN_140164020(uint64_t object, uint64_t* values);

void FUN_140162a10(uint64_t first, uint64_t second, uint64_t third)
{
    uint64_t values[3] = { first, second, third };
    uint64_t object = FUN_140162970();
    FUN_140164020(object, values);
}
}   // namespace f4m_140162a10

// @f4 0x140162a40
namespace f4m_140162a40 {
// src: reasoned callback enabling an object with a nonempty virtual query.
uint32_t EnableQueriedObject(void *, void *object) {
  typedef void *(*Query)(void *);
  if (reinterpret_cast<Query>((*static_cast<void ***>(object))[20])(object)) {
    typedef void (*SetEnabled)(void *, bool);
    reinterpret_cast<SetEnabled>((*static_cast<void ***>(object))[45])(object,
                                                                    true);
  }
  return 0;
}
}   // namespace f4m_140162a40

// @f4 0x140162a80
namespace f4m_140162a80 {
class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void* unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168(uint8_t flag);
};

int FUN_140162a80(Object* object)
{
    if (object->unknown0a0())
        object->unknown168(1);
    return 0;
}
}   // namespace f4m_140162a80

// @f4 0x140162ad0
namespace f4m_140162ad0 {
// src: reasoned callback disabling an object with a nonempty virtual query.
uint32_t DisableQueriedObject(void *, void *object) {
  typedef void *(*Query)(void *);
  if (reinterpret_cast<Query>((*static_cast<void ***>(object))[20])(object)) {
    typedef void (*SetEnabled)(void *, bool);
    reinterpret_cast<SetEnabled>((*static_cast<void ***>(object))[45])(object,
                                                                    false);
  }
  return 0;
}
}   // namespace f4m_140162ad0

// @f4 0x140162b10
namespace f4m_140162b10 {
class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void* unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168(void* context);
};

int FUN_140162b10(Object* object)
{
    if (object->unknown0a0())
        object->unknown168(0);
    return 0;
}
}   // namespace f4m_140162b10

// @f4 0x140162b70
namespace f4m_140162b70 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140162b70(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140162b70

// @f4 0x140162bf0
namespace f4m_140162bf0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140162bf0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140162bf0

// @f4 0x140162c80
namespace f4m_140162c80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140162c80(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140162c80

// @f4 0x140162cd0
namespace f4m_140162cd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140162cd0(ManagedObject* const& object)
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
}   // namespace f4m_140162cd0

// @f4 0x140162d50
namespace f4m_140162d50 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140162d50(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140162d50

// @f4 0x140162d70
namespace f4m_140162d70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140162d70(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140162d70

// @f4 0x140162e10
namespace f4m_140162e10 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140162e10(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140162e10

// @f4 0x140162e60
namespace f4m_140162e60 {
struct BSTEventSinkTESHarvestEvent_ItemHarvested;  // BSTEventSink<TESHarvestEvent::ItemHarvested>

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_140162e60(BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray& array, BSTEventSinkTESHarvestEvent_ItemHarvested*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESHarvestEvent_ItemHarvested**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140162e60

// @f4 0x140162eb0
namespace f4m_140162eb0 {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PickRefStateChangedEvent>*, BSTEventSink<PickRefStateChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkPickRefStateChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkPickRefStateChangedEvent* a, const BSTEventSinkPickRefStateChangedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_140162eb0(BSTEventSinkPickRefStateChangedEventPtrArray& array, BSTEventSinkPickRefStateChangedEvent*& key, uint32_t start, BSTEventSinkPickRefStateChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPickRefStateChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140162eb0

// @f4 0x140162f00
namespace f4m_140162f00 {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_140162f00(BSTEventSinkPickRefStateChangedEventPtrArray& array, BSTEventSinkPickRefStateChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPickRefStateChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140162f00

// @f4 0x140162f70
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESBoundObject_DEFINED")
namespace f4m_140162f70 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESBoundObject_DEFINED
#define F4_FORM_REFERENCE_TESBoundObject_DEFINED
class TESBoundObject : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_140162f70(FormReference<TESBoundObject>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<TESBoundObject*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140162f70
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESBoundObject_DEFINED")

// @f4 0x140162ff0
namespace f4m_140162ff0 {
extern unsigned char DAT_1458d42d0[];
extern void* DAT_1458d42c0;
void* FUN_1401636d0(void*, void*);

void FUN_140162ff0(void* apArg1)
{
    if (DAT_1458d42c0 == 0)
    {
        DAT_1458d42c0 = FUN_1401636d0(DAT_1458d42d0, apArg1);
    }
}
}   // namespace f4m_140162ff0
