// src/f4staging/f4blk_1414a0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "havok_base.h"

// @f4 0x1414a60f0
namespace f4m_1414a60f0 {
// src: PDB 1.10.155 (class BSFixedString operator==)
inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

namespace BSResource
{
    class Stream;
}

// src: PDB 1.10.155 (class template BSTSmartPointer and its policy argument, as LoadImpl spells them)
template <class T, template <class> class TPolicy>
class BSTSmartPointer;

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class BSAnimationDBData: the constructor, the destructor, GetDBDataType,
// GetDBDataTypeImpl and LoadImpl with its parameter)
class BSAnimationDBData
{
public:
    BSAnimationDBData();

    virtual ~BSAnimationDBData();
    virtual const BSFixedString& GetDBDataTypeImpl() const = 0;
    virtual bool LoadImpl(const char*, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&) = 0;

    const BSFixedString& GetDBDataType() const { return GetDBDataTypeImpl(); }
};

// src: PDB 1.10.155 (struct template IBSTCreator: the destructor and virtual slots 1 to 2, Destroy's parameter)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
    virtual void Destroy(const T* apCreatedObject) const = 0;
};

// src: PDB 1.10.155 (class template BSTSingletonImplicit: the instance accessor)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PDB 1.10.155 (class template BSTFactoryManager: the base, GetFactory and its parameter; the size, 0x328)
template <class TKey, class TCreator, int TCount, template <class> class TSingleton>
class BSTFactoryManager : public TSingleton<BSTFactoryManager<TKey, TCreator, TCount, TSingleton> >
{
public:
    const TCreator* GetFactory(const TKey& arName);

    unsigned char unknown000[0x328];
};

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerators the code sets)
enum MEM_CONTEXT
{
    MC_HAVOK_BEHAVIOR = 0x73,
    MC_ANIMATION_TEXT_DYNAMIC = 0x79
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// hkxDBDataName and ProjecthkxDBDataName (src: PDB 1.10.155 for their names); the shared map does not name them
extern BSFixedString DAT_145adfad8;
extern BSFixedString DAT_145adfae0;

static inline bool IsHavokBehavior(const BSFixedString& arType)
{
    return arType == DAT_145adfad8 || arType == DAT_145adfae0;
}

namespace BShkbHkxDB
{
    // src: PDB 1.10.155 (struct DBTraits and Destroy with its parameter arpData)
    struct DBTraits
    {
        static void Destroy(BSAnimationDBData*& arpData);
    };
}

// src: PC_PDB_2019 0x1414a60f0
void BShkbHkxDB::DBTraits::Destroy(BSAnimationDBData*& arpData)
{
    if (!arpData)
        return;

    const BSFixedString& arType = arpData->GetDBDataType();
    MEM_CONTEXT memContextValue = IsHavokBehavior(arType) ? MC_HAVOK_BEHAVIOR : MC_ANIMATION_TEXT_DYNAMIC;
    AutoMemContext memContext(memContextValue, true, __FILE__, __LINE__);

    BSAnimationDBData* pData = arpData;
    typedef BSTFactoryManager<BSFixedString, IBSTCreator<BSAnimationDBData>, 32, BSTSingletonImplicit> FactoryManager;
    const IBSTCreator<BSAnimationDBData>* pCreator =
        BSTSingletonImplicit<FactoryManager>::QInstance().GetFactory(arType);
    if (pCreator)
        pCreator->Destroy(pData);

    arpData = 0;
}
}   // namespace f4m_1414a60f0

