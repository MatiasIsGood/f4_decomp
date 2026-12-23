#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSScript_ICachedErrorMessage.h"
#include "BSScript_ErrorLogger.h"

extern const char DAT_14307d120[]; // State name read failed.
extern const char DAT_14307d148[]; // Function count read failed.
extern const char DAT_14307d1f8[]; // Function name read failed.
extern const char DAT_14307d178[51];
extern const char DAT_14307d488, DAT_14307d4a0;
extern const BSFixedString DAT_14671e948; // Empty state name.
extern const BSFixedString DAT_14671e970; // Display name for the empty state.

class ScrapHeap {
  public:
    void Deallocate(void*);
};
namespace BSCRC32 {
void GenerateCRC(unsigned&, unsigned __int64, unsigned);
}
namespace BSScript {
namespace UnlinkedTypes {
class Function {
  public:
    BSFixedString sReturnType, sDocString;
    bool bNative, bStatic;
    ~Function();
    // Each allocation records the owning scrap heap immediately before the object.
    static void operator delete(void* p) {
        ScrapHeap** block = static_cast<ScrapHeap**>(p) - 1;
        (*block)->Deallocate(block);
    }
};
}
}
struct NoOpPreviousValueFunctor {};
// Both calls take the scatter table subobject. SetAt receives the entry array and two references.
extern bool FUN_1427279b0(void*, void*, unsigned, const BSFixedString&,
                          BSScript::UnlinkedTypes::Function* const&, NoOpPreviousValueFunctor&);
extern void FUN_14272e770(void*);
template <class K, class V> struct BSTScatterTableBase {
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };
    unsigned hashPolicy, uiCapacity, uiFree, uiGood;
    Entry* pSentinel;
    ScrapHeap* pScrapHeap;
    Entry* pEntries;
    __forceinline void Clear() {
        Entry* entry = pEntries;
        if (entry) {
            unsigned left = uiCapacity;
            while (left--) {
                if (entry->pNext) {
                    delete entry->value;
                    entry->pNext = 0;
                    entry->key.~K();
                }
                ++entry;
            }
        } else
            uiCapacity = 0;
        uiGood = uiFree = uiCapacity;
    }
    static unsigned Hash(const K& key) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key.pData), 0);
        return crc;
    }
    __forceinline bool Contains(const K& key) const {
        unsigned hash = Hash(key);
        if (pEntries) {
            const Entry* entry = &pEntries[(uiCapacity - 1) & hash];
            if (entry && entry->pNext) {
                do {
                    if (entry->key.pData == key.pData)
                        return true;
                    entry = entry->pNext;
                } while (entry && entry != pSentinel);
            }
        }
        return false;
    }
    __forceinline void SetAt(const K& key, const V& value, NoOpPreviousValueFunctor& previous) {
        unsigned hash = Hash(key);
        while (!FUN_1427279b0(this, pEntries, hash, key, value, previous))
            FUN_14272e770(this);
    }
};
struct BSTScrapHashMapPad {
    void* policy;
};
template <class K, class V>
class BSTScrapHashMap : public BSTScrapHashMapPad, public BSTScatterTableBase<K, V> {};
typedef BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::Function*> FunctionMap;
class BSStorage {
  public:
    virtual ~BSStorage();
    virtual size_t GetSize() const = 0;
    virtual size_t GetPosition() const = 0;
    virtual unsigned Seek(size_t, unsigned) const = 0;
    virtual unsigned Read(size_t, void*) const = 0;
    virtual unsigned Write(size_t, const void*) = 0;
    template <class T> bool ReadValue(T& out) const {
        T value;
        if (Read(sizeof(T), &value))
            return false;
        out = value;
        return true;
    }
};
// The cached message and its source go to the private logger overload.
extern void FUN_14270ab20(BSScript::ErrorLogger*, const BSScript::ICachedErrorMessage&, const char*,
                          BSScript::ErrorLogger::Severity);
