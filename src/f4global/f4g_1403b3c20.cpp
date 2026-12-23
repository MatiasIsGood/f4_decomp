// Attaches a cell's precombined geometry: for every combined mesh listed in the cell's extra data, finds its loaded
// node, records it, works out the node it attaches under (the combined-object node, a multibound or portal node, or
// a child node of the cell), traverses its geometry, adds its collision to the world, then attaches the combined
// collision root and refreshes the combined references and visibility.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "OBJ_REFR.h"
#include "BaseFormComponent.h"
#include <new>

extern __declspec(thread) uint32_t DAT_146a8c9c0;

class NiAVObject : public NiRefObject
{
public:
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068;
    uint64_t unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8;
    uint64_t unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118;
};

class NiNode;

// Q14: the node's child array (its pointers read directly)
class NiNodeChildArray
{
public:
    virtual ~NiNodeChildArray();

    NiAVObject** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    virtual void Vfunc010();
    virtual void Vfunc018();
    virtual void Vfunc020();
    virtual void Vfunc028();
    virtual void Vfunc030();
    virtual void Vfunc038();
    virtual void Vfunc040();
    virtual void Vfunc048();
    virtual void Vfunc050();
    virtual void Vfunc058();
    virtual void Vfunc060();
    virtual void Vfunc068();
    virtual void Vfunc070();
    virtual void Vfunc078();
    virtual void Vfunc080();
    virtual void Vfunc088();
    virtual void Vfunc090();
    virtual void Vfunc098();
    virtual void Vfunc0A0();
    virtual void Vfunc0A8();
    virtual void Vfunc0B0();
    virtual void Vfunc0B8();
    virtual void Vfunc0C0();
    virtual void Vfunc0C8();
    virtual void Vfunc0D0();
    virtual void Vfunc0D8();
    virtual void Vfunc0E0();
    virtual void Vfunc0E8();
    virtual void Vfunc0F0();
    virtual void Vfunc0F8();
    virtual void Vfunc100();
    virtual void Vfunc108();
    virtual void Vfunc110();
    virtual void Vfunc118();
    virtual void Vfunc120();
    virtual void Vfunc128();
    virtual void Vfunc130();
    virtual void Vfunc138();
    virtual void Vfunc140();
    virtual void Vfunc148();
    virtual void Vfunc150();
    virtual void Vfunc158();
    virtual void Vfunc160();
    virtual void Vfunc168();
    virtual void Vfunc170();
    virtual void Vfunc178();
    virtual void Vfunc180();
    virtual void Vfunc188();
    virtual void Vfunc190();
    virtual void Vfunc198();
    virtual void Vfunc1A0();
    virtual void Vfunc1A8();
    virtual void Vfunc1B0();
    virtual void Vfunc1B8();
    virtual void Vfunc1C0();
    virtual void Vfunc1C8();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);

    NiNodeChildArray m_kChildren;   // 120
};

class BSMultiBoundNode : public NiNode
{
};

// Q14: the engine's reference-counted pointer (the proven generic form)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    // Q14: forced inline (inlined at every site in the game; the large caller exhausts the inline budget otherwise)
    __forceinline NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }
    // Q14: forced inline, as above
    __forceinline NiPointer& operator=(const NiPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arOther.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
protected:
    T* Acquire(T* apObject) { if (apObject) apObject->IncRefCount(); return apObject; }
    void Release(T* apObject) { if (apObject) apObject->DecRefCount(); }
    T* m_pObject;
};

// Q14: the array iterator (the game's inline form)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

    T* pCurrent;
};

// Q14: the heap array of node pointers with its inline add
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& arItem)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), QAllocSize(), sizeof(T));
        if (uiIndex != (unsigned int)-1)
            new (static_cast<T*>(QBuffer()) + uiIndex) T(arItem);
        return uiIndex;
    }
    unsigned int FUN_1403d7b80(const T& arItem);

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(QBuffer()) + size); }
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& aruiCRC, unsigned int auiKey, unsigned int auiSeed);
}

