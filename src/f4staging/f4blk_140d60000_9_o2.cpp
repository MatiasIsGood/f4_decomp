// src/f4staging/f4blk_140d60000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <emmintrin.h>

// @f4 0x140d69030
namespace f4m_140d69030 {
// Event sink: forwards the event's 32-bit ID to the manager at DAT_1458df3e0 (with the flag set) and keeps the event
// going (returns 0, continue).

struct Manager1458df3e0
{
	void FUN_1401e1260(uint32_t a_id, bool a_flag);
};

extern Manager1458df3e0 DAT_1458df3e0;

struct IdEvent
{
	uint32_t id;  // 00
};

struct EventSink140d69030
{
	uint32_t FUN_140d69030(const IdEvent& a_event, void* a_source);
};

uint32_t EventSink140d69030::FUN_140d69030(const IdEvent& a_event, void* a_source)
{
	DAT_1458df3e0.FUN_1401e1260(a_event.id, true);
	return 0;
}
}   // namespace f4m_140d69030

// @f4 0x140d69050
namespace f4m_140d69050 {
uint64_t FUN_1401e1260(uint64_t, uint32_t, uint8_t);

extern unsigned char DAT_1458df1b0[];

uint32_t FUN_140d69050(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    FUN_1401e1260(reinterpret_cast<uintptr_t>(DAT_1458df1b0), value1, 1);
    return 0;
}
}   // namespace f4m_140d69050

// @f4 0x140d69070
namespace f4m_140d69070 {
extern unsigned char DAT_1458df278[];
extern void* DAT_145aa4388;

void FUN_1401e1320(void*, bool);
uint32_t FUN_140eb06b0(void*);

int FUN_140d69070()
{
    if (FUN_140eb06b0(DAT_145aa4388) == 6) {
        FUN_1401e1320(DAT_1458df278, true);
    }
    return 0;
}
}   // namespace f4m_140d69070

// @f4 0x140d690a0
namespace f4m_140d690a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
};

struct Object2
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    uint8_t pad41[0x87];
    void* mc8; // +0xc8
};

