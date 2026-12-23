// src/f4staging/f4blk_141ae0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>

// @f4 0x141aee030
namespace f4m_141aee030 {
extern "C" float __cdecl powf(float base, float exponent);

// src: reasoned; maps x to (10^x - 1) / 9, so 0 gives 0 and 1 gives 1. Name unknown.
float FUN_141aee030(float x)
{
    return (powf(10.0f, x) - 1.0f) * 0.111111112f;
}
}   // namespace f4m_141aee030

// @f4 0x141aee060
namespace f4m_141aee060 {
extern "C" float __cdecl logf(float value);

extern float DAT_145b0d620;

// src: reasoned; the inverse curve: ln(9x + 1) times the global scale. Name unknown.
float FUN_141aee060(float x)
{
    return logf(x * 9.0f + 1.0f) * DAT_145b0d620;
}
}   // namespace f4m_141aee060

// @f4 0x141aee090
namespace f4m_141aee090 {
// src: RTTI
class BSISoundOutputModel
{
public:
    BSISoundOutputModel() {}
    virtual ~BSISoundOutputModel();

    void FUN_141aee090();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSISoundOutputModel::FUN_141aee090()
{
    this->BSISoundOutputModel::BSISoundOutputModel();
}
}   // namespace f4m_141aee090

// @f4 0x141aee0b0
namespace f4m_141aee0b0 {
// The destructor of BSISoundOutputModel::BSIAttenuationCharacteristics: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSISoundOutputModel {
// src: RTTI
class BSIAttenuationCharacteristics {
public:
    virtual ~BSIAttenuationCharacteristics();
};
}

BSISoundOutputModel::BSIAttenuationCharacteristics::~BSIAttenuationCharacteristics()
{
}
}   // namespace f4m_141aee0b0

// @f4 0x141aee0c0
namespace f4m_141aee0c0 {
// src: reasoned; clamps the 16-bit value to [low, high]. Name unknown.
void FUN_141aee0c0(short* value, short low, short high)
{
    if (*value > high) {
        *value = high;
    } else if (*value < low) {
        *value = low;
    }
}
}   // namespace f4m_141aee0c0

// @f4 0x141aee0e0
namespace f4m_141aee0e0 {
void* FUN_141aee0e0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_141aee0e0

// @f4 0x141aee0f0
namespace f4m_141aee0f0 {
struct AudioManager;
struct PlayingSound;

enum SoundAction
{
    ResumeSound = 1,
    PauseSound = 4
};

AudioManager* FUN_141ac9a70();
void FUN_141acb890(AudioManager* manager, PlayingSound* sound, SoundAction action,
                   uint16_t timeout, uint16_t transitionTime);

inline void ChangePlayback(PlayingSound* sound, SoundAction action,
                           uint16_t timeout, uint16_t transitionTime)
{
    FUN_141acb890(FUN_141ac9a70(), sound, action, timeout, transitionTime);
}

struct SoundHandle
{
    PlayingSound* sound;

    void FUN_141aee0f0(bool resume, uint16_t transitionTime);
};

void SoundHandle::FUN_141aee0f0(bool resume, uint16_t transitionTime)
{
    PlayingSound* playing = sound;
    if (playing)
        ChangePlayback(playing, resume ? ResumeSound : PauseSound, 4000, transitionTime);
}
}   // namespace f4m_141aee0f0

// @f4 0x141aee160
namespace f4m_141aee160 {
struct Holder {
    void* obj;
};

extern void* FUN_141ac9a70();
extern void FUN_141acb890(void* mgr, void* obj, uint32_t flag, uint16_t zero, uint16_t val);

void send_holder_14(Holder* h, bool a2, uint16_t a3) {
    void* obj = h->obj;
    if (obj) {
        uint32_t flag = a2 ? 1 : 4;
        FUN_141acb890(FUN_141ac9a70(), obj, flag, 0, a3);
    }
}
}   // namespace f4m_141aee160

// @f4 0x141aee1d0
namespace f4m_141aee1d0 {
struct SoundManager;
struct SoundSource;
SoundManager* FUN_141ac9a70();
void FUN_141acb890(SoundManager* manager, SoundSource* source, uint32_t priority, uint16_t fadeTime, uint16_t flags);

struct SoundHandle {
    void FUN_141aee1d0(bool important, uint16_t flags);

