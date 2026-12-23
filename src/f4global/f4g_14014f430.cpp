#include "f4_common.h"

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 MemoryManager
class MemoryManager
{
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);

public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);
    void Deallocate(void* apMem, bool abAligned);

    static MemoryManager* Instance()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

inline void* operator new[](size_t auiSize)
{
    return MemoryManager::Instance()->Allocate(auiSize, 0, false);
}

inline void operator delete[](void* apMem)
{
    MemoryManager::Instance()->Deallocate(apMem, false);
}

// src: PC_PDB_2019 BaseFormComponent
class BaseFormComponent
{
public:
    virtual void Unk00();
};

// src: PC_PDB_2019 ContainerObject
class ContainerObject;

// src: PC_PDB_2019 TESContainer
class TESContainer : public BaseFormComponent
{
protected:
    void AddToHead(ContainerObject* apObject);

public:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

// src: PC_PDB_2019 0x14014f430
void TESContainer::AddToHead(ContainerObject* apObject)
{
    ContainerObject** pNewObjects = new ContainerObject*[uiNumContainerObjects + 1];
    pNewObjects[0] = apObject;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i) {
        pNewObjects[i + 1] = pContainerObjectsA[i];
    }
    delete[] pContainerObjectsA;
    ++uiNumContainerObjects;
    pContainerObjectsA = pNewObjects;
}
