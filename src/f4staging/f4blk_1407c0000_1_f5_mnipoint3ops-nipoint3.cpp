// src/f4staging/f4blk_1407c0000_1_f5_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"

// @f4 0x1407c1800
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1407c1800 {
// src: PC_PDB_2019 0x1407c1800
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class BSFixedString;
struct NiPoint4 {
    float x, y, z, w;
    void Set(float a, float b, float c, float d) { x=a; y=b; z=c; w=d; }
    const NiPoint4& operator=(const NiPoint4& v) {
        Set(v.x,v.y,v.z,v.w);
        return *this;
    }
};
struct NiMatrix3 { NiPoint4 m_pEntry[3]; };
class TESObjectCELL { public:
    uint8_t pad_00[0x48];
    void* extra;
    bool GetMaxHeightAtPoint(const NiPoint3& pt, float& outHeight) const;
};
class TESWorldSpace { public:
    uint8_t pad_00[0x88];
    uint8_t flags;
    uint8_t pad_89[0x1c0 - 0x89];
    float offX, offY, offZ;
};

class BGSTerrainNode { public:
    uint8_t pad_00[0x40];
    uint32_t uiNodeState;
    enum NodeState { NEEDS_UPDATE = 4096, INTERSECTS_LOADED_RANGE = 16384 };
    bool QState(NodeState bit) const { return (uiNodeState & bit) != 0; }
    void LeaveMapMode();
    void Update(const NiPoint3& pos, TESObjectCELL* cell, uint32_t mode);
    void CheckIntersectsLoadedRange();
};

struct NodeArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    BGSTerrainNode** begin() { return (BGSTerrainNode**)alloc.data; }
    void Clear(bool freeMemory) { if (alloc.data) { if (freeMemory) alloc.Deallocate(); base.size = 0; } }
};

struct TES {
    uint8_t pad_00[0x58];
    TESObjectCELL* interiorCell;
    void GetLoadedAreaRect(struct tagRECT& rect, float f);
    TESWorldSpace* GetWorldSpace() const;
    void InitDistantTextureBlending();
};

struct PlayerCamera { bool FUN_14124e7f0(uint32_t id) const; };
struct PlayerCharacter { uint8_t pad_00[0xb8]; TESObjectCELL* parentCell; };
struct UI { bool GetMenuOpen(const BSFixedString& name); };
struct BGSTerrainUpdateManager { void ProcessUpdates(); };
class NiUpdateData { public: float fTime; struct NiCamera* pCamera; uint32_t Flags, RenderObjects, FadeNodeDepth; };
struct DbObj { virtual void s0(); virtual void s1(); virtual void fn(); };

class NiAVObject { public:
    void Update(NiUpdateData&);
    uint8_t pad_00[0x30];
    NiMatrix3 rotation;
    NiPoint3 pos;
};
struct CamHolder { uint8_t pad_00[0x28]; NiAVObject* data; };
class BSDistantObjectInstanceRenderer { public:
    static BSDistantObjectInstanceRenderer& QInstance();
    uint8_t pad_00[0x34];
    NiPoint3 WorldOffset;
    NiMatrix3 WorldRotate;
};

extern NiMatrix3 DAT_143848810;
extern float DAT_142c9bdc0;
extern float DAT_143749888;
extern uint8_t DAT_14609a008;
extern uint8_t DAT_145a54482;
extern uint8_t DAT_145a54483;
extern uint8_t DAT_145a54484;
extern uint8_t DAT_1437497f1;
extern uint8_t DAT_143749840;
extern UI* DAT_1458d0898;
extern PlayerCamera* DAT_1458ceb28;
extern PlayerCharacter* DAT_145aa4388;
extern TES* DAT_145aa4288;
extern BSSpinLock DAT_145a54520;
extern CamHolder* DAT_145a544c8;
extern BGSTerrainUpdateManager* DAT_145a54490;
extern DbObj* DAT_145a40070;
extern DbObj* DAT_145a1cc18;
extern DbObj* DAT_145a077c8;

class BGSTerrainManager;
extern BGSTerrainManager* DAT_145a54488;