// Q14: the reference handle, returned through an address
class ReferenceHandle
{
public:
    ReferenceHandle() : iBits(0) {}
    ReferenceHandle(const ReferenceHandle& arOther) : iBits(arOther.iBits) {}
    bool operator==(const ReferenceHandle& arOther) const { return iBits == arOther.iBits; }
    unsigned int iBits;
};

inline unsigned int ScatterHashValue(const unsigned int& arKey) { return arKey; }
inline unsigned int ScatterHashValue(const ReferenceHandle& arKey) { return arKey.iBits; }

// Q14: the scatter table keyed by a 32-bit value
template <class TKey, class TValue>
class KeyedScatterTable
{
public:
    struct Entry
    {
        TKey key;
        TValue value;
        Entry* pNext;
    };

    // Q14: forced inline (the game inlines the lookup at both call sites; the large caller exhausts the inline budget otherwise)
    __forceinline Entry* Find(const TKey& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, ScatterHashValue(arKey), 0);
        if (!pEntries)
            return 0;
        Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (!pEntry || !pEntry->pNext)
            return 0;
        Entry* pFound = 0;
        do
        {
            if (pEntry->key == arKey)
            {
                pFound = pEntry;
                break;
            }
            pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
        return pFound;
    }

    unsigned __int64 unk00;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    Entry* pSentinel;
    unsigned __int64 uiAllocatorPad;
    Entry* pEntries;
};

class QueuedFile;
class bhkWorld;
class ExtraDataList;
class BSExtraData;
class BSPortal;

namespace BGSCombinedCellGeometryDB
{
struct Data
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    KeyedScatterTable<unsigned int, NiPointer<NiNode> > GeometryMap;   // 30
    NiPointer<NiNode> spCollisionRoot;            // 60
};

struct Entry
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    Data* pData;   // 20
};

struct Handle
{
    Entry* pEntry;
};
}

int FUN_14035d490(BGSCombinedCellGeometryDB::Handle& arHandle, NiPointer<QueuedFile>& arspFile, const class TESObjectCELL* apCell, int aePriority);   // BGSCombinedCellGeometryDB::UpdateRequest

struct LOADED_CELL_DATA
{
    unsigned __int64 unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058;
    unsigned __int64 unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    BSTArray<NiPointer<NiNode> > CombinedGeometryA;   // c0
    unsigned __int64 unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    unsigned __int64 unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180;
    BGSCombinedCellGeometryDB::Handle hCombinedGeometry;   // 188
    NiPointer<QueuedFile> spCombinedGeometryFile;          // 190
    unsigned __int64 unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    NiNode* p3D;                                           // 1c0
    unsigned __int64 unk1c8, unk1d0, unk1d8, unk1e0;
    NiPointer<NiNode> spCombinedCollision;                 // 1e8
    unsigned __int64 unk1f0, unk1f8, unk200, unk208;
    long iCombinedAttached;                       // 210
};

class TESFile
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338, unk340, unk348, unk350;
    unsigned int uiMasterCount;   // 358
};

TESFile* FUN_140153690(TESForm* apForm, int aiIndex);   // TESForm::GetFile
void FUN_1401549f0(unsigned int& aruiFormID, TESFile* apFile);   // TESForm::AddCompileIndex
TESForm* FUN_140152c90(unsigned int auiFormID);   // TESForm::GetFormByNumericID


