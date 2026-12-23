// src/f4staging/f4blk_140ce0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "CHUNK_ID.h"
#include "ENUM_FORM_ID.h"
#include "TESFileContainer.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140ce0020
namespace f4m_140ce0020 {
class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSSaveLoadChangesMap;
class BGSPreviewTransform;
class BGSSoundTagComponent;
class BSFixedString;
struct FORM;
struct FORM_GROUP;
class TBO_InstanceData;
class TESBoundObject;
class TESDataHandler;
class TESFile;
class TESObjectCELL;
class TESObjectREFR;

namespace BGSMod {
    namespace Template {
        class Items;
    }
}

template <class T0, class T1>
struct BSTDefaultScatterTable;
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;

// Temporary local TESForm declaration with non-const IsReference() before IsReference() const
// (VC2012 reverses overloaded virtual slots in the vftable; TESForm.h L85-86 currently emits +0x190).
class TESForm : public BaseFormComponent {
public:
    virtual ~TESForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* apFile);
    virtual bool LoadPartial(TESFile* apFile);
    virtual bool LoadEdit(TESFile* apFile);
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool CheckSaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual bool CheckSaveGameFolded(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void Revert(BGSLoadFormBuffer* apBuffer);
    virtual void InitItemImpl();
    virtual TESFile* GetRevertFile() const;
    virtual TESFile* GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char* apDest, unsigned int auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const TBO_InstanceData* apInstanceData) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool abVal);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool abDeleted);
    virtual void SetAltered(bool abAltered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile* apFile);
    virtual void SavePreviewTransform(CHUNK_ID aChunkID);
    virtual void LoadPreviewTransform(TESFile* apFile);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual TESObjectREFR* IsReference();
    virtual const TESObjectREFR* IsReference() const;
    virtual unsigned int GetRefCount() const;
    virtual const char* GetTextForParsedSubTag(const BSFixedString& aSubTag) const;
    virtual void Copy(TESForm* apCopy);
    virtual bool BelongsInGroup(FORM* apForm, bool abAllowParentGroups, bool abCurrentOnly);
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char* GetFormEditorID() const;
    virtual bool SetFormEditorID(const char* apEditorID);
    virtual bool IsParentFormTree();
    virtual bool IsParentFormTreeFolded();
    virtual bool IsFormTypeChild(unsigned char acFormType);
    virtual bool LoopingActivate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef);
    virtual bool Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject* apObjectToGet, int aiCount);
    virtual void SetFormID(unsigned int aiID, bool abUpdateFile);
    virtual const char* GetObjectTypeName() const;
    virtual bool QAvailableInGame() const;
    virtual BGSMod::Template::Items* GetObjectTemplate();
    virtual BGSPreviewTransform* GetPreviewTransform();
    virtual BGSSoundTagComponent* GetSoundTagComponent();
    virtual unsigned int GetFilledSlots() const;
    virtual float GetDesirability(TBO_InstanceData* apInstanceData, const TESForm* apForm) const;
    virtual float GetDesirabilityFolded(TBO_InstanceData* apInstanceData, const TESForm* apForm) const;

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESBoundObject : public TESForm {
};

class BGSChangeFlags {
public:
    int iFlags;
};

struct FORM_ENUM_STRING {
    const char* pFormString;
    unsigned int eFormID;
    unsigned int uiUNK;
    unsigned __int64 uiNameHash;
};

extern TESForm* DAT_145aa4388;
extern TESDataHandler* DAT_1458cf080;
extern const FORM_ENUM_STRING DAT_1436d67d8[];

void SaveGameWarning(const char* apFmt, ...);
// TESObjectREFR::GetPersistFlagValue (unbound in f4decomp_symbols.json)
bool FUN_1403f4da0(TESObjectREFR* apRef);

class TESDataHandler {
public:
    bool IsFormIDCreated(unsigned int auiFormID);
};

