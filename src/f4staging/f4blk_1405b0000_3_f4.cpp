// src/f4staging/f4blk_1405b0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1405b3000
namespace f4m_1405b3000 {
template <unsigned N> class BSStaticStringT {
public:
  char buffer[N];
  char *data;
  uint16_t length;
  uint16_t capacity;
  BSStaticStringT() : data(0), length(0), capacity(0) {}
  ~BSStaticStringT() {
    if (data)
      data = 0;
  }
  const char *c_str() const { return data ? data : ""; }
};
class BSFixedString {
public:
  void *data;
  BSFixedString();
  BSFixedString(const char *apString);
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &aRhs);
  BSFixedString &operator=(BSFixedString &&aRhs);
  unsigned int QLength() const;
  const char *QString() const;
};
class TESModel {
public:
  virtual ~TESModel();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual const char *GetModel() const;
  char pad[0x28];
};
class TESRace {
public:
  char pad[0x2e8];
  TESModel behaviorGraph[2];
  BSFixedString rootBehaviorGraphName[2];
};
enum SEX { SEX_MALE, SEX_FEMALE };
namespace FilePathUtilities {
bool SplitPath(const char *apFilePath, BSStaticStringT<260> &arsDirName,
               BSStaticStringT<260> &arsFileName);
}
namespace AnimationSystemUtils {
bool GetPotentialFirstPersonProject(const char *apRaceFormProject,
                                    BSFixedString &arFirstPersonProject);
bool GetRootBehaviorFilenameFromProject(const char *apRootDir,
                                        const char *apProjectFilename,
                                        BSStaticStringT<260> &arsFilePath);
}
class TESNPC {
public:
  static bool GetRootBehaviorGraphName(const TESRace &arRace, SEX aeSex,
                                       BSFixedString &arOutFileName,
                                       bool abFirst);
};
// src: PC_PDB_2019 0x1405b3000
bool TESNPC::GetRootBehaviorGraphName(const TESRace &arRace, SEX aeSex,
                                      BSFixedString &arOutFileName,
                                      bool abFirst) {
  bool result = false;
  if (!abFirst) {
    arOutFileName = arRace.rootBehaviorGraphName[aeSex];
    result = arOutFileName.QLength() != 0;
  }
  if (!result) {
    BSFixedString firstPersonProject;
    const char *project;
    if (abFirst && AnimationSystemUtils::GetPotentialFirstPersonProject(
                       arRace.behaviorGraph[aeSex].GetModel(),
                       firstPersonProject))
      project = firstPersonProject.QString();
    else
      project = arRace.behaviorGraph[aeSex].GetModel();
    BSStaticStringT<260> rootgraphname;
    BSStaticStringT<260> rootdir;
    BSStaticStringT<260> filename;
    FilePathUtilities::SplitPath(project, rootdir, filename);
    if (AnimationSystemUtils::GetRootBehaviorFilenameFromProject(
            rootdir.c_str(), filename.c_str(), rootgraphname)) {
      arOutFileName = BSFixedString(rootgraphname.c_str());
      result = true;
    }
  }
  return result;
}
}   // namespace f4m_1405b3000

// @f4 0x1405b3990
namespace f4m_1405b3990 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct PendingList;
void FUN_141b10fd0(PendingList* list);
void FUN_141b10d00(void* base);

// A heap-allocated BSTArray of pending items.  src: modding community (BSTArray)
struct PendingList {
    PendingList() {
        FUN_141b10fd0(this);
        FUN_141b10d00(&size);
    }

    void* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
    uint32_t unk14;
};

void FUN_1405c44c0(PendingList* list, void* const* item);

struct PendingOwner {
    void FUN_1405b3990(void* item);

    uint8_t unk00[0x2f0];
    PendingList* pending;
};

// Queues item, creating the pending list on first use.
void PendingOwner::FUN_1405b3990(void* item) {
    if (!pending) {
        void* memory = GetMemoryManager().Allocate(sizeof(PendingList), 0, false);
        pending = memory ? new (memory) PendingList() : 0;
    }
    FUN_1405c44c0(pending, &item);
}
}   // namespace f4m_1405b3990

// @f4 0x1405b3f00
namespace f4m_1405b3f00 {
// src: modding community, TESForm layout and record flags
class TESFile;
class TESForm {
public:
    virtual ~TESForm();

    TESFile** sourceFiles;
    enum RecordFlag : uint32_t {
        kTemporary = 1u << 14
    };

    uint32_t formFlags;
    uint32_t formID;

    bool IsTemporary() const
    {
        return (formFlags & kTemporary) != 0;
    }
};

// src: RTTI, lock type
class BSReadWriteLock {
public:
    void UnlockWrite();
};

// src: reasoned name, chained bucket with a key and mapped form
struct FormEditorIDEntry {
    const char* editorID;
    TESForm* form;
    FormEditorIDEntry* next;
};

extern uint32_t DAT_1437154ac;
extern uint32_t DAT_1437154b0;
extern FormEditorIDEntry* DAT_1437154b8;
extern FormEditorIDEntry* DAT_1437154c8;
extern BSReadWriteLock DAT_1459dae90;

const char* FUN_14040bc80(TESForm* form);
void FUN_141b109b0(BSReadWriteLock* lock);
void FUN_141b10830(uint32_t* hash, const char* editorID, uint32_t seed);

// src: reasoned name, scopes a write lock around the lookup table update
class FormEditorIDWriteGuard {
public:
    explicit FormEditorIDWriteGuard(BSReadWriteLock& lock) : lock(lock)
    {
        FUN_141b109b0(&lock);
    }

    ~FormEditorIDWriteGuard()
    {
        lock.UnlockWrite();
    }

private:
    BSReadWriteLock& lock;
};

// src: reasoned name, removes a form's editor ID from the lookup table
void RemoveFormEditorID(TESForm* form)
{
    if (!form || form->IsTemporary() || !form->formID) {
        return;
    }

    const char* editorID = FUN_14040bc80(form);
    FormEditorIDWriteGuard guard(DAT_1459dae90);

    {
        uint32_t hash;
        FUN_141b10830(&hash, editorID, 0);

        if (DAT_1437154c8) {
            FormEditorIDEntry* entry = &DAT_1437154c8[(DAT_1437154ac - 1) & hash];
            if (entry->next) {
                FormEditorIDEntry* end = DAT_1437154b8;
                FormEditorIDEntry* previous = nullptr;
                do {
                    if (entry->editorID == editorID) {
                        FormEditorIDEntry* next = entry->next;
                        if (next == end) {
                            if (previous) {
                                previous->next = end;
                            }
                            entry->next = nullptr;
                        } else {
                            entry->next = nullptr;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                            next->next = nullptr;
                        }
                        ++DAT_1437154b0;
                        break;
                    }

                    previous = entry;
                    entry = entry->next;
                } while (entry != end);
            }
        }
    }
}
}   // namespace f4m_1405b3f00
