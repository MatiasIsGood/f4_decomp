// src/f4staging/f4blk_1412a0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1412a4190
#pragma push_macro("SF_INLINE")
namespace f4m_1412a4190 {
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



// The main menu's login functions.  src: PC_PDB_2019 (namespace name)
namespace LoginFunctions {
    // The movie object of the login screen.  src: reasoned
    extern Scaleform::GFx::Value DAT_145adc128;

    // src: PC_PDB_2019 (bound name)
    void InitLoginObject(Scaleform::GFx::Value& armanagerObj, Scaleform::GFx::Value& arloginObj);
}

// Keeps the login screen's movie object and tells it to show Skip instead of Cancel.  src: PC_PDB_2019 0x1412a4190
void LoginFunctions::InitLoginObject(Scaleform::GFx::Value& armanagerObj, Scaleform::GFx::Value& arloginObj)
{
    DAT_145adc128 = arloginObj;
    DAT_145adc128.SetMember("UseSkipInsteadOfCancel", Scaleform::GFx::Value(true));
}
}   // namespace f4m_1412a4190
#pragma pop_macro("SF_INLINE")

// @f4 0x1412a4290
namespace f4m_1412a4290 {
// FUN_1412a4290: calls ShowSpinner on the interface object held in DAT_145adc128 with the given text, when that value
// is neither undefined nor null. Scaleform::GFx::Value after CommonLibF4 (GFx_Player.h: layout, types, the inline
// constructor, destructor and Invoke); the object interface's out-of-line Invoke and ObjectRelease are placeholders;
// private stand-ins until include/ has them.

namespace Scaleform
{
    namespace GFx
    {
        // src: CommonLibF4 GFx_Player.h
        class Value
        {
        public:
            enum ValueType
            {
                kUndefined,
                kNull,
                kBoolean,
                kInt,
                kUInt,
                kNumber,
                kString,
                kStringW,
                kObject,
                kArray,
                kDisplayObject,
                kClosure,

                kManagedBit = 1 << 6,
                kConvertBit = 1 << 7,
                kTypeMask = kConvertBit | 0x0F
            };

            class ObjectInterface
            {
            public:
                bool FUN_1420b1d20(void* data, Value* result, const char* name, const Value* args, size_t numArgs, bool isDisplayObject);   // Invoke
                void FUN_1420b9c80(Value* value, void* object);   // ObjectRelease
            };

            Value(const char* text) : _objectInterface(0), _type(kString) { _value.string = text; }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                _type = kUndefined;
            }

            int GetType() const { return _type & kTypeMask; }
            bool IsUndefined() const { return GetType() == kUndefined; }
            bool IsNull() const { return GetType() == kNull; }
            bool IsDisplayObject() const { return GetType() == kDisplayObject; }
            bool IsManagedValue() const { return (_type & kManagedBit) != 0; }
            void ReleaseManagedValue() { _objectInterface->FUN_1420b9c80(this, _value.data); }

            bool Invoke(const char* name, Value* result, const Value* args, size_t numArgs)
            {
                return _objectInterface->FUN_1420b1d20(_value.data, result, name, args, numArgs, IsDisplayObject());
            }

            union ValueUnion
            {
                const char* string;
                void* data;
            };

            ObjectInterface* _objectInterface;
            int _type;
            ValueUnion _value;
        };
    }
}

extern Scaleform::GFx::Value DAT_145adc128;   // the interface object

void FUN_1412a4290(const char* text)
{
    if (!DAT_145adc128.IsUndefined() && !DAT_145adc128.IsNull())
    {
        Scaleform::GFx::Value argument(text);
        DAT_145adc128.Invoke("ShowSpinner", 0, &argument, 1);
    }
}
}   // namespace f4m_1412a4290

// @f4 0x1412a45e0
namespace f4m_1412a45e0 {
// src: PC_PDB_2019 0x1412a45e0

namespace Scaleform {
namespace GFx {

class Value {
public:
    enum ValueType {
        VT_Undefined = 0x00,
        VT_Boolean = 0x02,
        VT_Object = 0x08,
        VT_DisplayObject = 0x0a,
        VT_Closure = 0x0b,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    union ValueUnion {
        bool BValue;
        double NValue;
        void* pData;
    };