struct Object3
{
    uint8_t pad0[0x14];
    unsigned char m14; // +0x14
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern unsigned char DAT_1458df170[];
extern unsigned char DAT_1458df178[];
extern void* DAT_1459d97c0;
void* FUN_14000ac90(void*, void*);
void* FUN_1401e1320(void*, unsigned char);

int FUN_140d690a0(void* apArg1, Object3* apArg2)
{
    Object* tmp;
    tmp = 0;
    FUN_14000ac90(apArg2, &tmp);
    Object2* value2;
    if (tmp != 0)
    {
        value2 = (Object2*)tmp->mb8;
    }
    else
    {
        value2 = 0;
    }
    void* value3 = 0;
    if (value2 != 0 && (value2->m40 & 1) == 0)
    {
        value3 = value2->mc8;
    }
    Object4* value8 = (Object4*)tmp;
    if (apArg2->m14 != 0)
    {
        void* value6 = tmp;
        if (value3 != 0 && (void*)value3 == (void*)DAT_1459d97c0)
        {
            void* value4 = tmp;
            FUN_1401e1320(DAT_1458df178, 1);
            value6 = value4;
        }
        FUN_1401e1320(DAT_1458df170, 1);
        value8 = (Object4*)value6;
    }
    if (value8 != 0)
    {
        Object5* sub = (Object5*)&value8->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
    return 0;
}
}   // namespace f4m_140d690a0

// @f4 0x140d69150
namespace f4m_140d69150 {
extern unsigned char DAT_1458df200[];
void FUN_1401e1320(void*, unsigned char);

int FUN_140d69150()
{
    FUN_1401e1320(DAT_1458df200, 1);
    return 0;
}
}   // namespace f4m_140d69150

// @f4 0x140d69170
namespace f4m_140d69170 {
struct MiscStat;
struct MysteriousStrangerEvent;
struct MysteriousStrangerEventSource;
struct MysteriousStrangerToMiscStatHandler;

extern MiscStat DAT_1458df240;
void FUN_1401e1320(MiscStat* stat, uint8_t increment);

enum EventResult
{
    ContinueEvent = 0
};

EventResult FUN_140d69170(MysteriousStrangerToMiscStatHandler* handler,
                         const MysteriousStrangerEvent& event,
                         MysteriousStrangerEventSource* source)
{
    FUN_1401e1320(&DAT_1458df240, 1);
    return ContinueEvent;
}
}   // namespace f4m_140d69170

// @f4 0x140d69190
namespace f4m_140d69190 {
// The subject the objective refers to.  src: reasoned name
struct QuestSubject {
    char pad00[0x08];
    void* form;     // +0x08
    char pad10[0x10];
    uint8_t flags;  // +0x20
};

// The form behind the subject.  src: reasoned name
struct SubjectForm {
    char pad00[0xf7];
    uint8_t type;   // +0xf7
};

// One objective state change.  src: reasoned name
struct ObjectiveEvent {
    uint32_t state;     // +0x00
    uint32_t newState;  // +0x04
    QuestSubject* who;  // +0x08
};

extern "C" char DAT_1458df290[];
void FUN_1401e1320(void* name, bool flag);

// Reports an objective state change as a miscellaneous statistic event.  src: reasoned name
int FUN_140d69190(void* self, ObjectiveEvent* ev)
{
    QuestSubject* who = ev->who;
    if ((who->flags & 2) > 0)
        return 0;
    if (ev->state == ev->newState)
        return 0;
    if (ev->newState != 3)
        return 0;
    if (((SubjectForm*)who->form)->type != 6)
        return 0;

    FUN_1401e1320(DAT_1458df290, true);
    return 0;
}
}   // namespace f4m_140d69190

// @f4 0x140d691d0
namespace f4m_140d691d0 {
extern "C" void* DAT_1458df1f8;
extern "C" void FUN_1401e1320(void* self, uint8_t flag);

extern "C" int32_t FUN_140d691d0(void* self, void* obj)
{
    if (*reinterpret_cast<void**>(obj) != nullptr) {
        FUN_1401e1320(&DAT_1458df1f8, 1);
    }
    return 0;
}
}   // namespace f4m_140d691d0

// @f4 0x140d691f0
namespace f4m_140d691f0 {
// A counted string; src: RTTI (BSFixedString).
class BSFixedString {
public:
    ~BSFixedString();

private:
    const char* data;
};

// src: RTTI (QuestStatusToMiscStatHandler)

struct QuestRecord {
    char pad[0xf7];
    uint8_t status;
};

struct HandlerArg {
    uint32_t flags;
    char pad04[4];
    QuestRecord* record;
};

class QuestStatusToMiscStatHandler {
public:
    int FUN_140d691f0(HandlerArg* arg);
};

extern "C" {
void FUN_141b41ca0(BSFixedString* self);
void FUN_141b41ed0(BSFixedString* self, const BSFixedString& source);
int FUN_141b42170(const BSFixedString* name);
void FUN_1401e1320(const BSFixedString* name, bool enabled);

extern BSFixedString DAT_1458df288;
extern BSFixedString DAT_1458df298;
extern BSFixedString DAT_1458df2a0;
extern BSFixedString DAT_1458df2a8;
extern BSFixedString DAT_1458df2b0;
extern BSFixedString DAT_1458df2b8;
extern BSFixedString DAT_1458df2c0;
extern BSFixedString DAT_1458df2c8;
}

int QuestStatusToMiscStatHandler::FUN_140d691f0(HandlerArg* arg)
{
    BSFixedString name;
    FUN_141b41ca0(&name);

    switch (arg->record->status) {
    case 2:
        FUN_141b41ed0(&name, DAT_1458df2a8);
        break;
    case 3:
        FUN_141b41ed0(&name, DAT_1458df2b0);
        break;
    case 4:
        FUN_141b41ed0(&name, DAT_1458df2b8);
        break;
    case 5:
        FUN_141b41ed0(&name, DAT_1458df2c0);
        break;
    case 1:
        FUN_141b41ed0(&name, DAT_1458df298);
        break;
    case 7:
        FUN_141b41ed0(&name, DAT_1458df2a0);
        break;
    case 8:
        FUN_141b41ed0(&name, DAT_1458df2c8);
        break;
    }

    if (arg->record->status != 6 && arg->flags == 0) {
        if (FUN_141b42170(&name))
            FUN_1401e1320(&name, true);
        FUN_1401e1320(&DAT_1458df288, true);
    }
    return 0;
}
}   // namespace f4m_140d691f0

// @f4 0x140d692e0
namespace f4m_140d692e0 {
extern unsigned char DAT_1458df218[];
void FUN_1401e1320(void*, unsigned char);

int FUN_140d692e0()
{
    FUN_1401e1320(DAT_1458df218, 1);
    return 0;
}
}   // namespace f4m_140d692e0

// @f4 0x140d69300
namespace f4m_140d69300 {
extern unsigned char DAT_1458df3d8[];
void FUN_1401e1320(void*, unsigned char);

int FUN_140d69300()
{
    FUN_1401e1320(DAT_1458df3d8, 1);
    return 0;
}
}   // namespace f4m_140d69300

// @f4 0x140d69320
namespace f4m_140d69320 {
extern "C" void FUN_1401e1320(void* self, uint8_t flag);
extern "C" void* DAT_1459d6fd0;
extern "C" void* DAT_1458df3f8;

extern "C" int32_t FUN_140d69320(void* self, void* obj)
{
    void* p = *reinterpret_cast<void**>(obj);
    if (p != nullptr && p == DAT_1459d6fd0) {
        FUN_1401e1320(&DAT_1458df3f8, 1);
    }
    return 0;
}
}   // namespace f4m_140d69320

// @f4 0x140d69360
namespace f4m_140d69360 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void FUN_140d69360(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140d69360

// @f4 0x140d69510
namespace f4m_140d69510 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_14042e210(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140d69510(BSTEventSink* sink);
};

void BSTEventSource::FUN_140d69510(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_14042e210(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140d69510

// @f4 0x140d696b0
namespace f4m_140d696b0 {
extern "C" int FUN_1401e1260(void* self, int count, bool flag);
extern "C" void* FUN_14006b2a0();
extern "C" int FUN_1403fb480(void* a, void* b);
extern "C" char DAT_1458df1a8;
extern "C" void* DAT_145aa4388;

extern "C" int FUN_140d696b0()
{
    int ebx = FUN_1401e1260(&DAT_1458df1a8, 0, true);
    void* rax = FUN_14006b2a0();
    int eax = FUN_1403fb480(DAT_145aa4388, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x38));
    if (eax > ebx) {
        return FUN_1401e1260(&DAT_1458df1a8, eax - ebx, true);
    }
    return eax;
}
}   // namespace f4m_140d696b0

// @f4 0x140d69770
namespace f4m_140d69770 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d69770(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d69770

// @f4 0x140d697c0
namespace f4m_140d697c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d697c0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d697c0

// @f4 0x140d69810
namespace f4m_140d69810 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, bool a, bool b);
extern "C" void FUN_141caece0(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* DAT_142d3f030[];
extern "C" void* DAT_142d3f048[];

struct Cls_140d69810 {
    void* vtable0;
    void* vtable1;
    uint8_t unk10[0x20];
    void* unk30;
    uint8_t unk38[0x18];
    uint16_t unk50;
};

struct Result_140d69810 {
    Cls_140d69810* ptr;
    uint8_t flag;
};

extern "C" Result_140d69810* FUN_140d69810(Result_140d69810* self)
{
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Cls_140d69810* obj = static_cast<Cls_140d69810*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, false, false));
    void* zero = nullptr;
    if (obj != nullptr) {
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x10) = zero;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x18) = zero;
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x20) = 0;
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(obj) + 0x24) = 0x1000000ULL;
        obj->vtable0 = DAT_142d3f030;
        obj->vtable1 = DAT_142d3f048;
        FUN_141caece0(reinterpret_cast<uint8_t*>(obj) + 0x38);
        obj->unk50 = 0;
        obj->unk30 = zero;
    } else {
        obj = static_cast<Cls_140d69810*>(zero);
    }
    self->ptr = obj;
    self->flag = 0;
    return self;
}
}   // namespace f4m_140d69810