    SoundSource* source;
};

// Queues the source with a priority depending on importance.
void SoundHandle::FUN_141aee1d0(bool important, uint16_t flags) {
    SoundSource* current = source;
    if (current) {
        uint32_t priority = important ? 2 : 5;
        uint16_t fadeTime = 4000;
        FUN_141acb890(FUN_141ac9a70(), current, priority, fadeTime, flags);
    }
}
}   // namespace f4m_141aee1d0

// @f4 0x141aee240
namespace f4m_141aee240 {
struct Holder {
    void* obj;
};

extern void* FUN_141ac9a70();
extern void FUN_141acb890(void* mgr, void* obj, uint32_t flag, uint16_t zero, uint16_t val);

void send_holder(Holder* h, bool a2, uint16_t a3) {
    void* obj = h->obj;
    if (obj) {
        uint32_t flag = a2 ? 2 : 5;
        FUN_141acb890(FUN_141ac9a70(), obj, flag, 0, a3);
    }
}
}   // namespace f4m_141aee240

// @f4 0x141aee2b0
namespace f4m_141aee2b0 {
// FUN_141aee2b0: asks the global manager to apply the held object with mode 0 (when a_flag is
// set) or 3, passing the two 16-bit parameters.

struct ManagedObject;

struct ObjectManager
{
    void FUN_141acb890(ManagedObject* a_object, unsigned int a_mode, unsigned short a_param1,
                       unsigned short a_param2);
};

ObjectManager* FUN_141ac9a70();

struct ManagedObjectRef
{
    void FUN_141aee2b0(bool a_flag, unsigned short a_param1, unsigned short a_param2);

    ManagedObject* object;
};

void ManagedObjectRef::FUN_141aee2b0(bool a_flag, unsigned short a_param1, unsigned short a_param2)
{
    ManagedObject* held = object;
    if (held) {
        unsigned int mode = a_flag ? 0 : 3;
        FUN_141ac9a70()->FUN_141acb890(held, mode, a_param1, a_param2);
    }
}
}   // namespace f4m_141aee2b0

// @f4 0x141aee320
namespace f4m_141aee320 {
class Target_141aee320
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Detach();      // 0x18
};

struct Holder_141aee320
{
    Target_141aee320* target;   // 0x00
};

extern char DAT_145c08da0;

void* FUN_141ac9a70();
void FUN_141acd110(void* manager, uint32_t type, void* first, void* second, void* third, void* fourth, void* source);

// Detaches the held target and posts event 0x11 from DAT_145c08da0 to the manager.
void FUN_141aee320(Holder_141aee320* holder)
{
    if (holder->target)
    {
        holder->target->Detach();
        FUN_141acd110(FUN_141ac9a70(), 0x11, 0, 0, 0, 0, &DAT_145c08da0);
    }
}
}   // namespace f4m_141aee320

// @f4 0x141aee370
namespace f4m_141aee370 {
// src: PC_PDB_2019 0x141aee370

extern int DAT_145c08da0;

class BSISoundCategory {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
};

void* FUN_141ac9a70();
void FUN_141acd110(void* a, int b, int c, int d, BSISoundCategory* e, void* f, void* g);

class BSSoundCategoryHandle {
public:
    BSISoundCategory* pCategory;

    void SetFrequency(float afFrequencyCoeffecient);
};

void BSSoundCategoryHandle::SetFrequency(float afFrequencyCoeffecient)
{
    if (pCategory) {
        pCategory->Slot5();
        FUN_141acd110(FUN_141ac9a70(), 0x2e, 4, 0, pCategory, nullptr, &DAT_145c08da0);
    }
}
}   // namespace f4m_141aee370

// @f4 0x141aee3d0
namespace f4m_141aee3d0 {
// src: RTTI
class BSAudio
{
public:
    BSAudio() {}
    virtual ~BSAudio();

    void FUN_141aee3d0();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSAudio::FUN_141aee3d0()
{
    this->BSAudio::BSAudio();
}
}   // namespace f4m_141aee3d0

// @f4 0x141aee3f0
namespace f4m_141aee3f0 {
struct Record_141aee3f0
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char value;
};
bool FUN_141aee3f0(Record_141aee3f0* record)
{
    record->value = 0x1u;
    return true;
}
}   // namespace f4m_141aee3f0

