// src/f4staging/f4blk_1414a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x1414a61c0
namespace f4m_1414a61c0 {
// Always true (a trivial override).
bool FUN_1414a61c0()
{
    return true;
}
}   // namespace f4m_1414a61c0

// @f4 0x1414a61d0
namespace f4m_1414a61d0 {
// src: PC_PDB_2019 0x1414a61d0
// BShkbHkxDB::ProjectDBData::ProjectDBData()

extern void* DAT_142db98a8[]; // ProjectDBData vtable (hkLoader)
extern void* DAT_142db9918[]; // ProjectDBData vtable (BSAnimationDBData)
extern char DAT_143827bd0;    // empty-table sentinel, unsigned short keys
extern char DAT_143827bd4;    // empty-table sentinel, BSFixedString keys
extern char DAT_1436f1284;    // empty-table sentinel, BSFixedString set

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator); // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void FUN_141b10d00(BSTArrayBase* base);               // BSTArrayBase::BSTArrayBase

struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Construct()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

struct BSTScatterTable
{
    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;   // +0x0c
    uint32_t free;       // +0x10
    uint32_t lastFree;   // +0x14
    const void* sentinel; // +0x18
    uint64_t allocatorPad;
    void* entries;       // +0x28

    void Construct(const void* emptySentinel)
    {
        capacity = 0;
        free = 0;
        lastFree = 0;
        sentinel = emptySentinel;
        entries = 0;
    }
};

// BSTSmallArray<LoadedBehavior, 1>: inline storage flag in the top bit of the capacity.
struct LoadedBehaviorSmallArray
{
    uint32_t capacityAndLocalFlag; // +0x00
    void* storage;                 // +0x08
    BSTArrayBase base;             // +0x10

    void Construct()
    {
        capacityAndLocalFlag = 0x80000000;
        FUN_141b10d00(&base);
    }
};

// hkArray: the top bit of the capacity marks storage the array does not own.
struct hkArray
{
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    void Construct()
    {
        m_data = 0;
        m_size = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

// A Havok reference-counted pointer; starts out empty.
struct hkRefPtr
{
    void* m_pntr;

    void Construct() { m_pntr = 0; }
};

struct SubgraphIdentifier
{
    uint64_t identifier;

    void FUN_1414a5bd0(); // SubgraphIdentifier::SubgraphIdentifier
};

struct ProjectDBData
{
    void** hkLoaderVtable;            // +0x00
    int32_t memSizeAndRefCount;       // +0x08
    hkArray loadedData;               // +0x10
    void** animationDBDataVtable;     // +0x20
    void* animationDBDataEntry;       // +0x28
    BSTScatterTable StateMachineTemplateMap; // +0x30
    HeapArray HandleA;                 // +0x60
    BSTScatterTable mNameToVariableID; // +0x78
    BSTScatterTable mNameToEventID;   // +0xa8
    HeapArray EventNamesA;             // +0xd8
    HeapArray PossibleStatesA;         // +0xf0
    BSTScatterTable SyncAnimEvents;   // +0x108
    SubgraphIdentifier Identifier;    // +0x138
    hkRefPtr spAnimationBindingSet;   // +0x140
    hkRefPtr spCharacterPropertyIdMap; // +0x148
    void* phkbProjectData;            // +0x150
    uint32_t uiLoadedState;           // +0x158
    hkRefPtr spLockedSetup;           // +0x160
    hkRefPtr spUnlockedSetup;         // +0x168
    hkRefPtr spGlobalTransitionData;  // +0x170
    LoadedBehaviorSmallArray UniqueBehaviorA; // +0x178
    bool bHasUserControlledClipGenerators; // +0x190

    ProjectDBData* FUN_1414a61d0();
};

ProjectDBData* ProjectDBData::FUN_1414a61d0()
{
    memSizeAndRefCount = 0xffff0001;
    loadedData.Construct();
    animationDBDataEntry = 0;
    hkLoaderVtable = DAT_142db98a8;
    animationDBDataVtable = DAT_142db9918;
    StateMachineTemplateMap.Construct(&DAT_143827bd0);
    HandleA.Construct();
    mNameToVariableID.Construct(&DAT_143827bd4);
    mNameToEventID.Construct(&DAT_143827bd4);
    EventNamesA.Construct();
    PossibleStatesA.Construct();
    SyncAnimEvents.Construct(&DAT_1436f1284);
    Identifier.FUN_1414a5bd0();
    spAnimationBindingSet.Construct();
    spCharacterPropertyIdMap.Construct();
    phkbProjectData = 0;
    uiLoadedState = 0;
    spLockedSetup.Construct();
    spUnlockedSetup.Construct();
    spGlobalTransitionData.Construct();
    UniqueBehaviorA.Construct();
    bHasUserControlledClipGenerators = false;
    return this;
}
}   // namespace f4m_1414a61d0

// @f4 0x1414a6680
namespace f4m_1414a6680 {
void* FUN_1414a6680(void* value)
{
    return value;
}
}   // namespace f4m_1414a6680

// @f4 0x1414a6690
namespace f4m_1414a6690 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class BSAnimationDBData;

namespace BSResource
{
template <class T>
class EntryDB;

template <class Traits, class DB>
struct EntryDBTraits
{
    struct CArgs;
};

template <class T, class Args>
class Entry;

template <class E, class DB>
class RHandleType
{
public:
    E* pEntry;
};
}

namespace BShkbHkxDB
{
struct DBTraits;

typedef BSResource::RHandleType<BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> > HandleT;
typedef BSTArray<HandleT, BSTArrayHeapAllocator> HandleArrayT;

class ProjectDBData
{
public:
    uint8_t pad0[0x60];
    HandleArrayT HandleA;
    uint8_t pad78[0x158 - 0x78];
    volatile long uiLoadedState;