    class ObjectInterface {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs,
                    bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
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
    Value(const Value& src) : pObjectInterface(0), Type(src.Type)
    {
        mValue = src.mValue;
        DataAux = src.DataAux;
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsObject() const { return GetType() >= VT_Object && GetType() <= VT_Closure; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool Invoke(const char* name, Value* presult, const Value* pargs, unsigned __int64 nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

private:
    void AcquireManagedValue(const Value& src);
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

public:
    ObjectInterface* pObjectInterface;   // +0x00
    ValueType Type;                      // +0x08
    ValueUnion mValue;                   // +0x10
    unsigned __int64 DataAux;            // +0x18
};

}  // namespace GFx
}  // namespace Scaleform

namespace BSPlatform {

enum BNetResult {
    BNET_OK = 0
};

struct BSExternalServerStatusInfo {
    enum Status {
        STATUS_UP = 0
    };

    Status eCreationClubStatus;   // +0x00
    Status eModsStatus;           // +0x04
};

}  // namespace BSPlatform

extern Scaleform::GFx::Value DAT_145adc108;

namespace LoginFunctions {

void BnetServerStatusCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId,
                              const BSPlatform::BSExternalServerStatusInfo& arStatusInfo)
{
    if (aeResult == BSPlatform::BNET_OK && DAT_145adc108.IsObject()) {
        Scaleform::GFx::Value args[2];
        args[0] = Scaleform::GFx::Value(arStatusInfo.eCreationClubStatus ==
                                        BSPlatform::BSExternalServerStatusInfo::STATUS_UP);
        args[1] = Scaleform::GFx::Value(arStatusInfo.eModsStatus == BSPlatform::BSExternalServerStatusInfo::STATUS_UP);
        DAT_145adc108.Invoke("UpdateBnetStatus", 0, args, 2);
    }
}

}  // namespace LoginFunctions
}   // namespace f4m_1412a45e0

// @f4 0x1412a47a0
namespace f4m_1412a47a0 {
namespace BSPlatform {
    enum BNetResult {
        kBNetSuccess = 0
    };

    class BSBethesdaPlatform {
    public:
        BNetResult Logout();
    };
}

namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
        void ObjectRelease(Value* pval, void* pdata);
    };

    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_String = 6,
        VT_DisplayObject = 10,
        VT_TypeMask = 0x8F,
        VT_ManagedBit = 0x40
    };

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        const char* pString;
        void* pData;
    } mValue;
    size_t DataAux;

    Value(const char* ps) : pObjectInterface(0), Type(VT_String) {
        mValue.pString = ps;
    }

    ~Value() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
        }
    }

    bool IsManagedValue() const {
        return ((Type >> 6) & 1) != 0;
    }

    bool IsDefined() const {
        return (Type & VT_TypeMask) > VT_Null;
    }

    bool IsDisplayObject() const {
        return (Type & VT_TypeMask) == VT_DisplayObject;
    }

    bool Invoke(const char* name, Value* presult, const Value* pargs, size_t nargs) {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }
};

}
}

class BSSystemUtility {
public:
    virtual ~BSSystemUtility();
    virtual void GetAuthID(const char** appAuthID, size_t* apSize) = 0;

    static BSSystemUtility& QInstance();
    void AuthenticateUser();

    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20;
    uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60;
    uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80;
    uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unkA0;
    void (*pAuthCallback)(int);
};

namespace LoginFunctions {
    bool AttemptLogin(const char* apUser, const char* apPass);
    void ReturnToLoginAfterFailure(BSPlatform::BNetResult aeResult);
    void SteamAuthLoginCallback(int aiCode);
}

struct AuthEntry {
    int32_t id;
    int32_t unk04;
    uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
};

template <class T>
struct SimpleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
};

