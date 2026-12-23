// src/f4staging/f4blk_141080000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x14108b010
namespace f4m_14108b010 {
namespace BSCRC32 {
void GenerateCRC(unsigned int &uiCRC, unsigned int uiData, unsigned int uiSeed);
}

class BGSLoadGameBuffer {
public:
  void LoadDataEndian(void *apData, unsigned int auiSize, unsigned int auiAlign);
};
class BGSLoadFormData {};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class BGSSaveFormBuffer;

class CombatObjectBase {
public:
  virtual ~CombatObjectBase();
  virtual void FUN_vslot1();
  virtual void FUN_vslot2();
  virtual void FUN_vslot3();
  virtual void LoadGame(BGSLoadGameBuffer *apBuffer);
};

class CombatObjectSaveLoadManager {
public:
  bool HasObject(unsigned __int64 auiID) const;
  CombatObjectBase *GetObjectA(unsigned __int64 auiID) const;
  void SetObject(unsigned __int64 auiID, CombatObjectBase *apObject);
};
// The thread's save/load manager (thread-local, .tls + 0x8e8).
extern __declspec(thread) CombatObjectSaveLoadManager *DAT_146a8c8e8;
inline CombatObjectSaveLoadManager &QManager() { return *DAT_146a8c8e8; }

template <class T> struct IBSTCreator {
  typedef T object_type;
  virtual ~IBSTCreator();
  virtual T *Create() const;
};

template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};

// BSTFactoryManager: a scatter table of creators by type id with inline storage for N entries.
template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, N, Singleton> > {
public:
  struct Entry {
    Key kKey;
    Creator *pCreator;
    Entry *pNext;
  };
  Entry *Find(const Key &kKey) const {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, kKey, 0);
    Entry *pFound = 0;
    if (pEntries) {
      Entry *pEntry = &pEntries[uiHash & (uiCapacity - 1)];
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->kKey == kKey) {
            pFound = pEntry;
            break;
          }
          pEntry = pEntry->pNext;
          if (!pEntry)
            break;
        } while (pEntry != pSentinel);
      }
    }
    return pFound;
  }
  typename Creator::object_type *Create(const Key &kKey) const {
    typename Creator::object_type *pObject = 0;
    Entry *pEntry = Find(kKey);
    if (pEntry && pEntry->pCreator)
      pObject = pEntry->pCreator->Create();
    return pObject;
  }

  void *pVTable;
  unsigned int uiPad08;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  Entry *pSentinel;
  Entry kStorage[N];
  Entry *pEntries;
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, BSTSingletonImplicit> CombatObjectFactory;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
  static T *Load(LoadBuffer *apLoadGameBuffer);
};
class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer> {};

// src: PC_PDB_2019 0x14108b010
template <>
CombatFormObject *CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer,
                                BGSLoadFormBuffer>::Load(BGSLoadFormBuffer *apLoadGameBuffer) {
  CombatObjectBase *pObject = 0;
  unsigned __int64 uiID = 0;
  apLoadGameBuffer->LoadDataEndian(&uiID, 8, 8);
  if (uiID) {
    if (uiID & 1) {
      uiID &= ~1ull;
      unsigned int uiType = 0;
      apLoadGameBuffer->LoadDataEndian(&uiType, 4, 4);
      if (QManager().HasObject(uiID))
        pObject = QManager().GetObjectA(uiID);
      else
        pObject = CombatObjectFactory::QInstance().Create(uiType);
      QManager().SetObject(uiID, pObject);
      pObject->LoadGame(apLoadGameBuffer);
    } else {
      return static_cast<CombatFormObject *>(QManager().GetObjectA(uiID));
    }
  }
  return static_cast<CombatFormObject *>(pObject);
}
}   // namespace f4m_14108b010

// @f4 0x14108b190
namespace f4m_14108b190 {
namespace BSCRC32 {
void GenerateCRC(unsigned int &uiCRC, unsigned int uiData, unsigned int uiSeed);
}

class BGSLoadGameBuffer {
public:
  void LoadDataEndian(void *apData, unsigned int auiSize, unsigned int auiAlign);
};
class BGSLoadFormData {};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class BGSSaveFormBuffer;

class CombatObjectBase {
public:
  virtual ~CombatObjectBase();
  virtual void FUN_vslot1();
  virtual void FUN_vslot2();
  virtual void FUN_vslot3();
  virtual void LoadGame(BGSLoadGameBuffer *apBuffer);
};

class CombatObjectSaveLoadManager {
public:
  bool HasObject(unsigned __int64 auiID) const;
  CombatObjectBase *GetObjectA(unsigned __int64 auiID) const;
  void SetObject(unsigned __int64 auiID, CombatObjectBase *apObject);
};
// The thread's save/load manager (thread-local, .tls + 0x8e8).
extern __declspec(thread) CombatObjectSaveLoadManager *DAT_146a8c8e8;
inline CombatObjectSaveLoadManager &QManager() { return *DAT_146a8c8e8; }

template <class T> struct IBSTCreator {
  typedef T object_type;
  virtual ~IBSTCreator();
  virtual T *Create() const;
};

template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};