    bool BeginPopulateHandles(HandleArrayT*& arpHandleA);
};

// src: PC_PDB_2019 0x1414a6690
bool ProjectDBData::BeginPopulateHandles(HandleArrayT*& arpHandleA)
{
    bool bResult = _InterlockedCompareExchange(&uiLoadedState, 1, 0) == 0;
    if (bResult)
    {
        arpHandleA = &HandleA;
    }
    else
    {
        arpHandleA = 0;
        unsigned int uiSpin = 0;
        while ((unsigned int)uiLoadedState < 2)
        {
            if (uiSpin < 10000)
            {
                ++uiSpin;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
    }
    return bResult;
}
}
}   // namespace f4m_1414a6690

// @f4 0x1414a6730
namespace f4m_1414a6730 {
uint32_t FUN_1414a6730(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x158);
    if (value1 != 1) {
        return value1;
    }
    _mm_mfence();
    *reinterpret_cast<uint32_t*>(arg1 + 0x158) = 2;
    return value1;
}
}   // namespace f4m_1414a6730

// @f4 0x1414a6750
namespace f4m_1414a6750 {
extern void (__stdcall *DAT_142c175b8)(unsigned long ms);

// src: PC_PDB_2019 0x1414a6750
namespace BShkbHkxDB {
struct hkxDBData { char pad[0x30]; };
struct ProjectDBData : hkxDBData {
    struct InitData {
        void* pStateMachineTemplateMap; void* pHandleA; void* pNameToVariableID; void* pNameToEventID;
        void* pEventNamesA; void* pPossibleStatesA; void* pSyncAnimEvents; void* pIdentifier;
        void* pspAnimationBindingSet; void* pspCharacterPropertyIdMap; void* pspLockedSetup;
        void* pspUnlockedSetup; void* pspGlobalTransitionData; void* pUniqueBehaviorA;
        void* pbHasUserControlledClipGenerators;
    };
    char StateMachineTemplateMap[0x30];
    char HandleA[0x18];
    char mNameToVariableID[0x30];
    char mNameToEventID[0x30];
    char EventNamesA[0x18];
    char PossibleStatesA[0x18];
    char SyncAnimEvents[0x30];
    char Identifier[8];
    char spAnimationBindingSet[8];
    char spCharacterPropertyIdMap[8];
    void* phkbProjectData;
    volatile unsigned int uiLoadedState;
    char pad2[4];
    char spLockedSetup[8];
    char spUnlockedSetup[8];
    char spGlobalTransitionData[8];
    char UniqueBehaviorA[0x18];
    bool bHasUserControlledClipGenerators;
    bool BeginInit(InitData& arInitData);
};

bool ProjectDBData::BeginInit(InitData& arInitData)
{
    bool won = _InterlockedCompareExchange((long*)&uiLoadedState, 3, 2) == 2;
    if (won) {
        arInitData.pStateMachineTemplateMap = StateMachineTemplateMap;
        arInitData.pHandleA = HandleA;
        arInitData.pNameToVariableID = mNameToVariableID;
        arInitData.pNameToEventID = mNameToEventID;
        arInitData.pEventNamesA = EventNamesA;
        arInitData.pPossibleStatesA = PossibleStatesA;
        arInitData.pSyncAnimEvents = SyncAnimEvents;
        arInitData.pIdentifier = Identifier;
        arInitData.pspAnimationBindingSet = spAnimationBindingSet;
        arInitData.pspCharacterPropertyIdMap = spCharacterPropertyIdMap;
        arInitData.pspLockedSetup = spLockedSetup;
        arInitData.pspUnlockedSetup = spUnlockedSetup;
        arInitData.pspGlobalTransitionData = spGlobalTransitionData;
        arInitData.pUniqueBehaviorA = UniqueBehaviorA;
        arInitData.pbHasUserControlledClipGenerators = &bHasUserControlledClipGenerators;
    } else {
        arInitData.pStateMachineTemplateMap = 0; arInitData.pHandleA = 0; arInitData.pNameToVariableID = 0;
        arInitData.pNameToEventID = 0; arInitData.pEventNamesA = 0; arInitData.pPossibleStatesA = 0;
        arInitData.pSyncAnimEvents = 0; arInitData.pIdentifier = 0; arInitData.pspAnimationBindingSet = 0;
        arInitData.pspCharacterPropertyIdMap = 0; arInitData.pspLockedSetup = 0; arInitData.pspUnlockedSetup = 0;
        arInitData.pspGlobalTransitionData = 0; arInitData.pUniqueBehaviorA = 0;
        arInitData.pbHasUserControlledClipGenerators = 0;
        unsigned int spins = 0;
        while (uiLoadedState < 4) {
            if (spins < 10000) {
                ++spins;
                DAT_142c175b8(0);
            } else {
                DAT_142c175b8(1);
            }
        }
    }
    return won;
}
}
}   // namespace f4m_1414a6750

// @f4 0x1414a68c0
namespace f4m_1414a68c0 {
uint32_t FUN_1414a68c0(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x158);
    if (value1 != 3) {
        return value1;
    }
    _mm_mfence();
    *reinterpret_cast<uint32_t*>(arg1 + 0x158) = 4;
    return value1;
}
}   // namespace f4m_1414a68c0

