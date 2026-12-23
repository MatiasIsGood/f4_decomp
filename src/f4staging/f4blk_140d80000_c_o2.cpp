// src/f4staging/f4blk_140d80000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d8c710
namespace f4m_140d8c710 {
class Actor;
class ModelLoader;
class NiAVObject;
enum PROCESS_TYPE {};
class PlayerCharacter;
class TES;
class TESObjectCELL;
class TESObjectREFR;
class Actor {
public:
    bool OutsideSkyCellRange() const;
    PROCESS_TYPE GetDesiredProcessLevel() const;
};
class ModelLoader {
public:
    bool IsReferenceQueued(TESObjectREFR const *) const;
};
class PlayerCharacter {
public:
    bool IsSleepingorResting();
};
class TES {
public:
    bool IsCellLoaded(TESObjectCELL *, bool);
};
class TESObjectCELL {
public:
    bool GetLowestProcessMiddleLow();
};
class TESObjectREFR {
public:
    bool GetEditorDead() const;
    virtual NiAVObject * Get3D() const;
};

extern uint8_t * DAT_1458cee90;
extern int64_t DAT_145a73360;
extern uint8_t * DAT_145aa4288;
extern uint8_t * DAT_145aa4388;

inline bool bit_1(uint32_t f) { return (f >> 1) & 1; }
inline bool bit_13(uint32_t f) { return (f >> 13) & 1; }

// src: PC_PDB_2019 0x140d8c710
PROCESS_TYPE Actor::GetDesiredProcessLevel() const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v1;
    bool v2;
    uint8_t *v3;

    v2 = ((PlayerCharacter *)(DAT_145aa4388))->IsSleepingorResting();
    if (v2) {
        if (*(int64_t *)(self + 0x300) != 0) {
            return (PROCESS_TYPE)((uint32_t)*(uint8_t *)(*(int64_t *)(self + 0x300) + 0xdf));
        }
        return (PROCESS_TYPE)(0xffffffff);
    }
    v2 = ((TESObjectREFR *)((uint8_t *)self))->GetEditorDead();
    if (!v2) {
        v1 = *(uint8_t **)(self + 0xb8);
        if (((bit_1(*(uint32_t *)(DAT_145a73360 + 0x360))) || (v3 = ((uint8_t *)(((TESObjectREFR *)((uint8_t *)self))->TESObjectREFR::Get3D())), v3 != (uint8_t *)0x0)) || (v2 = ((ModelLoader *)(DAT_1458cee90))->IsReferenceQueued((TESObjectREFR const *)((uint8_t *)self)), v2)) {
            if (((!bit_1(*(uint32_t *)(DAT_145a73360 + 0x360))) && (v1 != (uint8_t *)0x0)) && ((bit_13(*(uint32_t *)(v1 + 0x10)) && (v2 = ((Actor *)(self))->OutsideSkyCellRange(), v2)))) {
                return (PROCESS_TYPE)(2);
            }
            v2 = ((TES *)(DAT_145aa4288))->IsCellLoaded((TESObjectCELL *)(v1), true);
            if (v2) {
                return (PROCESS_TYPE)(0);
            }
            v2 = ((TES *)(DAT_145aa4288))->IsCellLoaded((TESObjectCELL *)(v1), false);
            if (v2) {
                return (PROCESS_TYPE)(1);
            }
        }
        if ((((v1 != (uint8_t *)0x0) && (v2 = ((TESObjectCELL *)(v1))->GetLowestProcessMiddleLow(), v2)) && (!bit_13(*(uint32_t *)(v1 + 0x10)))) || (v2 = ((TES *)(DAT_145aa4288))->IsCellLoaded((TESObjectCELL *)(v1), false), v2)) {
            return (PROCESS_TYPE)(2);
        }
    }
    return (PROCESS_TYPE)(3);
}
}   // namespace f4m_140d8c710

// @f4 0x140d8cd20
namespace f4m_140d8cd20 {
extern "C" void* DAT_1459d6fd0;
extern "C" void* DAT_145aa4388;
extern "C" void* FUN_14006b1f0(void* self);
extern "C" int FUN_140eb06b0(void* self);
extern "C" float FUN_140664c50(int a, void* b, uint32_t c);

extern "C" float FUN_140d8cd20(void* self, float scale)
{
    uint8_t flag = (self == DAT_1459d6fd0) ? 1 : 0;
    void* obj = FUN_14006b1f0(self);
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xd8);
    int v = FUN_140eb06b0(DAT_145aa4388);
    float result = FUN_140664c50(v, p, flag);
    return result * scale;
}
}   // namespace f4m_140d8cd20
