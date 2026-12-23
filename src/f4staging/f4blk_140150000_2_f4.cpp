// src/f4staging/f4blk_140150000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "TESFileContainer.h"
#include "MemoryManager.h"
#include <cstring>

// @f4 0x140152150
namespace f4m_140152150 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class BaseFormComponent
{
public:
    virtual void unknown000();
    virtual unsigned int unknown008() const;
};

class TESForm : public BaseFormComponent
{
public:
    void FUN_140152150(void);
    uint8_t unknown008[0x12];
    uint8_t cFormType;
    uint8_t unknown01b[5];
};

class TESFullName
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void InitializeDataComponent();
};

class FullNameForm : public TESForm
{
public:
    TESFullName fullName;
};

class FormComponentCollection
{
public:
    FormComponentCollection();
    ~FormComponentCollection();
    void InitFormComponentArray(TESForm* form);
    BaseFormComponent* pFCArray[46];
};

void FUN_140147ac0(FormComponentCollection* components);

void TESForm::FUN_140152150(void)
{
    switch (cFormType)
    {
    case 0x16:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4b:
    case 0x4c:
    case 0x52:
        break;
    case 0x3f:
        static_cast<FullNameForm*>(this)->fullName.TESFullName::InitializeDataComponent();
        break;
    default:
        {
            FormComponentCollection components;
            components.InitFormComponentArray(this);
            FUN_140147ac0(&components);
        }
        break;
    }
}
}   // namespace f4m_140152150

// @f4 0x1401523a0
namespace f4m_1401523a0 {
class TESFile
{
public:
    bool GetChunkData(void* apData, unsigned int auiMaxSize);
    uint8_t aPrefix[0x2b8];
    unsigned int m_actualChunkSize;
};

class TESValueForm : public BaseFormComponent
{
public:
    void SetFormValue(int aiValue);
    int iValue;
};

class TESHealthForm : public BaseFormComponent
{
public:
    unsigned int iHealth;
};

class TESWeightForm : public BaseFormComponent
{
public:
    float fWeight;
};

class TESAttackDamageForm : public BaseFormComponent
{
public:
    unsigned short sAttackDamage;
};

class TESForm : public BaseFormComponent
{
public:
    void LoadData(TESFile* apFile, void* apData, unsigned short asSize);
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char aPad[5];
};

// src: PC_PDB_2019 0x1401523a0
void TESForm::LoadData(TESFile* apFile, void* apData, unsigned short asSize)
{
    unsigned short sChunkSize = static_cast<unsigned short>(apFile->m_actualChunkSize);
    unsigned int uiOffset = asSize;
    MemoryManager::AutoScrapBuffer buff(sChunkSize, 8);
    char* pTemp = static_cast<char*>(buff.pPtr);
    unsigned int uiChunkLen = sChunkSize;
    apFile->GetChunkData(pTemp, sChunkSize);

    if (apData) {
        if (sChunkSize < asSize)
            asSize = sChunkSize;
        memcpy(apData, pTemp, asSize);
    }

    TESValueForm* pVal = dynamic_cast<TESValueForm*>(this);
    TESHealthForm* pHealth = dynamic_cast<TESHealthForm*>(this);
    TESWeightForm* pWeight = dynamic_cast<TESWeightForm*>(this);
    TESAttackDamageForm* pDamage = dynamic_cast<TESAttackDamageForm*>(this);

    if (pVal && uiOffset < uiChunkLen) {
        int iVal;
        memcpy(&iVal, pTemp + uiOffset, sizeof(int));
        uiOffset += sizeof(int);
        pVal->SetFormValue(iVal);
    }
    if (uiOffset < uiChunkLen && pHealth) {
        unsigned int uiHealth;
        memcpy(&uiHealth, pTemp + uiOffset, sizeof(unsigned int));
        uiOffset += sizeof(unsigned int);
        pHealth->iHealth = uiHealth;
    }
    if (pWeight && uiOffset < uiChunkLen) {
        float fWeight;
        // Q14: the size goes through a variable; with a literal size the four bytes travel through another register
        unsigned int uiSize = sizeof(float);
        memcpy(&fWeight, pTemp + uiOffset, uiSize);
        uiOffset += uiSize;
        pWeight->fWeight = fWeight;
    }
    if (pDamage && uiOffset < uiChunkLen) {
        unsigned short sDmg;
        memcpy(&sDmg, pTemp + uiOffset, sizeof(unsigned short));
        pDamage->sAttackDamage = sDmg;
    }
}
}   // namespace f4m_1401523a0
