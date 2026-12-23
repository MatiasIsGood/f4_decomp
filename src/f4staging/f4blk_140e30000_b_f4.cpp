// src/f4staging/f4blk_140e30000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140e3b8f0
namespace f4m_140e3b8f0 {
class TESForm {
public:
    virtual ~TESForm();

private:
    uint8_t formState[0x18];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    volatile long refCount;
};

class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool GetInterior() const;

    uint8_t referenceState[0xb8 - 0x30];
    TESObjectCELL* parentCell;
    NiPoint3 rotation;
    uint32_t referencePadding;
    NiPoint3 position;
};

class Actor : public TESObjectREFR {};

struct SmartPtr_14000ac90 {
    SmartPtr_14000ac90() : object(nullptr) {}
    ~SmartPtr_14000ac90()
    {
        if (object)
            object->DecRefCount();
    }

    TESObjectREFR* object;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& result);

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

private:
    T* object;
};

template <unsigned IndexBits = 21, unsigned AgeBits = 5>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<> >
class BSPointerHandle : public Handle {};

class HandleManager;
template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& object);
};

class Crime {
public:
    uint8_t crimeState[8];
    BSPointerHandle<TESObjectREFR> item;
    BSPointerHandle<Actor> criminal;
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

protected:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

extern "C" void FUN_141b10d00(BSTArrayBase* array);
extern "C" void FUN_141b10fc0(BSTArrayBase* array);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { FUN_141b10d00(this); }
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

typedef bool (*EnumReferenceCallback)(TESObjectREFR*, int64_t);

class TESObjectCELL {
public:
    static bool EnumReferencesCloseToPointFromInterior(TESObjectCELL* cell, const NiPoint3& center, float radius,
                                                       const NiPoint3& origin, float originRadius,
                                                       EnumReferenceCallback callback, int64_t data);
};

class BGSLoadedReferenceCollection {
public:
    void EnumTeleportDoorsCloseToPoint(const NiPoint3& center, float radius, const NiPoint3& origin,
                                      float originRadius, EnumReferenceCallback callback, int64_t data) const;
};

namespace AIProcessPriv {
bool FindDoorsToSendYellAlarm(TESObjectREFR* reference, int64_t data);
}

class ProcessLists;
class HighProcessData;

typedef BSTArray<TESObjectREFR*, BSScrapArrayAllocator> AlarmDoors;

struct CallForHelpVisitor {
    CallForHelpVisitor(Actor* actor, Crime* offense, AlarmDoors* alarmDoors)
        : caller(actor), crime(offense), doors(alarmDoors)
    {
        const BSPointerHandle<Actor> criminalHandle = offense->criminal;
        BSPointerHandleManagerInterface<Actor>::GetSmartPointer(criminalHandle, criminal);
        alerted = false;
    }

    Actor* caller;
    Crime* crime;
    AlarmDoors* doors;
    NiPointer<Actor> criminal;
    bool alerted;
};

extern "C" BGSLoadedReferenceCollection* DAT_1459d64c8;
extern "C" ProcessLists* DAT_1458cee98;
extern "C" int DAT_14371aeb0;
extern "C" void FUN_140e66bc0(ProcessLists* processes, CallForHelpVisitor& visitor);

class AIProcess {
public:
    void CallforHelpQueued(Actor* actor, Crime* crime);

private:
    uint8_t processState[0x10];
    HighProcessData* high;
};

// src: PC_PDB_2019 0x140e3b8f0
void AIProcess::CallforHelpQueued(Actor* actor, Crime* crime)
{
    if (!high || !crime)
        return;

    const uint32_t itemHandle = crime->item.value;
    SmartPtr_14000ac90 item;
    ResolveHandle_14000ac90(&itemHandle, item);
    AlarmDoors doors;
    const bool interior = actor->GetInterior();
    const float radius = static_cast<float>(DAT_14371aeb0);
    if (interior) {
        TESObjectCELL::EnumReferencesCloseToPointFromInterior(actor->parentCell, actor->position, radius,
                                                              actor->position, radius, AIProcessPriv::FindDoorsToSendYellAlarm,
                                                              reinterpret_cast<int64_t>(&doors));
    } else {
        DAT_1459d64c8->EnumTeleportDoorsCloseToPoint(actor->position, radius, actor->position, radius,
                                                    AIProcessPriv::FindDoorsToSendYellAlarm,
                                                    reinterpret_cast<int64_t>(&doors));
    }
    CallForHelpVisitor visitor(actor, crime, &doors);
    FUN_140e66bc0(DAT_1458cee98, visitor);
}
}   // namespace f4m_140e3b8f0