const BSFixedString& FUN_14204b9d0();
void FUN_1407b9ab0(bool);
void FUN_1407a8100(bool);
void FUN_1407c26d0();
void FUN_1407c2690();
void FUN_1407c7070();
void FUN_14009b830(void* extra, NiPoint3* out);
void FUN_1407b9cd0();
void FUN_1407b0cf0(TESWorldSpace* ws);
void FUN_1427d6ef0(tagRECT* rect);



extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ScopedValue {
    ScopedValue() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x51; }
    ~ScopedValue() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class BGSTerrainManager { public:
    enum UPDATE_TYPE : int { NONE, PARTIAL, FULL, CELL_GRID_SHIFT };
    bool bMapMode;
    uint8_t pad_01[7];
    TESWorldSpace* pWorld;
    BGSTerrainNode* pRootNode;
    uint8_t pad_18[0x3c - 0x18];
    bool bInitialUpdateDone;
    bool bHasLOD;
    uint8_t pad_3e[2];
    uint8_t pad_40[0x20];
    bool bStaticDataLoaded;
    uint8_t pad_61[7];
    NodeArray UpdateNodes;
    uint32_t uiNextUpdateNode;
    uint8_t pad_84[4];
    NodeArray ImmediateUpdates;
    BSSpinLock ImmediateUpdateLock;
    uint8_t pad_a8[0xd0 - 0xa8];
    uint32_t uiNodeCount;
    uint32_t LoadedRectUpdateDelay;
    NiPoint3 InteriorAdjustedOffset;
    uint8_t pad_e4[0x100 - 0xe4];

    NiPoint3 GetActiveOffset() {
        NiPoint3 result;
        TES* const& tes = DAT_145aa4288;
        if (tes->interiorCell) FUN_14009b830(tes->interiorCell->extra, &result);
        else { TESWorldSpace* ws = tes->GetWorldSpace(); result = -NiPoint3(ws->offX,ws->offY,ws->offZ); }
        return result;
    }
    void UpdateNodeFade();
    void UnloadAll(bool a, bool b);
    private:
    void SetupActiveCullState();
    void RunUpdate(BGSTerrainNode* node, const NiPoint3& pos, TESObjectCELL* cell, bool flag);
public:
    void Update(const NiPoint3& aViewPos, const UPDATE_TYPE& aeUpdateType, bool abExteriorPreload);
};

