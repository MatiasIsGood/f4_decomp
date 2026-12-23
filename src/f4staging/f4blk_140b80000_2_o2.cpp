// src/f4staging/f4blk_140b80000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140b82230
namespace f4m_140b82230 {
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

struct Pair_140b82230
{
    BSFixedString first;        // 0x00
    BSFixedString second;       // 0x08
};

struct PairArray_140b82230 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;          // 0x10

    void Clear();
};

void PairArray_140b82230::Clear()
{
    if (data)
    {
        uint32_t count = base.size;
        if (count)
        {
            Pair_140b82230* p = (Pair_140b82230*)data;
            for (uint32_t i = 0; i < count; ++i)
            {
                p[i].second.~BSFixedString();
                p[i].first.~BSFixedString();
            }
        }
        Deallocate();
        base.size = 0;
    }
}

struct Owner_140b82230
{
    char pad00[0x10];
    PairArray_140b82230 array;      // 0x10

    void FUN_140b82230();
};

void Owner_140b82230::FUN_140b82230()
{
    array.Clear();
}
}   // namespace f4m_140b82230

// @f4 0x140b824f0
namespace f4m_140b824f0 {
extern const void* DAT_142d21988[];   // HolotapeMenu, SWFToCodeFunctionHandler part
extern const void* DAT_142d21a48[];   // HolotapeMenu, BSInputEventUser part
extern const void* DAT_142d21a98[];   // HolotapeMenu, menu open/close sink part
extern const void* DAT_142cb9d28[];   // BSTEventSink<MenuOpenCloseEvent>

// The menu open/close event source inside UI.
struct MenuEventSource {
    void FUN_1405d3ad0(void* sink);
};

struct UIStandIn {
    void* unk00;
    void* unk08;
    void* unk10;
    MenuEventSource menuOpenCloseEventSource;   // 0x18
};

class MenuCursor {
public:
    void UnregisterCursor();
};

extern UIStandIn* DAT_1458d0898;
extern MenuCursor* DAT_145a67210;

// Sound handle array: heap block and count.
struct SoundHandleArray {
    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10

    void Destroy()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    static void FUN_141b10fc0(BSTArrayBase* array);
    static void FUN_141b11250(BSTArrayHeapAllocator* allocator);
};

class HolotapeMenu;
void FUN_140b325a0(HolotapeMenu* menu);

class HolotapeMenu {
public:
    const void* const* vtable;            // 0x00
    void* unk08;
    const void* const* inputVtable;       // 0x10
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    const void* const* sinkVtable;        // 0xE0
    SoundHandleArray RegisteredSoundsA;   // 0xE8
    bool bUseOwnCursor;                   // 0x100
    bool bIsMinigame;                     // 0x101

    void FUN_140b824f0();

protected:
    void ClearSounds();
};

// Destroys the holotape menu: stops its sounds, leaves the menu event source and releases the cursor.
void HolotapeMenu::FUN_140b824f0()
{
    vtable = DAT_142d21988;
    inputVtable = DAT_142d21a48;
    sinkVtable = DAT_142d21a98;
    ClearSounds();
    DAT_1458d0898->menuOpenCloseEventSource.FUN_1405d3ad0(&sinkVtable);
    if (bUseOwnCursor)
        DAT_145a67210->UnregisterCursor();
    RegisteredSoundsA.Destroy();
    sinkVtable = DAT_142cb9d28;
    FUN_140b325a0(this);
}
}   // namespace f4m_140b824f0

// @f4 0x140b825c0
namespace f4m_140b825c0 {
class BSFixedString {
public:
    explicit BSFixedString(const char* apStr) throw();
    BSFixedString(const BSFixedString& arRhs);
    ~BSFixedString();

    void* pData;
};


namespace Scaleform {
namespace GFx {

class Movie;

class Value {
public:
    enum ValueType : uint32_t {
        VT_Undefined = 0x00,
        VT_Null = 0x01,
        VT_Boolean = 0x02,
        VT_Int = 0x03,
        VT_UInt = 0x04,
        VT_Number = 0x05,
        VT_String = 0x06,
        VT_StringW = 0x07,
        VT_Object = 0x08,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A,
        VT_Closure = 0x0B,
        VT_TypeMask = 0x8F,
        VT_ManagedBit = 0x40
    };

    union ValueUnion {
        long IValue;
        unsigned long UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        const wchar_t* pStringW;
        void* pData;
    };

    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pobj) throw();
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj) throw();
        bool RemoveElements(void* pdata, uint32_t idx, int count);
    };

