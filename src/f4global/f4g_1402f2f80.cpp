#include "f4_common.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <new>

class NiObject : public NiRefObject
{
};

class NiNode : public NiObject
{
};

class TESFullName : public BaseFormComponent
{
public:
    BSFixedString strFullName;
};

class TESDescription : public BaseFormComponent
{
public:
    unsigned int uiFileOffset;
    unsigned int uiChunkOffset;
    BSFixedString strDescription;
};

class TESModel : public BaseFormComponent
{
public:
    virtual const char* GetModel();
    BSFixedString cModel;
};

class BGSModelMaterialSwap : public TESModel
{
};

namespace BSResource
{
struct ModelEntry
{
    void* pNextInBucket;
    unsigned int uiCtrl;
    unsigned int uiFlags;
    const char* pName;
    void* pNextInQueue;
    NiPointer<NiNode> spData;
};

struct ModelEntryQueue
{
    ModelEntry* pHead;
    ModelEntry* pTail;
    unsigned int uiCount;
};
}

struct ModelHandle
{
    ModelHandle() : pEntry(nullptr) {}
    ModelHandle(ModelHandle& arRhs) : pEntry(arRhs.release()) {}
    BSResource::ModelEntry* release()
    {
        BSResource::ModelEntry* pTaken = pEntry;
        pEntry = nullptr;
        return pTaken;
    }
    BSResource::ModelEntry* pEntry;
};

struct ModelHandleNode
{
    explicit ModelHandleNode(ModelHandle& arHandle) : hItem(arHandle), pNext(nullptr) {}
    ModelHandle hItem;
    ModelHandleNode* pNext;
};

struct ModelHandleList
{
    ModelHandleNode* pHead;
};

struct LOADED_REF_DATA
{
    ModelHandleList HandleList;
};

namespace BSResource
{
void FUN_14000e6f0(ModelEntryQueue* apQueue, ModelEntry* apEntry);

template <unsigned int BUCKETS>
struct ModelEntryBucketQueue
{
    void Push(ModelEntry* apEntry)
    {
        size_t uiSlot = uiStep + (BUCKETS - 1U);
        FUN_14000e6f0(&Buckets[uiSlot & (BUCKETS - 1U)], apEntry);
    }

    ModelEntryQueue Buckets[BUCKETS];
    volatile unsigned int uiStep;
};
}

struct ModelDBState
{
    unsigned char Entries[0x88700];
    BSResource::ModelEntryBucketQueue<512> ReleaseQueue;
};

struct CloneScatterTable
{
    unsigned int uiPad;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pSentinel;
    void* pAllocator;
    void* pTable;
};

struct NiCloningProcess
{
    void* pVTable;
    CloneScatterTable CloneMap;
    void* pAllocator;
    CloneScatterTable ProcessMap;
    unsigned int eCopyType;
    char cAppendChar;
    NiPoint3 kScale;
};

namespace BGSMod
{
namespace Attachment
{

class LoadData
{
public:
    void* pArgs;
    NiPointer<NiNode> NodeStack[100];
    struct ModelSource
    {
        ModelHandleList* pHandleList;
        TESObjectREFR* pReference;
        TESObjectREFR* GetReference() const { return pReference; }
        ModelHandleList* GetList() const { return pHandleList; }
    } source;
    void* pExtra;
    unsigned int uiNodeCount;
    unsigned int uiFlags;
};

class Mod : public TESForm, public TESFullName, public TESDescription, public BGSModelMaterialSwap
{
public:
    NiNode* Demand3D(LoadData& arData, bool abHighResLODModel, bool abFirstPerson) const;
};

}
}

extern unsigned char DAT_1436d8ca8;
extern unsigned char DAT_1436d8cac;
extern unsigned int DAT_145c08ea0;
extern char DAT_1438488fc;
extern ModelDBState* DAT_1458cd0a0;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void FUN_141b0f450(char* apBuffer, unsigned int* apInitFence);

