// src/f4staging/f4blk_1400e0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1400ea070
namespace f4m_1400ea070 {
class DispatchInterface1400ea070_3d {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_141ca7d50(uint64_t);

extern unsigned char DAT_142c54e70[];

void FUN_1400ea070(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c54e70);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value191 == 0)) {
        FUN_141ca7d50(value191);
    }
    const uint64_t value331 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value331 == 0)) {
        const uint32_t atomicValue421 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value331 + 0x30)->fetch_sub(1) - 1);
        if (!(atomicValue421 != 0)) {
            const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value331);
            reinterpret_cast<DispatchInterface1400ea070_3d*>(value331)->Invoke(1);
        }
    }
}
}   // namespace f4m_1400ea070

// @f4 0x1400ea0c0
namespace f4m_1400ea0c0 {
// FUN_1400ea0c0: ~BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles>.
class BShkbHkxDB {
public:
    class QueuedHandles {};
};

class ResourceObject_1400ea0c0 {
public:
    virtual ~ResourceObject_1400ea0c0() throw() {}
    char pad08[0x28];
    volatile long refCount;     // 0x30
};

void FUN_141ca7d50(ResourceObject_1400ea0c0* object);

class ResourceRef_1400ea0c0 {
public:
    ~ResourceRef_1400ea0c0() throw()
    {
        ResourceObject_1400ea0c0* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            delete p;
        }
    }
    ResourceObject_1400ea0c0* object;
};

template <class T>
class BSAutoQueuedResourceCollection {
public:
    virtual ~BSAutoQueuedResourceCollection() throw()
    {
        if (resource.object) {
            FUN_141ca7d50(resource.object);
        }
    }

    void FUN_1400ea0c0() { this->BSAutoQueuedResourceCollection::~BSAutoQueuedResourceCollection(); }

    ResourceRef_1400ea0c0 resource;     // 0x08
};

template class BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles>;
}   // namespace f4m_1400ea0c0

// @f4 0x1400ea110
namespace f4m_1400ea110 {
extern "C" void* DAT_142c54e80;

namespace BSTextureDB { struct QueuedHandlesWithCallback; }

struct Res {
    virtual ~Res() {}
    int unk08, unk0C, unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C;
    volatile long refCount;
};

struct Owner {
    void* vptr;
    Res* res;
};

extern "C" void FUN_141ca7d50(Res*);

// src: RTTI — vftable of BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandlesWithCallback>
void FUN_1400ea110(Owner* self)
{
    self->vptr = &DAT_142c54e80;

    Res* r = self->res;
    if (r)
        FUN_141ca7d50(r);

    r = self->res;
    if (r)
    {
        if (_InterlockedDecrement(&r->refCount) == 0)
            delete r;
    }
}
}   // namespace f4m_1400ea110

// @f4 0x1400ea410
namespace f4m_1400ea410 {
struct RefObject_1400ea410
{
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;                  
};

struct MapEntry_1400ea410
{
    uint32_t key;                   
    uint32_t unk04;
    RefObject_1400ea410* value;     
    uint64_t unk10;                 
};

struct HashMap_1400ea410
{
    uint32_t unk00;                 
    uint32_t count;                 
    uint32_t unk08;                 
    uint32_t unk0c;                 
    uint32_t unk10;                 
    uint32_t unk14;                 
    void* allocator;                
    MapEntry_1400ea410* buckets;    
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_1400eff00(uint32_t* key, RefObject_1400ea410** value);
void FUN_141b0f450(void* global, int* flag);
void FUN_141b0f2e0(void* global, void* block, bool mode);

void FUN_1400ea410(HashMap_1400ea410* map)
{
    MapEntry_1400ea410* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->unk10 != 0) {
                    uint32_t key = entry->key;
                    FUN_1400eff00(&key, &entry->value);
                    RefObject_1400ea410* value = entry->value;
                    entry->unk10 = 0;
                    if (value != 0 && _InterlockedDecrement(&value->refCount) == 0)
                        value->unk00(1);
                }
                ++entry;
            } while (remaining != 0);
        }
        entry = map->buckets;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, entry, false);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_1400ea410

