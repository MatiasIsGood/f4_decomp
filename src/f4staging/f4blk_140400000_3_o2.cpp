// src/f4staging/f4blk_140400000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1404032a0
namespace f4m_1404032a0 {
// src: PC_PDB_2019 0x1404032a0
struct BGSPrimitive; struct ZoneEntry; struct TESTrapListener;
extern BGSPrimitive* FUN_140093a10(void* extraList);
extern TESTrapListener* FUN_140641000(void* self);
extern void FUN_140630040(TESTrapListener* l, ZoneEntry* e);
extern void FUN_140640d40(void* handle);
extern unsigned int DAT_1438cce04;
struct Handle { unsigned int value; };
extern void FUN_14000a8a0(Handle* out, void* ref);
struct Obj {
    char pad[0x28]; unsigned int flags;
    char pad2[0xd4]; void* extraList;
    void ReleaseTriggers();
};
void Obj::ReleaseTriggers() {

    if (!FUN_140093a10(extraList)) return;
    TESTrapListener* l = FUN_140641000(this);
    if (!l) return;
    Handle hhandle;
    unsigned int h;
    if (!(flags & 0x3ff)) h = DAT_1438cce04;
    else { FUN_14000a8a0(&hhandle, this); h = hhandle.value; }
    ZoneEntry* e = *(ZoneEntry**)((char*)l + 8);
    while (e && *(unsigned int*)((char*)e + 0x1c) != h)
        e = *(ZoneEntry**)((char*)e + 0x10);
    FUN_140630040(l, e);
    hhandle.value = h; FUN_140640d40(&hhandle);
}
}   // namespace f4m_1404032a0

// @f4 0x140403340
namespace f4m_140403340 {
uint64_t FUN_140641000();
uint64_t FUN_14000a8a0(uint64_t, uint64_t);
uint64_t FUN_140640db0(uint64_t);

extern uint32_t DAT_1438cce04;

uint64_t FUN_140403340(uint64_t arg1)
{
    uint32_t outputValue1;
    const uint64_t callResult91 = FUN_140641000();
    if (!(callResult91 == 0)) {
        if ((!(arg1 == 0)) && (!(((*reinterpret_cast<const uint32_t*>(arg1 + 0x28)) & 0x3ff) != 0))) {
            const uint32_t value331 = DAT_1438cce04;
            outputValue1 = value331;
            const uint64_t callResult481 = FUN_140640db0(reinterpret_cast<uintptr_t>(&outputValue1));
            return callResult481;
        } else {
            FUN_14000a8a0(reinterpret_cast<uintptr_t>(&outputValue1), arg1);
            const uint64_t callResult771 = FUN_140640db0(reinterpret_cast<uintptr_t>(&outputValue1));
            return callResult771;
        }
    } else {
        return callResult91;
    }
}
}   // namespace f4m_140403340

// @f4 0x1404033c0
namespace f4m_1404033c0 {
// addr: 0x1404033c0
// src: reasoned from field offsets and the bound-size callee

class Ref_1404033c0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual bool Check();

    char pad08[8];
    uint32_t flags;             // 0x10

    bool IsFlag15() const { return (flags >> 15) & 1; }
};

struct Object_1404033c0
{
    bool FUN_1404033c0();

    char pad00[0x10];
    uint32_t flags;             // 0x10
    char pad14[6];
    uint8_t type;               // 0x1a
    char pad1b[0xe0 - 0x1b];
    Ref_1404033c0* ref;         // 0xe0
};

extern float DAT_142c89540;
float FUN_140325170(Ref_1404033c0* ref) throw();

bool Object_1404033c0::FUN_1404033c0()
{
    bool result = false;
    if ((flags & 0x8000) || (ref && ref->IsFlag15()))
        result = true;
    if (!result && !(type == 0x41 ? this : 0) && !(ref && ref->Check()))
    {
        if (FUN_140325170(ref) > DAT_142c89540)
            result = true;
    }
    return result;
}
}   // namespace f4m_1404033c0

// @f4 0x140403460
namespace f4m_140403460 {
// Does nothing (an empty override or callback).
void FUN_140403460()
{
}
}   // namespace f4m_140403460
