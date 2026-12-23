// src/f4staging/f4blk_141f40000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f45200
namespace f4m_141f45200 {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject() {}

    unsigned int m_memSizeAndRefCount;
    unsigned char m_padding0C_10[0x10 - 0x0c];
};

class hkRemoteObjectClientSideListener
{
public:
    void sendObject(hkReferencedObject* obj);
};

class hkbAiControlPathToCommand : public hkReferencedObject
{
public:
    unsigned __int64 m_id;
    unsigned char m_padding18_20[8];
    hkVector4f m_goalPoint;
};

class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener
{
public:
    void aiControlPathTo(unsigned __int64 id, const hkVector4f& goalPoint);
};

// src: PC_PDB_2019 0x141f45200
void hkbBehaviorClient::aiControlPathTo(unsigned __int64 id, const hkVector4f& goalPoint)
{
    hkbAiControlPathToCommand command;
    command.m_memSizeAndRefCount = 0xffff0001;
    command.m_id = id;
    _mm_store_ps(reinterpret_cast<float*>(&command.m_goalPoint), goalPoint.m_quad);
    hkRemoteObjectClientSideListener::sendObject(&command);
}
}   // namespace f4m_141f45200

// @f4 0x141f454a0
namespace f4m_141f454a0 {
class hkaSkeleton : public hkReferencedObject {};
class hkbBehaviorGraphData : public hkReferencedObject {};

class hkbCharacterAddedInfo : public hkReferencedObject {
public:
  hkUint64 m_characterId;
  hkStringPtr m_instanceName;
  hkStringPtr m_templateName;
  hkStringPtr m_fullPathToProject;
  hkStringPtr m_localScriptsPath;
  hkStringPtr m_remoteScriptsPath;
  hkRefPtr<hkaSkeleton> m_skeleton;
  char m_pad[8];
  hkQsTransformf m_worldFromModel;
  hkArray<hkQsTransformf> m_poseModelSpace;
};

class hkbClientCharacterState : public hkReferencedObject {
public:
  hkbClientCharacterState(hkUint64 characterId);
  char m_pad0[0x60];
  hkUint64 m_characterId;
  hkStringPtr m_instanceName;
  hkStringPtr m_templateName;
  hkStringPtr m_fullPathToProject;
  hkStringPtr m_localScriptsPath;
  hkStringPtr m_remoteScriptsPath;
  char m_pad1[0x20];
  hkRefPtr<hkaSkeleton> m_skeleton;
  char m_pad2[8];
  hkQsTransformf m_worldFromModel;
  hkArray<hkQsTransformf> m_poseModelSpace;
  hkArray<hkQsTransformf> m_rigidAttachmentTransforms;
};

class hkbBehaviorClient;
class hkbBehaviorClientListener {
public:
  virtual ~hkbBehaviorClientListener();
  virtual void onCharacterAdded(hkbBehaviorClient *, hkUint64, const char *);
};

extern void FUN_1416550a0(void *dst, const void *src, int numBytes);
extern int FUN_1416ddfb0(int, const char *, const char *, int);

class hkbBehaviorClient : public hkReferencedObject {
public:
  char clientState[16];
  hkArray<hkRefPtr<hkbClientCharacterState> > m_characters;
  hkArray<hkbBehaviorClientListener *> m_listeners;
  hkbClientCharacterState *getCharacterStateById(hkUint64) const;

private:
  void handleCharacterAddedInfo(const hkbCharacterAddedInfo &info);
};

// src: PC_PDB_2019 0x141f454a0
void hkbBehaviorClient::handleCharacterAddedInfo(const hkbCharacterAddedInfo &info) {
  if (!getCharacterStateById(info.m_characterId)) {
    hkbClientCharacterState *state = new hkbClientCharacterState(info.m_characterId);
    state->m_instanceName = info.m_instanceName;
    state->m_templateName = info.m_templateName;
    state->m_fullPathToProject = info.m_fullPathToProject;
    state->m_localScriptsPath = info.m_localScriptsPath;
    state->m_remoteScriptsPath = info.m_remoteScriptsPath;
    state->m_skeleton = info.m_skeleton;
    state->m_worldFromModel = info.m_worldFromModel;
    state->m_poseModelSpace.setSize(info.m_poseModelSpace.getSize());
    FUN_1416550a0(state->m_poseModelSpace.begin(), info.m_poseModelSpace.begin(),
                     info.m_poseModelSpace.getSize() * sizeof(hkQsTransformf));
    m_characters.pushBack(state);
    for (int i = 0; i < m_listeners.getSize(); ++i)
      m_listeners[i]->onCharacterAdded(this, info.m_characterId, info.m_instanceName);
    state->removeReference();
  } else {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Character already exists in client.";
    FUN_1416ddfb0(0x4fda0112, assertBuf, "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 599);
  }
}
}   // namespace f4m_141f454a0

// @f4 0x141f45830
namespace f4m_141f45830 {
class hkbCharacterInfo : public hkReferencedObject {
public:
  hkUint64 m_characterId;
  hkUint8 m_event;
};
class hkbClientCharacterState : public hkReferencedObject {
public:
  char stateData[104];
  hkStringPtr m_instanceName;
  char behaviorState[56];
  hkBool m_visible;
};
class hkbBehaviorClient;
class hkbBehaviorClientListener {
public:
  virtual ~hkbBehaviorClientListener();
  virtual void onCharacterAdded(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterRemoved(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterHidden(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterShown(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterActivated(hkbBehaviorClient *, hkUint64,
                                    const char *);
  virtual void onCharacterDeactivated(hkbBehaviorClient *, hkUint64,
                                      const char *);
  virtual void onCharacterSkinChanged(hkbBehaviorClient *, hkUint64);
  virtual void onCharacterBehaviorChanged(hkbBehaviorClient *, hkUint64,
                                          const char *, const void *);
  virtual void OnCharacterStepped(hkbBehaviorClient *, hkUint64, float);
};

extern int FUN_1416ddfb0(int, const char *, const char *, int);
class hkbBehaviorClient : public hkReferencedObject {
public:
  char clientState[16];
  hkArray<hkRefPtr<hkbClientCharacterState>> m_characterStates;
  hkArray<hkbBehaviorClientListener *> m_listeners;
  hkbClientCharacterState *getCharacterStateById(hkUint64) const;
  void handleCharacterInfo(const hkbCharacterInfo &);
};
// src: PC_PDB_2019 0x141f45830
void hkbBehaviorClient::handleCharacterInfo(const hkbCharacterInfo &info) {
  switch (info.m_event) {
  case 0: {
    hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
    if (state) {
      hkStringPtr instanceName(state->m_instanceName);
      m_characterStates.removeAt(m_characterStates.indexOf(state));
      for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->onCharacterRemoved(this, info.m_characterId,
                                           instanceName);
    } else {
      char assertBuf[512];
      hkErrStream ostr(assertBuf, sizeof(assertBuf));
      ostr << "Character does not exist in client.";
      FUN_1416ddfb0(0x4fda0113, assertBuf,
                    "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 627);
    }
    break;
  }
  case 1: {
    hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
    if (state) {
      state->m_visible = true;
      for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->onCharacterShown(this, info.m_characterId,
                                         state->m_instanceName);
    }
    break;
  }
  case 2: {
    hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
    if (state) {
      state->m_visible = false;
      for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->onCharacterHidden(this, info.m_characterId,
                                          state->m_instanceName);
    }
    break;
  }
  case 3: {
    hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
    if (state) {
      for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->onCharacterActivated(this, info.m_characterId,
                                             state->m_instanceName);
    }
    break;
  }
  case 4: {
    hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
    if (state) {
      for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->onCharacterDeactivated(this, info.m_characterId,
                                               state->m_instanceName);
    }
    break;
  }
  }
}
}   // namespace f4m_141f45830

// @f4 0x141f45d80
namespace f4m_141f45d80 {
class hkbBehaviorGraphData : public hkReferencedObject {};
class hkbBehaviorInfo : public hkReferencedObject {
public:
  struct IdToNamePair {
    hkStringPtr m_behaviorName, m_nodeName;
    hkUint16 m_toolType, m_id;
  };
  hkUint64 m_characterId;
  hkRefPtr<hkbBehaviorGraphData> m_data;
  hkArray<IdToNamePair> m_idToNamePairs;
};
class hkbClientCharacterState : public hkReferencedObject {
public:
  hkArray<hkUint64> m_deformableSkinIds, m_rigidSkinIds;
  hkArray<hkInt16> m_externalEventIds;
  hkArray<hkRefPtr<hkReferencedObject>> m_auxiliaryInfo;
  hkArray<hkInt16> m_activeEventIds, m_activeVariableIds;
  hkUint64 m_characterId;
  hkStringPtr m_instanceName;
  hkStringPtr m_templateName, m_fullPathToProject, m_localScriptsPath,
      m_remoteScriptsPath;
  hkRefPtr<hkbBehaviorGraphData> m_behaviorData;
  hkRefPtr<hkReferencedObject> m_behaviorInternalState;
  void *m_nodeIdToInternalStateMap;
  hkBool m_visible;
  float m_elapsedSimulationTime;
};
extern const char DAT_142ea2850[];
extern void FUN_1416dc6e0(void *);
class hkbBehaviorClient;
class hkbBehaviorClientListener {
public:
  virtual ~hkbBehaviorClientListener();
  virtual void onCharacterAdded(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterRemoved(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterHidden(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterShown(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterActivated(hkbBehaviorClient *, hkUint64,
                                    const char *);
  virtual void onCharacterDeactivated(hkbBehaviorClient *, hkUint64,
                                      const char *);
  virtual void onCharacterSkinChanged(hkbBehaviorClient *, hkUint64);
  virtual void onCharacterBehaviorChanged(hkbBehaviorClient *, hkUint64,
                                          const char *,
                                          const hkbBehaviorInfo *);
  virtual void OnCharacterStepped(hkbBehaviorClient *, hkUint64, float);
  virtual void onStateChanged();
  virtual void onVariablesChanged();
  virtual void onBehaviorEventsChanged(hkbBehaviorClient *, hkUint64,
                                       const char *);
  virtual void onRemoteUpdate();
  virtual void onRemoteChange();
  virtual void onCharacterStateChanged(hkbBehaviorClient *, hkUint64);
};
extern int FUN_1416ddfb0(int, const char *, const char *, int);
class hkbBehaviorClient : public hkReferencedObject {
public:
  char clientState[16];
  hkArray<hkRefPtr<hkbClientCharacterState>> m_characterStates;
  hkArray<hkbBehaviorClientListener *> m_listeners;
  hkbClientCharacterState *getCharacterStateById(hkUint64) const;

private:
  void handleBehaviorInfo(const hkbBehaviorInfo &);
};

// src: PC_PDB_2019 0x141f45d80
void hkbBehaviorClient::handleBehaviorInfo(const hkbBehaviorInfo &info) {
  hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
  if (state) {
    state->m_behaviorData = info.m_data;
    state->m_behaviorInternalState = 0;
    FUN_1416dc6e0(state->m_nodeIdToInternalStateMap);
    state->m_elapsedSimulationTime = 0;
    state->m_activeEventIds.clear();
    state->m_auxiliaryInfo.clear();
    state->m_activeVariableIds.clear();
    state->m_externalEventIds.clear();
    for (int i = 0; i < m_listeners.getSize(); ++i) {
      for (int j = 0; j < info.m_idToNamePairs.getSize(); ++j) {
        if (info.m_idToNamePairs[j].m_id <= 0) {
          char assertBuf[512];
          hkErrStream ostr(assertBuf, sizeof(assertBuf));
          ostr << DAT_142ea2850;
          FUN_1416ddfb0(0x4fda0115, assertBuf,
                        "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 740);
          return;
        }
      }
      m_listeners[i]->onCharacterBehaviorChanged(this, info.m_characterId,
                                                 state->m_instanceName, &info);
      m_listeners[i]->onBehaviorEventsChanged(this, info.m_characterId,
                                              state->m_instanceName);
      m_listeners[i]->onCharacterStateChanged(this, info.m_characterId);
    }
  } else {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Character does not exist in client.";
    FUN_1416ddfb0(0x4fda0114, assertBuf,
                  "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 758);
  }
}
}   // namespace f4m_141f45d80