// @f4 0x1400ea5a0
namespace f4m_1400ea5a0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void FUN_14066c580(RefCountedBlock* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void FUN_1400ea5a0(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    FUN_14066c580(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_1400ea5a0

// @f4 0x1400ea640
namespace f4m_1400ea640 {
extern "C" {
void FUN_14066bc00(long* object);
void FUN_141b0f450(void* heap, uint32_t* state);
void FUN_141b0f2e0(void* heap, void* object, bool aligned);

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

// src: reasoned name from the reference count decrement and heap release.
void ReleaseReference(long** reference)
{
    long* object = *reference;
    if (object && _InterlockedDecrement(object) == 0) {
        FUN_14066bc00(object);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
}
}   // namespace f4m_1400ea640

// @f4 0x1400ea6b0
namespace f4m_1400ea6b0 {
// FUN_1400ea6b0: runs FUN_14035c240 on its part at +0x20, then FUN_141b6d030 on itself.
// src: reasoned (name unknown)
struct Inner_1400ea6b0 {
    uint64_t unk00;  // 00

    void FUN_14035c240();
};

struct Object_1400ea6b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner_1400ea6b0 part;  // 20

    void FUN_141b6d030();
    void FUN_1400ea6b0();
};

void Object_1400ea6b0::FUN_1400ea6b0()
{
    part.FUN_14035c240();
    FUN_141b6d030();
}
}   // namespace f4m_1400ea6b0

// @f4 0x1400ea6d0
namespace f4m_1400ea6d0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Ref-counted block; its count word sits first and the rest is owned by the
// release helper of this unit.
struct RefCountedBlock;

// The count word itself.
struct RefCountRoot
{
    volatile long value;
};

// Object holding the block pointer at +0x20.
struct BlockHolder20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCountedBlock* block20;
};

void FUN_14066c580(RefCountedBlock* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);
void FUN_141b6d030(void* object);

// Drops the held block, then runs the second half of the release.
void FUN_1400ea6d0(BlockHolder20* holder)
{
    {
        RefCountedBlock* object = holder->block20;
        if (object != nullptr && _InterlockedDecrement(&((RefCountRoot*)object)->value) == 0)
        {
            FUN_14066c580(object);

            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

            FUN_141b0f2e0(&DAT_1438cc980, object, false);
        }
    }

    void* object = holder;
    FUN_141b6d030(object);
}
}   // namespace f4m_1400ea6d0

// @f4 0x1400ea740
namespace f4m_1400ea740 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Ref-counted block; its count word sits first and the rest is owned by the
// release helper of this unit.
struct RefCountedBlock;

// The count word itself.
struct RefCountRoot_1400ea740
{
    volatile long value;
};

// Object holding the block pointer at +0x20.
struct BlockHolder20_1400ea740
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCountedBlock* block20;
};

void FUN_14066bc00(RefCountedBlock* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);
void FUN_141b6d030(void* object);

// Drops the held block, then runs the second half of the release.
void FUN_1400ea740(BlockHolder20_1400ea740* holder)
{
    {
        RefCountedBlock* object = holder->block20;
        if (object != nullptr && _InterlockedDecrement(&((RefCountRoot_1400ea740*)object)->value) == 0)
        {
            FUN_14066bc00(object);

            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

            FUN_141b0f2e0(&DAT_1438cc980, object, false);
        }
    }

    void* object = holder;
    FUN_141b6d030(object);
}
}   // namespace f4m_1400ea740

// @f4 0x1400ea7b0
namespace f4m_1400ea7b0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_141b6d030(void* apThis);

void FUN_1400ea7b0(char* apThis)
{
	RefCounted* pObject = *reinterpret_cast<RefCounted**>(apThis + 0x20);
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
	FUN_141b6d030(apThis);
}
}   // namespace f4m_1400ea7b0

