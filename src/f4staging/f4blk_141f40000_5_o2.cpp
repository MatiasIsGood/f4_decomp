// src/f4staging/f4blk_141f40000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f45030
#pragma push_macro("g_vectorfConstants")
namespace f4m_141f45030 {
#define g_vectorfConstants DAT_143828450

class hkbClientCharacterState : public hkReferencedObject {
public:
  char m_pad0[0xac];
  float m_elapsedSimulationTime;
  char m_pad1[0x10];
  hkQsTransformf m_worldFromModel;
  hkArray<hkQsTransformf> m_poseModelSpace;
  hkArray<hkQsTransformf> m_rigidAttachmentTransforms;
};

class hkbBehaviorClient : public hkReferencedObject {
public:
  hkbClientCharacterState *getCharacterStateById(hkUint64 id) const throw();
  void computeWorldSpaceTransform(hkUint64 characterId, unsigned short boneIndex, hkQsTransformf &out);
};

// src: PC_PDB_2019 0x141f45030
void hkbBehaviorClient::computeWorldSpaceTransform(hkUint64 characterId, unsigned short boneIndex, hkQsTransformf &out) {
  hkbClientCharacterState *state = getCharacterStateById(characterId);
  out.setIdentity();
  if (state && boneIndex < state->m_poseModelSpace.getSize())
    out.setMul(state->m_worldFromModel, state->m_poseModelSpace[boneIndex]);
}
}   // namespace f4m_141f45030
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f451c0
namespace f4m_141f451c0 {
struct LookupResult_141f451c0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint64_t unk40; 
    uint64_t unk48; 
    uint64_t unk50; 
    uint64_t unk58; 
    uint64_t unk60; 
    uint64_t unk68; 
    uint64_t unk70; 
    uint64_t unk78; 
    uint64_t unk80; 
    uint64_t unk88; 
    uint64_t unk90; 
    uint64_t unk98; 
    uint64_t unka0; 
    uint64_t unka8; 
    void* target; 
};

LookupResult_141f451c0* FUN_141f44c00(void* context, void* parameter, uint16_t value, void* extra);

int FUN_1416dc990(void* target, uint32_t value, int flags);

int FUN_141f451c0(void* context, void* parameter, uint16_t value, void* extra)
{
    LookupResult_141f451c0* result = FUN_141f44c00(context, parameter, value, extra);
    if (result) {
        void* target = result->target;
        uint32_t arg = value;
        return FUN_1416dc990(target, arg, 0);
    }
    return 0;
}
}   // namespace f4m_141f451c0

// @f4 0x141f45240
namespace f4m_141f45240 {
// src: PC_PDB_2019 0x141f45240 hkbBehaviorClient::aiControlCancelPath
class hkReferencedObject {
public:
  virtual void vf0();
  unsigned int m_memSizeAndRefCount;
  hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
};
class hkRemoteObjectClientSideListener {
public:
  void sendObject(hkReferencedObject* obj);
};
class hkbAiControlCancelPathCommand : public hkReferencedObject {
public:
  virtual void vf0();
  unsigned long long m_id;
  hkbAiControlCancelPathCommand(unsigned long long id) : m_id(id) {}
};
class hkbBehaviorClient {
public:
  char pad[0x10];
  hkRemoteObjectClientSideListener m_listener; // 0x10
  void aiControlCancelPath(unsigned long long id);
};
void hkbBehaviorClient::aiControlCancelPath(unsigned long long id)
{
  hkbAiControlCancelPathCommand cmd(id);
  m_listener.sendObject(&cmd);
}
}   // namespace f4m_141f45240

