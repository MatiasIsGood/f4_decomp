// src/f4staging/f4blk_140150000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x140154550
namespace f4m_140154550 {
// src: PC_PDB_2019 0x140154550
// Shared/FormComponents/TESForm.cpp

// The memory context a form copy runs in, and the form flag bit that belongs to
// the destination form and is therefore not copied from the source form.
const uint32_t kContextFormCopy = 0x62;
const unsigned int kFormFlagDestination = 0x4000;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual void Init();
    virtual void Release();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual bool CompareComponent(BaseFormComponent* apCompare);
};

class TESForm : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void SetAltered(bool abAltered);

    uint64_t SourceFiles;            // 0x08
    unsigned int iFormFlags;         // 0x10
    unsigned int iFormID;            // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;         // 0x1A
};

// Runs the enclosed code in a memory context and restores the thread's previous
// context on the way out.
class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }

    ~BSMemoryContext()
    {
        DAT_146a8c9c0 = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

void TESForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    BSMemoryContext context(kContextFormCopy);

    TESForm* pForm = dynamic_cast<TESForm*>(apCopyFC);
    if (pForm)
    {
        bool bSrcAltered = (pForm->iFormFlags >> 1) & 1;
        bool bDstAltered = (iFormFlags >> 1) & 1;
        if (bDstAltered != bSrcAltered)
            SetAltered(bSrcAltered);

        cFormType = pForm->cFormType;
        iFormFlags = (pForm->iFormFlags & ~kFormFlagDestination) | (iFormFlags & kFormFlagDestination);
    }
}
}   // namespace f4m_140154550

// @f4 0x140154800
namespace f4m_140154800 {
class BSReadWriteLock {
public:
  unsigned writerThread;
  unsigned lockCount;
};
class TESDataHandler;
class TESForm;

extern void FUN_141b109b0(BSReadWriteLock *self);
extern void FUN_141b10c00(BSReadWriteLock *self);
extern void FUN_141b107a0(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
extern void FUN_1401156a0(TESDataHandler *self, unsigned int aiID);

extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContextScope {
  unsigned prev;
  explicit MemoryContextScope(unsigned n) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = n; }
  ~MemoryContextScope() { DAT_146a8c9c0 = prev; }
};

struct BSAutoWriteLock {
  BSReadWriteLock *lock;
  explicit BSAutoWriteLock(BSReadWriteLock &l) : lock(&l) { FUN_141b109b0(lock); }
  ~BSAutoWriteLock() { FUN_141b10c00(lock); }
};

struct FormMapEntry {
  unsigned key;
  TESForm *value;
  FormMapEntry *next;
};

struct FormMapKernel;
struct AlwaysMatchExtractValueFunctor {
  TESForm **value;
};
struct NoOpPreviousValueFunctor {};
extern bool FUN_140156210(FormMapKernel *self, FormMapEntry *apTable, unsigned int auiHashValue, unsigned int const &arKey,
                          AlwaysMatchExtractValueFunctor &arFunctor);
extern bool FUN_1401569d0(FormMapKernel *self, FormMapEntry *apTable, unsigned int auiHashValue, unsigned int const &aKey,
                          TESForm *const &aValue, NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void FUN_140158960(FormMapKernel *self);

struct FormMapKernel {
  unsigned pad0;
  unsigned capacity;
  unsigned free;
  unsigned good;
  const void *sentinel;
  void *allocator;
  FormMapEntry *entries;

  static unsigned Hash(unsigned key) {
    unsigned crc;
    FUN_141b107a0(crc, key, 0);
    return crc;
  }
  __forceinline bool RemoveAt(const unsigned &key, TESForm *&value) {
    unsigned hash = Hash(key);
    AlwaysMatchExtractValueFunctor functor = {&value};
    return FUN_140156210(this, entries, hash, key, functor);
  }
  __forceinline void SetAt(const unsigned &key, TESForm *const &value) {
    unsigned hash = Hash(key);
    NoOpPreviousValueFunctor previous;
    while (!FUN_1401569d0(this, entries, hash, key, value, previous))
      FUN_140158960(this);
  }
};

struct FormMap {
  void *hashPolicy;
  FormMapKernel kernel;
};

extern FormMap *DAT_1458d36c8;
extern BSReadWriteLock DAT_1458d4130;
extern TESDataHandler *DAT_1458cf080;

class TESForm {
public:
  virtual ~TESForm();
  void *SourceFiles;
  unsigned iFormFlags;
  unsigned iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
  virtual void SetFormID(unsigned aiID, bool abUpdateFile);
  bool GetFormFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
};

// src: PC_PDB_2019 0x140154800
void TESForm::SetFormID(unsigned aiID, bool abUpdateFile) {
  MemoryContextScope context(98);
  if (aiID != iFormID) {
    if (!GetFormFlag(14)) {
      TESForm *apOldForm = 0;
      if (iFormID) {
        BSAutoWriteLock lock(DAT_1458d4130);
        DAT_1458d36c8->kernel.RemoveAt(iFormID, apOldForm);
      }
      apOldForm = 0;
      if (abUpdateFile && iFormID)
        FUN_1401156a0(DAT_1458cf080, iFormID);
      iFormID = aiID;
      if (aiID) {
        BSAutoWriteLock lock(DAT_1458d4130);
        DAT_1458d36c8->kernel.SetAt(iFormID, this);
      }
    } else {
      iFormID = aiID;
    }
  }
}
}   // namespace f4m_140154800