// @f4 0x1414a68e0
namespace f4m_1414a68e0 {
extern char DAT_145adfae0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1414a68e0() const;
};

const void* BGSProcedureRangeExecState::FUN_1414a68e0() const
{
    return &DAT_145adfae0;
}
}   // namespace f4m_1414a68e0

// @f4 0x1414a68f0
namespace f4m_1414a68f0 {
extern "C" bool FUN_1414a5e80(void* self);
extern "C" void* FUN_1414ff3b0(void* global);
extern "C" void* FUN_141748eb0(void* source, void* type, uint32_t flags);

extern "C" uint8_t DAT_145b069e0[];

// The reference-counted object stored at 0x130.  src: reasoned name
union RefWord
{
    volatile long m_iWord;              // 0x08
    struct
    {
        unsigned short m_uRefCount;    // 0x08
        unsigned short m_uFlags;       // 0x0a
    };
};

struct RefTarget
{
    uint8_t m_auGap00[8];
    RefWord m_uRefWord;           // 0x08
    uint8_t m_auGap0c[0x1c];
    uint8_t m_uState28;           // 0x28
};

// src: reasoned name — atomically increments the low 16 bits, preserving the high 16.
inline void IncrementRef(volatile long* word)
{
    long old;
    long next;
    do
    {
        old = *word;
        next = (old & ~0xFFFF) | ((old + 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, next, old) != old);
}

// The object being resolved.  src: reasoned name
struct Resolver
{
    uint8_t m_auGap00[8];
    void* m_pField08;       // 0x08
    uint8_t m_auGap10[0x120];
    RefTarget* m_pField130; // 0x130
};

// src: reasoned name — resolves and references the target of the resolver.
bool FUN_1414a68f0(Resolver* self)
{
    bool ok = FUN_1414a5e80(self);
    if (ok)
    {
        void* source = self->m_pField08;
        RefTarget* target;
        if (source)
            target = (RefTarget*)FUN_141748eb0(source,
                                                FUN_1414ff3b0(DAT_145b069e0), 0);
        else
            target = NULL;

        self->m_pField130 = target;
        if (target)
        {
            if (target->m_uRefWord.m_uFlags != 0)
                IncrementRef(&target->m_uRefWord.m_iWord);

            self->m_pField130->m_uState28 = 2;
            return true;
        }
    }
    return ok;
}
}   // namespace f4m_1414a68f0

// @f4 0x1414a69b0
namespace f4m_1414a69b0 {
struct Object;

struct Object
{
	char pad00[0x108];
	unsigned __int64 u108;
};

extern unsigned __int64 DAT_143827b70;
unsigned __int64 FUN_141b7cd40(Object*, unsigned int, unsigned __int64, unsigned __int64);

Object* FUN_1414a69b0(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = FUN_141b7cd40(apThis, 0x104, auiArg1, DAT_143827b70);
	apThis->u108 = r0;
	return apThis;
}
}   // namespace f4m_1414a69b0

// @f4 0x1414a69f0
namespace f4m_1414a69f0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

namespace BSResource
{
    class Location;

