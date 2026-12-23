#include "f4_common.h"
#include <intrin.h>
typedef uint64_t vfunc_t(...);

class BGSLoadedReferenceCollection;
class BGSObjectVisibilityManager;
class BGSPrimitive;
class BGSTerrainManager;
class BSMultiBoundNode;
class BSTreeNode;
class ExtraDataList;
class NiNode;
class NiPoint3;
class TESForm;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
namespace TESObjectREFR_Events { void SendObjectLoaded(unsigned int, bool); }
void FUN_1403c3ed0(uint8_t *self,uint8_t *a1, uint8_t *a2, uint8_t *a3);
class BGSLoadedReferenceCollection {
public:
    void RemoveReference(::TESObjectREFR *);
};
class BGSObjectVisibilityManager {
public:
    void RemoveReference(::TESObjectREFR &);
};
class BGSTerrainManager {
public:
    static ::TESWorldSpace * GetLODWorld(::TESObjectCELL const *);
    void SetClipVolume(::BGSPrimitive *, ::NiPoint3 const &);
};
class BSTreeNode {
public:
    ::BSMultiBoundNode * GetMultiBoundNode();
};
class ExtraDataList {
public:
    ::BGSPrimitive * GetPrimitive() const;
    ::TESWorldSpace * GetInteriorLODWorldSpace() const;
};
class TESForm {
public:
    void SetInGameFormFlags(unsigned short, bool);
};
class TESObjectREFR {
public:
    static bool RemoveMasterParticleAddonNodes(::NiNode *);
    void RemoveLight(bool);
    void UnregisterFromPrecomputedVisibility() const;
    void AttachSound(bool);
    void RemoveWaterRefFromWaterSystem();
};
class TESWorldSpace {
public:
    ::BGSTerrainManager * GetTerrainManager(bool);
};

extern uint8_t * DAT_1459d64c8;
extern int64_t DAT_1459d6fc8;
extern uint8_t DAT_145c08da0;
extern uint8_t DAT_146721a48;

uint8_t * FUN_14012ad40();

uint8_t * FUN_1403dd6d0(uint8_t *);

char FUN_1403f73d0(uint64_t);

void FUN_140434e40(uint8_t *, bool);

inline uint8_t *GetExtra(uint8_t *r) { return *(uint8_t **)(r + 0x100); }
inline bool Bit1(uint8_t *p) { return (p[0x20] >> 1) & 1; }
inline bool OwnerBit1(uint8_t *r) { uint8_t *p = *(uint8_t **)(r + 0xf0); return p ? Bit1(p) : false; }
void FUN_1403c3ed0(uint8_t *self,uint8_t *a1, uint8_t *a2, uint8_t *a3)
{
    uint8_t *v1;
    char v2;
    int64_t v3;
    uint8_t *this_00;
    uint8_t *this_01;
    uint8_t *v4;
    uint8_t *this_02;
    uint8_t *v5;
    uint8_t *this_03;
    int64_t *v6;
    uint8_t *v7;
    uint8_t *v8;

    v3 = (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)a1 + 0x460)))(*(int64_t **)a1);
    if (v3 != 0) {
        ((::TESObjectREFR *)(*(uint8_t **)a1))->UnregisterFromPrecomputedVisibility();
    }
    if (*(int64_t *)(*(int64_t *)a1 + 0xe0) == DAT_1459d6fc8) {
        this_00 = ((uint8_t *)(::BGSTerrainManager::GetLODWorld((::TESObjectCELL const *)(self))));
        if (this_00 == (uint8_t *)0x0) {
            this_00 = ((uint8_t *)(((::ExtraDataList *)(*(uint8_t **)(self + 0x48)))->GetInteriorLODWorldSpace()));
            if (this_00 == (uint8_t *)0x0) goto LAB_1403c3f58;
        }
        this_01 = ((uint8_t *)(((::TESWorldSpace *)(this_00))->GetTerrainManager(false)));
        ((::BGSTerrainManager *)(this_01))->SetClipVolume((::BGSPrimitive *)((uint8_t *)0x0), *(::NiPoint3 const *)((uint8_t *)&DAT_145c08da0));
    }
