// src/f4staging/f4blk_140520000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1405266c0
namespace f4m_1405266c0 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class ConsoleLog;
class Script;
class AIProcess;
class Actor;
class BSFaceGenNiNode {
public:
  char nodeData[0x17c];
  unsigned short flags;
};
class BSFaceGenAnimationData {
public:
  char animationState[0xf0];
  float morphs[54];
};
struct FaceMethods {
  void *baseMethods[0x82];
  BSFaceGenNiNode *(*GetFaceNode)(Actor *);
};
class TESObjectREFR {
public:
  FaceMethods *methods;
  char formData[0x12];
  unsigned char formType;
};
class Actor : public TESObjectREFR {
public:
  char referenceData[0xe0 - 0x20];
  void *baseObject;
  char actorData[0x300 - 0xe8];
  AIProcess *currentProcess;
  char processState[0x440 - 0x308];
  unsigned flags;
};
class QueuedFile {
public:
  virtual ~QueuedFile();
  char state[0x28];
  long refCount;
};
struct FaceSettings {
  char settings[0x34f0];
  bool modified;
};
struct ActorHandle {
  unsigned value;
};
extern FaceSettings *DAT_1458d0880;
extern ConsoleLog *DAT_1458e0ae0;
extern TESObjectREFR *DAT_145aa4388;
extern bool FUN_1404e37d0(const SCRIPT_PARAMETER *, const char *, unsigned &,
                          TESObjectREFR *, TESObjectREFR *, Script *,
                          ScriptLocals *, ...);
extern void FUN_141262e90(ConsoleLog *, const char *, ...);
extern BSFaceGenAnimationData *FUN_140e703c0(AIProcess *, Actor &);
extern void FUN_140668780(BSFaceGenAnimationData *, float);
extern void *FUN_1400030d0(unsigned __int64);
extern ActorHandle *FUN_140411410(TESObjectREFR *, ActorHandle *);
extern QueuedFile *FUN_1405358c0(void *, void *, const ActorHandle &, bool);
extern void FUN_141ca7d50(QueuedFile *);
extern void FUN_140685f80(BSFaceGenNiNode *);
extern void FUN_1406896f0(BSFaceGenNiNode *);

class Script {
public:
  static bool ModifyFaceGen(const SCRIPT_PARAMETER *, const char *,
                            TESObjectREFR *, TESObjectREFR *, Script *,
                            ScriptLocals *, float &, unsigned &);
};

// src: PC_PDB_2019 0x1405266c0
bool Script::ModifyFaceGen(const SCRIPT_PARAMETER *apParameters,
                           const char *apCompiledParams,
                           TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript,
                           ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned &auiOffset) {
  char input[512] = "";
  int type = -1, value = 0;
  if (!FUN_1404e37d0(apParameters, apCompiledParams, auiOffset, apRefObject,
                     apContainer, apScript, apScriptLocals, input, &type,
                     &value))
    return false;
  TESObjectREFR *ref = apRefObject;
  if (!ref)
    ref = DAT_145aa4388;
  Actor *actor = 0;
  if (ref->formType == 65)
    actor = static_cast<Actor *>(ref);
  if (!input[0]) {
    FUN_141262e90(DAT_1458e0ae0,
                  "Need to specify morphs, reset, coord, or swap");
  } else if (actor) {
    BSFaceGenAnimationData *animation =
        actor->currentProcess ? FUN_140e703c0(actor->currentProcess, *actor)
                              : 0;
    BSFaceGenNiNode *node = actor->methods->GetFaceNode(actor);
    void *base = actor->baseObject;
    if (animation) {
      if (!_stricmp(input, "reset")) {
        FUN_140668780(animation, 1.0f);
        DAT_1458d0880->modified = true;
      } else if (!_stricmp(input, "coord")) {
        switch (type) {
        case -1:
          node->flags &= ~0x81;
          break;
        case 0: {
          QueuedFile *file = 0;
          if (void *memory = FUN_1400030d0(0x88)) {
            ActorHandle handle;
            file = FUN_1405358c0(memory, base, *FUN_140411410(actor, &handle),
                                 (actor->flags & 32) != 0);
            if (file)
              _InterlockedIncrement(&file->refCount);
          }
          FUN_141ca7d50(file);
          if (file && !_InterlockedDecrement(&file->refCount))
            delete file;
          break;
        }
        case 1:
          node->flags |= 0x81;
          break;
        }
      } else if (!_stricmp(input, "swap")) {
        if (node) {
          switch (type) {
          case 1:
            FUN_1406896f0(node);
            break;
          case 2:
            FUN_140685f80(node);
            break;
          }
        }
      } else if (!_stricmp(input, "morphs")) {
        float weight = value * 0.01f;
        if (static_cast<unsigned>(type) < 54 && weight >= 0 && weight <= 1)
          animation->morphs[static_cast<unsigned>(type)] = weight;
      }
    }
  }
  return true;
}
}   // namespace f4m_1405266c0
