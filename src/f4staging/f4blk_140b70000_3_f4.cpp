// src/f4staging/f4blk_140b70000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>

// @f4 0x140b73eb0
#pragma push_macro("SF_INLINE")
namespace f4m_140b73eb0 {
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




class DynamicMemoryManagementPol;
// The engine's string.  src: PC_PDB_2019 (class name)
template <class C, int N, class Policy>
class BSStringT {
public:
    const C* c_str() const { return data ? data : ""; }
    C* data;
    uint16_t size;
    uint16_t capacity;
};

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // The actions waiting for the menu's next update (bits).  src: reasoned
    enum QUEUED_ACTION {
        kFinishInit = 0,
        kPopulateData = 1,
        kClose = 2,
        kTextEntered = 3,
        kCleanup = 4,
    };

    // The queued actions, the menu's movie roots, the text the user typed and two menu states.  src: reasoned
    extern uint32_t DAT_145a67a2c;
    extern Scaleform::GFx::Value DAT_145a67a40;
    extern Scaleform::GFx::Value DAT_145a67a60;
    extern BSStringT<char, -1, DynamicMemoryManagementPol> DAT_145a67b30;
    extern bool DAT_145a67a18;

    // src: PC_PDB_2019 (bound names)
    void FinishInitModManager();
    bool AttemptToCloseManager(Scaleform::GFx::Value& menuObject);
    void PopulateModData();
    void HandleQueuedActions(Scaleform::GFx::Value arMenuObj);
}

// The game's data handler, whether the game waits for its data, and whether the data is loaded.  src: reasoned
extern void* DAT_1458cf080;
extern bool DAT_14377fe60;
extern bool DAT_145aa425d;

// Runs the actions queued for the menu: finishing its start, closing it, filling it with data, and passing on the
// text typed on the virtual keyboard.  src: PC_PDB_2019 0x140b73eb0
void ModManager::HandleQueuedActions(Scaleform::GFx::Value arMenuObj)
{
    if ((((DAT_145a67a2c >> kFinishInit) & 1) ? true : false) && !(((DAT_145a67a2c >> kCleanup) & 1) ? true : false) &&
        DAT_1458cf080 && (!DAT_14377fe60 || DAT_145aa425d)) {
        FinishInitModManager();
    }
    if ((((DAT_145a67a2c >> kClose) & 1) ? true : false) && DAT_145aa425d && !DAT_145a67a18) {
        AttemptToCloseManager(arMenuObj);
    }
    if (((DAT_145a67a2c >> kPopulateData) & 1) ? true : false) {
        PopulateModData();
    }
    if (((DAT_145a67a2c >> kTextEntered) & 1) ? true : false) {
        Scaleform::GFx::Value text(DAT_145a67b30.c_str());
        DAT_145a67a40.Invoke("onVKBTextEntered", 0, &text, 1);
        DAT_145a67a60.Invoke("onVKBTextEntered", 0, &text, 1);
        DAT_145a67a2c &= ~(1u << kTextEntered);
    }
}
}   // namespace f4m_140b73eb0
#pragma pop_macro("SF_INLINE")