// BSTFactoryManager: a scatter table of creators by type id with inline storage for N entries.
template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, N, Singleton> > {
public:
  struct Entry {
    Key kKey;
    Creator *pCreator;
    Entry *pNext;
  };
  Entry *Find(const Key &kKey) const {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, kKey, 0);
    Entry *pFound = 0;
    if (pEntries) {
      Entry *pEntry = &pEntries[uiHash & (uiCapacity - 1)];
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->kKey == kKey) {
            pFound = pEntry;
            break;
          }
          pEntry = pEntry->pNext;
          if (!pEntry)
            break;
        } while (pEntry != pSentinel);
      }
    }
    return pFound;
  }
  typename Creator::object_type *Create(const Key &kKey) const {
    typename Creator::object_type *pObject = 0;
    Entry *pEntry = Find(kKey);
    if (pEntry && pEntry->pCreator)
      pObject = pEntry->pCreator->Create();
    return pObject;
  }

  void *pVTable;
  unsigned int uiPad08;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  Entry *pSentinel;
  Entry kStorage[N];
  Entry *pEntries;
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, BSTSingletonImplicit> CombatObjectFactory;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
  static T *Load(LoadBuffer *apLoadGameBuffer);
};
class BGSSaveGameBuffer;
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

// src: PC_PDB_2019 0x14108b190
template <>
CombatObject *CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
                            BGSLoadGameBuffer>::Load(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatObjectBase *pObject = 0;
  unsigned __int64 uiID = 0;
  apLoadGameBuffer->LoadDataEndian(&uiID, 8, 8);
  if (uiID) {
    if (uiID & 1) {
      uiID &= ~1ull;
      unsigned int uiType = 0;
      apLoadGameBuffer->LoadDataEndian(&uiType, 4, 4);
      if (QManager().HasObject(uiID))
        pObject = QManager().GetObjectA(uiID);
      else
        pObject = CombatObjectFactory::QInstance().Create(uiType);
      QManager().SetObject(uiID, pObject);
      pObject->LoadGame(apLoadGameBuffer);
    } else {
      return static_cast<CombatObject *>(QManager().GetObjectA(uiID));
    }
  }
  return static_cast<CombatObject *>(pObject);
}
}   // namespace f4m_14108b190

// @f4 0x14108b310
namespace f4m_14108b310 {
namespace BSCRC32 {
void GenerateCRC(unsigned int &uiCRC, unsigned int uiData, unsigned int uiSeed);
void GenerateCRC(unsigned int &uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class T> class NiPointer {
public:
  T *pObject;
};

class BGSLoadGameBuffer {
public:
  void LoadDataEndian(void *apData, unsigned int auiSize, unsigned int auiAlign);
};
class BGSLoadFormData {};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class BGSSaveFormBuffer;

class CombatObjectBase {
public:
  virtual ~CombatObjectBase();
  virtual void FUN_vslot1();
  virtual void FUN_vslot2();
  virtual void FUN_vslot3();
  virtual void LoadGame(BGSLoadGameBuffer *apBuffer);
};

class CombatObjectSaveLoadManager {
public:
  bool HasObject(unsigned __int64 auiID) const;
  CombatObjectBase *GetObjectA(unsigned __int64 auiID) const;
  void SetObject(unsigned __int64 auiID, CombatObjectBase *apObject);

  BSTHashMap<unsigned __int64, NiPointer<CombatObjectBase>, BSTDefaultScatterTable> kObjects;
};
// The thread's save/load manager (thread-local, .tls + 0x8e8).
extern __declspec(thread) CombatObjectSaveLoadManager *DAT_146a8c8e8;
template <class T> struct BSTSingletonSDM {};
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
class CombatObjectSharedSaveLoadManager : public BSTSingletonSDM<CombatObjectSharedSaveLoadManager>,
                                          public BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>,
                                          public CombatObjectSaveLoadManager {};
// CombatObjectSharedSaveLoadManager::pInstanceS
extern CombatObjectSharedSaveLoadManager *DAT_145a73640;
inline CombatObjectSaveLoadManager *QManager() { return DAT_145a73640; }

template <class T> struct IBSTCreator {
  typedef T object_type;
  virtual ~IBSTCreator();
  virtual T *Create() const;
};

template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};

// BSTFactoryManager: a scatter table of creators by type id with inline storage for N entries.
template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, N, Singleton> > {
public:
  struct Entry {
    Key kKey;
    Creator *pCreator;
    Entry *pNext;
  };
  Entry *Find(const Key &kKey) const {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, kKey, 0);
    Entry *pFound = 0;
    if (pEntries) {
      Entry *pEntry = &pEntries[uiHash & (uiCapacity - 1)];
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->kKey == kKey) {
            pFound = pEntry;
            break;
          }
          pEntry = pEntry->pNext;
          if (!pEntry)
            break;
        } while (pEntry != pSentinel);
      }
    }
    return pFound;
  }
  static typename Creator::object_type *CreateObject(const Key &kKey) {
    typename Creator::object_type *pObject = 0;
    Entry *pEntry = BSTFactoryManager::QInstance().Find(kKey);
    if (pEntry && pEntry->pCreator)
      pObject = pEntry->pCreator->Create();
    return pObject;
  }

  void *pVTable;
  unsigned int uiPad08;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  Entry *pSentinel;
  Entry kStorage[N];
  Entry *pEntries;
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, BSTSingletonImplicit> CombatObjectFactory;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
  static T *Load(LoadBuffer *apLoadGameBuffer);
};
class BGSSaveGameBuffer;
class CombatSharedObject
    : public CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

