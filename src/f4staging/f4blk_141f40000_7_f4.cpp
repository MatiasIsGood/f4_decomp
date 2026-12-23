// src/f4staging/f4blk_141f40000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f47100
namespace f4m_141f47100 {
class hkbBehaviorEventsInfo : public hkReferencedObject {
public:
  hkUint64 m_characterId;
  hkArray<hkInt16> m_externalEventIds;
  int m_padding;
};

class hkbClientCharacterState : public hkReferencedObject {
public:
  char m_pad0[0x30 - sizeof(hkReferencedObject)];
  hkArray<hkInt16> m_externalEventIds;
  char m_pad1[0x78 - 0x40];
  hkStringPtr m_instanceName;
};

extern int FUN_1416ddfb0(int id, const char *description, const char *file, int line);

class hkbBehaviorClient;
class hkbBehaviorClientListener {
public:
  virtual ~hkbBehaviorClientListener();
  virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
  virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50();
  virtual void v58();
  virtual void onBehaviorEventsChanged(hkbBehaviorClient *client, hkUint64 characterId, const char *name);
};

class hkbBehaviorClient : public hkReferencedObject {
public:
  char m_pad[0x20];
  hkArray<hkbBehaviorClientListener *> m_listeners;
  hkbClientCharacterState *getCharacterStateById(hkUint64 id) const throw();
  void handleBehaviorEventsInfo(const hkbBehaviorEventsInfo &info);
};

// src: PC_PDB_2019 0x141f47100
void hkbBehaviorClient::handleBehaviorEventsInfo(const hkbBehaviorEventsInfo &info) {
  hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
  if (state) {
    state->m_externalEventIds = info.m_externalEventIds;
    for (int i = 0; i < m_listeners.getSize(); ++i)
      m_listeners[i]->onBehaviorEventsChanged(this, info.m_characterId, state->m_instanceName.cString());
  } else {
    char text[512];
    hkErrStream stream(text, sizeof(text));
    stream << "Character does not exist in client.";
    FUN_1416ddfb0(0x4fda0114, text, "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 1095);
  }
}
}   // namespace f4m_141f47100
