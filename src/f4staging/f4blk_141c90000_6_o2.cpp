// src/f4staging/f4blk_141c90000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>

// @f4 0x141c96040
namespace f4m_141c96040 {
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiTexture;

namespace BSResource
{
    enum ErrorCode
    {
        RC_OK = 0,
        RC_NOT_FOUND = 1,
        RC_PENDING = 6
    };

    // The resource-name hash of a file (directory, name and extension).
    struct ID
    {
        ID(const char* apNameText);

        uint32_t uiFile;   // 0x00
        uint32_t uiExt;    // 0x04
        uint32_t uiDir;    // 0x08
    };

    const char* PrepareName(char* apBuffer, unsigned int auiBufferSize, const char* apNameText, const char* apPrefix);

    // A file name made ready for lookup (lower case, with the directory prefix) in a buffer of its own.
    struct PreparedName
    {
        PreparedName(const char* apNameText, const char* apPrefix) { pName = PrepareName(cBuffer, sizeof(cBuffer), apNameText, apPrefix); }

        char cBuffer[260];
        const char* pName;
    };

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args>
    class Entry;

    template <class EntryT, class DB>
    class RHandleType
    {
    public:
        RHandleType& operator=(EntryT* apEntry);

        EntryT* pEntry;
    };

    template <class Traits>
    class EntryDB;

    template <class DBTraitsT>
    class EntryDBBase;
}

namespace BSTextureDB
{
    struct DBTraits
    {
        // How the texture is loaded.
        class ArgsType
        {
        public:
            ArgsType(uint32_t auiLoadLevel, bool abIsCubeMap, bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade)
                : uiLoadLevel(auiLoadLevel), bIsCubeMap(abIsCubeMap), bReplicateCubeMap(abReplicateCubeMap), bReserved(false), bIsSRGB(abIsSRGB),
                bAllowDegrade(aAllowDegrade)
            {
            }

            uint32_t uiLoadLevel;      // 0x00
            bool bIsCubeMap;           // 0x04
            bool bReplicateCubeMap;    // 0x05
            bool bReserved;            // 0x06
            bool bIsSRGB;              // 0x07
            bool bAllowDegrade;        // 0x08
        };
    };

    typedef BSResource::EntryDB<DBTraits> DB;
    typedef BSResource::EntryDBTraits<DBTraits, DB> Traits;
    typedef BSResource::Entry<NiPointer<NiTexture>, Traits::CArgs> EntryType;
    typedef BSResource::RHandleType<EntryType, DB> HandleType;

    BSResource::ErrorCode StreamerRequest(HandleType& aResult, const char* apNameText, bool abIsSRGB, unsigned int auiLoadLevel,
        unsigned int auiPriority, bool aAllowDegrade);
    BSResource::ErrorCode Request(const char* apNameText, HandleType& aResult, bool abAllowSearch, bool abIsCubeMap, unsigned int auiLoadLevel,
        unsigned int auiPriority, bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade);
}

extern void (*DAT_1436d8c38)();             // called when a request has to wait (PC_PDB_2019: instance)

namespace BSResource
{
    template <>
    class EntryDBBase<EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> > >
    {
        friend class EntryDB<BSTextureDB::DBTraits>;

    private:
        ErrorCode Request(const char* apNameText, const ID& arID, BSTextureDB::HandleType& aResult, bool abAllowSearch, unsigned int auiPriority,
            const BSTextureDB::DBTraits::ArgsType& arArgs);
    };

    template <>
    class EntryDB<BSTextureDB::DBTraits>
    {
    public:
        ErrorCode Request(const char* apNameText, BSTextureDB::HandleType& aResult, bool abAllowSearch, unsigned int auiPriority,
            const BSTextureDB::DBTraits::ArgsType& arArgs)
        {
            const ErrorCode eResult = kBase.Request(apNameText, ID(apNameText), aResult, abAllowSearch, auiPriority, arArgs);
            if (eResult == RC_PENDING)
                DAT_1436d8c38();
            return eResult;
        }

        char cStreamData[0x100];
        EntryDBBase<EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> > > kBase;   // 0x100
    };
}

extern BSTextureDB::DB* DAT_1458d0800;      // the texture database (PC_PDB_2019: pinstanceS)

// Requests a texture by file name: through the streamer first, then from the texture database.
// src: PC_PDB_2019 0x141c96040
BSResource::ErrorCode BSTextureDB::Request(const char* apNameText, HandleType& aResult, bool abAllowSearch, bool abIsCubeMap, unsigned int auiLoadLevel,
    unsigned int auiPriority, bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade)
{
    if (!apNameText || !*apNameText)
        return BSResource::RC_NOT_FOUND;

    const BSResource::PreparedName ctx(apNameText, "textures\\");
    if (!abIsCubeMap)
        abIsCubeMap = strstr(ctx.pName, "_e.dd") != 0;

    BSResource::ErrorCode eResult = StreamerRequest(aResult, ctx.pName, abIsSRGB, auiLoadLevel, auiPriority, aAllowDegrade);
    if (eResult == BSResource::RC_NOT_FOUND)
    {
        eResult = DAT_1458d0800->Request(ctx.pName, aResult, abAllowSearch, auiPriority,
            DBTraits::ArgsType(auiLoadLevel, abIsCubeMap, abReplicateCubeMap, abIsSRGB, aAllowDegrade));
    }
    if (eResult != BSResource::RC_OK && eResult != BSResource::RC_PENDING)
        aResult = 0;
    return eResult;
}
}   // namespace f4m_141c96040