// @f4 0x141f45280
namespace f4m_141f45280 {
extern uint8_t DAT_14656b500[];
extern uint8_t DAT_14656b580[];
extern uint8_t DAT_14656b650[];
extern uint8_t DAT_14656b750[];
extern uint8_t DAT_14656b850[];
extern uint8_t DAT_14656b8d0[];
extern uint8_t DAT_14656b950[];
extern uint8_t DAT_14656b9d0[];
extern uint8_t DAT_14656ba50[];
extern uint8_t DAT_14656bad0[];
extern uint8_t DAT_14656bf50[];
extern uint64_t FUN_1414ff3c0(uint64_t, uint64_t);
extern void FUN_141f454a0(uint64_t, uint64_t);
extern void FUN_141f45830(uint64_t, uint64_t);
extern void FUN_141f45c10(uint64_t, uint64_t);
extern void FUN_141f45d80(uint64_t, uint64_t);
extern void FUN_141f46090(uint64_t, uint64_t);
extern void FUN_141f462c0(uint64_t, uint64_t);
extern void FUN_141f463c0(uint64_t, uint64_t);
extern void FUN_141f46f40(uint64_t, uint64_t);
extern void FUN_141f46fb0(uint64_t, uint64_t);
extern void FUN_141f47100(uint64_t, uint64_t);
extern void FUN_141f47290(uint64_t, uint64_t);

void FUN_141f45280(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  char value1;

  value1 = (char)FUN_1414ff3c0((uint64_t)(DAT_14656b750), (uint64_t)(argument3));
  if (value1 != '\0') {
    FUN_141f454a0((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)FUN_1414ff3c0((uint64_t)(DAT_14656b850), (uint64_t)(argument3));
  if (value1 != '\0') {
    FUN_141f45830((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)FUN_1414ff3c0((uint64_t)(DAT_14656b9d0), (uint64_t)(argument3));
  if (value1 != '\0') {
    FUN_141f45c10((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)FUN_1414ff3c0((uint64_t)(DAT_14656b650), (uint64_t)(argument3));
  if (value1 != '\0') {
    FUN_141f45d80((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)FUN_1414ff3c0((uint64_t)(DAT_14656b950), (uint64_t)(argument3));
  if (value1 != '\0') {
    FUN_141f46090((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)FUN_1414ff3c0((uint64_t)(DAT_14656ba50), (uint64_t)(argument3));
  if (value1 != '\0') {
    FUN_141f462c0((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)FUN_1414ff3c0((uint64_t)(DAT_14656bf50), (uint64_t)(argument3));
  if (value1 != '\0') {
    FUN_141f46f40((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)FUN_1414ff3c0((uint64_t)(DAT_14656bad0), (uint64_t)(argument3));
  if (value1 != '\0') {
    FUN_141f46fb0((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)FUN_1414ff3c0((uint64_t)(DAT_14656b580), (uint64_t)(argument3));
  if (value1 != '\0') {
    FUN_141f463c0((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)FUN_1414ff3c0((uint64_t)(DAT_14656b500), (uint64_t)(argument3));
  if (value1 != '\0') {
    FUN_141f47100((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)FUN_1414ff3c0((uint64_t)(DAT_14656b8d0), (uint64_t)(argument3));
  if (value1 != '\0') {
    FUN_141f47290((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_141f45280

// @f4 0x141f45c10
namespace f4m_141f45c10 {
class hkbCharacterSteppedInfo : public hkReferencedObject {
public:
  hkUint64 m_characterId;
  float m_deltaTime;
  hkQsTransformf m_worldFromModel;
  hkArray<hkQsTransformf> m_poseModelSpace;
  hkArray<hkQsTransformf> m_rigidAttachmentTransforms;
};

class hkbClientCharacterState : public hkReferencedObject {
public:
  char m_pad0[0xac];
  float m_elapsedSimulationTime;
  char m_pad1[0x10];
  hkQsTransformf m_worldFromModel;
  hkArray<hkQsTransformf> m_poseModelSpace;
  hkArray<hkQsTransformf> m_rigidAttachmentTransforms;
};

class hkbBehaviorClient;
class hkbBehaviorClientListener {
public:
  virtual ~hkbBehaviorClientListener();
  virtual void onCharacterAdded(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterRemoved(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterHidden(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterShown(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterActivated(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterDeactivated(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterSkinChanged(hkbBehaviorClient *, hkUint64);
  virtual void onCharacterBehaviorChanged(hkbBehaviorClient *, hkUint64, const char *, const void *);
  virtual void OnCharacterStepped(hkbBehaviorClient *, hkUint64, float);
};

extern void FUN_1416550a0(void *dst, const void *src, int n) throw();

class hkbBehaviorClient : public hkReferencedObject {
public:
  char m_pad[0x20];
  hkArray<hkbBehaviorClientListener *> m_listeners;
  hkbClientCharacterState *getCharacterStateById(hkUint64 id) const throw();
  void handleCharacterSteppedInfo(const hkbCharacterSteppedInfo &info);
};

// src: PC_PDB_2019 0x141f45c10
void hkbBehaviorClient::handleCharacterSteppedInfo(const hkbCharacterSteppedInfo &info) {
  hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
  if (state) {
    state->m_elapsedSimulationTime += info.m_deltaTime;
    state->m_worldFromModel = info.m_worldFromModel;
    state->m_poseModelSpace.setSize(info.m_poseModelSpace.getSize());
    FUN_1416550a0(state->m_poseModelSpace.begin(), info.m_poseModelSpace.begin(), info.m_poseModelSpace.getSize() * 48);
    state->m_rigidAttachmentTransforms.setSize(info.m_rigidAttachmentTransforms.getSize());
    FUN_1416550a0(state->m_rigidAttachmentTransforms.begin(), info.m_rigidAttachmentTransforms.begin(), info.m_rigidAttachmentTransforms.getSize() * 48);
    for (int i = 0; i < m_listeners.getSize(); ++i)
      m_listeners[i]->OnCharacterStepped(this, info.m_characterId, info.m_deltaTime);
  }
}
}   // namespace f4m_141f45c10
