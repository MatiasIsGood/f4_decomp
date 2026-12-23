#include "BSFixedString.h"
class GameVM;
void FUN_141b41ca0(BSFixedString *) throw();
void FUN_141b41e60(BSFixedString *) throw();
struct CachedString : BSFixedString {
  CachedString() throw() { FUN_141b41ca0(this); }
  ~CachedString() throw() { FUN_141b41e60(this); }
};
namespace BSScript {
class ICachedErrorMessage;
}
void FUN_14270a120(BSScript::ICachedErrorMessage *) throw();
void FUN_14270a140(BSScript::ICachedErrorMessage *) throw();
namespace BSScript {
class __declspec(novtable) ICachedErrorMessage {
public:
  ICachedErrorMessage() throw() { FUN_14270a120(this); }
  virtual ~ICachedErrorMessage() throw() { FUN_14270a140(this); }
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};
namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T message;
  CachedString cache;

public:
  explicit CachedErrorMessageImpl(T text) throw() : message(text) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
class ErrorLogger {
public:
  enum Severity { kInfo, kWarning, kError, kFatal };

private:
  void PostCachedError(const ICachedErrorMessage &aErrorFunctor, Severity aeSeverity) throw();
  friend class ::GameVM;
  char state[0xa0];
};
} // namespace BSScript

enum StorageError { Written, NoSpace };
typedef unsigned __int64 StorageSize;
struct ScratchMemory {
  char *memory;
  char *data() const { return memory; }
};
struct StreamBuffer {
  StorageSize capacity;
  ScratchMemory storage;
  char *cursor;
  StorageSize used() const { return cursor - storage.data(); }
  StorageSize remaining() const { return capacity - used(); }
  void rewind() { cursor = storage.data(); }
};
class BSStorage;
extern StorageError FUN_140466520(BSStorage *, StorageSize) throw();
class BSStorage {
public:
  virtual ~BSStorage();
  virtual StorageSize getSize() const = 0;
  virtual StorageSize getPosition() const = 0;
  virtual StorageError seek(StorageSize, unsigned) const = 0;
  virtual StorageError read(StorageSize, void *) const = 0;
  virtual StorageError write(StorageSize, const void *) = 0;
  unsigned refs, flags;
  StreamBuffer *buffer;
  bool buffered;
  template <class T> StorageError put(T value) throw() {
    StorageError error;
    if (buffered && buffer) {
      error = FUN_140466520(this, sizeof(T));
      if (error == Written) {
        StreamBuffer *active = buffer;
        *reinterpret_cast<T *>(active->cursor) = value;
        active->cursor += sizeof(T);
      }
    } else {
      error = write(sizeof(T), &value);
    }
    return error;
  }
};

struct SaveFileHandleReaderWriter;
void FUN_1412e4950(SaveFileHandleReaderWriter *, const void *) throw();
void FUN_1426edab0(SaveFileHandleReaderWriter *) throw();
namespace BSScript { struct IHandleReaderWriter {}; }
struct SaveFileHandleReaderWriter : BSScript::IHandleReaderWriter {
  void *vtable;
  const void *policy;
  explicit SaveFileHandleReaderWriter(const void *handlePolicy) throw() { FUN_1412e4950(this, handlePolicy); }
  ~SaveFileHandleReaderWriter() throw() { FUN_1426edab0(this); }
};
namespace BSScript { class IVMSaveLoadInterface {
public:
  virtual ~IVMSaveLoadInterface();
  virtual bool SaveGame(BSStorage &, SaveFileHandleReaderWriter &, bool);
  bool Save(BSStorage &storage, SaveFileHandleReaderWriter &handles, bool counting) throw() {
    return SaveGame(storage, handles, counting);
  }
};
}
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned context) throw() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~MemoryContext() throw() { DAT_146a8c9c0 = previous; }
};
class GameVM {
  char vmState[0xb8];
  BSScript::IVMSaveLoadInterface *pSaveLoadInterface;
  char vmPolicies[0x70];
  BSScript::ErrorLogger kLogger;
  char loggerState[0x10];
  char kHandlePolicy[0xa8];
  bool SaveUserLogs(BSStorage &) throw();
  bool FUN_141376ab0(BSStorage &) throw();
  bool SaveGameImpl(BSStorage &, bool) throw();
};

