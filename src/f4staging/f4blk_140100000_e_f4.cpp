// src/f4staging/f4blk_140100000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "Setting.h"
#include "TESForm.h"
#include "BSTArray_inst.h"

// @f4 0x14010e140
namespace f4m_14010e140 {
struct TESDataHandler;
struct Object2;

struct TESDataHandler
{
    BSSpinLock mLock0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    unsigned char m30; // +0x30
    uint8_t pad31[0x7];
    unsigned char m38; // +0x38
    uint8_t pad39[0xf];
    unsigned char m48; // +0x48
    uint8_t pad49[0x7];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
    uint8_t pad59[0xf];
    unsigned char m68; // +0x68
    uint8_t pad69[0xee7];
    void* pRegionList; // +0xf50
    void* mf58; // +0xf58
    void* mf60; // +0xf60
    int mf68; // +0xf68
    int mf6c; // +0xf6c
    void* mf70; // +0xf70
    void* mf78; // +0xf78
    int mf80; // +0xf80
    int mf84; // +0xf84
    void* mf88; // +0xf88
    void* mf90; // +0xf90
    int mf98; // +0xf98
    uint8_t padf9c[0x4];
    unsigned int iNextID; // +0xfa0
    uint8_t padfa4[0x4];
    void* pActiveFile; // +0xfa8
    void* mfb0; // +0xfb0
    void* mfb8; // +0xfb8
    unsigned char mfc0; // +0xfc0
    uint8_t padfc1[0xf];
    unsigned char mfd0; // +0xfd0
    uint8_t padfd1[0x7];
    unsigned char mfd8; // +0xfd8
    uint8_t padfd9[0xf];
    unsigned char mfe8; // +0xfe8
    uint8_t padfe9[0x7];
    unsigned char mff0; // +0xff0
    uint8_t padff1[0x17];
    unsigned char m1008; // +0x1008
    unsigned char m1009; // +0x1009
    unsigned char m100a; // +0x100a
    unsigned char m100b; // +0x100b
    unsigned char m100c; // +0x100c
    unsigned char m100d; // +0x100d
    unsigned char m100e; // +0x100e
    unsigned char m100f; // +0x100f
    unsigned char m1010; // +0x1010
    unsigned char m1011; // +0x1011
    unsigned char m1012; // +0x1012
    uint8_t pad1013[0x5];
    void* pRegionDataManager; // +0x1018
    TESDataHandler();
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_1438cce00;
extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_142c56498[];
extern unsigned char DAT_142c564b8[];
extern unsigned char DAT_1436d5380[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_1458cf080;
extern void* DAT_1459d9850;
void* FUN_14028e030(void*);
void* FUN_140292180(void*, unsigned char);
void* FUN_1404a1d80(void*);
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10d00(void*);
void* FUN_141b10f40(void*, void*, int, int, int);
void* FUN_141b10fd0(void*);
void* FUN_141b71550(void*);

struct TLSContextScope0
{
    int old;
    TLSContextScope0(int context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~TLSContextScope0() { DAT_146a8c9c0 = old; }
};

inline void StoreGroup0(uint8_t* p, void* a0)
{
    *(int*)(p + 0x10) = 0;
    *(int*)(p + 0x14) = 0x10000;
    *(void**)(p + 0x8) = 0;
    *(void**)(p + 0x0) = a0;
}

TESDataHandler::TESDataHandler()
{
    StackObj30 tmp;
    mLock0.owningThread = 0;
    mLock0.lockCount = 0;
    mLock0;
    FUN_141b10fd0(&this->m8);
    FUN_141b10d00(&this->m18);
    FUN_141b10fd0(&this->m20);
    FUN_141b10d00(&this->m30);
    FUN_141b10fd0(&this->m38);
    FUN_141b10d00(&this->m48);
    unsigned char* singletonPtr = &this->m58;
    (&this->m50)[0] = 0;
    if (singletonPtr != 0)
    {
        (&DAT_1458cf080)[0] = (void*)((uint8_t*)singletonPtr - 0x58);
    }
    else
    {
        (&DAT_1458cf080)[0] = 0;
    }
    void* cur = &this->m68;
    int cur2 = 0x9e;
    do
    {
        FUN_141b10fd0(cur);
        FUN_141b10d00((uint8_t*)cur + 0x10);
        cur = (uint8_t*)cur + 0x18;
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    StoreGroup0((uint8_t*)this + 0xf58, DAT_142c56498);
    StoreGroup0((uint8_t*)this + 0xf70, DAT_142c564b8);
    this->mf98 = 0;
    this->mf88 = 0;
    this->mf90 = 0;
    this->mfb0 = 0;
    this->mfb8 = 0;
    FUN_141b10fd0(&this->mfc0);
    FUN_141b10d00(&this->mfd0);
    FUN_141b10fd0(&this->mfd8);
    FUN_141b10d00(&this->mfe8);
    FUN_141b10fd0(&this->mff0);
    Object2* sub = (Object2*)&this->mff0;
    FUN_141b10d00(&sub->m10);
    TLSContextScope0 value19(0x56);
    this->iNextID = 0x800;
    this->pActiveFile = 0;
    this->m1008 = 0;
    this->m1009 = 0;
    this->m100a = 0;
    this->m100b = 0;
    this->m100c = 0;
    this->m100d = 0;
    this->m100e = 1;
    this->m1011 = 0;
    this->m1012 = 0;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result16 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x20, 0, 0);
    void* value23;
    if (result16 != 0)
    {
        void* result17 = FUN_140292180(result16, 1);
        value23 = result17;
    }
    else
    {
        value23 = 0;
    }
    this->pRegionList = value23;
    *(unsigned short*)((uint8_t*)this + 0xf6e) = 100;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result19 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x10, 0, 0);
    void* value27;
    if (result19 != 0)
    {
        void* result20 = FUN_14028e030(result19);
        value27 = result20;
    }
    else
    {
        value27 = 0;
    }
    this->pRegionDataManager = value27;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result22 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x40, 0, 0);
    if (result22 != 0)
    {
        void* result23 = FUN_1404a1d80(result22);
        DAT_1459d9850 = result23;
    }
    else
    {
        DAT_1459d9850 = 0;
    }
    this->m100f = 0;
    int value32 = sub->m8;
    tmp.m0 = DAT_142c4a948;
    tmp.m8 = sub;
    FUN_141b10f40(&sub->m10, &tmp, value32, 0x400, 4);
    FUN_141b71550(DAT_1436d5380);
}
}   // namespace f4m_14010e140

// @f4 0x14010e450
namespace f4m_14010e450 {
void FUN_141b10fc0(BSTArrayBase* apBase);
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);
void FUN_141b71570(void* apSink);
void NiFree(void* apMemory);

class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    ~BSTArrayHeapAllocatorPart() { FUN_141b11250(this); }
};

