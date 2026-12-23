#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <new>

// src: PDB 1.10.155 (the game's global new over the memory manager, its parameter)
inline void* operator new(size_t a_size)
{
    return MemoryManager::Instance().Allocate(a_size, 0, false);
}

namespace BSStringPool
{
    class Entry;
}

// Interned string handle; its constructor and comparison are the game's.
class BSFixedString
{
public:
    BSFixedString(const char* a_cstr);

    bool operator==(const BSFixedString& a_other) const
    {
        return pData == a_other.pData;
    }

    BSStringPool::Entry* pData;     // 0x00
};

// A count the object keeps itself.
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted()
        : uiRefCount(0)
    {
    }

    unsigned int uiRefCount;        // 0x00
};

// What a message box calls with the button pressed.
class IMessageBoxCallback : public BSIntrusiveRefCounted
{
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(char a_button) = 0;
};

enum WARNING_TYPES
{
    WARN_INGAME_MESSAGE = 0x1a
};

class MessageMenuManager
{
public:
    static MessageMenuManager& QInstance();

    void Create(const char* a_headerText, const char* a_bodyText, IMessageBoxCallback* a_callback,
        WARNING_TYPES a_warningContext, const char* a_button1, const char* a_button2, const char* a_button3,
        const char* a_button4, bool a_ensureUnique);
};

extern MessageMenuManager* DAT_1458d0ae8;      // the message menu manager's instance

enum UI_MESSAGE_TYPE
{
    UIMT_HIDE = 3
};

class UIMessageQueue
{
public:
    static UIMessageQueue& QInstance();

    void AddMessage(const BSFixedString& a_message, UI_MESSAGE_TYPE a_type);
};

extern UIMessageQueue* DAT_1458d0ac8;          // the UI message queue's instance

namespace InterfaceStrings
{
    const BSFixedString& QContainerMenu();
}

// src: PDB 1.10.155 (the two settings): how many entries a container needs before taking all asks, and the question
extern SettingT<GameSettingCollection> sConfirmContainerTakeAll;
extern SettingT<INISettingCollection> uConfirmContainerTakeAllMinimumItems;

namespace UserEvents
{
    const BSFixedString& QYButton();
    const BSFixedString& QL3();
    const BSFixedString& QR3();
}

extern unsigned int DAT_145a66d78;      // guard of the Cancel string
extern BSFixedString DAT_145a66d70;     // the Cancel string
extern void FUN_142bcb9e0();            // destructor of the Cancel string
extern unsigned int DAT_145a66db8;      // guard of the XButton string
extern BSFixedString DAT_145a66db0;     // the XButton string
extern void FUN_142bcba20();            // destructor of the XButton string

namespace Scaleform
{
    namespace GFx
    {
        // A script value; calling a method of a display object goes through its object interface.
        class Value
        {
        public:
            enum ValueType
            {
                VT_DisplayObject = 10
            };

            enum ValueTypeControl
            {
                VTC_TypeMask = 0x8f
            };

            class ObjectInterface
            {
            public:
                bool Invoke(void* a_object, Value* a_result, const char* a_method, const Value* a_arguments,
                    unsigned __int64 a_count, bool a_displayObject);
            };

            union ValueUnion
            {
                void* pData;
            };

            bool IsDisplayObject() const
            {
                return (Type & VTC_TypeMask) == VT_DisplayObject;
            }

            bool Invoke(const char* a_method, Value* a_result, const Value* a_arguments, unsigned __int64 a_count)
            {
                return pObjectInterface->Invoke(mValue.pData, a_result, a_method, a_arguments, a_count, IsDisplayObject());
            }

            bool Invoke(const char* a_method, Value* a_result = 0)
            {
                return Invoke(a_method, a_result, 0, 0);
            }

            ObjectInterface* pObjectInterface;   // 0x00
            ValueType Type;                      // 0x08
            ValueUnion mValue;                   // 0x10
            unsigned __int64 DataAux;            // 0x18
        };
    }
}

// The engine's dynamic array, on the shared base types.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

struct InventoryUserUIInterfaceEntry;

class InventoryUserUIInterface
{
public:

    void* unk000;                   // 0x000
    void* unk008;                   // 0x008
    void* unk010;                   // 0x010
    void* unk018;                   // 0x018
    void* unk020;                   // 0x020
    void* unk028;                   // 0x028
    void* unk030;                   // 0x030
    void* unk038;                   // 0x038
    void* unk040;                   // 0x040
    void* unk048;                   // 0x048
    void* unk050;                   // 0x050
    void* unk058;                   // 0x058
    BSTArray<InventoryUserUIInterfaceEntry> StackedEntriesA;   // 0x060

