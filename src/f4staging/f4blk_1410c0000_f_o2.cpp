// src/f4staging/f4blk_1410c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1410cfd20
namespace f4m_1410cfd20 {
struct Object;

struct Member8_Object
{
	char data[0x30];
};

struct Member38_Object
{
	char data[0x8];
};

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
	Member38_Object k38;
	Member40_Object k40;
};

void FUN_14108bbf0(unsigned __int64, unsigned __int64);
void FUN_1410cc620(void*, unsigned __int64);
void FUN_140e8f060(void*, unsigned __int64);

void FUN_1410cfd20(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14108bbf0(auiArg1, apThis->u0);
	FUN_1410cc620(&apThis->k8, auiArg1);
	FUN_140e8f060(&apThis->k40, auiArg1);
	FUN_140e8f060(&apThis->k38, auiArg1);
}
}   // namespace f4m_1410cfd20

// @f4 0x1410cfd70
namespace f4m_1410cfd70 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};
class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

class TESForm;
class TBO_InstanceData;

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle
struct Unknown1410cfd70RefHandle {
    uint32_t uiHandle;
};

// An object and its instance data.  src: PC_PDB_2019 BGSObjectInstance
struct BGSObjectInstance {
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

// The object an actor goes to pick up.  src: PC_PDB_2019 CombatAcquireObject
class CombatAcquireObject {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown1410cfd70RefHandle hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};

// A timer of the combat AI.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// The behavior context action base of an acquire behavior.  src: PC_PDB_2019 (CombatBehaviorContextAction<CombatBehaviorContextAcquireObject>)
class Unknown1410cfd70ContextAction {
};

// A behavior that picks up an item.  src: PC_PDB_2019 CombatBehaviorAcquireItem
class CombatBehaviorAcquireItem : public Unknown1410cfd70ContextAction {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    CombatAcquireObject Item;
    AITimer PickupTimer;
    AITimer WaitTimer;
};

// Reads the path, the item and both timers from a save game.  src: PC_PDB_2019 0x1410cfd70
void CombatBehaviorAcquireItem::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    Item.LoadGame(apLoadGameBuffer);
    WaitTimer.LoadGame(apLoadGameBuffer);
    PickupTimer.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_1410cfd70
