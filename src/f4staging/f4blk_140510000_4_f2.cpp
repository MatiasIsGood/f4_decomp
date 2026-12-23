// src/f4staging/f4blk_140510000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140514ac0
namespace f4m_140514ac0 {
// addr: 0x140514ac0
// src: PC_PDB_2019 0x140514ac0
// src: public symbol name BGSListForm::ForEachInList<CheckFlagFunctor>

class TESForm_140514ac0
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
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual bool Slot46(); // boolean type query; exact name unknown
};

class ScriptLocals_140514ac0
{
public:
    // CheckActionFlag
    bool FUN_1404e09d0(TESForm_140514ac0* apForm, unsigned int aiFlag);
};

// Sets the result to one when the form has the action flag in the script locals.
struct CheckFlagFunctor_140514ac0
{
    void* pScript;          // 0x00
    ScriptLocals_140514ac0* pLocals;  // 0x08
    float* pResult;         // 0x10

    bool operator()(TESForm_140514ac0* apForm)
    {
        TESForm_140514ac0* pObject = apForm->Slot46() ? apForm : 0;
        ScriptLocals_140514ac0* pLoc = pLocals;
        float* pRes = pResult;
        *pRes = 0.0f;
        if (pScript && pLoc && pLoc->FUN_1404e09d0(pObject, 0x100))
            *pRes = 1.0f;
        return *pResult == 0.0f;
    }
};

// A form holding a list of other forms.
class BGSListForm_140514ac0
{
public:
    uint8_t pad00[0x20];
    TESForm_140514ac0** pForms;       // 0x20 array data
    uint32_t uiCapacity;    // 0x28
    uint32_t pad2C;
    uint32_t uiSize;        // 0x30

    // Forward iterator over the form pointers.
    struct Iter_140514ac0
    {
        TESForm_140514ac0** p;
        Iter_140514ac0() : p(0) {}
        Iter_140514ac0(TESForm_140514ac0** ap) : p(ap) {}
        bool operator!=(const Iter_140514ac0& o) const { return p != o.p; }
        Iter_140514ac0& operator++() { ++p; return *this; }
        TESForm_140514ac0* operator*() const { return *p; }
    };
    Iter_140514ac0 begin()
    {
        TESForm_140514ac0** p = 0;
        if (uiSize)
            p = pForms;
        return Iter_140514ac0(p);
    }
    Iter_140514ac0 end() { return Iter_140514ac0(!uiSize ? 0 : pForms + uiSize); }

    void FUN_140514ac0(CheckFlagFunctor_140514ac0& arFunc);
};

void BGSListForm_140514ac0::FUN_140514ac0(CheckFlagFunctor_140514ac0& arFunc)
{
    Iter_140514ac0 kIter = begin();
    Iter_140514ac0 kEnd = end();
    for (; kIter != kEnd; ++kIter)
    {
        if (!arFunc(*kIter))
            break;
    }
}
}   // namespace f4m_140514ac0