LAB_1403c3f58:
    FUN_140434e40(a1,false);
    ::TESObjectREFR_Events::SendObjectLoaded(*(uint32_t *)(*(int64_t *)a1 + 0x14), false);
    ((::TESObjectREFR *)(*(uint8_t **)a1))->RemoveLight(false);
    if (((uint8_t)self[0x40] & 1) != 0) {
        v4 = ((uint8_t *)(((::ExtraDataList *)(GetExtra(*(uint8_t **)a1)))->GetPrimitive()));
        if (((v4 == (uint8_t *)0x0) || (*(int64_t *)(*(int64_t *)a1 + 0xe0) == 0)) || (*(char *)(*(int64_t *)(*(int64_t *)a1 + 0xe0) + 0x1a) != '\x1b')) goto LAB_1403c3fb6;
    }
    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)a1 + 0x420)))(*(int64_t **)a1,0);
LAB_1403c3fb6:
    this_02 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)a1 + 0x460)))(*(int64_t **)a1);
    if ((this_02 != (uint8_t *)0x0) && OwnerBit1(*(uint8_t **)a1)) {
        v5 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)this_02 + 0x20)))(this_02);
        ::TESObjectREFR::RemoveMasterParticleAddonNodes((::NiNode *)(v5));
    }
    ((::BGSLoadedReferenceCollection *)(DAT_1459d64c8))->RemoveReference((::TESObjectREFR *)(*(uint8_t **)a1));
    v1 = *(uint8_t **)a1;
    this_03 = FUN_14012ad40();
    ((::BGSObjectVisibilityManager *)(this_03))->RemoveReference(*(::TESObjectREFR *)(v1));
    v2 = (char)((*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)a1 + 0x110)))(*(int64_t **)a1));
    if (v2 != '\0') {
        v6 = (int64_t *)(FUN_1403dd6d0(a2));
        if (v6 != (int64_t *)0x0) {
            *v6 = *(int64_t *)a1;
            v3 = *(int64_t *)a1;
            if (v3 != 0) {
                _InterlockedIncrement((long *)&*(int *)(v3 + 0x28));
            }
            *v6 = v3;
        }
    }
    if (*(char *)(*(int64_t *)(*(int64_t *)a1 + 0xe0) + 0x1a) == ' ') {
        v6 = (int64_t *)(FUN_1403dd6d0(a3));
        if (v6 != (int64_t *)0x0) {
            *v6 = *(int64_t *)a1;
            v3 = *(int64_t *)a1;
            if (v3 != 0) {
                _InterlockedIncrement((long *)&*(int *)(v3 + 0x28));
            }
            *v6 = v3;
        }
    }
    v2 = (char)((*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)a1 + 0x188)))(*(int64_t **)a1));
    if (v2 != '\0') {
        ((::TESObjectREFR *)(*(uint8_t **)a1))->RemoveWaterRefFromWaterSystem();
    }
    v2 = FUN_1403f73d0(*(uint64_t *)a1);
    if (v2 != '\0') {
        ((::TESForm *)(*(uint8_t **)a1))->SetInGameFormFlags(0x10, false);
    }
    ((::TESObjectREFR *)(*(uint8_t **)a1))->AttachSound(false);
    if ((this_02 != (uint8_t *)0x0) && (*(char *)(*(int64_t *)(*(int64_t *)a1 + 0xe0) + 0x1a) == '(')) { v7 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)this_02 + 0x10)))(this_02); if (v7 == &DAT_146721a48) { v8 = ((uint8_t *)(((::BSTreeNode *)(this_02))->GetMultiBoundNode())); *(uint32_t *)(*(int64_t *)(*(int64_t *)(v8 + 0x140) + 0x18) + 0x10) = 0; } } return; }
