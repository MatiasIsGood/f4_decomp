// src/f4staging/f4blk_141320000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141321000
namespace f4m_141321000 {
// Real name (PC_PDB_2019 0x141321000): <lambda_ed07b502b210e8c707dedb26a94ba3a4>::operator()
// in Game/Script/BGSGameScriptObjectBindPolicy.cpp; the lambda body is written as a functor struct.

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* apString);
    const char* QString() const;

    void* data;
};

extern const char DAT_142c4bb83[];      // ""
extern const char DAT_142d8fd30[];      // error format string

struct FixedLengthMemoryManagementPol_512
{
    char buffer[512];
};

struct BSStringT_512 : FixedLengthMemoryManagementPol_512
{
    BSStringT_512() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT_512() { pString = 0; }
    const char* c_str() const { return pString ? pString : DAT_142c4bb83; }

    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

int FUN_140550ad0(BSStringT_512* apString, const char* apFormat, ...);   // BSStringT<char,512,...>::SPrintF

class IObjectHandlePolicy
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void ConvertHandleToString(uint64_t aHandle, BSFixedString& arString) const;   // slot 15 (name guessed)
};

struct BindErrorLambda_141321000
{
    IObjectHandlePolicy& rPolicy;
    uint64_t& rHandle;
    const BSFixedString& rScriptName;

    void FUN_141321000(BSFixedString& arsError) const;
};

// src: PC_PDB_2019 0x141321000
void BindErrorLambda_141321000::FUN_141321000(BSFixedString& arsError) const
{
    BSFixedString sobjName;
    rPolicy.ConvertHandleToString(rHandle, sobjName);
    BSStringT_512 smsg;
    FUN_140550ad0(&smsg, DAT_142d8fd30, rScriptName.QString(), sobjName.QString());
    arsError = smsg.c_str();
}
}   // namespace f4m_141321000