// @f4 0x140d698c0
namespace f4m_140d698c0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d698c0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((value1 + 0x8));
        (*reinterpret_cast<void (***)(char*, uint32_t)>((value1 + 0x8)))[0]((value1 + 0x8), 1);
    }
}
}   // namespace f4m_140d698c0

// @f4 0x140d698e0
namespace f4m_140d698e0 {
class NiAVObject;
class NiTexture;
namespace BSVisit { enum BSVisitControl; }

class TextureUpdateStage {
public:
    virtual bool Update();
    virtual BSVisit::BSVisitControl Run() = 0;
};
class BSShaderProperty {
public:
    class ForEachVisitor {
    public:
        virtual ~ForEachVisitor();
        virtual int operator()(NiTexture*) = 0;
    };
};
class ProcessObjects : public TextureUpdateStage, public BSShaderProperty::ForEachVisitor {
    NiAVObject* player3D[2];
    uint32_t degradeLevel;
    bool forceDegrade;
    bool visitingPlayer;
    bool allowDegrade;
    bool useDistance;
    uint32_t extraDegradeLevels;
};
class ProcessObjectsLocal : public ProcessObjects {
public:
    NiAVObject* object;
};

extern "C" volatile uint32_t DAT_145ac65a0;  // Completed local texture updates.
extern "C" uint32_t DAT_145ac65a4;  // Queued local texture updates.

class ProcessObjectsCheck {
public:
    void Set(NiAVObject* object) {
        if (process)
            process->object = object;
        pending = false;
    }
    bool CheckFinished();

