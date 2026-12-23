// src/f4staging/f4blk_1401b0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x1401b3030
namespace f4m_1401b3030 {
// src: PC_PDB_2019 0x1401b3030
class BSFixedStringCS {
public:
    const char* QString() const;
    const char* pData;
};
class BGSLocalizedString {
public:
    BSFixedStringCS StringData;
    bool GetEquals(const char* apOtherString) const;
};
bool BGSLocalizedString::GetEquals(const char* apOtherString) const
{
    bool bEqual = false;
    if (apOtherString) {
        const char* pcThis = StringData.QString();
        bool bHasID = false;
        if (pcThis) bHasID = strncmp(pcThis, "<ID=", 4) == 0;
        if (bHasID) pcThis += 13;
        bEqual = strcmp(pcThis, apOtherString) == 0;
    }
    return bEqual;
}
}   // namespace f4m_1401b3030

// @f4 0x1401b30b0
namespace f4m_1401b30b0 {
class TESFile {
public:
  char fileState[0x70], filename[260];
  char recordState[0x2b8 - 0x174];
  unsigned actualChunkSize;
  bool GetChunkData(void *, unsigned) throw();
  bool GetChunkData(char *) throw();
};
extern void FUN_141b41d40(BSFixedString *, const char *) throw();
extern void FUN_141b41e60(BSFixedString *) throw();
extern const char *FUN_141b41fe0(const BSFixedString *) throw();
extern __declspec(thread) unsigned DAT_146a8c9c0;
class ScopedMemoryContext {
public:
  ScopedMemoryContext(unsigned context) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  void Restore() { DAT_146a8c9c0 = previous; }

private:
  unsigned previous;
};
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned) throw();
static inline unsigned Hash(const BSFixedString &key) {
  unsigned hash;
  FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
  return hash;
}
struct PersistentStringInfo;
template <class T> struct Entry {
  BSStringPool::Entry *key;
  T *value;
  Entry *next;
};
struct NoOpPreviousValueFunctor {};
extern bool FUN_1401b4ef0(void *, void *, unsigned, const BSFixedString &,
                          PersistentStringInfo *const &,
                          NoOpPreviousValueFunctor &) throw();
extern void FUN_1401b7650(void *) throw();
template <class T> struct Table {
  unsigned flags, capacity, freeCount, lastFree;
  Entry<T> *sentinel;
  void *allocator;
  Entry<T> *entries;
  __forceinline Entry<T> *Find(const BSFixedString &key, unsigned hash) const {
    Entry<T> *found = 0;
    if (entries) {
      Entry<T> *entry = entries + (hash & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key.pData) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }
  __forceinline void SetAt(const BSFixedString &key, T *const &value);
};
template <>
__forceinline void
Table<PersistentStringInfo>::SetAt(const BSFixedString &key,
                                   PersistentStringInfo *const &value) {
  NoOpPreviousValueFunctor prev;
  unsigned hash = Hash(key);
  while (!FUN_1401b4ef0(this, entries, hash, key, value, prev))
    FUN_1401b7650(this);
}
extern Table<PersistentStringInfo> DAT_1436d9538;
extern void *DAT_1436d9508;
extern PersistentStringInfo *FUN_1401b5780(void *, const char *,
                                           void *) throw();
class BSFixedStringCS {
public:
  BSStringPool::Entry *pData;
  static const BSFixedStringCS &QEmptyString() throw();
  BSFixedStringCS &operator=(const BSFixedStringCS &) throw();
  BSFixedStringCS &operator<<(const char *) throw();
};
extern void FUN_1401b7940(PersistentStringInfo *, unsigned,
                          BSFixedStringCS &) throw();
extern bool FUN_140132100(const TESFile *) throw();
class BGSLocalizedString {
public:
  BSFixedStringCS StringData;
  void LoadChunk(TESFile &arFile);
};

// src: PC_PDB_2019 0x1401b30b0
void BGSLocalizedString::LoadChunk(TESFile &arFile) {
  ScopedMemoryContext context(97);
  if (FUN_140132100(&arFile)) {
    unsigned uiid;
    arFile.GetChunkData(&uiid, sizeof(uiid));
    if (uiid == 0) {
      StringData = BSFixedStringCS::QEmptyString();
    } else {
      BSFixedString filename;
      FUN_141b41d40(&filename, arFile.filename);
      PersistentStringInfo *info;
      Entry<PersistentStringInfo> *entry;
      {
        unsigned hash;
        FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(filename.pData),
                      0);
        entry = DAT_1436d9538.Find(filename, hash);
      }
      bool valid = entry != 0;
      if (valid)
        info = entry->value;
      if (!valid || !info) {
        void *storage = MemoryManager::Instance().Allocate(0x38, 0, false);
        PersistentStringInfo *created;
        if (storage) {
          info =
              FUN_1401b5780(storage, FUN_141b41fe0(&filename), DAT_1436d9508);
          created = info;
        } else {
          info = 0;
          created = info;
        }
        DAT_1436d9538.SetAt(filename, created);
      }
      FUN_1401b7940(info, uiid, StringData);
      FUN_141b41e60(&filename);
    }
  } else if (arFile.actualChunkSize) {
    char tmp[2048];
    if (arFile.actualChunkSize > sizeof(tmp)) {
      MemoryManager::AutoScrapBuffer buf(arFile.actualChunkSize, 8);
      char *text = static_cast<char *>(buf.pPtr);
      arFile.GetChunkData(text);
      StringData << text;
    } else {
      arFile.GetChunkData(tmp);
      StringData << tmp;
    }
  }
  context.Restore();
}
}   // namespace f4m_1401b30b0

