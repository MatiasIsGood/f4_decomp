// src/f4staging/f4blk_1427c0000_b_f1.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x1427cb5a0
namespace f4m_1427cb5a0 {
// src: PC_PDB_2019 0x1427cb5a0

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    BSFixedString& operator=(const BSFixedString& arRHS) throw();
    static const BSFixedString& QEmptyString() throw();
private:
    void* m_pData;
};

class NiRefObject
{
public:
    virtual void Unk_00();
    virtual void DeleteThis();
    volatile long m_iRefCount;
};

class BSShaderMaterial
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    char m_00[0x30];
    unsigned int m_38;
    unsigned int m_3c;
    unsigned int m_40;
    unsigned int m_44;
    char m_48[0x20];
    NiRefObject* m_sp68;
    NiRefObject* m_sp70;
    char m_78[0x8];
    unsigned int m_80;
    char m_84[0xc];
    BSFixedString m_str90;
    BSFixedString m_str98;
    BSFixedString m_strA0;
    char m_A8[0x08];
    unsigned int m_B0;
};

class BSShaderProperty
{
public:
    virtual void Unk_Property00();
    char m_00[0x28];
    unsigned __int64 m_uiFlags;
    char m_38[0x20];
    BSShaderMaterial* m_pMaterial;
};

class BSEffectShaderProperty : public BSShaderProperty
{
public:
    virtual void ClearUnusedMaterialValues();
};

extern "C" BSFixedString DAT_1458d4170;
extern "C" unsigned int DAT_1458d4178;
extern "C" void DAT_142b57d10();
extern "C" const char DAT_142c4bb83[];
extern "C" unsigned int DAT_143848ca0;
extern "C" unsigned int DAT_143848ca4;
extern "C" unsigned int DAT_143848ca8;
extern "C" unsigned int DAT_143848cac;
extern "C" int atexit(void (__cdecl*)(void)) throw();

void BSEffectShaderProperty::ClearUnusedMaterialValues()
{
    struct __declspec(align(16)) Aligned { char b[16]; } aligned;
    void* pAligned = &aligned;
    BSShaderMaterial* pMaterial = m_pMaterial;
    unsigned __int64 uiFlags = m_uiFlags;
    (void)pAligned;

    if ((uiFlags & 0x80) > 0)
        goto skip_main;
    {
        pMaterial->m_B0 = 0;

        NiRefObject* pOld = pMaterial->m_sp68;
        if (pOld)
        {
            pMaterial->m_sp68 = 0;
            if (_InterlockedDecrement(&pOld->m_iRefCount) == 0)
                pOld->DeleteThis();
        }

        pOld = pMaterial->m_sp70;
        if (pOld)
        {
            pMaterial->m_sp70 = 0;
            if (_InterlockedDecrement(&pOld->m_iRefCount) == 0)
                pOld->DeleteThis();
        }

        if (!(DAT_1458d4178 & 1))
        {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
            atexit(DAT_142b57d10);
        }
        pMaterial->m_str98 = DAT_1458d4170;

        if (!(DAT_1458d4178 & 1))
        {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
            atexit(DAT_142b57d10);
        }
        pMaterial->m_strA0 = DAT_1458d4170;
    }
skip_main:

    if ((m_uiFlags & 0x10) > 0 || (m_uiFlags & 0x20) > 0)
        goto skip_str90;
    pMaterial->m_str90 = BSFixedString::QEmptyString();
skip_str90:

    if ((m_uiFlags & 0x40) > 0 || (m_uiFlags & 0x100) > 0)
        goto skip_colors;
    pMaterial->m_38 = DAT_143848ca0;
    pMaterial->m_3c = DAT_143848ca4;
    pMaterial->m_40 = DAT_143848ca8;
    pMaterial->m_44 = DAT_143848cac;
skip_colors:

    if ((m_uiFlags & 0x40000000) > 0)
        goto done;
    pMaterial->m_80 = 0;
done:
    ;
}
}   // namespace f4m_1427cb5a0