bool FUN_140137540(const char* apPath);
bool FUN_1402f2030(const BGSMod::Attachment::Mod* apMod, char* apBuffer, unsigned int auiSize);
bool FUN_1402f2150(const BGSMod::Attachment::Mod* apMod, char* apBuffer, unsigned int auiSize);
int FUN_141c8df60(const char* apPath, ModelHandle* apHandle, void* apArgs);
float FUN_1403f8540(const TESObjectREFR* apReference);
NiObject* FUN_141b94be0(NiObject* apObject, NiCloningProcess* apProcess);
void FUN_1401952f0(CloneScatterTable* apTable);
void FUN_140195230(CloneScatterTable* apTable);
bool FUN_141b6e100(BSResource::ModelEntry* apEntry);

// src: PC_PDB_2019 0x1402f2f80
NiNode* BGSMod::Attachment::Mod::Demand3D(LoadData& arData, bool abHighResLODModel, bool abFirstPerson) const
{
    NiPointer<NiNode> spResult;

    if (cModel.QLength() != 0)
    {
            auto* source = &arData.source;
        char highResLODBuffer[0x104];
        const char* pModel = const_cast<Mod*>(this)->GetModel();

        if (abHighResLODModel &&
            (abFirstPerson && FUN_1402f2150(this, highResLODBuffer, 0x104) && FUN_140137540(highResLODBuffer) ||
             FUN_1402f2030(this, highResLODBuffer, 0x104) && FUN_140137540(highResLODBuffer)))
        {
            pModel = highResLODBuffer;
        }

        ModelHandle hres;

        if (FUN_141c8df60(pModel, &hres, arData.pArgs) == 0)
        {
            spResult = hres.pEntry->spData;

            float fScale = 1.0f;
            if (arData.source.pReference != nullptr)
            {
                fScale = FUN_1403f8540(arData.source.pReference);

                ModelHandleList* pHandleList = arData.source.pHandleList;
                if (pHandleList == nullptr && source->pReference != nullptr)
                    pHandleList = &source->pReference->pLoadedData->HandleList;

                if (pHandleList != nullptr)
                {
                    ModelHandleNode* pHead = pHandleList->pHead;
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    void* pMemory = reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(sizeof(ModelHandleNode), 0, false);
                    ModelHandleNode* pNode = pMemory ? new (pMemory) ModelHandleNode(hres) : nullptr;

                    if (pHead != nullptr)
                    {
                        ModelHandleNode* pNext = pHead->pNext;
                        pHead->pNext = pNode;
                        pNode->pNext = pNext;
                    }
                    else
                    {
                        pHead = pNode;
                    }
                    pHandleList->pHead = pHead;
                }
            }

            NiCloningProcess cloneData;
            cloneData.CloneMap.pSentinel = &DAT_1436d8ca8;
            cloneData.kScale.z = fScale;
            cloneData.kScale.y = fScale;
            cloneData.kScale.x = fScale;
            cloneData.ProcessMap.pSentinel = &DAT_1436d8cac;
            cloneData.CloneMap.uiSize = 0;
            cloneData.CloneMap.uiFree = 0;
            cloneData.eCopyType = DAT_145c08ea0;
            cloneData.CloneMap.uiLastFree = 0;
            cloneData.CloneMap.pTable = nullptr;
            cloneData.ProcessMap.uiSize = 0;
            cloneData.ProcessMap.uiFree = 0;
            cloneData.ProcessMap.uiLastFree = 0;
            cloneData.cAppendChar = DAT_1438488fc;
            cloneData.ProcessMap.pTable = nullptr;

            spResult = static_cast<NiNode*>(FUN_141b94be0(spResult, &cloneData));

            FUN_1401952f0(&cloneData.ProcessMap);
            FUN_140195230(&cloneData.CloneMap);
        }

        arData.NodeStack[arData.uiNodeCount++] = spResult;

        if (hres.pEntry != nullptr)
        {
            ModelDBState* pDB = DAT_1458cd0a0;
            BSResource::ModelEntry* pEntry = hres.pEntry;
            if (FUN_141b6e100(pEntry))
                pDB->ReleaseQueue.Push(pEntry);
        }
    }

    return spResult;
}
