// src/f4staging/f4blk_140510000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140515ec0
namespace f4m_140515ec0 {
// src: modding community (TESForm; only the virtual table up to slot 0x2e is modelled)
class TESForm {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual bool PassesCollectTest() const;  // slot 0x2e (reasoned name: the visitor keeps the forms it accepts)
};

class FormQuery;

// src: reasoned name. Asks the query whether it holds the form; 0x100 is the query mode the game passes here.
bool FUN_1404e09d0(FormQuery* query, TESForm* form, uint32_t mode);

// src: reasoned name. A visitor that looks for the first form the query holds and reports it as 1.0.
class FindQueriedFormVisitor {
public:
    uint32_t FUN_140515ec0(TESForm* form);

    void* enabled;     // 00
    FormQuery* query;  // 08
    float* result;     // 10
};

// Sets the result to 1.0 when the query holds the form (forms failing the slot 0x2e test are passed as null),
// else 0.0; stops the walk once something was found.
uint32_t FindQueriedFormVisitor::FUN_140515ec0(TESForm* form)
{
    TESForm* candidate = form->PassesCollectTest() ? form : 0;
    FormQuery* target = query;
    void* active = enabled;
    float* out = result;
    *out = 0.0f;
    if (active && target && FUN_1404e09d0(target, candidate, 0x100)) {
        *out = 1.0f;
    }
    if (*result != 0.0f) {
        return 0;
    }
    return 1;
}
}   // namespace f4m_140515ec0
