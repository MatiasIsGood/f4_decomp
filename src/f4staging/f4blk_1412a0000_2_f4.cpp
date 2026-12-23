// src/f4staging/f4blk_1412a0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>

// @f4 0x1412a2150
namespace f4m_1412a2150 {
namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        bool Invoke(void* object, Value* result, const char* method, const Value* args,
                    size_t argCount, bool isDisplayObject);
        void ObjectRelease(Value* value, void* object);
    };

    Value() : objectInterface(nullptr), type(VT_Undefined) {}

    void SetBoolean(bool boolean)
    {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
        type = VT_Boolean;
        data.boolean = boolean;
    }

    ~Value()
    {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
        type = VT_Undefined;
    }

    bool Invoke(const char* method, Value* result, const Value* args, size_t argCount) const
    {
        return objectInterface->Invoke(data.object, result, method, args, argCount, IsDisplayObject());
    }

    bool IsUndefined() const { return GetType() == VT_Undefined; }

private:
    enum ValueType : unsigned int {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_DisplayObject = 10,
        VTF_TypeMask = 0x8f
    };

    ValueType GetType() const { return static_cast<ValueType>(type & VTF_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (static_cast<unsigned char>(type >> 6) & 1) != 0; }

    ObjectInterface* objectInterface;
    ValueType type;
    union {
        bool boolean;
        void* object;
    } data;
    size_t dataAux;
};
}
}

enum MEM_CONTEXT { kMenuMemory = 0x42 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();

private:
    unsigned int refCount;
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();

private:
    bool inputEnabled;
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
    Scaleform::GFx::Value menuObj;
};

extern unsigned int DAT_145a68afc;

class MainMenu : public IMenu {
protected:
    virtual void InitMainList();
};

// src: PC_PDB_2019 0x1412a2150
void MainMenu::InitMainList()
{
    AutoMemContext context(kMenuMemory);
    typedef Scaleform::GFx::Value Value;
    Value args[4];
    args[0].SetBoolean(true);
    args[1].SetBoolean(DAT_145a68afc >= 2);
    args[2].SetBoolean(true);
    args[3].SetBoolean(false);
    if (!menuObj.IsUndefined())
        menuObj.Invoke("InitList", nullptr, args, sizeof(args) / sizeof(args[0]));
}
}   // namespace f4m_1412a2150

// @f4 0x1412a2b20
namespace f4m_1412a2b20 {
namespace BSPlatform
{
    enum BNetResult
    {
    };

    struct BSExternalServerStatusInfo;
}

typedef std::function<void (BSPlatform::BNetResult, uint64_t, const char*)> BNetMessageCallback;
typedef std::function<void (BSPlatform::BNetResult, uint64_t, const BSPlatform::BSExternalServerStatusInfo&)> BNetServerStatusCallback;

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern void* DAT_145a679f0;
extern bool DAT_145adbf97;

void FUN_1412a3450(BSPlatform::BNetResult result, uint64_t id, const char* message);
void FUN_1412a45e0(BSPlatform::BNetResult result, uint64_t id, const BSPlatform::BSExternalServerStatusInfo& info);
void FUN_142576700(void* manager, BNetMessageCallback callback);
void FUN_142576830(void* manager, BNetServerStatusCallback callback);
void FUN_1420b1d20(void* a, void* b, void* c, const char* name, void* d, void* e, bool flag);

class State_1412a2b20
{
public:
    void FUN_1412a2b20();

    char pad00[0x20];
    void* owner;        // 0x20
    uint32_t flags;     // 0x28
    void* data;         // 0x30
};

void State_1412a2b20::FUN_1412a2b20()
{
    uint32_t savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x44;
    DAT_145adbf97 = true;
    FUN_142576700(DAT_145a679f0, BNetMessageCallback(FUN_1412a3450));
    FUN_142576830(DAT_145a679f0, BNetServerStatusCallback(FUN_1412a45e0));
    FUN_1420b1d20(owner, data, 0, "ReturnToMainState", 0, 0, (flags & 0x8f) == 0xa);
    DAT_146a8c9c0 = savedContext;
}
}   // namespace f4m_1412a2b20

// @f4 0x1412a2c10
namespace f4m_1412a2c10 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // the thread's memory context

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    enum ValueTypeControl
    {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    enum ValueType
    {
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
        VT_DisplayObject = 0x0A
    };

    class ObjectInterface
    {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
        void ObjectAddRef(Value* val, void* pobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    union ValueUnion
    {
        int IValue;
        unsigned UValue;
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }

    bool Invoke(const char* pmethodName, Value* presult, const Value* pargs, unsigned __int64 nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, pmethodName, pargs, nargs, IsDisplayObject());
    }

    const Value& operator=(const Value& src)
    {
        if (this != &src)
        {
            if (IsManagedValue())
                ReleaseManagedValue();
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue())
                AcquireManagedValue(src);
        }
        return *this;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
}
}

// src: PC_PDB_2019 (class MainMenu, 1000 bytes); only what is used here is declared
class MainMenu
{
public:
    char cPad00[0x20];
    Scaleform::GFx::Value menuObj;   // 0x20 (IMenu::menuObj)

private:
    void InvokeSetAllowSkip(bool aSkip, bool aSplash);
};

// src: PC_PDB_2019 0x1412a2c10
void MainMenu::InvokeSetAllowSkip(bool aSkip, bool aSplash)
{
    MemoryContextScope kContext(0x44);
    Scaleform::GFx::Value args[2];
    args[0] = aSkip;
    args[1] = aSplash;
    menuObj.Invoke("SetAllowSkip", 0, args, 2);
}
}   // namespace f4m_1412a2c10