// src: PC_PDB_2019 0x14108b310
template <>
CombatSharedObject *CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer,
                                  BGSLoadGameBuffer>::Load(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatObjectBase *pObject = 0;
  unsigned __int64 uiID = 0;
  apLoadGameBuffer->LoadDataEndian(&uiID, 8, 8);
  if (uiID) {
    if (uiID & 1) {
      uiID &= ~1ull;
      unsigned int uiType = 0;
      apLoadGameBuffer->LoadDataEndian(&uiType, 4, 4);
      if (QManager()->HasObject(uiID))
        pObject = QManager()->GetObjectA(uiID);
      else
        pObject = CombatObjectFactory::CreateObject(uiType);
      QManager()->SetObject(uiID, pObject);
      pObject->LoadGame(apLoadGameBuffer);
    } else {
      pObject = QManager()->GetObjectA(uiID);
    }
  }
  return static_cast<CombatSharedObject *>(pObject);
}
}   // namespace f4m_14108b310

// @f4 0x14108b4b0
namespace f4m_14108b4b0 {
// Does nothing (an empty override or callback).
void FUN_14108b4b0()
{
}
}   // namespace f4m_14108b4b0

// @f4 0x14108b4c0
namespace f4m_14108b4c0 {
// Does nothing (an empty override or callback).
void FUN_14108b4c0()
{
}
}   // namespace f4m_14108b4c0

// @f4 0x14108b4d0
namespace f4m_14108b4d0 {
// Does nothing (an empty override or callback).
void FUN_14108b4d0()
{
}
}   // namespace f4m_14108b4d0

// @f4 0x14108b4e0
namespace f4m_14108b4e0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int &uiCRC, unsigned int uiData, unsigned int uiSeed);
}

class BGSLoadGameBuffer {
public:
  void LoadDataEndian(void *apData, unsigned int auiSize, unsigned int auiAlign);
};
class BGSLoadFormData {};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class BGSSaveFormBuffer;

class CombatObjectBase {
public:
  virtual ~CombatObjectBase();
  virtual void FUN_vslot1();
  virtual void FUN_vslot2();
  virtual void FUN_vslot3();
  virtual void LoadGame(BGSLoadGameBuffer *apBuffer);
};

class CombatObjectSaveLoadManager {
public:
  bool HasObject(unsigned __int64 auiID) const;
  CombatObjectBase *GetObjectA(unsigned __int64 auiID) const;
  void SetObject(unsigned __int64 auiID, CombatObjectBase *apObject);
};
// The thread's save/load manager (thread-local, .tls + 0x8e8).
extern __declspec(thread) CombatObjectSaveLoadManager *DAT_146a8c8e8;
inline CombatObjectSaveLoadManager &QManager() { return *DAT_146a8c8e8; }

template <class T> struct IBSTCreator {
  typedef T object_type;
  virtual ~IBSTCreator();
  virtual T *Create() const;
};

template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};

// BSTFactoryManager: a scatter table of creators by type id with inline storage for N entries.
template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, N, Singleton> > {
public:
  struct Entry {
    Key kKey;
    Creator *pCreator;
    Entry *pNext;
  };
  Entry *Find(const Key &kKey) const {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, kKey, 0);
    Entry *pFound = 0;
    if (pEntries) {
      Entry *pEntry = &pEntries[uiHash & (uiCapacity - 1)];
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->kKey == kKey) {
            pFound = pEntry;
            break;
          }
          pEntry = pEntry->pNext;
          if (!pEntry)
            break;
        } while (pEntry != pSentinel);
      }
    }
    return pFound;
  }
  static typename Creator::object_type *CreateObject(const Key &kKey) {
    typename Creator::object_type *pObject = 0;
    Entry *pEntry = BSTFactoryManager::QInstance().Find(kKey);
    if (pEntry && pEntry->pCreator)
      pObject = pEntry->pCreator->Create();
    return pObject;
  }

  void *pVTable;
  unsigned int uiPad08;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  Entry *pSentinel;
  Entry kStorage[N];
  Entry *pEntries;
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, BSTSingletonImplicit> CombatObjectFactory;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
  static T *Load(LoadBuffer *apLoadGameBuffer);
  static T *LoadPointer(LoadBuffer *apLoadGameBuffer);
};
class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer> {};