extern SimpleArray<AuthEntry> DAT_145adc148;
extern SimpleArray<bool> DAT_145adc160;
extern bool DAT_145adbf94;
extern const char* DAT_145adc198;
extern const char* DAT_145adc1a8;
extern const char DAT_142c4bb83[];
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;
extern Scaleform::GFx::Value DAT_145adc128;
extern Scaleform::GFx::Value DAT_145adc108;

struct LoginCallbackLambda {
    int32_t authId;

    void operator()(BSPlatform::BNetResult aeResult, void* apFormal) const;
};

// src: PC_PDB_2019 0x1412a47a0
void LoginCallbackLambda::operator()(BSPlatform::BNetResult aeResult, void* apFormal) const {
    (void)apFormal;
    if (aeResult == BSPlatform::kBNetSuccess) {
        bool allMatched = true;
        for (uint32_t i = 0; i < DAT_145adc148.size; ++i) {
            if (authId == DAT_145adc148[i].id) {
                DAT_145adc160[i] = true;
            }
        }

        for (uint32_t i = 0; i < DAT_145adc160.size; ++i) {
            if (!allMatched) {
                return;
            }
            allMatched = DAT_145adc160[i];
        }

        if (!allMatched) {
            return;
        }

        const char* strAuthID;
        size_t AuthIDSize;
        BSSystemUtility::QInstance().GetAuthID(&strAuthID, &AuthIDSize);
        if (!strAuthID || !*strAuthID) {
            DAT_145adc108.Invoke("OnLoginSuccess", 0, 0, 0);
            return;
        }

        if (DAT_145adbf94) {
            const char* user = DAT_145adc198 ? DAT_145adc198 : DAT_142c4bb83;
            const char* pass = DAT_145adc1a8 ? DAT_145adc1a8 : DAT_142c4bb83;
            LoginFunctions::AttemptLogin(user, pass);
            return;
        }

        DAT_145a679f0->Logout();
        if (DAT_145adc128.IsDefined()) {
            Scaleform::GFx::Value arg("$Logging you in...");
            DAT_145adc128.Invoke("ShowSpinner", 0, &arg, 1);
        }

        BSSystemUtility::QInstance().pAuthCallback = &LoginFunctions::SteamAuthLoginCallback;
        BSSystemUtility::QInstance().AuthenticateUser();
    } else {
        LoginFunctions::ReturnToLoginAfterFailure(aeResult);
    }
}
}   // namespace f4m_1412a47a0

// @f4 0x1412a4a10
namespace f4m_1412a4a10 {
// src: PDB 1.10.155 0x1412a4a10 (function name, parameters and locals; class, struct, enumeration, enumerator, member,
// method and layout of the stand-in types; untouched ranges are gaps named by their offset)

namespace LoginFunctions
{
    // src: PC_PDB_2019 0x1412a32e0
    void SteamAuthLinkCallback(int);
}

// src: PC_PDB_2019 0x1414813f0, 0x14292c700, 0x14292c470
class BSSystemUtility
{
public:
    virtual ~BSSystemUtility();
    static BSSystemUtility& QInstance();
    void AuthenticateUser();

    unsigned char unknown008[0xA0];
    void (*pUserAuthNotificationCallback)(int);
};

namespace BSPlatform
{
    // src: PDB 1.10.155 (enum BNetResult: the enumerators the code uses)
    enum BNetResult
    {
        BNET_SUCCESS = 0,
        BNET_UNACCEPTED_LEGAL_DOCUMENT = 0x6e,
        BNET_BEAM_EMAIL_ADDRESS_ALREADY_TAKEN = 0x78
    };

    // src: PDB 1.10.155 (class BSBethesdaPlatform)
    class BSBethesdaPlatform
    {
    public:
        // BSBethesdaPlatform::GetBNetResultString (src: PDB 1.10.155): the shared map has no name at this address.
        static const char* FUN_142576d70(BNetResult aeResult);
    };
}

namespace Scaleform
{
    namespace GFx
    {
        // src: PC_PDB_2019 0x1420b1d20, 0x1420b9c80, 0x1420b9c30, 0x140a01aa0; src: PDB 1.10.155 (class Value)
        class Value
        {
        protected:
            enum ValueTypeControl
            {
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = 0x8f
            };

