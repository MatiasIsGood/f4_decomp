#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSScript_ICachedErrorMessage.h"
#include "BSScript_ErrorLogger.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>

extern const char DAT_14307cfc0[]; // Error reading property name from store.
extern const char DAT_14307cfe8[]; // Error reading property type from store.
extern const char DAT_14307d010[]; // Error reading property docstring from store.
extern const char DAT_14307d070[]; // Error reading property flags from store.
extern const char DAT_14307d040[]; // Error reading property user-flags from store.
extern unsigned DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[], DAT_14307d0a0[], DAT_14307d0e8[];
extern "C" void DAT_142b57d10();
static __forceinline const BSFixedString &EmptyDocString() {
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(DAT_142b57d10);
    }
    return DAT_1458d4170;
}
class ScrapHeap {
  public:
    void *Allocate(size_t, size_t);
};
class BSStorage {
  public:
    virtual ~BSStorage();
    virtual size_t GetSize() const = 0;
    virtual size_t GetPosition() const = 0;
    virtual unsigned Seek(size_t, unsigned) const = 0;
    virtual unsigned Read(size_t, void *) const = 0;
    virtual unsigned Write(size_t, const void *) = 0;
    template <class T> bool ReadValue(T &out) const {
        T value;
        if (Read(sizeof(T), &value))
            return false;
        out = value;
        return true;
    }
};
// The cached message and its source go to the private logger overload.
extern void FUN_14270ab20(BSScript::ErrorLogger *, const BSScript::ICachedErrorMessage &, const char *,
                          BSScript::ErrorLogger::Severity);
namespace BSScript {
class IStore : public BSStorage {
  public:
    virtual void Open() = 0;
    virtual void Close() = 0;
    virtual const BSFixedString &GetName() const = 0;
};
namespace UnlinkedTypes {
class Function {
  public:
    BSFixedString sReturnType, sDocString;
    bool bNative, bStatic;
    unsigned eFunctionType;
};
struct Property {
    // Permissions and function kinds use 32-bit enum storage.
    unsigned ePermissions;
    BSFixedString sType;
    Function *pGetFunction;
    Function *pSetFunction;
    BSFixedString sAutoVar;
    BSFixedString sDocString;
    unsigned uiUserFlags;
    void Swap(Property &);
    void Clear();
};
}
namespace Internal {
struct ReadableStringTable {
    void *scrapPages, *entries;
    int indexSize;
    bool ReadString(const BSStorage &, BSFixedString &) const;
    bool SkipString(const BSStorage &) const;
};
}
class CompiledScriptLoader {
    // The loader base contributes a single virtual table pointer.
    void *loaderMethods;
    ErrorLogger &rErrorHandler;
    // The store pointer supplies the virtual reads. Its reference count stays unchanged.
    IStore *pScriptStore;
    Internal::ReadableStringTable StringTable;
    unsigned char ucFileMajorVersion, ucFileMinorVersion, ucLoadFlags;

  protected:
    bool ReadProperty(BSFixedString &, UnlinkedTypes::Property *&);
    bool ReadFunctionData(const BSFixedString &, UnlinkedTypes::Function *&);
    __forceinline void Report(const char *message) {
        const char *filename = pScriptStore->GetName().QString();
        ErrorLogger &logger = rErrorHandler;
        FUN_14270ab20(&logger, Internal::CachedErrorMessageImpl<const char *>(message), filename,
                      ErrorLogger::ERR_FATAL);
    }
};
}
using BSScript::Internal::ReadableStringTable;
using BSScript::UnlinkedTypes::Property;
// The caller passes the address of a 49-character message.
extern void FUN_142726370(BSScript::ErrorLogger *, const char *, const char *,
                          BSScript::ErrorLogger::Severity);
// The caller passes the address of a 71-character message.
extern void FUN_1427267f0(BSScript::ErrorLogger *, const char *, const char *,
                          BSScript::ErrorLogger::Severity);
// Construction of the heap object returns its address to the swap operation.
extern Property *FUN_14272a140(Property *);

// src: PC_PDB_2019 0x142722fe0
bool BSScript::CompiledScriptLoader::ReadProperty(BSFixedString &arsName, Property *&arpProperty) {
    Property newProperty = {3, BSFixedString(), 0, 0, BSFixedString(), EmptyDocString(), 0};
    bool ok = true;
    if (!StringTable.ReadString(*pScriptStore, arsName)) {
        Report(DAT_14307cfc0);
        ok = false;
    } else if (!StringTable.ReadString(*pScriptStore, newProperty.sType)) {
        Report(DAT_14307cfe8);
        ok = false;
    } else {
        bool readDoc;
        if ((ucLoadFlags & 1) && (ucLoadFlags & 2))
            readDoc = StringTable.ReadString(*pScriptStore, newProperty.sDocString);
        else {
            readDoc = StringTable.SkipString(*pScriptStore);
            newProperty.sDocString = EmptyDocString();
        }
        struct PropertyFlags {
            enum { Read = 1, Write = 2, Auto = 4 };
            unsigned char bits;
        } flags;
        if (!readDoc) {
            Report(DAT_14307d010);
            ok = false;
        } else if (!pScriptStore->ReadValue(newProperty.uiUserFlags)) {
            Report(DAT_14307d040);
            ok = false;
        } else if (!pScriptStore->ReadValue(flags)) {
            Report(DAT_14307d070);
            ok = false;
        } else {
            unsigned char readable = flags.bits & PropertyFlags::Read;
            unsigned char writable;
            if (readable) {
                writable = flags.bits & PropertyFlags::Write;
                newProperty.ePermissions = writable ? 3 : 1;
            } else if ((writable = flags.bits & PropertyFlags::Write) != 0)
                newProperty.ePermissions = 2;
            else {
                FUN_1427267f0(&rErrorHandler, DAT_14307d0a0, pScriptStore->GetName().QString(),
                              ErrorLogger::ERR_FATAL);
                ok = false;
            }
            if (ok) {
                if (flags.bits & PropertyFlags::Auto) {
                    if (!StringTable.ReadString(*pScriptStore, newProperty.sAutoVar)) {
                        FUN_142726370(&rErrorHandler, DAT_14307d0e8, pScriptStore->GetName().QString(),
                                      ErrorLogger::ERR_FATAL);
                        ok = false;
                    }
                } else {
                    if (readable) {
                        ok = ReadFunctionData(arsName, newProperty.pGetFunction) && newProperty.pGetFunction;
                        if (ok)
                            newProperty.pGetFunction->eFunctionType = 1;
                    }
                    if (writable) {
                        ok = ReadFunctionData(arsName, newProperty.pSetFunction) && newProperty.pSetFunction;
                        if (ok)
                            newProperty.pSetFunction->eFunctionType = 2;
                    }
                }
            }
        }
    }
    if (ok) {
        ScrapHeap *heap = MemoryManager::Instance().GetThreadScrapHeap();
        ScrapHeap **block =
            static_cast<ScrapHeap **>(heap->Allocate(sizeof(Property) + sizeof(heap), sizeof(heap)));
        if (block) {
            *block = heap;
            ++block;
        }
        arpProperty = block ? FUN_14272a140(reinterpret_cast<Property *>(block)) : 0;
        arpProperty->Swap(newProperty);
    } else
        arpProperty = 0;
    newProperty.Clear();
    return ok;
}