// @f4 0x1400ea880
namespace f4m_1400ea880 {
struct CountedObject;

struct ReleaseQueue
{
    void* unk00;
    void* unk08;
    void* unk10;
};

struct ReleaseQueues
{
    ReleaseQueue queues[4];
    uint32_t frame;
};

struct ReleaseManager
{
    ReleaseQueues& GetQueues() { return *reinterpret_cast<ReleaseQueues*>(reinterpret_cast<uint8_t*>(this) + 0x90700); }
};

extern ReleaseManager* DAT_1458d08a8;

bool FUN_141b6e100(CountedObject* object);
void FUN_1400f04e0(ReleaseQueue* queue, CountedObject* object);

struct DeferredPointer
{
    CountedObject* object;

    void FUN_1400ea880();
};

// Releases the pointer; the object goes onto the previous frame's release queue when its count drops.
void DeferredPointer::FUN_1400ea880()
{
    CountedObject* current = object;
    if (current)
    {
        ReleaseManager* manager = DAT_1458d08a8;
        if (FUN_141b6e100(current))
        {
            ReleaseQueues& queues = manager->GetQueues();
            uint32_t previous = queues.frame + 3;
            const uint32_t* index = &previous;
            FUN_1400f04e0(&queues.queues[*index & 3], current);
        }
    }
}
}   // namespace f4m_1400ea880

// @f4 0x1400ea8e0
namespace f4m_1400ea8e0 {
// addr: 0x1400ea8e0
// src: PC_PDB_2019 0x1400ea8e0
// src: public symbol name, PC_PDB_2019 0x1400ea8e0

// BSResource::EntryBase
struct EntryBase_1400ea8e0;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool FUN_141b6e100(EntryBase_1400ea8e0* apEntry) throw();

// BSResource::EntryQueue
struct EntryQueue_1400ea8e0
{
    EntryBase_1400ea8e0* pHead;
    EntryBase_1400ea8e0* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void FUN_1400f0620(EntryBase_1400ea8e0* apEntry) throw();
};

// BSResource::EntryDB for face tri data
struct EntryDB_1400ea8e0
{
    uint8_t pad00000[0x11700];
    EntryQueue_1400ea8e0 queues[32];
    uint32_t uiQueueIndex;
};

extern EntryDB_1400ea8e0* DAT_1458d08a0;

// BSResource::RHandleType
struct RHandle_1400ea8e0
{
    EntryBase_1400ea8e0* pEntry;

    // destructor
    void FUN_1400ea8e0();
};

void RHandle_1400ea8e0::FUN_1400ea8e0()
{
    EntryBase_1400ea8e0* pOld = pEntry;
    if (pOld)
    {
        EntryDB_1400ea8e0* pDB = DAT_1458d08a0;
        if (FUN_141b6e100(pOld))
        {
            uint32_t uiPrev = pDB->uiQueueIndex + 31;
            uint64_t uiSlot = uiPrev ^ (uiPrev & ~31u);
            ((EntryQueue_1400ea8e0*)&((void**)pDB->queues)[(uiSlot << 1) + uiSlot])->FUN_1400f0620(pOld);
        }
    }
}
}   // namespace f4m_1400ea8e0

// @f4 0x1400ea940
namespace f4m_1400ea940 {
struct QueuedObject {
    bool FUN_141b6e100();
};

struct ObjectQueue {
    uint32_t lock;
    uint32_t unk04;
    void* unk08;
    void* unk10;

    void FUN_1400f06c0(QueuedObject* object);
};

struct FrameQueues {
    ObjectQueue queues[64];
    uint32_t frame;
};

struct QueueManager {
    uint8_t unk00000[0x22700];
    FrameQueues frameQueues;  // +0x22700
};

extern QueueManager* DAT_1458d0800;

struct ObjectHolder {
    QueuedObject* object;

