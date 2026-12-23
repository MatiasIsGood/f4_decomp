// src/f4staging/f4blk_140e70000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e73f80
namespace f4m_140e73f80 {
struct Actor;
struct AIProcess;
struct SceneObject;
struct AnimationGraph;
struct AnimationData;
struct ActionQueue;
struct ActionSource;
struct FixedString
{
    const char* data;
};

struct Point
{
    float x;
    float y;
    float z;
};

struct SceneObject
{
    unsigned char objectState[0xa0];
    Point position;
    unsigned char childState[0x7c];
    SceneObject** children;
    uint16_t childCapacity;
    uint16_t childCount;

    SceneObject* GetAt(uint32_t index) const { return index < childCount ? children[index] : 0; }
    SceneObject* GetAtR(uint32_t index) const { return index >= childCount ? 0 : children[index]; }
};

struct AnimationGraph
{
    struct Operations
    {
        void (*destroy)(AnimationGraph*, unsigned int);
    };

    const Operations* operations;
    volatile long references;

    void Release()
    {
        if (!_InterlockedDecrement(&references))
            operations->destroy(this, 1);
    }
};

struct GraphHolder
{
    virtual ~GraphHolder();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual bool GetGraph(AnimationGraph** graph);
};

struct ActorOperations
{
    void* formOperations[14];
    void (*setTransition)(Actor*, uint32_t);
    void* actorOperations[82];
    void (*resetAnimation)(Actor*, uint32_t);
    void* animationOperations[42];
    void* (*getAnimationRoot)(Actor*);
    void* transitionOperations[51];
    bool (*blocksTransition)(Actor*, bool);
};

struct ActorHead
{
    const ActorOperations* operations;
    unsigned char formFields[0x40];
    GraphHolder graph;
    unsigned char actorState[0xb0];
    ActionQueue* queue;
    unsigned char transitionFields[0x20];
};

struct ActorState
{
    void* stateOperations;
    uint32_t actorStateFlags;
    uint32_t moreFlags;

    void SetKnockState(uint32_t knockState)
    {
        actorStateFlags &= 0xfe1fffff;
        actorStateFlags |= (knockState & 0xf) << 21;
    }
};

struct Actor : ActorHead, ActorState
{
    unsigned char conditionState[0x198];
    uint32_t conditionFlags;

    bool IsHighFlagSet() const { return (conditionFlags >> 31) & 1; }
};

struct TransitionRuntime
{
    unsigned char runtimeState[0x300];
    uint8_t flags;
};

struct MiddleHighProcessData
{
    unsigned char baseState[0x3e0];
    TransitionRuntime* runtime;
    unsigned char actionState[0x48];
    float knockTimer;
};

struct AIProcess
{
    void* operations;
    MiddleHighProcessData* pMiddleHigh;