class BSHandleRefObject : public NiRefObject {
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;

namespace BGSInventoryListEvent {
    class Event;
}

namespace ActorValueEvents {
    class ActorValueChangedEvent;
}

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder() {}
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase() {}
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner() {}
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

template <class T>
class BSTEventSource {
public:
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> kSinks;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> kPendingRegisters;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> kPendingUnregisters;
    BSSpinLock kLock;
    bool bNotifying;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    bool MoveToEditorLocation(TESForm* apForm, bool abFlag);
    const char* GetBaseFullName() const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

class Actor : public TESObjectREFR {
};

class BGSSaveLoadGame {
public:
    void DeleteForm(TESForm* apForm);

protected:
    void QueueInitPackageLocations(Actor* apActor);
    bool HandleUnrevertibleChanges(TESForm*& arpForm, BGSChangeFlags aiUnrevertibleChanges, bool abRevertOnly);
};

// src: PC_PDB_2019 0x140ce0020
bool BGSSaveLoadGame::HandleUnrevertibleChanges(TESForm*& arpForm, BGSChangeFlags aiUnrevertibleChanges, bool abRevertOnly) {
    if (arpForm == DAT_145aa4388) {
        return true;
    }

    TESObjectREFR* pRef = arpForm->IsReference();
    if (pRef && (aiUnrevertibleChanges.iFlags & 0xE) != 0) {
        if (DAT_1458cf080->IsFormIDCreated(arpForm->iFormID) || pRef->MoveToEditorLocation(NULL, false)) {
            aiUnrevertibleChanges.iFlags &= 0xFFFFFFF1;
            Actor* pActor = (pRef->cFormType == 0x41) ? static_cast<Actor*>(pRef) : NULL;
            if (aiUnrevertibleChanges.iFlags == 0 && pActor) {
                QueueInitPackageLocations(pActor);
            }
        } else if (abRevertOnly && !FUN_1403f4da0(pRef)) {
            DeleteForm(pRef);
            arpForm = NULL;
        } else {
            const char* pName = pRef->GetFormEditorIDLength() ? pRef->GetFormEditorID() : pRef->GetBaseFullName();
            SaveGameWarning(
                "Reference %s %08X with type %s and with changes %08X could not revert its changed location",
                pName,
                pRef->iFormID,
                DAT_1436d67d8[pRef->data.pObjectReference->cFormType].pFormString,
                aiUnrevertibleChanges.iFlags
            );
        }
    }

    if (aiUnrevertibleChanges.iFlags == 0) {
        return true;
    }
    return false;
}
}   // namespace f4m_140ce0020

// @f4 0x140ce0180
namespace f4m_140ce0180 {
// addr: 0x140ce0180
// src: PC_PDB_2019 0x140ce0180
// src: public symbol name, PC_PDB_2019 0x140ce0180
// BGSSaveLoadGame::QueueInitPackageLocations

class Actor_140ce0180;
class ActorValueInfo_140ce0180;

// BSPointerHandle<Actor>: a single 32-bit slot; the manager fills it in place.
struct BSPointerHandle_140ce0180
{
    unsigned int uiData;
};

// BSTScatterTableEntry<uint, BSPointerHandle<Actor>>
struct BSScatterTableEntry_140ce0180
{
    unsigned int uiKey;
    unsigned int uiValue;
    BSScatterTableEntry_140ce0180* pNext;
};

// ActorValueOwner
class ActorValueOwner_140ce0180
{
public:
    virtual float GetActorValueByIndex(unsigned int auiIndex) const;
    virtual float GetActorValue(ActorValueInfo_140ce0180* apInfo) const;
};

// TESActorBase, up to its actor value owner sub-object.
class TESActorBase_140ce0180
{
public:
    unsigned char auc00[0x130];
    ActorValueOwner_140ce0180 avOwner;       // 0x130
};

// Actor
class Actor_140ce0180
{
public:
    unsigned char auc00[0x14];
    unsigned int uiFormID;         // 0x14
    unsigned char auc18[0x10];
    unsigned int uiRefFlags;       // 0x28
};

// ActorValue
class ActorValue_140ce0180
{
public:
    unsigned char auc00[0xd8];
    ActorValueInfo_140ce0180* pValueInfo;    // 0xd8
};

// BSTHashMap<uint, BSPointerHandle<Actor>>
class BGSSaveLoadActorHandleMap_140ce0180
{
public:
    unsigned char auc00[0x20];
    BSScatterTableEntry_140ce0180* pEntries; // 0x20
};

// BGSSaveLoadGame
class BGSSaveLoadGame_140ce0180
{
public:
    unsigned char auc00[0xa0];
    BGSSaveLoadActorHandleMap_140ce0180 QueuedInitPackageLocationsActorMap;  // 0xa0

