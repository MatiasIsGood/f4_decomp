// src/f4staging/f4blk_140d70000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140d70010
namespace f4m_140d70010 {
extern float DAT_142c4caf0;
extern "C" void* DAT_142c4a2a8;
extern "C" void* DAT_142c4a270;

namespace {

    struct GraphObject_140d70010;
    struct GraphHandle_140d70010;

    struct GraphObject_140d70010
    {
        virtual void Release(uint32_t flags) {}
        long refCount;
    };

    struct GraphHandle_140d70010
    {
        GraphObject_140d70010* object;

        ~GraphHandle_140d70010()
        {
            GraphObject_140d70010* held = object;
            if (held != 0 && _InterlockedDecrement(&held->refCount) == 0)
                held->Release(1);
        }
    };

    struct GraphManagerHolder_140d70010
    {
        virtual void unk00() {}
        virtual void unk08() {}
        virtual void unk10() {}
        virtual void unk18() {}
        virtual bool getGraph(GraphHandle_140d70010& handle) { return false; }
    };

    struct Actor_140d70010
    {
        uint8_t unk00[0x48];
        GraphManagerHolder_140d70010 graphManager;
    };

    struct ChangeMotionFunctor_140d70010
    {
        uint32_t unk00;
        uint8_t unk04;
    };

    struct BoneConstraintFunctor_140d70010
    {
        uint16_t unk00;
    };

    struct RagdollFunctor_140d70010
    {
        uint8_t unk00;
    };

    struct RagdollInstantData_140d70010
    {
        void* target;
        uint8_t changeMotion;
        uint8_t unlockBones;
    };

    struct BSFixedString_140d70010
    {
        void* data;
    };

    struct DefaultObjectManager_140d70010
    {
        uint8_t unk00[0x370];
        void* action;
    };

    struct ActionInputData_140d70010
    {
        float unk00;
    };

    struct ActionData_140d70010
    {
        void* vtable;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        BSFixedString_140d70010 firstString;
        BSFixedString_140d70010 secondString;
        uint32_t unk38;
        uint32_t unk3c;
        __m128i unk40;
        uint32_t unk50;
        uint32_t unk54;
        uint32_t unk58;
    };

    extern "C" void FUN_140dd4f80(GraphObject_140d70010* manager, ChangeMotionFunctor_140d70010* functor);
    extern "C" void FUN_14041d9a0(GraphObject_140d70010* manager, BoneConstraintFunctor_140d70010* functor);
    extern "C" void FUN_140d64280(GraphObject_140d70010* manager, RagdollFunctor_140d70010* functor);
    extern "C" DefaultObjectManager_140d70010* FUN_14006b2a0();
    extern "C" void FUN_141b41ca0(BSFixedString_140d70010* str);
    extern "C" void FUN_141b41e60(BSFixedString_140d70010* str);
    extern "C" void FUN_14016a990(ActionData_140d70010* action, uint32_t priority, Actor_140d70010* actor,
                       void* actionObject, void* target, ActionInputData_140d70010 data);
    extern "C" bool FUN_140f1e880(ActionData_140d70010* action);
    extern "C" void FUN_140431a60(Actor_140d70010* actor, float delta);
    extern "C" void FUN_14016a880(ActionData_140d70010* action);


} // namespace

// src: PC_PDB_2019 0x140d70010
void FUN_140d70010(Actor_140d70010* actor, const RagdollInstantData_140d70010& data)
{
    if (data.changeMotion != 0)
    {
        ChangeMotionFunctor_140d70010 motionFunctor;
        motionFunctor.unk00 = 1;
        motionFunctor.unk04 = 0;
        GraphHandle_140d70010 motionGraph;
        motionGraph.object = 0;
        if (actor->graphManager.getGraph(motionGraph))
            FUN_140dd4f80(motionGraph.object, &motionFunctor);
    }

    if (data.unlockBones != 0)
    {
        BoneConstraintFunctor_140d70010 boneFunctor;
        boneFunctor.unk00 = 0;
        GraphHandle_140d70010 boneGraph;
        boneGraph.object = 0;
        if (actor->graphManager.getGraph(boneGraph))
            FUN_14041d9a0(boneGraph.object, &boneFunctor);
    }

    DefaultObjectManager_140d70010* defaults = FUN_14006b2a0();
    ActionInputData_140d70010 inputData;
    inputData.unk00 = 0.0f;
    ActionData_140d70010 action;
    ActionInputData_140d70010* pInput = &inputData;
    FUN_14016a990(&action, 2, actor, defaults->action, data.target, *pInput);
    FUN_141b41ca0(&action.firstString);
    FUN_141b41ca0(&action.secondString);
    action.unk40 = _mm_castps_si128(_mm_setzero_ps());
    action.vtable = &DAT_142c4a2a8;
    action.unk38 = 0;
    action.unk50 = 0;
    action.unk58 = 0;
    if (FUN_140f1e880(&action))
    {
        FUN_140431a60(actor, DAT_142c4caf0);
    }
    else
    {
        RagdollFunctor_140d70010 ragdollFunctor;
        ragdollFunctor.unk00 = 0;
        GraphHandle_140d70010 ragdollGraph;
        ragdollGraph.object = 0;
        if (actor->graphManager.getGraph(ragdollGraph))
            FUN_140d64280(ragdollGraph.object, &ragdollFunctor);
    }
    action.vtable = &DAT_142c4a270;
    FUN_141b41e60(&action.secondString);
    FUN_141b41e60(&action.firstString);
    FUN_14016a880(&action);
}
}   // namespace f4m_140d70010
