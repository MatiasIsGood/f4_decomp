// src/f4staging/f4blk_140720000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "BSTSingletonImplicit.h"

// @f4 0x140721020
namespace f4m_140721020 {
// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (MemoryManager::UpdateInitState)
void FUN_141b0f450(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

// src: reasoned name (the memory manager singleton, created on first use)
__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// stand-in: the first package data type of the template (a 32-bit value at +0x10)
class PackageDataValue : public IPackageData
{
public:
    uint8_t pad08[0x10 - 0x08];
    uint32_t uiValue;                   // 10
};

// stand-in: the second package data type of the template (flag bits at +0x08)
class PackageDataFlags : public IPackageData
{
public:
    uint64_t uiFlags;                   // 08
};

class PackageLocation;

// stand-in: the base ahead of the location data's IPackageData part
class BGSPackageDataLocationBase
{
public:
    virtual ~BGSPackageDataLocationBase();
};

// stand-in: the location package data (IPackageData part at +0x08, the location at +0x18)
class BGSPackageDataLocation : public BGSPackageDataLocationBase, public IPackageData
{
public:
    uint8_t pad10[0x18 - 0x10];
    PackageLocation* pLocation;         // 18
};

// src: PC_PDB_2019 (PACK_LOC_TYPE)
enum PACK_LOC_TYPE
{
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    // src: symbol map (PackageLocation::PackageLocation); out of line
    PackageLocation* FUN_1407264f0();
    void SetLocType(PACK_LOC_TYPE aeType);

    uint8_t pad00[0x20];
};

// src: symbol map (IBSTCreator<IPackageData>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 256, BSTSingletonImplicit>)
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
        BSCRC32::GenerateCRC(hash, (uint64_t)key.pData, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (creates an object of the type registered for a name)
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
    Entry* m_entries;           // 1820
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, BSTSingletonImplicit> PackageDataFactory;

// src: reasoned name (creates a package data object of a registered type)
inline IPackageData* CreatePackageData(const BSFixedString& arTypeName)
{
    IPackageData* pData = 0;
    IBSTCreator<IPackageData>* pCreator = BSTSingletonImplicit<PackageDataFactory>::QInstance().GetCreator(arTypeName);
    if (pCreator)
        pData = pCreator->Create();
    return pData;
}

// the registered type names of the three package data objects
extern const BSFixedString DAT_145a02fb0;
extern const BSFixedString DAT_145a02fb8;
extern const BSFixedString DAT_145a02fc8;

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    uint8_t Add(IPackageData* apData, uint8_t auiUID);
    void DeleteData();

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: PC_PDB_2019 (TESCustomPackageData)
class TESCustomPackageData : public TESPackageData
{
public:
    void InitWaitForDialoguePackageData();

    BGSPackageDataList Data;            // 08
    void* pProcedureTree;               // 20
    void* spNameMap;                    // 28
    void* pTemplateParent;              // 30
    uint16_t iVersion;                  // 38
    bool bAlwaysRecheckConditions;      // 3a
};

// src: PC_PDB_2019 0x140721020
void TESCustomPackageData::InitWaitForDialoguePackageData()
{
    PackageDataValue* pValue = static_cast<PackageDataValue*>(CreatePackageData(DAT_145a02fb0));
    pValue->uiValue = 0;
    PackageDataFlags* pFlags = static_cast<PackageDataFlags*>(CreatePackageData(DAT_145a02fb8));
    pFlags->uiFlags |= 2;
    BGSPackageDataLocation* pLocationData = static_cast<BGSPackageDataLocation*>(CreatePackageData(DAT_145a02fc8));
    void* pMemory = GetMemoryManager().Allocate(sizeof(PackageLocation), 0, false);
    PackageLocation* pLocation = pMemory ? static_cast<PackageLocation*>(pMemory)->FUN_1407264f0() : 0;
    pLocation->SetLocType((PACK_LOC_TYPE)2);
    pLocationData->pLocation = pLocation;
    Data.DeleteData();
    Data.Add(pValue, 0);
    Data.Add(pFlags, 1);
    Data.Add(pLocationData, 2);
}
}   // namespace f4m_140721020

// @f4 0x140721260
namespace f4m_140721260 {
// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    // src: symbol map (BSFixedString::BSFixedString(const char*)); out of line
    BSFixedString* FUN_141b41d40(const char* apString);
    // src: symbol map (BSFixedString::~BSFixedString); out of line
    void FUN_141b41e60();

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, N, BSTSingletonImplicit>)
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

    // src: reasoned name (the creator registered for a name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    // src: symbol map (BSTFactoryManager::GetFactory)
    const Creator* GetFactory(const Key& key);

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 20 + N * 0x18
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class IPackageData;

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    uint8_t Add(IPackageData* apData, uint8_t auiUID);

    uint8_t pad00[0x18];
};

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// stand-in: a package data holding a float at +0x10 (the radii)
class PackageDataFloat : public IPackageData
{
public:
    uint8_t pad08[0x10 - 0x08];
    float fValue;                       // 10
};

// stand-in: a package data holding flag bits at +0x08
class PackageDataFlags : public IPackageData
{
public:
    uint64_t uiFlags;                   // 08
};

class TESObjectREFR;
class Actor;
class TESQuest;
class IAIWorldLocation;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_handle(other.m_handle) {}
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}
    Handle m_handle;
};

