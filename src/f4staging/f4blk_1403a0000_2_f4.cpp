// src/f4staging/f4blk_1403a0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x1403a2be0
namespace f4m_1403a2be0 {
class ScrapHeap;
class NiNode;
class BSTriShape;
class BGSTextureSet;
class BGSMaterialType;
class BGSTransform;
class TESFileArray;
class TESObjectCELL;

// The engine heap.  src: f4decomp_symbols.json (MemoryManager members)
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void* GlobalAllocate(size_t auiSize);
};

// The engine heap and its initialization state.
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline void* MemoryManager::GlobalAllocate(size_t auiSize)
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(auiSize, 0, false);
}

// The model load level of this thread.
extern __declspec(thread) uint32_t DAT_146a8c6d4;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1403a2be0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor and destructor.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();

// A BSTArray on the scrap heap.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        FUN_141b10d00(this);
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    T* GetData() { return static_cast<T*>(pBuffer); }

    uint32_t GetItemIndex(const T& aItem)
    {
        uint32_t index = 0xffffffff;
        for (int32_t i = 0; static_cast<uint32_t>(i) < size && index == 0xffffffff; ++i) {
            if (GetData()[i] == aItem) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& aItem)
    {
        Unknown1403a2be0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            T* slot = GetData() + index;
            if (slot) {
                *slot = aItem;
            }
        }
    }
};

// The base of every form component.  src: PC_PDB_2019 BaseFormComponent
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019 TESFileContainer
struct TESFileContainer {
    const TESFileArray* pArray;
};

// src: PC_PDB_2019 TESForm (layout)
class TESForm : public BaseFormComponent {
public:
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// src: PC_PDB_2019 TESObject
class TESObject : public TESForm {
};

// src: PC_PDB_2019 NiNPShortPoint3
struct NiNPShortPoint3 {
    int16_t x;
    int16_t y;
    int16_t z;
};

namespace BGSMod {
namespace Template {
class Item;

// src: PC_PDB_2019 BGSMod::Template::Items (layout)
class Items : public BaseFormComponent {
public:
    BSTArrayHeapAllocator ItemAAllocator;
    BSTArrayBase ItemA;
};
}
}

// src: PC_PDB_2019 BGSPreviewTransform (layout)
class BGSPreviewTransform : public BaseFormComponent {
public:
    BGSTransform* pTransform;
};

// src: PC_PDB_2019 BGSSoundTagComponent
class BGSSoundTagComponent : public BaseFormComponent {
};

// src: PC_PDB_2019 TESBoundObject (layout)
class TESBoundObject : public TESObject {
public:
    // src: PC_PDB_2019 TESBoundObject::BOUND_DATA
    struct BOUND_DATA {
        NiNPShortPoint3 BoundMin;
        NiNPShortPoint3 BoundMax;
    };

    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

class QueuedFile;

// src: PC_PDB_2019 TESModel (layout)
class TESModel : public BaseFormComponent {
public:
    void QueueChildData(QueuedFile* apParent, uint32_t auiLoadLevel) const;

    void* cModel;
    void* pTexturesA;
    void* pMaterialsA;
    uint32_t* pAddonsA;
    uint8_t uiNumTextures;
    uint8_t uiNumTexturesSRGB;
    uint8_t uiNumAddons;
    uint8_t NumMaterials;
    uint8_t cFlags;
};

// A grass form.  src: PC_PDB_2019 TESGrass (bases)
class TESGrass : public TESBoundObject, public TESModel {
};

static_assert(sizeof(TESBoundObject) == 104, "TESBoundObject");

// A land texture.  src: PC_PDB_2019 TESLandTexture
class TESLandTexture {
public:
    BSSimpleList<TESGrass*>* GetGrassList();
};

// The priority of an IO task.  src: PC_PDB_2019 IO_TASK_PRIORITY
enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_CRITICAL = 0
};

// A task of the IO manager; the top byte of its key is its priority.  src: PC_PDB_2019 IOTask (layout)
class IOTask {
public:
    virtual ~IOTask();

