// src/f4staging/f4blk_140b50000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <functional>
#include "MemoryManager.h"

// @f4 0x140b55140
namespace f4m_140b55140 {
extern "C" void FUN_141b474c0(const char* path);

extern "C" int FUN_140b55140(void* self, const char* path)
{
    char* dot = const_cast<char*>(strrchr(path, '.'));
    if (dot != nullptr) {
        if (_stricmp(dot, ".ckm") == 0) {
            FUN_141b474c0(path);
        }
    }
    return 1;
}
}   // namespace f4m_140b55140

// @f4 0x140b55190
namespace f4m_140b55190 {
void FUN_141b474c0(const char* path);

int32_t FUN_140b55190(const char* path)
{
    const char* extension = strrchr(path, '.');
    if (extension && _stricmp(extension, ".ckm") == 0)
        FUN_141b474c0(path);
    return 1;
}
}   // namespace f4m_140b55190

// @f4 0x140b55310
#pragma push_macro("SF_INLINE")
namespace f4m_140b55310 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform




// A receiver of a message box's answer.  src: PC_PDB_2019 (class name)
class IMessageBoxCallback {
public:
    virtual ~IMessageBoxCallback();
};

// How a message box warns.  src: PC_PDB_2019 (enum name)
enum WARNING_TYPES {
    kWarning_ModManager = 0x14,
};

// Shows the game's message boxes.  src: PC_PDB_2019 (class name)
class MessageMenuManager {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateYesNoMessage(const char* title, const char* body, IMessageBoxCallback* callback, WARNING_TYPES type,
                            bool flag1, bool flag2);
};

// The message box singleton.  src: reasoned
extern MessageMenuManager* DAT_1458d0ae8;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // Resets the changed creations when the user answers yes.  src: PC_PDB_2019 (class name); layout src: reasoned
    // (0x10 bytes)
    class CreationChanged_ConfirmResetCallback : public IMessageBoxCallback {
    public:
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        CreationChanged_ConfirmResetCallback() : answer(0) {}
        int answer;
    };

    // The menu's movie root and whether creations were changed.  src: reasoned
    extern Scaleform::GFx::Value DAT_145a67600;
    extern bool DAT_145a675b7;

    // src: PC_PDB_2019 (bound name)
    void ConfirmCloseCC();
}

// When creations were changed, asks the user to confirm resetting them; otherwise closes the menu.
// src: PC_PDB_2019 0x140b55310
void CreationClub::ConfirmCloseCC()
{
    if (DAT_145a675b7) {
        DAT_1458d0ae8->CreateYesNoMessage("", "$ChangedCreations_ConfirmReset", new CreationChanged_ConfirmResetCallback(),
                                          kWarning_ModManager, false, false);
    } else {
        DAT_145a67600.Invoke("onConfirmCloseManager", 0, 0, 0);
    }
}
}   // namespace f4m_140b55310
#pragma pop_macro("SF_INLINE")

// @f4 0x140b55610
namespace f4m_140b55610 {
extern unsigned int DAT_145a67608;
extern unsigned __int64 DAT_145a67610;
extern unsigned __int64 DAT_145a67600;
extern unsigned int DAT_145a67628;
extern unsigned __int64 DAT_145a67630;
extern unsigned __int64 DAT_145a67620;
extern unsigned int DAT_145a67648;
extern unsigned __int64 DAT_145a67650;
extern unsigned __int64 DAT_145a67640;
extern unsigned int DAT_145a67668;
extern unsigned __int64 DAT_145a67670;
extern unsigned __int64 DAT_145a67660;
extern unsigned int DAT_145a67688;
extern unsigned __int64 DAT_145a67690;
extern unsigned __int64 DAT_145a67680;
void FUN_1420b9c80(unsigned __int64, void*, unsigned __int64);

void FUN_140b55610()
{
	if (((unsigned char)(DAT_145a67608 >> 6) & 1))
	{
	FUN_1420b9c80(DAT_145a67600, &DAT_145a67600, DAT_145a67610);
	DAT_145a67600 = 0;
	}
	unsigned int v0 = DAT_145a67628;
	DAT_145a67608 = 1;
	if (((unsigned char)(v0 >> 6) & 1))
	{
	FUN_1420b9c80(DAT_145a67620, &DAT_145a67620, DAT_145a67630);
	DAT_145a67620 = 0;
	}
	unsigned int v1 = DAT_145a67648;
	DAT_145a67628 = 1;
	if (((unsigned char)(v1 >> 6) & 1))
	{
	FUN_1420b9c80(DAT_145a67640, &DAT_145a67640, DAT_145a67650);
	DAT_145a67640 = 0;
	}
	unsigned int v2 = DAT_145a67668;
	DAT_145a67648 = 1;
	if (((unsigned char)(v2 >> 6) & 1))
	{
	FUN_1420b9c80(DAT_145a67660, &DAT_145a67660, DAT_145a67670);
	DAT_145a67660 = 0;
	}
	unsigned int v3 = DAT_145a67688;
	DAT_145a67668 = 1;
	if (((unsigned char)(v3 >> 6) & 1))
	{
	FUN_1420b9c80(DAT_145a67680, &DAT_145a67680, DAT_145a67690);
	DAT_145a67680 = 0;
	}
	DAT_145a67688 = 1;
}
}   // namespace f4m_140b55610

