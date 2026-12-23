// src/f4staging/f4blk_1412a0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include <new>
#include <stdlib.h>
#include <type_traits>

// @f4 0x1412aa5e0
namespace f4m_1412aa5e0 {
// src: PC_PDB_2019 0x1412aa5e0 (PipboyHandler::GetPipboyBlocked)
// src: PDB 1.10.155 (class, struct, member, method and virtual names and layouts; untouched ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41d40, 0x141b41e60; src: PDB 1.10.155 (member)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

extern unsigned int DAT_145adc2d8;  // blockPipboy's guard bit
extern BSFixedString DAT_145adc2d0;  // blockPipboy (src: PDB 1.10.155)
void FUN_142bf5080();                // blockPipboy's destructor, run at exit

// src: PC_PDB_2019 0x140099c90; src: PDB 1.10.155 (ExtraDataList::GetPowerArmorState)
class ExtraDataList
{
public:
    char GetPowerArmorState() const;
};

// src: PDB 1.10.155 (policy tag template parameter and BSTSmartPointer)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (member, operator->)
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (member, operator->)
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (the destructor in slot 0, GetGraphVariableImpl in slot 21, GetGraphVariable); the other slots by offset
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual bool GetGraphVariableImpl(const BSFixedString&, bool&) const;

    bool GetGraphVariable(const BSFixedString& arVariable, bool& arbOut) const { return GetGraphVariableImpl(arVariable, arbOut); }
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}

// src: PDB 1.10.155 (bases, IsDead in slot 192, spExtraList at +0x100; the other slots by offset)
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();
    virtual bool IsDead(bool) const;

    uint8_t unknown050[0xB0];
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // 100
    uint8_t unknown108[0x8];
};

// src: PDB 1.10.155 (base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (base)
class PlayerCharacter : public Actor
{
};

extern NiPointer<PlayerCharacter> DAT_145aa4388;  // pPlayer (src: PDB 1.10.155)

// src: PDB 1.10.155 (class template BSTOptional: members, constructors, QValue, QHasValue)
template <class T>
class BSTOptional
{
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& arOther) : hasValue(false)
    {
        if (arOther.hasValue)
        {
            new (&AlignedBuffer) T(arOther.QValue());
            hasValue = true;
        }
    }

    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }
    bool QHasValue() const { return hasValue; }

    std::_Align_type<T, sizeof(T)> AlignedBuffer;  // 00
    bool hasValue;                                  // 01
};

class BlockPipboyOpeningEvent;

// src: PDB 1.10.155 (class template BSTValueEventSink: base, nested BSTEventValueData, CopyEventData, members)
template <class TEvent>
class BSTValueEventSink : public BSTEventSink<TEvent>
{
public:
    class BSTEventValueData
    {
    public:
        BSTOptional<bool> OptionalValue;   // 00
        bool EventReceived;                // 02
    };

    BSTEventValueData CopyEventData() const
    {
        BSAutoLock<BSSpinLock> lock(DataLock);
        return EventDataStruct;
    }

    BSTEventValueData EventDataStruct;  // 08
    mutable BSSpinLock DataLock;        // 0c
};

// src: PDB 1.10.155 (virtual destructor, bases, members)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (struct, base, members, GetPipboyBlocked)
struct PipboyHandler : public BSInputEventUser
{
protected:
    bool GetPipboyBlocked() const;

public:
    bool bButtonHoldDebounce;                                       // 10
    bool bPressRegistered;                                          // 11
    BSTValueEventSink<BlockPipboyOpeningEvent> BlockPipboyOpening;  // 18
};

bool PipboyHandler::GetPipboyBlocked() const
{
    char paState = DAT_145aa4388->spExtraList->GetPowerArmorState();
    auto checkGraph = []() -> bool {
        bool bblockPipboy = false;
        // The lambda's function-local static BSFixedString "bBlockPipboy" (src: PDB 1.10.155 for the static and its
        // destructor), written out as the compiler generates it because the human static cannot bind.
        if ((DAT_145adc2d8 & 1) == 0)
        {
            DAT_145adc2d8 |= 1;
            new (&DAT_145adc2d0) BSFixedString("bBlockPipboy");
            atexit(FUN_142bf5080);
        }
        return DAT_145aa4388->GetGraphVariable(DAT_145adc2d0, bblockPipboy) && bblockPipboy;
    };
    auto checkEvent = [this]() -> bool {
        BSTValueEventSink<BlockPipboyOpeningEvent>::BSTEventValueData blockPipboyEvent = BlockPipboyOpening.CopyEventData();
        if (blockPipboyEvent.OptionalValue.QHasValue() && blockPipboyEvent.OptionalValue.QValue())
            return true;
        return false;
    };
    return DAT_145aa4388->IsDead(false) || (paState != 0 && paState != 2 && paState != 7) || checkGraph() || checkEvent();
}
}   // namespace f4m_1412aa5e0

// @f4 0x1412aa710
namespace f4m_1412aa710 {
// The thread's memory context (placeholder name, as in Setting.h).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files allocations made in its scope under a memory context.
struct AllocatorContext {
    AllocatorContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AllocatorContext() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

namespace Scaleform {
    struct Key {
        enum Code {
            Left = 37,
            Up = 38,
            Right = 39,
            Down = 40,
            Escape = 229
        };
    };
    namespace GFx {
        class Event {
        public:
            enum EventType {
                KeyDown = 5,
                KeyUp = 6
            };
        };
        class KeyEvent;
    }
}

class BSFixedString;

class BSGFxEventBuffer {
public:
    Scaleform::GFx::KeyEvent* GetKeyEvent(Scaleform::GFx::Event::EventType type, Scaleform::Key::Code code,
                                          unsigned char ascii, unsigned long wcharCode, unsigned char keyboardIndex);
};

namespace InterfaceStrings {
    const BSFixedString& QTopMenu();
}

class BSUIScaleformData {
public:
    static void SendUIScaleformEvent(const BSFixedString& menu, Scaleform::GFx::Event* event);
};

extern BSGFxEventBuffer* DAT_145aa46f8;

enum DIRECTION_VAL {
    DIRECTION_NONE,
    DIRECTION_UP,
    DIRECTION_RIGHT,
    DIRECTION_DOWN,
    DIRECTION_LEFT
};

class GFxConvertHandler {
public:
    void HandleDirectionalEvent(DIRECTION_VAL direction, bool pressed);
};

// src: PC_PDB_2019 0x1412aa710
void GFxConvertHandler::HandleDirectionalEvent(DIRECTION_VAL direction, bool pressed)
{
    AllocatorContext context(66);

    Scaleform::Key::Code code = Scaleform::Key::Escape;
    Scaleform::GFx::Event::EventType type = pressed ? Scaleform::GFx::Event::KeyDown : Scaleform::GFx::Event::KeyUp;
    switch (direction) {
    case DIRECTION_UP:
        code = Scaleform::Key::Up;
        break;
    case DIRECTION_RIGHT:
        code = Scaleform::Key::Right;
        break;
    case DIRECTION_DOWN:
        code = Scaleform::Key::Down;
        break;
    case DIRECTION_LEFT:
        code = Scaleform::Key::Left;
        break;
    }

    Scaleform::GFx::KeyEvent* event = DAT_145aa46f8->GetKeyEvent(type, code, 0, 0, 0);
    if (event) {
        BSUIScaleformData::SendUIScaleformEvent(InterfaceStrings::QTopMenu(), (Scaleform::GFx::Event*)event);
    }
}
}   // namespace f4m_1412aa710
