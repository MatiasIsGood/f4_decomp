// src/f4staging/f4blk_140bc0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140bc3700
#pragma push_macro("SF_INLINE")
namespace f4m_140bc3700 {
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



class TESForm;

// What a visitor returns.  src: PC_PDB_2019 (enum name BSContainer::ForEachResult); values src: reasoned
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

// A form type.  src: PC_PDB_2019 (enum name)
enum ENUM_FORM_ID {
};

// The game's loaded data.  src: PC_PDB_2019 (class name); layout src: reasoned (one array of forms per form type from
// +68)
class TESDataHandler {
public:
    // An array of form pointers.  src: reasoned (data, capacity, size; 0x18 bytes)
    struct FormArray {
        TESForm** data;
        uint32_t capacity;
        uint32_t pad0C;
        uint32_t size;
        uint32_t pad14;
        struct iterator {
            iterator(TESForm** item) : current(item) {}
            TESForm*& operator*() const { return *current; }
            iterator& operator++()
            {
                ++current;
                return *this;
            }
            bool operator!=(const iterator& other) const { return current != other.current; }
            TESForm** current;
        };
        iterator begin()
        {
            TESForm** item = 0;
            if (size) {
                item = data;
            }
            return iterator(item);
        }
        iterator end()
        {
            TESForm** item;
            if (!size) {
                item = 0;
            } else {
                item = data + size;
            }
            return iterator(item);
        }
    };

    // Calls the functor on each form of a type until it stops.  src: modding community (Buffout 4 PDB name
    // TESDataHandler::ForEachFormOfType); body src: reasoned (the game's out-of-line copy)
    template <class F>
    void ForEachFormOfType(ENUM_FORM_ID type, F& functor)
    {
        FormArray& forms = formArrays[type];
        for (FormArray::iterator it = forms.begin(), end = forms.end(); it != end; ++it) {
            if (*it && functor(*it) == BSContainer::kStop) {
                break;
            }
        }
    }

    uint8_t pad000[0x68];
    FormArray formArrays[1];   // +68
};
// The data handler.  src: PC_PDB_2019 (TESDataHandler* pinstanceS)
extern TESDataHandler* DAT_1458cf080;

// The audio system.  src: PC_PDB_2019 (class name); layout src: reasoned (the volume the audio settings show)
class BSAudioManager {
public:
    uint8_t pad000[0x210];
    float masterVolume;   // +210
};
// BSAudioManager::QPlatformInstance  // src: PC_PDB_2019 0x141ac9a70
BSAudioManager* FUN_141ac9a70();

// Audio conversions.  src: PC_PDB_2019 (namespace name)
namespace BSAudioUtil {
    // src: PC_PDB_2019 (bound name)
    float AudioVolumeToSlider(float volume);
}

namespace Scaleform {
namespace GFx {
    // A Scaleform movie.  src: PC_PDB_2019 (class name)
    class Movie;
}
}

// The start menu's settings helpers.  src: PC_PDB_2019 (namespace name)
namespace nsStartMenu_Settings {
    // Marks the settings of each form as shown in the movie.  src: PC_PDB_2019 (class name); layout src: reasoned
    // (the movie and the options array)
    class MarkAsShownFunctor {
    public:
        MarkAsShownFunctor(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value& options) : movie(movie), options(&options) {}
        // src: PC_PDB_2019 (bound name)
        BSContainer::ForEachResult operator()(TESForm* form);
        Scaleform::GFx::Movie* movie;
        Scaleform::GFx::Value* options;
    };
}

// The menu the main menu and its submenus share.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: IMenu::uiMovie at +40)
class StartMenuBase {
public:
    uint8_t pad000[0x40];
    Scaleform::GFx::Movie* uiMovie;   // +40
protected:
    void SendAudioOptions(Scaleform::GFx::Value& arOptionArray);
};

// Fills the first audio option from the master volume, then marks the settings shown.  src: PC_PDB_2019 0x140bc3700
void StartMenuBase::SendAudioOptions(Scaleform::GFx::Value& arOptionArray)
{
    Scaleform::GFx::Value option;
    if (arOptionArray.GetElement(0, &option)) {
        float volume = BSAudioUtil::AudioVolumeToSlider(FUN_141ac9a70()->masterVolume);
        option.SetMember("ID", Scaleform::GFx::Value(27u));
        option.SetMember("value", Scaleform::GFx::Value(volume));
        option.SetMember("defaultVal", Scaleform::GFx::Value(1.0));
    }
    TESDataHandler* dataHandler = DAT_1458cf080;
    if (dataHandler) {
        nsStartMenu_Settings::MarkAsShownFunctor functor(uiMovie, arOptionArray);
        dataHandler->ForEachFormOfType(ENUM_FORM_ID(134), functor);
    }
}
}   // namespace f4m_140bc3700
#pragma pop_macro("SF_INLINE")
