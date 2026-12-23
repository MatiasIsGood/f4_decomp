// src/f4staging/f4blk_141280000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14128c6e0
namespace f4m_14128c6e0 {
extern "C" void* FUN_140ae5ca0(void* self);
extern "C" void FUN_140ae64f0(void* self);
extern "C" void FUN_140ae6960(void* self);

struct Cls_14128c6e0 {
    uint8_t unk00[0xb0];
    void* ptr0b0;
    uint8_t unk0b8[0x08];
    uint8_t unk0c0[0x7c];
    uint8_t flag13c;
};

extern "C" void FUN_14128c6e0(Cls_14128c6e0* self)
{
    void* p = FUN_140ae5ca0(&self->unk0c0[0]);
    if (p != nullptr) {
        FUN_140ae64f0(p);
        FUN_140ae6960(p);
        void* q = self->ptr0b0;
        self->flag13c = 0;
        if (q != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(q);
            typedef void (*Fn)(void*, int, bool);
            Fn fn = reinterpret_cast<Fn>(vtbl[0x440 / 8]);
            fn(q, 0, true);
        }
    }
}
}   // namespace f4m_14128c6e0

// @f4 0x14128c750
namespace f4m_14128c750 {
void FUN_1401a6190(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14128c750(char* arg0, char* arg1, uint32_t arg2, char* arg3)
{
    FUN_1401a6190(arg1, (arg0 + 0xC8));
    *reinterpret_cast<uint32_t*>((arg0 + 0xD8)) = arg2;
    if (arg3 != 0) {
        *reinterpret_cast<char**>((arg0 + 0xE0)) = arg3;
    } else {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>((arg0 + 0xE0)) = value2;
    }
    *reinterpret_cast<uint8_t*>((arg0 + 0x138)) = 1;
}
}   // namespace f4m_14128c750

// @f4 0x14128c7d0
namespace f4m_14128c7d0 {
// src: PC_PDB_2019 0x14128c7d0
class BSString {
 public:
  char* pString;
  unsigned short sLen;
  unsigned short sMaxLen;
};

class TESForm;

class TESBoundObject {
 public:
  virtual ~TESBoundObject();
};

struct TESDescription {
  void Get(BSString* apOut, TESForm* apParent);
};

class Inventory3DManager;

class MemoryManager {
 public:
  void Deallocate(void* apMem, bool abAligned);

 protected:
  static void UpdateInitState(char* apBuf, unsigned* apFence);
  friend class Inventory3DManager;
};

class BGSMenuDisplayObject {
 public:
  static BGSMenuDisplayObject* GetFormAsMenuDisplayObject(TESForm* apForm);
  virtual void vfunc0();
  virtual void vfunc1();
  virtual void vfunc2();
  virtual void vfunc3();
  virtual void vfunc4();
  virtual void vfunc5();
  virtual void vfunc6();
  virtual TESBoundObject* GetBoundObject();
};

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

class TESForm {
 public:
  virtual ~TESForm();
  void* SourceFiles;
  unsigned iFormFlags;
  unsigned iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
};

// Form subtype that carries a description and a linked bound object.
class TESFormWithDescription : public TESForm {
 public:
  void* fields_[(0xe8 - 0x20) / 8];
  TESDescription Description;
  void* more_[(0x188 - 0xe9) / 8];
  TESBoundObject* pLinkedObject;
};

class Inventory3DManager {
 public:
  TESBoundObject* GetBoundObj(TESForm* apItemBase) const;
};

TESBoundObject* Inventory3DManager::GetBoundObj(TESForm* apItemBase) const {
  unsigned type = apItemBase->cFormType;
  if (type == 0x19 || type == 0x7b || type == 0x15) {
    BGSMenuDisplayObject* obj = BGSMenuDisplayObject::GetFormAsMenuDisplayObject(apItemBase);
    if (obj)
      return obj->GetBoundObject();
    return 0;
  }
  if (type == 0x2b)
    return (TESBoundObject*)apItemBase;
  if (type == 0x1e) {
    TESFormWithDescription* item = (TESFormWithDescription*)apItemBase;
    TESBoundObject* result = (TESBoundObject*)apItemBase;
    BSString text = {0, 0, 0};
    item->Description.Get(&text, 0);
    char* data = text.pString;
    unsigned len = text.sLen == 0xFFFF ? (unsigned)strlen(data) : text.sLen;
    if (len == 0)
      result = item->pLinkedObject;
    if (data) {
      if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
      ((MemoryManager*)DAT_1438cc980)->Deallocate(data, false);
    }
    return result;
  }
  return (TESBoundObject*)apItemBase;
}
}   // namespace f4m_14128c7d0