// @f4 0x141aee400
namespace f4m_141aee400 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint8_t unk14;
};

void FUN_141aee400(UnkObject* self) {
    self->unk14 = 0;
}
}   // namespace f4m_141aee400

// @f4 0x141aee410
namespace f4m_141aee410 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member DAT_1438487e0;

// The part's member at +0x8.  src: reasoned name
struct Part {
    char unknown000[0x8];
    Member member;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    Member* FUN_141aee410() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_141aee410() const
{
    return part ? &part->member : &DAT_1438487e0;
}
}   // namespace f4m_141aee410

// @f4 0x141aee430
namespace f4m_141aee430 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member DAT_1438487a0;

// The part's member at +0x14.  src: reasoned name
struct Part {
    char unknown000[0x14];
    Member member;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    Member* FUN_141aee430() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_141aee430() const
{
    return part ? &part->member : &DAT_1438487a0;
}
}   // namespace f4m_141aee430

// @f4 0x141aee450
namespace f4m_141aee450 {
struct Data_141aee450
{
    char pad00[0x20];
    char payload[0x8];          // 0x20
};

struct Holder_141aee450
{
    void* unknown00;
    Data_141aee450* data;       // 0x08
};

extern char DAT_1438487c0;      // empty default

// The holder's payload, or the shared empty default when it has no data.
void* FUN_141aee450(Holder_141aee450* holder)
{
    return holder->data ? (void*)holder->data->payload : (void*)&DAT_1438487c0;
}
}   // namespace f4m_141aee450

// @f4 0x141aee470
namespace f4m_141aee470 {
class BSNullImplAudio;

void FUN_141aee470(BSNullImplAudio*)
{
}
}   // namespace f4m_141aee470

// @f4 0x141aee480
namespace f4m_141aee480 {
class BSNullImplAudio;

void FUN_141aee480(BSNullImplAudio*)
{
}
}   // namespace f4m_141aee480

// @f4 0x141aee490
namespace f4m_141aee490 {
class BSNullImplAudio;

void FUN_141aee490(BSNullImplAudio*)
{
}
}   // namespace f4m_141aee490

// @f4 0x141aee4a0
namespace f4m_141aee4a0 {
class BSNullImplAudio;

void FUN_141aee4a0(BSNullImplAudio*)
{
}
}   // namespace f4m_141aee4a0

// @f4 0x141aee4b0
namespace f4m_141aee4b0 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned char u14;
};
extern void* DAT_142e09658[];

Object* FUN_141aee4b0(Object* apThis)
{
	apThis->pVtable = DAT_142e09658;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u14 = 0;
	return apThis;
}
}   // namespace f4m_141aee4b0

// @f4 0x141aee4d0
namespace f4m_141aee4d0 {
unsigned __int64* FUN_141aee4d0(unsigned __int64* destination, unsigned __int64 value)
{
    *destination = value;
    return destination;
}
}   // namespace f4m_141aee4d0

// @f4 0x141aee4e0
namespace f4m_141aee4e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSAudio@@)
class BSAudio {
public:
    virtual ~BSAudio() {}
};