// @f4 0x1401b3370
namespace f4m_1401b3370 {
struct Integer {
    int value;
};

Integer* FUN_1401b3370(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace f4m_1401b3370

// @f4 0x1401b3380
namespace f4m_1401b3380 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct Stream;

bool FUN_140132100(Stream* stream);
void FUN_1401317f0(Stream* stream, void* value, uint32_t size);

void FUN_1401b3380(void* value, Stream* stream)
{
    ContextSave context(0x61);
    if (FUN_140132100(stream))
        FUN_1401317f0(stream, value, 4);
    context.Restore();
}
}   // namespace f4m_1401b3380

// @f4 0x1401b3880
namespace f4m_1401b3880 {
namespace detail {
    template <class CharT, bool CaseSensitive> class BSFixedString;
}
typedef detail::BSFixedString<char, true> BSFixedStringCS;
const char* FUN_141b42900(const BSFixedStringCS& text);

// src: strips the 13-character localization ID when the string starts with "<ID=".
const char* GetTextAfterLocalizationId_1401b3880(const BSFixedStringCS& text)
{
    const char* data = FUN_141b42900(text);
    bool hasID = false;
    if (data)
        hasID = strncmp(data, "<ID=", 4) == 0;
    if (hasID)
        data += 13;
    return data;
}
}   // namespace f4m_1401b3880

// @f4 0x1401b38d0
namespace f4m_1401b38d0 {
namespace detail {
    template <class CharT, bool CaseSensitive> class BSFixedString;
}
typedef detail::BSFixedString<char, true> BSFixedStringCS;
uint32_t FUN_141b42a90(const BSFixedStringCS& text);
const char* FUN_141b42900(const BSFixedStringCS& text);

// src: stored text length and the localized string's 13-character ID prefix.
uint32_t GetLocalizedTextLength(const BSFixedStringCS& text)
{
    uint32_t length = FUN_141b42a90(text);
    const char* data = FUN_141b42900(text);
    bool hasID = false;
    if (data)
        hasID = strncmp(data, "<ID=", 4) == 0;
    if (hasID)
        length -= 13;
    return length;
}
}   // namespace f4m_1401b38d0

// @f4 0x1401b3ba0
namespace f4m_1401b3ba0 {
extern unsigned char DAT_1458d4ad0;

void FUN_1401b3ba0()
{
    DAT_1458d4ad0 = 0;
}
}   // namespace f4m_1401b3ba0

// @f4 0x1401b3bb0
namespace f4m_1401b3bb0 {
class MemoryManager;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();
extern void FUN_141b0f2e0(MemoryManager* self, void* apMem, bool abAlignmentRequired) throw();

static __forceinline void Free(void* p) throw() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), p, false);
}

