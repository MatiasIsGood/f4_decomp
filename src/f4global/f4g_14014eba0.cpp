#include "f4_common.h"

class MemoryManager;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, size_t aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem, bool abAlignmentRequired);
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern __declspec(thread) unsigned DAT_146a8c9c0;

static inline MemoryManager *GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}
enum HeapAllocation { kGameHeap };
inline void *operator new[](size_t size, HeapAllocation)
{
    return FUN_141b0efd0(GetMemoryManager(), size, 0, false);
}
struct MemoryContext
{
    unsigned previous;
    MemoryContext(unsigned value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class TESBoundObject;
struct ContainerItemExtra;
struct CONTAINER_OBJECT_FILE
{
    unsigned objectID;
    int count;
};
class ContainerObject
{
public:
    int count;
    TESBoundObject *object;
    ContainerItemExtra *extra;
    ContainerObject() : count(1), object(0), extra(0) {}
    static void *operator new(size_t size) { return FUN_141b0efd0(GetMemoryManager(), size, 0, false); }
};
class TESContainer
{
public:
    virtual ~TESContainer();
    ContainerObject **pContainerObjectsA;
    unsigned uiNumContainerObjects;
    ContainerObject *AddObject(CONTAINER_OBJECT_FILE *apCOFile);
};

// src: PC_PDB_2019 0x14014eba0
ContainerObject *TESContainer::AddObject(CONTAINER_OBJECT_FILE *apCOFile)
{
    MemoryContext context(0x62);
    if (!apCOFile)
        return 0;

    ContainerObject *entry = new ContainerObject;
    entry->object = reinterpret_cast<TESBoundObject *>(static_cast<uintptr_t>(apCOFile->objectID));
    entry->count = apCOFile->count;

    bool inserted = false;
    for (unsigned i = 0; i < uiNumContainerObjects; ++i) {
        if (!pContainerObjectsA[i]) {
            pContainerObjectsA[i] = entry;
            i = uiNumContainerObjects;
            inserted = true;
        }
    }
    if (!inserted) {
        ContainerObject **objects = new (kGameHeap) ContainerObject *[uiNumContainerObjects + 1];
        objects[0] = entry;
        for (unsigned i = 0; i < uiNumContainerObjects; ++i)
            objects[i + 1] = pContainerObjectsA[i];
        ContainerObject **old = pContainerObjectsA;
        FUN_141b0f2e0(GetMemoryManager(), old, false);
        ++uiNumContainerObjects;
        pContainerObjectsA = objects;
    }
    return entry;
}