    class IEntryDB
    {
    public:
        uint8_t unk00[0x100];
        Location* locationRoot; // 0x100
    };

    void GetLocationRoot(Location*& root, bool allowCreate);
    void RegisterDBForExtension(uint32_t ext, IEntryDB* db);
}

namespace AnimationSystemUtils
{
    void BSAnimationInitSDM();
}

extern BSResource::IEntryDB* DAT_1438ccfd0;
extern uint8_t DAT_145adfe60[];
extern uint32_t DAT_145adfaec;
extern uint32_t DAT_145adfafc;
extern uint32_t DAT_145adfb0c;

BSResource::IEntryDB* FUN_1414a94a0(void* buffer);

namespace BShkbHkxDB
{
    // src: PC_PDB_2019 0x1414a69f0
    void InitSDM()
    {
        AllocationContextScope scope;
        scope.Enter(0x73);

        BSResource::Location* proot = 0;
        BSResource::GetLocationRoot(proot, false);

        BSResource::IEntryDB* db = DAT_1438ccfd0;
        if (!db)
        {
            db = FUN_1414a94a0(DAT_145adfe60);
            DAT_1438ccfd0 = db;
        }
        db->locationRoot = proot;

        BSResource::RegisterDBForExtension(DAT_145adfaec, DAT_1438ccfd0);
        BSResource::RegisterDBForExtension(DAT_145adfafc, DAT_1438ccfd0);
        BSResource::RegisterDBForExtension(DAT_145adfb0c, DAT_1438ccfd0);
        AnimationSystemUtils::BSAnimationInitSDM();

        scope.Leave();
    }
}
}   // namespace f4m_1414a69f0

// @f4 0x1414a6ab0
namespace f4m_1414a6ab0 {
struct HandleEntry;

extern int DAT_145adfaec;
extern int DAT_145adfb0c;

struct Manager_1414a6ab0
{
    virtual void unk00(int arg);
};

extern HandleEntry* DAT_1438ccfd0;

void FUN_141b7d3d0(int key, uint64_t* value);
void FUN_1414a8740(void*, void*);
void FUN_1414aeb10();

void FUN_1414a6ab0()
{
    uint64_t value;
    char* ptr;
    FUN_141b7d3d0(DAT_145adfaec, &value);
    FUN_141b7d3d0(DAT_145adfb0c, &value);

    uint64_t count = 0x20;
    ptr = (char*)(*reinterpret_cast<Manager_1414a6ab0**>(&DAT_1438ccfd0)) + 0x100;
    void* object = ptr + 0x22600;

    for (; count != 0; --count)
        FUN_1414a8740(object, &ptr);

    Manager_1414a6ab0* manager = (*reinterpret_cast<Manager_1414a6ab0**>(&DAT_1438ccfd0));
    if (manager != 0)
    {
        manager->unk00(0);
        (*reinterpret_cast<Manager_1414a6ab0**>(&DAT_1438ccfd0)) = 0;
    }
    FUN_1414aeb10();
}
}   // namespace f4m_1414a6ab0