    // QueueInitPackageLocations
    void FUN_140ce0180(Actor_140ce0180* apActor);
};

// BSTScatterTableKernel::NoOpPreviousValueFunctor
struct NoOpPreviousValueFunctor_140ce0180
{
};

extern BSPointerHandle_140ce0180 DAT_1438cce04;

// Actor::GetActorBase
TESActorBase_140ce0180* FUN_140d702a0(Actor_140ce0180* apActor);
// BSTSingletonImplicit<ActorValue>::QInstance
ActorValue_140ce0180* FUN_14006b1f0();
// BSPointerHandleManagerInterface<Actor>::CreateHandle
void FUN_1400229c0(BSPointerHandle_140ce0180* apResult, Actor_140ce0180* apActor);
// BSCRC32::GenerateCRC
void FUN_141b107a0(unsigned int& auiCRC, unsigned int auiValue, unsigned int auiSeed);
// BSTScatterTableKernel::SetAt
bool FUN_140ce1aa0(BGSSaveLoadActorHandleMap_140ce0180* apMap, BSScatterTableEntry_140ce0180* apEntries,
                   unsigned int auiHash, const unsigned int& auiKey,
                   const BSPointerHandle_140ce0180& arValue, NoOpPreviousValueFunctor_140ce0180& arFunctor);
// BSTScatterTableBase::Rehash
void FUN_140ce3930(BGSSaveLoadActorHandleMap_140ce0180* apMap);

// BSTScatterTableDefaultHashPolicy<uint>
inline unsigned int HashKey_140ce0180(unsigned int auiKey)
{
    unsigned int uiCRC;
    FUN_141b107a0(uiCRC, auiKey, 0);
    return uiCRC;
}

// ActorValueOwner::GetActorValue, forwarded
inline float GetOwnerValue_140ce0180(ActorValueInfo_140ce0180* apInfo, const ActorValueOwner_140ce0180& arOwner)
{
    return arOwner.GetActorValue(apInfo);
}

// BSTScatterTable::Insert
inline void Insert_140ce0180(BGSSaveLoadActorHandleMap_140ce0180* apMap, unsigned int auiValue, const unsigned int& arKey, const BSPointerHandle_140ce0180& arValue)
{
    unsigned int uiHash = HashKey_140ce0180(auiValue);
    NoOpPreviousValueFunctor_140ce0180 functor;
    while (!FUN_140ce1aa0(apMap, apMap->pEntries, uiHash, arKey, arValue, functor))
    {
        FUN_140ce3930(apMap);
    }
}

void BGSSaveLoadGame_140ce0180::FUN_140ce0180(Actor_140ce0180* apActor)
{
    if (GetOwnerValue_140ce0180(FUN_14006b1f0()->pValueInfo, FUN_140d702a0(apActor)->avOwner) > 0.0f)
    {
        unsigned int uiFormID = apActor->uiFormID;
        unsigned int uiKey = uiFormID;
        BSPointerHandle_140ce0180 h;
        if ((apActor->uiRefFlags & 0x3ff) == 0)
            h = DAT_1438cce04;
        else
            FUN_1400229c0(&h, apActor);
        Insert_140ce0180(&QueuedInitPackageLocationsActorMap, uiFormID, uiKey, h);
    }
}
}   // namespace f4m_140ce0180

// @f4 0x140ce0290
namespace f4m_140ce0290 {
typedef void (*Callback)(__int64, int, __int64, int);
extern __int64 DAT_142c18048;
void FUN_141b107a0(__int64, int, int);

void FUN_140ce0290(__int64 obj, __int64 obj2)
{
    unsigned int value;
    __int64 value2;
    __int64 value3;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value4;
    __int64 value5;
    value = *(int*)((char*)obj2 + 0x14);
    FUN_141b107a0((__int64)&value2, value, 0);
    value3 = *(__int64*)((char*)obj + 0xc0);
    if (value3 != 0) {
        ptr = ((((unsigned int)*(int*)((char*)obj + 0xa4) - 1) & (__int64)(unsigned int)(int)value2) << 4) + value3;
        if (*(__int64*)((char*)ptr + 8) != 0) {
            ptr2 = 0;
            again:
            if (*(int*)ptr != (int)value) {
                ptr2 = ptr;
                ptr = *(__int64*)((char*)ptr + 8);
                if (ptr != *(__int64*)((char*)obj + 0xb0)) goto again;
                return;
            }
            ptr3 = *(__int64*)((char*)ptr + 8);
            value4 = *(__int64*)((char*)obj + 0xb0);
            if (ptr3 == value4) {
                if (ptr2 != 0) {
                    *(__int64*)((char*)ptr2 + 8) = value4;
                }
                *(__int64*)((char*)ptr + 8) = 0;
                *(int*)((char*)obj + 0xa8) += 1;
                return;
            }
            value5 = ptr3;
            *(__int64*)((char*)ptr + 8) = 0;
            ((Callback)DAT_142c18048)(ptr, 16, value5, 16);
            *(__int64*)((char*)ptr3 + 8) = 0;
            *(int*)((char*)obj + 0xa8) += 1;
        }
    }
}
}   // namespace f4m_140ce0290

// @f4 0x140ce0370
namespace f4m_140ce0370 {
// src: PC_PDB_2019 0x140ce0370
//
// Hands every actor still queued for init-package-location work to the functor and empties the
// queue map: each occupied bucket resolves its handle, refreshes the actor's package locations
// when the save has no initial data for it yet, drops the counted reference and frees the bucket.

class Actor;
class BGSSaveLoadGame;

class TESForm
{
public:
    virtual void Unused00();
    virtual void Unused08();

