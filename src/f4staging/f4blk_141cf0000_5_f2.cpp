// src/f4staging/f4blk_141cf0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>

// @f4 0x141cf5950
namespace f4m_141cf5950 {
struct Controller;
struct Node;
struct Child;
struct Track;
struct Target;

struct NodeVtable { void* base[58]; void (*Attach)(Node*,Child*,bool); };
struct Node { NodeVtable* methods; };
struct TargetVtable { void* base[4]; Node* (*GetNode)(Target*); };
struct Target { TargetVtable* methods; };
struct ControllerVtable { void* base[46]; float (*ScaledTime)(Controller*,float); };
struct TrackVtable { void* base[45]; bool (*Sample)(Track*,float,void*,bool*); };
struct Track { TrackVtable* methods; };
struct ChildVtable {
    void* base[42]; void (*SetProperty)(Child*,void*); void* update[2]; void (*SetHidden)(Child*,bool);
};
struct Color { float r,g,b; };
struct Appearance { Color color; float alpha;
 void Assign(const Appearance& other) { float opacity=other.alpha; color=other.color; float* pAlpha=&alpha; *pAlpha=opacity; }
 void CopyFrom(const Appearance& other) { float opacity=other.alpha; color=other.color; alpha=opacity; } };
struct Child { ChildVtable* methods; void* properties[35]; Appearance tint; };
struct Sequence { void* data; void* channel; void* settings[4]; Appearance tint; };
struct Pending { virtual ~Pending(); void Release() { if(!_InterlockedDecrement(&references)) delete this; } void* header[3]; Sequence sequence; void* state[11]; unsigned kind; volatile long references; bool ready; };
struct Template { void* properties[38]; void* property; void* material; };
struct Flags { unsigned short bits; bool active() const { return (bits >> 3) & 1; } bool reset() const { return (bits >> 5) & 1; } bool scaled() const { return (bits >> 6) & 1; } bool dirty() const { return (bits >> 7) & 1; } };
struct Controller {
    ControllerVtable* methods; void* owner; Flags flags; float frequency,phase,start,stop,previous; float lastTime, delta,time;
    Target* target; void* next; void* children[11]; Child* child; void* parent;
    Sequence sequence; void* tracks[7]; Track* visibleTrack; Track* alternateTrack;
    void* animation[8]; void* state[2]; float weight,ratio; unsigned short mode;
    bool animated,changed; Pending* pending; bool visible,alternate;
};
extern const float DAT_142e1cc08;
extern __declspec(thread) int DAT_146a8c9c0;
extern void FUN_141cf62e0(Controller*,float);
extern void FUN_141cf63a0(Controller*,float);
extern void FUN_141cf6510(Controller*);
extern void FUN_141cf7040(Pending*,Child**);
extern void FUN_141cda9f0(Sequence*,Sequence*);
extern Template* FUN_141cf64c0(Controller*);
extern void FUN_1427bc4c0(void*);
extern void FUN_140196590(Child*,void*);
extern void (*DAT_14609bd40)(Child*,Node*);
extern void FUN_141cf7200(void*,Child**);
extern void FUN_141cdb2d0(void*,Sequence*);
extern void FUN_141bc3540(Child*,void*,unsigned);

struct AllocationContext { int previous; void Enter(int context) { previous=DAT_146a8c9c0; DAT_146a8c9c0=context; } void Leave() { DAT_146a8c9c0=previous; } };
void FUN_141cf5950(Controller* controller,const float* clock) {
    AllocationContext context;
    context.Enter(92);
    {
    if(controller->flags.reset()) controller->time=DAT_142e1cc08;
    Target* target=controller->target;
    Node* node=0;
    if(target) node=target->methods->GetNode(target);
    float time=*clock;
    if(!controller->flags.active() || (time==controller->lastTime && !controller->flags.dirty())) goto done;
    if(controller->flags.scaled()) {
        float scaled=controller->methods->ScaledTime(controller,time);
        if(scaled==controller->time && !controller->flags.dirty()) goto done;
        controller->time=scaled;
    }
    controller->flags.bits &= 0xff7f;
    if(!node) goto done;
    bool visible=false,alternate=false,sample=false;
    Track* track=controller->visibleTrack;
    if(track && track->methods->Sample(track,controller->time,0,&sample)) visible=sample;
    track=controller->alternateTrack;
    if(track && track->methods->Sample(track,controller->time,0,&sample)) alternate=sample;
    Child*& child=controller->child;
    if(!child && !controller->pending) {
        FUN_141cf62e0(controller,controller->time);
        FUN_141cf63a0(controller,controller->time);
        FUN_141cf6510(controller);
    }
    if(controller->pending && controller->pending->ready) {
        FUN_141cf7040(controller->pending,&child);
        FUN_141cda9f0(&controller->sequence,&controller->pending->sequence);
        if(controller->pending) {
            controller->pending->Release();
            controller->pending=0;
        }
        if(controller->child) {
            Template* model=FUN_141cf64c0(controller);
            if(model) {
                if(model->material) FUN_1427bc4c0(model->material);
                FUN_140196590(child,model->material);
                child->methods->SetProperty(child,model->property);
            }
            if(DAT_14609bd40) DAT_14609bd40(child,node);
            else node->methods->Attach(node,child,true);
            Child* current=child;
            FUN_141cf7200(controller->children,&current);
        }
    }
    if(child) {
        child->methods->SetHidden(child,!visible);
        if(visible) {
            if(controller->visible!=visible || controller->alternate!=alternate) {
                FUN_141cf63a0(controller,controller->time);
                controller->changed=true;
                FUN_141cdb2d0(controller->state,&controller->sequence);
                FUN_141bc3540(child,controller->sequence.channel,0);
                child->tint.CopyFrom(controller->sequence.tint);
                Child* current=child;
                FUN_141cf7200(controller->children,&current);
            } else if(controller->animated) {
                float last=controller->weight;
                FUN_141cf63a0(controller,controller->time);
                if(last!=0) {
                    Child* activeChild=child;
                    controller->ratio=controller->weight/last;
                    controller->changed=false;
                    controller->sequence.tint.Assign(activeChild->tint);
                    FUN_141cdb2d0(controller->state,&controller->sequence);
                    child->tint.CopyFrom(controller->sequence.tint);
                    FUN_141bc3540(child,controller->sequence.channel,0);
                }
            }
        }
    }
    controller->visible=visible;
    controller->alternate=alternate;
    }
done:
    context.Leave();
}
}   // namespace f4m_141cf5950