// @f4 0x1414a6b80
namespace f4m_1414a6b80 {
// src: PC_PDB_2019 0x1414a6b80

class BSAnimationDBData;

namespace BSResource {
enum ErrorCode { RC_OK = 0, RC_NOT_FOUND = 1, RC_PENDING = 6 };

const char* PrepareName(char* apBuffer, unsigned int auiSize, const char* apName, const char* apExtension);

template <class Traits> class EntryDB;

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs;
};

template <class T, class Args>
class Entry;

template <class E, class DB>
class RHandleType {
public:
    RHandleType& operator=(E* apEntry);
    E* pEntry;
};
}

namespace BShkbHkxDB {
struct DBTraits {
    class ArgsType;
};

typedef BSResource::EntryDB<DBTraits> DB;
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<DBTraits, DB>::CArgs> EntryType;
typedef BSResource::RHandleType<EntryType, DB> HandleType;

BSResource::ErrorCode Request(const char* apNameText, HandleType& arResult, bool abCreateIfNotExist,
                              unsigned int auiPriority, const DBTraits::ArgsType& arArgs);
}

namespace BSResource {
template <>
class EntryDB<BShkbHkxDB::DBTraits> {
public:
    ErrorCode Request(const char* apName, BShkbHkxDB::HandleType& arResult, bool abCreateIfNotExist,
                      unsigned int auiPriority, const BShkbHkxDB::DBTraits::ArgsType& arArgs);
};
}

extern BShkbHkxDB::DB* DAT_1438ccfd0;
extern const char* DAT_143827b70;

// A name buffer and the prepared name in it.
struct PreparedName1414a6b80 {
    char acBuffer[0x104];
    const char* pName;
};

// Requests an animation file: first under its prepared name, then as given; failures clear the handle.
BSResource::ErrorCode BShkbHkxDB::Request(const char* apNameText, HandleType& arResult, bool abCreateIfNotExist,
                                          unsigned int auiPriority, const DBTraits::ArgsType& arArgs)
{
    BSResource::ErrorCode eResult = BSResource::RC_NOT_FOUND;
    if (apNameText && *apNameText) {
        PreparedName1414a6b80 kName;
        kName.pName = BSResource::PrepareName(kName.acBuffer, 0x104, apNameText, DAT_143827b70);
        eResult = DAT_1438ccfd0->Request(kName.pName, arResult, abCreateIfNotExist, auiPriority, arArgs);
        if (eResult == BSResource::RC_NOT_FOUND)
            eResult = DAT_1438ccfd0->Request(apNameText, arResult, abCreateIfNotExist, auiPriority, arArgs);
        if (eResult != BSResource::RC_OK && eResult != BSResource::RC_PENDING)
            arResult = 0;
    }
    return eResult;
}
}   // namespace f4m_1414a6b80

// @f4 0x1414a6c70
namespace f4m_1414a6c70 {
class BSAnimationDBData;
namespace BShkbHkxDB
{
    struct DBTraits
    {
        // src: PC_PDB_2019 (BShkbHkxDB::DBTraits::ArgsType, 16 bytes)
        class ArgsType
        {
        public:
            bool* pLoadedToken;
            BSFixedString DBDataType;
        };
    };
}

namespace BSResource
{
    // Result of a resource request. // src: PC_PDB_2019 (enum name); the values are reasoned from the callers.
    enum ErrorCode
    {
        RC_OK = 0,
        RC_INVALID_ID = 1,
        RC_FAILED = 6
    };

    // A file name and extension, as two 32-bit keys. // src: PC_PDB_2019 (BSResource::FileID)
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // A file and its directory. // src: PC_PDB_2019 (BSResource::ID, 12 bytes)
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    struct EntryBase
    {
    };

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    template <class T_DBTraits>
    class EntryDB;

    typedef Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs> HkxEntry;

    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        RHandleType& operator=(T_Entry* apEntry);

        T_Entry* pEntry;
    };

    typedef RHandleType<HkxEntry, EntryDB<BShkbHkxDB::DBTraits> > HkxHandle;
}

