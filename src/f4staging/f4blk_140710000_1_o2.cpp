// src/f4staging/f4blk_140710000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "BSTEventSink.h"
#include "Actor.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140711460
namespace f4m_140711460 {
// src: PC_PDB_2019 0x140711460 (function name, parameter and the absence of locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, TSecond, ...) and the typedef names are
// ours; bytes no member names are gaps named by their offset)

class BGSPackageDataList;
class BGSListForm;
class BGSProcessContext;
class TESObjectCELL;
class TESWorldSpace;
class BGSPackageFlagOverrides;
class BGSProcedureCleanUpContext;
class BGSProcedureTravelExecState;
class BGSProcedureUseWeaponExecState;
class BGSVisitProceduresInitActorLocation;
class BGSTopicSubtypeUnion;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class CustomActorPackageData;
class IAIWorldLocation;
class IPackageDataTypeCheck;
class IProcedureTreeExecState;
class TESBoundObject;
class TESFile;
class TESForm;
class WeaponFiredEvent;
enum BSEventNotifyControl;
template <class T0, class TSecond> class BSTArray;
template <class T0> class BSTEventSource;
template <class T0, int I1, template <class, class> class T2> class BSStringT;
template <class T0, class TPolicy> class DynamicMemoryManagementPol;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
class PathingRequest;

// src: PDB 1.10.155 (function operator== of BSFixedString)
// The interned-string equality the scatter table's key comparison uses, in our own words.
inline bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs) { return aLhs.pData == aRhs.pData; }

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template StaticAllocator: the buffer)
template <class TEntry, unsigned int CHUNK>
struct StaticAllocator
{
    char Buffer[CHUNK * sizeof(TEntry)];
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC: the eight-byte form and the one that picks it by size)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the two GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TResult>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table and GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* GetEntry(const KeyType& aKey) const { return this->GetAt(pTable, this->Hash(aKey), aKey); }

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTStaticHashMapBase: the allocator and the scatter-table type; the typedef name is ours)
template <class TLookup, class TStored, unsigned int CHUNK, template <class> class THashPolicy>
struct BSTStaticHashMapBase
{
    template <class TEntry>
    struct Allocator;

    template <class TLookup2, class TStored2>
    struct ScatterTableType : public BSTScatterTable<TLookup2, TStored2, BSTScatterTableDefaultKVStorage, THashPolicy, Allocator, CHUNK>
    {
    };
};

// src: PDB 1.10.155 (struct template BSTStaticHashMapBase: the nested allocator)
template <class TLookup, class TStored, unsigned int CHUNK, template <class> class THashPolicy>
template <class TEntry>
struct BSTStaticHashMapBase<TLookup, TStored, CHUNK, THashPolicy>::Allocator : public StaticAllocator<TEntry, CHUNK>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    const typename TTraits::TableType::EntryType* GetEntry(const typename TTraits::KeyType& aKey) const { return this->TableType::GetEntry(aKey); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class template BSTStaticHashMap: base)
template <class TLookup, class TStored, unsigned int CHUNK, template <class> class THashPolicy>
class BSTStaticHashMap : public BSTHashMap<TLookup, TStored, BSTStaticHashMapBase<TLookup, TStored, CHUNK, THashPolicy>::ScatterTableType>
{
};

// src: PDB 1.10.155 (struct template IBSTCreator: virtual slots 0 to 2, the size, 0x8)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
    virtual void Destroy(const T*) const = 0;
};

// src: PDB 1.10.155 (class template BSTSingletonImplicit: QInstance with its parameter, the size, 0x1)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 0x1406bf130 (QInstance); src: PDB 1.10.155 (class template BSTFactoryManager: base, the factories table, GetFactory with its parameter)
template <class TLookupKey, class TCreator, unsigned int CHUNK, template <class> class TSingletonPolicy>
class BSTFactoryManager : public TSingletonPolicy<BSTFactoryManager<TLookupKey, TCreator, CHUNK, TSingletonPolicy> >
{
public:
    const TCreator* GetFactory(const TLookupKey& arName)
    {
        const TCreator* pCreator = 0;
        Factories.GetAt(arName, pCreator);
        return pCreator;
    }

    BSTStaticHashMap<TLookupKey, const TCreator*, CHUNK, BSTScatterTableDefaultHashPolicy> Factories;
};

