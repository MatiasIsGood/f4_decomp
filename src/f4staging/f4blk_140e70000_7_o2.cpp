// src/f4staging/f4blk_140e70000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140e77520
namespace f4m_140e77520 {
// Resets an actor's movement/package state: clears the queued entries and
// owned lists, releases the current owners and, when an actor is given and
// the state data exists, restarts its processing.

extern int DAT_1438cce00;
extern int DAT_1438cce04;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* heap, int* initState);

static inline void HeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

struct Owner_140e33e70;
Owner_140e33e70* ReleaseOwner(Owner_140e33e70* owner, unsigned int flags);

struct SharedData {
    ~SharedData() { FUN_140080790(); }
    void FUN_140080790();
    long refCount;
    static void operator delete(void* memory) { HeapFree(memory); }
};

struct QueuedEntry {
    ~QueuedEntry()
    {
        if (shared && _InterlockedDecrement(&shared->refCount) == 0)
            delete shared;
    }
    static void operator delete(void* memory) { HeapFree(memory); }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    SharedData* shared;                     // +0x18
};

struct EntryNode {
    void FUN_140e33720();
    static void operator delete(void* memory) { HeapFree(memory); }
    QueuedEntry* item;
    EntryNode* next;
};

struct EntryList {
    bool IsEmpty() const { return !head.next && !head.item; }
    void Remove(QueuedEntry* entry)
    {
        EntryNode* first = head.next;
        if (!first && !head.item)
            return;
        EntryNode* node = &head;
        EntryNode* prev = &head;
        while (node) {
            if (node->item == entry) {
                if (node == &head) {
                    if (first) {
                        head.next = first->next;
                        head.item = first->item;
                        first->next = 0;
                        first->FUN_140e33720();
                        HeapFree(first);
                    } else {
                        head.item = 0;
                    }
                } else {
                    prev->next = node->next;
                    node->next = 0;
                    node->FUN_140e33720();
                    HeapFree(node);
                }
                return;
            }
            prev = node;
            node = node->next;
        }
    }
    void FUN_140e34610(Owner_140e33e70** owner, uint64_t a3, uint64_t a4);
    EntryNode head;
};

struct OwnedNode {
    ~OwnedNode() { FUN_1400b4b70(0, 0); }
    void FUN_1400b4b70(uint64_t a2, uint64_t a3);
    static void operator delete(void* memory) { HeapFree(memory); }
    uint64_t unk00;
    OwnedNode* next;                        // +0x08
};

struct OwnedList {
    void Clear()
    {
        while (head) {
            OwnedNode* next = head->next;
            head->next = 0;
            delete head;
            head = next;
        }
        count = 0;
    }
    uint64_t count;
    OwnedNode* head;                        // +0x08
};

struct MoveData {
    uint64_t unk000[21];
    OwnedList owned;                        // +0xa8
    uint32_t unk0B8[187];
    int32_t unk3A4;                         // +0x3a4
    uint64_t unk3A8;
    uint64_t unk3B0;                        // +0x3b0
    uint64_t unk3B8[3];
    uint64_t unk3D0;                        // +0x3d0
    uint64_t unk3D8[23];
    uint32_t unk490;
    uint16_t unk494;                        // +0x494
    uint16_t unk496;
    uint32_t unk498;
    uint8_t unk49C;                         // +0x49c
    uint8_t unk49D[6];
    uint8_t unk4A3;                         // +0x4a3
    uint8_t unk4A4;                         // +0x4a4
    uint8_t unk4A5[6];
    uint8_t unk4AB;                         // +0x4ab
};

struct OwnerRef {
    void Release()
    {
        if (ptr) {
            ReleaseOwner(ptr, 1);
            ptr = 0;
        }
    }
    Owner_140e33e70* ptr;
};

struct StateFlags {
    void Clear(uint32_t mask) { bits &= ~mask; }
    uint32_t bits;
};