    uint8_t aucUnk08[0x0c];     // 0x08
    uint32_t uiFormID;          // 0x14
    uint8_t aucUnk18[0x08];     // 0x18
};

// The engine's reference-counted base object: the count follows the vtable pointer.
class BSHandleRefObject
{
public:
    virtual void Unused00();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }

    uint32_t uiRefCount;        // 0x08
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
    void InitPackageLocations(bool abNow);

    uint8_t aucUnk30[0x2d0];    // 0x30
    void* pUnk300;              // 0x300
};

// The handle type: a bare index into the handle manager's table.
template <int Size, int Bits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}

    T* pObject;
};

class HandleManager
{
public:
    typedef BSUntypedPointerHandle<21, 5> HandleType;
};

template <class T, class H>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, typename H::HandleType>& arHandle,
                                NiPointer<T>& arSmartPointer);
};

typedef BSPointerHandle<Actor, HandleManager::HandleType> ActorHandle;

// The change flags a form carries in the current save's change map.
class BGSChangeFlags
{
public:
    ~BGSChangeFlags() {}

    uint32_t uiFlags;
};

class BGSSaveLoadChangesMap
{
public:
    BGSChangeFlags GetChangeFlags(uint32_t uiFormID) const;
};

class BGSSaveLoadInitialData
{
public:
    static uint32_t GetInitialDataType(TESForm* pForm, BGSChangeFlags kFlags);
};

// The engine's chained scatter table: a bucket array whose null link marks a free bucket.
template <class Key, class Value>
class BSTScatterTable
{
public:
    struct Entry
    {
        Key uiKey;      // 0x00
        Value hValue;   // 0x04
        Entry* pNext;   // 0x08
    };

    template <class Functor>
    void KillTable(Functor& arFunctor)
    {
        Entry* pEntry = pEntries;
        if (pEntry)
        {
            uint32_t uiCount = uiCapacity;
            if (uiCount)
            {
                do
                {
                    --uiCount;
                    if (pEntry->pNext)
                    {
                        arFunctor(pEntry->uiKey, pEntry->hValue);
                        pEntry->pNext = 0;
                    }
                    ++pEntry;
                } while (uiCount);
            }
        }
        else
        {
            uiCapacity = 0;
        }

        uiFreeCount = uiCapacity;
        uiUnk0C = uiCapacity;
    }

    uint32_t uiUnk00;           // 0x00
    uint32_t uiCapacity;        // 0x04
    uint32_t uiFreeCount;       // 0x08
    uint32_t uiUnk0C;           // 0x0c
    Entry* pChainEnd;           // 0x10
    void* pUnk18;               // 0x18
    Entry* pEntries;            // 0x20
};

typedef BSTScatterTable<uint32_t, ActorHandle> InitPackageLocationsActorMap;

