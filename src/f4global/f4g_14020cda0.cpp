#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "Workshop_ContextData.h"
#include "Workshop_ExtraData.h"
#include "Workshop_PlacementItemData.h"
#include "Workshop_WorkshopMenuNode.h"
#include <intrin.h>

class Actor;
class ActorValueInfo;
class BGSKeyword;
class BGSLocation;
class BGSLocationRefType;
class BGSNavmeshableObject;
class BGSSoundDescriptorForm;
class DynamicNavmesh;
class NavMeshObstacleManager;
class TESBoundObject;
class TESObjectCELL;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

template <class T> class NiPointer {
  public:
    NiPointer() : m_pObject(0) {}
    explicit NiPointer(T &arObject) : m_pObject(&arObject) { arObject.IncRefCount(); }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *object) {
        if (m_pObject != object) {
            T *pold = m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
    T *m_pObject;
};

#include "ActorValue.h"
#include "NiTransform.h"

class BGSConstructibleObject {
  public:
    unsigned char pad_0000[0x50];
    void *pRequiredItems;
};

class NavMesh {
  public:
    virtual ~NavMesh();
    unsigned char pad_0008[0x28];
    volatile long uiRefCount;
};
template <class T, template <class> class RefManager> class BSTSmartPointer {
  public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        T *object = pPtr;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }
    T *pPtr;
};
typedef BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> NavMeshPtr;

namespace BSNavmeshMath {
struct OrientedBoundingBox {
    NiTransform Transform;
    NiPoint3 Min;
    NiPoint3 Max;
};
}

// The two bound queries return points by value through virtual slots 147 and 148.
// TESObjectREFR inherits the first 74 slots.
class RefrBounds : public TESObjectREFR {
  public:
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
};
struct BoundObjectMethods {
    void *beforeName[58];
    const char *(*GetName)(TESBoundObject *);
};