class TESObjectREFR : public TESForm
{
public:
    virtual void Vfunc250();
    virtual void Vfunc258();
    virtual void Vfunc260();
    virtual void Vfunc268();
    virtual void Vfunc270();
    virtual void Vfunc278();
    virtual void Vfunc280();
    virtual void Vfunc288();
    virtual void Vfunc290();
    virtual void Vfunc298();
    virtual void Vfunc2A0();
    virtual void Vfunc2A8();
    virtual void Vfunc2B0();
    virtual void Vfunc2B8();
    virtual void Vfunc2C0();
    virtual void Vfunc2C8();
    virtual void Vfunc2D0();
    virtual void Vfunc2D8();
    virtual void Vfunc2E0();
    virtual void Vfunc2E8();
    virtual void Vfunc2F0();
    virtual void Vfunc2F8();
    virtual void Vfunc300();
    virtual void Vfunc308();
    virtual void Vfunc310();
    virtual void Vfunc318();
    virtual void Vfunc320();
    virtual void Vfunc328();
    virtual void Vfunc330();
    virtual void Vfunc338();
    virtual void Vfunc340();
    virtual void Vfunc348();
    virtual void Vfunc350();
    virtual void Vfunc358();
    virtual void Vfunc360();
    virtual void Vfunc368();
    virtual void Vfunc370();
    virtual void Vfunc378();
    virtual void Vfunc380();
    virtual void Vfunc388();
    virtual void Vfunc390();
    virtual void Vfunc398();
    virtual void Vfunc3A0();
    virtual void Vfunc3A8();
    virtual void Vfunc3B0();
    virtual void Vfunc3B8();
    virtual void Vfunc3C0();
    virtual void Vfunc3C8();
    virtual void Vfunc3D0();
    virtual void Vfunc3D8();
    virtual void Vfunc3E0();
    virtual void Vfunc3E8();
    virtual void Vfunc3F0();
    virtual void Vfunc3F8();
    virtual void Vfunc400();
    virtual void Vfunc408();
    virtual void Vfunc410();
    virtual void Vfunc418();
    virtual void Vfunc420();
    virtual void Vfunc428();
    virtual void Vfunc430();
    virtual void Vfunc438();
    virtual void Vfunc440();
    virtual void Vfunc448();
    virtual void Vfunc450();
    virtual void Vfunc458();
    virtual NiAVObject* Get3D() const;

    class ReferenceHandle FUN_140411410();   // GetHandle

    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0;
    class TESObjectCELL* pParentCell;   // b8
    OBJ_REFR data;                      // c0
    void* pLoadedData;                  // f0
    void* pInventoryList;               // f8
    ExtraDataList* spExtraList;         // 100
};



class ExtraDataList
{
public:
    bhkWorld* FUN_140094f80() const;              // GetbhkWorld
    BSExtraData* FUN_1400436a0(unsigned char aucType);   // GetByType
    BSPortal* FUN_140090c80();                    // GetPortal
};

class BSPortal
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138;
    NiPointer<NiNode> spPortalNode;   // 140
};

// Q14: the cell's list of combined parent form IDs
class ExtraCombinedParents
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    BSTArray<unsigned int> ParentsA;   // 48
};

class ExteriorCellSingleton
{
public:
    bhkWorld* pWorld;
};
extern ExteriorCellSingleton* DAT_1458d0a90;   // ExteriorCellSingleton::pInstanceS

extern bool DAT_1436e9c00;
extern TESForm* DAT_1459d6ef0;
extern TESForm* DAT_1459d6f00;
extern TESForm* DAT_1459d6f08;

class bhkWorld
{
public:
    bool FUN_141d70a50(NiAVObject* apObject, bool abA, bool abB, unsigned int auiC, bool abD, const void* apE);   // AddObjects
};

void FUN_141d81150(NiAVObject* apObject, bool abReset);   // bhkNPCollisionObject::ResetSim

struct NiUpdateData
{
    NiUpdateData() : fTime(0), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
    float fTime;
    void* pCamera;
    unsigned int uiFlags;
    unsigned int uiRenderObjects;
    unsigned int uiFadeNodeDepth;
};
void FUN_141ba3be0(NiAVObject* apObject, NiUpdateData& arData);   // NiAVObject::Update