// src: PDB 1.10.155 (class template BSTCreateFactoryManager: base)
template <class TLookupKey, class TObjectType, unsigned int CHUNK>
class BSTCreateFactoryManager : public BSTFactoryManager<TLookupKey, IBSTCreator<TObjectType>, CHUNK, BSTSingletonImplicit>
{
public:
    static TObjectType* Create(const TLookupKey& arIdentifier)
    {
        TObjectType* pCreated = 0;
        const typename BSTStaticHashMap<TLookupKey, const IBSTCreator<TObjectType>*, CHUNK, BSTScatterTableDefaultHashPolicy>::TableType::EntryType* pEntry = QInstance().Factories.GetEntry(arIdentifier);
        if (pEntry && pEntry->QValue())
            pCreated = pEntry->QValue()->Create();
        return pCreated;
    }
};

// src: PDB 1.10.155 (class BGSProcedureTreeExecStateFactory: base)
class BGSProcedureTreeExecStateFactory : public BSTCreateFactoryManager<BSFixedString, IProcedureTreeExecState, 256>
{
};

// src: PDB 1.10.155 (the virtual destructor, virtual slots 1 to 8, the size, 0x8)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void CleanUp(BGSProcedureCleanUpContext&);
    virtual void RecycleChildren() = 0;
    virtual const BGSTopicSubtypeUnion* GetDialogueTopicSelection() const;
    virtual const IAIWorldLocation* GetHoldPositionLocation() const;
    virtual const BSFixedString& QType() const = 0;
    virtual void SaveGame(BGSSaveFormBuffer*, CustomActorPackageData*);
    virtual void LoadGame(BGSLoadFormBuffer*, CustomActorPackageData*);
    virtual void InitLoadGame(BGSLoadFormBuffer*);
};

// src: PDB 1.10.155 (class template BGSTypedItem: base, the static TypeName, virtual slot 5 override, the size, 0x8)
template <class T0, class TSecond>
class BGSTypedItem : public TSecond
{
public:
    virtual const BSFixedString& QType() const;

    static BSFixedString TypeName;
};

// the travel exec state's type name (BGSTypedItem<BGSProcedureTravelExecState, IProcedureTreeExecState>::TypeName, src: PDB 1.10.155), read through its placeholder
extern BSFixedString DAT_1458ceba8;

// src: PDB 1.10.155 (class template BSTSmartPointer: the pointer member, the size, 0x8)
template <class T0, template <class> class TPolicy>
class BSTSmartPointer
{
public:
    T0* pPtr;
};

// src: PDB 1.10.155 (base, the members at their offsets, Init and Process with their parameters, the size, 0x30)
class BGSProcedureTravelExecState : public BGSTypedItem<BGSProcedureTravelExecState, IProcedureTreeExecState>
{
public:
    // src: PC_PDB_2019 0x140702750
    void Init(const IAIWorldLocation* apDestination);
    // src: PC_PDB_2019 0x140702790
    void Process(BGSProcessContext& arContext, bool abRideHorse);

    const IAIWorldLocation* pDestination;                                            // 08
    const class IPackageDataAIWorldLocationHandle* pPackLocData;                       // 10
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;       // 18
    bool bNewPackage;                                                                  // 20
    bool bDoneClothesChange;                                                           // 21
    bool bPreferPreferredPath;                                                         // 22
    bool bAtDestination;                                                               // 23
    bool bForceSoftRadius;                                                             // 24
    bool bForceHardRadius;                                                             // 25
    bool bIgnoreHeading;                                                               // 26
    bool bSearchForLandingSite;                                                        // 27
    bool bAllowWarpingInDialogue;                                                      // 28
    bool bTriggeredLandingProcedure;                                                   // 29
    uint8_t unknown02a[0x6];
};

