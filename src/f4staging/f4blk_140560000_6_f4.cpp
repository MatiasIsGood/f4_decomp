// src/f4staging/f4blk_140560000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1405660a0
namespace f4m_1405660a0 {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

// A form's model.  src: PC_PDB_2019 (class name); virtual order src: modding community (CommonLibF4)
class TESModel : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESModel();
    virtual ~TESModel();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    uint8_t pad08[0x28];
};
// A model's morph file.  src: PC_PDB_2019 (class name)
class TESModelTri : public TESModel {
public:
    virtual ~TESModelTri();
};
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);
// A BSTArray on the heap (of BGSHeadPart pointers).  src: PC_PDB_2019 (class name BSTArray)
struct HeadPartArray {
    HeadPartArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// A list of conditions.  src: PC_PDB_2019 (class name)
class TESCondition {
public:
    // src: PC_PDB_2019 (bound name)
    TESCondition();
    ~TESCondition();
    void* head;
};
// A shared, case-insensitive string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

// A head part: a piece of a face (hair, eyes, brows...).  src: PC_PDB_2019 (class name); bases src: the game's
// vtables; layout src: PC_PDB_2019 (field offsets)
class BGSTextureSet;
class BGSColorForm;
class BGSListForm;
class BGSHeadPart : public TESForm, public TESFullName, public BGSModelMaterialSwap {
public:
    // src: PC_PDB_2019 (bound name)
    BGSHeadPart();
    virtual ~BGSHeadPart();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();

    // The kind of a head part.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum HeadPartType {
        kMisc = 0
    };

    char cFlags;                       // +70
    HeadPartType eType;                // +74
    HeadPartArray ExtraParts;          // +78
    BGSTextureSet* pTextureSet;        // +90
    TESModel ChargenModel;             // +98
    TESModelTri MorphsA[3];            // +C8
    BGSColorForm* pColorForm;          // +158
    BGSListForm* pValidRaces;          // +160
    TESCondition ChargenConditions;    // +168
    BSFixedString cFormEditorID;       // +170
};

// Builds an empty head part, then sets the data defaults.
// src: PC_PDB_2019 0x1405660a0
BGSHeadPart::BGSHeadPart()
{
    formType = 0xf;
    InitializeData();
}
}   // namespace f4m_1405660a0