    IO_TASK_PRIORITY GetPriority() const { return static_cast<IO_TASK_PRIORITY>(iKey >> 56); }

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&iRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&iRefCount));
        if (newRefCount == 0) {
            delete this;
        }
    }

    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    int32_t iRefCount;
    uint32_t eState;
    bool bPausable;
};

// A file queued for loading.  src: PC_PDB_2019 QueuedFile (layout)
class QueuedFile : public IOTask {
public:
    void QueueMe();

    uint32_t eContext;
    QueuedFile* spParent;
    void* pChildren;
    uint32_t uiState;
};

namespace BSModelDB {
// src: PC_PDB_2019 BSModelDB::DBTraits
struct DBTraits {
    // How a model is loaded.  src: PC_PDB_2019 BSModelDB::DBTraits::ArgsType (layout)
    struct ArgsType {
        ArgsType() : eLODFadeMult(1), uiLoadLevel(DAT_146a8c6d4), bPrepareAfterLoad(false), bFaceGenModel(false), bUseErrorMarker(false), bPerformProcess(false), bCreateFadeNode(false), bLoadTextures(true) {}

        uint32_t eLODFadeMult;
        uint32_t uiLoadLevel;
        bool bPrepareAfterLoad : 1;
        bool bFaceGenModel : 1;
        bool bUseErrorMarker : 1;
        bool bPerformProcess : 1;
        bool bCreateFadeNode : 1;
        bool bLoadTextures : 1;
    };
};
}

namespace BSResource {
namespace IEntryDB {
// src: PC_PDB_2019 BSResource::IEntryDB::PostFlushNotify (layout)
class PostFlushNotify {
public:
    virtual ~PostFlushNotify();

    uint32_t State;
    PostFlushNotify* pNext;
};
}
}

// The base of the queued resource collections.  src: PC_PDB_2019 BSQueuedResourceCollectionBase (layout)
class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
public:
    uint32_t uiBusyCount;
    IO_TASK_PRIORITY ePreviousPriority;
    bool bWarnOnError;
};

// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,2>.  src: PC_PDB_2019 (layout)
class Unknown1403a2be0Collection : public BSQueuedResourceCollectionBase {
public:
    // src: PC_PDB_2019 BSQueuedResourceCollection<...>::HandleEntry (layout)
    struct HandleEntry {
        void* Handle;
        void* Name;
        uint32_t NextBusy;
    };

    // BSTSmallArray<HandleEntry,2>.  src: PC_PDB_2019 (layout)
    struct HandleArray {
        uint32_t capacityAndFlag;
        union {
            HandleEntry* pHeap;
            HandleEntry local[2];
        };
        BSTArrayBase base;
    };

    HandleArray HandlesA;
    uint32_t BusyList;
};

// The model handles of the grass of a land.  src: PC_PDB_2019 BGSQueuedGrassModelHandles
class BGSQueuedGrassModelHandles : public Unknown1403a2be0Collection {
public:
    void AddRequest(TESGrass* apGrass, const BSModelDB::DBTraits::ArgsType& arArgs);
};

static_assert(sizeof(BGSQueuedGrassModelHandles) == 208, "BGSQueuedGrassModelHandles");

// A reference-counting pointer.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// BGSQueuedGrassModelHandles::BGSQueuedGrassModelHandles(aePriority, apParent).  src: PC_PDB_2019 0x14018f870
BGSQueuedGrassModelHandles* FUN_14018f870(void* apThis, IO_TASK_PRIORITY aePriority, QueuedFile* apParent) throw();

// src: PC_PDB_2019 OBJ_LAND
struct OBJ_LAND {
    uint32_t iFlags;
};

// src: PC_PDB_2019 CHAR_NORM
struct CHAR_NORM {
    int8_t x;
    int8_t y;
    int8_t z;
};