// @f4 0x141c96380
namespace f4m_141c96380 {
void FUN_141c98390(void* b, void* a, bool f, void* d, void* e, bool g);

void FUN_141c96380(void* a, void* b, void* c, void* d, void* e, bool f, bool g)
{
    FUN_141c98390(b, a, f, d, e, g);
}
}   // namespace f4m_141c96380

// @f4 0x141c96fb0
namespace f4m_141c96fb0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) throw() {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void decrement() throw() { _InterlockedDecrement((long *)&value); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() throw() : attempts(0) {}
  void wait() throw() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
const char *PrepareName(char *apBuffer, unsigned int auiBufferSize, const char *apName, const char *apPrefix) throw();
struct FileID {
  unsigned uiFile, uiExt;
  unsigned __int64 Key() const throw() { return ((unsigned __int64)uiExt << 32) | uiFile; }
  bool operator==(const FileID &r) const throw() { return Key() == r.Key(); }
  FileID &operator=(const FileID &r) throw() {
    unsigned __int64 key = r.Key();
    uiFile = (unsigned)key;
    uiExt = (unsigned)(key >> 32);
    return *this;
  }
};
struct ID : FileID {
  unsigned uiDir;
  ID(const char *apName) throw();
  ID &operator=(const ID &r) throw() {
    uiDir = r.uiDir;
    FileID::operator=(r);
    return *this;
  }
  bool operator==(const ID &r) const throw() { return FileID::operator==(r) & (uiDir == r.uiDir); }
};
struct EntryBase {
  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
};
template <class Storage, class Args> struct Entry : EntryBase {};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) throw() {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
};
namespace SDirectory2 {
class Cursor;
struct ReaderHandlePolicy;
bool Exists(Cursor &arCursor, const ID &arID) throw();
struct HandlePolicy {
  static void ReleaseReader(Cursor *apPtr) throw();
};
} // namespace SDirectory2
} // namespace BSResource

template <class T, class Policy> class BSTSmartPointer {
public:
  T *pPtr;
  ~BSTSmartPointer() throw() { BSResource::SDirectory2::HandlePolicy::ReleaseReader(pPtr); }
  T &operator*() const throw() { return *pPtr; }
};

namespace BSResource {
namespace SDirectory2 {
BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader() throw();
}
} // namespace BSResource

class NiTexture;
template <class T> class NiPointer {
public:
  T *ptr;
};
namespace BSTextureDB {
struct DBTraits;
}
namespace BSTextureStreamer {
bool ExistsIn(const BSResource::ID &arID) throw();
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<NiTexture>,
    EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
} // namespace BSResource

extern BSResource::ResourceEntry DAT_1436f10c8;
BSResource::ResourceEntry **FUN_140cbad60(BSResource::Cache *, const BSResource::ID &, BSResource::ResourceEntry *) throw();

struct TextureDBStandIn {
  char pad[0x180];
  BSResource::Cache kCache;
};
extern TextureDBStandIn *DAT_1458d0800;

namespace BSTextureDB {
// src: PC_PDB_2019 0x141c96fb0
bool GetDBID(const char *apName, BSResource::ID &arResultID) {
  struct {
    char acBuffer[260];
    const char *pName;
  } name;
  name.pName = BSResource::PrepareName(name.acBuffer, 260, apName, "textures\\");
  BSResource::ID nameID(name.pName);
  bool bResult = true;
  if (!BSTextureStreamer::ExistsIn(nameID)) {
    BSResource::Cache *pCache = &DAT_1458d0800->kCache;
    BSSafeSleep spins;
    pCache->AcquireReadCtrl(spins);
    unsigned state = 0x60000000;
    BSResource::ResourceEntry **slot = FUN_140cbad60(pCache, nameID, &DAT_1436f10c8);
    if (slot) {
      BSResource::ResourceEntry *pEntry = *slot;
      if (pEntry && pEntry != &DAT_1436f10c8 && pEntry->NameID == nameID)
        state = pEntry->Ctrl.value & 0x70000000;
    }
    pCache->Ctrl.decrement();
    if (state == 0x60000000) {
      bool bExists = BSResource::SDirectory2::Exists(*BSResource::SDirectory2::GetReader(), nameID);
      if (!bExists)
        bResult = false;
    }
  }
  if (bResult)
    arResultID = nameID;
  return bResult;
}
} // namespace BSTextureDB
}   // namespace f4m_141c96fb0