struct BSTArrayBasePart : BSTArrayBase {
    ~BSTArrayBasePart() { FUN_141b10fc0(this); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocatorPart, public BSTArrayBasePart {
public:
    ~BSTArray()
    {
        if (this->data) {
            Deallocate();
            size = 0;
        }
    }
};

template <class T>
class BSSimpleList {
public:
    ~BSSimpleList();

    T m_item;
    BSSimpleList<T>* m_pkNext;
};

template <class T>
class NiTMallocInterface {
public:
    static void Deallocate(T* apMemory) { NiFree(apMemory); }
};

template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray() { Allocator::Deallocate(m_pBase); }

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
};

template <class T>
class NiTListItem;

template <class T>
class DFALL;

template <class Allocator, class T>
class NiTPointerListBase {
public:
    ~NiTPointerListBase() { RemoveAll(); }
    void RemoveAll();

    void* m_pkHead;
    void* m_pkTail;
    uint32_t m_uiCount;
};

template <class T>
class NiTList : public NiTPointerListBase<DFALL<NiTListItem<T> >, T> {
};

class TESForm;
class TESFile {
public:
    static void DeleteFileList(BSSimpleList<TESFile*>* apList);
};

class TESFileCollection {
public:
    ~TESFileCollection();

    char pad00[0x30];
};

class TESObjectCELL;
class BGSAddonNode;
class TESObjectList;

class TESRegionList {
public:
    virtual ~TESRegionList();
};

class TESRegionDataManager {
public:
    virtual ~TESRegionDataManager();
};

class BGSCameraPathManager {
public:
    ~BGSCameraPathManager();

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
};

extern BGSCameraPathManager* DAT_1459d9850;

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle;

class TESObjectREFR;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    uint32_t uiHandle;
};

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> class BSTScatterTableScrapAllocator;
template <class Key, class Value, class Storage, class Hash, class Allocator, uint32_t N> struct BSTScatterTableTraits;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSTScatterTableTraits<ObjectRefHandle, const char*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<ObjectRefHandle>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<ObjectRefHandle, const char*, BSTScatterTableDefaultKVStorage> >, 8> RefNameTraits;