// src: PC_PDB_2019 (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(BSPointerHandle<TESObjectREFR> ahRef);
};

// stand-in: the base ahead of the target package data's IPackageData part
class PackageDataTargetBase
{
public:
    virtual ~PackageDataTargetBase();
};

// stand-in: the target package data (IPackageData part at +0x08, the target at +0x18)
class PackageDataTarget : public PackageDataTargetBase, public IPackageData
{
public:
    uint8_t pad10[0x18 - 0x10];
    PackageTarget* pTarget;             // 18
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;                // 00
    char cPackType;                     // 04
    uint8_t pad05[0x10 - 0x05];
};

// src: PC_PDB_2019 (TESPackage)
class TESPackage
{
public:
    uint8_t pad00[0x20];
    PACKAGE_DATA PackData;              // 20
    uint8_t pad30[0x70 - 0x30];
    TESQuest* pOwnerQuest;              // 70
};

// stand-in: the running package instance data (its data list at +0x08)
class ActorPackageData
{
public:
    virtual ~ActorPackageData();
    BGSPackageDataList Data;            // 08
};

// src: symbol map (AIProcess)
class AIProcess
{
public:
    // src: symbol map (AIProcess::GetPackageThatIsRunning)
    TESPackage* FUN_140e2a710();
    ActorPackageData* GetInstanceDataThatIsRunning();
};

// src: symbol map (TESObjectREFR)
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    uint8_t pad00[0x300];
    AIProcess* pCurrentProcess;         // 300
};

// src: symbol map (AIWorldLocationContext)
class AIWorldLocationContext
{
public:

    Actor* pActor;                      // 00
    const BGSPackageDataList* pData;    // 08
    TESQuest* pQuest;                   // 10
};

// src: symbol map (IAIWorldLocationHandle)
class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext& arContext) const;
};

// src: RTTI (IPackageDataAIWorldLocationHandle)
class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData
{
};

// src: symbol map (BGSPackageDataLocationWrapper)
class BGSPackageDataLocationWrapper : public IPackageDataAIWorldLocationHandle
{
public:
    // src: symbol map (BGSPackageDataLocationWrapper::BGSPackageDataLocationWrapper); out of line
    BGSPackageDataLocationWrapper* FUN_1406a9f80(const IAIWorldLocation* apLocation);

    uint8_t pad10[0x18 - 0x10];
};

// src: symbol map (operator new)
void* FUN_1400030d0(size_t size);

// src: symbol map (IProcedure)
class IProcedure
{
public:
    virtual ~IProcedure();
    virtual void vp01();
    virtual void vp02();
    virtual void vp03();
    virtual void vp04();
    virtual void vp05();
    virtual void vp06();
    virtual void vp07();
    virtual void vp08();
    virtual void vp09();
    virtual void vp0a();
    virtual void vp0b();
    virtual void vp0c();
    virtual void vp0d();
    virtual void vp0e();
    virtual void vp0f();
    virtual void vp10();
    // src: reasoned name (slot 17, the number of parameters of the procedure)
    virtual uint32_t GetParameterCount() const;
    virtual void vp12();
    virtual void vp13();
    virtual void vp14();
    virtual void vp15();
    virtual void vp16();
    virtual void vp17();
    virtual void vp18();
    virtual void vp19();
    virtual void vp1a();
    virtual void vp1b();
    virtual void vp1c();
    virtual void vp1d();
    virtual void vp1e();
    virtual void vp1f();
    virtual void vp20();
    virtual void vp21();
    // src: reasoned name (slot 34, sets or clears flag bit 0 at +0x28)
    virtual void SetFlag0(bool abSet);
};

