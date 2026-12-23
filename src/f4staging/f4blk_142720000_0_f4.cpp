// src/f4staging/f4blk_142720000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142720400
namespace f4m_142720400 {
struct BSFixedString;
void FUN_141b41ca0(BSFixedString *);
void FUN_141b41e60(BSFixedString *);
void FUN_141b41d70(BSFixedString *, const BSFixedString *);

struct BSFixedString
{
    const char *entry;
    BSFixedString()
    {
        FUN_141b41ca0(this);
    }
    ~BSFixedString()
    {
        FUN_141b41e60(this);
    }
};

namespace BSScript
{
class ICachedErrorMessage;
class ErrorLogger;
namespace Internal
{
struct ReadableStringTable
{
    void *scrapPages;
    void *entries;
    int indexSize;
};
} // namespace Internal
} // namespace BSScript

void FUN_14270a120(BSScript::ICachedErrorMessage *);
void FUN_14270a140(BSScript::ICachedErrorMessage *);
void FUN_14270ab20(BSScript::ErrorLogger *, const BSScript::ICachedErrorMessage &, const char *,
                   unsigned);

namespace BSScript
{
class __declspec(novtable) ICachedErrorMessage
{
  public:
    ICachedErrorMessage()
    {
        FUN_14270a120(this);
    }
    virtual ~ICachedErrorMessage()
    {
        FUN_14270a140(this);
    }
    virtual void GetErrorMsg(BSFixedString &) const = 0;
};

namespace Internal
{
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage
{
    T message;
    BSFixedString cache;

  public:
    explicit CachedErrorMessageImpl(T text) : message(text)
    {
    }
    virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
class IStore
{
  public:
    virtual ~IStore();
    virtual size_t GetSize() const = 0;
    virtual size_t GetPosition() const = 0;
    virtual unsigned Seek(size_t offset, unsigned origin) const = 0;
    virtual unsigned Read(size_t size, void *out) const = 0;
    virtual unsigned Write(size_t, const void *) = 0;
    virtual void StoreSlot6() = 0;
    virtual void StoreSlot7() = 0;
    virtual const BSFixedString &GetName() const = 0;
    template <class T> bool ReadValue(T &value) const
    {
        T temp;
        if (Read(sizeof(T), &temp))
            return false;
        value = temp;
        return true;
    }
};
} // namespace BSScript
typedef BSScript::Internal::ReadableStringTable StringTable;
typedef BSScript::IStore Store;
typedef BSScript::ErrorLogger Logger;
bool FUN_14270e130(StringTable *, Store *, BSFixedString *);

extern const char *FUN_141b41fe0(const BSFixedString *);

extern void FUN_141b10830(unsigned *, const char *, unsigned);
struct FlagMap;
extern void FUN_14272e430(FlagMap *);
struct FlagEntry
{
    BSFixedString name;
    unsigned char index;
    FlagEntry *next;
    void construct(const BSFixedString &key, const unsigned char &value, FlagEntry *tail)
    {
        FUN_141b41d70(&name, &key);
        index = value;
        next = tail;
    }
};
struct FlagMap
{
    unsigned flags, capacity, freeCount, lastFree;
    FlagEntry *sentinel;
    void *allocator;
    FlagEntry *entries;
    bool updateExisting(FlagEntry *home, const BSFixedString &name,
                        const unsigned char &index) const
    {
        FlagEntry *entry = home;
        do
        {
            if (entry->name.entry == name.entry)
            {
                entry->index = index;
                return true;
            }
            entry = entry->next;
        } while (entry != sentinel);
        return false;
    }
    void insertCollision(FlagEntry *base, FlagEntry *home, FlagEntry *spare,
                         const BSFixedString &name, const unsigned char &index)
    {
        FlagEntry *owner = base + (hash(home->name) & (capacity - 1));
        if (home == owner)
        {
            spare->construct(name, index, home->next);
            home->next = spare;
        }
        else
        {
            while (owner->next != home)
                owner = owner->next;
            memcpy_s(spare, sizeof(FlagEntry), home, sizeof(FlagEntry));
            owner->next = spare;
            home->construct(name, index, sentinel);
        }
    }
    bool tryInsert(unsigned hashValue, const BSFixedString &name, const unsigned char &index)
    {
        FlagEntry *base = entries;
        if (base)
        {
            unsigned mask = capacity - 1;
            FlagEntry *home = base + (hashValue & mask);
            if (!home->next)
            {
                home->construct(name, index, sentinel);
                --freeCount;
                return true;
            }
            if (updateExisting(home, name, index))
                return true;
            FlagEntry *spare = 0;
            unsigned available = freeCount;
            if (available)
            {
                while (!spare)
                {
                    lastFree = (lastFree - 1) & mask;
                    if (!entries[lastFree].next)
                        spare = entries + lastFree;
                }
                freeCount = available - 1;
                insertCollision(base, home, spare, name, index);
                return true;
            }
        }
        return false;
    }
    static unsigned hash(const BSFixedString &name)
    {
        unsigned result;
        FUN_141b10830(&result, name.entry, 0);
        return result;
    }
};
struct UnlinkedScriptObject
{
    unsigned char objectMetadata[0x98];
    FlagMap userFlags;
};
struct CompiledScriptLoader
{
    void *vtable;
    Logger *logger;
    Store *store;
    StringTable stringTable;
};
bool FUN_142720400(CompiledScriptLoader *reader, UnlinkedScriptObject *object)
{
    bool ok = true;
    unsigned short count = 0;
    if (!reader->store->ReadValue(count))
    {
        const char *source = FUN_141b41fe0(&reader->store->GetName());
        Logger *logger = reader->logger;
        FUN_14270ab20(logger,
                      BSScript::Internal::CachedErrorMessageImpl<const char *>(
                          "Error reading user flag info count from store."),
                      source, 3);
        ok = false;
    }
    for (unsigned i = 0; ok && i < count; ++i)
    {
        BSFixedString name;
        if (!FUN_14270e130(&reader->stringTable, reader->store, &name))
        {
            const char *source = FUN_141b41fe0(&reader->store->GetName());
            Logger *logger = reader->logger;
            FUN_14270ab20(logger,
                          BSScript::Internal::CachedErrorMessageImpl<const char *>(
                              "Error reading user flag name from store."),
                          source, 3);
            ok = false;
        }
        if (ok)
        {
            unsigned char index;
            if (!reader->store->ReadValue(index))
            {
                const char *source = FUN_141b41fe0(&reader->store->GetName());
                Logger *logger = reader->logger;
                FUN_14270ab20(logger,
                              BSScript::Internal::CachedErrorMessageImpl<const char *>(
                                  "Error reading user flag index from store."),
                              source, 3);
                ok = false;
            }
            else
            {
                FlagMap &map = object->userFlags;
                unsigned hashValue = FlagMap::hash(name);
                while (!map.tryInsert(hashValue, name, index))
                    FUN_14272e430(&map);
            }
        }
    }
    return ok;
}
}   // namespace f4m_142720400

// @f4 0x142720760
namespace f4m_142720760 {
class BSFixedString;
void FUN_141b41ca0(BSFixedString *);
void FUN_141b41e60(BSFixedString *);

class BSFixedString {
public:
  const char *entry;
  BSFixedString() { FUN_141b41ca0(this); }
  ~BSFixedString() { FUN_141b41e60(this); }
};

namespace BSScript {
class ICachedErrorMessage;
class ErrorLogger;
namespace Internal {
struct ReadableStringTable {
  void *scrapPages;
  void *entries;
  int indexSize;
};
} // namespace Internal
} // namespace BSScript

void FUN_14270a120(BSScript::ICachedErrorMessage *);
void FUN_14270a140(BSScript::ICachedErrorMessage *);
void FUN_14270ab20(BSScript::ErrorLogger *,
                   const BSScript::ICachedErrorMessage &, const char *,
                   unsigned);

namespace BSScript {
class __declspec(novtable) ICachedErrorMessage {
public:
  ICachedErrorMessage() { FUN_14270a120(this); }
  virtual ~ICachedErrorMessage() { FUN_14270a140(this); }
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};

namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T message;
  BSFixedString cache;

public:
  explicit CachedErrorMessageImpl(T text) : message(text) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
class IStore {
public:
  virtual ~IStore();
  virtual size_t GetSize() const = 0;
  virtual size_t GetPosition() const = 0;
  virtual unsigned Seek(size_t offset, unsigned origin) const = 0;
  virtual unsigned Read(size_t size, void *out) const = 0;
  virtual unsigned Write(size_t, const void *) = 0;
  virtual void StoreSlot6() = 0;
  virtual void StoreSlot7() = 0;
  virtual const BSFixedString &GetName() const = 0;
  template <class T> bool ReadValue(T &value) const {
    T temp;
    if (Read(sizeof(T), &temp))
      return false;
    value = temp;
    return true;
  }
};
} // namespace BSScript
typedef BSScript::Internal::ReadableStringTable StringTable;
typedef BSScript::IStore Store;
typedef BSScript::ErrorLogger Logger;
bool FUN_14270e130(StringTable *, Store *, BSFixedString *);

extern const char *FUN_141b41fe0(const BSFixedString *);

extern const char DAT_14307d398;
namespace BSScript {
namespace UnlinkedTypes {
struct Object {
  char classInfo[0xc0];
  BSFixedString name;
};
} // namespace UnlinkedTypes
struct NameCapture {
  const BSFixedString &name;
};
struct ErrorMessageBase {
  const void *methods;
  ErrorMessageBase(const void *vt) {
    FUN_14270a120(reinterpret_cast<ICachedErrorMessage *>(this));
    methods = vt;
  }
  ~ErrorMessageBase() {
    FUN_14270a140(reinterpret_cast<ICachedErrorMessage *>(this));
  }
};
struct MissingNameMessage : ErrorMessageBase {
  const NameCapture *message;
  BSFixedString cache;
  MissingNameMessage(const NameCapture &n)
      : ErrorMessageBase(&DAT_14307d398), message(&n) {}
};
} // namespace BSScript
extern void FUN_14278edf0(BSScript::UnlinkedTypes::Object *);
namespace BSScript {
class CompiledScriptLoader {
  void *loaderMethods;
  ErrorLogger &rErrorHandler;
  IStore *pScriptStore;
  Internal::ReadableStringTable StringTable;
  unsigned char ucFileMajorVersion, ucFileMinorVersion, ucLoadFlags;

protected:
  bool ReadObject(UnlinkedTypes::Object &);

protected:
  bool FindObject(UnlinkedTypes::Object &, const BSFixedString &);
};
// src: PC_PDB_2019 0x142720760
bool CompiledScriptLoader::FindObject(UnlinkedTypes::Object &arUnlinkedClass,
                                      const BSFixedString &asObjectName) {
  bool ok = true;
  unsigned short count = 0;
  if (!pScriptStore->ReadValue(count)) {
    const char *source = FUN_141b41fe0(&pScriptStore->GetName());
    ErrorLogger &logger = rErrorHandler;
    FUN_14270ab20(&logger,
                  Internal::CachedErrorMessageImpl<const char *>(
                      "Error reading object count from store."),
                  source, 3);
    ok = false;
  }
  bool found = false;
  for (int i = 0; ok && !found && i < count; ++i) {
    FUN_14278edf0(&arUnlinkedClass);
    if (!FUN_14270e130(&StringTable, pScriptStore, &arUnlinkedClass.name)) {
      const char *source = FUN_141b41fe0(&pScriptStore->GetName());
      ErrorLogger &logger = rErrorHandler;
      FUN_14270ab20(&logger,
                    Internal::CachedErrorMessageImpl<const char *>(
                        "Error reading object name from store."),
                    source, 3);
      ok = false;
    }
    if (ok) {
      int size;
      if (!pScriptStore->ReadValue(size)) {
        const char *source = FUN_141b41fe0(&pScriptStore->GetName());
        ErrorLogger &logger = rErrorHandler;
        FUN_14270ab20(&logger,
                      Internal::CachedErrorMessageImpl<const char *>(
                          "Error reading object size from store."),
                      source, 3);
        ok = false;
      } else if (arUnlinkedClass.name.entry != asObjectName.entry) {
        pScriptStore->Seek(size, 1);
      } else {
        ok = ReadObject(arUnlinkedClass);
        found = true;
      }
    }
  }
  if (ok && !found) {
    const char *source = FUN_141b41fe0(&pScriptStore->GetName());
    NameCapture capture = {asObjectName};
    ErrorLogger &logger = rErrorHandler;
    MissingNameMessage error(capture);
    FUN_14270ab20(&logger, reinterpret_cast<const ICachedErrorMessage &>(error),
                  source, 2);
  }
  return ok;
}
} // namespace BSScript
}   // namespace f4m_142720760