    void FUN_1400ea940();
};

void ObjectHolder::FUN_1400ea940() {
    QueuedObject* current = object;
    if (current) {
        QueueManager* manager = DAT_1458d0800;
        if (current->FUN_141b6e100()) {
            FrameQueues& frames = manager->frameQueues;
            // The previous frame's queue in the 64-entry ring.
            unsigned int previous = frames.frame + 63;
            const unsigned int* index = &previous;
            frames.queues[*index & 63].FUN_1400f06c0(current);
        }
    }
}
}   // namespace f4m_1400ea940

// @f4 0x1400ea9e0
namespace f4m_1400ea9e0 {
extern const unsigned char DAT_142c54e18[];

// src: PDB 1.10.155
struct IOTask
{
    void* vftable;                  // IOTask_vtbl
    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    int eState;                     // BS_TASK_STATE
    bool bPausable;
};

struct TESObjectREFR;

// src: PDB 1.10.155 (NiRefObject, the base of NiNode)
struct NiNode
{
    virtual void dtr_NiRefObject(); // vtable slot 0
    virtual void DeleteThis();      // vtable slot 1
    volatile long m_uiRefCount;     // offset 8
};

// src: PDB 1.10.155 (NiPointer<NiNode>)
struct NiPointer_NiNode
{
    NiNode* m_pObject;
};

// src: PDB 1.10.155
struct AttachDistant3DTask : IOTask
{
    TESObjectREFR* pRef;
    NiPointer_NiNode spNode;
    ~AttachDistant3DTask();
};

extern "C" void FUN_141ca4c30(IOTask* task); // IOTask::~IOTask

// src: PDB 1.10.155
AttachDistant3DTask::~AttachDistant3DTask()
{
    vftable = (void*)DAT_142c54e18;
    NiNode* node = spNode.m_pObject;
    if (node != nullptr && _InterlockedDecrement(&node->m_uiRefCount) == 0)
        node->DeleteThis();
    FUN_141ca4c30(this);
}
}   // namespace f4m_1400ea9e0

// @f4 0x1400eaa20
namespace f4m_1400eaa20 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* apHandle);

int FUN_1400eaa20(void** apThis)
{
	return CloseHandle(*apThis);
}
}   // namespace f4m_1400eaa20

// @f4 0x1400eaae0
namespace f4m_1400eaae0 {
struct Object {
    uint8_t pad0[0x18];
    uintptr_t vtable;
};

void FUN_141b41e60(Object* obj);
void FUN_14035c100(Object* obj);

void FUN_1400eaae0(Object* obj)
{
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x18));
    FUN_14035c100(obj);
}
}   // namespace f4m_1400eaae0

// @f4 0x1400eab00
namespace f4m_1400eab00 {
void FUN_141b41e60(void* object);

struct Object
{
    uint8_t unknown000[0x10];
    uint8_t data[1];
};

void FUN_1400eab00(Object* object)
{
    FUN_141b41e60(&object->data);
    FUN_141b41e60(object);
}
}   // namespace f4m_1400eab00

