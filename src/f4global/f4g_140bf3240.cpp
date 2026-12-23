#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "TESForm.h"

// vftables of nsInventory3DManager::WorkshopMenuItemLoadTask (PostFlushNotify and QueuedFile bases)
extern uint64_t DAT_142d28e10;
extern uint64_t DAT_142d28d58;
extern uint64_t DAT_145aa4388;
extern float DAT_1437835c0;


// src: RTTI
class TESBoundObject : public TESForm {
};

// src: RTTI
class TESObjectREFR : public TESBoundObject {
public:
    TESObjectREFR();                                   // src: PC_PDB_2019 0x1403eb590
    void SetOwner(TESForm* apOwner);                   // src: PC_PDB_2019 0x14047f0e0
};

inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) {}

// Holder of the owner given to workshop preview references.
struct WorkshopOwnerSource {
    uint8_t unk00[0xe0];
    TESForm* owner;
};

// src: RTTI
class QueuedFile {
public:
    void QueueMe();                                    // src: PC_PDB_2019 0x141ca7d50
};

namespace nsInventory3DManager {
    // src: RTTI (0xf8 bytes; QueuedFile at +0x00, BSResource::IEntryDB::PostFlushNotify at +0x60)
    class NewInventoryMenuItemLoadTask {
    public:
        QueuedFile* AsQueuedFile() { return reinterpret_cast<QueuedFile*>(this); }

        void* pQueuedFileVtbl;                         // +0x00
        uint8_t unk08[0x58];
        void* pPostFlushNotifyVtbl;                    // +0x60
    };
}


// One element of the load-task array: the task and the slot position it is shown at.
struct WorkshopLoadTaskEntry {
    nsInventory3DManager::NewInventoryMenuItemLoadTask* task;
    NiPoint3 position;
};

// The menu's load-task array: BSTArray<BSTTuple<NiPointer<NewInventoryMenuItemLoadTask>, NiPoint3>>.
struct WorkshopLoadTaskArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: RTTI
class WorkshopMenu {
public:
    void AddLoadTask(WorkshopLoadTaskArray& arLoadTaskA, TESForm* apForm, unsigned short auiRow, unsigned int auiPos,
                     unsigned int auiAvailableCount, unsigned int auiUnadjustedColumn, unsigned int auiUniqueIndex);
};

// nsInventory3DManager::NewInventoryMenuItemLoadTask::NewInventoryMenuItemLoadTask (constructs in place)
void FUN_140bfe820(nsInventory3DManager::NewInventoryMenuItemLoadTask* apTask, TESForm* apForm, TESBoundObject* apObject,
                   TESObjectREFR* apRef, unsigned int auiUniqueIndex, float afScale, unsigned int auiMode);
extern "C" {
void FUN_140153f00(TESForm* form);
uint32_t FUN_140bfba90(WorkshopLoadTaskArray* array, nsInventory3DManager::NewInventoryMenuItemLoadTask* task,
                       const NiPoint3& position);
}

// src: PC_PDB_2019 0x140bf3240
void WorkshopMenu::AddLoadTask(WorkshopLoadTaskArray& arLoadTaskA, TESForm* apForm, unsigned short auiRow,
                               unsigned int auiPos, unsigned int auiAvailableCount, unsigned int auiUnadjustedColumn,
                               unsigned int auiUniqueIndex)
{
    TESBoundObject* bound = dynamic_cast<TESBoundObject*>(apForm);
    if (!bound)
        return;

    void* refrMemory = MemoryManager::Instance().Allocate(0x110, 0x10, true);
    TESObjectREFR* reference;
    if (refrMemory)
        reference = new (refrMemory) TESObjectREFR();
    else
        reference = 0;
    FUN_140153f00(reference);
    reference->SetOwner(reinterpret_cast<WorkshopOwnerSource*>(DAT_145aa4388)->owner);

    void* taskMemory = MemoryManager::Instance().Allocate(0xf8, 0, false);
    nsInventory3DManager::NewInventoryMenuItemLoadTask* task;
    if (taskMemory) {
        float scale = auiAvailableCount > 0 ? 0.0f : DAT_1437835c0;
        task = static_cast<nsInventory3DManager::NewInventoryMenuItemLoadTask*>(taskMemory);
        FUN_140bfe820(task, apForm, bound, reference, auiUniqueIndex, scale, 1);
        task->pQueuedFileVtbl = &DAT_142d28d58;
        task->pPostFlushNotifyVtbl = &DAT_142d28e10;
    } else {
        task = 0;
    }

    NiPoint3 point;
    point.x = static_cast<float>(auiRow);
    point.y = static_cast<float>(auiPos);
    point.z = static_cast<float>(auiUnadjustedColumn);
    FUN_140bfba90(&arLoadTaskA, task, point);

    WorkshopLoadTaskEntry* elements = static_cast<WorkshopLoadTaskEntry*>(arLoadTaskA.allocator.data);
    elements[arLoadTaskA.base.size - 1].task->AsQueuedFile()->QueueMe();
}
