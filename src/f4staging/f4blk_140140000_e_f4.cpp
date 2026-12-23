// src/f4staging/f4blk_140140000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x14014e890
namespace f4m_14014e890 {
class MemoryManager;
class TESContainer;
class MemoryManager {
    friend class TESContainer;
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class TESContainer {
public:
    void FreeObjectList();
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
void FUN_14007e940(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x14014e890
void TESContainer::FreeObjectList()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v2;
    uint8_t *this_00;
    uint32_t v3;

    MemoryContextScope ctx0(0x62);
    for (v3 = 0; v3 < *(uint32_t *)(self + 0x10); v3 = v3 + 1) {
        v2 = *(uint8_t **)(*(int64_t *)(self + 8) + (uint64_t)v3 * 8);
        if (v2 != (uint8_t *)0x0) {
            this_00 = *(uint8_t **)((int64_t)v2 + 0x10);
            if (this_00 != (uint8_t *)0x0) {
                FUN_14007e940(this_00);
                if (DAT_1438cce00 != 2) {
                    MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
                }
                ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(this_00), false);
            }
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v2), false);
        }
    }
    v2 = *(uint8_t **)(self + 8);
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v2), false);
    *(uint64_t *)(self + 8) = 0;
    *(uint32_t *)(self + 0x10) = 0;
    return;
}
}   // namespace f4m_14014e890

// @f4 0x14014e9d0
namespace f4m_14014e9d0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

inline void* AllocateFromHeap(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

struct MemoryContextScope {
    uint32_t saved;

    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
};

struct ExtraData {
    void* unk00;
    void* unk08;
    float unk10;

    ExtraData* FUN_14007e920();
    bool FUN_14007ea90(const ExtraData* other) const;
    void FUN_14007eac0(const ExtraData* other);
    bool FUN_14007eb10() const;
};

struct CountedEntry {
    uint32_t count;     // +0x00
    const void* key;    // +0x08
    ExtraData* extra;   // +0x10

    CountedEntry() : count(1), key(0), extra(0) {}
};

struct CountedList {
    void* unk00;
    CountedEntry** entries;  // +0x08
    uint32_t size;           // +0x10

    void FUN_14014f430(CountedEntry* entry);
    CountedEntry* FUN_14014e9d0(const void* key, uint32_t amount, ExtraData* extra);
};

CountedEntry* CountedList::FUN_14014e9d0(const void* key, uint32_t amount, ExtraData* extra)
{
    MemoryContextScope scope(0x62);
    if (!key || !amount)
        return 0;
    if (extra && extra->FUN_14007eb10())
        extra = 0;
    CountedEntry* entry = 0;
    bool found = false;
    for (uint32_t i = 0; i < size; ++i) {
        entry = entries[i];
        if (entry && entry->key == key) {
            if (entry->extra) {
                if (extra && !entry->extra->FUN_14007ea90(extra)) {
                    found = true;
                    break;
                }
            } else if (!extra) {
                found = true;
                break;
            }
        }
    }
    if (!found) {
        void* memory = AllocateFromHeap(sizeof(CountedEntry));
        entry = memory ? new (memory) CountedEntry() : 0;
        entry->count = amount;
        entry->key = key;
        if (extra) {
            void* data = AllocateFromHeap(sizeof(ExtraData));
            ExtraData* copy = data ? static_cast<ExtraData*>(data)->FUN_14007e920() : 0;
            entry->extra = copy;
            copy->FUN_14007eac0(extra);
        }
        FUN_14014f430(entry);
    } else {
        entry->count += amount;
    }
    return entry;
}
}   // namespace f4m_14014e9d0

// @f4 0x14014ed70
namespace f4m_14014ed70 {
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
// src: PC_PDB_2019 0x14014ed70
class TESBoundObject;class ContainerItemExtra;class ContainerObject{public:int i_count;TESBoundObject*pObj;ContainerItemExtra*pItemExtra;ContainerObject():i_count(1),pObj(0),pItemExtra(0){}void Copy(ContainerObject*);};class TESContainer{public:virtual ~TESContainer();ContainerObject**pContainerObjectsA;unsigned uiNumContainerObjects;void AddDuplicateObject(ContainerObject*);protected:void AddToHead(ContainerObject*);};
void TESContainer::AddDuplicateObject(ContainerObject*pCObj){if(pCObj){Tag tag(0x62);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void*memory=DAT_1438cc980.FUN_141b0efd0(sizeof(ContainerObject),0,false);ContainerObject*copy=memory?new(memory)ContainerObject:0;copy->Copy(pCObj);AddToHead(copy);}}
}   // namespace f4m_14014ed70
