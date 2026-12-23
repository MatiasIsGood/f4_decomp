#include "f4_common.h"

// src: PC_PDB_2019 0x140319620
// Shared/TESForms/Objects/TESFurniture.cpp

class ContainerObject;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESContainer : public BaseFormComponent
{
public:
    void AllocateNewContainerArray(unsigned int auiCount);

    ContainerObject** pContainerObjectsA;  // 0x08
    unsigned int uiNumContainerObjects;    // 0x10
};

extern "C"
{
    void FUN_141b0f450(char* cbuffer, unsigned int* fence);
    void* FUN_141b0efd0(char* cbuffer, unsigned long long size, unsigned int align, bool unk);
    extern unsigned int DAT_1438cce00;
    extern char DAT_1438cc980[];
}

inline void* operator new[](size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
}

void TESContainer::AllocateNewContainerArray(unsigned int auiCount)
{
    if (pContainerObjectsA || auiCount == 0)
        return;

    pContainerObjectsA = new ContainerObject*[auiCount];
    memset(pContainerObjectsA, 0, auiCount * sizeof(ContainerObject*));
    uiNumContainerObjects = auiCount;
}