class TESFullName : public BaseFormComponent
{
public:
    void* sFullName;
};

class TESObjectCELL;

// Q14: the traversal lambda's captures
struct AttachTraverseFunctor
{
    TESObjectCELL* pCell;
    unsigned int uiParentFormID;
    unsigned int* puiGeomCount;
    NiPointer<NiNode>* pspAttach;
};
void FUN_1403d1e60(NiAVObject* apRoot, AttachTraverseFunctor& arFunc);   // BSVisit::TraverseScenegraphGeometries

struct CombinedRefFunctor
{
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    void AttachCombinedObjectArt();
    NiNode* CombinedObjectNode() const;
    NiNode* Get3D() const;
    NiNode* FUN_140109d10(unsigned int auiType) const;   // GetChildNode
    KeyedScatterTable<ReferenceHandle, NiPointer<BSMultiBoundNode> >* FUN_1403c2c10();   // GetMultiboundRefMap
    void FUN_1403cf660(const CombinedRefFunctor& arFunc);   // ForEachCombinedRef
    void RegisterCombinedObjectVisibility();

    BSSpinLock GrassCreateLock;          // 30
    BSSpinLock GrassTaskLock;            // 38
    unsigned short sCellFlags;           // 40
    unsigned short sCellGameFlags;       // 42
    unsigned char cCellState;            // 44
    bool bAutoWaterLoaded;               // 45
    bool bCellDetached;                  // 46
    ExtraDataList* spExtraList;          // 48
    void* pCellData;                     // 50
    void* pCellLand;                     // 58
    float fWaterHeight;                  // 60
    void* pNavMeshes;                    // 68
    uint64_t unk70, unk78, unk80;        // 70
    void* spAutoWater;                   // 88
    uint64_t unk90, unk98, unka0, unka8, unkb0, unkb8;   // 90
    BSSpinLock kSpinLock;                // c0
    void* pWorldSpace;                   // c8
    LOADED_CELL_DATA* pLoadedData;       // d0
    void* pLightingTemplate;             // d8
    void* hVisibilityData;               // e0
    unsigned int RootVisibilityCellID;   // e8
    unsigned short usVisCalcDate;        // ec
    unsigned short usPreCombineDate;     // ee
};

// Q14: files the thread's allocations under a memory context for the scope
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

// src: PC_PDB_2019 0x1403b30f0
NiNode* TESObjectCELL::Get3D() const
{
    return pLoadedData ? pLoadedData->p3D : 0;
}

// Q14: the child-node lookup the target calls (its body, so the caller knows what the call touches)
NiNode* TESObjectCELL::FUN_140109d10(unsigned int auiType) const
{
    NiNode* p3D = Get3D();
    if (p3D && auiType < p3D->m_kChildren.m_usSize)
        return static_cast<NiNode*>(p3D->m_kChildren.m_pBase[auiType]);
    return 0;
}

