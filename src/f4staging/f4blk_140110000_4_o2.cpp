// src/f4staging/f4blk_140110000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140114ad0
namespace f4m_140114ad0 {
class TESWorldSpace;
class TESObjectCELL;

class TES
{
public:
    TESWorldSpace* GetWorldSpace() const;
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
};

extern "C" TES* DAT_145aa4288;
extern "C" __declspec(thread) bool DAT_146a8c6f9;

class TESDataHandler
{
public:
    TESObjectCELL* NewCell(const char* apName, int aiX, int aiY, TESWorldSpace* apWorldSpace);
    TESObjectCELL* SelectCell(NiPoint3& arLoc, bool* apbCreated, TESWorldSpace* apWorldSpace);
};

static inline int FastFloorInt(float afVal)
{
    float fVal = static_cast<float>(static_cast<int>(afVal));
    return static_cast<int>((afVal - fVal >= 0.0f) ? fVal : (fVal - 1.0f));
}

// src: PC_PDB_2019 0x140114ad0
TESObjectCELL* TESDataHandler::SelectCell(NiPoint3& arLoc, bool* apbCreated, TESWorldSpace* apWorldSpace)
{
    TESWorldSpace* pWS = apWorldSpace ? apWorldSpace : DAT_145aa4288->GetWorldSpace();

    if (apbCreated)
        *apbCreated = false;

    short sX = static_cast<short>(FastFloorInt(arLoc.x) >> 12);
    short sY = static_cast<short>(FastFloorInt(arLoc.y) >> 12);
    int iY = sY;
    int iX = sX;

    if (pWS)
    {
        unsigned int uiKey = (static_cast<unsigned int>(iX) << 16) | static_cast<unsigned short>(iY);
        TESObjectCELL* pCell = pWS->GetCellFromKey(uiKey);
        if (pCell)
            return pCell;

        if (!DAT_146a8c6f9)
        {
            pCell = NewCell("", iX, iY, pWS);
            if (pCell)
                return pCell;
        }
    }

    arLoc.z = 0.0f;
    arLoc.x = static_cast<float>(iX << 12);
    arLoc.y = static_cast<float>(iY << 12);
    TESObjectCELL* pCell = NewCell("", iX, iY, pWS);
    if (apbCreated)
        *apbCreated = true;
    return pCell;
}
}   // namespace f4m_140114ad0

// @f4 0x140114c40
namespace f4m_140114c40 {
class TESWorldSpace;
class TESObjectCELL;
class TESBoundObject;
class ExtraDataList;
class TESObjectLAND;
class NavMeshArray;
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
namespace BGSWaterCollisionManager { class AutoWater; class BGSWaterUpdateI; }

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer { public: T* pPtr; };
template <class T>
class NiPointer { public: T* m_pObject; };

template <class T> struct BSTScatterTableTraits {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};
template <class T> struct BSTHashMapTraits {};
template <class T> struct BSTScatterTableEntry;

template <class T>
struct BSTScatterTableKernel : BSTScatterTableTraits<T>, BSTScatterTableDefaultHashPolicy<T> {
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry<T>* pTerminator;
};

template <class T>
struct BSTScatterTableBase : BSTScatterTableKernel<T> {
    BSTScatterTableHeapAllocator<T> allocator;
    BSTScatterTableEntry<T>* pTable;
};

template <class T>
struct BSTSet : BSTHashMapTraits<T>, BSTScatterTableBase<T> {};

class TESForm
{
public:
    // Unknown virtuals keep their offsets in the primary table.
    virtual ~TESForm();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void UnknownVirtual030();
    virtual void UnknownVirtual038();
    virtual void UnknownVirtual040();
    virtual void UnknownVirtual048();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A8();
    virtual void UnknownVirtual0B0();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void UnknownVirtual0D0();
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void SetAltered(bool abAltered);

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
};

class BGSLocalizedString { public: const char* pData; };

class TESFullName
{
public:
    virtual ~TESFullName();
    BGSLocalizedString cFullName;
};

class TESObjectREFR;

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    TESWorldSpace* GetWorldSpace() const { return (sCellFlags & 1) ? 0 : pWorldSpace; }
    void AddReference(TESObjectREFR* apRef, bool abFlag);

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList> spExtraList;
    void* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR> > ReferencesA;
    BSTSmartPointer<BGSWaterCollisionManager::AutoWater> spAutoWater;
    BSTSet<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI> > WaterSet;
    BSSpinLock kSpinLock;
    TESWorldSpace* pWorldSpace;
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
};

class BSHandleRefObject : public NiRefObject {};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

