// src/f4staging/f4blk_140670000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x14067b390
namespace f4m_14067b390 {
void FUN_14067b2d0();

void FUN_14067b390(void)
{
    FUN_14067b2d0();
    return;
}
}   // namespace f4m_14067b390

// @f4 0x14067b4a0
namespace f4m_14067b4a0 {
extern "C" {
    extern void* DAT_145fff088;
    extern void FUN_141ca3220(void* rcx, void* rdx);
}

struct FUN_14067b4a0_Object
{
    uint8_t unk00[0x34];
    uint32_t unk34;
};

extern "C" void FUN_14067b4a0(FUN_14067b4a0_Object* self)
{
    if (self->unk34 == 0)
    {
        void* arg_rcx = DAT_145fff088;
        void* arg_rdx = self;
        FUN_141ca3220(arg_rcx, arg_rdx);
    }
}
}   // namespace f4m_14067b4a0

// @f4 0x14067b4c0
namespace f4m_14067b4c0 {
class BSFaceGenPendingHeadData;

// The face generation manager; it queues pending head data.
class BSFaceGenManager {
public:
    void FUN_141ca39b0(BSFaceGenPendingHeadData* data);  // queues the head data
};

extern BSFaceGenManager* DAT_145fff088;  // the face generation manager

// src: RTTI .?AVBSFaceGenPendingHeadData@@; slot 12 of its vtable (inherited unchanged by derived tasks such as
// ReplaceHeadTask) hands the head data to the face generation manager. Its real name is not known yet.
class BSFaceGenPendingHeadData {
public:
    virtual void FUN_14067b4c0();  // vtable slot 12
};

// Queues this head data with the face generation manager.
void BSFaceGenPendingHeadData::FUN_14067b4c0()
{
    DAT_145fff088->FUN_141ca39b0(this);
}
}   // namespace f4m_14067b4c0

