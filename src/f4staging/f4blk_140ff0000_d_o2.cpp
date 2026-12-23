// src/f4staging/f4blk_140ff0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140ffd0b0
namespace f4m_140ffd0b0 {
struct StageEntry {
    int32_t state;
    uint8_t unk04[0xb4];
};

struct ActorData {
    uint8_t unk00[0xd0];
    uint8_t position[0xc];
};

class SceneAction {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual bool IsInRange(const void* position, float tolerance);

    void FUN_140ffd850();
    void FUN_140ffd0b0(ActorData** actor);

    uint8_t unk08[0x24];
    bool active;
    uint8_t unk2d[0xe8 - 0x2d];
    StageEntry* stages;
    uint8_t unkf0[0x108 - 0xf0];
    int32_t currentStage;
};

// Advances when the current stage is waiting and the actor is in range.
void SceneAction::FUN_140ffd0b0(ActorData** actor) {
    if (active) {
        int32_t stage = currentStage;
        if (stage >= 0 && stages[static_cast<uint32_t>(stage)].state == 2 && IsInRange((*actor)->position, 0.0f)) {
            FUN_140ffd850();
        }
    }
}
}   // namespace f4m_140ffd0b0

// @f4 0x140ffd120
namespace f4m_140ffd120 {
extern "C" void* DAT_145ad7328;
extern "C" bool FUN_140ffed10(void* self, void* a, void* b);
extern "C" void FUN_140ffd7b0(void* self, int index);

struct Cls_140ffd120 {
    uint8_t unk00[0x2c];
    uint8_t unk2c;
    uint8_t unk2d[0xbb];
    void* unkE8;
    uint8_t unkF0[0x18];
    int unk108;
};

extern "C" void FUN_140ffd120(Cls_140ffd120* self, void** arg)
{
    if (self->unk2c != 0) {
        int idx = self->unk108;
        if (idx >= 0) {
            uint64_t off = static_cast<uint64_t>(static_cast<uint32_t>(idx)) * 0xb8;
            uint8_t* r8 = static_cast<uint8_t*>(self->unkE8) + off;
            if (*reinterpret_cast<int*>(r8) == 2) {
                void* rax = *arg;
                void* rcx = *reinterpret_cast<void**>(static_cast<uint8_t*>(rax) + 0x78);
                if (FUN_140ffed10(rcx, &DAT_145ad7328, r8 + 0xb0)) {
                    FUN_140ffd7b0(self, self->unk108 - 1);
                }
            }
        }
    }
}
}   // namespace f4m_140ffd120

// @f4 0x140ffd190
namespace f4m_140ffd190 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0xe8];
    unsigned char me8; // +0xe8
    int8_t pade9[0xf];
    int mf8; // +0xf8
    uint8_t padfc[0x4];
    unsigned char m100; // +0x100
    uint8_t pad101[0x7];
    int m108; // +0x108
    __forceinline Object(const Object& rhs_) { me8 = rhs_.me8; mf8 = rhs_.mf8; m100 = rhs_.m100; m108 = rhs_.m108; memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(pade9, rhs_.pade9, sizeof(pade9)); memcpy(padfc, rhs_.padfc, sizeof(padfc)); memcpy(pad101, rhs_.pad101, sizeof(pad101)); }
    Object() {}
};

struct Object2
{
    void* __restrict m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x9f];
    void* ma8; // +0xa8
    int mb0; // +0xb0
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned int m10; // +0x10
    int m14; // +0x14
};

struct StackObj70
{
    void* m0; // +0x0
};


void* FUN_14000ab60(void*, void*);
void* FUN_1408c9cb0(void*, void*);
void* FUN_140d09aa0(void*, void*, int);
void* FUN_140d09c70(void*, int);
void* FUN_140d09eb0(void*, void*, int, int, int);
void* FUN_140d0a110(void*, int);
void* FUN_140e8f060(void*, void*);
void* FUN_140ffbf50(void*, void*);

static __forceinline void Help_1(Object6*& apArg2, int& value22, int& value19, int& value23, int& value20)
{
    FUN_140d0a110(apArg2, apArg2->m14 + 4);
    value22 = value19;
    value23 = value20;
}

