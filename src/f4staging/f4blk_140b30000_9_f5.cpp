// src/f4staging/f4blk_140b30000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <cmath>

// @f4 0x140b39340
#pragma push_macro("SF_INLINE")
namespace f4m_140b39340 {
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
        VT_Array = 9,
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
    bool IsArray() const { return GetType() == VT_Array; }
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

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

class TESForm;
class BGSPerk;

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and their destructors, called by
// placeholder as BSTArray.h says.  src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* array);
void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
    }
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

// Adds the perks the player can see to the grid's entries.  src: PC_PDB_2019 (class name); layout src: reasoned
class PerkAccumulatorFunc {
public:
    PerkAccumulatorFunc(Scaleform::GFx::Value& entries) : pEntries(&entries) {}
    // src: PC_PDB_2019 (bound name)
    BSContainer::ForEachResult operator()(TESForm* form);

    Scaleform::GFx::Value* pEntries;
    BSTArray<BGSPerk*, BSTArrayHeapAllocator> perks;
};

// The game's data.  src: PC_PDB_2019 (class name); layout src: reasoned (the perks at +950)
class TESDataHandler {
public:
    uint8_t pad000[0x950];
    TESForm** perks;          // +950
    uint32_t perkCapacity;
    uint32_t pad95C;
    uint32_t perkCount;       // +960
};
// The data handler singleton.  src: PC_PDB_2019 (TESDataHandler* pinstanceS)
extern TESDataHandler* DAT_1458cf080;

// The player.  src: PC_PDB_2019 (class name); layout src: reasoned (the unspent perk points at +CF1)
class PlayerCharacter {
public:
    uint8_t pad000[0xcf1];
    uint8_t perkCount;        // +CF1
};
// The player singleton.  src: reasoned
extern PlayerCharacter* DAT_145aa4388;

// The width and height of the screen.  src: reasoned
extern unsigned int DAT_146541f68;
extern unsigned int DAT_146541f6c;

// A menu.  src: PC_PDB_2019 (class name and layout)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
};

// The level-up menu.  src: PC_PDB_2019 (class name); layout src: reasoned (the uses below)
class LevelUpMenu : public IMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    void PopulateGrid();

    uint8_t pad40[0xa8];
    Scaleform::GFx::Value GridObj;   // +E8
};

// Fills the perk grid: the perks, the player's unspent perk points, and whether the screen is 16:10.
// src: PC_PDB_2019 0x140b39340
void LevelUpMenu::PopulateGrid()
{
    if (GridObj.IsDisplayObject()) {
        Scaleform::GFx::Value dataArray;
        GridObj.GetMember("gridEntries", &dataArray);
        if (dataArray.IsArray()) {
            PerkAccumulatorFunc accumFunc(dataArray);
            TESForm** it = DAT_1458cf080->perkCount == 0 ? 0 : DAT_1458cf080->perks;
            TESForm** end = DAT_1458cf080->perkCount == 0 ? 0 : DAT_1458cf080->perks + DAT_1458cf080->perkCount;
            for (; it != end; ++it) {
                if (*it && accumFunc(*it) == BSContainer::kStop) {
                    break;
                }
            }
            menuObj.SetMember("perkCount", Scaleform::GFx::Value(static_cast<unsigned int>(DAT_145aa4388->perkCount)));
            menuObj.SetMember("ratio16x10",
                Scaleform::GFx::Value(std::abs(1.6f - static_cast<float>(DAT_146541f68) / static_cast<float>(DAT_146541f6c)) <= 0.0001f));
        }
    }
}
}   // namespace f4m_140b39340
#pragma pop_macro("SF_INLINE")
