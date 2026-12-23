// src/f4staging/f4blk_140130000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140139bd0
namespace f4m_140139bd0 {
// src: PC_PDB_2019 0x140139bd0
// Shared/FormComponents/BGSDestructibleObjectForm.cpp

template <class T, class Alloc> class BSTArray;
template <class A, class B> struct BSTTuple;

class TESForm;
class TESFile;
class BGSExplosion;
class BGSDebris;
class BGSModelMaterialSwap;

class BaseFormComponent
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
};

class TESForm
{
public:
    virtual void v000();
    virtual void v008();
    virtual void v010();
    virtual void v018();
    virtual void v020();
    virtual void v028();
    virtual void v030();
    virtual void v038();
    virtual void v040();
    virtual void v048();
    virtual void v050();
    virtual void v058();
    virtual void v060();
    virtual void v068();
    virtual void v070();
    virtual void v078();
    virtual void v080();
    virtual void v088();
    virtual void v090();
    virtual void v098();
    virtual void v0a0();
    virtual void v0a8();
    virtual void v0b0();
    virtual void v0b8();
    virtual void v0c0();
    virtual void v0c8();
    virtual void v0d0();
    virtual void v0d8();
    virtual void v0e0();
    virtual void v0e8();
    virtual void v0f0();
    virtual void v0f8();
    virtual void v100();
    virtual void v108();
    virtual void v110();
    virtual void v118();
    virtual void v120();
    virtual void v128();
    virtual void v130();
    virtual void v138();
    virtual void v140();
    virtual void v148();
    virtual void v150();
    virtual void v158();
    virtual void v160();
    virtual void v168();
    virtual void v170();
    virtual void v178();
    virtual void v180();
    virtual void v188();
    virtual void v190();
    virtual void v198();
    virtual void v1a0();
    virtual void v1a8();
    virtual void v1b0();
    virtual void v1b8();
    virtual void v1c0();
    virtual void v1c8();

    TESFile* GetFile(int auiIndex);
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    void* pSourceFiles;          // 0x08
    unsigned int iFormFlags;     // 0x10
    unsigned int iFormID;        // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;     // 0x1a
    unsigned char pad1b;
    unsigned int pad1c;
};

class BGSExplosion : public TESForm
{
public:
    unsigned long long unk020;
    unsigned long long unk028;
    unsigned long long unk030;
    unsigned long long unk038;
    unsigned long long unk040;
    unsigned long long unk048;
    unsigned long long unk050;
    unsigned long long unk058;
    unsigned long long unk060;
    unsigned long long unk068;
    unsigned long long unk070;
    unsigned long long unk078;
    unsigned long long unk080;
    unsigned long long unk088;
    unsigned long long unk090;
    unsigned long long unk098;
    unsigned long long unk0a0;
    unsigned long long unk0a8;
    unsigned long long unk0b0;
    unsigned long long unk0b8;
    unsigned long long unk0c0;
    unsigned long long unk0c8;
    unsigned long long unk0d0;
    unsigned long long unk0d8;
    unsigned long long unk0e0;
    unsigned long long unk0e8;
    unsigned long long unk0f0;
    unsigned long long unk0f8;
    unsigned long long unk100;
    unsigned long long unk108;
    unsigned long long unk110;
    unsigned long long unk118;
    float f120;                  // 0x120
};

class BGSDebris : public TESForm
{
public:
};

class BGSModelMaterialSwap
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void InitComponent(TESForm* apOwner);
};

namespace BGSTypedFormValuePair
{
    union SharedVal;

    void InitItem(BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>*& apArray,
                  TESForm* apOwner);
}

struct DestructibleObjectStage
{
    unsigned short unk00;        // 0x00
    unsigned char unk02;         // 0x02
    unsigned char pad03;         // 0x03
    unsigned int unk04;          // 0x04
    union
    {
        unsigned int uiExplosionID;
        BGSExplosion* pExplosion;
    };                           // 0x08
    union
    {
        unsigned int uiDebrisID;
        BGSDebris* pDebris;
    };                           // 0x10
    unsigned int unk18;          // 0x18
    unsigned int pad1c;          // 0x1c
    BGSModelMaterialSwap* pModel; // 0x20
    void* pReplacementName;      // 0x28
};

struct DestructibleObjectData
{
    unsigned int uiVersion;      // 0x00
    unsigned char ucStageCount;  // 0x04
    unsigned char ucFlags;       // 0x05
    unsigned short usUnk06;      // 0x06
    DestructibleObjectStage** ppStages; // 0x08
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pStages; // 0x10
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    virtual void InitComponent(TESForm* apOwner);

    DestructibleObjectData* pData; // 0x08
};

void BGSDestructibleObjectForm::InitComponent(TESForm* apOwner)
{
    if (!pData)
        return;

    bool bHasExplosion = false;
    BGSTypedFormValuePair::InitItem(pData->pStages, apOwner);

    for (unsigned int i = 0; i < pData->ucStageCount; ++i)
    {
        if (pData->ppStages[i]->pExplosion)
        {
            unsigned int uitempint = (unsigned int)pData->ppStages[i]->uiExplosionID;
            TESForm::AddCompileIndex(uitempint, apOwner->GetFile(-1));
            pData->ppStages[i]->pExplosion =
                dynamic_cast<BGSExplosion*>(TESForm::GetFormByNumericID(uitempint));
            bHasExplosion = bHasExplosion || (pData->ppStages[i]->pExplosion &&
                                             0.0f < pData->ppStages[i]->pExplosion->f120);
            if (!pData->ppStages[i]->pExplosion && apOwner)
                apOwner->v1c8();
        }
        if (pData->ppStages[i]->pDebris)
        {
            unsigned int uitempint = (unsigned int)pData->ppStages[i]->uiDebrisID;
            TESForm::AddCompileIndex(uitempint, apOwner->GetFile(-1));
            pData->ppStages[i]->pDebris =
                dynamic_cast<BGSDebris*>(TESForm::GetFormByNumericID(uitempint));
            if (!pData->ppStages[i]->pDebris && apOwner)
                apOwner->v1c8();
        }
        if (pData->ppStages[i]->pModel)
            pData->ppStages[i]->pModel->InitComponent(apOwner);
    }

    if (pData)
    {
        if (bHasExplosion)
            pData->ucFlags |= 0x80;
        else
            pData->ucFlags &= 0x7F;
    }
}
}   // namespace f4m_140139bd0
