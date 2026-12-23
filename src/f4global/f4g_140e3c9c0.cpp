#include "f4_common.h"

class AIProcess;
class Actor;
class ModelLoader;
class TESObjectREFR;
class TaskQueueInterface;
class AIProcess {
public:
    bool QUpdateEditorDeadActorModel() const;
    void Update3dModel(::Actor * apActor, bool abQueueUpdate);
private:
    void DoUpdate3dModel(::Actor *, unsigned short);
public:
    void ClearAll3DUpdateFlags();
    unsigned short GetAll3DUpdateFlags() const;
};
class ModelLoader {
public:
    bool IsReferenceQueued(::TESObjectREFR const *) const;
};
class TaskQueueInterface {
public:
    void QueueActorUpdateModel(::Actor &, unsigned short);
};

extern uint8_t * DAT_1458cee90;
extern int64_t DAT_145aa4278;
extern uint8_t * DAT_145ac64f0;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140e3c9c0
void AIProcess::Update3dModel(::Actor * apActor, bool abQueueUpdate)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apActor;
    bool v2;
    uint16_t v3;

    v3 = ((::AIProcess *)(self))->GetAll3DUpdateFlags();
    v2 = ((::AIProcess *)(self))->QUpdateEditorDeadActorModel();
    if (!v2) {
        if (*(int64_t *)(self + 0x10) == 0) {
            return;
        }
        if (v3 == 0) {
            return;
        }
    }
    v2 = ((::ModelLoader *)(DAT_1458cee90))->IsReferenceQueued((::TESObjectREFR const *)((uint8_t *)a1));
    if ((v2) && (*(char *)(DAT_145aa4278 + 0x1d0) == '\0')) {
        return;
    }
    MemoryContextScope ctx0(0x65);
    if (!(((!abQueueUpdate) || (v2 = ((::AIProcess *)(self))->QUpdateEditorDeadActorModel(), v2)) || ((v3 & 0xc) != 0))) {
        ((::TaskQueueInterface *)(DAT_145ac64f0))->QueueActorUpdateModel(*(::Actor *)(a1), v3);
        ((::AIProcess *)(self))->ClearAll3DUpdateFlags();
    }
    else {
        ((::AIProcess *)(self))->DoUpdate3dModel((::Actor *)(a1), v3);
    }
    return;
}