template <class Traits>
class BSTScatterTableKernel {
public:
    struct Entry {
        ObjectRefHandle key;
        const char* value;
        Entry* pNext;
    };

    static void NoOpFunctor(const ObjectRefHandle& arKey, const char* const& arValue);

    __forceinline void Clear()
    {
        if (pEntries) {
            Entry* pEntry = pEntries;
            uint32_t uiCount = uiSize;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    NoOpFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
        } else {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    uint64_t uiPad00;
    uint32_t uiPad08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

extern BSTScatterTableKernel<RefNameTraits>* DAT_1458d36c8;
extern char DAT_1436d5380[];

struct BGSHotloadCompletedEvent;

template <class Event>
class BSTEventSource {
public:
    ~BSTEventSource();

    char pad00[0x58];
};

class TESDataHandler;
extern TESDataHandler* DAT_1458cf080;

struct BSTSingletonSDMOpStaticBuffer;

template <class T, class Policy>
class BSTSingletonSDM {
public:
    ~BSTSingletonSDM() { DAT_1458cf080 = 0; }

    char pad00[0x8];
};

class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>, public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    ~TESDataHandler();
    void CloseAllRegisteredArchives();

    TESObjectList* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
    TESRegionList* pRegionList;
    NiTPrimitiveArray<TESObjectCELL*> arrayInteriorCells;
    NiTPrimitiveArray<BGSAddonNode*> arrayAddonNodes;
    NiTList<TESForm*> listBadForms;
    unsigned int iNextID;
    TESFile* pActiveFile;
    BSSimpleList<TESFile*> listFiles;
    TESFileCollection CompiledFileCollection;
    BSTArray<unsigned int> ReleasedFormIDArray;
    bool bMasterSave;
    bool bBlockSave;
    bool bSaveLoadGame;
    bool bAutoSaving;
    bool bExportingPlugin;
    bool bClearingData;
    bool bHasDesiredFiles;
    bool bCheckingModels;
    bool bLoadingFiles;
    bool bDontRemoveIDs;
    unsigned char ucGameSettingsLoadState;
    TESRegionDataManager* pRegionDataManager;
};

// src: PC_PDB_2019 0x14010e450
TESDataHandler::~TESDataHandler()
{
    MemoryContextScope kScope(0x56);
    FUN_141b71570(DAT_1436d5380);
    {
        MemoryContextScope kFileScope(0x56);
        TESFile::DeleteFileList(&listFiles);
    }
    CloseAllRegisteredArchives();
    if (pRegionList)
        delete pRegionList;
    if (pRegionDataManager)
        delete pRegionDataManager;
    delete DAT_1459d9850;
    DAT_1459d9850 = 0;
    if (DAT_1458d36c8)
        DAT_1458d36c8->Clear();
}
}   // namespace f4m_14010e450

// @f4 0x14010ec30
namespace f4m_14010ec30 {
// src: PC_PDB_2019 0x14010ec30

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

template <class T, class Alloc, class Key>
bool RemoveFirstEqual(BSTArray<T, Alloc>& aArray, const Key& aKey);

// src: PC_PDB_2019 (class names); reasoned layout
template <class T>
class NiTMallocInterface {};

template <class T, class Alloc>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetAt(unsigned int uiIndex, const T& element);
    void Compact();

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

class TESWorldSpace;
class TESTopic;

// src: PC_PDB_2019 (class names)
class EffectSetting : public TESForm {};
class BGSAddonNode : public TESForm {};

// src: PC_PDB_2019 (class name); reasoned layout
class TESObjectCELL : public TESForm {
public:
    uint8_t unk20[0x40 - 0x20];
    uint8_t cCellFlags;
    uint8_t unk41[0xc8 - 0x41];
    TESWorldSpace* pWorldSpace;
};

// src: PC_PDB_2019 (class and member names)
class TESWorldSpace : public TESForm {
public:
    void ReleaseCell(TESObjectCELL* apCell);
};

// src: PC_PDB_2019 (class and member names); reasoned layout
class TESTopicInfo : public TESForm {
public:
    void RemoveInfoFromTopic(TESTopic* apTopic);