// src: PC_PDB_2019 TESChildCell
class TESChildCell {
public:
    virtual ~TESChildCell();
};

// src: PC_PDB_2019 TESObjectLAND (layout)
class TESObjectLAND : public TESForm, public TESChildCell {
public:
    // src: PC_PDB_2019 TESObjectLAND::LoadedLandData (layout)
    struct LoadedLandData {
        NiNode* ppMesh[4];
        float pfHeights[4][289];
        uint8_t pPercentArrays[4][289][12];
        uint8_t pColors[4][289][3];
        CHAR_NORM pNormals[4][289];
        BSTArrayHeapAllocator SaveLoadHfDataAAllocator;
        BSTArrayBase SaveLoadHfDataA;
        BSTriShape* spGeom[4];
        BSTriShape* spBorder;
        float HeightExtents[2];
        TESLandTexture* pDefQuadTexture[4];
        TESLandTexture* pQuadTextureArray[4][12];
        int32_t iCellX;
        int32_t iCellY;
        float fBaseHeight;
        LoadedLandData* pNext;
    };

    void PreloadGrassData(QueuedFile* apParent);

    OBJ_LAND Data;
    TESObjectCELL* pParentCell;
    QueuedFile* spQueuedTextures;
    LoadedLandData* pLoadedData;
};

static_assert(offsetof(TESObjectLAND::LoadedLandData, pDefQuadTexture) == 25536, "pDefQuadTexture");
static_assert(offsetof(TESObjectLAND, pLoadedData) == 64, "pLoadedData");

// Queues the models of all the grass the land's textures use.
// src: PC_PDB_2019 0x1403a2be0
void TESObjectLAND::PreloadGrassData(QueuedFile* apParent)
{
    if (pLoadedData) {
        BSScrapArray<TESGrass*> addedgrassA;
        for (uint32_t i = 0; i < 4; ++i) {
            TESLandTexture* pTexture = pLoadedData->pDefQuadTexture[i];
            if (pTexture) {
                BSSimpleList<TESGrass*>* pNode = pTexture->GetGrassList();
                while (pNode) {
                    if (!pNode->m_pkNext && !pNode->m_item) {
                        break;
                    }
                    if (addedgrassA.GetItemIndex(pNode->m_item) == 0xffffffff) {
                        addedgrassA.Add(pNode->m_item);
                    }
                    pNode = pNode->m_pkNext;
                }
            }
        }
        for (uint32_t i = 0; i < 4; ++i) {
            for (uint32_t j = 0; j < 12; ++j) {
                TESLandTexture* pTexture = pLoadedData->pQuadTextureArray[i][j];
                if (pTexture) {
                    BSSimpleList<TESGrass*>* pNode = pTexture->GetGrassList();
                    while (pNode) {
                        if (!pNode->m_pkNext && !pNode->m_item) {
                            break;
                        }
                        if (addedgrassA.GetItemIndex(pNode->m_item) == 0xffffffff) {
                            addedgrassA.Add(pNode->m_item);
                        }
                        pNode = pNode->m_pkNext;
                    }
                }
            }
        }
        if (addedgrassA.size != 0) {
            BSModelDB::DBTraits::ArgsType args;
            const uint32_t uiLoadLevel = args.uiLoadLevel;
            void* pMemory = MemoryManager::GlobalAllocate(sizeof(BGSQueuedGrassModelHandles));
            NiPointer<BGSQueuedGrassModelHandles> spHandles(pMemory ? FUN_14018f870(pMemory, apParent ? apParent->GetPriority() : IO_TASK_PRIORITY_CRITICAL, apParent) : nullptr);
            for (uint32_t i = 0; i < addedgrassA.size; ++i) {
                addedgrassA.GetData()[i]->QueueChildData(apParent, uiLoadLevel);
                spHandles->AddRequest(addedgrassA.GetData()[i], args);
            }
            spHandles->QueueMe();
        }
    }
}
}   // namespace f4m_1403a2be0