// src: symbol map (BGSProcedureBase)
class BGSProcedureBase : public IProcedure
{
public:
    // src: symbol map (BGSProcedureBase::ParameterArray)
    class ParameterArray
    {
    public:
        void SetPointerMode(const BGSPackageDataList& arData);
        void SetIndexMode(const BGSPackageDataList& arData);
        void PresizeAndNull(uint32_t auiSize);
        void SetParam(uint32_t auiIndex, IPackageData* apData);

        uint8_t pad00[0x18];
    };

    ParameterArray Parameters;          // 08
};

// src: symbol map (BGSProcedureFollowTo)
class BGSProcedureFollowTo : public BGSProcedureBase
{
public:
    uint8_t pad20[0x38 - 0x20];
    bool bProtectLeader;                // 38
};

// src: symbol map (IProcedureTreeItem)
class IProcedureTreeItem
{
public:
    virtual ~IProcedureTreeItem();
};

// src: symbol map (BGSProcedureTreeProcedure)
class BGSProcedureTreeProcedure : public IProcedureTreeItem
{
public:
    void SetProcedure(IProcedure* apProcedure);
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit> ProcedureFactory;
typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeItem>, 32, BSTSingletonImplicit> ProcedureTreeItemFactory;
typedef BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, BSTSingletonImplicit> PackageDataFactory;

// src: reasoned name (creates a procedure of a registered type)
inline IProcedure* CreateProcedure(const BSFixedString& arTypeName)
{
    IProcedure* pProcedure = 0;
    const IBSTCreator<IProcedure>* pCreator = BSTSingletonImplicit<ProcedureFactory>::QInstance().GetFactory(arTypeName);
    if (pCreator)
        pProcedure = pCreator->Create();
    return pProcedure;
}

// src: reasoned name (creates a procedure tree item of a registered type)
inline IProcedureTreeItem* CreateProcedureTreeItem(const BSFixedString& arTypeName)
{
    IProcedureTreeItem* pItem = 0;
    IBSTCreator<IProcedureTreeItem>* pCreator = BSTSingletonImplicit<ProcedureTreeItemFactory>::QInstance().GetCreator(arTypeName);
    if (pCreator)
        pItem = pCreator->Create();
    return pItem;
}

// src: reasoned name (creates a package data object of a registered type)
inline IPackageData* CreatePackageData(const BSFixedString& arTypeName)
{
    IPackageData* pData = 0;
    IBSTCreator<IPackageData>* pCreator = BSTSingletonImplicit<PackageDataFactory>::QInstance().GetCreator(arTypeName);
    if (pCreator)
        pData = pCreator->Create();
    return pData;
}

// the registered type names of the tree item and package data objects
extern const BSFixedString DAT_1458cd130;     // a procedure leaf
extern const BSFixedString DAT_145a03020;     // target data
extern const BSFixedString DAT_145a02fb0;     // float data
extern const BSFixedString DAT_145a02fb8;     // flag data

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: PC_PDB_2019 (TESCustomPackageData)
class TESCustomPackageData : public TESPackageData
{
public:
    void CreateEscortFollowerPackage(Actor& arLeader, const IPackageDataAIWorldLocationHandle* apDestination, float afMinRadius, float afMaxRadius, bool abRideHorse, bool abProtectLeader);