// src: PC_PDB_2019 0x14108b4e0
template <>
CombatFormObject *CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer,
                                BGSLoadFormBuffer>::LoadPointer(BGSLoadFormBuffer *apLoadGameBuffer) {
  CombatObjectBase *pObject = 0;
  unsigned __int64 uiID = 0;
  apLoadGameBuffer->LoadDataEndian(&uiID, 8, 8);
  if (uiID) {
    unsigned int uiType = 0;
    apLoadGameBuffer->LoadDataEndian(&uiType, 4, 4);
    pObject = QManager().GetObjectA(uiID);
    if (!pObject) {
      pObject = CombatObjectFactory::CreateObject(uiType);
      QManager().SetObject(uiID, pObject);
    }
  }
  return static_cast<CombatFormObject *>(pObject);
}
}   // namespace f4m_14108b4e0

// @f4 0x14108b600
namespace f4m_14108b600 {
namespace BSCRC32 {
void GenerateCRC(unsigned int &uiCRC, unsigned int uiData, unsigned int uiSeed);
}

class BGSLoadGameBuffer {
public:
  void LoadDataEndian(void *apData, unsigned int auiSize, unsigned int auiAlign);
};
class BGSLoadFormData {};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class BGSSaveFormBuffer;

class CombatObjectBase {
public:
  virtual ~CombatObjectBase();
  virtual void FUN_vslot1();
  virtual void FUN_vslot2();
  virtual void FUN_vslot3();
  virtual void LoadGame(BGSLoadGameBuffer *apBuffer);
};

class CombatObjectSaveLoadManager {
public:
  bool HasObject(unsigned __int64 auiID) const;
  CombatObjectBase *GetObjectA(unsigned __int64 auiID) const;
  void SetObject(unsigned __int64 auiID, CombatObjectBase *apObject);
};
// The thread's save/load manager (thread-local, .tls + 0x8e8).
extern __declspec(thread) CombatObjectSaveLoadManager *DAT_146a8c8e8;
inline CombatObjectSaveLoadManager &QManager() { return *DAT_146a8c8e8; }

template <class T> struct IBSTCreator {
  typedef T object_type;
  virtual ~IBSTCreator();
  virtual T *Create() const;
};

template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};

// BSTFactoryManager: a scatter table of creators by type id with inline storage for N entries.
template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, N, Singleton> > {
public:
  struct Entry {
    Key kKey;
    Creator *pCreator;
    Entry *pNext;
  };
  Entry *Find(const Key &kKey) const {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, kKey, 0);
    Entry *pFound = 0;
    if (pEntries) {
      Entry *pEntry = &pEntries[uiHash & (uiCapacity - 1)];
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->kKey == kKey) {
            pFound = pEntry;
            break;
          }
          pEntry = pEntry->pNext;
          if (!pEntry)
            break;
        } while (pEntry != pSentinel);
      }
    }
    return pFound;
  }
  static typename Creator::object_type *CreateObject(const Key &kKey) {
    typename Creator::object_type *pObject = 0;
    Entry *pEntry = BSTFactoryManager::QInstance().Find(kKey);
    if (pEntry && pEntry->pCreator)
      pObject = pEntry->pCreator->Create();
    return pObject;
  }

  void *pVTable;
  unsigned int uiPad08;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  Entry *pSentinel;
  Entry kStorage[N];
  Entry *pEntries;
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, BSTSingletonImplicit> CombatObjectFactory;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
  static T *Load(LoadBuffer *apLoadGameBuffer);
  static T *LoadPointer(LoadBuffer *apLoadGameBuffer);
};
class BGSSaveGameBuffer;
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

// src: PC_PDB_2019 0x14108b600
template <>
CombatObject *CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
                                BGSLoadGameBuffer>::LoadPointer(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatObjectBase *pObject = 0;
  unsigned __int64 uiID = 0;
  apLoadGameBuffer->LoadDataEndian(&uiID, 8, 8);
  if (uiID) {
    unsigned int uiType = 0;
    apLoadGameBuffer->LoadDataEndian(&uiType, 4, 4);
    pObject = QManager().GetObjectA(uiID);
    if (!pObject) {
      pObject = CombatObjectFactory::CreateObject(uiType);
      QManager().SetObject(uiID, pObject);
    }
  }
  return static_cast<CombatObject *>(pObject);
}
}   // namespace f4m_14108b600