// @f4 0x14067b4e0
namespace f4m_14067b4e0 {
void* FUN_14067b4e0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_14067b4e0

// @f4 0x14067b4f0
namespace f4m_14067b4f0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14067b4f0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_14067b4f0

// @f4 0x14067b520
namespace f4m_14067b520 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14067b520(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_14067b520

// @f4 0x14067b540
namespace f4m_14067b540 {
// src: PDB 1.10.155
struct TESNPC;
// src: PDB 1.10.155
struct NiAVObject;

// Color with red, green, blue and alpha components.
struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

// Geometry visitor that does nothing; it carries no state.
struct TintVisitor
{
    unsigned char ucUnused;
};

void FUN_1405b58e0(TESNPC* apNPC, NiColorA* apColor, NiColorA* apInColor, bool abCanUseCache, bool abUnk);
void FUN_14068c530(NiAVObject* apRoot, NiColorA* apColor);
void FUN_14067c7b0(NiAVObject* apRoot, TintVisitor* apVisitor);

// src: PC_PDB_2019 0x14067b540
void FUN_14067b540(TESNPC* apNPC, NiAVObject* apRoot)
{
    NiColorA kbodyTint;
    kbodyTint.r = 0.0f;
    kbodyTint.g = 0.0f;
    kbodyTint.b = 0.0f;
    kbodyTint.a = 0.0f;
    FUN_1405b58e0(apNPC, &kbodyTint, 0, true, false);
    FUN_14068c530(apRoot, &kbodyTint);
    TintVisitor visitor = {};
    FUN_14067c7b0(apRoot, &visitor);
}
}   // namespace f4m_14067b540

// @f4 0x14067b5a0
namespace f4m_14067b5a0 {
struct RuntimeType;
extern const RuntimeType DAT_146721908;

struct Material
{
    virtual void Destroy();
    virtual void Release();
    virtual void Load();
    virtual void Save();
    virtual void Update();
    virtual uint32_t GetKind();
};

struct RenderProperty
{
    virtual void Destroy();
    virtual void Release();
    virtual const RuntimeType* GetRuntimeType() const;

    uint8_t propertyData[0x50];
    Material* material;
};

struct RenderObject
{
    uint8_t objectData[0x138];
    RenderProperty* property;
};

void FUN_1428201d0(RenderObject* object);

struct RenderVisitor
{
    int32_t FUN_14067b5a0(RenderObject* object);
};

int32_t RenderVisitor::FUN_14067b5a0(RenderObject* object)
{
    if (object)
    {
        RenderProperty* property = object->property;
        if (property && property->GetRuntimeType() == &DAT_146721908)
        {
            Material* material = property->material;
            if (material && (material->GetKind() == 5 || material->GetKind() == 4))
                FUN_1428201d0(object);
        }
    }
    return 0;
}
}   // namespace f4m_14067b5a0

// @f4 0x14067b7b0
namespace f4m_14067b7b0 {
template <class T> class BSTArray;

// A character's tint layers.  src: RTTI
class BGSCharacterTint {
public:
    struct Entry;
};

typedef BSTArray<BGSCharacterTint::Entry*> TintArray;

void CopyCharacterTints(TintArray* destination, TintArray* source);

class Actor;
class TESNPC;

struct PlayerTints {
    uint8_t unk00[0xd00];
    TintArray* tints;
};

extern PlayerTints* DAT_145aa4388;

struct ActorTints {
    uint8_t unk00[0x300];
    TintArray* tints;
};

ActorTints* FUN_140da4320(PlayerTints* player);
TESNPC* FUN_1405bde40(ActorTints* actor);
void FUN_1402a48e0(TintArray* tints, TESNPC* npc);

// Copies the actor's tint layers (the player's own list for the player) and then its base form's.
void FUN_14067b7b0(TintArray* tints, ActorTints* actor) {
    TintArray* source = actor == FUN_140da4320(DAT_145aa4388) ? DAT_145aa4388->tints : actor->tints;
    if (source) {
        CopyCharacterTints(tints, source);
    }
    FUN_1402a48e0(tints, FUN_1405bde40(actor));
}
}   // namespace f4m_14067b7b0

// @f4 0x14067b830
namespace f4m_14067b830 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct SimpleLock_14067b830 {
    void Lock()
    {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }

    volatile long value;
};

struct Guard_14067b830 {
    SimpleLock_14067b830* pLock;
    Guard_14067b830(SimpleLock_14067b830& lock) { lock.Lock(); pLock = &lock; }
    ~Guard_14067b830() { if (pLock) pLock->Unlock(); }
};

struct Source_14067b830 {
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual bool Method3();
};

class BSFaceGenManager {
public:
    struct PendingCustomizationData {
        const PendingCustomizationData& operator=(const PendingCustomizationData& other) throw();
        ~PendingCustomizationData() throw();

        char data[0x38];
    };
};

template <class T, int N>
struct Queue_14067b830 {
    struct Page {
        char items[N * sizeof(T)];
        Page* next;
    };

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* tailItem;
    T* headItem;
    uint32_t size;
};

struct Manager_14067b830 {
    char pad0000[8];
    SimpleLock_14067b830 lock;
    char pad000C[0x80 - 0xC];
    Source_14067b830 source;
    char pad0088[0x3180 - 0x88];
    Queue_14067b830<BSFaceGenManager::PendingCustomizationData, 128> queue;
};

struct Lambda_14067b830 {
    Manager_14067b830* manager;
};

// src: PC_PDB_2019 0x14067b830
bool FUN_14067b830(Lambda_14067b830* self, BSFaceGenManager::PendingCustomizationData& data)
{
    bool result = self->manager->source.Method3();
    if (!result) {
        Guard_14067b830 guard(self->manager->lock);
        if (self->manager->queue.size != 0) {
            data = *self->manager->queue.headItem;
            typedef BSFaceGenManager::PendingCustomizationData Item;
            typedef Queue_14067b830<Item, 128> Queue;
            Queue& queue = self->manager->queue;
            queue.headItem->~Item();
            ++queue.headItem;
            Item* pageEnd = reinterpret_cast<Item*>(queue.head->items) + 128;
            if (queue.headItem >= pageEnd) {
                Queue::Page* next = queue.head->next;
                if (queue.head == queue.tail) {
                    queue.tailItem = 0;
                    queue.headItem = 0;
                    queue.tailLink = &queue.head;
                    queue.tail = 0;
                } else {
                    queue.headItem = reinterpret_cast<Item*>(next);
                }
                queue.head->next = queue.freePages;
                Queue::Page* old = queue.head;
                queue.head = next;
                queue.freePages = old;
            }
            --queue.size;
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_14067b830

// @f4 0x14067b970
namespace f4m_14067b970 {
struct Settings_14067b970 {
    uint8_t unk000[0x1A0];                       
    uint32_t flags;                              
};

struct NativeObject_14067b970 {
    uint8_t unk000[0x1B8];                       
    Settings_14067b970* settings;                
};

struct RefObject_14067b970 {
    virtual void unk00();
    virtual void unk08();
    long refCount;                               
};

struct RefPtr_14067b970 {
    RefObject_14067b970* object;                 
};

static inline void ReleaseRef_14067b970(RefObject_14067b970* object)
{
    long count0 = _InterlockedDecrement(&object->refCount);
    if (count0 == 0)
        object->unk08();
}

extern bool DAT_143733ce0;

NativeObject_14067b970* FUN_1405b3770(NativeObject_14067b970* object);
uint64_t FUN_1405c02e0(uint64_t);
bool FUN_140679b20(NativeObject_14067b970* object);
bool FUN_14068b3b0(NativeObject_14067b970* object, RefPtr_14067b970* slot, void* arg);
void FUN_141ba5830(RefObject_14067b970** object);
void FUN_14068afc0(NativeObject_14067b970* object, RefPtr_14067b970* slot, uint8_t flag1, uint8_t flag2, void* arg);

void FUN_14067b970(NativeObject_14067b970* self, RefPtr_14067b970* slot, void* arg3, uint8_t arg4, uint8_t arg5, void* arg6)
{
    Settings_14067b970* settings = self->settings;
    uint32_t flags = settings->flags;
    if (((uint8_t)(flags >> 1) & 1) == 0)
        return;

    bool enabled = DAT_143733ce0;
    NativeObject_14067b970* object = FUN_1405b3770(self);
    int32_t state = reinterpret_cast<int32_t (*)(NativeObject_14067b970*)>(&FUN_1405c02e0)(object);

    if (enabled)
    {
        if (FUN_140679b20(object) && state == 0)
        {
            if (FUN_14068b3b0(object, slot, arg3))
                return;
        }
        if (FUN_140679b20(object) && state == 0)
        {
            RefObject_14067b970* temp = slot->object;
            if (temp != 0)
                _InterlockedIncrement(&temp->refCount);
            FUN_141ba5830(&temp);
            if (temp != 0)
                ReleaseRef_14067b970(temp);
            RefObject_14067b970* next = slot->object;
            if (next != 0)
            {
                slot->object = 0;
                ReleaseRef_14067b970(next);
            }
            return;
        }
    }
    FUN_14068afc0(object, slot, arg4, arg5, arg6);
}
}   // namespace f4m_14067b970

// @f4 0x14067baa0
namespace f4m_14067baa0 {
extern unsigned char DAT_145a00e80[];
extern uint32_t DAT_145a00e88;
extern unsigned char DAT_146544208[];

void FUN_141b41d40(void*, const char*);
void* FUN_141b97a10(void*, void*);
void FUN_141da6eb0(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bb73f0();

int FUN_14067baa0(void*, void* object)
{
    void* result = FUN_141b97a10(object, DAT_146544208);
    if (result != 0) {
        if ((DAT_145a00e88 & 1) == 0) {
            DAT_145a00e88 |= 1;
            FUN_141b41d40(DAT_145a00e80, "head_skin");
            FUN_142936bcc(FUN_142bb73f0);
        }
        FUN_141da6eb0(result, DAT_145a00e80);
    }
    return 0;
}
}   // namespace f4m_14067baa0

// @f4 0x14067bb10
namespace f4m_14067bb10 {
// The lazily built head-skin bone name and its initialisation guard.  src: reasoned name
extern "C" char DAT_145a00e80[];
extern "C" uint32_t DAT_145a00e88;

// The exit handler registered for that name.  src: reasoned name
extern "C" void DAT_142bb73f0();

// The name of the source table holding the data.  src: reasoned name
extern "C" char DAT_146544208[];

// Ownership-checked string; its character constructor stores a reference.  src: reasoned name
class BSFixedString {
public:
    BSFixedString(const char* value) throw();
};

extern "C" int FUN_142936bcc(void (*handler)());
extern "C" void* FUN_141b97a10(void* self, const char* table);
extern "C" void FUN_141da6eb0(void* self, BSFixedString* name);

// Binds the head-skin transform name to the loaded skin file.  src: reasoned name
int FUN_14067bb10(void* self)
{
    void* found = FUN_141b97a10(self, DAT_146544208);
    if (found != NULL) {
        if ((DAT_145a00e88 & 1) == 0) {
            DAT_145a00e88 |= 1;
            new ((void*)DAT_145a00e80) BSFixedString("head_skin");
            FUN_142936bcc(DAT_142bb73f0);
        }
        FUN_141da6eb0(found, (BSFixedString*)DAT_145a00e80);
    }
    return 0;
}
}   // namespace f4m_14067bb10

// @f4 0x14067bba0
namespace f4m_14067bba0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14067bba0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14067bba0

// @f4 0x14067bc20
namespace f4m_14067bc20 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14067bc20(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14067bc20

// @f4 0x14067bca0
namespace f4m_14067bca0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d08a0;
void FUN_1400f2d90(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14067bca0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_1400f2d90(&DAT_1458d08a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14067bca0

// @f4 0x14067bd50
namespace f4m_14067bd50 {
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

bool FUN_14067bd50(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14067bd50

// @f4 0x14067bda0
namespace f4m_14067bda0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14067bda0(ManagedObject* const& object)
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
}   // namespace f4m_14067bda0

// @f4 0x14067be20
namespace f4m_14067be20 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14067be20(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14067be20

// @f4 0x14067be40
namespace f4m_14067be40 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14067be40(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14067be40

// @f4 0x14067bed0
namespace f4m_14067bed0 {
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

extern Dispatcher* DAT_1458d08a0;

void FUN_1400ee940(DispatchSink* sink, Record* record);

bool FUN_14067bed0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400ee940(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14067bed0

// @f4 0x14067bf20
namespace f4m_14067bf20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void FUN_1400ee940(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14067bf20(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee940(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14067bf20

// @f4 0x14067bfc0
namespace f4m_14067bfc0 {
class TESForm;
class FormEntryArray;

struct FormEntry14067bfc0 {
    TESForm* form;
};

struct FormTypeCollector14067bfc0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry14067bfc0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_14067bfc0(FormTypeCollector14067bfc0* collector, const FormEntry14067bfc0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_14067bfc0