// src: RTTI (slot 0 of BSAudio's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSAudio* object, unsigned int flags)
{
    object->BSAudio::~BSAudio();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aee4e0

// @f4 0x141aee540
namespace f4m_141aee540 {
void FUN_141af1e60();

void FUN_141aee540(void)
{
    FUN_141af1e60();
    return;
}
}   // namespace f4m_141aee540

// @f4 0x141aee550
namespace f4m_141aee550 {
void FUN_141af1f90();

void FUN_141aee550(void)
{
    FUN_141af1f90();
    return;
}
}   // namespace f4m_141aee550

// @f4 0x141aee560
namespace f4m_141aee560 {
void FUN_141aee6c0();

void FUN_141aee560(void)
{
    FUN_141aee6c0();
    return;
}
}   // namespace f4m_141aee560

// @f4 0x141aee570
namespace f4m_141aee570 {
struct QueueNode
{
    uint8_t payload[0x28];
    QueueNode* next;
    QueueNode* previous;
};

struct NodeQueue
{
    QueueNode* first;
    QueueNode* last;
};

QueueNode* FUN_141aee570(NodeQueue* queue)
{
    QueueNode* node = 0;
    if (queue->first || queue->last)
    {
        node = queue->first;
        if (node == queue->last)
        {
            queue->last = 0;
            queue->first = 0;
        }
        else
        {
            QueueNode* next = node->next;
            queue->first = next;
            if (next)
                next->previous = 0;
            node->next = 0;
            node->previous = 0;
        }
    }
    return node;
}
}   // namespace f4m_141aee570

// @f4 0x141aee5c0
namespace f4m_141aee5c0 {
struct Node
{
    uint8_t unknown000[0x28];
    Node* previous;
    Node* next;
};

struct List
{
    Node* last;
    Node* first;
};

void FUN_141aee5c0(List* list, Node* node)
{
    Node* tail = list->last;
    if (tail == 0 && list->first == tail)
    {
        list->first = node;
        list->last = node;
        return;
    }
    node->previous = tail;
    node->next = 0;
    list->last->next = node;
    list->last = node;
}
}   // namespace f4m_141aee5c0

// @f4 0x141aee600
namespace f4m_141aee600 {
class NiAVObject;

template <class T> class NiPointer {
public:
    ~NiPointer();

private:
    T* ptr;
};

class BSSoundMessage {
public:
    union {
        float vector3[3];
        unsigned short curve[5];
    };
    __int64 iData;
    void* pData;
    NiPointer<NiAVObject> spData;
    BSSoundMessage* pNext;
    BSSoundMessage* pPrev;
    unsigned int uiID;
    unsigned int uiMessage : 31;
    unsigned int bitForwarded : 1;
};

class SoundMessageList {
public:
    BSSoundMessage* RemoveTail();

private:
    BSSoundMessage* pHead;
    BSSoundMessage* pTail;
};

// src: PC_PDB_2019 0x141aee600
BSSoundMessage* SoundMessageList::RemoveTail() {
    BSSoundMessage* message = nullptr;
    if (pHead || pTail) {
        message = pTail;
        if (pHead == message) {
            pTail = nullptr;
            pHead = nullptr;
        } else {
            pTail = message->pPrev;
            if (pTail)
                pTail->pNext = nullptr;
            message->pNext = nullptr;
            message->pPrev = nullptr;
        }
    }
    return message;
}
}   // namespace f4m_141aee600

// @f4 0x141aee650
namespace f4m_141aee650 {
// A queued render command; only the intrusive links this function touches are named.
struct RenderCommand;

struct RenderCommandLinks
{
    RenderCommand* next;
    RenderCommand* prev;

    RenderCommandLinks(RenderCommand* next_, RenderCommand* prev_) : next(next_), prev(prev_) {}
};

struct RenderCommand
{
    RenderCommandLinks& Links() { return *reinterpret_cast<RenderCommandLinks*>(reinterpret_cast<char*>(this) + 0x28); }
};

struct RenderCommandList
{
    RenderCommand* head;
    RenderCommand* tail;

    void PushBack(RenderCommand* command);
};

// src: reasoned name: appends a node to a head/tail intrusive doubly linked list (next +0x28, prev +0x30);
// the callers queue freshly built render commands into a per-pass list.
void RenderCommandList::PushBack(RenderCommand* command)
{
    if (!head && !tail) {
        head = command;
        tail = command;
        return;
    }
    command->Links() = RenderCommandLinks(0, tail);
    tail->Links().next = command;
    tail = command;
}
}   // namespace f4m_141aee650

// @f4 0x141aee690
namespace f4m_141aee690 {
// src: REASONED exchanges the two corresponding fields in each record.
void ExchangeQwordPairsAt0And8With0And8(uint64_t* first, uint64_t* second) {
    const uint64_t savedFirst = second[0];
    const uint64_t savedSecond = second[1];
    second[0] = first[0];
    second[1] = first[1];
    first[0] = savedFirst;
    first[1] = savedSecond;
}
}   // namespace f4m_141aee690

// @f4 0x141aee7c0
namespace f4m_141aee7c0 {
void FUN_141aee970();

void FUN_141aee7c0(void)
{
    FUN_141aee970();
    return;
}
}   // namespace f4m_141aee7c0

// @f4 0x141aee7d0
namespace f4m_141aee7d0 {
// src: engine scrap-heap deferred-free queue (DAT_1438cc980 is the scrap heap,
// DAT_1438cce00 its initialisation state, seen in sibling functions).
extern "C" __declspec(dllimport) unsigned __int64 GetTickCount64(void);

extern "C" uint32_t DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980;

void FUN_141adefd0(void* object);
void FUN_141b0f450(void* heap, uint32_t* state);
void FUN_141b0f2e0(void* heap, void* object, uint32_t flags);

struct DeferredNode {
    DeferredNode* unk00;
    DeferredNode* unk08;
    DeferredNode* unk10;
    DeferredNode* unk18;
    DeferredNode* unk20;
    DeferredNode* next;
};

struct DeferredQueue {
    DeferredNode* head;
    unsigned __int64 lastFlushTime;
    uint32_t pendingCount;
    bool enabled;
};

void FUN_141aee7d0(DeferredQueue* queue, DeferredNode** slot)
{
    if (!*slot)
        return;
    if (queue->enabled && queue->pendingCount > 0x200 &&
        GetTickCount64() - queue->lastFlushTime > 1000) {
        DeferredNode* node = *slot;
        if (node) {
            FUN_141adefd0(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        *slot = 0;
        return;
    }
    (*slot)->next = queue->head;
    queue->head = *slot;
    ++queue->pendingCount;
    *slot = 0;
}
}   // namespace f4m_141aee7d0

// @f4 0x141aee890
namespace f4m_141aee890 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool aligned);

    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class NiAVObject;
template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

private:
    T* object;
};

class BSSoundMessage {
public:
    BSSoundMessage()
        : iData(0), pData(nullptr), pNext(nullptr), pPrev(nullptr), uiID(-1), uiMessage(0), bitForwarded(0) {
        memset(&vector3, 0, sizeof(vector3));
    }

private:
    friend class SoundMessageStack;

    struct SoundVector {
        float x;
        float y;
        float z;
    };
    union {
        SoundVector vector3;
        unsigned short curve[5];
    };
    __int64 iData;
    void* pData;
    NiPointer<NiAVObject> spData;
    BSSoundMessage* pNext;
    BSSoundMessage* pPrev;
    unsigned int uiID;
    unsigned int uiMessage : 31;
    unsigned int bitForwarded : 1;
};

class SoundMessageStack {
public:
    BSSoundMessage* Pop();

private:
    BSSoundMessage* pHead;
    unsigned __int64 lastAllocationTime;
    unsigned int count;
    bool canAllocate;
};

// src: PC_PDB_2019 0x141aee890
BSSoundMessage* SoundMessageStack::Pop() {
    BSSoundMessage* message = nullptr;
    if (pHead) {
        message = pHead;
        pHead = message->pNext;
        message->pNext = nullptr;
        --count;
    } else if (canAllocate) {
        void* storage = MemoryManager::GetSingleton()->Allocate(sizeof(BSSoundMessage), 0, false);
        message = storage ? ::new (storage) BSSoundMessage : nullptr;
        message->pNext = nullptr;
        lastAllocationTime = GetTickCount64();
    }
    return message;
}
}   // namespace f4m_141aee890