            class ObjectInterface
            {
            public:
                bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiArgCount,
                            bool abDisplayObject);
                void ObjectAddRef(Value* apValue, void* apData);
                void ObjectRelease(Value* apValue, void* apData);
            };

        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_String = 0x06,
                VT_DisplayObject = 0x0a
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(const char* apString) : pObjectInterface(0), Type(VT_String) { mValue.pString = apString; }
            Value(const Value& arSource)
                : pObjectInterface(0), Type(arSource.Type), mValue(arSource.mValue), DataAux(arSource.DataAux)
            {
                if (arSource.IsManagedValue())
                    AcquireManagedValue(arSource);
            }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = VT_Undefined;
            }

            const Value& operator=(const Value& arSource)
            {
                if (this != &arSource)
                {
                    if (IsManagedValue())
                        ReleaseManagedValue();
                    Type = arSource.Type;
                    mValue = arSource.mValue;
                    DataAux = arSource.DataAux;
                    if (arSource.IsManagedValue())
                        AcquireManagedValue(arSource);
                }
                return *this;
            }

            ValueType GetType() const { return static_cast<ValueType>(Type & VTC_TypeMask); }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

            bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiArgCount)
            {
                return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiArgCount, IsDisplayObject());
            }

        protected:
            ObjectInterface* pObjectInterface;

            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            ValueType Type;
            ValueUnion mValue;
            unsigned __int64 DataAux;

            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            void AcquireManagedValue(const Value& arSource)
            {
                pObjectInterface = arSource.pObjectInterface;
                pObjectInterface->ObjectAddRef(this, mValue.pData);
            }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }
        };
    }
}

extern Scaleform::GFx::Value DAT_145adc128;
extern bool DAT_145adbf93;
extern bool DAT_145adbf91;
extern const char* DAT_14377fe90;

// The lambda of this function, written out as the closure the compiler generates (its capture and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda inside LoginFunctions::CreateQuickAccount: its capture and its call operator)
class lambda_6d4359260f667c5c02878b9918893e31
{
public:
    void operator()(BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID) const;

    Scaleform::GFx::Value astrEmailAddress;
};

// src: PDB 1.10.155 0x1412a4a10 (the lambda's call operator)
void lambda_6d4359260f667c5c02878b9918893e31::operator()(BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID) const
{
    if (aeResult == BSPlatform::BNET_SUCCESS)
    {
        BSSystemUtility::QInstance().pUserAuthNotificationCallback = &LoginFunctions::SteamAuthLinkCallback;
        BSSystemUtility::QInstance().AuthenticateUser();
    }
    else if (aeResult == BSPlatform::BNET_BEAM_EMAIL_ADDRESS_ALREADY_TAKEN)
    {
        DAT_145adbf93 = false;
        DAT_145adc128.Invoke("HideSpinner", 0, 0, 0);
        Scaleform::GFx::Value arg;
        arg = DAT_14377fe90;
        DAT_145adc128.Invoke("ShowLoginScreen", 0, &arg, 1);
    }
    else if (aeResult == BSPlatform::BNET_UNACCEPTED_LEGAL_DOCUMENT)
    {
        DAT_145adbf91 = true;
        BSSystemUtility::QInstance().pUserAuthNotificationCallback = &LoginFunctions::SteamAuthLinkCallback;
        BSSystemUtility::QInstance().AuthenticateUser();
    }
    else
    {
        DAT_145adc128.Invoke("HideSpinner", 0, 0, 0);
        Scaleform::GFx::Value args[2];
        args[0] = astrEmailAddress;
        args[1] = Scaleform::GFx::Value(BSPlatform::BSBethesdaPlatform::FUN_142576d70(aeResult));
        DAT_145adc128.Invoke("ShowNewAccountPage", 0, args, 2);
    }
}
}   // namespace f4m_1412a4a10