    void UpdateKnockState(Actor& arActor);
};

struct CollisionObject;
struct FaceGenAnimationData
{
    unsigned char eventState[0x2db];
    uint8_t active;
};

struct Settings
{
    unsigned char settingsTable[0xb5c];
    uint32_t blockedForm;
};

extern FixedString DAT_1458d4e50;
extern const float DAT_142c4b1f0;
extern const float DAT_14372bcb8;
extern float DAT_145b5b6d0;
extern Settings* DAT_145aa4388;
extern ActionSource* DAT_145ac64f0;

void FUN_1401e4420(AnimationGraph* graph, bool* hasRagdoll);
void FUN_140dd57d0(AnimationGraph* graph, bool* constraintsUpdated);
void* FUN_140405e50(Actor* actor);
SceneObject* FUN_140ca5ac0(Actor* actor, const uint32_t* index, bool allowCached, uint32_t flags);
const char* FUN_141b41fe0(const FixedString* name);
CollisionObject* FUN_1403f6c70(Actor* actor, void* root, const char* name);
bool FUN_141d8f4a0(CollisionObject* collision, uint32_t mode);
float FUN_141b8f780(const Point* movedir);
void FUN_140d720c0(Actor* actor, float angle);
void FUN_1400886f0(ActionQueue* queue, uint32_t kind);
uint32_t* FUN_140411410(Actor* actor, uint32_t* form);
bool FUN_140da4880(Actor* actor);
void FUN_140d59f00(ActionSource* source, Actor* actor);
AnimationData* FUN_140d6fdc0(Actor* actor);
const FixedString* FUN_14055f600(AnimationData* data, uint32_t index);
void* FUN_141c93980(void* root, const FixedString* name, bool recurse, bool includeHidden);
FaceGenAnimationData* FUN_140e703c0(AIProcess* controller, Actor* actor);
void FUN_140668840(FaceGenAnimationData* event, bool active, uint32_t flags);
void FUN_140e86740(Actor* actor);

void AIProcess::UpdateKnockState(Actor& arActor)
{
    if (!pMiddleHigh)
        return;

    const uint32_t knockState = (arActor.actorStateFlags >> 21) & 0xf;
    if (!knockState)
        return;

    bool hasRagdoll = false;
    AnimationGraph* graph = 0;
    if (arActor.graph.GetGraph(&graph))
        FUN_1401e4420(graph, &hasRagdoll);
    if (graph)
        graph->Release();

    switch (knockState)
    {
    case 5:
        if (!hasRagdoll)
        {
            void* root = FUN_140405e50(&arActor);
            const uint32_t parentIndex = 0x12;
            SceneObject* parent = FUN_140ca5ac0(&arActor, &parentIndex, false, 0);
            if (parent)
            {
                SceneObject* child = parent->childCount <= 0 ? 0 : parent->children[0];
                const uint32_t targetIndex = 1;
                SceneObject* target = FUN_140ca5ac0(&arActor, &targetIndex, false, 0);
                if (target)
                {
                    const MiddleHighProcessData* current = pMiddleHigh;

                    Point movedir = {target->position.x - child->position.x,
                                   target->position.y - child->position.y,
                                   target->position.z - child->position.z};
                    TransitionRuntime* runtime = 0;
                    if (current)
                        runtime = current->runtime;
                    if (!(runtime->flags & 1))
                    {
                        const char* name = FUN_141b41fe0(&DAT_1458d4e50);
                        CollisionObject* collision = FUN_1403f6c70(&arActor, root, name);
                        if (collision && FUN_141d8f4a0(collision, 0))
                        {
                            movedir.x *= DAT_142c4b1f0;
                            movedir.y *= DAT_142c4b1f0;
                            movedir.z *= DAT_142c4b1f0;
                        }
                    }
                    arActor.SetKnockState(0);
                    if (movedir.x != 0.0f || movedir.y != 0.0f)
                        FUN_140d720c0(&arActor, FUN_141b8f780(&movedir));
                }
            }

            bool constraintsUpdated = false;
            AnimationGraph* currentGraph = 0;
            if (arActor.graph.GetGraph(&currentGraph))
                FUN_140dd57d0(currentGraph, &constraintsUpdated);
            if (currentGraph)
                currentGraph->Release();

            arActor.SetKnockState(6);
        }
        arActor.operations->setTransition(&arActor, 4);
        FUN_1400886f0(arActor.queue, 0);
        break;

    case 3:
        if ((arActor.actorStateFlags & 0x1e0000) == 0xe0000)
            break;
    case 1:
        if (!arActor.operations->blocksTransition(&arActor, true) &&
            !arActor.IsHighFlagSet())
        {
            const uint32_t blockedForm = DAT_145aa4388->blockedForm;
            uint32_t form;
            if (*FUN_140411410(&arActor, &form) != blockedForm &&
                (FUN_140da4880(&arActor) || !(pMiddleHigh->knockTimer > 0.0f)))
            {
                arActor.SetKnockState(8);
                FUN_140d59f00(DAT_145ac64f0, &arActor);
                pMiddleHigh->knockTimer = 0.0f;
                break;
            }
        }
        pMiddleHigh->knockTimer -= DAT_145b5b6d0;
        break;

    case 2:
    case 4:
        if (!hasRagdoll)
        {
            AnimationData* animation = FUN_140d6fdc0(&arActor);
            if (animation)
            {
                const FixedString* name = FUN_14055f600(animation, 0);
                if (name && FUN_141b41fe0(name))
                {
                    void* root = arActor.operations->getAnimationRoot(&arActor);
                    if (FUN_141c93980(root, name, true, true))
                        break;
                }
            }
        }

        arActor.operations->resetAnimation(&arActor, 0);
        pMiddleHigh->knockTimer = DAT_14372bcb8;
        arActor.SetKnockState(knockState == 4 ? 3 : 1);


        FaceGenAnimationData* event = FUN_140e703c0(this, &arActor);
        if (event && !event->active)
            FUN_140668840(event, true, 0);
        FUN_140e86740(&arActor);
        break;
    }
}
}   // namespace f4m_140e73f80