// src: PC_PDB_2019 0x1403b3c20
void TESObjectCELL::AttachCombinedObjectArt()
{
    MemoryContextScope kContext(0x67);

    if (DAT_1436e9c00 && pLoadedData
        && FUN_14035d490(pLoadedData->hCombinedGeometry, pLoadedData->spCombinedGeometryFile, this, 0) == 0
        && _InterlockedCompareExchange(&pLoadedData->iCombinedAttached, 1, 0) == 0)
    {
        pLoadedData->spCombinedCollision = pLoadedData->hCombinedGeometry.pEntry->pData->spCollisionRoot;

        bhkWorld* pWorld;
        if (sCellFlags & 1)
            pWorld = spExtraList->FUN_140094f80();
        else
            pWorld = DAT_1458d0a90->pWorld;

        ExtraCombinedParents* pParents = reinterpret_cast<ExtraCombinedParents*>(spExtraList->FUN_1400436a0(0xc5));
        if (pParents)
        {
            for (BSTArrayIterator<unsigned int> it = pParents->ParentsA.begin(), itEnd = pParents->ParentsA.end(); it != itEnd; ++it)
            {
                // Q14: the id read through a reference to the iterator's position keeps that position in its stack slot
                unsigned int* const& rpCurrent = it.pCurrent;
                unsigned int uiID = *rpCurrent;
                KeyedScatterTable<unsigned int, NiPointer<NiNode> >::Entry* pEntry = pLoadedData->hCombinedGeometry.pEntry->pData->GeometryMap.Find(uiID);
                if (!pEntry || !pEntry->value)
                    continue;
                NiPointer<NiNode> spGeom(pEntry->value);
                pLoadedData->CombinedGeometryA.Add(spGeom);

                NiPointer<NiNode> spattach;
                if (sCellFlags & 1)
                {
                    if (uiID == 0)
                    {
                        spattach = CombinedObjectNode();
                    }
                    else
                    {
                        unsigned int uiparentformID = uiID & 0x7fffffff;
                        unsigned int uiFileIndex = uiparentformID >> 24;
                        TESFile* pFile = FUN_140153690(this, -1);
                        if (uiparentformID && pFile && uiFileIndex <= pFile->uiMasterCount)
                        {
                            FUN_1401549f0(uiparentformID, pFile);
                            TESForm* pForm = FUN_140152c90(uiparentformID);
                            if (pForm && pForm->IsReference() && static_cast<TESObjectREFR*>(pForm)->Get3D())
                            {
                                TESObjectREFR* pRef = static_cast<TESObjectREFR*>(pForm);
                                TESForm* pBase = reinterpret_cast<TESForm*>(pRef->data.pObjectReference);
                                if (pBase == DAT_1459d6ef0 || pBase == DAT_1459d6f00)
                                {
                                    NiPointer<BSMultiBoundNode> spMultiBound;
                                    KeyedScatterTable<ReferenceHandle, NiPointer<BSMultiBoundNode> >::Entry* pMB = FUN_1403c2c10()->Find(pRef->FUN_140411410());
                                    if (pMB)
                                        spMultiBound = pMB->value;
                                    spattach = spMultiBound;
                                }
                                else if (pBase == DAT_1459d6f08)
                                {
                                    spattach = pRef->spExtraList->FUN_140090c80()->spPortalNode;
                                }
                            }
                            if (!spattach)
                                uiID = 0xffffffff;
                        }
                        if (!spattach && !(uiID & 0x40000000))
                            spattach = CombinedObjectNode();
                    }
                }
                else if (uiID & 0x40000000)
                {
                    spattach = FUN_140109d10(9);
                }
                else
                {
                    spattach = CombinedObjectNode();
                }

                unsigned int uigeomcount = 0;
                AttachTraverseFunctor traverseFunc = { this, uiID, &uigeomcount, &spattach };
                FUN_1403d1e60(spGeom, traverseFunc);

                if (pWorld)
                {
                    FUN_141d81150(spGeom, true);
                    pWorld->FUN_141d70a50(spGeom, true, false, 7, false, 0);
                    NiUpdateData ud;
                    FUN_141ba3be0(spGeom, ud);
                }
            }
        }

        if (pWorld && pLoadedData->spCombinedCollision)
        {
            pLoadedData->CombinedGeometryA.FUN_1403d7b80(pLoadedData->spCombinedCollision);
            CombinedObjectNode()->AttachChild(pLoadedData->spCombinedCollision, true);
            FUN_141d81150(pLoadedData->spCombinedCollision, true);
            pWorld->FUN_141d70a50(pLoadedData->spCombinedCollision, true, false, 7, false, 0);
            NiUpdateData ud;
            FUN_141ba3be0(pLoadedData->spCombinedCollision, ud);
        }

        FUN_1403cf660(CombinedRefFunctor());
    }

    RegisterCombinedObjectVisibility();
}