// src: PDB 1.10.155 (the destructor, virtual slots 1 to 26, the size, 0x8)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone() const = 0;
    virtual void RecycleChildren() const = 0;
    virtual bool IsInSameSpaceAs(TESObjectREFR*) const = 0;
    virtual float GetRefDistanceSqFrom(TESObjectREFR*) const = 0;
    virtual bool IsRefAt(TESObjectREFR*) const = 0;
    virtual float GetOrientation() const = 0;
    virtual const NiPoint3& GetLocationCoord() const = 0;
    virtual TESObjectCELL* GetParentCell() const = 0;
    virtual TESWorldSpace* GetWorldSpace() const = 0;
    virtual float GetOuterBoundRadius() const = 0;
    virtual float GetRadius() const = 0;
    virtual bool IsMobile() const = 0;
    virtual bool GetPathingShouldOrientAtEnd() const = 0;
    virtual bool GetPreferSoftPathing() const = 0;
    virtual float GetPathingOrientAtEndTolerance() const = 0;
    virtual bool GetWorldLocation(class BGSWorldLocation&) const = 0;
    virtual bool IsSpherical() const = 0;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAsRef() const = 0;
    virtual bool IsValid() const = 0;
    virtual bool IsAirborne() const = 0;
    virtual float GetHeight() const = 0;
    virtual void SetRadius(float);
    virtual const BSFixedString& QType() const = 0;
    virtual void SaveGame(BGSSaveFormBuffer*) const = 0;
    virtual void LoadGame(BGSLoadFormBuffer*) = 0;
    virtual void InitLoadGame(BGSLoadFormBuffer*) = 0;
};

// src: PDB 1.10.155 (enumeration PROCESS_TYPE)
enum PROCESS_TYPE : int
{
};

// src: PDB 1.10.155 (the members at their offsets, the size, 0x38)
class BGSProcessParams
{
public:
    Actor& rProcessingActor;          // 00
    class TESQuest* pQuest;           // 08
    BGSPackageDataList& PackageData;  // 10
    class ActorPackage& rActorPackage; // 18
    class IVisitProcedures& rVisitor; // 20
    float fSeconds;                   // 28
    PROCESS_TYPE eProcessLevel;       // 2c
    bool bPackageDone;                // 30
    bool bEvaluateConditions;         // 31
    bool bContinueProcessing;         // 32
    bool bProcedureControlsSpeedAtPathEnd;  // 33
    bool bLoadIntoFurniture;          // 34
    uint8_t unknown035[0x3];
};

// src: PC_PDB_2019 0x140717100 (SetNodeFailed); src: PDB 1.10.155 (the members at their offsets, the size, 0x18)
class BGSProcessContext
{
public:
    void SetNodeFailed();
    Actor& QActor() const { return rParams.rProcessingActor; }

    BGSProcessParams& rParams;                  // 00
    IProcedureTreeExecState& rExecState;        // 08
    bool bNodeDone;                             // 10
    bool bNodeSucceeded;                        // 11
    bool bSuccessCompletesPackage;              // 12
    uint8_t unknown013[0x5];
};

// src: PDB 1.10.155 (bases at 0 and 8, the members at their offsets, QInitialized, the size, 0x50)
class BGSProcedureUseWeaponExecState : public BGSTypedItem<BGSProcedureUseWeaponExecState, IProcedureTreeExecState>, public BSTEventSink<WeaponFiredEvent>
{
public:
    bool QInitialized() const { return pWeaponObject != 0 || uiWeaponType != 0; }

    virtual ~BGSProcedureUseWeaponExecState();
    virtual void RecycleChildren();
    virtual BSEventNotifyControl ProcessEvent(const WeaponFiredEvent&, BSTEventSource<WeaponFiredEvent>*);

    const IAIWorldLocation* pLocation;                                          // 10
    const IAIWorldLocation* pTargetLocation;                                    // 18
    BGSProcedureTravelExecState* pTravelExecState;                              // 20
    TESBoundObject* pWeaponObject;                                              // 28
    unsigned int uiWeaponType;                                                  // 30
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAttacker;   // 34
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAttackTarget; // 38
    unsigned int eUseWeaponStatus;                                              // 3c
    float fUseItemTimer;                                                        // 40
    short sShotsToFire;                                                         // 44
    short sShotsFired;                                                          // 46
    short sVolleysFired;                                                        // 48
    unsigned char ucPowerAttacks;                                               // 4a
    unsigned char ucNormalAttacks;                                              // 4b
    uint8_t unknown04c[0x4];
};