    BGSPackageDataList Data;                // 08
    IProcedureTreeItem* pProcedureTree;     // 20
    void* spNameMap;                        // 28
    TESPackage* pTemplateParent;            // 30
    uint16_t iVersion;                      // 38
    bool bAlwaysRecheckConditions;          // 3a
};

// src: PC_PDB_2019 0x140721260
void TESCustomPackageData::CreateEscortFollowerPackage(Actor& arLeader, const IPackageDataAIWorldLocationHandle* apDestination, float afMinRadius, float afMaxRadius, bool abRideHorse, bool abProtectLeader)
{
    BSFixedString strFollowTo;
    IProcedure* pFollowTo = CreateProcedure(*strFollowTo.FUN_141b41d40("FollowTo"));
    strFollowTo.FUN_141b41e60();
    BGSProcedureTreeProcedure* pItem = static_cast<BGSProcedureTreeProcedure*>(CreateProcedureTreeItem(DAT_1458cd130));
    pTemplateParent = 0;
    iVersion = 0;
    pItem->SetProcedure(pFollowTo);
    pProcedureTree = pItem;
    pFollowTo->SetFlag0(true);

    PackageDataTarget* pTargetData = static_cast<PackageDataTarget*>(CreatePackageData(DAT_145a03020));
    PackageTarget* pTarget = pTargetData->pTarget;
    pTarget->SetTargType((PACK_TARG_TYPE)0);
    pTarget->SetTargReference(arLeader.GetHandle());
    Data.Add(pTargetData, 0xFF);

    BGSPackageDataLocationWrapper* pDestination = 0;
    if (apDestination) {
        AIProcess* pProcess = arLeader.pCurrentProcess;
        if (pProcess) {
            TESPackage* pPackage = pProcess->FUN_140e2a710();
            if (pPackage && pPackage->PackData.cPackType == 0x12) {
                ActorPackageData* pInstance = pProcess->GetInstanceDataThatIsRunning();
                AIWorldLocationContext locContext;
                locContext.pActor = &arLeader;
                locContext.pData = &pInstance->Data;
                locContext.pQuest = pPackage->pOwnerQuest;
                const IAIWorldLocation* pLocation = apDestination->AllocateLocation(locContext);
                void* pMemory = FUN_1400030d0(sizeof(BGSPackageDataLocationWrapper));
                if (pMemory)
                    pDestination = static_cast<BGSPackageDataLocationWrapper*>(pMemory)->FUN_1406a9f80(pLocation);
                Data.Add(pDestination, 0xFF);
            }
        }
    }

    PackageDataFloat* pMinRadius = static_cast<PackageDataFloat*>(CreatePackageData(DAT_145a02fb0));
    pMinRadius->fValue = afMinRadius;
    Data.Add(pMinRadius, 0xFF);
    PackageDataFloat* pMaxRadius = static_cast<PackageDataFloat*>(CreatePackageData(DAT_145a02fb0));
    pMaxRadius->fValue = afMaxRadius;
    Data.Add(pMaxRadius, 0xFF);
    PackageDataFlags* pFlags1 = static_cast<PackageDataFlags*>(CreatePackageData(DAT_145a02fb8));
    pFlags1->uiFlags &= ~2;
    Data.Add(pFlags1, 0xFF);
    PackageDataFlags* pRideHorse = static_cast<PackageDataFlags*>(CreatePackageData(DAT_145a02fb8));
    pRideHorse->uiFlags = abRideHorse ? (pRideHorse->uiFlags | 2) : (pRideHorse->uiFlags & ~2);
    Data.Add(pRideHorse, 0xFF);
    PackageDataFlags* pFlags3 = static_cast<PackageDataFlags*>(CreatePackageData(DAT_145a02fb8));
    pFlags3->uiFlags &= ~2;
    Data.Add(pFlags3, 0xFF);

    BGSProcedureFollowTo* pProcedure = static_cast<BGSProcedureFollowTo*>(pFollowTo);
    pProcedure->bProtectLeader = abProtectLeader;
    pProcedure->Parameters.SetPointerMode(Data);
    pProcedure->Parameters.PresizeAndNull(pFollowTo->GetParameterCount());
    pProcedure->Parameters.SetParam(0, pTargetData);
    pProcedure->Parameters.SetParam(1, pDestination);
    pProcedure->Parameters.SetParam(2, pMinRadius);
    pProcedure->Parameters.SetParam(3, pMaxRadius);
    pProcedure->Parameters.SetParam(4, pFlags1);
    pProcedure->Parameters.SetParam(5, pRideHorse);
    pProcedure->Parameters.SetParam(6, pFlags3);
    pProcedure->Parameters.SetIndexMode(Data);
}
}   // namespace f4m_140721260

// @f4 0x1407218e0
namespace f4m_1407218e0 {
// A package: slot 17 (vtable offset 0x88) gives its type value, slot 34 (vtable offset 0x110) initialises it.
class F18E0Package {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual uint32_t GetTypeValue();  // 17
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Initialize(bool unk);  // 34

