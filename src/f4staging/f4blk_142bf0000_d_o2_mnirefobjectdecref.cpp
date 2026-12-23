// src/f4staging/f4blk_142bf0000_d_o2_mnirefobjectdecref.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPointer.h"

// @f4 0x142bfde70
#pragma push_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
namespace f4m_142bfde70 {
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS

// The part of the object in front of its reference count.
class ResourcePart
{
public:
    virtual ~ResourcePart();

    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    uint64_t unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0;
    uint64_t unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8, unk100;
    uint64_t unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140;
    uint64_t unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180;
    uint64_t unk188, unk190, unk198, unk1A0, unk1A8;
};
class CountedResource : public ResourcePart, public NiRefObject
{
};
extern NiPointer<CountedResource> DAT_145c05300;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void FUN_142bfde70()
{
    DAT_145c05300.~NiPointer<CountedResource>();
}
}   // namespace f4m_142bfde70
#pragma pop_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