// @f4 0x1405663a0
namespace f4m_1405663a0 {
enum CHUNK_ID {
  CHUNK_NAM0 = 0x304d414e,
  CHUNK_NAM1 = 0x314d414e,
  CHUNK_CTDA = 0x41445443,
  CHUNK_DATA = 0x41544144,
  CHUNK_MODC = 0x43444f4d,
  CHUNK_VMAD = 0x44414d56,
  CHUNK_MODD = 0x44444f4d,
  CHUNK_EDID = 0x44494445,
  CHUNK_OBND = 0x444e424f,
  CHUNK_MOSD = 0x44534f4d,
  CHUNK_OBTE = 0x4554424f,
  CHUNK_MODL = 0x4c444f4d,
  CHUNK_FULL = 0x4c4c5546,
  CHUNK_OBML = 0x4c4d424f,
  CHUNK_CNAM = 0x4d414e43,
  CHUNK_HNAM = 0x4d414e48,
  CHUNK_PNAM = 0x4d414e50,
  CHUNK_RNAM = 0x4d414e52,
  CHUNK_TNAM = 0x4d414e54,
  CHUNK_PTRN = 0x4e525450,
  CHUNK_STCP = 0x50435453,
  CHUNK_MODS = 0x53444f4d,
  CHUNK_MODT = 0x54444f4d,
  CHUNK_OBLT = 0x544c424f,
};
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = id;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class MemoryManager {
public:
  struct AutoScrapBuffer {
    char *pPtr;
    AutoScrapBuffer(unsigned __int64, unsigned __int64);
    ~AutoScrapBuffer();
  };
};

enum ENUM_FORM_ID : int { kHeadPart = 15 };
class TESFile;
namespace BGSMod {
namespace Template {
class Items {
public:
  void Load(TESFile *);
};
} // namespace Template
} // namespace BGSMod

class TESFile {
public:
  ENUM_FORM_ID GetTESForm();
  CHUNK_ID GetTESChunk();
  bool GetChunkData(void *, unsigned);
  bool GetChunkData(char *);
  bool NextChunk();
  char pad0[0x2b8];
  unsigned uiChunkSize;
};

class TESModel {
public:
  virtual ~TESModel();
  virtual void Reserved1();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void Reserved4();
  virtual void Reserved5();
  virtual void Reserved6();
  virtual void Reserved7();
  virtual void SetModel(const char *);
  char pad0[0x28];
  static void LoadModelChunk(TESModel *, TESFile *);
};
class BGSModelMaterialSwap : public TESModel {
public:
  void *pMaterialSwap;
  float fColorRemappingIndex;
  unsigned pad1;
};
class TESFullName {
public:
  virtual ~TESFullName();
  char pad0[8];
  static void LoadFullNameChunk(TESFullName *, TESFile *);
};
class TESForm {
public:
  virtual ~TESForm();
  virtual void Reserved1();
  virtual void Reserved2();
  virtual void Reserved3();
  virtual void Reserved4();
  virtual void Reserved5();
  virtual void Reserved6();
  virtual void Reserved7();
  virtual void Reserved8();
  virtual bool Load(TESFile *);
  virtual void Reserved10();
  virtual void Reserved11();
  virtual void Reserved12();
  virtual void Reserved13();
  virtual void Reserved14();
  virtual void Reserved15();
  virtual void Reserved16();
  virtual void Reserved17();
  virtual void Reserved18();
  virtual void Reserved19();
  virtual void Reserved20();
  virtual void Reserved21();
  virtual void Reserved22();
  virtual void Reserved23();
  virtual void Reserved24();
  virtual void Reserved25();
  virtual void Reserved26();
  virtual void Reserved27();
  virtual void Reserved28();
  virtual void Reserved29();
  virtual void Reserved30();
  virtual void Reserved31();
  virtual void Reserved32();
  virtual void Reserved33();
  virtual void Reserved34();
  virtual void Reserved35();
  virtual void Reserved36();
  virtual void Reserved37();
  virtual void Reserved38();
  virtual void Reserved39();
  virtual void Reserved40();
  virtual void Reserved41();
  virtual void Reserved42();
  virtual void LoadBoundObjectData(TESFile *);
  virtual void Reserved44();
  virtual void LoadPreviewTransform(TESFile *);
  virtual void Reserved46();
  virtual void Reserved47();
  virtual void Reserved48();
  virtual void Reserved49();
  virtual void Reserved50();
  virtual void Reserved51();
  virtual void Reserved52();
  virtual void Reserved53();
  virtual void Reserved54();
  virtual void Reserved55();
  virtual void Reserved56();
  virtual void Reserved57();
  virtual void Reserved58();
  virtual bool SetFormEditorID(const char *);
  virtual void Reserved60();
  virtual void Reserved61();
  virtual void Reserved62();
  virtual void Reserved63();
  virtual void Reserved64();
  virtual void Reserved65();
  virtual void Reserved66();
  virtual void Reserved67();
  virtual BGSMod::Template::Items *GetObjectTemplate();
  char pad0[0x0c];
  unsigned formID;
  char pad1[0x20 - 0x18];
  void LoadForm(TESFile *);
  void LoadVMData(TESFile *) const;
  void LoadSoundTagComponent(TESFile *);
};
class TESCondition {
public:
  void *head;
  void Load(TESFile *);
};
class TESModelTri : public TESModel {};
class BGSColorForm;
class BGSTextureSet;
class BGSListForm;

extern bool FUN_141b10e10(BSTArrayBase *, void *, void *, unsigned, unsigned,
                          unsigned);
extern const char DAT_142c4a948[], DAT_142c496c8[];
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void Insert(unsigned index, const T &value) {
    void *buffer = data;
    struct Functor {
      const void *vtable;
      BSTArrayHeapAllocator *allocator;
    } functor = {DAT_142c4a948, this};
    bool inserted =
        FUN_141b10e10(this, &functor, buffer, capacity, index, sizeof(T));
    functor.vtable = DAT_142c496c8;
    if (inserted)
      new (static_cast<T *>(data) + index) T(value);
  }
};
class BGSHeadPart : public TESForm,
                    public TESFullName,
                    public BGSModelMaterialSwap {
public:
  enum HeadPartType : int {
    Misc,
    Face,
    Eyes,
    Hair,
    FacialHair,
    Scar,
    Eyebrows,
    Meatcaps,
    Teeth,
    HeadRear
  };
  char cFlags;
  HeadPartType eType;
  BSTArray<BGSHeadPart *> ExtraParts;
  BGSTextureSet *pTextureSet;
  TESModel ChargenModel;
  TESModelTri MorphsA[3];
  BGSColorForm *pColorForm;
  BGSListForm *pValidRaces;
  TESCondition ChargenConditions;
  virtual bool Load(TESFile *);
};
// src: PC_PDB_2019 0x1405663a0
bool BGSHeadPart::Load(TESFile *apFile) {
  if (apFile->GetTESForm() != kHeadPart)
    return false;
  LoadForm(apFile);
  unsigned uimodelIndex = 0;
  for (unsigned i = 0; i < 3; ++i)
    MorphsA[i].ClearDataComponent();
  CHUNK_ID chunk;
  while ((chunk = apFile->GetTESChunk()) != 0) {
    switch (static_cast<int>(chunk)) {
    case CHUNK_NAM0:
      apFile->GetChunkData(&uimodelIndex, 4);
      break;
    case CHUNK_NAM1: {
      char str[260];
      apFile->GetChunkData(str);
      MorphsA[uimodelIndex].SetModel(str);
      break;
    }
    case CHUNK_CTDA:
      ChargenConditions.Load(apFile);
      break;
    case CHUNK_DATA:
      apFile->GetChunkData(&cFlags, 1);
      break;
    case CHUNK_PNAM: {
      unsigned uitype;
      apFile->GetChunkData(&uitype, 4);
      eType = static_cast<HeadPartType>(uitype);
      break;
    }
    case CHUNK_MODC: {
      float fval = 0.0f;
      apFile->GetChunkData(&fval, 4);
      static_cast<BGSModelMaterialSwap *>(this)->fColorRemappingIndex = fval;
      break;
    }
    case CHUNK_VMAD:
      LoadVMData(apFile);
      break;
    case CHUNK_OBND:
      LoadBoundObjectData(apFile);
      break;
    case CHUNK_EDID: {
      MemoryContext context(0x62);
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      apFile->GetChunkData(buffer, apFile->uiChunkSize);
      SetFormEditorID(buffer);
      break;
    }
    case CHUNK_FULL:
      TESFullName::LoadFullNameChunk(this, apFile);
      break;
    case CHUNK_MOSD:
    case CHUNK_MODD:
    case CHUNK_MODL:
    case CHUNK_MODT:
      TESModel::LoadModelChunk(this, apFile);
      break;
    case CHUNK_OBTE:
    case CHUNK_OBML:
    case CHUNK_OBLT: {
      BGSMod::Template::Items *pItems = GetObjectTemplate();
      if (pItems)
        pItems->Load(apFile);
      break;
    }
    case CHUNK_HNAM: {
      unsigned uiid = 0;
      apFile->GetChunkData(&uiid, 4);
      ExtraParts.Insert(
          0, reinterpret_cast<BGSHeadPart *>(static_cast<uintptr_t>(uiid)));
      break;
    }
    case CHUNK_RNAM: {
      unsigned uiid = 0;
      apFile->GetChunkData(&uiid, 4);
      pValidRaces =
          reinterpret_cast<BGSListForm *>(static_cast<uintptr_t>(uiid));
      break;
    }
    case CHUNK_TNAM: {
      unsigned uiid = 0;
      apFile->GetChunkData(&uiid, 4);
      pTextureSet =
          reinterpret_cast<BGSTextureSet *>(static_cast<uintptr_t>(uiid));
      break;
    }
    case CHUNK_CNAM: {
      unsigned uiid = 0;
      apFile->GetChunkData(&uiid, 4);
      pColorForm =
          reinterpret_cast<BGSColorForm *>(static_cast<uintptr_t>(uiid));
      break;
    }
    case CHUNK_MODS: {
      unsigned uitempint = 0;
      apFile->GetChunkData(&uitempint, 4);
      static_cast<BGSModelMaterialSwap *>(this)->pMaterialSwap =
          (void *)uitempint;
      break;
    }
    case CHUNK_PTRN:
      LoadPreviewTransform(apFile);
      break;
    case CHUNK_STCP:
      LoadSoundTagComponent(apFile);
      break;
    }
    if (!apFile->NextChunk())
      break;
  }
  return true;
}
}   // namespace f4m_1405663a0