template <class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };
template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    bool bNotifying;
};
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };

struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};


extern const char DAT_142c4bb83[];                 // empty string
extern TESBoundObject* DAT_1459d6ee8;              // a base object (meaning unknown)
extern TESBoundObject* DAT_1459d6f38;              // a base object (meaning unknown)
extern __declspec(thread) bool DAT_146a8c6f9;      // thread flag at TLS offset 0x6f9 (meaning unknown)

class TESDataHandler
{
public:
    TESObjectCELL* NewCell(const char* apName, int aiX, int aiY, TESWorldSpace* apWorldSpace);

    // Same unit as the target; the game copy is 0x140113480.
    TESObjectCELL* GetCellFromCellCoord(int aiX, int aiY, TESWorldSpace* apWorldSpace, bool abCreate)
    {
        TESObjectCELL* pCell = 0;
        if (apWorldSpace) {
            TESObjectCELL* pFound = apWorldSpace->GetCellFromKey((aiX << 16) | (aiY & 0xFFFF));
            if (pFound)
                pCell = pFound;
            else if (!DAT_146a8c6f9 && abCreate)
                pCell = NewCell(DAT_142c4bb83, aiX, aiY, apWorldSpace);
        }
        return pCell;
    }

    // Same unit as the target; the game copy is 0x140113420.
    TESObjectCELL* GetCellFromWorldCoord(float afX, float afY, TESWorldSpace* apWorldSpace, bool abCreate)
    {
        float fFloorX = (float)(int)afX;
        int iCellX = (int)(afX - fFloorX >= 0.0f ? fFloorX : fFloorX - 1.0f) >> 12;
        float fFloorY = (float)(int)afY;
        int iCellY = (int)(afY - fFloorY >= 0.0f ? fFloorY : fFloorY - 1.0f) >> 12;
        return GetCellFromCellCoord(iCellX, iCellY, apWorldSpace, abCreate);
    }

    bool AssignToCell(TESObjectCELL* apCell, TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x140114c40
bool TESDataHandler::AssignToCell(TESObjectCELL* apCell, TESObjectREFR* apRef)
{
    if (!apCell || !apRef)
        return false;

    float fX = apRef->data.Location.x;
    float fY = apRef->data.Location.y;
    if (apCell != GetCellFromWorldCoord(fX, fY, apCell->GetWorldSpace(), true))
        return false;

    bool bAltered = (apCell->iFormFlags >> 1) & 1;
    apCell->AddReference(apRef, false);
    if (apRef->data.pObjectReference == DAT_1459d6ee8 || apRef->data.pObjectReference == DAT_1459d6f38)
        apCell->SetAltered(bAltered);
    return true;
}
}   // namespace f4m_140114c40

// @f4 0x140114dd0
namespace f4m_140114dd0 {
// addr: 0x140114dd0
// src: public PC_PDB_2019 0x140114dd0 TESDataHandler::PlaceInExterior

class NiPoint3_140114dd0
{
public:
    NiPoint3_140114dd0() {}
    NiPoint3_140114dd0(const NiPoint3_140114dd0& other) { x = other.x; y = other.y; z = other.z; }
    float x, y, z;
};

class TESObjectCELL_140114dd0;
class TESWorldSpace_140114dd0;

class TESObjectREFR_140114dd0
{
public:
    char pad00[0xd0];
    NiPoint3_140114dd0 location;      // 0xd0
};

class TESDataHandler_140114dd0;

extern __declspec(noalias) TESObjectCELL_140114dd0* FUN_140114ad0(TESDataHandler_140114dd0* handler, NiPoint3_140114dd0 akPosition, bool* abCellCreated, TESWorldSpace_140114dd0* apWorldSpace);
extern bool FUN_140114c40(TESDataHandler_140114dd0* handler, TESObjectCELL_140114dd0* apCell, TESObjectREFR_140114dd0* apRef);

class TESDataHandler_140114dd0
{
public:
    bool FUN_140114dd0(TESObjectREFR_140114dd0* apRef, TESWorldSpace_140114dd0* apWorldSpace);
};

bool TESDataHandler_140114dd0::FUN_140114dd0(TESObjectREFR_140114dd0* apRef, TESWorldSpace_140114dd0* apWorldSpace)
{
    if (!apRef)
        return false;
    bool bcellCreated;
    TESObjectCELL_140114dd0* cell = FUN_140114ad0(this, apRef->location, &bcellCreated, apWorldSpace);
    return FUN_140114c40(this, cell, apRef);
}
}   // namespace f4m_140114dd0