class ActorState {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0a(); virtual void V0b();
    virtual void V0c(); virtual void V0d(); virtual void V0e(); virtual void V0f();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1a(); virtual void V1b();
    virtual void V1c(); virtual void V1d(); virtual void V1e(); virtual void V1f();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual int V24();
    StateFlags flags;                       // +0x08
};

struct Actor {
    bool FUN_140dff2b0();
    void FUN_140dafed0();
    uint64_t unk000[37];
    ActorState state;                       // +0x128
};

struct MoveController {
    void FUN_140e77520(Actor* actor);

    void FUN_140e358c0(Actor* actor, uint64_t a3, bool a4);
    void FUN_140e2a1f0(uint64_t a2);
    void FUN_140e2a310();
    void FUN_140e3cc70();
    void FUN_140e2d170(uint64_t a2);
    void FUN_140e2b850(uint64_t a2);
    void FUN_140e611a0(MoveData* data);
    void FUN_140e6fbc0(Actor* actor, int type);
    void FUN_140e45650(Actor* actor, bool a3);

    uint64_t unk000;
    MoveData* data;                         // +0x08
    uint64_t unk010[11];
    EntryList entries;                      // +0x68
    OwnedList owned;                        // +0x78
    OwnerRef owner;                         // +0x88
    Owner_140e33e70* pendingOwner;          // +0x90
    uint64_t unk098[5];
    int32_t unkC0;                          // +0xc0
};

void MoveController::FUN_140e77520(Actor* actor)
{
    if (data) {
        data->unk494 = 2;
        if (actor && data && data->unk4AB) {
            FUN_140e358c0(actor, 0, true);
            if (data)
                data->unk4AB = 0;
        }
        FUN_140e2a1f0(0);
        FUN_140e2a310();
        FUN_140e3cc70();
        FUN_140e2d170(0);
        data->unk3D0 = 0;
        if (owner.ptr)
            ReleaseOwner(owner.ptr, 1);
        owner.ptr = 0;
        data->unk49C = 0;
        EntryNode* list = &entries.head;
        while (list->next || list->item) {
            QueuedEntry* entry = list->item;
            if (entry) {
                SharedData* shared = entry->shared;
                if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
                    shared->FUN_140080790();
                    HeapFree(shared);
                }
                HeapFree(entry);
                EntryNode* first = list->next;
                if (first || list->item) {
                    EntryNode* node = &entries.head;
                    EntryNode* prev = &entries.head;
                    while (node) {
                        if (node->item == entry) {
                            if (node == list) {
                                if (first) {
                                    list->next = first->next;
                                    list->item = first->item;
                                    first->next = 0;
                                    first->FUN_140e33720();
                                    HeapFree(first);
                                } else {
                                    list->item = 0;
                                }
                            } else {
                                prev->next = node->next;
                                node->next = 0;
                                node->FUN_140e33720();
                                HeapFree(node);
                            }
                            break;
                        }
                        prev = node;
                        node = node->next;
                    }
                }
            }
        }
        data->unk3B0 = 0;
        data->unk4A3 = 0;
        data->unk4A4 = 0;
        OwnedList* dataOwned = &data->owned;
        while (dataOwned->head) {
            OwnedNode* next = dataOwned->head->next;
            dataOwned->head->next = 0;
            OwnedNode* dead = dataOwned->head;
            if (dead) {
                dead->FUN_1400b4b70(0, 0);
                HeapFree(dead);
            }
            dataOwned->head = next;
        }
        dataOwned->count = 0;
        while (owned.head) {
            OwnedNode* next = owned.head->next;
            owned.head->next = 0;
            OwnedNode* dead = owned.head;
            if (dead) {
                dead->FUN_1400b4b70(0, 0);
                HeapFree(dead);
            }
            owned.head = next;
        }
        owned.count = 0;
        unkC0 = DAT_1438cce04;
        if (actor && !actor->FUN_140dff2b0()) {
            FUN_140e611a0(data);
            actor->FUN_140dafed0();
            ActorState* state = &actor->state;
            state->flags.Clear(0x40000000);
            if (state->V24() == 0) {
                const int& value = data ? data->unk3A4 : DAT_1438cce04;
                if (value != 0)
                    FUN_140e6fbc0(actor, 9);
            }
        }
        FUN_140e45650(actor, true);
    } else {
        FUN_140e2a1f0(0);
        FUN_140e2d170(0);
        FUN_140e2b850(0);
        FUN_140e2a310();
        unkC0 = 0;
        owner.Release();
        if (pendingOwner) {
            entries.FUN_140e34610(&pendingOwner, 0, 0);
            if (pendingOwner)
                ReleaseOwner(pendingOwner, 1);
            pendingOwner = 0;
        }
        EntryNode* list = &entries.head;
        while (list->next || list->item) {
            QueuedEntry* entry = list->item;
            if (entry) {
                SharedData* shared = entry->shared;
                if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
                    shared->FUN_140080790();
                    HeapFree(shared);
                }
                HeapFree(entry);
                EntryNode* first = list->next;
                if (first || list->item) {
                    EntryNode* node = &entries.head;
                    EntryNode* prev = &entries.head;
                    while (node) {
                        if (node->item == entry) {
                            if (node == list) {
                                if (first) {
                                    list->next = first->next;
                                    list->item = first->item;
                                    first->next = 0;
                                    first->FUN_140e33720();
                                    HeapFree(first);
                                } else {
                                    list->item = 0;
                                }
                            } else {
                                prev->next = node->next;
                                node->next = 0;
                                node->FUN_140e33720();
                                HeapFree(node);
                            }
                            break;
                        }
                        prev = node;
                        node = node->next;
                    }
                }
            }
        }
        while (owned.head) {
            OwnedNode* next = owned.head->next;
            owned.head->next = 0;
            OwnedNode* dead = owned.head;
            if (dead) {
                dead->FUN_1400b4b70(0, 0);
                HeapFree(dead);
            }
            owned.head = next;
        }
        owned.count = 0;
    }
}
}   // namespace f4m_140e77520