// @f4 0x141aee970
namespace f4m_141aee970 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

class RefCounted_141aee970
{
public:
    virtual void Unk00();
    virtual void DeleteThis();      // 0x08

    volatile long refCount;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Ptr_141aee970
{
    Ptr_141aee970() throw() : object(0) {}
    Ptr_141aee970(RefCounted_141aee970* p) throw() : object(p)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~Ptr_141aee970() throw()
    {
        RefCounted_141aee970* p = object;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }
    Ptr_141aee970& operator=(RefCounted_141aee970* p) throw()
    {
        RefCounted_141aee970* old = object;
        if (old != p)
        {
            if (p)
                _InterlockedIncrement(&p->refCount);
            object = p;
            if (old && AtomicDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }

    RefCounted_141aee970* object;
};

void FUN_141ba5830(Ptr_141aee970* ptr) throw();

struct Node_141aee970
{
    char pad00[0x20];
    Ptr_141aee970 object;   // 0x20

    ~Node_141aee970() throw() {}
    static void operator delete(void* p) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
    }
};

struct Owner_141aee970
{
    char pad00[0x14];
    uint8_t flag;   // 0x14

    Node_141aee970* FUN_141aee890() throw();
    void FUN_141aee970() throw();
};

void FUN_141aee970(Owner_141aee970* self)
{
    uint8_t saved = self->flag;
    self->flag = 0;
    Node_141aee970* node = self->FUN_141aee890();
    while (node)
    {
        if (node)
        {
            if (node->object.object)
            {
                {
                    Ptr_141aee970 tmp(node->object.object);
                    FUN_141ba5830(&tmp);
                }
                node->object = 0;
            }
            delete node;
        }
        node = self->FUN_141aee890();
    }
    self->flag = saved;
}
}   // namespace f4m_141aee970

// @f4 0x141aeea60
namespace f4m_141aeea60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141adefd0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141aeea60(void* apArg1, int apArg2)
{
    FUN_141adefd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141aeea60

// @f4 0x141aeeaf0
namespace f4m_141aeeaf0 {
struct Object
{
    uint8_t unknown000[0x98];
    uint32_t flags;
};

bool FUN_141aeeaf0(Object* object, bool enable)
{
    uint32_t flags = object->flags;
    if (enable)
        flags |= 8;
    else
        flags &= 0xfffffff7;
    flags &= 0xfffffffe;
    flags |= 4;
    object->flags = flags;
    if (!enable)
    {
        flags |= 0x400;
        object->flags = flags;
    }
    return enable;
}
}   // namespace f4m_141aeeaf0

// @f4 0x141aeeb30
namespace f4m_141aeeb30 {
extern "C" float __cdecl powf(float base, float exponent);

short FUN_141aeeb70(void* object);

// src: reasoned; 10 to the power of FUN_141aeeb70's millibel value / 2000 (a linear gain). Name unknown.
float FUN_141aeeb30(void* object)
{
    return powf(10.0f, (float)FUN_141aeeb70(object) * 0.0005f);
}
}   // namespace f4m_141aeeb30

// @f4 0x141aeeb70
namespace f4m_141aeeb70 {
namespace BSISoundCategoryUtils {
enum FadeType { kEffectiveAttenuation = 6 };
}

class BSISoundCategory {
public:
    virtual ~BSISoundCategory();
    virtual bool Matches(const BSISoundCategory* category, bool includeChildren) const = 0;
    virtual float GetCategoryVolume() const = 0;
    virtual void SetCategoryVolume(float volume) = 0;
    virtual float GetCategoryFrequency() const = 0;
    virtual void SetCategoryFrequency(float frequency) = 0;
    virtual uint16_t GetCategoryAttenuation(BSISoundCategoryUtils::FadeType type) const = 0;
};

class BSISoundOutputModel {
public:
    virtual ~BSISoundOutputModel();
    virtual bool Is3D() const = 0;
    virtual bool Is2DRadius() const = 0;
    virtual bool Is2D() const = 0;
    virtual bool OverridesSoundType() const = 0;
    virtual bool UsesSpeakerBias() const = 0;
    virtual bool UsesAttenuationCurve() const = 0;
    virtual bool DoGetAudibility(float distance) const = 0;
    virtual unsigned int GetOutputType() const = 0;
    virtual bool UsesCustomReverb() const = 0;
    virtual float DoGetReverbSendLevel() const = 0;
    virtual unsigned int GetOutputChannels() const = 0;
    virtual uint16_t GetStaticAttenuation() const = 0;
};

class BSGameSound;

class BSAudioManager {
public:
    bool CategoryAttenOverride(const BSGameSound& sound, uint16_t& attenuation);

