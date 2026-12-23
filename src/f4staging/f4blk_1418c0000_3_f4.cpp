// src/f4staging/f4blk_1418c0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418c36a0
namespace f4m_1418c36a0 {
class hkbSceneModifier;

class hkbCharacter;

class hkbContext {
public:
  hkbCharacter *m_character;
  char m_pad[0x58];
};

class hkbGeneratorOutput {
public:
  char m_pad[0x10];
};

struct hkbSceneCharacters {
  struct SceneCharacterInfo {
    hkbCharacter *m_character;
    hkbGeneratorOutput *m_generatorOutput;
    hkbContext *m_context;
  };
  hkbSceneCharacters();
  hkPointerMap<hkbCharacter *, hkbGeneratorOutput *> m_characterOutputs;
  hkArray<SceneCharacterInfo *> m_characterInfos;
  bool m_isPhysicsUpdated;
};

class hkbSceneModifierUtils {
public:
  static void applySceneModifiers(hkbSceneCharacters &sceneCharacters, hkbSceneModifier **sceneModifiers,
                                  int numSceneModifiers, float timestep);
};

class hkbSceneModifier : public hkReferencedObject {
};

class hkbWorld : public hkReferencedObject {
public:
  hkArray<hkRefPtr<hkbSceneModifier> > m_sceneModifiers;

protected:
  void applySceneModifiers(hkbContext *contexts, hkbGeneratorOutput *generatorOutputs, hkReal deltaTime,
                           int numCharacters);
};

// src: PC_PDB_2019 0x1418c36a0
void hkbWorld::applySceneModifiers(hkbContext *contexts, hkbGeneratorOutput *generatorOutputs, hkReal deltaTime,
                                   int numCharacters) {
  const int numSceneModifiers = m_sceneModifiers.getSize();
  if (numSceneModifiers > 0) {
    hkbSceneModifier **sceneModifiers = hkAllocateStack<hkbSceneModifier *>(numSceneModifiers);
    for (int i = 0; i < numSceneModifiers; i++) {
      sceneModifiers[i] = m_sceneModifiers[i];
    }
    {
    hkbSceneCharacters sceneCharacters;
    hkbSceneCharacters::SceneCharacterInfo *infos =
        hkAllocateStack<hkbSceneCharacters::SceneCharacterInfo>(numCharacters);
    for (int i = 0; i < numCharacters; i++) {
      infos[i].m_context = &contexts[i];
      infos[i].m_generatorOutput = &generatorOutputs[i];
      infos[i].m_character = contexts[i].m_character;
      sceneCharacters.m_characterInfos.pushBack(&infos[i]);
      sceneCharacters.m_characterOutputs.insert(contexts[i].m_character, infos[i].m_generatorOutput);
    }
    hkbSceneModifierUtils::applySceneModifiers(sceneCharacters, sceneModifiers, numSceneModifiers, deltaTime);
    hkDeallocateStack(infos, numCharacters);
    }
    hkDeallocateStack(sceneModifiers, numSceneModifiers);
  }
}
}   // namespace f4m_1418c36a0

// @f4 0x1418c3b50
namespace f4m_1418c3b50 {
// src: PC_PDB_2019 0x1418c3b50
struct _RTL_CRITICAL_SECTION;
extern "C" {
    __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
}

class hkbNode { public: void** vtbl; };
class hkbEventPayload { public: void** vtbl; };

class hkbEvent {
public:
    hkbEvent() : m_id(-1), m_payload(0), m_sender(0) {}

    int m_id;
    hkbEventPayload* m_payload;
    hkbNode* m_sender;
};

template <typename T>
class hkQueue {
public:
    hkQueue();
    ~hkQueue();

