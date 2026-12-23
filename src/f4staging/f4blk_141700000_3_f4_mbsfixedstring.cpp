// src/f4staging/f4blk_141700000_3_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141703050
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_141703050 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

struct hkStringMapOperations {};
template <class Operations, class Allocator>
class hkCachedHashMap {
  void *m_elem;
  int m_numElems, m_hashMod;
  Operations m_operations;

public:
  hkCachedHashMap(Operations);
  ~hkCachedHashMap();
};
class hkbSymbolIdMap;
class hkbSymbolLinker {
  hkArray<hkStringPtr, hkContainerHeapAllocator> m_idToNameMap;
  hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_nameToIdMap;

public:
  hkbSymbolIdMap *link(const hkStringPtr *symbols, int count);
  hkbSymbolLinker() : m_nameToIdMap(hkStringMapOperations()) {}
};
class hkbSymbolIdMap : public hkReferencedObject {};
class hkbBehaviorGraphStringData {
public:
  char objectState[16];
  hkArray<hkStringPtr> m_eventNames, m_attributeNames, m_variableNames, m_characterPropertyNames;
};
class hkbBehaviorGraphData {
public:
  char graphData[0x68];
  hkRefPtr<hkbBehaviorGraphStringData> m_stringData;
};
class hkbBehaviorGraph {
public:
  char graphState[0xc8];
  hkRefPtr<hkbBehaviorGraphData> m_data;
};
struct LoadedBehavior {
  hkbBehaviorGraph *behavior;
};
// The allocator stores the capacity flag and the inline or heap buffer together.
template <class T, int N> struct SmallArrayBuffer {
  unsigned uiAllocSize : 31;
  unsigned bLocal : 1;
  union {
    T *pData;
    T local[N];
  };
  T &GetAt(const unsigned &index) { return (bLocal ? local : pData)[index]; }
};
template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
public:
  T &operator[](unsigned index) {
    typedef SmallArrayBuffer<T, N> Buffer;
    Buffer &storage = *reinterpret_cast<Buffer *>(this->ExtendedBuffer);
    return storage.GetAt(index);
  }
};
class hkbCharacterStringData {
public:
  char fileAndAnimationNames[0x50];
  hkArray<hkStringPtr> m_characterPropertyNames;
  char filenames[0xb8 - 0x60];
  hkStringPtr m_behaviorFilename;
};
class hkbCharacterData {
public:
  char characterData[0xb0];
  hkRefPtr<hkbCharacterStringData> m_stringData;
};
class hkbCharacterSetup {
public:
  char setup[0x40];
  hkRefPtr<hkbCharacterData> m_data;
};
namespace BShkbHkxDBUtils { const BSFixedString &QhkxDBDataName(); }
namespace BSResource {
struct EntryBase {};
class EntryDBBaseUtil {
public:
  static bool ReleaseEntryAction(EntryBase *);
};
}
class FixedLengthMemoryManagementPol {};
template <class T, int N, class Policy>
class BSStringT : public Policy {
  T buffer[N];
public:
  bool Set(const char *, unsigned __int64);
  char *pString;
  unsigned short sLen, sMaxLen;
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
  ~BSStringT() { pString = 0; }
  const char *c_str() const { return pString ? pString : ""; }
  unsigned Length() const { return sLen == 0xffff ? static_cast<unsigned>(strlen(pString)) : sLen; }
  void SetAt(size_t index, char value) {
    if (pString && index < Length()) {
      pString[index] = value;
      if (!value)
        sLen = (unsigned short)(index < 0xffff ? index : 0xffff);
    }
  }
};
template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {};
namespace FilePathUtilities {
bool Join(const char *, const char *, BSStaticStringT<260> &);
bool NormPath(const char *, BSStaticStringT<260> &, bool);
}
namespace BShkbHkxDB {
struct NameContext {
  char buffer[260];
  const char *normalized;
  NameContext(const char *);
};
struct DBTraits {
  class ArgsType {
  public:
    void *stream;
    BSFixedString name;
    ArgsType() : stream(0), name(BShkbHkxDBUtils::QhkxDBDataName()) {}
  };
};
} // namespace BShkbHkxDB
namespace BSResource {
struct ID {
  unsigned dir, file, extension;
  ID(const char *);
};
enum ErrorCode { Success = 0 };
template <class Traits> class EntryDB;
template <class Traits, class Database> struct EntryDBTraits { struct CArgs; };
template <class T, class Args> class Entry : public EntryBase {};
template <class E> class EntryQueue {
  void *slots[3];
public:
  void Push(E *);
};
template <class E, class Database> class RHandleType {
  E *entry;
public:
  RHandleType() : entry(0) {}
  ~RHandleType() {
    E *released = entry;
    if (released) {
      Database *db = Database::Instance();
      if (EntryDBBaseUtil::ReleaseEntryAction(released))
        db->releaseQueue.Push(released, 31);
    }
  }
};
} // namespace BSResource