    char managerState[0x210];
    float masterVolume;
};

extern "C" BSAudioManager* FUN_141ac9a70();

namespace BSAudioUtil {
short AmplitudeToMillibels(float amplitude);
}

class BSGameSound {
public:
    bool Is3DSound() const {
        bool is3D = static_cast<uint8_t>(soundFlags) & 1;
        if (outputModel)
            is3D = outputModel->OverridesSoundType() && outputModel->Is3D();
        return is3D;
    }

    bool Is2DRadiusSound() const {
        bool is2DRadius = static_cast<uint8_t>(soundFlags >> 2) & 1;
        if (outputModel)
            is2DRadius = outputModel->OverridesSoundType() && outputModel->Is2DRadius();
        return is2DRadius;
    }

protected:
    short CalcEffectiveVolumeMillibels() const;

private:
    char soundState[0x70];
    const BSISoundCategory* category;
    const BSISoundOutputModel* outputModel;
    char playbackState[0x14];
    uint32_t soundFlags;
    char volumeState[0xc];
    float volume;
    char envelopeState[0xc];
    uint16_t staticAttenuation;
    uint16_t fadeAttenuation;
    uint16_t distanceAttenuation;
    uint16_t modulationAttenuation;
};

// src: PC_PDB_2019 0x141aeeb70
short BSGameSound::CalcEffectiveVolumeMillibels() const {
    float amplitude = FUN_141ac9a70()->masterVolume * volume;
    uint16_t categoryAttenuation = 0;
    if (category) {
        amplitude *= category->GetCategoryVolume();
        if (!FUN_141ac9a70()->CategoryAttenOverride(*this, categoryAttenuation))
            categoryAttenuation = category->GetCategoryAttenuation(BSISoundCategoryUtils::kEffectiveAttenuation);
    }

    int millibels = BSAudioUtil::AmplitudeToMillibels(amplitude);
    const uint16_t outputAttenuation = !outputModel ? static_cast<uint16_t>(0) : outputModel->GetStaticAttenuation();
    millibels -= fadeAttenuation + modulationAttenuation + staticAttenuation + outputAttenuation + categoryAttenuation;
    if (Is3DSound() || Is2DRadiusSound())
        millibels -= distanceAttenuation;
    if (millibels > 0)
        return 0;
    return static_cast<short>(millibels < -10000 ? -10000 : millibels);
}
}   // namespace f4m_141aeeb70

// @f4 0x141aeeec0
namespace f4m_141aeeec0 {
extern const float DAT_142c5442c;
extern const float DAT_142c48d60;

struct Source_141aeeec0 {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual float GetLimit();      // 0x20 slot below
};

struct Actor_141aeeec0 {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual float GetDefault();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual float GetMin();
  virtual bool IsLocked();
};

struct Resolver_141aeeec0;
Resolver_141aeeec0 *FUN_141ac9a70();
bool FUN_141acaee0(Resolver_141aeeec0 *r, unsigned __int64 key, float *value);

struct Holder_141aeeec0 {
  char pad00[0x70];
  Actor_141aeeec0 *actor;
  unsigned __int64 key;
  char pad80[0x98 - 0x80];
  unsigned flags;
  char padA0[0xb0 - 0x9c];
  float cached;