    char data[0x08];   // 08 (the package data)
};

// A package factory: slot 1 makes a package.
class F18E0PackageFactory {
public:
    virtual void Unk00();
    virtual F18E0Package* Create();  // 1
};

// A procedure object made by a factory.
class F18E0Procedure;

// A procedure factory: slot 1 makes a procedure.
class F18E0ProcedureFactory {
public:
    virtual void Unk00();
    virtual F18E0Procedure* Create();  // 1
};

// One procedure registry entry (24 bytes): its key, factory and chain link.
struct F18E0Entry {
    const void* key;                   // 00
    F18E0ProcedureFactory* factory;    // 08
    F18E0Entry* next;                  // 10
};

// The procedure registry: a scatter table with inline storage.
struct F18E0Registry {
    char unk000[0x0C];          // 000
    uint32_t capacity;          // 00C
    char unk010[0x08];          // 010
    F18E0Entry* sentinel;       // 018
    char unk020[0x300];         // 020
    F18E0Entry* entries;        // 320
};

// A pooled name.
struct F18E0Name {
    const void* data;
};

// A pooled string handle (BSFixedString).
struct ConditionString {
    void* handle;   // 00
};

// The flee procedure holder.
struct F18E0Holder {
    char unk00[0x20];               // 00
    F18E0Procedure* procedure;      // 20
    char unk28[0x08];               // 28
    void* unk30;                    // 30
    uint16_t unk38;                 // 38
};

extern F18E0Name DAT_1458cd130;  // the flee procedure's registered name

ConditionString* FUN_141b41d40(ConditionString* string, const char* text);  // BSFixedString's constructor from text
void FUN_141b41e60(ConditionString* string);                             // BSFixedString's destructor
void* FUN_140012080();                                                           // the package factory registry
F18E0PackageFactory* FUN_140011bc0(void* registry, const ConditionString& name);       // the package factory for a name
F18E0Registry* FUN_1406bf210();                                                  // the procedure registry
void FUN_141b10830(uint32_t* result, const void* key, uint32_t seed);           // hashes a key
void FUN_140705ea0(F18E0Procedure* procedure, F18E0Package* package);            // sets the procedure's package
void FUN_1406c0bd0(void* data, uint32_t typeValue);                              // sets up the package data
void FUN_1406c0cb0(void* data, uint32_t index, uint8_t slot);                    // maps a data entry to a slot

// Makes a package with the factory registered under a name, or returns NULL.
inline F18E0Package* F18E0MakePackage(const ConditionString& name)
{
    F18E0Package* package = NULL;
    F18E0PackageFactory* factory = FUN_140011bc0(FUN_140012080(), name);
    if (factory) {
        package = factory->Create();
    }
    return package;
}

// The registry entry filed under a key, or NULL.
__forceinline F18E0Entry* F18E0Find(F18E0Registry* registry, const F18E0Name& key)
{
    F18E0Entry* found = NULL;
    uint32_t hash;
    FUN_141b10830(&hash, key.data, 0);
    F18E0Entry* entries = registry->entries;
    if (entries) {
        F18E0Entry* entry = &entries[hash & (registry->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key.data) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != registry->sentinel);
        }
    }
    return found;
}

// Makes a procedure through the factory registered under a name, or returns NULL.
__forceinline F18E0Procedure* F18E0MakeProcedure(const F18E0Name& name)
{
    F18E0Procedure* procedure = NULL;
    F18E0Entry* entry = F18E0Find(FUN_1406bf210(), name);
    if (entry && entry->factory) {
        procedure = entry->factory->Create();
    }
    return procedure;
}

// src: reasoned name (sets up the flee procedure; the real name is not known yet).
// Makes a "Flee" package and the flee procedure, ties them together and maps the package's data entries 0, 3, 4, 5,
// 8 and 10 to slots 0 to 5.
void FUN_1407218e0(F18E0Holder* holder)
{
    ConditionString name;
    F18E0Package* package = F18E0MakePackage(*FUN_141b41d40(&name, "Flee"));
    FUN_141b41e60(&name);
    F18E0Procedure* procedure = F18E0MakeProcedure(DAT_1458cd130);
    holder->unk30 = NULL;
    holder->unk38 = 0;
    FUN_140705ea0(procedure, package);
    holder->procedure = procedure;
    package->Initialize(true);
    FUN_1406c0bd0(package->data, package->GetTypeValue());
    FUN_1406c0cb0(package->data, 0, 0);
    FUN_1406c0cb0(package->data, 3, 1);
    FUN_1406c0cb0(package->data, 4, 2);
    FUN_1406c0cb0(package->data, 5, 3);
    FUN_1406c0cb0(package->data, 8, 4);
    FUN_1406c0cb0(package->data, 10, 5);
}
}   // namespace f4m_1407218e0

// @f4 0x140721a80
namespace f4m_140721a80 {
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}

