// src/f4staging/f4blk_140b30000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140b39660
namespace f4m_140b39660 {
namespace Scaleform {
namespace GFx {
class Value {
public:
    Value(double number) : objectInterface(nullptr), type(VT_Number) { data.number = number; }

    ~Value() {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
        type = VT_Undefined;
    }

    bool IsDisplayObject() const { return (type & VTF_TypeMask) == VT_DisplayObject; }

    bool Invoke(const char* method, Value* result, const Value* args, uint64_t count) const {
        return objectInterface->Invoke(data.object, result, method, args, count, IsDisplayObject());
    }

private:
    bool IsManagedValue() const { return (static_cast<unsigned char>(type >> 6) & 1) != 0; }

    class ObjectInterface {
    public:
        bool Invoke(void* object, Value* result, const char* method, const Value* args, uint64_t count, bool displayObject);
        void ObjectRelease(Value* value, void* object);
    };

    enum ValueType : unsigned { VT_Undefined = 0, VT_Number = 5, VT_DisplayObject = 10, VTF_TypeMask = 0x8f };
    ObjectInterface* objectInterface;
    ValueType type;
    union {
        double number;
        void* object;
    } data;
    uint64_t auxiliary;
};
}
}

enum MEM_CONTEXT { kMenuMemoryContext = 0x44 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    MEM_CONTEXT previous;
};

class LevelUpMenu {
protected:
    void OnLeftStickInput(float x, float y);

private:
    unsigned char menuState[0xe8];
    Scaleform::GFx::Value perkGrid;
};

// src: PC_PDB_2019 0x140b39660
void LevelUpMenu::OnLeftStickInput(float x, float y) {
    AutoMemContext context(kMenuMemoryContext);
    if (perkGrid.IsDisplayObject()) {
        Scaleform::GFx::Value args[2] = {x, y};
        perkGrid.Invoke("onLeftStickInput", nullptr, args, 2);
    }
}
}   // namespace f4m_140b39660

// @f4 0x140b397a0
namespace f4m_140b397a0 {
namespace Scaleform {
namespace GFx {
class Value {
public:
    Value(double number) : objectInterface(nullptr), type(VT_Number) { data.number = number; }

    ~Value() {
        if ((static_cast<unsigned char>(type >> kManagedFlagBit) & 1) != 0) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
        type = VT_Undefined;
    }

    bool Invoke(const char* method, Value* result, const Value* args, uint64_t count) const {
        return objectInterface->Invoke(data.object, result, method, args, count,
                                       (type & VTF_TypeMask) == VT_DisplayObject);
    }

private:
    class ObjectInterface {
    public:
        bool Invoke(void* object, Value* result, const char* method, const Value* args, uint64_t count,
                    bool displayObject);
        void ObjectRelease(Value* value, void* object);
    };

    enum ValueType : unsigned int { VT_Undefined = 0, VT_Number = 5, VT_DisplayObject = 10, VTF_TypeMask = 0x8f };
    enum { kManagedFlagBit = 6 };
    ObjectInterface* objectInterface;
    ValueType type;
    union {
        double number;
        void* object;
    } data;
    uint64_t auxiliary;
};
}
}

enum MEM_CONTEXT { kMenuMemoryContext = 0x44 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    MEM_CONTEXT previous;
};

class BSInputDeviceManager;
extern BSInputDeviceManager* DAT_145a5f668;
extern "C" bool FUN_141b2bf40(const BSInputDeviceManager* manager); // IsGamepadEnabled
extern const float DAT_14377e028; // Grid zoom speed.
extern const float DAT_14377e040; // Non-gamepad zoom multiplier.
extern float DAT_145b5b6d0; // Frame delta time.

class LevelUpMenu {
protected:
    void ZoomGrid(float amount);

private:
    unsigned char menuState[0xe8];
    Scaleform::GFx::Value perkGrid;
};

// src: PC_PDB_2019 0x140b397a0
void LevelUpMenu::ZoomGrid(float amount) {
    AutoMemContext context(kMenuMemoryContext);
    float inputScale = 1.0f;
    if (!FUN_141b2bf40(DAT_145a5f668))
        inputScale = DAT_14377e040;
    Scaleform::GFx::Value args[1] = {inputScale * amount * DAT_14377e028 * DAT_145b5b6d0};
    perkGrid.Invoke("ZoomGrid", nullptr, args, 1);
}
}   // namespace f4m_140b397a0