  bool HasFlag() const { return (flags >> 8) & 1; }

  float FUN_141aeeec0();
};

float Holder_141aeeec0::FUN_141aeeec0() {
  Actor_141aeeec0 *a = actor;
  float minimum = DAT_142c5442c;
  bool locked = false;
  if (a) {
    minimum = a->GetMin();
    locked = a->IsLocked();
  }
  float value = DAT_142c48d60;
  if (HasFlag() && locked)
    return cached;
  unsigned __int64 k = key;
  float result;
  if (!FUN_141acaee0(FUN_141ac9a70(), k, &value) && a)
    result = a->GetDefault();
  else
    result = value;
  if (!(result >= minimum))
    result = minimum;
  cached = result;
  return result;
}
}   // namespace f4m_141aeeec0

// @f4 0x141aeefa0
namespace f4m_141aeefa0 {
__int64 FUN_141aefb10(__int64, __int64);

int FUN_141aeefa0(int value, int value2, int value3, int value4, __int64 obj)
{
    unsigned int value5;
    unsigned int value6;
    unsigned int value7;
    unsigned int result;
    __int64 value8;
    __int64 value9;
    value5 = value3;
    value6 = *(int*)((char*)obj + 0x10);
    value7 = value;
    result = value4;
    if (value6 != 0) {
        value8 = FUN_141aefb10(obj, (__int64)&value);
        if ((unsigned int)value8 == -1) {
            value9 = value6 + -1;
        } else {
            if ((unsigned int)value8 == 0) goto done;
            value9 = (unsigned int)value8 + -1;
        }
        value5 = *(int*)((char*)*(__int64*)obj + value9 * 4);
        done:
        if (value7 > value5) {
            result = value7 - value5 + value4;
        }
        result = result > (unsigned int)value2 ? value4 : result;
    }
    return result;
}
}   // namespace f4m_141aeefa0