// @f4 0x14108b720
namespace f4m_14108b720 {
namespace BSCRC32 {
void GenerateCRC(unsigned int &uiCRC, unsigned int uiData, unsigned int uiSeed);
void GenerateCRC(unsigned int &uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class T> class NiPointer {
public:
  T *pObject;
};

class BGSLoadGameBuffer {
public:
  void LoadDataEndian(void *apData, unsigned int auiSize, unsigned int auiAlign);
};
class BGSLoadFormData {};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class BGSSaveFormBuffer;

class CombatObjectBase {
public:
  virtual ~CombatObjectBase();
  virtual void FUN_vslot1();
  virtual void FUN_vslot2();
  virtual void FUN_vslot3();
  virtual void LoadGame(BGSLoadGameBuffer *apBuffer);
};

class CombatObjectSaveLoadManager {
public:
  bool HasObject(unsigned __int64 auiID) const;
  CombatObjectBase *GetObjectA(unsigned __int64 auiID) const;
  void SetObject(unsigned __int64 auiID, CombatObjectBase *apObject);

  BSTHashMap<unsigned __int64, NiPointer<CombatObjectBase>, BSTDefaultScatterTable> kObjects;
};
// The thread's save/load manager (thread-local, .tls + 0x8e8).
extern __declspec(thread) CombatObjectSaveLoadManager *DAT_146a8c8e8;
template <class T> struct BSTSingletonSDM {};
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
class CombatObjectSharedSaveLoadManager : public BSTSingletonSDM<CombatObjectSharedSaveLoadManager>,
                                          public BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>,
                                          public CombatObjectSaveLoadManager {};
// CombatObjectSharedSaveLoadManager::pInstanceS
extern CombatObjectSharedSaveLoadManager *DAT_145a73640;
inline CombatObjectSaveLoadManager *QManager() { return DAT_145a73640; }

template <class T> struct IBSTCreator {
  typedef T object_type;
  virtual ~IBSTCreator();
  virtual T *Create() const;
};

template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};

// BSTFactoryManager: a scatter table of creators by type id with inline storage for N entries.
template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, N, Singleton> > {
public:
  struct Entry {
    Key kKey;
    Creator *pCreator;
    Entry *pNext;
  };
  Entry *Find(const Key &kKey) const {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, kKey, 0);
    Entry *pFound = 0;
    if (pEntries) {
      Entry *pEntry = &pEntries[uiHash & (uiCapacity - 1)];
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->kKey == kKey) {
            pFound = pEntry;
            break;
          }
          pEntry = pEntry->pNext;
          if (!pEntry)
            break;
        } while (pEntry != pSentinel);
      }
    }
    return pFound;
  }
  static typename Creator::object_type *CreateObject(const Key &kKey) {
    typename Creator::object_type *pObject = 0;
    Entry *pEntry = BSTFactoryManager::QInstance().Find(kKey);
    if (pEntry && pEntry->pCreator)
      pObject = pEntry->pCreator->Create();
    return pObject;
  }

  void *pVTable;
  unsigned int uiPad08;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  Entry *pSentinel;
  Entry kStorage[N];
  Entry *pEntries;
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, BSTSingletonImplicit> CombatObjectFactory;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
  static T *Load(LoadBuffer *apLoadGameBuffer);
  static T *LoadPointer(LoadBuffer *apLoadGameBuffer);
};
class BGSSaveGameBuffer;
class CombatSharedObject
    : public CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

// src: PC_PDB_2019 0x14108b720
template <>
CombatSharedObject *CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer,
                                BGSLoadGameBuffer>::LoadPointer(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatObjectBase *pObject = 0;
  unsigned __int64 uiID = 0;
  apLoadGameBuffer->LoadDataEndian(&uiID, 8, 8);
  if (uiID) {
    unsigned int uiType = 0;
    apLoadGameBuffer->LoadDataEndian(&uiType, 4, 4);
    pObject = QManager()->GetObjectA(uiID);
    if (!pObject) {
      pObject = CombatObjectFactory::CreateObject(uiType);
      QManager()->SetObject(uiID, pObject);
    }
  }
  return static_cast<CombatSharedObject *>(pObject);
}
}   // namespace f4m_14108b720