// src: PDB 1.10.155 (the destructor, virtual slots 1 to 31, the size, 0x8)
class IProcedure
{
public:
    virtual ~IProcedure();
    virtual void Copy(IProcedure*);
    virtual bool Compare(IProcedure*);
    virtual void Save();
    virtual void Load(TESFile*);
    virtual void InitItem(TESForm*) = 0;
    virtual bool Validate(BGSProcessContext&) const = 0;
    virtual bool ValidateExecState(const IProcedureTreeExecState&) const = 0;
    virtual IProcedureTreeExecState* CreateExecState() const = 0;
    virtual void InitExecState(BGSProcessContext&) const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const = 0;
    virtual void InitActorAnimPose(BGSProcessContext&) const = 0;
    virtual void Process(BGSProcessContext&) const = 0;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetFollowTarget(BGSProcessContext&) const = 0;
    virtual const BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>* GetEscortTargets(BGSProcessContext&) const = 0;
    virtual bool CheckGuardWarnTargets(BGSProcessContext&, BGSListForm&) const = 0;
    virtual bool GetWarningToLeave(BGSProcessContext&) const = 0;
    virtual unsigned int GetNumParamsExpected() const = 0;
    virtual const IPackageDataTypeCheck& QExpectedParamType(unsigned int) const = 0;
    virtual const char* QExpectedParamName(unsigned int) const = 0;
    virtual bool GetParamRequired(unsigned int) const = 0;
    virtual bool GetCanSucceed() const = 0;
    virtual bool GetSuccessCompletesPackage() const = 0;
    virtual bool GetContinueWhenDone() const = 0;
    virtual bool GetSandbox() const = 0;
    virtual bool GetCombatProcedure() const = 0;
    virtual bool IsForceGreet() const = 0;
    virtual bool GetAllowPreferredSpeed() const = 0;
    virtual const BGSPackageFlagOverrides* GetFlagOverrides() const = 0;
    virtual void SetFlagOverrides(BGSPackageFlagOverrides*) = 0;
    virtual void SetParameterListToPointerMode(const BGSPackageDataList&, bool) = 0;
    virtual const BSFixedString& QType() const = 0;
};

// src: PDB 1.10.155 (base, the nested class ParameterArray, the members at their offsets, virtual slots 32 to 34 and the overrides declared, the size, 0x38)
class BGSProcedureBase : public IProcedure
{
public:
    class ParameterArray
    {
    public:
        uint8_t unknown000[0x20];
    };

    virtual ~BGSProcedureBase();
    virtual bool GetMentalOnly() const;
    virtual bool CanHaveFlagOverrides() const;
    virtual void SetSuccessCompletesPackage(bool);
    virtual void InitItem(TESForm*);
    virtual bool Validate(BGSProcessContext&) const;
    virtual bool ValidateExecState(const IProcedureTreeExecState&) const;
    virtual IProcedureTreeExecState* CreateExecState() const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const;
    virtual void InitActorAnimPose(BGSProcessContext&) const;
    virtual void Process(BGSProcessContext&) const = 0;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetFollowTarget(BGSProcessContext&) const;
    virtual const BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>* GetEscortTargets(BGSProcessContext&) const;
    virtual bool CheckGuardWarnTargets(BGSProcessContext&, BGSListForm&) const;
    virtual bool GetWarningToLeave(BGSProcessContext&) const;
    virtual bool GetCanSucceed() const;
    virtual bool GetSuccessCompletesPackage() const;
    virtual bool GetContinueWhenDone() const;
    virtual bool GetSandbox() const;
    virtual bool GetCombatProcedure() const;
    virtual bool IsForceGreet() const;
    virtual bool GetAllowPreferredSpeed() const;
    virtual const BGSPackageFlagOverrides* GetFlagOverrides() const;
    virtual void SetFlagOverrides(BGSPackageFlagOverrides*);
    virtual void SetParameterListToPointerMode(const BGSPackageDataList&, bool);

    ParameterArray Parameters;               // 08
    unsigned int uiFlags;                    // 28
    uint8_t unknown02c[0x4];
    BGSPackageFlagOverrides* pFlagOverrides; // 30
};

extern const IPackageDataTypeCheck* const kProcedureUseWeaponParamTypes[];
// src: PDB 1.10.155 (class template, from its instance BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes> (the parameter names are ours), base, virtual slot 35 and the overrides declared, the size, 0x38)
template <class T0, const IPackageDataTypeCheck* const* TSecond>
class BGSProcedureTyped : public T0
{
public:
    virtual const BSFixedString& QExpectedParamTypeName(unsigned int) const;
    virtual unsigned int GetNumParamsExpected() const = 0;
    virtual const IPackageDataTypeCheck& QExpectedParamType(unsigned int) const;
    virtual const char* QExpectedParamName(unsigned int) const;
    virtual bool GetParamRequired(unsigned int) const;
    virtual const BSFixedString& QType() const;
};