    TESTopic* pParentTopic;
};

// src: PC_PDB_2019 (class and member names)
class EffectSettingCollection {
public:
    static void RemoveEffect(EffectSetting* apEffect);
};

// src: PC_PDB_2019 (class and member names); reasoned layout
class TESDataHandler {
public:
    void ReleaseForm(TESForm* apForm);
    void RemoveAddonNode(BGSAddonNode* apAddonNode);

    uint8_t unk00[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> pFormArray[0x9f];
    uint8_t unkF50[0xf58 - (0x68 + 0x9f * 0x18)];
    NiTArray<TESObjectCELL*, NiTMallocInterface<TESObjectCELL*>> kInteriorCells;
};

// src: PC_PDB_2019 0x14010ec30
void TESDataHandler::ReleaseForm(TESForm* apForm)
{
    if (!apForm) {
        return;
    }

    ScopedMemoryContext kContext(0x62);
    TESForm* const pForm = apForm;
    bool bRemoveFromArray = true;

    switch (pForm->cFormType) {
    case 0x3f:
    {
        ScopedMemoryContext kCellContext(0x67);
        TESObjectCELL* pCell = dynamic_cast<TESObjectCELL*>(pForm);
        if (pCell) {
            if (pCell->cCellFlags & 1) {
                for (int i = 0; i < kInteriorCells.m_usSize; ++i) {
                    if (kInteriorCells.m_pBase[i] == pCell) {
                        apForm = nullptr;
                        kInteriorCells.SetAt(i, reinterpret_cast<TESObjectCELL* const&>(apForm));
                        kInteriorCells.Compact();
                        break;
                    }
                }
            } else if (pCell->pWorldSpace) {
                pCell->pWorldSpace->ReleaseCell(pCell);
            }
        }
        bRemoveFromArray = false;
        break;
    }
    case 0x4a:
    {
        ScopedMemoryContext kWorldContext(0x67);
        RemoveFirstEqual(pFormArray[0x4a], apForm);
        bRemoveFromArray = false;
        break;
    }
    case 0x4f:
    {
        TESTopicInfo* pInfo = dynamic_cast<TESTopicInfo*>(pForm);
        if (pInfo && pInfo->pParentTopic) {
            pInfo->RemoveInfoFromTopic(pInfo->pParentTopic);
        }
        bRemoveFromArray = false;
        break;
    }
    case 0x15:
        EffectSettingCollection::RemoveEffect(static_cast<EffectSetting*>(pForm));
        break;
    case 0x61:
        RemoveAddonNode(dynamic_cast<BGSAddonNode*>(pForm));
        break;
    case 0x40:
    case 0x4b:
    case 0x4c:
    case 0x51:
    case 0x64:
        bRemoveFromArray = false;
        break;
    default:
        break;
    }

    if (bRemoveFromArray) {
        RemoveFirstEqual(pFormArray[pForm->cFormType], apForm);
    }
}
}   // namespace f4m_14010ec30