// @f4 0x1400eab20
namespace f4m_1400eab20 {
struct CancelRefData;
struct Object2;
struct Object3;
struct Object4;

struct CancelRefData
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void FUN_1400eab20(CancelRefData* apThis)
{
    if (apThis->m10 != 0)
    {
        Object2* value = apThis->m10;
        long count0 = _InterlockedDecrement((long*)&apThis->m10->m30);
        if (count0 == 0)
        {
            value->vf0(-1 + 2);
        }
    }
    int value4 = -1;
    if (apThis->m8 != 0)
    {
        Object4* sub = (Object4*)&apThis->m8->m20;
        long result = _InterlockedDecrement((long*)&sub->m8);
        if (((result) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value4 = result;
    }
}
}   // namespace f4m_1400eab20

// @f4 0x1400eac10
namespace f4m_1400eac10 {
// Does nothing (an empty override or callback).
void FUN_1400eac10()
{
}
}   // namespace f4m_1400eac10

// @f4 0x1400eac20
namespace f4m_1400eac20 {
extern "C" void FUN_1400e0fd0(void* self);
// src: PC_PDB_2019 0x1400eac20
void FUN_1400eac20(void* self) { FUN_1400e0fd0(self); }
}   // namespace f4m_1400eac20

// @f4 0x1400eac30
namespace f4m_1400eac30 {
struct Object
{
	void** pVtable;
	char pad08[0x58];
	void** pVtable60;
};
extern void* DAT_142c4fc68[];
extern void* DAT_142c4fd20[];
void FUN_141c8e4a0(Object* apThis);

void FUN_1400eac30(Object* apThis)
{
	apThis->pVtable = DAT_142c4fc68;
	apThis->pVtable60 = DAT_142c4fd20;
	FUN_141c8e4a0(apThis);
}
}   // namespace f4m_1400eac30

// @f4 0x1400eac50
namespace f4m_1400eac50 {
uint64_t FUN_1400e0fd0(uint64_t);
class DispatchInterface1400eac50_23 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_1400eac50(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x328);
    if (value1 == 0) {
        return FUN_1400e0fd0(arg1);
    }
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value1 + 0x30)->fetch_sub(1) - 1);
    if (atomicValue2 != 0) {
        return FUN_1400e0fd0(arg1);
    }
    reinterpret_cast<DispatchInterface1400eac50_23*>(value1)->Invoke(1);
    return FUN_1400e0fd0(arg1);
}
}   // namespace f4m_1400eac50

// @f4 0x1400eacb0
namespace f4m_1400eacb0 {
class EntryBase_1400eacb0;

struct EntryQueue_1400eacb0
{
    EntryBase_1400eacb0* pHead;
    EntryBase_1400eacb0* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    void FUN_14000e6f0(EntryBase_1400eacb0* apEntry) throw();
};

struct EntryDB_1400eacb0
{
    char pad00000[558848];
    EntryQueue_1400eacb0 queues[512];
    uint32_t uiQueueIndex;
    
};

extern EntryDB_1400eacb0* DAT_1458cd0a0;

char FUN_141b6e100(EntryBase_1400eacb0* apEntry) throw();

struct RHandle_1400eacb0
{
    EntryBase_1400eacb0* pEntry;

    ~RHandle_1400eacb0() throw()
    {
        EntryBase_1400eacb0* pOld = pEntry;
        if (pOld)
        {
            EntryDB_1400eacb0* pDB = DAT_1458cd0a0;
            if (FUN_141b6e100(pOld))
            {
                uint32_t uiPrev = (&pDB->uiQueueIndex)[0] + 511;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~511u);
                ((EntryQueue_1400eacb0*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->FUN_14000e6f0(pOld);
            }
        }
    }
};

struct NiNode_1400eacb0;

template <class T, class CArgs>
struct Entry_1400eacb0
{
    uint8_t pad00[0x20];
};

struct QueuedReference_1400eacb0
{
    uint8_t pad8[0x28];
    uint32_t uiRefCount;
    virtual ~QueuedReference_1400eacb0() throw();
};

void FUN_1400e0fd0(QueuedReference_1400eacb0* apThis) throw();

struct QueuedPlayer_1400eacb0 : QueuedReference_1400eacb0
{
    uint8_t pad008[0x2f0];
    QueuedReference_1400eacb0* spQueuedObject;
    RHandle_1400eacb0 hFirstPersonSkeletonModel;