class BGSSaveLoadGame
{
public:
    uint8_t aucUnk00[0xa0];
    InitPackageLocationsActorMap QueuedInitPackageLocationsActorMap;    // 0xa0
    uint8_t aucUnkC8[0x350 - 0xc8];
    BGSSaveLoadChangesMap* pChangesMap;                                 // 0x350

protected:
    void PerformQueuedInitPackageLocations();
};

extern BGSSaveLoadGame* DAT_145a73360;

uint32_t FUN_140ceaa80(TESForm* pForm, BGSChangeFlags kFlags);

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BGSSaveLoadGameUtil
{
    struct InitPackageLocationsFunctor
    {
        BSContainer::ForEachResult operator()(uint32_t uiFormID, ActorHandle hActor) const
        {
            NiPointer<Actor> spActor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spActor);

            struct ActorRef { Actor* p; } a = { spActor.pObject };
            if (a.p)
            {
                if (a.p->pUnk300)
                {
                    const BGSChangeFlags kFlags = DAT_145a73360->pChangesMap->GetChangeFlags(a.p->uiFormID);
                    if (FUN_140ceaa80(a.p, kFlags) == 0)
                        a.p->InitPackageLocations(true);
                }

                a.p->DecRefCount();
            }

            return BSContainer::kContinue;
        }
    };
}

void BGSSaveLoadGame::PerformQueuedInitPackageLocations()
{
    BGSSaveLoadGameUtil::InitPackageLocationsFunctor kFunctor;
    InitPackageLocationsActorMap& rMap = QueuedInitPackageLocationsActorMap;

    InitPackageLocationsActorMap::Entry* pEntry = rMap.pEntries;
    if (pEntry)
    {
        uint32_t uiCount = rMap.uiCapacity;
        if (uiCount)
        {
            do
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    kFunctor(pEntry->uiKey, pEntry->hValue);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            } while (uiCount);
        }
    }
    else
    {
        rMap.uiCapacity = 0;
    }

    rMap.uiFreeCount = rMap.uiCapacity;
    rMap.uiUnk0C = rMap.uiCapacity;
}
}   // namespace f4m_140ce0370

// @f4 0x140ce0570
namespace f4m_140ce0570 {
struct SaveForm
{
    unsigned int primaryKey;    // 0x00
    unsigned int secondaryKey;  // 0x04
};

// Sort comparison used by BGSSaveLoadGame::SaveGame: orders by the first key, then by the second.
int FUN_140ce0570(const SaveForm& left, const SaveForm& right)
{
    return left.primaryKey > right.primaryKey ? 1 : (left.primaryKey < right.primaryKey ? -1 : (left.secondaryKey > right.secondaryKey ? 1 : (left.secondaryKey < right.secondaryKey ? -1 : 0)));
}
}   // namespace f4m_140ce0570

// @f4 0x140ce05b0
namespace f4m_140ce05b0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140ce05b0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140ce05b0