    ProcessObjectsLocal* process;
    bool pending;
};

// src: PC_PDB_2019 0x140d698e0
bool ProcessObjectsCheck::CheckFinished() {
    bool finished = !pending;
    if (!finished && process && DAT_145ac65a0 == DAT_145ac65a4) {
        Set(0);
        finished = true;
    }
    return finished;
}
}   // namespace f4m_140d698e0

// @f4 0x140d69920
namespace f4m_140d69920 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140d69920(char* arg0)
{
    *reinterpret_cast<uint8_t*>((arg0 + 0x8)) = 0x1;
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(value1);
    (*reinterpret_cast<void (***)(char*)>(value1))[1](value1);
}
}   // namespace f4m_140d69920

// @f4 0x140d69940
namespace f4m_140d69940 {
// The node a wrapper forwards a value to.  src: reasoned name
struct InnerNode {
    unsigned char unknown00[0x30];
    void* value;  // +0x30
};

// A wrapper holding a node and an "active" flag.  src: reasoned name
struct NodeWrapper {
    InnerNode* node;  // +0x00
    bool active;      // +0x08
};

// Publishes a value to the node (when there is one) and clears the flag.
// src: reasoned name
void NodeWrapper_SetValue(NodeWrapper* self, void* value)
{
    if (self->node)
        self->node->value = value;
    self->active = false;
}
}   // namespace f4m_140d69940

// @f4 0x140d69960
namespace f4m_140d69960 {
struct FUN_140d69960_Data
{
    uint8_t unk00[0x30];
    void*   object; // 0x30
};

// Reasoned: whether not disabled (0x08) and the data (0x00) holds an object.
struct FUN_140d69960_Ref
{
    bool FUN_140d69960() const;