// src: PDB 1.10.155 (base, the destructor, the overrides declared, ProcessLow, the size, 0x38)
class BGSProcedureUseWeapon : public BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>
{
public:
    virtual ~BGSProcedureUseWeapon();
    virtual void InitExecState(BGSProcessContext&) const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const;
    virtual void Process(BGSProcessContext&) const;
    virtual unsigned int GetNumParamsExpected() const;

    void ProcessLow(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x140711460
void BGSProcedureUseWeapon::ProcessLow(BGSProcessContext& arContext) const
{
    Actor& rActor = arContext.QActor();  // Q14: the processing actor, kept for the bytes (the PDB lists no such local)
    if (!rActor.pCurrentProcess)
        return;

    BGSProcedureUseWeaponExecState& rExecState = static_cast<BGSProcedureUseWeaponExecState&>(arContext.rExecState);
    if (!rExecState.QInitialized())
        InitExecState(arContext);
    if (rExecState.QInitialized())
    {
        arContext.SetNodeFailed();
        return;
    }

    if (rExecState.pLocation && !rExecState.pLocation->IsInSameSpaceAs(&rActor))
    {
        if (!rExecState.pTravelExecState)
        {
            rExecState.pTravelExecState =
                static_cast<BGSProcedureTravelExecState*>(BGSProcedureTreeExecStateFactory::Create(DAT_1458ceba8));
            rExecState.pTravelExecState->Init(rExecState.pLocation);
        }
        if (rExecState.pTravelExecState)
            rExecState.pTravelExecState->Process(arContext, false);
    }
}
}   // namespace f4m_140711460

// @f4 0x1407115c0
namespace f4m_1407115c0 {
class WeaponFiredEvent;

// src: RTTI (vtable ??_7?$BSTEventSink@VWeaponFiredEvent@@@@6B@)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() throw() {}
    virtual int ProcessEvent(const Event* event, void* source) = 0;
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState() throw() {}
};

template <class T, class Base>
class BGSTypedItem : public Base
{
};

extern uint32_t DAT_1438cce04;

void FUN_14034a970(void* sink) throw();

class BGSProcedureUseWeaponExecState : public BGSTypedItem<BGSProcedureUseWeaponExecState, IProcedureTreeExecState>, public BSTEventSink<WeaponFiredEvent>
{
public:
    BGSProcedureUseWeaponExecState() throw();
    virtual ~BGSProcedureUseWeaponExecState() throw();
    virtual int ProcessEvent(const WeaponFiredEvent* event, void* source);
    void* ptr10;
    void* ptr18;
    void* ptr20;
    void* ptr28;
    uint32_t value30;
    uint32_t value34;
    uint32_t value38;
    float pair3c[2];
    float pair44[2];
};
BGSProcedureUseWeaponExecState::BGSProcedureUseWeaponExecState() throw() : ptr10(0), ptr18(0), ptr20(0), ptr28(0), value30(0), value34(DAT_1438cce04), value38(DAT_1438cce04)
{
    pair3c[0] = pair3c[1] = 0.0f;
    pair44[0] = pair44[1] = 0.0f;
    FUN_14034a970(static_cast<BSTEventSink<WeaponFiredEvent>*>(this));
}
}   // namespace f4m_1407115c0

// @f4 0x140711630
namespace f4m_140711630 {
uint64_t FUN_140711a40();
uint64_t FUN_14034a990(uint64_t);

extern unsigned char DAT_142cfa968[];
extern unsigned char DAT_142cfa9b8[];
extern unsigned char DAT_142cfa948[];
extern unsigned char DAT_142c49808[];

uint64_t FUN_140711630(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cfa968);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142cfa9b8);
    FUN_140711a40();
    FUN_14034a990(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142cfa948);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c49808);
    return reinterpret_cast<uintptr_t>(DAT_142c49808);
}
}   // namespace f4m_140711630

// @f4 0x140711690
namespace f4m_140711690 {
struct NiRefObject
{
    virtual void slot0();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct BSHandleRefObject : NiRefObject
{
};

struct TESObjectREFR
{
    unsigned char pad0[0x20];
    BSHandleRefObject handleRefObject;      // +0x20
};

struct BSPointerHandleSmartPointerBase
{
    BSPointerHandleSmartPointerBase() {}
    BSPointerHandleSmartPointerBase(const BSPointerHandleSmartPointerBase&) {}
};

struct ActorSmartPointer : BSPointerHandleSmartPointerBase
{
    TESObjectREFR* m_pObject;
};

void FUN_14000ab60(void* apHandle, ActorSmartPointer* aspOut);

struct ExecContext_140711690
{
    char pad00[8];
    TESObjectREFR* target;                  // 0x08
};

class BGSProcedureUseWeaponExecState
{
public:
    virtual void v00();
    virtual int FUN_140711690(ExecContext_140711690* ctx);