// @f4 0x1414a6340
namespace f4m_1414a6340 {
extern void FUN_141b10fc0(BSTArrayBase *),
    FUN_141b11250(BSTArrayHeapAllocator *);
extern void FUN_141717990(void *), FUN_1414ab860(void *, bool),
    FUN_1414ab920(void *, bool);
extern void FUN_14054a210(void *), FUN_1414aa060(void *), FUN_1414a9fa0(void *);
class BSFixedString {
public:
  void *entry;
  ~BSFixedString();
};
struct StringArray : BSTArrayHeapAllocator, BSTArrayBase {
  ~StringArray() {
    BSFixedString *p = static_cast<BSFixedString *>(data);
    if (p) {
      if (size) {
        size_t n = size;
        do {
          p->~BSFixedString();
          ++p;
        } while (--n);
      }
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
  }
};
struct HandleArray {
  BSTArrayHeapAllocator alloc;
  BSTArrayBase base;
  ~HandleArray() {
    FUN_1414ab920(this, true);
    FUN_141b10fc0(&base);
    FUN_141b11250(&alloc);
  }
};
struct UniqueBehaviors {
  char allocator[16];
  BSTArrayBase base;
  ~UniqueBehaviors() {
    FUN_1414ab860(this, true);
    FUN_141b10fc0(&base);
  }
};
struct StateMap {
  char policy[8], table[40];
  ~StateMap() { FUN_1414a9fa0(table); }
};
struct NameMap {
  char policy[8], table[40];
  ~NameMap() { FUN_1414aa060(table); }
};
struct EventSet {
  char policy[8], table[40];
  ~EventSet() { FUN_14054a210(table); }
};
struct HkPtr {
  hkReferencedObject *ptr;
  ~HkPtr() {
    if (ptr)
      ptr->removeReference();
    ptr = 0;
  }
};
struct GlobalPtr {
  hkReferencedObject *ptr;
  ~GlobalPtr() {
    if (ptr)
      ptr->removeReference();
  }
};
class hkLoader {
public:
  virtual ~hkLoader();
  char resources[24];
};
class BSAnimationDBData {
public:
  virtual ~BSAnimationDBData() {}
  char state[8];
};
class BShkbHkxDB {
public:
  class hkxDBData : public hkLoader, public BSAnimationDBData {
  public:
    virtual ~hkxDBData() {}
  };
  class ProjectDBData : public hkxDBData {
  public:
    StateMap StateMachineTemplateMap;
    HandleArray HandleA;
    NameMap mNameToVariableID, mNameToEventID;
    StringArray EventNamesA, PossibleStatesA;
    EventSet SyncAnimEvents;
    unsigned __int64 Identifier;
    HkPtr spAnimationBindingSet, spCharacterPropertyIdMap;
    hkReferencedObject *phkbProjectData;
    volatile unsigned uiLoadedState;
    HkPtr spLockedSetup, spUnlockedSetup;
    GlobalPtr spGlobalTransitionData;
    UniqueBehaviors UniqueBehaviorA;
    bool bHasUserControlledClipGenerators;
    virtual ~ProjectDBData();
  };
};
// src: PC_PDB_2019 0x1414a6340
BShkbHkxDB::ProjectDBData::~ProjectDBData() {
  if (phkbProjectData)
    phkbProjectData->removeReference();
  FUN_141717990(&UniqueBehaviorA);
}
}   // namespace f4m_1414a6340

// @f4 0x1414a6d10
namespace f4m_1414a6d10 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

class BSAnimationDBData;

namespace BSResource {

enum ErrorCode {
    kSuccess = 0,
    kNotFound = 1
};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
    ID(const char* apName);
};

const char* PrepareName(char* apBuffer, unsigned int auiSize, const char* apName, const char* apExtension);

template <class TRAITS, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

template <class T, class ARGS>
class Entry;

template <class ENTRY, class DB>
class RHandleType {
public:
    RHandleType& operator=(ENTRY* apEntry);
    ENTRY* pEntry;
};

template <class DBTRAITS>
class EntryDB;

template <class TRAITS>
struct EntryDBBase {
};

}

namespace BShkbHkxDB {

struct DBTraits {
    class ArgsType {
    public:
        uint64_t uiData[2];
    };
};

typedef BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> > Traits;
typedef BSResource::Entry<BSAnimationDBData*, Traits::CArgs> EntryType;
typedef BSResource::EntryDB<DBTraits> DBType;
typedef BSResource::RHandleType<EntryType, DBType> HandleType;

}

namespace BSResource {

template <>
struct EntryDBBase<BShkbHkxDB::Traits> {
    friend class EntryDB<BShkbHkxDB::DBTraits>;
private:
    ErrorCode Demand(const char* apName, const ID& arID, BShkbHkxDB::HandleType& arResult, bool abAllowSearch, const BShkbHkxDB::DBTraits::ArgsType& arArgs);
    uint8_t pad[0x10];
};

template <>
class EntryDB<BShkbHkxDB::DBTraits> {
public:
    ErrorCode Demand(const char* apName, BShkbHkxDB::HandleType& arResult, bool abAllowSearch, const BShkbHkxDB::DBTraits::ArgsType& arArgs);
    ErrorCode DemandPrepared(const char* apName, const ID& arID, BShkbHkxDB::HandleType& arResult, bool abAllowSearch, const BShkbHkxDB::DBTraits::ArgsType& arArgs)
    {
        return Base.Demand(apName, arID, arResult, abAllowSearch, arArgs);
    }

    uint8_t pad[0x100];
    EntryDBBase<BShkbHkxDB::Traits> Base;   // 100
};

}