class BSAnimationDBData;
namespace BShkbHkxDB {
typedef BSResource::EntryDB<DBTraits> Database;
typedef BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<DBTraits, Database>::CArgs> AnimationEntry;
typedef BSResource::RHandleType<AnimationEntry, Database> RootHandle;
BSResource::ErrorCode Request(const BSResource::ID &, RootHandle &, bool, unsigned, const DBTraits::ArgsType &);
}

extern BShkbHkxDB::Database *DAT_1438ccfd0;
namespace BSResource {
template <> class EntryDB<BShkbHkxDB::DBTraits> {
  char cacheData[0x22700];
public:
  static EntryDB *Instance() { return DAT_1438ccfd0; }
  struct BucketQueue {
    EntryQueue<BShkbHkxDB::AnimationEntry> queues[32];
    volatile unsigned step;
    void Push(BShkbHkxDB::AnimationEntry *entry, unsigned delay) {
      delay += step;
      delay &= 31;
      queues[delay].Push(entry);
    }
  } releaseQueue;
};
}

// LinkOrBlockUntilLinked receives the root handle and graph array before the four linker inputs.
extern bool FUN_141706d40(BShkbHkxDB::RootHandle &, BSTSmallArray<LoadedBehavior, 1> &,
                          hkbCharacterSetup &, hkbSymbolLinker &, hkbSymbolLinker &, hkbSymbolLinker &);

namespace BShkbUtils {
// src: PC_PDB_2019 0x141703050
hkbSymbolIdMap *PerformOncePerLoadBehaviorOperations(BSTSmallArray<LoadedBehavior, 1> &arUniqueGraphA, const char *apRootPath,
                                                     hkbCharacterSetup &arCharacterSetup, hkbSymbolLinker &arEventLinker, hkbSymbolLinker &arVariableLinker) {
  hkbSymbolLinker characterPropertySymbolLinker;
  BShkbHkxDB::RootHandle rootHandle;
  BSStaticStringT<260> sassetPath, snormAssetPath;
  if (arCharacterSetup.m_data && arCharacterSetup.m_data->m_stringData)
    FilePathUtilities::Join(apRootPath, arCharacterSetup.m_data->m_stringData->m_behaviorFilename.cString(), sassetPath);
  if (!FilePathUtilities::NormPath(sassetPath.c_str(), snormAssetPath, true))
    snormAssetPath.Set(sassetPath.c_str(), 0);
  {
    size_t last = snormAssetPath.Length() - size_t(1);
    snormAssetPath.SetAt(last, 't');
  }
  BShkbHkxDB::NameContext rootBehaviorCtx(snormAssetPath.c_str());
  BSResource::ID idOfRoot(rootBehaviorCtx.normalized);
  BSResource::ErrorCode requestResult;
  {
    BShkbHkxDB::DBTraits::ArgsType args;
    requestResult = BShkbHkxDB::Request(idOfRoot, rootHandle, false, 0, args);
  }
  if (requestResult != BSResource::Success) {
    size_t last = snormAssetPath.Length() - size_t(1);
    snormAssetPath.SetAt(last, 'x');
    BShkbHkxDB::NameContext rootBehaviorHKXCtx(snormAssetPath.c_str());
    BSResource::ID hkxIdOfRoot(rootBehaviorHKXCtx.normalized);
    BShkbHkxDB::DBTraits::ArgsType args;
    BShkbHkxDB::Request(hkxIdOfRoot, rootHandle, false, 0, args);
  }
  if (FUN_141706d40(rootHandle, arUniqueGraphA, arCharacterSetup, arEventLinker, arVariableLinker, characterPropertySymbolLinker)) {
    for (unsigned i = 0; i < arUniqueGraphA.size; ++i) {
      if (!arUniqueGraphA[i].behavior)
        continue;
      hkbBehaviorGraphData *data = arUniqueGraphA[i].behavior->m_data;
      if (!data || !data->m_stringData)
        continue;
      const hkbBehaviorGraphStringData *strings = data->m_stringData;
      hkRefPtr<hkbSymbolIdMap> map;
      map.setAndDontIncrementRefCount(arVariableLinker.link(strings->m_variableNames.begin(), strings->m_variableNames.getSize()));
      map.setAndDontIncrementRefCount(arEventLinker.link(strings->m_eventNames.begin(), strings->m_eventNames.getSize()));
      map.setAndDontIncrementRefCount(characterPropertySymbolLinker.link(strings->m_characterPropertyNames.begin(), strings->m_characterPropertyNames.getSize()));
    }
  }
  if (arCharacterSetup.m_data && arCharacterSetup.m_data->m_stringData) {
    const hkArray<hkStringPtr> &names = arCharacterSetup.m_data->m_stringData->m_characterPropertyNames;
    return characterPropertySymbolLinker.link(names.begin(), names.getSize());
  }
  return 0;
}
} // namespace BShkbUtils
}   // namespace f4m_141703050
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