    FUN_140d69960_Data* data;     // 0x00
    bool                disabled; // 0x08
};

bool FUN_140d69960_Ref::FUN_140d69960() const
{
    if (!disabled && data && data->object)
        return true;
    return false;
}
}   // namespace f4m_140d69960

// @f4 0x140d69990
namespace f4m_140d69990 {
extern unsigned char DAT_143791d71;
extern unsigned char DAT_145ac65bb;

void FUN_140d69990()
{
    DAT_145ac65bb = 1;
    DAT_143791d71 = 0;
}
}   // namespace f4m_140d69990

// @f4 0x140d699b0
namespace f4m_140d699b0 {
// src: PC_PDB_2019 0x140d699b0
class Main {
public:
    static void InitTextureUpdate();
};

// src: PDB 1.10.155
extern unsigned char DAT_142d3eff8[];   // vftable of the archive-cache event sink
extern int DAT_143791e48;               // iTextureDegradeDistance0
extern int DAT_143791e60;               // iTextureDegradeDistance1
extern int DAT_143791e78;               // iTextureUpgradeDistance0
extern int DAT_143791e90;               // iTextureUpgradeDistance1
extern float DAT_145ac65a8;             // fLevelDistancesDegrade[0]
extern float DAT_145ac65ac;             // fLevelDistancesDegrade[1]
extern float DAT_145ac65b0;             // fLevelDistancesUpgrade[0]
extern float DAT_145ac65b4;             // fLevelDistancesUpgrade[1]
extern unsigned char DAT_145ac65c0[];   // pTextureBatchForce
extern unsigned char* DAT_145ac65c8;    // pCurTextureBatch
extern unsigned char DAT_145ac6660[];   // the streamer's texture batch

// src: PDB 1.10.155  (anonymous namespace)
struct ArchiveCacheEvent {
    void* __vftable;
};

extern ArchiveCacheEvent* DAT_145ac66b0;  // pinstanceS
extern ArchiveCacheEvent DAT_145ac66c0;   // the static instance buffer
extern unsigned char DAT_143791ed0[];     // CellWatcher

// src: PC_PDB_2019 0x141caed50
void FUN_141caed50(unsigned char* pBatch);
// src: PC_PDB_2019 0x141b886a0
void* FUN_141b886a0();
// src: PC_PDB_2019 0x140d6c290  (BSTEventSource<BSResource::CacheEvent>::RegisterSink)
void FUN_140d6c290(void* source, ArchiveCacheEvent* sink);
// src: PC_PDB_2019 0x140100da0  (CellAttachDetachEventSource::RegisterSink)
void FUN_140100da0(unsigned char* sink);

void Main::InitTextureUpdate()
{
    FUN_141caed50(DAT_145ac65c0);
    DAT_145ac65c8 = DAT_145ac6660;
    DAT_145ac65a8 = (float)DAT_143791e48;
    DAT_145ac65ac = (float)DAT_143791e60;
    DAT_145ac65b0 = (float)DAT_143791e78;
    DAT_145ac65b4 = (float)DAT_143791e90;
    if (DAT_145ac66b0 == nullptr) {
        DAT_145ac66b0 = &DAT_145ac66c0;
        DAT_145ac66c0.__vftable = DAT_142d3eff8;
        FUN_140d6c290(FUN_141b886a0(), &DAT_145ac66c0);
        DAT_145ac66b0 = &DAT_145ac66c0;
    }
    FUN_140100da0(DAT_143791ed0);
}
}   // namespace f4m_140d699b0