void* FUN_140ffd190(Object* apArg1, Object6* apArg2)
{
    __declspec(align(16)) StackObj70 tmp;
    
    FUN_140ffbf50(apArg1, apArg2);
    int value2;
    if (&apArg1->me8 != 0)
    {
        value2 = apArg1->mf8;
    }
    else
    {
        value2 = 0;
    }
    FUN_140d09c70(apArg2, value2);
    if (value2 != 0)
    {
        int tmp2;
        unsigned __int64 cur;
        cur = (unsigned int)value2;
        
        
        
        Object4* value13;
        __int64 cur2 = 0;
        do
        {
            Object2* sub = (Object2*)&apArg1->me8;
            auto t3 = (uint8_t*)sub->m0;
            Object3* value7 = (Object3*)(t3 + cur2);
            FUN_140d09eb0(apArg2, (uint8_t*)sub->m0 + cur2, 4, 4, 0);
            FUN_1408c9cb0(apArg2, &value7->m8);
            auto t2 = value7->ma8;
            FUN_140d09aa0(apArg2, t2, 0);
            tmp2 = value7->mb0;
            tmp.m0 = 0;
            FUN_14000ab60(&tmp2, &tmp);
            value13 = (Object4*)tmp.m0;
            FUN_140d09aa0(apArg2, tmp.m0, 0);
            if (value13 != 0)
            {
                __declspec(align(16)) Object5* sub2 = (Object5*)&value13->m20;
                long result8 = _InterlockedExchangeAdd((long*)&sub2->m8, -1);
                if ((0x3ff & (result8 - 1)) == 0)
                {
                    sub2->vf1();
                }
            }
            cur2 = cur2 + 0xb8;
            cur = cur - 1;
        } while ((cur) != 0);
    }
    FUN_140e8f060(&apArg1->m100, apArg2);
    auto t1 = apArg2->m14;
    int value22 = t1 + 4;
    int value23 = apArg1->m108;
    if (((unsigned int)(apArg2->m14 + 4)) > apArg2->m10)
    {
        int value19;
        value19 = apArg2->m14 + 4;
        int value20 = apArg1->m108;
        Help_1(apArg2, value22, value19, value23, value20);
    }
    void* __restrict value24 = apArg2->m8;
    (*(int*)((uint8_t*)apArg2->m8 + ((unsigned int)apArg2->m14))) = value23;
    apArg2->m14 = value22;
    return value24;
}
}   // namespace f4m_140ffd190

// @f4 0x140ffd2f0
namespace f4m_140ffd2f0 {
struct NiObject;

struct Object
{
    uint8_t pad0[0xe8];
    void* me8;
    uint8_t padf0[0x10];
    unsigned char m100;
    uint8_t pad101[0x7];
    unsigned char m108;
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x9f];
    void* ma8;
    unsigned char mb0;
};

void FUN_140009f10(void*, void*);
void* FUN_140152c90(int);
void FUN_1408c9d80(void*, void*);
bool FUN_140d06bc0(void*, void*);
uint32_t FUN_140d06dc0(void*);
void FUN_140d06e20(void*, void*, uint32_t, uint32_t);
void FUN_140e8f110(NiObject*, void*);
void FUN_140ffc010(void*, void*);
bool FUN_1410012b0(void*, uint32_t);

void FUN_140ffd2f0(Object* apThis, void* buffer)
{
    FUN_140ffc010(apThis, buffer);
    uint32_t count = FUN_140d06dc0(buffer);
    FUN_1410012b0(&apThis->me8, count);
    if (count != 0)
    {
        uint64_t index = 0;
        uint64_t remaining = count;
        do
        {
            Object2* entry = (Object2*)((uint8_t*)(&apThis->me8)[0] + index);
            FUN_140d06e20(buffer, entry, 4, 4);
            FUN_1408c9d80(buffer, &entry->m8);
            uint32_t formID = 0;
            FUN_140d06bc0(buffer, &formID);
            (&entry->ma8)[0] = FUN_140152c90(formID);
            FUN_140009f10(buffer, &entry->mb0);
            index += 0xb8;
            --remaining;
        } while (remaining != 0);
    }
    FUN_140e8f110((NiObject*)&apThis->m100, buffer);
    FUN_140d06e20(buffer, &apThis->m108, 4, 4);
}
}   // namespace f4m_140ffd2f0

// @f4 0x140ffd3f0
namespace f4m_140ffd3f0 {
struct WorkQueue;
struct WorkContext;
struct WorkRange
{
    WorkContext* context;
    uint32_t index;
};

struct WorkResult;
typedef void (*WorkCallback)(WorkRange* range, WorkResult* result);

struct WorkRequest
{
    WorkRange range;
    WorkCallback callback;
};

struct WorkContext
{
    unsigned char schedulerState[0x10];
    WorkQueue* queue;

    void FUN_140ffd3f0();
};

extern uint32_t DAT_145ad7398;
extern uint32_t DAT_145ad739c;
extern uint32_t DAT_145ad73a0;

WorkRange* FUN_1409b3be0(WorkRange* range, WorkContext* context);
void FUN_14087a350(WorkQueue* queue, uint32_t category, WorkRequest* request);
void FUN_140ffe590(WorkRange* range, WorkResult* result);
void FUN_140ffe4a0(WorkRange* range, WorkResult* result);
void FUN_140ffe510(WorkRange* range, WorkResult* result);

inline void SubmitWork(WorkContext* context, const uint32_t& category, WorkCallback callback)
{
    WorkRequest request;
    FUN_1409b3be0(&request.range, context);
    request.callback = callback;
    FUN_14087a350(context->queue, category, &request);
}

void WorkContext::FUN_140ffd3f0()
{
    if (queue)
    {
        SubmitWork(this, DAT_145ad7398, FUN_140ffe590);
        SubmitWork(this, DAT_145ad739c, FUN_140ffe4a0);
        SubmitWork(this, DAT_145ad73a0, FUN_140ffe510);
    }
}
}   // namespace f4m_140ffd3f0

