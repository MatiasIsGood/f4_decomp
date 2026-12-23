// src/f4staging/f4blk_140ea0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140eacef0
namespace f4m_140eacef0 {
extern "C" uint8_t DAT_1437825f8;
extern "C" int32_t DAT_143795c60;
extern "C" uint8_t DAT_143795de0;

extern "C" void FUN_140eacef0(uint8_t* self)
{
    if (DAT_1437825f8 == 0) {
        return;
    }
    int32_t value = DAT_143795c60;
    if (value > 6) {
        value = 0;
        value = (DAT_143795de0 != 0) ? 1 : 0;
        value += 5;
    } else if (value < 0) {
        self[0xE00] |= 4;
        return;
    } else if (value < 5) {
        if (value == 6) {
            return;
        }
        self[0xE00] |= 4;
        return;
    } else {
        value = 0;
        value = (DAT_143795de0 != 0) ? 1 : 0;
        value += 5;
    }
    if (value == 6) {
        return;
    }
    self[0xE00] |= 4;
}
}   // namespace f4m_140eacef0

// @f4 0x140eacf30
namespace f4m_140eacf30 {
class TESFileArray;
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        const long remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
        if ((remaining & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void SetOwner(TESForm* owner);
};

class TESNPC : public TESForm {};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
protected:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
    bool operator==(const BSPointerHandle& other) const { return this->value == other.value; }
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
extern const ObjectRefHandle DAT_1438cce04;

class Actor : public TESObjectREFR {
public:
    ObjectRefHandle GetInteractionHandle() const;
    TESNPC* GetNPC() const;
};

template <class T>
class NiPointer {
public:
    NiPointer() : pointer(nullptr) {}

    T* get() const { return pointer; }

private:
    NiPointer(const NiPointer&);
    NiPointer& operator=(const NiPointer&);
    T* pointer;
};

class HandleManager;

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T> Handle;

    static bool GetSmartPointer(Handle& handle, NiPointer<T>& result);
};

template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
public:
    explicit BSPointerHandleSmartPointer(typename Interface::Handle& handle)
    {
        Interface::GetSmartPointer(handle, *this);
    }
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR>> ObjectRefPtr;

class ViewCasterBase {
public:
    ObjectRefHandle QActivatePickRef() const;
};

extern ViewCasterBase* DAT_1458e2b30;

namespace UIUtils {
void PlayMenuSound(const char* name);
}

class PlayerCharacter : public Actor {
public:
    bool ActivatePickRef();
    bool ActivateReference(ObjectRefPtr& reference);
    ObjectRefHandle FindTravelCommandLocation();

    Actor* GetActorDoingPlayerCommand()
    {
        NiPointer<Actor> actor;
        BSPointerHandleManagerInterface<Actor>::GetSmartPointer(hActorDoingPlayerCommand, actor);
        Actor* const commandActor = actor.get();
        if (commandActor)
            commandActor->DecRefCount();
        return commandActor;
    }

private:
    unsigned char beforePlayerCommand[0xb1c - sizeof(Actor)];
    BSPointerHandle<Actor> hActorDoingPlayerCommand;
};

extern PlayerCharacter* DAT_145aa4388;

// src: PC_PDB_2019 0x140eacf30
bool PlayerCharacter::ActivatePickRef()
{
    ObjectRefHandle handle = DAT_1458e2b30->QActivatePickRef();
    bool travelCommand = false;
    if (handle == DAT_1438cce04) {
        if (GetActorDoingPlayerCommand()) {
            handle = FindTravelCommandLocation();
            travelCommand = true;
        } else {
            handle = GetInteractionHandle();
        }
        if (handle == DAT_1438cce04)
            UIUtils::PlayMenuSound("UIVATSNoTarget");
    }

    ObjectRefPtr reference(handle);
    TESObjectREFR* const target = reference.get();
    if (target) {
        if (travelCommand)
            target->SetOwner(DAT_145aa4388->GetNPC());

        const bool activated = ActivateReference(reference);
        target->DecRefCount();
        return activated;
    }
    return false;
}
}   // namespace f4m_140eacf30