// @f4 0x14108b860
namespace f4m_14108b860 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_14108b860
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_14108b860(HashTableHeader_14108b860* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_14108b860

// @f4 0x14108b8d0
namespace f4m_14108b8d0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_14108b8d0 { uint64_t key; void* value; ScatterEntry_14108b8d0* next; };

struct ScatterTable_14108b8d0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_14108b8d0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_14108b8d0* entries;

    __forceinline ScatterEntry_14108b8d0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_14108b8d0* result = 0;
        if (entries) {
            ScatterEntry_14108b8d0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterTableContains_14108b8d0(ScatterTable_14108b8d0* table, const uint64_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace f4m_14108b8d0

// @f4 0x14108b9c0
namespace f4m_14108b9c0 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_14108c030(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_14108b9c0(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_14108c030(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_14108b9c0

// @f4 0x14108bad0
namespace f4m_14108bad0 {
class BGSSaveGameBuffer;

class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
    virtual void vf1();
    virtual unsigned int GetObjectType();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

class CombatObjectSaveLoadManager {
public:
    CombatObjectBase* GetObjectA(unsigned __int64 auiObjectID) const;
    void SetObject(unsigned __int64 auiObjectID, CombatObjectBase* apObject);
};

class BGSSaveLoadBuffer {};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    char* Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiAlignment, unsigned int auiUnk);

    template <class T>
    void SaveData(const T* apData, unsigned int auiSize, unsigned int auiUnk = 1) {
        if (auiSize == sizeof(T)) {
            T val = *apData;
            unsigned int newPos = iBufferPosition + auiSize;
            if (newPos > iBufferSize)
                ExpandBuffer(newPos);
            *(T*)(Buffer + iBufferPosition) = val;
            iBufferPosition = newPos;
        } else {
            SaveDataEndian(apData, auiSize, sizeof(T), auiUnk);
        }
    }

protected:
    void ExpandBuffer(unsigned int auiSize);
};

class BGSLoadGameBuffer;
class BGSLoadFormBuffer;

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    char pad18[0x18];
};

template <class T1, class T2, class T3, class T4>
class CombatObjectT : public CombatObjectBase {
public:
    static void Save(T3* apSaveGameBuffer, T1* apCombatObject);
};

class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer> {
};

extern "C" {
    extern __declspec(thread) CombatObjectSaveLoadManager* DAT_146a8c8e8;
}

// src: PC_PDB_2019 0x14108bad0
template <>
void CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::Save(
    BGSSaveFormBuffer* apSaveGameBuffer, CombatFormObject* apCombatObject)
{
    unsigned __int64 uicombatObjectID = (unsigned __int64)apCombatObject;
    if (apCombatObject != 0) {
        if (!DAT_146a8c8e8->GetObjectA(uicombatObjectID)) {
            uicombatObjectID |= 1;
            apSaveGameBuffer->SaveData(&uicombatObjectID, 8);
            unsigned int uiobjectType = apCombatObject->GetObjectType();
            apSaveGameBuffer->SaveData(&uiobjectType, 4);
            DAT_146a8c8e8->SetObject(uicombatObjectID & ~1ULL, apCombatObject);
            apCombatObject->SaveGame(apSaveGameBuffer);
            return;
        }
    }
    apSaveGameBuffer->SaveData(&uicombatObjectID, 8);
}
}   // namespace f4m_14108bad0

// @f4 0x14108bbf0
namespace f4m_14108bbf0 {
class BGSSaveGameBuffer;

class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
    virtual void vf1();
    virtual unsigned int GetObjectType();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

class CombatObjectSaveLoadManager {
public:
    CombatObjectBase* GetObjectA(unsigned __int64 auiObjectID) const;
    void SetObject(unsigned __int64 auiObjectID, CombatObjectBase* apObject);
};

class BGSSaveLoadBuffer {};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    char* Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiAlignment, unsigned int auiUnk);

    template <class T>
    void SaveData(const T* apData, unsigned int auiSize, unsigned int auiUnk = 1) {
        if (auiSize == sizeof(T)) {
            T val = *apData;
            unsigned int newPos = iBufferPosition + auiSize;
            if (newPos > iBufferSize)
                ExpandBuffer(newPos);
            *(T*)(Buffer + iBufferPosition) = val;
            iBufferPosition = newPos;
        } else {
            SaveDataEndian(apData, auiSize, sizeof(T), auiUnk);
        }
    }

protected:
    void ExpandBuffer(unsigned int auiSize);
};

class BGSLoadGameBuffer;
class BGSLoadFormBuffer;

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    char pad18[0x18];
};

template <class T1, class T2, class T3, class T4>
class CombatObjectT : public CombatObjectBase {
public:
    static void Save(T3* apSaveGameBuffer, T1* apCombatObject);
};

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

extern "C" {
    extern __declspec(thread) CombatObjectSaveLoadManager* DAT_146a8c8e8;
}

// src: PC_PDB_2019 0x14108bbf0
template <>
void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(
    BGSSaveGameBuffer* apSaveGameBuffer, CombatObject* apCombatObject)
{
    unsigned __int64 uicombatObjectID = (unsigned __int64)apCombatObject;
    if (apCombatObject != 0) {
        if (!DAT_146a8c8e8->GetObjectA(uicombatObjectID)) {
            uicombatObjectID |= 1;
            apSaveGameBuffer->SaveData(&uicombatObjectID, 8);
            unsigned int uiobjectType = apCombatObject->GetObjectType();
            apSaveGameBuffer->SaveData(&uiobjectType, 4);
            DAT_146a8c8e8->SetObject(uicombatObjectID & ~1ULL, apCombatObject);
            apCombatObject->SaveGame(apSaveGameBuffer);
            return;
        }
    }
    apSaveGameBuffer->SaveData(&uicombatObjectID, 8);
}
}   // namespace f4m_14108bbf0

// @f4 0x14108bd10
namespace f4m_14108bd10 {
// src: PC_PDB_2019 (BGSSaveGameBuffer: the buffer at 0x08, its size at 0x10, the write position at 0x14)
class BGSSaveGameBuffer
{
public:
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiElementSize);