    void FUN_1400eacb0() throw();
};

void QueuedPlayer_1400eacb0::FUN_1400eacb0() throw()
{
    hFirstPersonSkeletonModel.~RHandle_1400eacb0();

    QueuedReference_1400eacb0* pObject = spQueuedObject;
    if (pObject)
    {
        long lNewCount = _InterlockedDecrement((long*)&pObject->uiRefCount);
        if (lNewCount == 0)
            delete pObject;
    }

    FUN_1400e0fd0(this);
}
}   // namespace f4m_1400eacb0

// @f4 0x1400ead40
namespace f4m_1400ead40 {
// The refcounted object's virtual table.  src: reasoned name
struct RefVtbl
{
    char pad000[0x08];
    void (*m_pfn8)(void* aSelf);  // 0x08
};

// The refcounted object.  src: reasoned name
struct Ref
{
    RefVtbl* m_pVtbl;            // 0x00
    volatile long m_refCount;    // 0x08
};

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x318];
    char* m_p318;  // 0x318
};

// Releases the owner's reference.  src: reasoned name
extern "C" void FUN_14081e2e0(Self* self);

// Drops the sub-object's reference and destroys the owner.
// src: reasoned name
void FUN_1400ead40(Self* self)
{
    char* base = self->m_p318;
    if (base != NULL)
    {
        Ref* ref = (Ref*)(base + 0x20);
        if ((_InterlockedDecrement(&ref->m_refCount) & 0x3ff) == 0)
            ref->m_pVtbl->m_pfn8(ref);
    }

    FUN_14081e2e0(self);
}
}   // namespace f4m_1400ead40

// @f4 0x1400eae20
namespace f4m_1400eae20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_1400eae20(uint64_t size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 64, true);
}
}   // namespace f4m_1400eae20

// @f4 0x1400eae70
namespace f4m_1400eae70 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1400eae70(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, true);
}
}   // namespace f4m_1400eae70

// @f4 0x1400eaeb0
namespace f4m_1400eaeb0 {
uint64_t FUN_14003b0a0(uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_142c4bb83[];

uint64_t FUN_1400eaeb0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x108);
    FUN_14003b0a0(arg1, (value1 != 0) ? value1 : reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
    return arg1;
}
}   // namespace f4m_1400eaeb0

// @f4 0x1400eaee0
namespace f4m_1400eaee0 {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

// A dword, a pointer to such an object and a word; FUN_1400eaee0 copies another one into it (the copy assignment).
struct PointerRecordeaee0
{
	unsigned int                  m_key;     // 00
	NiPointer<RefObjectCountAt30> m_object;  // 08
	void*                         m_value;   // 10

	PointerRecordeaee0& FUN_1400eaee0(const PointerRecordeaee0& a_other);
};

PointerRecordeaee0& PointerRecordeaee0::FUN_1400eaee0(const PointerRecordeaee0& a_other)
{
	m_key = a_other.m_key;
	RefObjectCountAt30* old = m_object.m_object;
	RefObjectCountAt30* object = a_other.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = a_other.m_value;
	return *this;
}
}   // namespace f4m_1400eaee0

// @f4 0x1400eaf40
namespace f4m_1400eaf40 {
struct RefObject
{
    virtual void unknown000(uint32_t decrement) = 0;
    uint8_t unknown008[0x28];
    long refCount;
};

struct RefPointerSlot
{
    RefObject* pointer;
};

RefPointerSlot* FUN_1400eaf40(RefPointerSlot* self, RefObject* next)
{
    RefObject* previous = self->pointer;
    if (next != previous)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->refCount);
        self->pointer = next;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->unknown000(1);
        }
    }
    return self;
}
}   // namespace f4m_1400eaf40

// @f4 0x1400eaf80
namespace f4m_1400eaf80 {
struct RefObject
{
    virtual void unknown000(uint32_t decrement) = 0;
    uint8_t unknown008[0x28];
    long refCount;
};

struct RefPointerSlot
{
    RefObject* pointer;
};

RefPointerSlot* FUN_1400eaf80(RefPointerSlot* self, RefObject* next)
{
    RefObject* previous = self->pointer;
    if (next != previous)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->refCount);
        self->pointer = next;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->unknown000(1);
        }
    }
    return self;
}
}   // namespace f4m_1400eaf80

// @f4 0x1400eafc0
namespace f4m_1400eafc0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_1400eafc0(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_1400eafc0
