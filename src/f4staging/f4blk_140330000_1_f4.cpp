// src/f4staging/f4blk_140330000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140331710
namespace f4m_140331710 {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[0x15];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad30[0x38];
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

// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESRaceForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESRaceForm();
    virtual ~TESRaceForm();
    uint8_t pad08[0x8];
};
// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESEnchantableForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESEnchantableForm();
    virtual ~TESEnchantableForm();
    uint8_t pad08[0x10];
};
// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSPickupPutdownSounds : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSPickupPutdownSounds();
    virtual ~BGSPickupPutdownSounds();
    uint8_t pad08[0x10];
};
// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESBipedModelForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESBipedModelForm();
    virtual ~TESBipedModelForm();
    uint8_t pad08[0x100];
};
// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSEquipType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSEquipType();
    virtual ~BGSEquipType();
    uint8_t pad08[0x8];
};
// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSBipedObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSBipedObjectForm();
    virtual ~BGSBipedObjectForm();
    uint8_t pad08[0x8];
};
// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSBlockBashData : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSBlockBashData();
    virtual ~BGSBlockBashData();
    uint8_t pad08[0x10];
};
// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESDescription : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESDescription();
    virtual ~TESDescription();
    uint8_t pad08[0x10];
};
// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSInstanceNamingRulesForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSInstanceNamingRulesForm();
    virtual ~BGSInstanceNamingRulesForm();
    uint8_t pad08[0x8];
};

// A reference count kept in the object.  src: PC_PDB_2019 (class name); layout src: reasoned
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};
// The base of an object's instance data.  src: PC_PDB_2019 (class name)
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    Allocator allocator;
    BSTArrayBase base;
};
// The mod attach points of a form.  src: PC_PDB_2019 (class name)
class BGSAttachParentArray {
public:
    // src: PC_PDB_2019 (bound name)
    BGSAttachParentArray();
    uint8_t pad00[0x18];
};

// A piece of armor or clothing.  src: PC_PDB_2019 (class name, bases and field names)
class TESObjectARMO : public TESBoundObject, public TESFullName, public TESRaceForm, public TESEnchantableForm,
                      public BGSDestructibleObjectForm, public BGSPickupPutdownSounds, public TESBipedModelForm,
                      public BGSEquipType, public BGSBipedObjectForm, public BGSBlockBashData, public BGSKeywordForm,
                      public TESDescription, public BGSInstanceNamingRulesForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESObjectARMO();
    virtual ~TESObjectARMO();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();

    // The armor's own instance data.  src: PC_PDB_2019 (class name); layout src: reasoned
    class InstanceData : public TBO_InstanceData {
    public:
        InstanceData()
            : enchantments(0), materialSwaps(0), blockBashData(0), keywords(0), damageTypes(0), actorValues(0),
              weight(0.0f), colorRemappingIndex(3.402823466e+38f), value(0), health(0), rating(0), stagger(0)
        {
        }
        void* enchantments;          // +10
        void* materialSwaps;         // +18
        void* blockBashData;         // +20
        void* keywords;              // +28
        void* damageTypes;           // +30
        void* actorValues;           // +38
        float weight;                // +40
        float colorRemappingIndex;   // +44
        uint32_t value;              // +48
        uint32_t health;             // +4C
        uint32_t rating;             // +50
        uint32_t stagger;            // +54
    };

    InstanceData data;                                      // +250
    // BSTArray<TESObjectARMO::ArmorAddon>; the element type is not needed here.
    BSTArray<void*, BSTArrayHeapAllocator> ModelArray;      // +2A8
    TESObjectARMO* pTemplate;                               // +2C0
    BGSAttachParentArray AttachParents;                     // +2C8
};

// Builds an empty armor form and sets its data to the defaults.
// src: PC_PDB_2019 0x140331710
TESObjectARMO::TESObjectARMO()
{
    formType = 0x1d;
    InitializeData();
}
}   // namespace f4m_140331710