    template <class T>
    void SaveData(const T& arValue)
    {
        if (sizeof(T) > 8)
        {
            SaveDataEndian(&arValue, sizeof(T), 1, sizeof(T));
            return;
        }
        const T kValue = arValue;
        const unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(&Buffer[iBufferPosition]) = kValue;
        iBufferPosition = uiNewPosition;
    }

protected:
    void ExpandBuffer(unsigned int auiMinSize);

    void* pVTable;               // 0x00
    char* Buffer;                    // 0x08 (the save/load buffer)
    unsigned int iBufferSize;        // 0x10
    unsigned int iBufferPosition;    // 0x14
};

class BGSLoadGameBuffer;
class CombatObjectSharedSaveLoadManager;

// src: PC_PDB_2019 (CombatObjectBase: slot 2 gives the object's type, slot 3 saves it; names assumed)
class CombatObjectBase : public NiRefObject
{
public:
    virtual unsigned int GetObjectType() const = 0;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) = 0;
};

class CombatSharedObject;

// src: PC_PDB_2019 (CombatObjectSaveLoadManager: saved objects by their id)
class CombatObjectSaveLoadManager
{
public:
    CombatObjectBase* GetObjectA(unsigned __int64 auiID) const;
    void SetObject(unsigned __int64 auiID, CombatObjectBase* apObject);

    char cData[0x40];
};

extern CombatObjectSharedSaveLoadManager* DAT_145a73640;

// src: PC_PDB_2019 (the manager's first base: a polymorphic singleton; name assumed)
class CombatObjectSharedSingleton
{
public:
    virtual ~CombatObjectSharedSingleton();
};

// src: PC_PDB_2019 (CombatObjectSharedSaveLoadManager: the save/load manager after a singleton base)
class CombatObjectSharedSaveLoadManager : public CombatObjectSharedSingleton, public CombatObjectSaveLoadManager
{
public:
    static CombatObjectSharedSaveLoadManager* QInstance() { return DAT_145a73640; }
};

// src: PC_PDB_2019 (CombatObjectT<Object, Manager, SaveBuffer, LoadBuffer>: a combat object saved through its manager)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase
{
public:
    static void Save(SaveBuffer* apSaveGameBuffer, Object* apCombatObject);
};

// src: PC_PDB_2019 (CombatSharedObject)
class CombatSharedObject : public CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// Saves an object's id; the first time it is seen, also its type and data (the id then carries bit 0).
// src: PC_PDB_2019 0x14108bd10
template <>
void CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(BGSSaveGameBuffer* apSaveGameBuffer, CombatSharedObject* apCombatObject)
{
    unsigned __int64 uicombatObjectID = reinterpret_cast<unsigned __int64>(apCombatObject);
    if (apCombatObject && !static_cast<CombatObjectSaveLoadManager*>(CombatObjectSharedSaveLoadManager::QInstance())->GetObjectA(uicombatObjectID))
    {
        uicombatObjectID |= 1;
        apSaveGameBuffer->SaveData(uicombatObjectID);
        const unsigned int uiobjectType = apCombatObject->GetObjectType();
        apSaveGameBuffer->SaveData(uiobjectType);
        static_cast<CombatObjectSaveLoadManager*>(CombatObjectSharedSaveLoadManager::QInstance())->SetObject(uicombatObjectID & ~1ull, apCombatObject);
        apCombatObject->SaveGame(apSaveGameBuffer);
    }
    else
    {
        apSaveGameBuffer->SaveData(uicombatObjectID);
    }
}
}   // namespace f4m_14108bd10

// @f4 0x14108be40
namespace f4m_14108be40 {
// Does nothing (an empty override or callback).
void FUN_14108be40()
{
}
}   // namespace f4m_14108be40

// @f4 0x14108be50
namespace f4m_14108be50 {
// Does nothing (an empty override or callback).
void FUN_14108be50()
{
}
}   // namespace f4m_14108be50

// @f4 0x14108be60
namespace f4m_14108be60 {
// Does nothing (an empty override or callback).
void FUN_14108be60()
{
}
}   // namespace f4m_14108be60

// @f4 0x14108be70
namespace f4m_14108be70 {
// src: PC_PDB_2019 0x14108be70 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, template arguments, bases, slots, layouts, the save
// helpers' layering)

class BGSLoadFormBuffer;

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned __int64 0x1400dc720 and for unsigned int 0x140043fe0, SaveSimpleData<unsigned __int64>
// 0x1400d0030 and <unsigned int> 0x140041a70)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned __int64* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned __int64))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned __int64), aiUnusuedMetaDataArg);
    }
    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (the virtual destructor, DeleteThis, GetObjectType, SaveGame and LoadGame in slots 0 to 4; the
// size, 0x10)
class CombatObjectBase
{
public:
    virtual ~CombatObjectBase();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;

private:
    uint8_t unknown008[0x8];
};

class CombatFormObject;
class CombatObjectSaveLoadManager;

template <class Object, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

// src: PDB 1.10.155 (base, SaveGame and LoadGame, SavePointer)
template <>
class CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>
    : public CombatObjectBase
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const = 0;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer) = 0;

    static void SavePointer(BGSSaveFormBuffer* apSaveGameBuffer, CombatFormObject* apCombatObject);
};