    void* unk078;                   // 0x078
};

class IMenu
{
public:
    virtual ~IMenu();


    void* unk008;                   // 0x008
    void* unk010;                   // 0x010
    void* unk018;                   // 0x018
    Scaleform::GFx::Value MenuObj;  // 0x020

    void* unk040;                   // 0x040
    void* unk048;                   // 0x048
    void* unk050;                   // 0x050
    void* unk058;                   // 0x058
    void* unk060;                   // 0x060
    void* unk068;                   // 0x068
};

class GameMenuBase : public IMenu
{
public:

    void* unk070;                   // 0x070
    void* unk078;                   // 0x078
    void* unk080;                   // 0x080
    void* unk088;                   // 0x088
    void* unk090;                   // 0x090
    void* unk098;                   // 0x098
    void* unk0A0;                   // 0x0A0
    void* unk0A8;                   // 0x0A8
    void* unk0B0;                   // 0x0B0
    void* unk0B8;                   // 0x0B8
    void* unk0C0;                   // 0x0C0
    void* unk0C8;                   // 0x0C8
    void* unk0D0;                   // 0x0D0
    void* unk0D8;                   // 0x0D8
};

enum ContainerMenuMode
{
    WORKBENCH = 6
};

class ContainerMenuBase : public GameMenuBase
{
public:
    void SetMessageBoxMode(bool a_messageBoxMode);

protected:
    void UpdatePlayerHasJunk();

public:

    void* unk0E0;                   // 0x0E0
    void* unk0E8;                   // 0x0E8
    void* unk0F0;                   // 0x0F0
    void* unk0F8;                   // 0x0F8
    void* unk100;                   // 0x100
    void* unk108;                   // 0x108
    void* unk110;                   // 0x110
    void* unk118;                   // 0x118
    void* unk120;                   // 0x120
    void* unk128;                   // 0x128
    void* unk130;                   // 0x130
    void* unk138;                   // 0x138
    void* unk140;                   // 0x140
    void* unk148;                   // 0x148
    void* unk150;                   // 0x150
    void* unk158;                   // 0x158
    void* unk160;                   // 0x160
    void* unk168;                   // 0x168
    void* unk170;                   // 0x170
    void* unk178;                   // 0x178
    void* unk180;                   // 0x180
    void* unk188;                   // 0x188
    void* unk190;                   // 0x190
    void* unk198;                   // 0x198
    void* unk1A0;                   // 0x1A0
    void* unk1A8;                   // 0x1A8
    void* unk1B0;                   // 0x1B0
    void* unk1B8;                   // 0x1B8
    void* unk1C0;                   // 0x1C0
    void* unk1C8;                   // 0x1C8
    void* unk1D0;                   // 0x1D0
    void* unk1D8;                   // 0x1D8
    void* unk1E0;                   // 0x1E0
    void* unk1E8;                   // 0x1E8
    void* unk1F0;                   // 0x1F0
    void* unk1F8;                   // 0x1F8
    void* unk200;                   // 0x200
    void* unk208;                   // 0x208
    void* unk210;                   // 0x210
    void* unk218;                   // 0x218
    InventoryUserUIInterface ContainerInv;   // 0x220

    void* unk2A0;                   // 0x2A0
    void* unk2A8;                   // 0x2A8
    void* unk2B0;                   // 0x2B0
    void* unk2B8;                   // 0x2B8
    void* unk2C0;                   // 0x2C0
    void* unk2C8;                   // 0x2C8
    void* unk2D0;                   // 0x2D0
    void* unk2D8;                   // 0x2D8
    void* unk2E0;                   // 0x2E0
    void* unk2E8;                   // 0x2E8
    void* unk2F0;                   // 0x2F0
    void* unk2F8;                   // 0x2F8
    void* unk300;                   // 0x300
    void* unk308;                   // 0x308
    void* unk310;                   // 0x310
    void* unk318;                   // 0x318
    void* unk320;                   // 0x320
    void* unk328;                   // 0x328
    void* unk330;                   // 0x330
    void* unk338;                   // 0x338
    void* unk340;                   // 0x340
    void* unk348;                   // 0x348
    void* unk350;                   // 0x350
    void* unk358;                   // 0x358
    void* unk360;                   // 0x360
    void* unk368;                   // 0x368
    void* unk370;                   // 0x370
    void* unk378;                   // 0x378
    void* unk380;                   // 0x380
    void* unk388;                   // 0x388
    void* unk390;                   // 0x390
    void* unk398;                   // 0x398
    void* unk3A0;                   // 0x3A0
    void* unk3A8;                   // 0x3A8
    void* unk3B0;                   // 0x3B0
    void* unk3B8;                   // 0x3B8
    void* unk3C0;                   // 0x3C0
    void* unk3C8;                   // 0x3C8
    void* unk3D0;                   // 0x3D0
    void* unk3D8;                   // 0x3D8
    void* unk3E0;                   // 0x3E0
    void* unk3E8;                   // 0x3E8
    void* unk3F0;                   // 0x3F0
    void* unk3F8;                   // 0x3F8
    void* unk400;                   // 0x400
    void* unk408;                   // 0x408
    ContainerMenuMode eMode;         // 0x410