extern void (*DAT_1436d8c38)();
namespace BShkbHkxDB
{
    BSResource::ErrorCode Request(const BSResource::ID& arID, BSResource::HkxHandle& arResult, bool abAllowSearch,
        unsigned int auiPriority, const DBTraits::ArgsType& arArgs);
}

namespace BSResource
{
    template <class T_Traits>
    struct EntryDBBase
    {
    private:
        friend ErrorCode BShkbHkxDB::Request(const ID&, HkxHandle&, bool, unsigned int, const BShkbHkxDB::DBTraits::ArgsType&);
        ErrorCode Request(const char* apName, const ID& arID, HkxHandle& arResult, bool abAllowSearch,
            unsigned int auiPriority, const BShkbHkxDB::DBTraits::ArgsType& arArgs);
    public:
        ErrorCode Request(const ID& arID, HkxHandle& arResult, bool abAllowSearch, unsigned int auiPriority,
            const BShkbHkxDB::DBTraits::ArgsType& arArgs)
        {
            ErrorCode eResult = Request(0, arID, arResult, abAllowSearch, auiPriority, arArgs);
            if (eResult == RC_FAILED)
                DAT_1436d8c38();
            return eResult;
        }
    };

    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        static EntryDB* QInstance();
    };
}

// BSResource::EntryDB<BShkbHkxDB::DBTraits>::pinstanceS
extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* DAT_1438ccfd0;
// void (*instance)(): hook called when a request fails
extern void (*DAT_1436d8c38)();

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return DAT_1438ccfd0;
    }
}

// src: PC_PDB_2019 0x1414a6c70
BSResource::ErrorCode BShkbHkxDB::Request(const BSResource::ID& arID, BSResource::HkxHandle& arResult, bool abAllowSearch,
    unsigned int auiPriority, const DBTraits::ArgsType& arArgs)
{
    BSResource::ErrorCode eResult = BSResource::RC_INVALID_ID;
    if (!((((unsigned __int64)arID.uiExt << 32) | arID.uiFile) == 0 && arID.uiDir == 0))
    {
        eResult = BSResource::EntryDB<DBTraits>::QInstance()->Request(arID, arResult, abAllowSearch, auiPriority, arArgs);
        if (eResult != BSResource::RC_OK && eResult != BSResource::RC_FAILED)
            arResult = 0;
    }
    return eResult;
}
}   // namespace f4m_1414a6c70

// @f4 0x1414a6f00
namespace f4m_1414a6f00 {
extern void* DAT_1438ccfd0;

void FUN_140128780(void*, uint32_t);

void FUN_1414a6f00(uint8_t value)
{
    FUN_140128780(DAT_1438ccfd0, value);
}
}   // namespace f4m_1414a6f00

// @f4 0x1414a6f20
namespace f4m_1414a6f20 {
enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_LOW = 0
};

struct QueuedFile;

struct BShkbHkxDB_QueuedHandles {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    volatile uint32_t queueState;
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
    void* pArg;
    void* pCallback;
};

extern const void* const DAT_142db9938[];
extern const void* const DAT_142db99f0[];
extern const void* const DAT_142db9a18[];
extern const void* const DAT_142db9ad0[];

void FUN_141ca8880(BShkbHkxDB_QueuedHandles* collection, IO_TASK_PRIORITY priority, QueuedFile* parent, bool arg3);

void FUN_141b10d00(uint32_t* arrayBase);

// src: PC_PDB_2019 0x1414a6f20
BShkbHkxDB_QueuedHandles* BShkbHkxDB_QueuedHandles_QueuedHandles(BShkbHkxDB_QueuedHandles* handles, IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
{
    FUN_141ca8880(handles, aePriority, apParent, false);
    handles->vtable = DAT_142db9938;
    handles->postFlushNotifyVtable = DAT_142db99f0;
    handles->queueState = 0x80000000;
    FUN_141b10d00(&handles->queueSize);
    handles->unkc8 = -1;
    handles->vtable = DAT_142db9a18;
    handles->postFlushNotifyVtable = DAT_142db9ad0;
    handles->pArg = nullptr;
    handles->pCallback = nullptr;
    return handles;
}
}   // namespace f4m_1414a6f20