class BSFixedString {
    const char* data;
public:
    ~BSFixedString() throw();
};
class BSFixedStringCS {
    const char* data;
public:
    ~BSFixedStringCS() throw();
};

struct BSTScatterTableDefaultKVStorage {};
template<class K> struct BSTScatterTableDefaultHashPolicy {};
template<class E> struct BSTScatterTableHeapAllocator {};
template<class K, class V, class S> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template<class K, class V, class S, class H, class A, unsigned N> struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<K, V, S> Entry;
};
template<class Traits> class BSTScatterTableBase {
public:
    typedef typename Traits::Entry Entry;
    unsigned traits, capacity, freeCount, lastFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
protected:
    ~BSTScatterTableBase() throw();
};
template<class K, class V> struct HashTraits {
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<Entry>, 8> Type;
};
template<class K, class V> class BSTHashMap {
public:
    void* hashPolicy;
    class Table : public BSTScatterTableBase<typename HashTraits<K, V>::Type> {} table;
};

struct LocalizedStringFile {
    static void operator delete(void* p) throw() { Free(p); }
    BSTHashMap<unsigned, BSFixedStringCS> strings;
    BSFixedString fileName;
};
class StringFileTable;
extern void FUN_1401b65e0(StringFileTable* self) throw();  // StringFileTable::~StringFileTable

template<class V> struct StringMap {
    typedef BSTScatterTableEntry<BSFixedString, V*, BSTScatterTableDefaultKVStorage> Entry;
    unsigned traits, capacity, freeCount, lastFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
};
static __forceinline void DeleteValue(LocalizedStringFile* p) throw() { delete p; }
static __forceinline void DeleteValue(StringFileTable* p) throw() {
    if (p) {
        FUN_1401b65e0(p);
        Free(p);
    }
}
template<class V> static __forceinline void Clear(StringMap<V>& map) throw() {
    if (map.entries) {
        typename StringMap<V>::Entry* entry = map.entries;
        for (unsigned remaining = map.capacity; remaining--; ++entry) {
            if (entry->next) {
                DeleteValue(entry->value);
                entry->next = 0;
                entry->key.~BSFixedString();
            }
        }
    } else {
        map.capacity = 0;
    }
    map.freeCount = map.capacity;
    map.lastFree = map.capacity;
}

extern StringMap<LocalizedStringFile> DAT_1436d9538;
extern StringMap<StringFileTable> DAT_1436d9568;
extern StringMap<StringFileTable> DAT_1436d9598;

namespace BGSLocalizedStrings {
// src: PC_PDB_2019 0x1401b3bb0
void KillSDM() {
    Clear(DAT_1436d9538);
    Clear(DAT_1436d9568);
    Clear(DAT_1436d9598);
}
}
}   // namespace f4m_1401b3bb0