// @f4 0x140d69a80
namespace f4m_140d69a80 {
// Objects whose first virtual slot releases them with a flags argument.
struct TextureBatchSink
{
    virtual void release(int flags) = 0;
};

extern "C" unsigned char DAT_145ac65b9;
extern "C" volatile unsigned DAT_145ac65bc;
extern "C" unsigned __int64 DAT_145ac65c8;
extern "C" unsigned DAT_145ac65d0;
extern "C" unsigned DAT_145ac65d8;
extern "C" TextureBatchSink* DAT_145ac66b0;
extern "C" unsigned char DAT_143791ed0[];
extern "C" TextureBatchSink* DAT_145ac65c0;

void FUN_141caf050(unsigned __int64 batch);
void FUN_140d6d020();
void FUN_140d6a4b0();
void FUN_140100dd0(const void* sink);

// src: PC_PDB_2019 0x140d69a80
void FUN_140d69a80()
{
    if (DAT_145ac65b9 == 0 || DAT_145ac65bc >= DAT_145ac65d0)
    {
        FUN_141caf050(DAT_145ac65c8);
        DAT_145ac65bc = 0;
        DAT_145ac65d0 = DAT_145ac65bc;
        DAT_145ac65b9 = 0;
    }
    FUN_140d6d020();
    FUN_140d6a4b0();
    TextureBatchSink* pending = DAT_145ac66b0;
    DAT_145ac65d8 = 0;
    if (pending != nullptr)
    {
        pending->release(0);
        DAT_145ac66b0 = nullptr;
    }
    FUN_140100dd0(DAT_143791ed0);
    TextureBatchSink* forced = DAT_145ac65c0;
    if (forced != nullptr)
    {
        forced->release(1);
    }
    DAT_145ac65c0 = nullptr;
}
}   // namespace f4m_140d69a80

// @f4 0x140d69b30
namespace f4m_140d69b30 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Timer;

// The periodic task's state.  src: reasoned name
extern bool DAT_145ac65b9;
extern volatile uint32_t DAT_145ac65bc;
extern Timer* DAT_145ac65c8;
extern uint32_t DAT_145ac65d0;
extern uint32_t DAT_145ac65d8;

void FUN_141caf050(Timer* timer);
void FUN_140d6d020();
void FUN_140d6a4b0();

// Restarts the periodic task when it is idle or has run out, then runs the update steps.
class Main
{
public:
    static void ResetTextureUpdate();
};

// src: PC_PDB_2019 0x140d69b30
void Main::ResetTextureUpdate()
{
    if (!DAT_145ac65b9 || DAT_145ac65bc >= DAT_145ac65d0) {
        FUN_141caf050(DAT_145ac65c8);
        DAT_145ac65bc = 0;
        DAT_145ac65d0 = DAT_145ac65bc;
        DAT_145ac65b9 = false;
    }
    FUN_140d6d020();
    FUN_140d6a4b0();
    DAT_145ac65d8 = 0;
}
}   // namespace f4m_140d69b30

// @f4 0x140d69ba0
namespace f4m_140d69ba0 {
extern uint32_t DAT_145ac6630;
extern volatile long DAT_145ac6634;
extern float DAT_143791e18;

extern "C" uint32_t (*DAT_142c175c0)();

void FUN_140d6a2a0(float afTime);

class Main {
public:
    static void UpdateTextures(float afTime);
};

// src: PC_PDB_2019 0x140d69ba0
void Main::UpdateTextures(float afTime)
{
    uint32_t threadId = DAT_142c175c0();
    if (DAT_145ac6630 == threadId) {
        _InterlockedIncrement(&DAT_145ac6634);
    } else {
        long oldCount = 0;
        bool acquired = _InterlockedCompareExchange(&DAT_145ac6634, 1, oldCount) == oldCount;
        if (!acquired)
            return;
        DAT_145ac6630 = threadId;
        _mm_mfence();
    }

    if (0.0f < afTime) {
    } else {
        afTime = DAT_143791e18;
    }
    FUN_140d6a2a0(afTime);

    long count = DAT_145ac6634;
    long newCount = count - 1;
    if (newCount == 0) {
        DAT_145ac6630 = newCount;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145ac6634, newCount, count);
    } else {
        _InterlockedDecrement(&DAT_145ac6634);
    }
}
}   // namespace f4m_140d69ba0

