// src/f4staging/f4blk_142720000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142722d70
namespace f4m_142722d70 {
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

extern const char DAT_14307cf28[];
namespace BSScript {
namespace UnlinkedTypes {
struct ObjVariable {
  BSFixedString type;
  unsigned userFlags;
  bool isConst;
};
} // namespace UnlinkedTypes
namespace ByteCode {
class Argument;
}
} // namespace BSScript
bool FUN_142789b40(BSScript::ByteCode::Argument *, StringTable *, Store *);
void FUN_1427261c0(Logger *, const char (&)[46], const char *, int);

namespace BSScript {
class CompiledScriptLoader {
  void *loaderMethods;
  ErrorLogger &rErrorHandler;
  IStore *pScriptStore;
  Internal::ReadableStringTable StringTable;
  unsigned char ucFileMajorVersion, ucFileMinorVersion, ucLoadFlags;

protected:
  bool ReadDocString(BSFixedString &);
  bool ReadVariable(BSFixedString &, UnlinkedTypes::ObjVariable &,
                    ByteCode::Argument &, bool, BSFixedString &);
};
bool FUN_14271dd40(CompiledScriptLoader *, BSFixedString *);
// src: PC_PDB_2019 0x142722d70
bool CompiledScriptLoader::ReadVariable(BSFixedString &arsName,
                                        UnlinkedTypes::ObjVariable &arVar,
                                        ByteCode::Argument &arInitialValue,
                                        bool abHasDocString,
                                        BSFixedString &arsDocString) {
  bool ok = true;
  if (!FUN_14270e130(&StringTable, pScriptStore, &arsName)) {
    const char *source = FUN_141b41fe0(&pScriptStore->GetName());
    ErrorLogger &logger = rErrorHandler;
    FUN_14270ab20(&logger,
                  Internal::CachedErrorMessageImpl<const char *>(
                      "Error reading variable name from store."),
                  source, 3);
    ok = false;
  } else if (!FUN_14270e130(&StringTable, pScriptStore, &arVar.type)) {
    const char *source = FUN_141b41fe0(&pScriptStore->GetName());
    ErrorLogger &logger = rErrorHandler;
    FUN_14270ab20(&logger,
                  Internal::CachedErrorMessageImpl<const char *>(
                      "Error reading variable type from store."),
                  source, 3);
    ok = false;
  } else {
    unsigned flags;
    if (pScriptStore->ReadValue(flags)) {
      arVar.userFlags = flags;
      if (!FUN_142789b40(&arInitialValue, &StringTable, pScriptStore)) {
        const char *source = FUN_141b41fe0(&pScriptStore->GetName());
        ErrorLogger &logger = rErrorHandler;
        FUN_14270ab20(&logger,
                      Internal::CachedErrorMessageImpl<const char *>(
                          DAT_14307cf28),
                      source, 3);
        ok = false;
      }
    } else {
      const char *source = FUN_141b41fe0(&pScriptStore->GetName());
      ErrorLogger &logger = rErrorHandler;
      FUN_14270ab20(&logger,
                    Internal::CachedErrorMessageImpl<const char *>(
                        "Error reading variable user-flags from store."),
                    source, 3);
      ok = false;
    }
  }
  arVar.isConst = false;
  if (ok) {
    if (ucFileMajorVersion >= 3 && (ucFileMajorVersion != 3 || ucFileMinorVersion >= 3)) {
      unsigned char isConst = 0;
      if (!pScriptStore->ReadValue(isConst)) {
        const char *source = FUN_141b41fe0(&pScriptStore->GetName());
        FUN_1427261c0(&rErrorHandler,
                      "Error reading variable const flag from store.", source, 3);
        ok = false;
      }
      arVar.isConst = isConst != 0;
    }
    if (ok && abHasDocString && !FUN_14271dd40(this, &arsDocString)) {
      const char *source = FUN_141b41fe0(&pScriptStore->GetName());
      FUN_1427261c0(&rErrorHandler,
                    "Error reading variable doc string from store.", source, 3);
      return false;
    }
  }
  return ok;
}
} // namespace BSScript
}   // namespace f4m_142722d70