// src: PDB 1.10.155 (base)
class CombatFormObject
    : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>
{
};

// Saves the object as its id (its address), then, for an object, its type, so a load can find or build it. The
// metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::SavePointer(
    BGSSaveFormBuffer* apSaveGameBuffer, CombatFormObject* apCombatObject)
{
    unsigned __int64 uicombatObjectID = reinterpret_cast<unsigned __int64>(apCombatObject);
    apSaveGameBuffer->SaveData(&uicombatObjectID, sizeof(uicombatObjectID), 0);
    if (uicombatObjectID != 0)
    {
        unsigned int uiobjectType = apCombatObject->GetObjectType();
        apSaveGameBuffer->SaveData(&uiobjectType, sizeof(uiobjectType), 0);
    }
}
}   // namespace f4m_14108be70

// @f4 0x14108bf00
namespace f4m_14108bf00 {
// src: PC_PDB_2019 0x14108bf00 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, template arguments, bases, slots, layouts, the save
// helpers' layering)

class BGSLoadGameBuffer;

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned __int64 0x1400dc720 and for unsigned int 0x140043fe0, SaveSimpleData<unsigned __int64>
// 0x1400d0030 and <unsigned int> 0x140041a70)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned __int64* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned __int64))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned __int64), aiUnusuedMetaDataArg);
    }
    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (the virtual destructor, DeleteThis, GetObjectType, SaveGame and LoadGame in slots 0 to 4; the
// size, 0x10)
class CombatObjectBase
{
public:
    virtual ~CombatObjectBase();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;

private:
    uint8_t unknown008[0x8];
};

class CombatObject;
class CombatObjectSaveLoadManager;

template <class Object, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

// src: PDB 1.10.155 (base, SaveGame and LoadGame, SavePointer)
template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
    : public CombatObjectBase
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const = 0;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) = 0;

    static void SavePointer(BGSSaveGameBuffer* apSaveGameBuffer, CombatObject* apCombatObject);
};

// src: PDB 1.10.155 (base)
class CombatObject
    : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// Saves the object as its id (its address), then, for an object, its type, so a load can find or build it. The
// metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SavePointer(
    BGSSaveGameBuffer* apSaveGameBuffer, CombatObject* apCombatObject)
{
    unsigned __int64 uicombatObjectID = reinterpret_cast<unsigned __int64>(apCombatObject);
    apSaveGameBuffer->SaveData(&uicombatObjectID, sizeof(uicombatObjectID), 0);
    if (uicombatObjectID != 0)
    {
        unsigned int uiobjectType = apCombatObject->GetObjectType();
        apSaveGameBuffer->SaveData(&uiobjectType, sizeof(uiobjectType), 0);
    }
}
}   // namespace f4m_14108bf00

// @f4 0x14108bf90
namespace f4m_14108bf90 {
// src: PC_PDB_2019 0x14108bf90 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, template arguments, bases, slots, layouts, the save
// helpers' layering)

class BGSLoadGameBuffer;

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned __int64 0x1400dc720 and for unsigned int 0x140043fe0, SaveSimpleData<unsigned __int64>
// 0x1400d0030 and <unsigned int> 0x140041a70)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned __int64* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned __int64))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned __int64), aiUnusuedMetaDataArg);
    }
    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (the virtual destructor, DeleteThis, GetObjectType, SaveGame and LoadGame in slots 0 to 4; the
// size, 0x10)
class CombatObjectBase
{
public:
    virtual ~CombatObjectBase();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;

private:
    uint8_t unknown008[0x8];
};

class CombatSharedObject;
class CombatObjectSharedSaveLoadManager;

template <class Object, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

// src: PDB 1.10.155 (base, SaveGame and LoadGame, SavePointer)
template <>
class CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
    : public CombatObjectBase
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const = 0;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) = 0;

    static void SavePointer(BGSSaveGameBuffer* apSaveGameBuffer, CombatSharedObject* apCombatObject);
};

// src: PDB 1.10.155 (base)
class CombatSharedObject
    : public CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// Saves the object as its id (its address), then, for an object, its type, so a load can find or build it. The
// metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SavePointer(
    BGSSaveGameBuffer* apSaveGameBuffer, CombatSharedObject* apCombatObject)
{
    unsigned __int64 uicombatObjectID = reinterpret_cast<unsigned __int64>(apCombatObject);
    apSaveGameBuffer->SaveData(&uicombatObjectID, sizeof(uicombatObjectID), 0);
    if (uicombatObjectID != 0)
    {
        unsigned int uiobjectType = apCombatObject->GetObjectType();
        apSaveGameBuffer->SaveData(&uiobjectType, sizeof(uiobjectType), 0);
    }
}
}   // namespace f4m_14108bf90