class BaseExtraList {
  public:
    void *pHead;
    void *pTail;
    void *pFlags;
};
extern void FUN_141b10930(BSReadWriteLock *self);
extern void FUN_141b10bf0(BSReadWriteLock *self);
extern BSExtraData *FUN_140080680(BaseExtraList const *self, unsigned char acType);
class BSAutoReadLock {
  public:
    explicit BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) { FUN_141b10930(pLock); }
    ~BSAutoReadLock() {
        if (pLock)
            FUN_141b10bf0(pLock);
    }
    BSReadWriteLock *pLock;
};
class ExtraDataList {
  public:
    __forceinline BSExtraData *GetByType(unsigned char aType) {
        BSAutoReadLock lock(ExtraRWLock);
        return FUN_140080680(&ExtraData, aType);
    }
    void *pRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

template <class T, class V> struct BSTTuple {
    T first;
    V second;
};
typedef BSTTuple<TESBoundObject *, unsigned int> UsedItem;
// The same scrap array passes to both recipe calls. The loop visits object and count pairs.
class UsedItemArray : public BSTArray<UsedItem, BSScrapArrayAllocator> {
  public:
    struct IteratorBase {
        ~IteratorBase() {}
    };
    struct Iterator : IteratorBase {
        Iterator(UsedItem *apItem) : pItem(apItem) {}
        UsedItem &operator*() const { return *pItem; }
        bool operator!=(const Iterator &arOther) const { return pItem != arOther.pItem; }
        void operator++() { ++pItem; }
        UsedItem *pItem;
    };
    ~UsedItemArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    Iterator begin() { return !size ? 0 : static_cast<UsedItem *>(data); }
    Iterator end() { return !size ? 0 : static_cast<UsedItem *>(data) + size; }
};

extern ObjectRefHandle DAT_1438cce04;
extern ObjectRefHandle DAT_1458df96c;
extern ObjectRefHandle DAT_1458dfdbc;
extern ObjectRefHandle DAT_1458dfdac;
extern ObjectRefHandle DAT_1458dfdb4;
extern ObjectRefHandle DAT_1458dfdb8;
extern ObjectRefHandle DAT_1458dfda8;
extern ObjectRefHandle DAT_1458dfe3c;
extern unsigned int DAT_1458df5fc;
extern unsigned int DAT_1458df5f4;
extern unsigned int DAT_1458df600;
extern unsigned short DAT_1458df5dc;
extern bool DAT_1458df5ef;
extern bool DAT_1458df5f1;
extern bool DAT_1458df615;
extern bool DAT_1458dff16;
extern bool DAT_1458dff1c;
extern bool DAT_1436dba81;
extern bool DAT_1436dbf78;
extern bool DAT_1436dc1e8;
extern const char *DAT_1436dc0e0;
extern BGSKeyword *DAT_1458dff40;
extern BGSSoundDescriptorForm *DAT_1458df9c8;
extern BGSSoundDescriptorForm *DAT_1458dfa00;
extern BGSSoundDescriptorForm *DAT_1458e0410;
extern DynamicNavmesh *DAT_1458e0ae8;
extern NavMeshObstacleManager *DAT_1458d0af8;
extern Workshop::PlacementItemData DAT_1458dfe60;

struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ab60
bool FUN_14000ab60(ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
            spSmartPointerOut = nullptr;
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

extern bool FUN_1403f4070(TESObjectREFR const *self);
extern void FUN_1401e82a0(bool abClearTargets);
extern void FUN_140208b30(TESObjectCELL *apCell);
extern void FUN_140203ec0(BGSSoundDescriptorForm const *apSoundForm, NiPoint3 const &arLocation);
extern bool FUN_1401f2f60(TESObjectREFR &arRefr);
extern void FUN_1402013c0(bool abEnable, const Workshop::ContextData &arContext);
extern bool FUN_1401fbf00(TESObjectREFR const *apRefr);
extern bool FUN_140208cc0(TESObjectREFR const *apRefr);
extern bool FUN_1401f7e50(Workshop::ExtraData *self, TESObjectREFR const &arRefr);
extern Workshop::WorkshopMenuNode *FUN_1401f8cd0(unsigned int auiRow, unsigned int &auiColumn);
extern bool FUN_140ea3ba0();
extern bool FUN_1401f3c00();
extern bool FUN_1402e8400(BGSConstructibleObject const *self, TESObjectREFR &arRef, UsedItemArray *apOutItemA,
                          bool aRepairing);
extern void FUN_140204d90(TESObjectREFR &arBuiltItem);
extern void FUN_1402050f0(TESObjectREFR &arObject);
extern void FUN_1401fc400(BGSConstructibleObject &arObject);
// The recipe supplies its required items as an opaque array pointer.
extern void FUN_140b25af0(void *apRequiredItems, UsedItemArray &aUseItems,
                          TESObjectREFR &arRefToReceiveComponents, bool aRepairing);
extern int FUN_1400431d0(char *apDest, unsigned __int64 auiSize, char const *apFormat, ...);
extern void FUN_140ae1e90(char const *apcMessageA, char const *apcSoundA, bool abThrottle, bool abWarning);
extern void FUN_140206fa0(TESBoundObject *apObj, unsigned int auiCount);
extern void FUN_1401f5900();
extern bool FUN_1401f2e00(TESObjectREFR const &arRefr);
extern void FUN_140481020(TESObjectREFR *self, TESObjectREFR *apRef, BGSKeyword *apKeyword);
extern BGSLocationRefType *FUN_140480c40(TESObjectREFR const *self);
extern BGSLocation *FUN_14040eff0(TESObjectREFR const *self);
extern void FUN_140380450(BGSLocation *self, TESObjectREFR *apRef, BGSLocationRefType *apLRT);
extern bool FUN_140200b50(const Workshop::ContextData *apContext, TESObjectREFR &arSpline,
                          TESObjectREFR &arEndpoint0, unsigned int aLinkType0, TESObjectREFR &arEndpoint1,
                          unsigned int aLinkType1);
extern void FUN_140200e50(TESObjectREFR &arEndpoint0, unsigned int aLinkType0, TESObjectREFR &arEndpoint1,
                          unsigned int aLinkType1, TESObjectREFR &arSpline);
extern void FUN_1401fb390(TESObjectREFR &arRef);
extern void FUN_14020d990(TESObjectREFR &arFurniture, bool aUsed);
extern void FUN_14020fb20(TESObjectREFR &arChild, ObjectRefHandle &arParent, bool aIgnoreSnapPoints);
extern void FUN_140218740(const Workshop::ContextData &arContext, TESObjectREFR &arItem,
                          const Workshop::PlacementItemData &arItemData);
extern BGSNavmeshableObject *FUN_1402f7880(TESBoundObject *apBoundObject);
extern void FUN_1402f78f0(BGSNavmeshableObject const *self, NavMeshPtr &arspOutNavmesh);
extern void FUN_140408850(TESObjectREFR const *self, NiTransform &arOutTransform);
extern unsigned char FUN_1401f3100(TESObjectREFR *const apRef);
extern void FUN_1424d6c20(DynamicNavmesh *self, TESObjectREFR const *const apRef, NavMeshPtr &arspNavmesh,
                          const BSNavmeshMath::OrientedBoundingBox &arBounds, unsigned char aLayer);
extern void FUN_14020ecf0(const Workshop::ContextData &arContext, TESObjectREFR &arWorkshop);
extern void FUN_1401f6890(Workshop::ExtraData *self, TESObjectREFR &arRefr);
extern void FUN_1401f6e20(Workshop::ExtraData *self, TESObjectREFR &arRefr0, TESObjectREFR &arRefr1,
                          TESObjectREFR *apConnectionRefr);
extern void FUN_140201b10(TESObjectREFR &arItem, Workshop::ExtraData &arExtra);
extern void FUN_140204610(TESObjectREFR &arReference);
extern bool FUN_140201250(TESObjectREFR const &arRefr);
extern bool FUN_140201210(TESObjectREFR const &arRefr);
extern ActorValue &FUN_14006b1f0();
extern PowerUtils::PowerGrid *FUN_1401f7950(Workshop::ExtraData *self, TESObjectREFR &arRefr);
extern void FUN_1401f6170(TESObjectREFR const &arWorkshop);
extern void FUN_1401f5d40(TESObjectREFR &arWorkshop);
extern void FUN_1407571c0(NavMeshObstacleManager *self, TESObjectREFR *apRef);
extern void FUN_140241160(Workshop::PlacementItemData *self);

namespace Workshop {
struct ItemPlacedEvent {
    ItemPlacedEvent(TESObjectREFR &arWorkshop, TESObjectREFR &arItem) : spWorkshop(arWorkshop), spItem(arItem) {}
    NiPointer<TESObjectREFR> spWorkshop;
    NiPointer<TESObjectREFR> spItem;
};
}
extern BSTEventSource<Workshop::ItemPlacedEvent> &FUN_14022a0c0();
extern void FUN_1402463c0(BSTEventSource<Workshop::ItemPlacedEvent> *self,
                          const Workshop::ItemPlacedEvent &arEvent);

static __forceinline void LinkToWorkshop(TESObjectREFR *apRef, TESObjectREFR *apWorkshop) {
    FUN_140481020(apRef, apWorkshop, DAT_1458dff40);
    BGSLocationRefType *pLRT = FUN_140480c40(apRef);
    if (pLRT)
        FUN_140380450(FUN_14040eff0(apWorkshop), apRef, pLRT);
}

static __forceinline void SetWireConnection(ObjectRefHandle ahRef, unsigned int auiLinkType) {
    DAT_1458df5f4 = auiLinkType;
    DAT_1458dfdac = ahRef;
    DAT_1458df600 = auiLinkType;
    DAT_1458dfdb8 = ahRef;
}

namespace Workshop {
// src: PC_PDB_2019 0x14020cda0
bool PlaceCurrentReference(const ContextData &arContext) {
    bool bplaced = false;
    NiPointer<TESObjectREFR> spcurrentItem;
    FUN_14000ab60(DAT_1458df96c, spcurrentItem);
    NiPointer<TESObjectREFR> spworkshop;
    FUN_14000ab60(DAT_1458dfdbc, spworkshop);
    if (spcurrentItem && spworkshop) {
        const bool bisSpline = FUN_1403f4070(spcurrentItem);
        if (bisSpline && DAT_1458dfdac == DAT_1438cce04) {
            NiPointer<TESObjectREFR> spforegroundConnection;
            FUN_14000ab60(DAT_1458dfdb4, spforegroundConnection);
            if (spforegroundConnection) {
                SetWireConnection(DAT_1458dfdb4, DAT_1458df5fc);
                FUN_1401e82a0(true);
                FUN_140208b30(spcurrentItem->pParentCell);
                FUN_140203ec0(DAT_1458df9c8,
                              *reinterpret_cast<const NiPoint3 *>(&spforegroundConnection->data.Location));
                if (FUN_1401f2f60(*spforegroundConnection))
                    FUN_1402013c0(true, arContext);
                bplaced = true;
            }
        } else {
            NiPointer<TESObjectREFR> spwireConnectEnd;
            FUN_14000ab60(DAT_1458dfdb8, spwireConnectEnd);
            NiPointer<TESObjectREFR> spwireConnectStart;
            FUN_14000ab60(DAT_1458dfdb4, spwireConnectStart);
            bool bvalid;
            if (bisSpline)
                bvalid = FUN_1401fbf00(spcurrentItem);
            else
                bvalid = DAT_1458df5ef == true && FUN_140208cc0(spcurrentItem);
            Workshop::ExtraData *pextra =
                static_cast<Workshop::ExtraData *>(spworkshop->spExtraList.pPtr->GetByType(0xbf));
            const bool busedDeleted =
                (!bisSpline && bvalid && pextra) ? FUN_1401f7e50(pextra, *spcurrentItem) : false;
            ObjectRefHandle hShared = DAT_1458dfe3c;
            NiPointer<TESObjectREFR> spworkshopsharedcont;
            FUN_14000ac90(hShared, spworkshopsharedcont);
            UsedItemArray useditemsA;
            unsigned int uicolumn = 0;
            Workshop::WorkshopMenuNode *pnode = bisSpline ? 0 : FUN_1401f8cd0(DAT_1458df5dc, uicolumn);
            BGSConstructibleObject *precipe = (pnode && !DAT_1436dba81) ? pnode->pRecipe : 0;
            // Evaluate the build checks even when placing a spline.
            const bool bfree = (FUN_140ea3ba0() || FUN_1401f3c00()) | bisSpline;
            if (bvalid && (busedDeleted || DAT_1436dba81 || bfree ||
                           (spworkshopsharedcont && precipe &&
                            FUN_1402e8400(precipe, *spworkshopsharedcont, &useditemsA, false)))) {
                bplaced = true;
                FUN_140204d90(*spcurrentItem);
                if (!DAT_1436dba81)
                    FUN_1402050f0(*spcurrentItem);
                DAT_1458df615 = !bisSpline;
                if (!DAT_1436dba81 && !DAT_1436dbf78 && !busedDeleted && !bfree && precipe) {
                    FUN_1401fc400(*precipe);
                    FUN_140b25af0(precipe->pRequiredItems, useditemsA, *spworkshop, false);
                    for (const auto &item : useditemsA) {
                        const char *pcmessage;
                        if (DAT_1436dc1e8 && (pcmessage = DAT_1436dc0e0) != 0 && *pcmessage) {
                            char acBuffer[0x104];
                            FUN_1400431d0(
                                acBuffer, sizeof(acBuffer), "%s %s %u", pcmessage,
                                (*reinterpret_cast<BoundObjectMethods **>(item.first))->GetName(item.first),
                                item.second);
                            FUN_140ae1e90(acBuffer, 0, true, true);
                        }
                        FUN_140206fa0(item.first, item.second);
                    }
                    FUN_1401f5900();
                }
                if (!FUN_1401f2e00(*spcurrentItem))
                    LinkToWorkshop(spcurrentItem, spworkshop);
                if (spwireConnectStart && !FUN_1401f2e00(*spwireConnectStart) && spwireConnectStart != spworkshop)
                    LinkToWorkshop(spwireConnectStart, spworkshop);
                if (spwireConnectEnd && !FUN_1401f2e00(*spwireConnectEnd) && spwireConnectEnd != spworkshop)
                    LinkToWorkshop(spwireConnectEnd, spworkshop);
                if (bisSpline) {
                    FUN_1402013c0(false, arContext);
                    FUN_140200b50(&arContext, *spcurrentItem, *spwireConnectEnd, DAT_1458df600,
                                  *spwireConnectStart, DAT_1458df5fc);
                    FUN_140203ec0(DAT_1458dfa00,
                                  *reinterpret_cast<const NiPoint3 *>(&spwireConnectStart->data.Location));
                    FUN_140200e50(*spwireConnectStart, DAT_1458df5fc, *spwireConnectEnd, DAT_1458df600,
                                  *spcurrentItem);
                    SetWireConnection(DAT_1438cce04, 0);
                }
                FUN_1401fb390(*spcurrentItem);
                FUN_14020d990(*spcurrentItem, false);
                if (!DAT_1436dba81)
                    FUN_14020fb20(*spcurrentItem, DAT_1458dfda8, DAT_1458dff16 || DAT_1458dff1c);
                FUN_140218740(arContext, *spcurrentItem, DAT_1458dfe60);
                Actor *pactor =
                    spcurrentItem->cFormType == 0x41 ? reinterpret_cast<Actor *>(spcurrentItem.m_pObject) : 0;
                if (!pactor) {
                    NavMeshPtr spnewNavmesh;
                    TESBoundObject *pbase = spcurrentItem->data.pObjectReference;
                    BGSNavmeshableObject *pnavmeshable = pbase ? FUN_1402f7880(pbase) : 0;
                    if (pnavmeshable)
                        FUN_1402f78f0(pnavmeshable, spnewNavmesh);
                    NiTransform parentXF;
                    parentXF.m_fScale = 1.0f;
                    FUN_140408850(spcurrentItem, parentXF);
                    BSNavmeshMath::OrientedBoundingBox obb;
                    for (unsigned row = 0; row < 3; ++row) {
                        const NiPoint4::NiPoint4Struct &src = parentXF.m_Rotate.m_pEntry[row].v;
                        NiPoint4::NiPoint4Struct &dest = obb.Transform.m_Rotate.m_pEntry[row].v;
                        dest.x = src.x;
                        dest.y = src.y;
                        dest.z = src.z;
                        dest.w = src.w;
                    }
                    obb.Transform.m_Translate.x = parentXF.m_Translate.x;
                    obb.Transform.m_Translate.y = parentXF.m_Translate.y;
                    obb.Transform.m_Translate.z = parentXF.m_Translate.z;
                    obb.Transform.m_fScale = parentXF.m_fScale;
                    obb.Min = static_cast<RefrBounds *>(spcurrentItem.m_pObject)->GetBoundMin();
                    obb.Max = static_cast<RefrBounds *>(spcurrentItem.m_pObject)->GetBoundMax();
                    DynamicNavmesh *pdynamicNavmesh = DAT_1458e0ae8;
                    FUN_1424d6c20(pdynamicNavmesh, spcurrentItem, spnewNavmesh, obb,
                                  FUN_1401f3100(spcurrentItem));
                }
                FUN_14020ecf0(arContext, *spworkshop);
                DAT_1458df5f1 = false;
                bool bconnected = false;
                if (pextra) {
                    FUN_1401f6890(pextra, *spcurrentItem);
                    if (bisSpline && spwireConnectEnd && spwireConnectStart) {
                        FUN_1401f6e20(pextra, *spwireConnectStart, *spwireConnectEnd, spcurrentItem);
                        FUN_140201b10(*spwireConnectEnd, *pextra);
                        FUN_140201b10(*spwireConnectStart, *pextra);
                        bconnected = true;
                    }
                    FUN_140204610(*spcurrentItem);
                }
                if (bconnected || FUN_140201250(*spcurrentItem) || FUN_140201210(*spcurrentItem)) {
                    FUN_1401f6170(*spworkshop);
                    FUN_1401f5d40(*spworkshop);
                } else {
                    ActorValueInfo *ppowerRequired = FUN_14006b1f0().pPOWER_REQUIRED;
                    if (spcurrentItem->GetBaseActorValue(*ppowerRequired) > 0.0f &&
                        !FUN_1401f7950(pextra, *spcurrentItem))
                        pextra->OffGridItems = true;
                }
                if (spcurrentItem->GetObstacle())
                    FUN_1407571c0(DAT_1458d0af8, spcurrentItem);
                {
                    Workshop::ItemPlacedEvent event(*spworkshop, *spcurrentItem);
                    FUN_1402463c0(&FUN_14022a0c0(), event);
                }
                FUN_140241160(&DAT_1458dfe60);
                DAT_1458df96c = DAT_1438cce04;
            } else {
                bplaced = false;
            }
        }
        if (!bplaced)
            FUN_140203ec0(DAT_1458e0410, arContext.LookPos);
    }
    return bplaced;
}
}