namespace BSScript {
class IStore : public BSStorage {
  public:
    virtual void Open() = 0;
    virtual void Close() = 0;
    virtual const BSFixedString& GetName() const = 0;
};

struct DuplicateFunction {
    const BSFixedString& name;
    const BSFixedString& state;
};
struct DuplicateStaticFunction {
    const BSFixedString& name;
};
// Both captured messages install a distinct virtual table after constructing the common base.
struct CapturedMessageBase;
extern void FUN_14270a120(CapturedMessageBase*);
extern void FUN_14270a140(CapturedMessageBase*);
struct CapturedMessageBase {
    const void* methods;
    // The logger dispatches through the table at the start of this base.
    operator const ICachedErrorMessage&() const {
        return *reinterpret_cast<const ICachedErrorMessage*>(this);
    }
    CapturedMessageBase(const void* table) {
        FUN_14270a120(this);
        methods = table;
    }
    ~CapturedMessageBase() { FUN_14270a140(this); }
};
template <class T> struct CapturedMessage : CapturedMessageBase {
    const T& Message;
    BSFixedString sCachedValue;
    CapturedMessage(const T& msg, const void* table) : CapturedMessageBase(table), Message(msg) {}
};

// The static-function error passes a reference to a 51-byte character array.
extern void FUN_142726400(ErrorLogger*, const char (&)[51], const char*, ErrorLogger::Severity);
namespace Internal {
struct ReadableStringTable {
    void *scrapPages, *entries;
    int indexSize;
    bool ReadString(const BSStorage&, BSFixedString&) const;
};
}
class CompiledScriptLoader {
    // The loader base contributes a single virtual table pointer.
    void* loaderMethods;
    ErrorLogger& rErrorHandler;
    // The store pointer supplies the virtual reads. Its reference count stays unchanged.
    IStore* pScriptStore;
    Internal::ReadableStringTable StringTable;
    unsigned char ucFileMajorVersion, ucFileMinorVersion, ucLoadFlags;

  protected:
    bool ReadNamedFunction(BSFixedString& sfuncName, UnlinkedTypes::Function*& pnewFunction) {
        const bool gotName = StringTable.ReadString(*pScriptStore, sfuncName);
        if (!gotName)
            Report(DAT_14307d1f8);
        return gotName && ReadFunctionData(sfuncName, pnewFunction) && pnewFunction != 0;
    }
    bool ReadState(BSFixedString& arsName, FunctionMap& arState, FunctionMap& arStaticFunctions);
    bool ReadFunctionData(const BSFixedString&, UnlinkedTypes::Function*&);
    __forceinline void Report(const char* message) {
        const char* filename = pScriptStore->GetName().QString();
        ErrorLogger& logger = rErrorHandler;
        FUN_14270ab20(&logger, Internal::CachedErrorMessageImpl<const char*>(message), filename,
                      ErrorLogger::ERR_FATAL);
    }
};
// src: PC_PDB_2019 0x142723480
bool CompiledScriptLoader::ReadState(BSFixedString& arsName, FunctionMap& arState,
                                     FunctionMap& arStaticFunctions) {
    bool ok = true;
    if (!StringTable.ReadString(*pScriptStore, arsName)) {
        Report(DAT_14307d120);
        ok = false;
    }
    arStaticFunctions.Clear();
    arState.Clear();
    BSFixedString sstatePrintName(arsName);
    bool emptyState = false;
    if (sstatePrintName.pData == DAT_14671e948.pData) {
        sstatePrintName = DAT_14671e970;
        emptyState = true;
    }
    unsigned short count = 0;
    if (ok && !pScriptStore->ReadValue(count)) {
        Report(DAT_14307d148);
        ok = false;
    }
    BSFixedString sfuncName;
    for (unsigned i = 0; ok && i < count; ++i) {
        UnlinkedTypes::Function* pnewFunction = 0;
        ok = ReadNamedFunction(sfuncName, pnewFunction);
        if (ok) {
            UnlinkedTypes::Function* function = pnewFunction;
            NoOpPreviousValueFunctor previous;
            if (arState.Contains(sfuncName)) {
                const char* filename = pScriptStore->GetName().QString();
                DuplicateFunction message = {sfuncName, sstatePrintName};
                ErrorLogger& logger = rErrorHandler;
                FUN_14270ab20(&logger, CapturedMessage<DuplicateFunction>(message, &DAT_14307d488), filename,
                              ErrorLogger::ERR_ERROR);
            } else if (function->bStatic && arStaticFunctions.Contains(sfuncName)) {
                const char* filename = pScriptStore->GetName().QString();
                DuplicateStaticFunction message = {sfuncName};
                ErrorLogger& logger = rErrorHandler;
                FUN_14270ab20(&logger, CapturedMessage<DuplicateStaticFunction>(message, &DAT_14307d4a0),
                              filename, ErrorLogger::ERR_ERROR);
            } else if (!emptyState && function->bStatic) {
                FUN_142726400(&rErrorHandler, DAT_14307d178, pScriptStore->GetName().QString(),
                              ErrorLogger::ERR_ERROR);
            } else if (function->bStatic)
                arStaticFunctions.SetAt(sfuncName, pnewFunction, previous);
            else
                arState.SetAt(sfuncName, pnewFunction, previous);
        }
    }
    return ok;
}
}