// @f4 0x140d69c40
namespace f4m_140d69c40 {
class Main
{
public:
    static void ForceUpdateTextures();
    static void UpdateTextures(float aDelta);
};

class TextureUpdateStage
{
public:
    static void Reset();
    static void WaitBatch();
};

namespace BSTextureStreamer
{
struct TextureModifyBatch;
void ReleaseBatch(TextureModifyBatch& aBatch);
bool SubmitBatch(TextureModifyBatch& aBatch);
}

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern unsigned int DAT_145ac6630;
extern volatile long DAT_145ac6634;
extern bool DAT_145ac65b8;
extern bool DAT_145ac65dc;
extern bool DAT_1436d4dc8;
extern bool DAT_145ac65b9;
extern volatile unsigned int DAT_145ac65bc;
extern unsigned int DAT_145ac65d0;
extern BSTextureStreamer::TextureModifyBatch* DAT_145ac65c8;
extern BSTextureStreamer::TextureModifyBatch* DAT_145ac65c0;
extern const float DAT_142c553b0;

void FUN_140d6a4b0();

// src: PC_PDB_2019 0x140d69c40
void Main::ForceUpdateTextures()
{
    unsigned int threadId = GetCurrentThreadId();
    if (DAT_145ac6630 == threadId)
    {
        _InterlockedIncrement(&DAT_145ac6634);
    }
    else
    {
        bool acquired = _InterlockedCompareExchange(&DAT_145ac6634, 1, 0) == 0;
        if (!acquired)
            return;
        DAT_145ac6630 = threadId;
        _mm_mfence();
    }
    DAT_145ac65b8 = true;
    TextureUpdateStage::Reset();

    bool wasEnabled = DAT_145ac65dc;
    if (DAT_1436d4dc8 == false)
        wasEnabled = false;
    DAT_145ac65dc = wasEnabled;

    if (DAT_145ac65b9 == false || DAT_145ac65bc >= DAT_145ac65d0)
    {
        BSTextureStreamer::ReleaseBatch(*DAT_145ac65c8);
        DAT_145ac65bc = 0;
        unsigned int cleared = DAT_145ac65bc;
        DAT_145ac65d0 = cleared;
        DAT_145ac65b9 = false;
    }
    BSTextureStreamer::TextureModifyBatch* saved = DAT_145ac65c8;
    DAT_145ac65c8 = DAT_145ac65c0;
    FUN_140d6a4b0();
    Main::UpdateTextures(DAT_142c553b0);
    bool submitted = BSTextureStreamer::SubmitBatch(*DAT_145ac65c8);
    DAT_145ac65b9 = DAT_145ac65b9 | submitted;
    TextureUpdateStage::WaitBatch();

    long count = DAT_145ac6634;
    long after = count - 1;
    DAT_145ac65c8 = saved;
    DAT_145ac65b8 = false;
    if (after == 0)
    {
        DAT_145ac6630 = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145ac6634, 0, count);
    }
    else
        _InterlockedDecrement(&DAT_145ac6634);
}
}   // namespace f4m_140d69c40