namespace GameScript {
class TimerEventHandler { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, BSStorage &) const throw(); };
class LOSEventHandler { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, BSStorage &) const throw(); };
class SleepEventHandler { public: bool FUN_141353d20(void * aSaveLoadInterface, BSStorage &) const throw(); };
class TrackedStatsEventHandler { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, BSStorage &) const throw(); };
class InventoryEventHandler { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, BSStorage &) const throw(); };
class CustomEventHandler { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, BSStorage &) const throw(); };
class CombatEventHandler { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, BSStorage &) const throw(); };
class DistanceEventHandler { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, BSStorage &) const throw(); };
class MenuEventHandler { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, BSStorage &) const throw(); };
class WaitEventHandler { public: bool FUN_14147fa00(void * aSaveLoadInterface, BSStorage &) const throw(); };
class TeleportEventHandler { public: bool FUN_14146c120(void * aSaveLoadInterface, BSStorage &) const throw(); };
bool SaveAllBindingData(BSStorage &) throw();
class AnimCallbackMgr { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, BSStorage &) const throw(); };
class PathingCallbackMgr { public: bool SaveGame(BSStorage &) const throw(); };
class QuestCallbackMgr { public: bool SaveGame(BSStorage &) const throw(); };
class SoundCallbackMgr { public: bool SaveGame(BSStorage &) const throw(); };
}
extern GameScript::TimerEventHandler *DAT_1459da230;
extern GameScript::LOSEventHandler *DAT_1459da228;
extern GameScript::SleepEventHandler *DAT_145add090;
extern GameScript::TrackedStatsEventHandler *DAT_145add3c8;
extern GameScript::InventoryEventHandler *DAT_145adcde0;
extern GameScript::CustomEventHandler *DAT_145adccc0;
extern GameScript::CombatEventHandler *DAT_145adcbb0;
extern GameScript::DistanceEventHandler *DAT_1459da220;
extern GameScript::MenuEventHandler *DAT_145adcf00;
extern GameScript::WaitEventHandler *DAT_145add3d0;
extern GameScript::TeleportEventHandler *DAT_145add3c0;
extern GameScript::AnimCallbackMgr *DAT_145adc8f8;
extern GameScript::PathingCallbackMgr *DAT_145adcf30;
extern GameScript::QuestCallbackMgr *DAT_145adcff0;
extern GameScript::SoundCallbackMgr *DAT_145add0c8;
extern const char DAT_142d931b8[], DAT_142d931d8[];

// src: PC_PDB_2019 0x1413765e0
bool GameVM::SaveGameImpl(BSStorage &arStorage, bool abCalculatingFileSize) throw() {
  typedef BSScript::Internal::CachedErrorMessageImpl<const char *> Message;
  if (abCalculatingFileSize)
    kLogger.PostCachedError(Message(DAT_142d931b8), BSScript::ErrorLogger::kInfo);
  else
    kLogger.PostCachedError(Message(DAT_142d931d8), BSScript::ErrorLogger::kInfo);
  SaveFileHandleReaderWriter handleReaderWriter(kHandlePolicy);
  bool saved = pSaveLoadInterface->Save(arStorage, handleReaderWriter, abCalculatingFileSize);
  MemoryContext context(0x12);
  return saved && arStorage.put<unsigned short>(17) == Written
      && DAT_1459da230->SaveGame(*pSaveLoadInterface, arStorage)
      && SaveUserLogs(arStorage)
      && FUN_141376ab0(arStorage)
      && DAT_1459da228->SaveGame(*pSaveLoadInterface, handleReaderWriter, arStorage)
      && DAT_145add090->FUN_141353d20(pSaveLoadInterface, arStorage)
      && DAT_145add3c8->SaveGame(*pSaveLoadInterface, handleReaderWriter, arStorage)
      && DAT_145adcde0->SaveGame(*pSaveLoadInterface, arStorage)
      && DAT_145adccc0->SaveGame(*pSaveLoadInterface, arStorage)
      && DAT_145adcbb0->SaveGame(*pSaveLoadInterface, handleReaderWriter, arStorage)
      && DAT_1459da220->SaveGame(*pSaveLoadInterface, handleReaderWriter, arStorage)
      && DAT_145adcf00->SaveGame(*pSaveLoadInterface, handleReaderWriter, arStorage)
      && DAT_145add3d0->FUN_14147fa00(pSaveLoadInterface, arStorage)
      && DAT_145add3c0->FUN_14146c120(pSaveLoadInterface, arStorage)
      && GameScript::SaveAllBindingData(arStorage)
      && DAT_145adc8f8->SaveGame(*pSaveLoadInterface, arStorage)
      && DAT_145adcf30->SaveGame(arStorage)
      && DAT_145adcff0->SaveGame(arStorage)
      && DAT_145add0c8->SaveGame(arStorage);
}
