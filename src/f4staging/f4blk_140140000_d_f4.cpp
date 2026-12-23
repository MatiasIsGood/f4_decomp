// src/f4staging/f4blk_140140000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14014d570
namespace f4m_14014d570 {
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() throw() {}
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    virtual ~BGSModelMaterialSwap();
    char data[0x40 - 8];
};

class TESTexture : public BaseFormComponent
{
public:
    virtual ~TESTexture();
    char data[0x10 - 8];
};

class BGSMessageIcon : public BaseFormComponent
{
public:
    virtual ~BGSMessageIcon();
    char data[0x18 - 8];
};

class TESModel : public BaseFormComponent
{
public:
    virtual ~TESModel() throw();
    char data[0x30 - 8];
};

class TESModelRDT : public TESModel
{
public:
    char data2[0x40 - 0x30];
};

class TESBipedModelForm : public BaseFormComponent
{
public:
    // src: PC_PDB_2019 0x14014d570
    virtual ~TESBipedModelForm() throw();

    BGSModelMaterialSwap worldModel[2];     // 0x08
    TESTexture inventoryIcon[2];            // 0x88
    BGSMessageIcon messageIcon[2];          // 0xa8
    TESModelRDT ConstraintTemplate;         // 0xd8
};

TESBipedModelForm::~TESBipedModelForm() throw()
{
    BaseFormComponent* world0 = &worldModel[0];
    world0->ClearDataComponent();
    BaseFormComponent* world1 = &worldModel[1];
    world1->ClearDataComponent();
    BaseFormComponent* icon0 = &inventoryIcon[0];
    icon0->ClearDataComponent();
    BaseFormComponent* icon1 = &inventoryIcon[1];
    icon1->ClearDataComponent();
    BaseFormComponent* constraint = &ConstraintTemplate;
    constraint->ClearDataComponent();
}
}   // namespace f4m_14014d570