    void dequeue(T& element) {
        element = m_data[m_head];
        m_head++;
        if (m_head == m_capacity) {
            m_head = 0;
        }
        m_elementsInUse--;
    }

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

template <> hkQueue<hkbEvent>::hkQueue();
template <> hkQueue<hkbEvent>::~hkQueue();

class hkbEventQueue : public hkQueue<hkbEvent> {
public:
    void enqueueAll(hkbEventQueue& other);
};

class hkbCharacter;

struct hkbWorldListener {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void onEvent(hkbCharacter& character, const hkbEvent& event, bool isFromBehavior);
};

class hkbWorld {
protected:
    void notifyListenersOfEvents(hkbCharacter& character, hkbEventQueue& eventQueue, bool isFromBehavior);
public:

    void* m_vtbl;
    void* m_memSizeAndFlags;
    void* m_reserved[4];
    hkbWorldListener** m_listenersData;
    int m_listenersSize;
    int m_listenersCap;
    void* m_worldState[25];
    _RTL_CRITICAL_SECTION* m_criticalSection;
};

void hkbWorld::notifyListenersOfEvents(hkbCharacter& character, hkbEventQueue& eventQueue, bool isFromBehavior) {
    if (m_criticalSection) {
        EnterCriticalSection(m_criticalSection);
    }
    for (int i = 0; i < m_listenersSize; ++i) {
        hkbEventQueue localQueue;
        localQueue.enqueueAll(eventQueue);
        while (localQueue.m_elementsInUse != 0) {
            hkbEvent ev;
            localQueue.dequeue(ev);
            m_listenersData[i]->onEvent(character, ev, isFromBehavior);
        }
    }
    if (m_criticalSection) {
        LeaveCriticalSection(m_criticalSection);
    }
}
}   // namespace f4m_1418c3b50

// @f4 0x1418c3cb0
namespace f4m_1418c3cb0 {
class hkbEventQueue;

class hkbCharacter {
public:
  char m_pad[0xb8];
  hkbEventQueue *m_eventQueue;
};

template <class K, class V>
class hkLocalPointerMap : public hkPointerMap<K, V> {
  char *m_data;
  int m_numData;

public:
  __forceinline hkLocalPointerMap(int count)
      : hkPointerMap<K, V>(hkPointerMap<K, V>::UNINITIALIZED) {
    m_numData = this->m_map.getSizeInBytesFor(count);
    m_data = hkAllocateStack<char>(m_numData);
    this->m_map.init(m_data, m_numData);
  }
  __forceinline ~hkLocalPointerMap() {
    this->m_map.clearAndDeallocate(hkContainerHeapAllocator().get(this));
    hkDeallocateStack(m_data, m_numData);
  }
};

class hkbSharedEventQueue {
public:
  void sortDeterministically(const hkPointerMap<const hkbCharacter *, int> &characterToId);
  void transferEvents(const hkPointerMap<const hkbCharacter *, hkbEventQueue *> &characterToEventQueue);
  void *m_events;
  int m_numEvents;
};

struct hkbCharacterData {
  hkbCharacter *m_character;
  char m_pad[0x58];
};

struct hkbCharacterList {
  hkbCharacterData *m_data;
  char m_pad[0x10];
  int m_size;
};

class hkbWorld {
public:
  void transferSharedEvents();

protected:
  char m_pad0[0x100];
  hkbCharacterList *m_characters;
  char m_pad1[8];
  hkbSharedEventQueue *m_sharedEventQueue;
};

// src: PC_PDB_2019 0x1418c3cb0
void hkbWorld::transferSharedEvents() {
  if (m_sharedEventQueue->m_numEvents > 0) {
    hkLocalPointerMap<const hkbCharacter *, hkbEventQueue *> characterToEventQueue(m_characters->m_size);
    hkLocalPointerMap<const hkbCharacter *, int> characterToId(m_characters->m_size);
    for (int i = 0; i < m_characters->m_size; i++) {
      const hkbCharacter *character = m_characters->m_data[i].m_character;
      characterToEventQueue.insert(character, character->m_eventQueue);
      characterToId.insert(character, i);
    }
    m_sharedEventQueue->sortDeterministically(characterToId);
    m_sharedEventQueue->transferEvents(characterToEventQueue);
  }
}
}   // namespace f4m_1418c3cb0
