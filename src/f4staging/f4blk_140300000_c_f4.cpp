// src/f4staging/f4blk_140300000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14030c6b0
namespace f4m_14030c6b0 {
class BaseFormComponent {
public:
  virtual ~BaseFormComponent() {}
};
class BSFixedStringCS {
  const char *data;

public:
  ~BSFixedStringCS();
};
class BGSLocalizedString : public BSFixedStringCS { public: BGSLocalizedString(); };
extern void FUN_1401b2e60(BGSLocalizedString *self, const char *apData);
class TESBoundObject {
protected:
  char formData[0x12];
  unsigned char cFormType;
  char boundState[0x4d];

public:
  TESBoundObject();
  virtual ~TESBoundObject();
};
class TESFullName : public BaseFormComponent {
  BGSLocalizedString fullName;
};
class BGSModelMaterialSwap {
  char modelState[0x38];

public:
  BGSModelMaterialSwap();
  virtual ~BGSModelMaterialSwap();
};
class TESTexture {
  BSFixedStringCS textureName;

public:
  virtual ~TESTexture();
};
class TESIcon : public TESTexture { public: TESIcon(); };
class BGSMessageIcon {
  TESIcon icon;

public:
  BGSMessageIcon();
  virtual ~BGSMessageIcon();
};
class TESValueForm {
  unsigned value;

public:
  TESValueForm();
  virtual ~TESValueForm();
};
class BGSDestructibleObjectForm {
  void *destructible;

public:
  BGSDestructibleObjectForm();
  virtual ~BGSDestructibleObjectForm();
};
class BGSPickupPutdownSounds {
  void *pickupSound, *putdownSound;
public:
  BGSPickupPutdownSounds();
  virtual ~BGSPickupPutdownSounds();
};
class TESDescription : public BaseFormComponent {
public:
  TESDescription();
  virtual ~TESDescription();
  char descriptionState[0x10];
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
  void *keywords;
  unsigned numKeywords;

public:
  BGSKeywordForm();
  virtual ~BGSKeywordForm();
};
class TESWeightForm {
  float weight;

public:
  TESWeightForm();
  virtual ~TESWeightForm();
};
class TESModel {
  char modelState[40];

public:
  TESModel();
  virtual ~TESModel();
  virtual void InitializeData();
  virtual void ClearData();
};
class TESAmmo : public TESBoundObject,
                public TESFullName,
                public BGSModelMaterialSwap,
                public TESIcon,
                public BGSMessageIcon,
                public TESValueForm,
                public BGSDestructibleObjectForm,
                public BGSPickupPutdownSounds,
                public TESDescription,
                public BGSKeywordForm,
                public TESWeightForm {
  char data[24];
  BGSLocalizedString ShortDesc;
  TESModel ShellCasing;

public:
  TESAmmo();
  virtual ~TESAmmo();
};

// src: PC_PDB_2019 0x14030c6b0
TESAmmo::TESAmmo() {
  cFormType = 44;
  memset(&data, 0, sizeof(data));
  FUN_1401b2e60(&ShortDesc, 0);
  ShellCasing.ClearData();
}
}   // namespace f4m_14030c6b0
