// src/f4staging/f4blk_140b70000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>

// @f4 0x140b7f980
namespace f4m_140b7f980 {
class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString& other);

private:
    const char* entry;
};

enum UI_MESSAGE_TYPE { kShow = 1, kHide = 3, kUserEvent = 6 };
enum MEM_CONTEXT { kUIContext = 0x42 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    MEM_CONTEXT previous;
};

class UIMessage {
public:
    virtual ~UIMessage();

private:
    BSFixedString menu;
    UI_MESSAGE_TYPE type;
};

class IUIMessageData : public UIMessage {
public:
    static void operator delete(void* storage);
};

class BSUIMessageData : public IUIMessageData {
public:
    virtual ~BSUIMessageData();

    void* data;
    BSFixedString text;
    unsigned int value;
};

class UIMessageDataFactory {
public:
    template <class T>
    static std::unique_ptr<T> CreateT();
};

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);

    template <class T>
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, std::unique_ptr<T>& message);
};

class UI {
public:
    bool GetMenuOpen(const BSFixedString& menu);
    bool IsPauseMenuDisabled() const { return pauseMenuDisableCount > 0; }

private:
    char beforePauseMenuDisableCount[0x1e8];
    unsigned int pauseMenuDisableCount;
};

class PlayerCharacter {
public:
    bool QIsBusyActivatingTeleportDoor() const;
};

class StartMenuBase {
protected:
    static bool QIsInRemapMode();
};

class PauseMenu : public StartMenuBase {
public:
    static void TogglePauseMenu();
};

namespace InterfaceStrings {
const BSFixedString& QPauseMenu();
const BSFixedString& QFavoritesMenu();
}

extern "C" UI* DAT_1458d0898;
extern "C" UIMessageQueue* DAT_1458d0ac8;
extern "C" PlayerCharacter* DAT_145aa4388;
extern "C" const BSFixedString DAT_145a67dc8;

// src: PC_PDB_2019 0x140b7f980
void PauseMenu::TogglePauseMenu()
{
    AutoMemContext context(kUIContext);
    if (QIsInRemapMode() || DAT_1458d0898->IsPauseMenuDisabled() ||
        DAT_145aa4388->QIsBusyActivatingTeleportDoor())
        return;
    UI* ui = DAT_1458d0898;
    const BSFixedString& pauseMenu = InterfaceStrings::QPauseMenu();
    if (ui->GetMenuOpen(pauseMenu)) {
        std::unique_ptr<BSUIMessageData> message = UIMessageDataFactory::CreateT<BSUIMessageData>();
        message->text = DAT_145a67dc8;
        UIMessageQueue* queue = DAT_1458d0ac8;
        const BSFixedString& menu = InterfaceStrings::QPauseMenu();
        queue->AddMessage(menu, kUserEvent, message);
    } else {
        UIMessageQueue* queue = DAT_1458d0ac8;
        const BSFixedString& favorites = InterfaceStrings::QFavoritesMenu();
        queue->AddMessage(favorites, kHide);
        queue = DAT_1458d0ac8;
        const BSFixedString& menu = InterfaceStrings::QPauseMenu();
        queue->AddMessage(menu, kShow);
    }
}
}   // namespace f4m_140b7f980

// @f4 0x140b7fac0
#pragma push_macro("SF_INLINE")
namespace f4m_140b7fac0 {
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
        VT_Int = 3,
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
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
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
    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    bool IsUndefined() const { return GetType() == VT_Undefined; }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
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

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// Saves and loads games.  src: PC_PDB_2019 (class name)
class BGSSaveLoadManager {
public:
    // src: PC_PDB_2019 (bound names)
    bool IsSavingAllowed() const;
    bool IsLoadingAllowed() const;
};
// The save/load manager singleton.  src: reasoned
extern BGSSaveLoadManager* DAT_145a735c8;

// A game difficulty.  src: PC_PDB_2019 (enum name)
enum DifficultyLevel {
    kDifficultySurvival = 6,   // src: reasoned (the pause menu turns saving off for it)
};

// The player.  src: PC_PDB_2019 (class name)
class PlayerCharacter {
public:
    // src: PC_PDB_2019 (bound name)
    DifficultyLevel GetDifficultyLevel() const;
};
// The player singleton.  src: reasoned
extern PlayerCharacter* DAT_145aa4388;

// The pause menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: IMenu::menuObj at +20)
class PauseMenu {
public:
    void InitMainList();

    uint8_t pad00[0x20];
    Scaleform::GFx::Value menuObj;   // +20
};

// Fills the pause menu's main list: which entries are enabled (saving only when the game allows it and the
// difficulty is not survival, loading when the game allows it).
// src: PC_PDB_2019 0x140b7fac0
void PauseMenu::InitMainList()
{
    MemoryContextScope memoryContext(0x42);
    Scaleform::GFx::Value args[7];
    args[0].SetBoolean(true);
    args[1].SetBoolean(false);
    args[2].SetBoolean(false);
    args[3].SetBoolean(false);
    args[4].SetBoolean(DAT_145a735c8 && DAT_145a735c8->IsSavingAllowed()
        && DAT_145aa4388->GetDifficultyLevel() != kDifficultySurvival);
    args[5].SetBoolean(DAT_145a735c8 && DAT_145a735c8->IsLoadingAllowed());
    args[6].SetBoolean(true);
    if (!menuObj.IsUndefined()) {
        menuObj.Invoke("InitList", 0, args, 7);
    }
}
}   // namespace f4m_140b7fac0
#pragma pop_macro("SF_INLINE")