// @f4 0x140ce0630
namespace f4m_140ce0630 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ce0630(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ce0630

// @f4 0x140ce06c0
namespace f4m_140ce06c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140ce06c0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ce06c0

// @f4 0x140ce06e0
namespace f4m_140ce06e0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140ce06e0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140ce06e0

// @f4 0x140ce0770
namespace f4m_140ce0770 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ce0770(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ce0770

// @f4 0x140ce07c0
namespace f4m_140ce07c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ce07c0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ce07c0

// @f4 0x140ce0820
namespace f4m_140ce0820 {
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;   // +0x00
    void* data;         // +0x08
    uint32_t capacity;  // +0x10
};

struct BGSUnloadedFormBuffer {
    void* pBuffer;   // name guessed
};

struct BGSFormChanges {
    uint32_t iChangeFlags;
    BGSUnloadedFormBuffer UnloadedFormBuffer;
};

class BaseFormComponent;
class TESFile;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
template <class Key, class Value, class Table> class BSTHashMap;
struct BSTDefaultScatterTable;

class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    // unidentified TESForm virtuals; only the slot index matters here
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual01();
    virtual void UnknownVirtual02();
    virtual void UnknownVirtual03();
    virtual void UnknownVirtual04();
    virtual void UnknownVirtual05();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void UnknownVirtual07();
    virtual void ClearData();
    virtual void UnknownVirtual09();
    virtual void UnknownVirtual0A();
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* map);
    virtual bool AddChange(int flags);
    virtual void UnknownVirtual0E();
    virtual void UnknownVirtual0F();
    virtual void UnknownVirtual10();
    virtual void SaveGame(BGSSaveFormBuffer* buf);
    virtual void LoadGame(BGSLoadFormBuffer* buf);
    virtual void UnknownVirtual13();
    virtual void FinishLoadGame(BGSLoadFormBuffer* buf);
    virtual void UnknownVirtual15();
    virtual void UnknownVirtual16();
    virtual void UnknownVirtual17();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual19();
    virtual void UnknownVirtual1A();
    virtual void UnknownVirtual1B();
    virtual void UnknownVirtual1C();
    virtual void UnknownVirtual1D();
    virtual void UnknownVirtual1E();
    virtual void UnknownVirtual1F();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual21();
    virtual void UnknownVirtual22();
    virtual void UnknownVirtual23();
    virtual void UnknownVirtual24();
    virtual void UnknownVirtual25();
    virtual void UnknownVirtual26();
    virtual void UnknownVirtual27();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void UnknownVirtual2A();
    virtual void UnknownVirtual2B();
    virtual void UnknownVirtual2C();
    virtual void UnknownVirtual2D();
    virtual void UnknownVirtual2E();
    virtual void UnknownVirtual2F();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual31();
    virtual void UnknownVirtual32();
    virtual void* UnknownVirtual33();   // slot 0x33 (0x198)

    uint64_t uiUnknown8;         // meaning unknown
    uint64_t uiUnknown10;        // meaning unknown
    uint16_t uiUnknown18;        // meaning unknown
    uint8_t cFormType;           // name guessed
};

namespace {
struct SaveForm {
    uint32_t uiFlags;    // name guessed
    uint32_t uiFormID;   // name guessed
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class V>
    uint32_t Add(U aP0, V aP1);
};

// src: PC_PDB_2019 0x140ce0820
template <>
template <>
uint32_t BSTArray<SaveForm, BSScrapArrayAllocator>::Add<unsigned int, BGSFormChanges>(unsigned int aP0, BGSFormChanges aP1)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kAllocator(this);
    uint32_t uiIndex = AddUninitialized(kAllocator, capacity, sizeof(SaveForm));
    uint32_t uiFlags = 0xFFFFFFFF;
    if (uiIndex != 0xFFFFFFFF) {
        void* pBuffer = aP1.UnloadedFormBuffer.pBuffer;
        SaveForm* pSlot = static_cast<SaveForm*>(data) + uiIndex;
        if (pSlot) {
            pSlot->uiFormID = aP0;
            if (!pBuffer) {
                TESForm* pForm = TESForm::GetFormByNumericID(aP0);
                if (pForm) {
                    uint32_t uiType = pForm->cFormType;
                    uiFlags = uiType + (pForm->UnknownVirtual33() ? 0x9F : 0);
                }
            }
            pSlot->uiFlags = uiFlags;
        }
    }
    return uiIndex;
}
}   // namespace f4m_140ce0820

// @f4 0x140ce08e0
namespace f4m_140ce08e0 {
struct SortItem_140ce08e0;

typedef int (*ItemCompare_140ce08e0)(SortItem_140ce08e0* const* a, SortItem_140ce08e0* const* b);

struct SortArray_140ce08e0
{
    void* allocator;            // 0x00
    SortItem_140ce08e0** data;  // 0x08
};

static inline void SwapItems_140ce08e0(SortItem_140ce08e0** a, SortItem_140ce08e0** b)
{
    SortItem_140ce08e0* temp = *b;
    *b = *a;
    *a = temp;
}

uint32_t FUN_140ce08e0(SortArray_140ce08e0* self, ItemCompare_140ce08e0 compare, uint32_t low, uint32_t high)
{
    SortItem_140ce08e0** pivot = &self->data[low];
    uint32_t i = low;
    uint32_t j = high;
    while (i < j)
    {
        while (i < j)
        {
            SortItem_140ce08e0** items = self->data;
            if (compare(&items[j], pivot) <= 0)
                break;
            --j;
        }
        while (i < j)
        {
            SortItem_140ce08e0** items = self->data;
            if (compare(&items[i], pivot) > 0)
                break;
            ++i;
        }
        if (i < j)
            SwapItems_140ce08e0(&self->data[j], &self->data[i]);
    }
    SwapItems_140ce08e0(&self->data[j], &self->data[low]);
    return j;
}
}   // namespace f4m_140ce08e0