// @f4 0x140331c80
namespace f4m_140331c80 {
class BGSAttachParentArray;
class BGSDestructibleObjectForm;
class BGSKeywordForm;
class BGSMessageIcon;
class BGSModelMaterialSwap;
class TESDescription;
class TESFile;
class TESForm;
class TESFullName;
class TESModel;
class TESTexture;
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

class TESFile {
public:
  char fileState[0x2b0];
  unsigned short formVersion;
  char chunkHeader[6];
  unsigned uiChunkSize;
};
extern int FUN_1401312a0(TESFile *self);
extern void FUN_140154520(TESForm *self, class TESFile *apFile);
extern void FUN_140153d70(TESForm *self, bool abInit);
extern int FUN_1401316e0(TESFile *self);
extern bool FUN_140131a50(TESFile *self, char *apData);
extern bool FUN_140131730(TESFile *self);
extern void FUN_1401426b0(BGSMessageIcon *self, char const *apTexture);
extern void FUN_1400b6840(TESTexture *self, char const *apTextureName);
extern void FUN_1401556a0(void *arpPairs, class TESFile *apFile);
extern bool FUN_1401317f0(TESFile *self, void *apData, unsigned int auiMaxSize);
extern void FUN_140154230(TESForm const *self, class TESFile *apFile);
extern void FUN_14014fc20(class TESDescription *apDesc, class TESFile *apFile);
extern void FUN_140052e10(class BGSModelMaterialSwap *apModel,
                          class TESFile *apFile);
extern void FUN_140051400(void *self, class TESFile *apFile);
extern void FUN_140047620(BGSAttachParentArray *self, class TESFile *apFile,
                          class TESForm *apOwner);
extern void FUN_140331160(void *self, class TESFile *apFile);
extern void FUN_140159870(class TESFullName *apFullName, class TESFile *apFile);
extern unsigned int FUN_141b10d80(BSTArrayBase *self, void *arFunctor,
                                  unsigned int auiAllocSize,
                                  unsigned int auiElemSize);
extern void FUN_140052d90(class BGSModelMaterialSwap *apModel,
                          class TESFile *apFile);
extern void FUN_1401544d0(TESForm *self, class TESFile *apFile);
extern void FUN_1401601e0(class TESModel *apModel, class TESFile *apFile);
extern void FUN_1401410d0(BGSKeywordForm *self, class TESFile *apFile);
extern void FUN_140139650(class BGSDestructibleObjectForm *apDestruct,
                          class TESFile *apFile);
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
  virtual void ClearData();
  virtual void Reserved9();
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
  virtual void *GetObjectTemplate();
  char formData[0x18];
};

class TESObjectARMA;
class TESRace;
class EnchantmentItem;
class BGSSoundDescriptorForm;
class BGSEquipSlot;
class BGSImpactDataSet;
class BGSMaterialType;
class BGSInstanceNamingRules;
class TESBoundObject : public TESForm {
  char boundState[0x68 - 0x20];
};
class TESFullName {
public:
  void *methods;
  void *strFullName;
};
class TESRaceForm {
public:
  void *methods;
  TESRace *pRace;
};
class TESEnchantableForm {
public:
  void *methods;
  EnchantmentItem *pFormEnchanting;
  unsigned short castingType, usEnchantmentAmount;
};
class BGSDestructibleObjectForm {
public:
  void *methods;
  void *pData;
};
class BGSPickupPutdownSounds {
public:
  void *methods;
  BGSSoundDescriptorForm *pPickupSound;
  BGSSoundDescriptorForm *pPutdownSound;
};
class TESModel {
public:
  void *methods;
  char state[40];
  void SetModel(const char *path) {
    typedef void (*Fn)(TESModel *, const char *);
    static_cast<Fn *>(methods)[8](this, path);
  }
};
class BGSModelMaterialSwap : public TESModel {
public:
  void *pSwapForm;
  float fColorRemappingIndex;
};
class TESTexture {
public:
  void *methods;
  void *TextureName;
};
class TESIcon : public TESTexture {};
class BGSMessageIcon {
public:
  void *methods;
  TESIcon icon;
};
class TESBipedModelForm {
public:
  void *methods;
  BGSModelMaterialSwap worldModel[2];
  TESIcon inventoryIcon[2];
  BGSMessageIcon messageIcon[2];
  TESModel ConstraintTemplate;
};
class BGSEquipType {
public:
  void *methods;
  BGSEquipSlot *pEquipSlot;
  void SetEquipSlot(BGSEquipSlot *slot) {
    typedef void (*Fn)(BGSEquipType *, BGSEquipSlot *);
    static_cast<Fn *>(methods)[8](this, slot);
  }
};
class BGSBipedObjectForm {
public:
  void *methods;
  unsigned slotMask, flags;
};
class BGSBlockBashData {
public:
  void *methods;
  BGSImpactDataSet *pImpactDataSet;
  BGSMaterialType *pMaterialType;
};
class BGSKeywordForm {
public:
  char state[32];
};
class TESDescription {
public:
  char state[24];
};
class BGSInstanceNamingRulesForm {
public:
  void *methods;
  BGSInstanceNamingRules *pInstanceNamingRules;
};
class BGSAttachParentArray {
public:
  char state[24];
};
struct ArrayAllocation {
  const void *methods;
  BSTArrayHeapAllocator *allocator;
};
extern const void *const DAT_142c4a948[];
extern const void *const DAT_142c496c8[];
template <class T> struct BSTArray : public BSTArrayHeapAllocator {
  BSTArrayBase base;
};
class TESObjectARMO : public TESBoundObject {
public:
  TESFullName fullName;
  TESRaceForm raceForm;
  TESEnchantableForm enchantable;
  BGSDestructibleObjectForm destructible;
  BGSPickupPutdownSounds pickupPutdownSounds;
  TESBipedModelForm bipedModel;
  BGSEquipType equipType;
  BGSBipedObjectForm bipedObject;
  BGSBlockBashData blockBashData;
  BGSKeywordForm keywords;
  TESDescription description;
  BGSInstanceNamingRulesForm instanceNamingRules;

