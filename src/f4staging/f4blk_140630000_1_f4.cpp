// src/f4staging/f4blk_140630000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140631f80
namespace f4m_140631f80 {
struct hknpThreadSafetyCheck {
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBody {
    unsigned char pad0[0x40];
    unsigned char m_flags;
    unsigned char pad41[3];
    unsigned int m_collisionControl;
    unsigned char pad48[0x90 - 0x48];
};

struct hknpBodyId { int m_value; int value() const { return m_value; } };
struct hknpWorld {
    unsigned char pad0[0x20];
    hknpBody* m_bodies;
    unsigned char pad28[0x690 - 0x28];
    hknpThreadSafetyCheck m_safetyCheck;
    inline const hknpBody& getBody(hknpBodyId id);
};

struct hknpEventHandlerInput {
    hknpWorld* m_world;
};

struct hknpEvent {
    unsigned char pad0[8];
    hknpBodyId m_bodyId;
    bool m_activate;
};

class NiAVObject;

class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& body);
    unsigned char pad0[0x10];
    NiAVObject* m_sceneObject;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;

    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

class TESObjectREFR;
class ExtraDataList;

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class ExtraDataList {
public:
    void GetAttachRef(NiPointer<TESObjectREFR>& arAttach) const;
};

class TESObjectREFR {
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);
    unsigned char pad0[0x20];
    BSHandleRefObject m_handle;
    unsigned char pad30[0x100 - 0x30];
    ExtraDataList* m_extraList;

    void DecRefCount() { m_handle.DecRefCount(); }
};

void FUN_1414b2500(hknpThreadSafetyCheck*);
void FUN_1414b2640(hknpThreadSafetyCheck*);
bhkNPCollisionObject* FUN_141d7f270(const hknpBody&);
TESObjectREFR* FUN_140408580(NiAVObject*);
void FUN_14008c480(ExtraDataList*, NiPointer<TESObjectREFR>&);
void FUN_140632530(TESObjectREFR&, bool);
void FUN_1406326f0(TESObjectREFR*, const hknpBody&);
struct ReadGuard { hknpThreadSafetyCheck* c; ReadGuard(hknpThreadSafetyCheck* p) : c(p) { FUN_1414b2500(c); } ~ReadGuard() { FUN_1414b2640(c); } };
inline const hknpBody& hknpWorld::getBody(hknpBodyId id) { ReadGuard g(&m_safetyCheck); return m_bodies[id.value()]; }
inline const hknpBody& getBody2(hknpWorld* w, int id) { FUN_1414b2500(&w->m_safetyCheck); const hknpBody& b = w->m_bodies[id]; FUN_1414b2640(&w->m_safetyCheck); return b; }
namespace FOIslandActivationListener {
    void ReferenceActivated(TESObjectREFR& arRef, bool abActivate);
    void ReferenceDeactivated(TESObjectREFR* apRef, const hknpBody& arBody);
    void onBodyActivationEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEventIn);
}

// src: PC_PDB_2019 0x140631f80
void FOIslandActivationListener::onBodyActivationEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEventIn) {
    const hknpBody& body = arInput.m_world->getBody(arEventIn.m_bodyId);

    if ((body.m_collisionControl & 0x7f) == 0x1e || (body.m_flags & 0x10) != 0) {
        return;
    }

    bhkNPCollisionObject* pCol = FUN_141d7f270(body);
    TESObjectREFR* pRef = pCol ? FUN_140408580(pCol->m_sceneObject) : 0;
    NiPointer<TESObjectREFR> spattach;
    if (pRef) {
        FUN_14008c480(pRef->m_extraList, spattach);
        if (spattach) {
            pRef = spattach;
        }
    }

    if (arEventIn.m_activate) {
        if (pRef) {
            FUN_140632530(*pRef, true);
        }
    } else {
        FUN_1406326f0(pRef, body);
    }
}
}   // namespace f4m_140631f80