template <class T> struct IBSTCreator {
  virtual ~IBSTCreator();
  virtual T *Create() const;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

// GetHandle fills the caller's handle and returns its address for SetTargReference.
extern ReferenceHandle *FUN_140411410(TESObjectREFR *, ReferenceHandle *);

enum PACK_TARG_TYPE { kReference = 0 };
class PackageTarget {
public:
  void SetTargType(PACK_TARG_TYPE aeType);
};

class IPackageData;
class BGSPackageDataList {
public:
  void DeleteData();
  unsigned char Add(IPackageData *apData, unsigned char aiUID);
  char data[24];
};

class IPackageData {
public:
  virtual ~IPackageData();
  unsigned __int64 flags;
};
class IAITarget {
public:
  virtual ~IAITarget();
};
class BGSPackageDataRef : public IAITarget, public IPackageData {
public:
  PackageTarget* Pointer;
};
class BGSPackageDataFloat : public IPackageData {
public:
  float Data;
};
class BGSPackageDataBool : public IPackageData {
public:
  void Set(bool value) {
    flags = value ? flags | 2ULL : flags & ~2ULL;
  }
};

// The handle argument arrives indirectly in the return slot of GetHandle.
extern void FUN_1407296f0(PackageTarget *self, const ReferenceHandle *ahRef);

template<class Key, class Creator, unsigned Count, template<class> class Singleton>
class BSTFactoryManager {
public:
  struct Entry {
    Key key;
    Creator *value;
    Entry *next;
  };
  void* allocator;
  unsigned reserved;
  unsigned capacity;
  unsigned freeCount, freeIndex;
  Entry *sentinel;
  Entry localBuckets[Count];
  Entry *entries;

  Entry *Find(const Key &name) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(name.pData), 0);
    Entry *const &table = entries;
    Entry *found = 0;
    if (table) {
      Entry *e = table + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key.pData == name.pData) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return found;
  }
};

extern const BSFixedString DAT_145a02fb0;
extern const BSFixedString DAT_145a03020;
extern const BSFixedString DAT_145a02fb8;
typedef BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, BSTSingletonImplicit> DataFactory;

class TESCustomPackageData {
public:
  virtual ~TESCustomPackageData();
  BGSPackageDataList Data;
  void InitFleePackageData(TESObjectREFR* apFleeFromRef, float afFleeDist, float afGoalRadius,
                           float afAvoidNodeRadius, bool abQuiet, bool abFaceFleeTarget);
};

template<class T> __forceinline T* CreatePackageData(const BSFixedString &key) {
  IPackageData *result = 0;
  DataFactory &factory = BSTSingletonImplicit<DataFactory>::QInstance();
  DataFactory::Entry *entry = factory.Find(key);
  if (entry && entry->value)
    result = entry->value->Create();
  return static_cast<T*>(result);
}

// src: PC_PDB_2019 0x140721a80
void TESCustomPackageData::InitFleePackageData(TESObjectREFR* apFleeFromRef, float afFleeDist, float afGoalRadius,
                           float afAvoidNodeRadius, bool abQuiet, bool abFaceFleeTarget) {
  BGSPackageDataRef* target = CreatePackageData<BGSPackageDataRef>(DAT_145a03020);
  BGSPackageDataFloat* distance = CreatePackageData<BGSPackageDataFloat>(DAT_145a02fb0);
  BGSPackageDataFloat* goal = CreatePackageData<BGSPackageDataFloat>(DAT_145a02fb0);
  BGSPackageDataFloat* avoid = CreatePackageData<BGSPackageDataFloat>(DAT_145a02fb0);
  BGSPackageDataBool* quiet = CreatePackageData<BGSPackageDataBool>(DAT_145a02fb8);
  BGSPackageDataBool* face = CreatePackageData<BGSPackageDataBool>(DAT_145a02fb8);

  PackageTarget* pTarget = target->Pointer;
  pTarget->SetTargType(kReference);
  ReferenceHandle handle;
  FUN_1407296f0(pTarget, FUN_140411410(apFleeFromRef, &handle));
  distance->Data = afFleeDist;
  goal->Data = afGoalRadius;
  avoid->Data = afAvoidNodeRadius;
  quiet->Set(abQuiet);
  face->Set(abFaceFleeTarget);

  Data.DeleteData();
  Data.Add(target, 0);
  Data.Add(goal, 1);
  Data.Add(avoid, 2);
  Data.Add(distance, 3);
  Data.Add(quiet, 4);
  Data.Add(face, 5);
}
}   // namespace f4m_140721a80

// @f4 0x140721ee0
namespace f4m_140721ee0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140721ee0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140721ee0

// @f4 0x140721f60
namespace f4m_140721f60 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140721f60(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140721f60