// @f4 0x140b39970
#pragma push_macro("SF_INLINE")
namespace f4m_140b39970 {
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
        VT_Number = 5,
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
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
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
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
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

class Movie;

// A call from a movie into game code.  src: PC_PDB_2019 (class name and layout)
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};

}  // namespace GFx
}  // namespace Scaleform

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
    // src: PC_PDB_2019 (bound name)
    void Deallocate(void* block, bool aligned);

    // A block of scratch memory that lives as long as the object.  src: PC_PDB_2019 (class name); layout src:
    // reasoned (one pointer)
    class AutoScrapBuffer {
    public:
        // src: PC_PDB_2019 (bound names)
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();
        void* GetPtr() const { return pData; }

        void* pData;
    };

protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: PC_PDB_2019 (cbuffer, uiinitFence)
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// The empty string.  src: reasoned
extern const char DAT_142c4bb83[];

// The heap policy of BSStringT.  src: PC_PDB_2019 (class name)
class DynamicMemoryManagementPol;

// The engine's string.  src: PC_PDB_2019 (class name and layout); member functions src: reasoned (the inlined code)
template <class C, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT()
    {
        C* string = pString;
        if (string) {
            MemoryManager::GetSingleton().Deallocate(string, false);
        }
    }
    // src: PC_PDB_2019 (bound name)
    bool Set(const C* string, uint64_t maxLength);
    const C* c_str() const { return pString ? pString : DAT_142c4bb83; }
    __forceinline unsigned int GetLength() const { return sLen == 0xffff ? static_cast<unsigned int>(strlen(pString)) : sLen; }

    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace Scaleform {
// Scaleform's counted pointer.  src: modding community (Scaleform SDK)
template <class C>
class Ptr {
public:
    C& operator*() const { return *pObject; }
    C* pObject;
};
}

// The game's helpers for menus.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void CreateManagedString(Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* result, const char* string);
}

// A record of the game's data.  src: PC_PDB_2019 (class name)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    static TESForm* GetFormByNumericID(unsigned int formID);
};

// A perk.  src: PC_PDB_2019 (class name); layout src: reasoned (the next rank at +80)
class BGSPerk : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    void BuildDescriptionString(BSString& description) const;

    uint8_t pad000[0x80];
    BGSPerk* nextPerk;   // +80
};

// The Pip-Boy's perk data.  src: PC_PDB_2019 (class name)
class PipboyPerksData {
public:
    // src: PC_PDB_2019 (bound name)
    static void GetPerkRankInfo(const BGSPerk* perk, const BGSPerk*& firstRank, unsigned int& rank,
        unsigned int& rankCount);
};

// A menu.  src: PC_PDB_2019 (class name and layout)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x38];
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;   // +40
};

// The level-up menu.  src: PC_PDB_2019 (class name)
class LevelUpMenu : public IMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    void GetPerkDescByRank(unsigned int aPerkID, unsigned int aRankToShow, Scaleform::GFx::Value* apReturnObj);
};

// Gives the description of one rank of a perk, as a string of the menu's movie.
// src: PC_PDB_2019 0x140b39970
void LevelUpMenu::GetPerkDescByRank(unsigned int aPerkID, unsigned int aRankToShow, Scaleform::GFx::Value* apReturnObj)
{
    BGSPerk* perk = static_cast<BGSPerk*>(TESForm::GetFormByNumericID(aPerkID));
    unsigned int uihighestPlayerPerkRank = 0;
    unsigned int uimaxPerkRank = 0;
    const BGSPerk* plowestPerkInChain = 0;
    PipboyPerksData::GetPerkRankInfo(perk, plowestPerkInChain, uihighestPlayerPerkRank, uimaxPerkRank);
    for (unsigned int i = 0; perk && i < aRankToShow && i < uimaxPerkRank - 1; ++i) {
        perk = perk->nextPerk;
    }
    if (perk) {
        BSString tmp;
        perk->BuildDescriptionString(tmp);
        if (tmp.GetLength()) {
            Scaleform::GFx::Value tempVal;
            UIUtils::CreateManagedString(*uiMovie, apReturnObj, tmp.c_str());
        }
    }
}
}   // namespace f4m_140b39970
#pragma pop_macro("SF_INLINE")