  struct InstanceData {
    char instanceState[0x30];
    void *pDamageTypesA;
    void *pActorValuesA;
    float fWeight, fColorRemappingIndex;
    unsigned uiValue, uiHealth, eStaggerRating;
    unsigned short usRating, usIndex;
  } data;
  struct ArmorAddon {
    unsigned short usIndex;
    TESObjectARMA *pArmorAddon;
  };
  BSTArray<ArmorAddon> ModelArray;
  TESObjectARMO *pTemplate;
  BGSAttachParentArray AttachParents;
  virtual bool Load(TESFile *);
};
// src: PC_PDB_2019 0x140331c80
bool TESObjectARMO::Load(TESFile *apFile) {
  unsigned char form = static_cast<unsigned char>(FUN_1401312a0(apFile));
  unsigned short usindex = 0;
  if (form != 29)
    return false;
  BSTArray<ArmorAddon> &models = ModelArray;
  if (models.data)
    models.base.size = 0;
  FUN_140154520(this, apFile);
  FUN_140153d70(this, false);
  while (int chunk = FUN_1401316e0(apFile)) {
    switch (chunk) {
    case 'DIDE': {
      MemoryContext editorContext(0x62);
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      FUN_1401317f0(apFile, buffer, apFile->uiChunkSize);
      SetFormEditorID(buffer);
      break;
    }
    case 'DNBO':
      LoadBoundObjectData(apFile);
      break;
    case 'DAMV':
      FUN_140154230(this, apFile);
      break;
    case 'LMBO':
    case 'ETBO':
    case 'TLBO':
      if (void *items = GetObjectTemplate())
        FUN_140051400(items, apFile);
      break;
    case 'PCTS':
      FUN_1401544d0(this, apFile);
      break;
    case 'NRTP':
      LoadPreviewTransform(apFile);
      break;
    case 'LLUF':
      FUN_140159870(&fullName, apFile);
      break;
    case '2OCI': {
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      FUN_140131a50(apFile, buffer);
      FUN_1400b6840(&bipedModel.inventoryIcon[1], buffer);
      break;
    }
    case 'NOCI': {
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      FUN_140131a50(apFile, buffer);
      FUN_1400b6840(&bipedModel.inventoryIcon[0], buffer);
      break;
    }
    case '2CIM': {
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      FUN_140131a50(apFile, buffer);
      FUN_1401426b0(&bipedModel.messageIcon[1], buffer);
      break;
    }
    case 'OCIM': {
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      FUN_140131a50(apFile, buffer);
      FUN_1401426b0(&bipedModel.messageIcon[0], buffer);
      break;
    }
    case '2DOM': {
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      FUN_140131a50(apFile, buffer);
      bipedModel.worldModel[0].SetModel(buffer);
      break;
    }
    case '4DOM': {
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      FUN_140131a50(apFile, buffer);
      bipedModel.worldModel[1].SetModel(buffer);
      break;
    }
    case 'TCMB': {
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      FUN_140131a50(apFile, buffer);
      bipedModel.ConstraintTemplate.SetModel(buffer);
      break;
    }
    case 'C2OM':
      FUN_140052e10(&bipedModel.worldModel[0], apFile);
      break;
    case 'S2OM':
      FUN_140052d90(&bipedModel.worldModel[0], apFile);
      break;
    case 'T2OM':
      FUN_1401601e0(&bipedModel.worldModel[0], apFile);
      break;
    case 'C4OM':
      FUN_140052e10(&bipedModel.worldModel[1], apFile);
      break;
    case 'S4OM':
      FUN_140052d90(&bipedModel.worldModel[1], apFile);
      break;
    case 'T4OM':
      FUN_1401601e0(&bipedModel.worldModel[1], apFile);
      break;
    case 'DRNI': {
      unsigned id = 0;
      FUN_1401317f0(apFile, &id, 4);
      instanceNamingRules.pInstanceNamingRules =
          reinterpret_cast<BGSInstanceNamingRules *>(static_cast<size_t>(id));
      break;
    }
    case 'MANZ': {
      unsigned uiputdownTemp = 0;
      FUN_1401317f0(apFile, &uiputdownTemp, 4);
      pickupPutdownSounds.pPutdownSound =
          reinterpret_cast<BGSSoundDescriptorForm *>(
              static_cast<size_t>(uiputdownTemp));
      break;
    }
    case 'MANY': {
      unsigned uipickupTemp = 0;
      FUN_1401317f0(apFile, &uipickupTemp, 4);
      pickupPutdownSounds.pPickupSound =
          reinterpret_cast<BGSSoundDescriptorForm *>(
              static_cast<size_t>(uipickupTemp));
      break;
    }
    case 'MANR': {
      unsigned id = 0;
      FUN_1401317f0(apFile, &id, 4);
      raceForm.pRace = reinterpret_cast<TESRace *>(static_cast<size_t>(id));
      break;
    }
    case 'MANT': {
      unsigned id = 0;
      FUN_1401317f0(apFile, &id, 4);
      pTemplate = reinterpret_cast<TESObjectARMO *>(static_cast<size_t>(id));
      break;
    }
    case 'MTIE': {
      unsigned id = 0;
      FUN_1401317f0(apFile, &id, 4);
      enchantable.pFormEnchanting =
          reinterpret_cast<EnchantmentItem *>(static_cast<size_t>(id));
      break;
    }
    case 'SDIB': {
      unsigned id = 0;
      FUN_1401317f0(apFile, &id, 4);
      blockBashData.pImpactDataSet =
          reinterpret_cast<BGSImpactDataSet *>(static_cast<size_t>(id));
      break;
    }
    case 'TMAB': {
      unsigned id = 0;
      FUN_1401317f0(apFile, &id, 4);
      blockBashData.pMaterialType =
          reinterpret_cast<BGSMaterialType *>(static_cast<size_t>(id));
      break;
    }

    case 'MANP':
    case 'DGPA':
    case 'MANG':
    case 'RPPA':
      FUN_140047620(&AttachParents, apFile, this);
      break;
    case 'ATAD': {
      struct OldData {
        unsigned value;
        float weight;
        unsigned health;
      } olddata;
      olddata.value = 0;
      olddata.weight = 0;
      olddata.health = 0;
      FUN_1401317f0(apFile, &olddata, sizeof(olddata));
      data.fWeight = olddata.weight;
      data.uiValue = olddata.value;
      data.uiHealth = olddata.health;
      break;
    }
    case 'AMAD':
      FUN_1401556a0(&data.pDamageTypesA, apFile);
      break;
    case 'GMVA':
      FUN_1401556a0(&data.pActorValuesA, apFile);
      break;
    case 'CMAD':
    case 'DTSD':
    case 'TSED':
      FUN_140139650(&destructible, apFile);
      break;
    case 'CSED':
      FUN_14014fc20(&description, apFile);
      break;
    case 'LDOM': {
      unsigned id;
      FUN_1401317f0(apFile, &id, 4);
      ArmorAddon addon;
      addon.usIndex = usindex;
      addon.pArmorAddon =
          reinterpret_cast<TESObjectARMA *>(static_cast<size_t>(id));
      unsigned oldCapacity = models.capacity;
      ArrayAllocation f = {DAT_142c4a948, &models};
      unsigned index =
          FUN_141b10d80(&models.base, &f, oldCapacity, sizeof(ArmorAddon));
      f.methods = DAT_142c496c8;
      new (static_cast<ArmorAddon *>(models.data) + index) ArmorAddon(addon);
      break;
    }
    case 'MANF':
      FUN_140331160(&data, apFile);
      if (apFile->formVersion < 68)
        data.usRating = static_cast<unsigned short>(data.usRating * 0.01f);
      break;
    case 'PYTE': {
      unsigned id = 0;
      FUN_1401317f0(apFile, &id, 4);
      equipType.SetEquipSlot(
          reinterpret_cast<BGSEquipSlot *>(static_cast<size_t>(id)));
      break;
    }
    case '2DOB':
    case 'TDMB':
      FUN_1401317f0(apFile, &bipedObject.slotMask, 4);
      break;
    case 'TMAE': {
      unsigned short stempval = 0;
      FUN_1401317f0(apFile, &stempval, 2);
      enchantable.usEnchantmentAmount = stempval;
      break;
    }
    case 'XDNI':
      FUN_1401317f0(apFile, &usindex, 2);
      break;
    case 'ZISK':
      FUN_1401410d0(&keywords, apFile);
      break;
    }
    if (!FUN_140131730(apFile))
      break;
  }
  return true;
}
}   // namespace f4m_140331c80