// @f4 0x140e77ba0
namespace f4m_140e77ba0 {
class Actor;
class TESObjectREFR;

extern unsigned DAT_1438cce04;
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void Delete() throw() { DeleteThis(); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      Delete();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  template <class U> BSPointerHandle(const BSPointerHandle<U, Handle> &aRhs) { this->iBits = aRhs.iBits; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle() throw();
};
class AIProcess;
class ActiveEffect;
class Actor : public TESObjectREFR {
public:
  char refData[0x300 - 0x30];
  AIProcess *currentProcess;
  char actorData[0x43c - 0x308];
  unsigned uiFlags;
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
struct CommandedActorData {
  ActorHandle hActor;
  ActiveEffect *pEffect;
  CommandedActorData(ActiveEffect *apEffect) : pEffect(apEffect) {}
};
struct MiddleHighProcessData {
  char data[0x3b8];
  ActorHandle hCommandingActor;
};
struct SaveLoadManager {
  char saveLoadState[0x360];
  unsigned iGlobalFlags;
  bool GetFlag(unsigned bit) const { return ((iGlobalFlags >> bit) & 1) != 0; }
};
extern SaveLoadManager *DAT_145a73360;
extern BSSpinLock DAT_145ac79b0;
class AIProcess {
public:
  void *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  void SetCommandingActor(ActorHandle ahCommandingActor, Actor *apProcessOwner, ActiveEffect *apCommandEffect);
private:
  void RemoveCommandedActor(CommandedActorData &arCommandedActorData) throw();
  void AddCommandedActor(CommandedActorData &arCommandedActorData, Actor *apProcessOwner) throw();
};
// src: PC_PDB_2019 0x140e77ba0
void AIProcess::SetCommandingActor(ActorHandle ahCommandingActor, Actor *apProcessOwner, ActiveEffect *apCommandEffect) {
  if (pMiddleHigh) {
    BSAutoLock<BSSpinLock> lock(DAT_145ac79b0);
    if (pMiddleHigh->hCommandingActor.iBits != ahCommandingActor.iBits || DAT_145a73360->GetFlag(1)) {
      CommandedActorData cad(apCommandEffect);
      cad.hActor = apProcessOwner ? ActorHandle(apProcessOwner->GetHandle()) : *reinterpret_cast<const ActorHandle *>(&DAT_1438cce04);
      NiPointer<Actor> spoldCommander;
      ActorManager::GetSmartPointer(pMiddleHigh->hCommandingActor, spoldCommander);
      if (spoldCommander && spoldCommander->currentProcess)
        spoldCommander->currentProcess->RemoveCommandedActor(cad);
      if (ahCommandingActor.iBits != DAT_1438cce04)
        apProcessOwner->uiFlags |= 0x10000;
      else
        apProcessOwner->uiFlags &= ~0x10000;
      pMiddleHigh->hCommandingActor = ahCommandingActor;
      NiPointer<Actor> spnewCommander;
      ActorManager::GetSmartPointer(ahCommandingActor, spnewCommander);
      if (spnewCommander && spnewCommander->currentProcess)
        spnewCommander->currentProcess->AddCommandedActor(cad, spnewCommander);
    }
  }
}
}   // namespace f4m_140e77ba0

// @f4 0x140e77d60
namespace f4m_140e77d60 {
struct Target_140e77d60
{
    char pad00[0x3b8];
    uint32_t value;                   // 0x3b8
};

struct Holder_140e77d60
{
    char pad00[8];
    Target_140e77d60* target;         // 0x08
};

extern uint32_t DAT_1438cce04;

uint32_t* FUN_140e77d60(Holder_140e77d60* self, uint32_t* out)
{
    const uint32_t* p;
    if (self->target)
        p = &self->target->value;
    else
        p = &DAT_1438cce04;
    *out = *p;
    return out;
}
}   // namespace f4m_140e77d60

// @f4 0x140e77d90
namespace f4m_140e77d90 {
// addr: 0x140e77d90

// src: PC_PDB_2019 0x140e77d90
// src: public symbol name, PC_PDB_2019 0x140e77d90 AIProcess::InvalidateCommandedActorEffect

class ActiveEffect;

// One commanded-actor entry: the actor that is commanded and the effect that commands it.
// src: PC_PDB_2019 (element size 0x10, the effect pointer at +8)
struct CommandedActorData_140e77d90 {
    uint32_t hActor;
    uint32_t uiUnused;
    ActiveEffect* pEffect;
};

class CommandedActorDataArray_140e77d90 {
public:
    typedef CommandedActorData_140e77d90* iterator;
    CommandedActorData_140e77d90* data;
    uint32_t uiCapacity;
    uint32_t uiUnused;
    uint32_t size;
    bool empty() const { return size == 0; }
    iterator begin() { return empty() ? 0 : data; }
    iterator end() { return empty() ? 0 : data + size; }
};

class MiddleHighProcessData_140e77d90 {
public:
    unsigned char ucUnused[0x108];
    CommandedActorDataArray_140e77d90 CommandedActors;
};

class AIProcess_140e77d90 {
public:
    unsigned char ucUnused[8];
    MiddleHighProcessData_140e77d90* pMiddleHigh;
public:
    void FUN_140e77d90(ActiveEffect* apCommandEffect);
};

extern BSSpinLock DAT_145ac79b0;

void AIProcess_140e77d90::FUN_140e77d90(ActiveEffect* apCommandEffect)
{
    if (pMiddleHigh)
    {
        BSAutoLock<BSSpinLock> lock(DAT_145ac79b0);
        CommandedActorDataArray_140e77d90& rArray = pMiddleHigh->CommandedActors;
        CommandedActorDataArray_140e77d90::iterator it = rArray.begin();
        CommandedActorDataArray_140e77d90::iterator itEnd = rArray.end();
        for (; it != itEnd; ++it)
        {
            if (it->pEffect == apCommandEffect)
                it->pEffect = 0;
        }
    }
}
}   // namespace f4m_140e77d90

// @f4 0x140e77e70
namespace f4m_140e77e70 {
// The part's value at +0x3d8.  src: reasoned name
struct Part {
    char unknown000[0x3d8];
    void* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void* FUN_140e77e70() const;
};

// The part's value, or null when there is no part.
void* Owner::FUN_140e77e70() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e77e70

// @f4 0x140e77e90
namespace f4m_140e77e90 {
struct Object;
struct Type1_8;
struct Arg2;
struct Arg1;

struct Object
{
	char pad00[0x8];
	Type1_8* p8;
};

struct Type1_8
{
	char pad00[0x3a4];
	unsigned int u3a4;
};

struct Arg2
{
	unsigned int u0;
};

class Member128_Arg1
{
public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual unsigned int V36();
};

struct Arg1
{
	char pad00[0x128];
	Member128_Arg1 k128;
};

extern unsigned int DAT_1438cce04;
void FUN_140e6fbc0(Object*, Arg1*, unsigned int);

void FUN_140e77e90(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	if (apThis->p8)
	{
	if (apArg2->u0 != DAT_1438cce04)
	{
	unsigned int r0 = apArg1->k128.V36();
	if ((unsigned int)r0 != 9)
	{
	unsigned int v0 = apArg2->u0;
	apThis->p8->u3a4 = v0;
	return;
	}
	}
	FUN_140e6fbc0(apThis, apArg1, 9);
	}
}
}   // namespace f4m_140e77e90

// @f4 0x140e77f20
namespace f4m_140e77f20 {
// The part's byte setting at +0x4a3.  src: reasoned name
struct Part {
    char unknown000[0x4a3];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e77f20(bool value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e77f20(bool value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e77f20

// @f4 0x140e77f40
namespace f4m_140e77f40 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4A3(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1187]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e77f40

// @f4 0x140e77f60
namespace f4m_140e77f60 {
// The part's byte setting at +0x4a4.  src: reasoned name
struct Part {
    char unknown000[0x4a4];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e77f60(bool value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e77f60(bool value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e77f60

// @f4 0x140e77f80
namespace f4m_140e77f80 {
bool FUN_140e77f80(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  const char *nested = *reinterpret_cast<char *const *>(bytes + 8);
  if (nested && *reinterpret_cast<const uint8_t *>(nested + 0x4a4)) {
    return true;
  }
  return false;
}
}   // namespace f4m_140e77f80

// @f4 0x140e77fa0
namespace f4m_140e77fa0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x448.  src: reasoned name
struct Part {
    char unknown000[0x448];
    float value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    float FUN_140e77fa0() const;
};

// The part's value, or the default when there is no part.
float Owner::FUN_140e77fa0() const
{
    return part ? part->value : 1.0f;
}
}   // namespace f4m_140e77fa0

// @f4 0x140e77fd0
namespace f4m_140e77fd0 {
// FUN_140e77fd0: sets the float at +0x448 of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct Inner_140e77fd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    float    value;  // 448
};

struct Object_140e77fd0 {
    uint64_t unk00;  // 00
    Inner_140e77fd0* inner;  // 08

    void FUN_140e77fd0(float a_value);
};

void Object_140e77fd0::FUN_140e77fd0(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e77fd0

// @f4 0x140e77ff0
namespace f4m_140e77ff0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8Offset44C(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[275];
    }
    return 0.0f;
}
}   // namespace f4m_140e77ff0