    __forceinline Value() throw() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    __forceinline Value(uint32_t v) : pObjectInterface(nullptr), Type(VT_UInt) { mValue.UIValue = v; }
    __forceinline Value(bool v) : pObjectInterface(nullptr), Type(VT_Boolean) { mValue.BValue = v; }
    __forceinline Value(double v) : pObjectInterface(nullptr), Type(VT_Number) { mValue.NValue = v; }

    __forceinline ~Value() throw() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    __forceinline bool IsManagedValue() const throw() {
        return (Type & VT_ManagedBit) != 0;
    }

    __forceinline bool IsDisplayObject() const throw() {
        return (Type & VT_TypeMask) == VT_DisplayObject;
    }

    __forceinline void ReleaseManagedValue() throw() {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = nullptr;
    }

    __forceinline void SetBoolean(bool v) throw() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    __forceinline void SetUInt(uint32_t v) throw() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_UInt;
        mValue.UIValue = v;
    }

    __forceinline void SetNumber(double v) throw() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    __forceinline void SetString(const char* p) throw() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = p;
    }

    __forceinline bool GetBool() const throw() { return mValue.BValue; }
    __forceinline int32_t GetInt() const throw() { return mValue.IValue; }
    __forceinline uint32_t GetUInt() const throw() { return mValue.UIValue; }
    __forceinline double GetNumber() const throw() { return mValue.NValue; }

    __forceinline bool GetMember(const char* name, Value* pval) const throw() {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }

    __forceinline bool SetMember(const char* name, const Value& val) throw() {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

    __forceinline bool Invoke(const char* name, Value* presult, const Value* pargs, size_t nargs) throw() {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    __forceinline bool ClearElements() throw() {
        return pObjectInterface->RemoveElements(mValue.pData, 0, -1);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        uint32_t ArgCount;
        void* pUserData;
    };

    virtual ~FunctionHandler();
    virtual void Call(const Params& aParams) = 0;

    uint32_t RefCount;
};

}
}


class HolotapeMenu {
public:
    virtual ~HolotapeMenu();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual bool OnButtonEventRelease(const BSFixedString& arEventName) throw();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Close() throw();
    char pad0[0x18];
    Scaleform::GFx::Value uiMovie;
    char pad1[0x101 - 0x40];
    bool bIsMinigame;
};

extern BSFixedString DAT_145a66d70;
extern int DAT_145a66d78;
extern void DAT_142bcb9e0();
int atexit(void (*)());

// src: PC_PDB_2019 0x140b825c0
bool HolotapeMenu::OnButtonEventRelease(const BSFixedString& arEventName) throw()
{
    bool bhandledVal = false;
    if (!(DAT_145a66d78 & 1)) {
        DAT_145a66d78 |= 1;
        new (&DAT_145a66d70) BSFixedString("Cancel");
        atexit(DAT_142bcb9e0);
    }
    if (arEventName.pData == DAT_145a66d70.pData) {
        if (bIsMinigame) {
            uiMovie.Invoke("ConfirmQuit", 0, 0, 0);
        } else {
            Scaleform::GFx::Value result;
            if (uiMovie.IsDisplayObject()) {
                uiMovie.Invoke("HandleCancelPress", &result, 0, 0);
            }
            if (!((result.Type & Scaleform::GFx::Value::VT_TypeMask) == Scaleform::GFx::Value::VT_Boolean && result.GetBool())) {
                Close();
                bhandledVal = true;
            }
        }
    }
    return bhandledVal;
}
}   // namespace f4m_140b825c0

// @f4 0x140b82720
namespace f4m_140b82720 {
void FUN_142110390(char*, const char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b82720(char* arg0)
{
    FUN_142110390(arg0, "executeCommand", 0);
    FUN_142110390(arg0, "notifyScripts", 1);
    FUN_142110390(arg0, "closeHolotape", 2);
    FUN_142110390(arg0, "playSound", 3);
    FUN_142110390(arg0, "registerSound", 4);
    FUN_142110390(arg0, "playRegisteredSound", 5);
    FUN_142110390(arg0, "pauseRegisteredSound", 6);
    FUN_142110390(arg0, "stopRegisteredSound", 7);
    FUN_142110390(arg0, "getTextReplaceID", 8);
    FUN_142110390(arg0, "getTextReplaceValue", 9);
    FUN_142110390(arg0, "getHighscore", 0xA);
    FUN_142110390(arg0, "setHighscore", 0xB);
    FUN_142110390(arg0, "getSaveData", 0xC);
    FUN_142110390(arg0, "setSaveData", 0xD);
    FUN_142110390(arg0, "playActionAnim", 0xE);
    FUN_142110390(arg0, "playLeftAnim", 0xF);
    FUN_142110390(arg0, "playRightAnim", 0x10);
}
}   // namespace f4m_140b82720