// @f4 0x140b55740
namespace f4m_140b55740 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state) throw();

struct Slot_140b55740 {
    char state[0x28];
};

extern int DAT_145a675d8;
extern Slot_140b55740* DAT_145a675e8;

void FUN_140b5d3f0(Slot_140b55740* slot) throw();
void FUN_142114350(Slot_140b55740* slot) throw();

void FUN_140b55740()
{
    DAT_145a675d8 = 0;
    for (int i = 0; i < 0x7d; ++i)
        FUN_140b5d3f0(&DAT_145a675e8[i]);
    Slot_140b55740* slots = DAT_145a675e8;
    if (slots) {
        void* block = (char*)slots - 8;
        int count = *(int*)block;
        Slot_140b55740* slot = slots + count;
        while (--count >= 0) {
            --slot;
            FUN_142114350(slot);
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Deallocate(block, false);
    }
    DAT_145a675e8 = 0;
}
}   // namespace f4m_140b55740

// @f4 0x140b55800
namespace f4m_140b55800 {
// The engine's ref-counted string handle.  src: PC_PDB_2019 (class name)
class BSFixedString;

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name)
enum UI_MESSAGE_TYPE {
    kMessage_Hide = 3,
};

// The queue of messages to the game's menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};

// The message queue singleton.  src: reasoned
extern UIMessageQueue* DAT_1458d0ac8;

namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QCreationClubMenu();
}

// An object whose two flags at +0x25 are set when changed creations need a reload.  src: reasoned
struct ReloadFlags {
    uint8_t pad00[0x25];
    bool reloadA;   // +25
    bool reloadB;   // +26
};
extern ReloadFlags* DAT_145aa4278;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // The actions waiting for the menu's next update (bits).  src: reasoned
    enum QUEUED_ACTION {
        kCleanup = 4,
    };

    // The queued actions, the updates left before the cleanup, and whether creations were changed.  src: reasoned
    extern uint32_t DAT_145a675d4;
    extern int DAT_145a675c4;
    extern bool DAT_145a675b7;

    // src: PC_PDB_2019 (bound names)
    void CleanupTextureData();
    void TryCleanUpTextureData();
}

// When a cleanup is queued and its wait is over: frees the menu's textures, hides the menu and, when creations were
// changed, asks for a reload.  src: PC_PDB_2019 0x140b55800
void CreationClub::TryCleanUpTextureData()
{
    if (((DAT_145a675d4 >> kCleanup) & 1) ? true : false) {
        if (DAT_145a675c4 == 0) {
            CleanupTextureData();
            DAT_145a675d4 &= ~(1u << kCleanup);
            UIMessageQueue* queue = DAT_1458d0ac8;
            queue->AddMessage(InterfaceStrings::QCreationClubMenu(), kMessage_Hide);
            if (DAT_145a675b7) {
                ReloadFlags* flags = DAT_145aa4278;
                flags->reloadA = true;
                flags->reloadB = true;
                DAT_145a675b7 = false;
            }
        } else {
            --DAT_145a675c4;
        }
    }
}
}   // namespace f4m_140b55800