// @f4 0x140ce09b0
namespace f4m_140ce09b0 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t FUN_140ce08e0(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void FUN_140ce09b0(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = FUN_140ce08e0(sorter, data, low, high);
            if (pivot != 0)
                FUN_140ce09b0(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_140ce09b0

// @f4 0x140ce0a60
namespace f4m_140ce0a60 {
extern void FUN_140ce0ac0(void* self, void* a2, void* arg, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_140ce0a60(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    FUN_140ce0ac0(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x40);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_140ce0a60

// @f4 0x140ce0ac0
namespace f4m_140ce0ac0 {
struct Node_140ce0ac0 {
    uint8_t unk00[0x40];
    union {
        Node_140ce0ac0* children[5];
        Node_140ce0ac0* next;
    };
    uint32_t count;
};

struct Tree_140ce0ac0;
extern "C" void FUN_141b138c0(Tree_140ce0ac0* self, void* node);

struct Tree_140ce0ac0 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_140ce0ac0* root;
    Node_140ce0ac0* freeList;

    void FUN_140ce0ac0(Node_140ce0ac0*& nodeRef, void* scratch, bool releaseMem);
};

void Tree_140ce0ac0::FUN_140ce0ac0(Node_140ce0ac0*& nodeRef, void* scratch, bool releaseMem) {
    Node_140ce0ac0* node = nodeRef;
    if (node != nullptr) {
        uint32_t n = node->count;
        if (n != 0) {
            Node_140ce0ac0** p = node->children;
            do {
                FUN_140ce0ac0(*p, scratch, releaseMem);
                ++p;
            } while (--n != 0);
            FUN_140ce0ac0(*p, scratch, releaseMem);
        }
        if (releaseMem) {
            FUN_141b138c0(this, node);
            cap -= 4;
            nodeRef = nullptr;
            return;
        }
        node->next = freeList;
        node->count = 0;
        freeList = node;
        nodeRef = nullptr;
        return;
    }
    nodeRef = nullptr;
}
}   // namespace f4m_140ce0ac0

// @f4 0x140ce0ba0
namespace f4m_140ce0ba0 {
struct ScatterTableEntry140ce0ba0
{
    uint32_t key;
    ScatterTableEntry140ce0ba0* next;
};

struct ScatterTable140ce0ba0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140ce0ba0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140ce0ba0(ScatterTable140ce0ba0* table, ScatterTableEntry140ce0ba0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140ce0ba0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140ce0ba0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140ce0ba0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140ce0ba0

// @f4 0x140ce0c60
namespace f4m_140ce0c60 {
struct ScatterTableEntry140ce0c60
{
    uint32_t key;
    uint64_t value[2];
    ScatterTableEntry140ce0c60* next;
};

struct ScatterTable140ce0c60
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140ce0c60* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_140ce0c60(ScatterTable140ce0c60* table, ScatterTableEntry140ce0c60* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140ce0c60* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140ce0c60* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140ce0c60* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140ce0c60

// @f4 0x140ce0d20
namespace f4m_140ce0d20 {
// FUN_140ce0d20: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140ce0d20
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140ce0d80(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner_140ce0d20
{
	void*           vtbl;   // 00
	Table_140ce0d20 table;  // 08

	void FUN_140ce0d20(const uint32_t& a_key, void* a_value);
};
void Owner_140ce0d20::FUN_140ce0d20(const uint32_t& a_key, void* a_value)
{
	Table_140ce0d20* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	t->FUN_140ce0d80(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_140ce0d20

// @f4 0x140ce0d80
namespace f4m_140ce0d80 {
// The change record of one form in a save game.
class BGSFormChanges {
public:
    uint32_t uiChangeFlags;
    void* pChangeData;
};

template <class Key, class Value>
class BSTScatterTableDefaultKVStorage {
public:
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
class BSTScatterTableEntry : public Storage<Key, Value> {
public:
    BSTScatterTableEntry* pNext;
};

template <class Key>
class BSTScatterTableDefaultHashPolicy {};

template <class Entry>
class BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          uint32_t MIN_SIZE>
class BSTScatterTableTraits {
public:
    typedef Key KeyType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits {
public:
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::EntryType EntryType;

    template <class Functor>
    bool ConditionalRemoveAt(EntryType* apTable, uint32_t auiHashValue, const KeyType& arKey, Functor& arFunctor);

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    EntryType* pTerminator;
};

typedef BSTScatterTableEntry<uint32_t, BGSFormChanges, BSTScatterTableDefaultKVStorage> FormChangesEntry;
typedef BSTScatterTableKernel<
    BSTScatterTableTraits<uint32_t, BGSFormChanges, BSTScatterTableDefaultKVStorage,
                          BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<FormChangesEntry>, 8> >
    FormChangesKernel;

namespace {
// Selects the change records that no longer hold any data.
class ShouldRemoveFormFunctor {
public:
    bool operator()(const FormChangesEntry& arEntry) const { return arEntry.value.pChangeData == nullptr; }
};
}

// src: PC_PDB_2019 0x140ce0d80
// Removes the entry with the given key from its chain when the functor accepts it.
template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(EntryType* apTable, uint32_t auiHashValue, const KeyType& arKey,
                                                        Functor& arFunctor) {
    bool bRemoved = false;
    if (apTable) {
        EntryType* pEntry = &apTable[auiHashValue & (uiSize - 1)];
        if (pEntry->pNext) {
            EntryType* pPrev = nullptr;
            do {
                if (pEntry->key == arKey) {
                    bRemoved = arFunctor(*pEntry);
                    if (bRemoved) {
                        EntryType* pNext = pEntry->pNext;
                        if (pNext == pTerminator) {
                            if (pPrev) {
                                pPrev->pNext = pTerminator;
                            }
                            pEntry->pNext = nullptr;
                        } else {
                            pEntry->pNext = nullptr;
                            memcpy_s(pEntry, sizeof(EntryType), pNext, sizeof(EntryType));
                            pNext->pNext = nullptr;
                        }
                        ++uiFree;
                        break;
                    }
                    pEntry = pTerminator;
                } else {
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                }
            } while (pEntry != pTerminator);
        }
    }
    return bRemoved;
}

template bool FormChangesKernel::ConditionalRemoveAt<ShouldRemoveFormFunctor>(FormChangesEntry* apTable,
                                                                             uint32_t auiHashValue,
                                                                             const uint32_t& arKey,
                                                                             ShouldRemoveFormFunctor& arFunctor);
}   // namespace f4m_140ce0d80

// @f4 0x140ce0e50
namespace f4m_140ce0e50 {
// FUN_140ce0e50: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140ce0e50
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140ce0d80(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void FUN_140ce0e50(const uint32_t& a_key, void* a_value);
};

void Table_140ce0e50::FUN_140ce0e50(const uint32_t& a_key, void* a_value)
{
	Table_140ce0e50* t = this;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	t->FUN_140ce0d80(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_140ce0e50

// @f4 0x140ce0f90
namespace f4m_140ce0f90 {
class Target {
public:
    virtual void slot0();
    virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10();
    virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20();
    virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s30();
    virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s40();
    virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49(); virtual void s50();
    virtual void* slot198();
};

struct Member {
    Target* target;
    uint64_t extra;
};

struct MemberList {
    Member* data;
    uint64_t capacity;
    uint32_t size;
};

struct Context {
    void* owner;
    uint64_t value;
};

struct Registry;
extern Registry* DAT_145a73360;
void FUN_1403df920(void* owner, Target* target, uint32_t flags);
void FUN_140cdc6f0(Registry* registry, Target* target, uint64_t value);

struct Range {
    Range(MemberList* list)
    {
        end = 0;
        begin = 0;
        if (list->size) {
            begin = list->data;
            end = begin + list->size;
        }
    }
    Member* end;
    Member* begin;
};

uint32_t FUN_140ce0f90(MemberList* list, Context* context)
{
    Range range(list);
    for (Member* it = range.begin; it != range.end; ++it) {
        if (context->owner) {
            if (it->target->slot198())
                FUN_1403df920(context->owner, it->target, 0);
        }
        FUN_140cdc6f0(DAT_145a73360, it->target, context->value);
    }
    return 1;
}
}   // namespace f4m_140ce0f90