// @f4 0x140ffd4a0
namespace f4m_140ffd4a0 {
uint32_t FUN_14108a550(const char* name);

extern uint32_t DAT_145a5cce0;
extern uint32_t DAT_145a5cce4;

// Returns the type id of the combat area hold-position behaviour, looked up by name on first use.
uint32_t FUN_140ffd4a0()
{
    if (!(DAT_145a5cce4 & 1)) {
        DAT_145a5cce4 |= 1;
        DAT_145a5cce0 = FUN_14108a550("CombatAreaHoldPosition");
    }
    return DAT_145a5cce0;
}
}   // namespace f4m_140ffd4a0

// @f4 0x140ffd7b0
namespace f4m_140ffd7b0 {
struct TESForm;

namespace CombatMathUtilities
{
class GenericShape // src: PDB 1.10.155
{
    unsigned char pBuffer[160];
};
}

struct BSPointerHandle // src: PDB 1.10.155
{
    int iBits;
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        iBits = other.iBits;
        return *this;
    }
};

struct CombatAreaShape // src: PDB 1.10.155
{
    char pad00[0x2c];
    bool bEnabled;
    char pad2d[0xa3];
    TESForm* pSpace;
    BSPointerHandle hRef;
    char padDC[0xc];

protected:
    void SetShape(const CombatMathUtilities::GenericShape& shape); // src: PC_PDB_2019
};

struct HoldArea // src: PDB 1.10.155
{
    int areaType;
    char pad04[4];
    CombatMathUtilities::GenericShape shape;
    TESForm* pSpace;
    BSPointerHandle hRef;
    char padB4[4];
};

struct AITimer // src: PDB 1.10.155
{
    float fStartTime;
    float fTargetTime;
};

class CombatAreaHoldPosition : public CombatAreaShape // src: PDB 1.10.155
{
public:
    void SetActiveArea(int aiAreaIndex); // src: PC_PDB_2019 0x140ffd7b0

private:
    HoldArea* holdAreas;
    char padF0[0x10];
    AITimer invalidateAreaTimer;
    int iActiveAreaIndex;
};

void CombatAreaHoldPosition::SetActiveArea(int aiAreaIndex) // src: PC_PDB_2019 0x140ffd7b0
{
    if (aiAreaIndex < 0)
    {
        bEnabled = false;
        return;
    }
    if (iActiveAreaIndex == aiAreaIndex)
        return;

    unsigned int index = static_cast<unsigned int>(aiAreaIndex);
    hRef = holdAreas[index].hRef;
    pSpace = holdAreas[index].pSpace;
    SetShape(holdAreas[index].shape);
    iActiveAreaIndex = aiAreaIndex;
    invalidateAreaTimer.fStartTime = -3.4028234663852886e+38f;
    invalidateAreaTimer.fTargetTime = -3.4028234663852886e+38f;
}
}   // namespace f4m_140ffd7b0

// @f4 0x140ffde40
namespace f4m_140ffde40 {
struct Node_140ffde40
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_140ffde40* a_node, Node_140ffde40* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_140ffde40
{
    Node_140ffde40* node;
};

uint32_t FUN_140ffde40(NodeRef_140ffde40* a_this, Node_140ffde40* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_140ffde40

// @f4 0x140ffdeb0
namespace f4m_140ffdeb0 {
struct Node_140ffdeb0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_140ffdeb0* a_node, Node_140ffdeb0* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_140ffdeb0
{
    Node_140ffdeb0* node;
};

uint32_t FUN_140ffdeb0(NodeRef_140ffdeb0* a_this, Node_140ffdeb0* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_140ffdeb0

// @f4 0x140ffdf20
namespace f4m_140ffdf20 {
struct Node_140ffdf20 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn_140ffdf20)(Node_140ffdf20*, Node_140ffdf20*);
extern PredFn_140ffdf20** DAT_145a5cf50;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int FUN_140ffdf20(Node_140ffdf20** a, Node_140ffdf20* b) {
    if ((b->flags & 0x80) != 0) {
        Node_140ffdf20* n = *a;
        if (DAT_145a5cf50[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_140ffdf20

// @f4 0x140ffdf90
namespace f4m_140ffdf90 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ffdf90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ffdf90