    void* unk418;                   // 0x418
    void* unk420;                   // 0x420
    void* unk428;                   // 0x428
};

namespace nsContainerMenu
{
    // Asks whether to take everything.
    class ConfirmTakeAllTheThingsCallback : public IMessageBoxCallback
    {
    public:
        ConfirmTakeAllTheThingsCallback(ContainerMenuBase* a_menu)
            : pThisMenu(a_menu)
        {
        }

        virtual void operator()(char a_button);

        ContainerMenuBase* pThisMenu;   // 0x10
    };
}

class BSGFxShaderFXTarget;

class ContainerMenu : public ContainerMenuBase
{
public:
    virtual bool OnButtonEventRelease(const BSFixedString& a_eventName);

protected:
    void TakeAllItems();
    void StoreAllMiscItems();

public:
    BSGFxShaderFXTarget* pPickpocketInfo_mc;    // 0x430
    unsigned int uiValueStolenFromContainer;    // 0x438
    bool bContainerAccessed;                    // 0x43C
    bool bAddedTempItems;                       // 0x43D
    bool bPlantedExplosiveWeapon;               // 0x43E
    bool ContainerIsAnimatingOpen;              // 0x43F
};

inline MessageMenuManager& MessageMenuManager::QInstance()
{
    return *DAT_1458d0ae8;
}

inline UIMessageQueue& UIMessageQueue::QInstance()
{
    return *DAT_1458d0ac8;
}

namespace
{
    // The "Cancel" user event. This accessor is inlined at its call.
    inline const BSFixedString& QCancel()
    {
        // Q14: initialisation of the function-local static, written out.
        unsigned int flags = DAT_145a66d78;
        if ((flags & 1) == 0)
        {
            flags |= 1;
            DAT_145a66d78 = flags;
            new (&DAT_145a66d70) BSFixedString("Cancel");
            atexit(FUN_142bcb9e0);
        }
        return DAT_145a66d70;
    }

    // The "XButton" user event. This accessor is inlined at its call.
    inline const BSFixedString& QXButton()
    {
        // Q14: initialisation of the function-local static, written out.
        unsigned int flags = DAT_145a66db8;
        if ((flags & 1) == 0)
        {
            flags |= 1;
            DAT_145a66db8 = flags;
            new (&DAT_145a66db0) BSFixedString("XButton");
            atexit(FUN_142bcba20);
        }
        return DAT_145a66db0;
    }
}

// src: PC_PDB_2019 0x1412640b0
bool ContainerMenu::OnButtonEventRelease(const BSFixedString& a_eventName)
{
    bool bResult = true;
    if (a_eventName == QCancel())
    {
        UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QContainerMenu(), UIMT_HIDE);
    }
    else if (a_eventName == QXButton())
    {
        if (ContainerInv.StackedEntriesA.size >= uConfirmContainerTakeAllMinimumItems.uValue.u)
        {
            MessageMenuManager::QInstance().Create("", sConfirmContainerTakeAll.uValue.str,
                new nsContainerMenu::ConfirmTakeAllTheThingsCallback(this), WARN_INGAME_MESSAGE, "$OK", "$Cancel", 0, 0,
                false);
            SetMessageBoxMode(true);
        }
        else
        {
            TakeAllItems();
        }
    }
    else if (a_eventName == UserEvents::QYButton())
    {
        if (eMode == WORKBENCH)
        {
            StoreAllMiscItems();
            UpdatePlayerHasJunk();
        }
        else
        {
            MenuObj.Invoke("onToggleEquip");
        }
    }
    else if (a_eventName == UserEvents::QL3())
    {
        MenuObj.Invoke("requestSort");
    }
    else if (a_eventName == UserEvents::QR3())
    {
        MenuObj.Invoke("onInspect");
    }
    else
    {
        bResult = false;
    }
    return bResult;
}