void BGSTerrainManager::Update(const NiPoint3& aViewPos, const UPDATE_TYPE& aeUpdateType, bool abExteriorPreload)
{
    ScopedValue sv;
    if (bMapMode) {
        UI* const ui = DAT_1458d0898;
        if (!ui->GetMenuOpen(FUN_14204b9d0())) {
            if (bHasLOD) {
                bMapMode = false;
                DAT_14609a008 = 0;
                pRootNode->LeaveMapMode();
            }
            FUN_1407b9ab0(false);
            FUN_1407a8100(false);
        }
        return;
    }
    if (!bHasLOD || (pWorld->flags & 0x40)) {
        if (DAT_145a54488 == this) {
            FUN_1407c26d0();
            return;
        }
    }
    if (DAT_145a54484)
        return;

    float fmaxHeight;
    FUN_1407c7070();
    DAT_145a54483 = 0;
    if (!DAT_145aa4288->interiorCell) {
        if (!DAT_1458ceb28->FUN_14124e7f0(3)) {
            TESObjectCELL* pcell = DAT_145aa4388->parentCell;
            if (pcell) {
                fmaxHeight = DAT_142c9bdc0;
                if (pcell->GetMaxHeightAtPoint(aViewPos, fmaxHeight)) {
                    DAT_145a54483 = (DAT_143749888 + fmaxHeight < aViewPos.z) ? 1 : DAT_145a54483;
                }
            }
        }
    }

    DAT_145a54520.Lock();
    NiPoint3 viewPos(aViewPos.x, aViewPos.y, aViewPos.z);
    const NiPoint3& offset = DAT_145aa4288->interiorCell && !abExteriorPreload ? static_cast<const NiPoint3&>(NiPoint3(InteriorAdjustedOffset.x, InteriorAdjustedOffset.y, InteriorAdjustedOffset.z)) : static_cast<const NiPoint3&>(GetActiveOffset());
    const NiPoint3* off = &offset;
    float ox = off->x, oy = off->y, oz = off->z;
    viewPos.x -= ox;
    viewPos.y -= oy;
    viewPos.z -= oz;
    if (!DAT_145aa4288->interiorCell) {
        NiAVObject* cam = DAT_145a544c8->data;
        NiPoint3 current(cam->pos.x, cam->pos.y, cam->pos.z);
        if (current.x != ox || current.y != oy || current.z != oz) {
            cam->pos = NiPoint3(ox,oy,oz);
            cam = DAT_145a544c8->data;
            cam->rotation = DAT_143848810;
            BSDistantObjectInstanceRenderer& r = BSDistantObjectInstanceRenderer::QInstance();
            r.WorldOffset.x = ox;
            r.WorldOffset.y = oy;
            r.WorldOffset.z = oz;
            r.WorldRotate = DAT_143848810;
            NiUpdateData upd;
            upd.fTime = 0.0f;
            upd.pCamera = 0;
            upd.Flags = upd.RenderObjects = 0;
            upd.FadeNodeDepth = 0;
            DAT_145a544c8->data->Update(upd);
        }
    }

    bool isType2 = aeUpdateType == FULL;
    bool isType3 = aeUpdateType == CELL_GRID_SHIFT;
    UpdateNodeFade();
    if (DAT_1437497f1 && DAT_143749840) {
        BGSTerrainManager* prev = DAT_145a54488;
        if (prev && prev != this) {
            prev->UnloadAll(true, false);
            prev->bStaticDataLoaded = false;
        }
        DAT_145a54488 = this;
        if (!bStaticDataLoaded) {
            FUN_1407b9cd0();
            FUN_1407b0cf0(pWorld);
            bStaticDataLoaded = true;
        }
        if (isType2)
            LoadedRectUpdateDelay = 0;
        if (LoadedRectUpdateDelay == 0) {
            tagRECT kloadedrect;
            DAT_145aa4288->GetLoadedAreaRect(kloadedrect, 0.0f);
            FUN_1427d6ef0(&kloadedrect);
        } else {
            LoadedRectUpdateDelay--;
        }
        if (pRootNode) {
            TESObjectCELL* playerCell = DAT_145aa4388->parentCell;
            if (isType2 || !bInitialUpdateDone) {
                FUN_1407c2690();
                BGSTerrainNode* root = pRootNode;
                root->Update(viewPos, playerCell, 0xa7);
                DAT_145a40070->fn();
                DAT_145a1cc18->fn();
                DAT_145a077c8->fn();
                SetupActiveCullState();
                root->uiNodeState &= 0xffffefff;
                if (!bInitialUpdateDone)
                    bInitialUpdateDone = true;
            } else if (isType3) {
                if (!DAT_145a54482) {
                    pRootNode->Update(viewPos, playerCell, 0xe2);
                    DAT_145aa4288->InitDistantTextureBlending();
                }
            } else {
                BGSTerrainNode* node = UpdateNodes.begin()[uiNextUpdateNode];
                node->CheckIntersectsLoadedRange();
                RunUpdate(node, viewPos, playerCell, (node->uiNodeState >> 14) & 1);
                uiNextUpdateNode++;
                if (uiNextUpdateNode >= UpdateNodes.base.size)
                    uiNextUpdateNode = 0;
                {
                    ImmediateUpdateLock.Lock();
                    for (uint32_t i = 0; i < ImmediateUpdates.base.size; i++) {
                        BGSTerrainNode* n = ImmediateUpdates.begin()[i];
                        if (n->QState(BGSTerrainNode::NEEDS_UPDATE)) {
                            n->Update(viewPos, playerCell, 0x87);
                            DAT_145a40070->fn();
                            DAT_145a1cc18->fn();
                            DAT_145a077c8->fn();
                            SetupActiveCullState();
                            n->uiNodeState &= 0xffffefff;
                        }
                    }
                    ImmediateUpdates.Clear(ImmediateUpdates.base.size > 8);
                    ImmediateUpdateLock.Unlock();
                }

            }
        }
    }
    if (!isType3)
        DAT_145a54490->ProcessUpdates();
    DAT_145a54520.Unlock();
}
}   // namespace f4m_1407c1800
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