// @f4 0x140d69d80
namespace f4m_140d69d80 {
// src: PC_PDB_2019 0x140d69d80
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

namespace BSGraphics {
class Texture {
public:
    char pad[0x3d];
    unsigned char degradeLevel;
};
class Renderer {
public:
    unsigned int GetTextureMaxDegradeLevel(const Texture* t) const;
    Texture* TextureDegrade(Texture* t, unsigned int level, bool b);
};
}
extern BSGraphics::Renderer DAT_1461e0900;
extern BSSpinLock DAT_145ac6630;

struct TexNode {
    char pad0[0x18];
    unsigned int flags;
    char pad1c[0x1c];
    BSGraphics::Texture* tex;
    unsigned char level;
};
struct TexNode2 : TexNode {};
struct TexLink {
    char pad0[0x28];
    TexLink* next;
};
extern TexNode* DAT_145c08f60;

class Main {
public:
    static void ForceDegradeAllTextures();
};

void Main::ForceDegradeAllTextures()
{
    unsigned long tid = GetCurrentThreadId();
    BSSpinLock& lk = DAT_145ac6630;
    if (lk.owningThread == tid) {
        _InterlockedIncrement((long*)&lk.lockCount);
    } else {
        bool got = _InterlockedCompareExchange((long*)&lk.lockCount, 1, 0) == 0;
        if (!got) return;
        lk.owningThread = tid;
        _mm_mfence();
    }
    for (TexNode* p = DAT_145c08f60; p; p = *(TexNode**)((char*)p + 0x28)) {
        unsigned int f = p->flags;
        if (((unsigned char)(f >> 6) & 1) && !((unsigned char)(f >> 4) & 1) && !((unsigned char)(f >> 10) & 1)) {
            BSGraphics::Texture* t = p->tex;
            if (t) {
                unsigned int lvl = DAT_1461e0900.GetTextureMaxDegradeLevel(t);
                if (lvl > 3) lvl = 3;
                if (p->tex->degradeLevel < lvl) {
                    p->level = (unsigned char)lvl;
                    DAT_1461e0900.TextureDegrade(t, lvl, true);
                }
            }
        }
    }
    lk.Unlock();
}
}   // namespace f4m_140d69d80

// @f4 0x140d69ea0
namespace f4m_140d69ea0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

class NiAVObject;

namespace BSVisit {
enum BSVisitControl { kContinue = 0, kStop = 1, kSkip = 2 };
}

namespace BSTextureStreamer {
class TextureModifyBatch {
public:
    TextureModifyBatch() throw();
    virtual ~TextureModifyBatch() throw();
private:
    uint8_t unk008[0x10];
};
}

class TextureUpdateStage {
public:
    virtual void Reserved0() throw() {}
};

namespace BSShaderProperty {
class ForEachVisitor {
public:
    virtual void Reserved0() throw() {}
};
}

struct QwordPair { __m128i v; QwordPair() : v(_mm_setzero_si128()) {} };

class ProcessObjectsLocal : public TextureUpdateStage, public BSShaderProperty::ForEachVisitor {
public:
    ProcessObjectsLocal() throw()
        : unk030(), uiCount(0), uiFlags(0x01000000), uiPad(0)
    {
    }
    virtual BSVisit::BSVisitControl Run() throw();

    QwordPair unk030;
    uint32_t uiCount;
    uint32_t uiFlags;
    uint32_t uiPad;
    NiAVObject* pRoot;
    BSTextureStreamer::TextureModifyBatch kBatch;
    bool bUndo;
    bool bWait;
};

struct ThreadLock {
    uint32_t owningThread;
    volatile long lockCount;

    void Lock() throw()
    {
        const uint32_t uiThread = GetCurrentThreadId();
        if (owningThread == uiThread) {
            _InterlockedIncrement(&lockCount);
        } else {
            uint32_t uiSpins = 0;
            while (_InterlockedCompareExchange(&lockCount, 1, 0) != 0) {
                if (uiSpins < 10000) {
                    ++uiSpins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
            }
            owningThread = uiThread;
            _mm_mfence();
        }
    }
    void Unlock() throw()
    {
        const long count = lockCount;
        const long remaining = count - 1;
        if (remaining == 0) {
            owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&lockCount, remaining, count);
        } else {
            _InterlockedDecrement(&lockCount);
        }
    }
};

extern ThreadLock DAT_145ac6630;

struct Main {
    static void ForceUpgradeTextures(NiAVObject* apRoot, bool aUndo, bool aWait) throw();
};

// src: PC_PDB_2019 0x140d69ea0
void Main::ForceUpgradeTextures(NiAVObject* apRoot, bool aUndo, bool aWait) throw()
{
    DAT_145ac6630.Lock();
    ProcessObjectsLocal pol;
    pol.bUndo = aUndo;
    pol.bWait = aWait;
    pol.pRoot = apRoot;
    pol.Run();
    DAT_145ac6630.Unlock();
}
}   // namespace f4m_140d69ea0