    char pad08[0x2c - 8];
    uint32_t handle;                        // 0x2c
    char pad30[0x3e - 0x30];
    uint16_t counter;                       // 0x3e
};

int BGSProcedureUseWeaponExecState::FUN_140711690(ExecContext_140711690* ctx)
{
    ActorSmartPointer sp;
    sp.m_pObject = 0;
    FUN_14000ab60(&handle, &sp);
    TESObjectREFR* refr = sp.m_pObject;
    if (refr)
    {
        if (refr == ctx->target)
            ++counter;
        refr->handleRefObject.DecRefHandle();
    }
    return 0;
}
}   // namespace f4m_140711690

// @f4 0x140711a40
namespace f4m_140711a40 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t);
typedef void (*StoredCallback4)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback5)(uint64_t);
typedef void (*StoredCallback6)(uint64_t, uint64_t);
uint64_t FUN_140005480();
uint64_t FUN_140004370(uint64_t, uint64_t);
uint64_t FUN_1406bf130();
uint64_t FUN_1406beae0(uint64_t, uint64_t);

void FUN_140711a40(int64_t argument1)



{

  int64_t *value1;

  uint64_t value2;

  uint64_t value3;

  int64_t *value4;

  

  value1 = *(int64_t **)(argument1 + 0x10);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = FUN_140005480();

    value4 = (int64_t *)FUN_140004370((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback2*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  value1 = *(int64_t **)(argument1 + 0x18);

  *(uint64_t *)(argument1 + 0x10) = 0;

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = FUN_140005480();

    value4 = (int64_t *)FUN_140004370((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback4*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  value1 = *(int64_t **)(argument1 + 0x20);

  *(uint64_t *)(argument1 + 0x18) = 0;

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback5*>((*value1 + 0x28)))((uint64_t)(value1));

    value3 = FUN_1406bf130();

    value4 = (int64_t *)FUN_1406beae0((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback6*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  *(uint64_t *)(argument1 + 0x20) = 0;

  return;

}
}   // namespace f4m_140711a40

// @f4 0x140711b50
namespace f4m_140711b50 {
class BGSSaveGameBuffer;
extern void FUN_140d0a110(BGSSaveGameBuffer *, unsigned);
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void FUN_140d09eb0(const void *source, unsigned bytes, unsigned elementSize,
                     unsigned flags);
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        FUN_140d0a110(this, end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      FUN_140d09eb0(source, bytes, sizeof(T), flags);
    }
  }
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

struct TESForm {
  char formData[0x20];
};
extern void FUN_140d09aa0(BGSSaveGameBuffer *, TESForm *, bool);
extern void FUN_140d09b30(BGSSaveGameBuffer *, const char *, bool);
struct TypeName;
extern const char *FUN_141b41fe0(const TypeName *);
struct ProcedureItem {
  struct Methods {
    void (*baseMethods[23])();
    const TypeName *(*type)(ProcedureItem *);
    void (*save)(ProcedureItem *, BGSSaveFormBuffer *);
  } *methods;
};
struct ProcedureState {
  struct Methods {
    void (*baseMethods[6])();
    void (*save)(ProcedureState *, BGSSaveFormBuffer *, void *);
  } *methods;
};
struct HandleRef {
  virtual ~HandleRef();
  virtual void DeleteThis();
  long referenceCount;
  void release() {
    if (!(_InterlockedDecrement(&referenceCount) & 0x3ff))
      DeleteThis();
  }
};
struct ObjectReference : TESForm {
  HandleRef handle;
};
struct ResolvedReference {
  ObjectReference *value;
  ResolvedReference(ObjectReference *p) : value(p) {}
  void release() {
    ObjectReference *old = value;
    if (old)
      old->handle.release();
  }
};
struct ReferenceHandle {
  unsigned value;
};
extern bool FUN_14000ab60(const ReferenceHandle &, ObjectReference *&);
class BGSProcedureUseWeaponExecState {
public:
  void SaveGame(BGSSaveFormBuffer *out, void *context) const;
  void *procedureType;
  void *eventSink;
  ProcedureItem *target, *location;
  ProcedureState *child;
  TESForm *weapon;
  unsigned stage;
  ReferenceHandle targetHandle, sourceHandle;
  unsigned counter;
  float delay;
  unsigned short shots, volleys, remaining;
  unsigned char flags, mode;
};
// src: RTTI BGSProcedureUseWeaponExecState, virtual slot 6
void BGSProcedureUseWeaponExecState::SaveGame(BGSSaveFormBuffer *out,
                                              void *context) const {
  {
    bool present = this->target != 0;
    out->SaveData(&present, sizeof(present));
    if (present) {
      FUN_140d09b30(
          out, FUN_141b41fe0(this->target->methods->type(this->target)), false);
      this->target->methods->save(this->target, out);
    }
  }
  {
    bool present = this->location != 0;
    out->SaveData(&present, sizeof(present));
    if (present) {
      FUN_140d09b30(
          out, FUN_141b41fe0(this->location->methods->type(this->location)),
          false);
      this->location->methods->save(this->location, out);
    }
  }
  bool present = this->child != 0;
  out->SaveData(&present, sizeof(present));
  if (present)
    this->child->methods->save(this->child, out, context);
  FUN_140d09aa0(out, this->weapon, false);
  out->SaveData(&this->stage, sizeof(this->stage));
  {
    ReferenceHandle handle = this->targetHandle;
    ObjectReference *ref = 0;
    FUN_14000ab60(handle, ref);
    ResolvedReference resolved(ref);
    FUN_140d09aa0(out, resolved.value, false);
    resolved.release();
  }
  {
    ReferenceHandle handle = this->sourceHandle;
    ObjectReference *ref = 0;
    FUN_14000ab60(handle, ref);
    ResolvedReference resolved(ref);
    FUN_140d09aa0(out, resolved.value, false);
    resolved.release();
  }
  out->SaveData(&this->shots, sizeof(this->shots));
  out->SaveData(&this->volleys, sizeof(this->volleys));
  out->SaveData(&this->remaining, sizeof(this->remaining));
  out->SaveData(&this->delay, sizeof(this->delay));
  out->SaveData(&this->mode, sizeof(this->mode));
  out->SaveData(&this->flags, sizeof(this->flags));
}
}   // namespace f4m_140711b50

// @f4 0x140711e60
namespace f4m_140711e60 {
// src: symbol map (BSFixedString); constructor and destructor are out of line
class BSFixedString
{
public:
    void FUN_141b41ca0();       // constructor (empty string)
    void FUN_141b41e60();       // destructor

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class TESObjectREFR;

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>::SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t size);

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    // src: reasoned name (slot 1, the save version being loaded)
    virtual uint8_t GetVersion() const;

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
    bool LoadFormID(uint32_t& formID);
    void FUN_140d06d40(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// stand-in: the base of IPackageDataAIWorldLocationHandle ahead of its IPackageData part
class IPackageDataAIWorldLocationHandleBase
{
public:
    virtual ~IPackageDataAIWorldLocationHandleBase();
};

// src: RTTI (IPackageDataAIWorldLocationHandle)
class IPackageDataAIWorldLocationHandle : public IPackageDataAIWorldLocationHandleBase, public IPackageData
{
};

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    IPackageData* GetByUID(uint8_t uid) const;

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CustomActorPackageData)
class CustomActorPackageData
{
public:
    void* m_vtable;                     // 00 (ActorPackageData)
    BGSPackageDataList PackageData;     // 08
    void* pProcedureExecState;          // 20
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

// src: symbol map (IBSTCreator<IAIWorldLocation>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 16, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a type name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1a0
};

// src: symbol map (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> AIWorldLocationFactory;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer() : m_pointer(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* pointer = other.m_pointer;
        T* old = m_pointer;
        if (pointer != old) {
            if (pointer)
                _InterlockedIncrement(&pointer->m_refCount);
            m_pointer = pointer;
            if (old && _InterlockedDecrement(&old->m_refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void FUN_140f3fa20(BGSLoadGameBuffer* buffer);                // constructor
    void FUN_140f3fa40();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void LoadGame(BGSLoadGameBuffer* buffer);

    float m_time;
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);   // slot 7
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> ProcedureTreeExecStateFactory;

extern const BSFixedString DAT_1458ceba8;      // type name of the travel exec state

// src: RTTI (BGSProcedureTravelExecState)
class BGSProcedureTravelExecState : public IProcedureTreeExecState
{
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t formID);

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (TESBoundObject)
class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (BSTEventSink<WeaponFiredEvent>)
class WeaponFiredEventSink
{
public:
    virtual ~WeaponFiredEventSink();
};

// src: reasoned name (reads a form ID and looks the form up)
template <class T>
inline T* LoadForm(BGSLoadGameBuffer* buffer)
{
    uint32_t formID = 0;
    buffer->LoadFormID(formID);
    return dynamic_cast<T*>(TESForm::GetFormByNumericID(formID));
}

// src: PC_PDB_2019 (BGSProcedureUseWeaponExecState)
class BGSProcedureUseWeaponExecState : public IProcedureTreeExecState, public WeaponFiredEventSink
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pLocation;                      // 10
    const IAIWorldLocation* pTargetLocation;                // 18
    BGSProcedureTravelExecState* pTravelExecState;          // 20
    TESBoundObject* pWeaponObject;                          // 28
    uint32_t uiWeaponType;                                  // 30
    BSPointerHandle<TESObjectREFR> hAttacker;               // 34
    BSPointerHandle<TESObjectREFR> hAttackTarget;           // 38
    uint32_t eUseWeaponStatus;                              // 3c
    float fUseItemTimer;                                    // 40
    int16_t sShotsToFire;                                   // 44
    int16_t sShotsFired;                                    // 46
    int16_t sVolleysFired;                                  // 48
    uint8_t ucPowerAttacks;                                 // 4a
    uint8_t ucNormalAttacks;                                // 4b
};

// src: PC_PDB_2019 0x140711e60
void BGSProcedureUseWeaponExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData)
{
    bool bhasLocation;
    apLoadGameBuffer->LoadDataEndian(&bhasLocation, sizeof(bhasLocation), sizeof(bhasLocation));
    if (bhasLocation) {
        BSFixedString string;
        string.FUN_141b41ca0();
        apLoadGameBuffer->FUN_140d06d40(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pLocation = location;
        string.FUN_141b41e60();
    }
    bool bhasTargetLocation;
    apLoadGameBuffer->LoadDataEndian(&bhasTargetLocation, sizeof(bhasTargetLocation), sizeof(bhasTargetLocation));
    if (bhasTargetLocation) {
        BSFixedString string;
        string.FUN_141b41ca0();
        apLoadGameBuffer->FUN_140d06d40(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pTargetLocation = location;
        string.FUN_141b41e60();
    }
    bool btravelExecState;
    apLoadGameBuffer->LoadDataEndian(&btravelExecState, sizeof(btravelExecState), sizeof(btravelExecState));
    if (btravelExecState) {
        IProcedureTreeExecState* state = 0;
        IBSTCreator<IProcedureTreeExecState>* creator = BSTSingletonImplicit<ProcedureTreeExecStateFactory>::QInstance().GetCreator(DAT_1458ceba8);
        if (creator)
            state = creator->Create();
        pTravelExecState = static_cast<BGSProcedureTravelExecState*>(state);
        pTravelExecState->LoadGame(apLoadGameBuffer, apCustomData);
    }
    pWeaponObject = LoadForm<TESBoundObject>(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&uiWeaponType, sizeof(uiWeaponType), sizeof(uiWeaponType));
    apLoadGameBuffer->LoadFormID(hAttacker);
    apLoadGameBuffer->LoadFormID(hAttackTarget);
    apLoadGameBuffer->LoadDataEndian(&sShotsToFire, sizeof(sShotsToFire), sizeof(sShotsToFire));
    apLoadGameBuffer->LoadDataEndian(&sShotsFired, sizeof(sShotsFired), sizeof(sShotsFired));
    apLoadGameBuffer->LoadDataEndian(&sVolleysFired, sizeof(sVolleysFired), sizeof(sVolleysFired));
    apLoadGameBuffer->LoadDataEndian(&fUseItemTimer, sizeof(fUseItemTimer), sizeof(fUseItemTimer));
    apLoadGameBuffer->LoadDataEndian(&ucNormalAttacks, sizeof(ucNormalAttacks), sizeof(ucNormalAttacks));
    apLoadGameBuffer->LoadDataEndian(&ucPowerAttacks, sizeof(ucPowerAttacks), sizeof(ucPowerAttacks));
    eUseWeaponStatus = 0;
}
}   // namespace f4m_140711e60
