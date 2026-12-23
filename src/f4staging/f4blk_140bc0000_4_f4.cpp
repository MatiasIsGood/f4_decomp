// src/f4staging/f4blk_140bc0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140bc44b0
#pragma push_macro("SF_INLINE")
namespace f4m_140bc44b0 {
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
        VT_Number = 5,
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
        bool PushBack(void* data, const Value& value);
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
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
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

    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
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




// A Scaleform movie.  src: PC_PDB_2019 (class name)
namespace Scaleform {
namespace GFx {
class Movie {
public:
    // Scaleform::GFx::Movie::CreateObject  // src: PC_PDB_2019 0x1420ff480 (the shared symbol map does not bind its
    // decorated name)
    void FUN_1420ff480(Value* value, const char* className, const Value* args, unsigned int argCount);
};
}  // namespace GFx
}  // namespace Scaleform

class TESFile;
class TESForm;
// A part of a form.  src: PC_PDB_2019 (class name); virtual functions src: modding community (CommonLibF4)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitializeDataComponent(TESFile* file);
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void CopyComponent(BaseFormComponent* component, TESForm* owner);
};

// A form.  src: PC_PDB_2019 (class name and layout)
class TESForm : public BaseFormComponent {
public:
    uint64_t SourceFiles;            // +08 (a TESFileContainer)
    unsigned int iFormFlags;         // +10
    unsigned int iFormID;            // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;         // +1A
    uint8_t pad1B[0x5];
};

// A form's name.  src: PC_PDB_2019 (class name); virtual functions src: modding community (CommonLibF4)
class TESFullName : public BaseFormComponent {
public:
    virtual const char* GetFullName() const;
    virtual unsigned int GetFullNameLength() const;
    uint8_t pad08[0x8];
};

// The audio side of a sound category.  src: PC_PDB_2019 (class name)
class BSISoundCategory {
public:
    virtual ~BSISoundCategory();
};

// A sound category, with its volume and whether the settings menu shows it.  src: PC_PDB_2019 (class name and bases);
// layout src: reasoned (the volume, the flags and the default menu volume the settings menu reads)
class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory {
public:
    // The category's flags.  src: reasoned (bit 1: shown in the settings menu)
    enum {
        kShouldAppearOnMenu = 1 << 1,
    };
    uint8_t pad38[0x10];
    float volumeMult;                 // +48
    uint8_t pad4C[0x14];
    unsigned int flags;               // +60
    uint8_t pad64[0x10];
    uint16_t defaultMenuValue;        // +74
};

// What a visitor returns.  src: PC_PDB_2019 (enum name BSContainer::ForEachResult); values src: reasoned
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

// Audio conversions.  src: PC_PDB_2019 (namespace name)
namespace BSAudioUtil {
    // src: PC_PDB_2019 (bound name)
    float AudioVolumeToSlider(float volume);
}

// The start menu's settings helpers.  src: PC_PDB_2019 (namespace name)
namespace nsStartMenu_Settings {
    // Adds an entry for each sound category the settings menu shows.  src: PC_PDB_2019 (class name and layout)
    class MarkAsShownFunctor {
    public:
        BSContainer::ForEachResult operator()(TESForm* apForm);
        Scaleform::GFx::Movie& rUIMovie;
        Scaleform::GFx::Value& rEntryList;
    };
}

// Adds a settings entry (name, id, volume and default volume) for a sound category that the menu shows.
// src: PC_PDB_2019 0x140bc44b0
BSContainer::ForEachResult nsStartMenu_Settings::MarkAsShownFunctor::operator()(TESForm* apForm)
{
    BGSSoundCategory* category = static_cast<BGSSoundCategory*>(apForm);
    bool shown = (category->flags & BGSSoundCategory::kShouldAppearOnMenu) != 0;
    if (shown) {
        Scaleform::GFx::Value entry;
        float volume = BSAudioUtil::AudioVolumeToSlider(category->volumeMult);
        float defaultVolume = BSAudioUtil::AudioVolumeToSlider((float)category->defaultMenuValue * (1.0f / 65535.0f));
        rUIMovie.FUN_1420ff480(&entry, 0, 0, 0);
        entry.SetMember("text", Scaleform::GFx::Value(category->GetFullName()));
        entry.SetMember("ID", Scaleform::GFx::Value(category->iFormID));
        entry.SetMember("value", Scaleform::GFx::Value(volume));
        entry.SetMember("defaultVal", Scaleform::GFx::Value(defaultVolume));
        rEntryList.PushBack(entry);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140bc44b0
#pragma pop_macro("SF_INLINE")
