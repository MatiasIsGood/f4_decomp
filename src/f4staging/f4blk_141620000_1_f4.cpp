// src/f4staging/f4blk_141620000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSSpinLock.h"

// @f4 0x1416216e0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1416216e0 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

template <class A, class B> struct BSTTuple;
template <class T> class BSScrapArray;

extern void FUN_141b10830(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned next) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = next; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

struct ScatterTable {
    struct Entry {
        BSFixedString key;
        int value;
        Entry *next;
    };
    unsigned pad00, size, freeCount, capacity, freeIndex, pad14;
    Entry *sentinel;
    void *allocatorPad;
    Entry *entries;
    __forceinline bool find(const BSFixedString &key, int &out) const {
        unsigned hash;
        FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        Entry *found = 0;
        if (entries) {
            Entry *e = entries + (hash & (capacity - 1));
            if (e && e->next) {
                do {
                    if (e->key.pData == key.pData) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        bool exists = found != 0;
        if (exists)
            out = found->value;
        return exists;
    }
};

namespace BShkbHkxDB {
struct ProjectDBData {
    char pad00[0xa8];
    ScatterTable EventIDMap;
    char padd8[0x150 - 0xd8];
    void *pCharacterData;
};
}

class hkbCharacter;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbNode;
class hkbEventPayload;
class hkbContext {
public:
    void *contextState[8];
    hkBool m_eventTriggeredTransition;
    void *physics;
    void *attachments;
    hkbContext(hkbCharacter *, hkbPhysicsInterface *, hkbAttachmentManager *) throw();
    ~hkbContext() throw();
};

class hkbEventBase {
public:
    int m_id;
    hkbEventPayload *m_payload;
    hkbEventBase(int id) : m_id(id), m_payload(0) {}
    hkbEventBase(const hkbEventBase &e) : m_id(e.m_id), m_payload(e.m_payload) {}
};
class hkbEvent : public hkbEventBase {
public:
    hkbNode *m_sender;
    hkbEvent(int id) : hkbEventBase(id), m_sender(0) {}
    hkbEvent(const hkbEvent &e) : hkbEventBase(e), m_sender(e.m_sender) {}
};

class hkbBehaviorGraph {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void handleEvent(const hkbContext &context, const hkbEvent e);
    char pad08[0x1aa - 8];
    bool m_isActive;
};

class bhkWorld {
public:
    char listenerData[0x30];
    hkbPhysicsInterface *spBehaviorInterface;
};

class BShkbAnimationGraph {
public:
    char pad000[0x1c8];
    char CharacterInstance[0x358 - 0x1c8];
    BSSpinLock SwapDataLock;
    char pad360[0x370 - 0x360];
    BShkbHkxDB::ProjectDBData *pProjectDBData;
    hkbBehaviorGraph *sphkbBehaviorGraph;
    char pad380[0x3b8 - 0x380];
    bhkWorld *pPhysicsWorld;
    char pad3c0[0x3ca - 0x3c0];
    bool bQueuedRelinkGlobalTransitions;

private:
    void UseContextEventQueue(const hkbContext &arContext, BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > *apEventQueue) throw();
    bool ReceiveRequestImpl(const BSFixedString &arRequest, BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > *apEventQueue);
};

// src: PC_PDB_2019 0x1416216e0
bool BShkbAnimationGraph::ReceiveRequestImpl(const BSFixedString &arRequest, BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > *apEventQueue) {
    bool bHandled = false;
    MemoryContext memoryContext(0x73);
    if (sphkbBehaviorGraph && sphkbBehaviorGraph->m_isActive && !bQueuedRelinkGlobalTransitions) {
        if (pProjectDBData->pCharacterData) {
            int iEventID;
            if (pProjectDBData->EventIDMap.find(arRequest, iEventID)) {
                hkbContext context(reinterpret_cast<hkbCharacter *>(CharacterInstance),
                                   pPhysicsWorld ? pPhysicsWorld->spBehaviorInterface : 0, 0);
                {
                    BSAutoLock<BSSpinLock> lock(SwapDataLock);
                    sphkbBehaviorGraph->handleEvent(context, hkbEvent(iEventID));
                }
                bHandled = context.m_eventTriggeredTransition;
                if (bHandled && apEventQueue)
                    UseContextEventQueue(context, apEventQueue);
            }
        }
    }
    return bHandled;
}
}   // namespace f4m_1416216e0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