// @f4 0x1401b3db0
namespace f4m_1401b3db0 {
class TESFile {
public:
    char fileState[0x70], filename[260];
};
class BSFixedString {
public:
    explicit BSFixedString(const char*) throw();
    ~BSFixedString() throw();
    const char* QString() const throw();
    const char* data;
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
class ScopedMemoryContext {
public:
    ScopedMemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }
private:
    unsigned previous;
};
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char*, unsigned*) throw();
extern void* FUN_141b0efd0(MemoryManager*, unsigned __int64, unsigned, bool) throw();
static inline void* AllocateStringInfo() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, 56, 0, false);
}
extern void FUN_141b10830(unsigned&, unsigned __int64, unsigned) throw();
static inline unsigned Hash(const BSFixedString& key) {
    unsigned hash;
    FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(key.data), 0);
    return hash;
}
struct PersistentStringInfo;
struct StringFileInfo;
template<class T> struct Entry {
    const char* key;
    T* value;
    Entry* next;
};
struct NoOpPreviousValueFunctor {};
extern bool FUN_1401b4ef0(void*, void*, unsigned, const BSFixedString&, PersistentStringInfo* const&, NoOpPreviousValueFunctor&) throw();
extern bool FUN_1401b5060(void*, void*, unsigned, const BSFixedString&, StringFileInfo* const&, NoOpPreviousValueFunctor&) throw();
extern void FUN_1401b7650(void*) throw();
extern void FUN_1401b7760(void*) throw();
template<class T> struct Table {
    unsigned flags, capacity, freeCount, lastFree;
    Entry<T>* sentinel;
    void* allocator;
    Entry<T>* entries;
    __forceinline Entry<T>* Find(const BSFixedString& key) const {
        unsigned hash = Hash(key);
        Entry<T>* found = 0;
        if (entries) {
            Entry<T>* entry = entries + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key.data) { found = entry; break; }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }
    __forceinline bool GetAt(const BSFixedString& key, T*& value) const {
        Entry<T>* entry = Find(key);
        bool valid = entry != 0;
        if (valid) value = entry->value;
        return valid;
    }
    __forceinline void SetAt(const BSFixedString& key, T* const& value);
};
template<> __forceinline void Table<PersistentStringInfo>::SetAt(const BSFixedString& key, PersistentStringInfo* const& value) {
    NoOpPreviousValueFunctor prev;
    unsigned hash = Hash(key);
    while (!FUN_1401b4ef0(this, entries, hash, key, value, prev))
        FUN_1401b7650(this);
}
template<> __forceinline void Table<StringFileInfo>::SetAt(const BSFixedString& key, StringFileInfo* const& value) {
    NoOpPreviousValueFunctor prev;
    unsigned hash = Hash(key);
    while (!FUN_1401b5060(this, entries, hash, key, value, prev))
        FUN_1401b7760(this);
}
extern Table<PersistentStringInfo> DAT_1436d9538;
extern Table<StringFileInfo> DAT_1436d9568, DAT_1436d9598;
extern void *DAT_1436d9508, *DAT_1436d9510, *DAT_1436d9518;
extern bool DAT_1436d95c8, DAT_1436d95e0;
extern PersistentStringInfo* FUN_1401b5780(void*, const char*, void*) throw();
extern StringFileInfo* FUN_1401b5db0(void*, const char*, void*, bool) throw();

namespace BGSLocalizedStrings {
// src: PC_PDB_2019 0x1401b3db0
void Precache(const TESFile& arFile) {
    ScopedMemoryContext context(97);
    BSFixedString filename(arFile.filename);
    PersistentStringInfo* ppsi;
    if (!DAT_1436d9538.GetAt(filename, ppsi) || !ppsi) {
        void* mem = AllocateStringInfo();
        DAT_1436d9538.SetAt(filename, mem ? FUN_1401b5780(mem, filename.QString(), DAT_1436d9508) : 0);
    }
    StringFileInfo* psfi;
    if (!DAT_1436d9568.GetAt(filename, psfi) || !psfi) {
        void* mem = AllocateStringInfo();
        StringFileInfo* info;
        if (mem) {
            bool localized = DAT_1436d95c8;
            info = FUN_1401b5db0(mem, filename.QString(), DAT_1436d9510, localized);
        } else {
            info = 0;
        }
        DAT_1436d9568.SetAt(filename, info);
    }
    if (!DAT_1436d9598.GetAt(filename, psfi) || !psfi) {
        void* mem = AllocateStringInfo();
        StringFileInfo* info;
        if (mem) {
            bool localized = DAT_1436d95e0;
            info = FUN_1401b5db0(mem, filename.QString(), DAT_1436d9518, localized);
        } else {
            info = 0;
        }
        DAT_1436d9598.SetAt(filename, info);
    }
}
}
}   // namespace f4m_1401b3db0