extern const char* DAT_143827b70;
extern BShkbHkxDB::DBType* DAT_1438ccfd0;

namespace BShkbHkxDB {

struct NameContext {
    char buffer[0x104];
    const char* pName;
};

// src: PC_PDB_2019 0x1414a6d10
BSResource::ErrorCode Demand(char const* apNameText, HandleType& arResult, bool abAllowSearch, DBTraits::ArgsType const& arArgs)
{
     MemoryContextScope scope(0x73);
    BSResource::ErrorCode result = BSResource::kNotFound;
    if (apNameText && *apNameText) {
        NameContext ctx;
        const char* pName = ctx.pName = BSResource::PrepareName(ctx.buffer, 0x104, apNameText, DAT_143827b70);
        DBType* pDB = DAT_1438ccfd0;
        result = pDB->DemandPrepared(pName, BSResource::ID(pName), arResult, abAllowSearch, arArgs);
        if (result == BSResource::kNotFound)
            result = DAT_1438ccfd0->Demand(apNameText, arResult, abAllowSearch, arArgs);
        if (result != BSResource::kSuccess)
            arResult = 0;
    }
    return result;
 
}

}
}   // namespace f4m_1414a6d10

// @f4 0x1414a6e40
namespace f4m_1414a6e40 {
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

namespace BShkbHkxDB
{
    BSResource::ErrorCode Demand(const BSResource::ID& arID, BSResource::HkxHandle& arResult, bool abAllowSearch,
        const DBTraits::ArgsType& arArgs);
}

namespace BSResource
{
    template <class T_Traits>
    struct EntryDBBase
    {
    private:
        friend ErrorCode BShkbHkxDB::Demand(const ID&, HkxHandle&, bool, const BShkbHkxDB::DBTraits::ArgsType&);
        ErrorCode Demand(const char* apName, const ID& arID, HkxHandle& arResult, bool abAllowSearch,
            const BShkbHkxDB::DBTraits::ArgsType& arArgs);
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

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return DAT_1438ccfd0;
    }
}

// The thread's current memory context (the TLS slot AutoMemContext switches).
extern __declspec(thread) int DAT_146a8c9c0;

enum MEM_CONTEXT
{
    MC_ANIMATION_DB = 115   // value from the game's code; name reasoned
};

// Switches the thread's memory context for its lifetime. // src: PC_PDB_2019 (AutoMemContext)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abPush, const char* apFile, int aiLine)
    {
        eOldContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = aeContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

// src: PC_PDB_2019 0x1414a6e40
BSResource::ErrorCode BShkbHkxDB::Demand(const BSResource::ID& arID, BSResource::HkxHandle& arResult, bool abAllowSearch,
    const DBTraits::ArgsType& arArgs)
{
    AutoMemContext kContext(MC_ANIMATION_DB, true, 0, 0);
    BSResource::ErrorCode eResult = BSResource::RC_INVALID_ID;
    if (!((((unsigned __int64)arID.uiExt << 32) | arID.uiFile) == 0 && arID.uiDir == 0))
    {
        eResult = BSResource::EntryDB<DBTraits>::QInstance()->Demand(0, arID, arResult, abAllowSearch, arArgs);
        if (eResult != BSResource::RC_OK)
            arResult = 0;
    }
    return eResult;
}
}   // namespace f4m_1414a6e40

// @f4 0x1414a6fa0
namespace f4m_1414a6fa0 {
class QueuedFile
{
public:
    virtual ~QueuedFile();
    uint8_t pad08[0x58];
};

namespace BSResource
{
class IEntryDB
{
public:
    class PostFlushNotify
    {
    public:
        virtual ~PostFlushNotify();
    };
};
}

struct HandleArrayAllocator
{
    uint8_t pad00[0x38];
};

extern void FUN_141b10fc0(BSTArrayBase& arBase);

struct HandleArray
{
    uint8_t pad00[0x38];
    BSTArrayBase base;

    void FUN_14054dfb0(bool abFree);

    ~HandleArray()
    {
        FUN_14054dfb0(true);
        FUN_141b10fc0(base);
    }
};

namespace BShkbHkxDB
{

class QueuedHandles
    : public QueuedFile
    , public BSResource::IEntryDB::PostFlushNotify
{
public:
    uint8_t pad68[0x20];
    HandleArray Handles;

    virtual ~QueuedHandles();
};

// src: PC_PDB_2019 0x1414a6fa0
QueuedHandles::~QueuedHandles()
{
}

}
}   // namespace f4m_1414a6fa0
