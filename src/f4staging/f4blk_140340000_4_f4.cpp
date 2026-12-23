// src/f4staging/f4blk_140340000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1403444d0
namespace f4m_1403444d0 {
class BaseFormComponent {
public:
  virtual ~BaseFormComponent() {}
};
class BSFixedStringCS {
  const char *data;

public:
  ~BSFixedStringCS();
};
class BGSLocalizedString : public BSFixedStringCS {};
class TESBoundObject {
  char boundState[0x60];

public:
  virtual ~TESBoundObject();
};
class TESFullName : public BaseFormComponent {
  BGSLocalizedString fullName;
};
class BGSModelMaterialSwap {
  char modelState[0x38];

public:
  virtual ~BGSModelMaterialSwap();
};
class TESTexture {
  BSFixedStringCS textureName;

public:
  virtual ~TESTexture();
};
class TESIcon : public TESTexture {};
class BGSMessageIcon {
  TESIcon icon;

public:
  virtual ~BGSMessageIcon();
};
class TESValueForm {
  unsigned value;

public:
  virtual ~TESValueForm();
};
class BGSDestructibleObjectForm {
  void *destructible;

public:
  virtual ~BGSDestructibleObjectForm();
};
class BGSPickupPutdownSounds;
extern void FUN_140146e10(BGSPickupPutdownSounds *self);
class __declspec(novtable) BGSPickupPutdownSounds {
  void *pickupSound;
  void *putdownSound;

public:
  virtual ~BGSPickupPutdownSounds() { FUN_140146e10(this); }
};
class BGSFeaturedItemMessage : public BaseFormComponent {
  void *message;

public:
  virtual ~BGSFeaturedItemMessage();
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
  void *keywords;
  unsigned numKeywords;

public:
  virtual ~BGSKeywordForm();
};
class TESWeightForm {
  float weight;

public:
  virtual ~TESWeightForm();
};
class TESObjectMISC : public TESBoundObject,
                      public TESFullName,
                      public BGSModelMaterialSwap,
                      public TESIcon,
                      public TESValueForm,
                      public TESWeightForm,
                      public BGSDestructibleObjectForm,
                      public BGSMessageIcon,
                      public BGSPickupPutdownSounds,
                      public BGSKeywordForm,
                      public BGSFeaturedItemMessage {
  void *pComponentDataA;
  unsigned char *pDisplayIndexA;

public:
  virtual ~TESObjectMISC();
  virtual void ClearData();
};

// src: PC_PDB_2019 0x1403444d0
TESObjectMISC::~TESObjectMISC() { ClearData(); }
}   // namespace f4m_1403444d0
