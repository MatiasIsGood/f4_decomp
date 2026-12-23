// src/f4staging/f4blk_140eb0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140eb9ff0
#pragma push_macro("SLOT")
#pragma push_macro("SLOTS_16")
#pragma push_macro("SLOTS_2")
#pragma push_macro("SLOTS_32")
#pragma push_macro("SLOTS_4")
#pragma push_macro("SLOTS_64")
#pragma push_macro("SLOTS_8")
namespace f4m_140eb9ff0 {
class Actor;
class TESObjectREFR;
class TESBoundObject;
class ExtraDataList;
class NiPoint3;

enum COMMAND_TYPE { kCommandHeal = 9 };
enum DEFAULT_OBJECT { kHealTeammateIdle = 0x2b };
enum ITEM_REMOVE_REASON { kRemove = 0 };

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

protected:
    BSTSmallArrayHeapAllocatorCore() : capacity(0), usingInlineStorage(1) {}

    unsigned int capacity : 31;
    unsigned int usingInlineStorage : 1;
    union {
        unsigned int* heap;
        unsigned int inlineStorage[4];
    };
};

extern "C" void FUN_141b10d00(BSTArrayBase* array);
extern "C" void FUN_141b10fc0(BSTArrayBase* array);

class StackIDArray : private BSTSmallArrayHeapAllocatorCore, private BSTArrayBase {
public:
    StackIDArray() { FUN_141b10d00(this); }
    ~StackIDArray()
    {
        if (usingInlineStorage || heap) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
    unsigned int bits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle();
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    BSTSmartPointer(const BSTSmartPointer& other);
    ~BSTSmartPointer();

private:
    T* pointer;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    explicit NiPointer(T* object) : pointer(object)
    {
        if (pointer)
            pointer->IncRefCount();
    }
    ~NiPointer()
    {
        if (pointer)
            pointer->DecRefCount();
    }

private:
    T* pointer;
};

#define SLOT(n) virtual void Unmodeled##n();
#define SLOTS_2(n) SLOT(n##a) SLOT(n##b)
#define SLOTS_4(n) SLOTS_2(n##a) SLOTS_2(n##b)
#define SLOTS_8(n) SLOTS_4(n##a) SLOTS_4(n##b)
#define SLOTS_16(n) SLOTS_8(n##a) SLOTS_8(n##b)
#define SLOTS_32(n) SLOTS_16(n##a) SLOTS_16(n##b)
#define SLOTS_64(n) SLOTS_32(n##a) SLOTS_32(n##b)

class TESObjectREFR {
public:
    struct RemoveItemData {
        RemoveItemData(TESBoundObject* item, int itemCount, ITEM_REMOVE_REASON reason)
            : object(item), count(itemCount), removeReason(reason), destination(nullptr), dropLocation(nullptr),
              dropRotation(nullptr) {}

        StackIDArray stackIDs;
        TESBoundObject* object;
        int count;
        ITEM_REMOVE_REASON removeReason;
        TESObjectREFR* destination;
        const NiPoint3* dropLocation;
        const NiPoint3* dropRotation;
    };

    void IncRefCount() { handleObject.IncRefCount(); }
    void DecRefCount() { handleObject.DecRefCount(); }

    TESBoundObject* GetObjectReference() const { return baseObject; }
    SLOTS_64(A)
    SLOTS_32(B)
    SLOTS_8(C)
    SLOTS_4(D)
    SLOT(E)
    virtual BSPointerHandle<TESObjectREFR> RemoveItem(RemoveItemData& data);
    SLOTS_8(F)
    SLOTS_4(G)
    virtual void AddObjecttoContainer(TESBoundObject* item, BSTSmartPointer<ExtraDataList> extra, int count,
                                      TESObjectREFR* source, ITEM_REMOVE_REASON reason);

private:
    unsigned char beforeHandleObject[0x18];
    BSHandleRefObject handleObject;
    unsigned char beforeBaseObject[0xe0 - 0x30];
    TESBoundObject* baseObject;
};

class AIProcess {
public:
    void SetCommandType(COMMAND_TYPE command);
    bool FindSpecialIdletoPlay(Actor& actor, DEFAULT_OBJECT idle, TESBoundObject* object, TESObjectREFR* target);
};

namespace ActorUtils {
TESBoundObject* GetHealObjectForTarget(const TESObjectREFR& target, bool requireAvailableItem);
}
namespace TESObjectREFR_Events {
void SendOnPlayerHealTeammate(const NiPointer<TESObjectREFR>& target);
}

class Actor : public TESObjectREFR {
protected:
    unsigned char beforeProcess[0x300 - sizeof(TESObjectREFR)];
    AIProcess* currentProcess;
};

class PlayerCharacter : public Actor {
public:
    void StartCommandHealTarget(Actor& target);
    bool FinishCommandHealTarget();
    void SetActorDoingPlayerCommand(Actor* target);
    void SayCommand();
};

// src: PC_PDB_2019 0x140eb9ff0
void PlayerCharacter::StartCommandHealTarget(Actor& target)
{
    currentProcess->SetCommandType(kCommandHeal);
    TESBoundObject* healObject = ActorUtils::GetHealObjectForTarget(target, false);
    RemoveItemData removal(healObject, 1, kRemove);
    RemoveItem(removal);
    target.AddObjecttoContainer(healObject, BSTSmartPointer<ExtraDataList>(), 1, nullptr, kRemove);
    SetActorDoingPlayerCommand(&target);
    SayCommand();
    if (!currentProcess->FindSpecialIdletoPlay(*this, kHealTeammateIdle, target.GetObjectReference(), &target))
        FinishCommandHealTarget();
    TESObjectREFR_Events::SendOnPlayerHealTeammate(NiPointer<TESObjectREFR>(&target));
}
}   // namespace f4m_140eb9ff0
#pragma pop_macro("SLOT")
#pragma pop_macro("SLOTS_16")
#pragma pop_macro("SLOTS_2")
#pragma pop_macro("SLOTS_32")
#pragma pop_macro("SLOTS_4")
#pragma pop_macro("SLOTS_64")
#pragma pop_macro("SLOTS_8")
