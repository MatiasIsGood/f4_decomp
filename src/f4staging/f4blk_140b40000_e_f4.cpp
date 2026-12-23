// src/f4staging/f4blk_140b40000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x140b4ea40
#pragma push_macro("SF_INLINE")
namespace f4m_140b4ea40 {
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
        VT_Null = 1,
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
    bool IsUndefined() const { return GetType() == VT_Undefined; }
    bool IsNull() const { return GetType() == VT_Null; }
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




// src: PC_PDB_2019 (bound name)
void* AllocateDefaultAlignedBytes(size_t size);

class DynamicMemoryManagementPol;
// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    BSStringT& operator=(const BSStringT& other)
    {
        Set(other.c_str(), 0);
        return *this;
    }
    const C* c_str() const { return pString ? pString : ""; }
    // src: PC_PDB_2019 (bound name)
    bool Set(const C* string, size_t length);
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void PlayMenuSound(const char* sound);
}

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };

    // A Creation Club item from Bethesda.net.  src: PC_PDB_2019 (class name); layout src: reasoned (0x110 bytes)
    class BSCreation {
    public:
        // src: PC_PDB_2019 (bound names)
        BSCreation();
        BSCreation& operator=(const BSCreation& other);
        uint64_t pad00[0x22];
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound name)
        uint64_t GetCreationAsync(const char* contentId, std::function<void (BNetResult, uint64_t, const BSCreation&)> callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kGetCreation = 0xc,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId = 0)
            : handle(handle), type(type), result(BSPlatform::kResultPending), contentId(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        BSPlatform::BNetResult result;
        const char* contentId;
    };

    // A request that keeps a creation for its answer.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct GetCreationRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        GetCreationRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId = 0)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~GetCreationRequest();
        BSString creationId;               // +20
        BSPlatform::BSCreation creation;   // +30
    };

    // src: PC_PDB_2019 (bound names)
    void BnetCreationCallbackFn(BSPlatform::BNetResult result, uint64_t handle, const BSPlatform::BSCreation& creation);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    void GetCreationDetails(const BSString& contentId);
}

// Asks Bethesda.net for the details of a creation, keeping its id for the answer.  src: PC_PDB_2019 0x140b4ea40
void CreationClub::GetCreationDetails(const BSString& contentId)
{
    uint64_t handle = DAT_145a679f0->GetCreationAsync(contentId.c_str(), BnetCreationCallbackFn);
    if (handle != (uint64_t)-1) {
        GetCreationRequest* request = new GetCreationRequest(kGetCreation, handle);
        AddAsyncRequest_NoCreate(request);
        if (request) {
            request->creationId = contentId;
        }
    }
}
}   // namespace f4m_140b4ea40
#pragma pop_macro("SF_INLINE")

// @f4 0x140b4eb30
namespace f4m_140b4eb30 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420d05e0(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420a8060(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool FUN_1420b1d20(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c30(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c80(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->FUN_1420b9c30(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->FUN_1420b9c80(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->FUN_1420d05e0(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->FUN_1420b1d20(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->FUN_1420a8060(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The Creation Club menu's movie object.  src: reasoned
extern Scaleform::GFx::Value DAT_145a67600;
// The credits last shown.  src: reasoned
extern int32_t DAT_145a675c0;
// The time left for the credits animation.  src: reasoned
extern float DAT_145a675cc;
// The length of the credits animation.  src: reasoned
extern const float DAT_14377e8f8;

namespace CreationClub {
// CreationClub::UpdateCreationCredits  // src: modding community (Buffout 4 PDB)
void FUN_140b4eb30(int32_t credits);

// Shows a new credit balance; a rise starts the credits animation.  src: modding community (Buffout 4 PDB)
void FUN_140b4eb30(int32_t credits)
{
    if (credits > DAT_145a675c0) {
        DAT_145a675cc = DAT_14377e8f8;
    }
    DAT_145a675c0 = credits;
    DAT_145a67600.SetMember("Credits", Scaleform::GFx::Value(static_cast<double>(credits)));
}
}
}   // namespace f4m_140b4eb30

// @f4 0x140b4ebd0
namespace f4m_140b4ebd0 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420d05e0(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420a8060(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool FUN_1420b1d20(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c30(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c80(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->FUN_1420b9c30(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->FUN_1420b9c80(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->FUN_1420d05e0(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->FUN_1420b1d20(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->FUN_1420a8060(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The Creation Club menu's movie object.  src: reasoned
extern Scaleform::GFx::Value DAT_145a67600;
// The credits last shown.  src: reasoned
extern int32_t DAT_145a675c0;
// The time left for the credits animation.  src: reasoned
extern float DAT_145a675cc;

namespace CreationClub {
// CreationClub::OpenCreditPurchase  // src: modding community (Buffout 4 PDB)
void OpenCreditPurchase();

// Leaves the credit screen of the movie, passing the credits, when the movie is there.
void OpenCreditPurchase()
{
    if (!DAT_145a67600.IsNull()) {
        Scaleform::GFx::Value arg(DAT_145a675c0);
        DAT_145a67600.Invoke("OnExitCreditScreen", 0, &arg, 1);
    }
}
}
}   // namespace f4m_140b4ebd0

// @f4 0x140b4ec70
#pragma push_macro("SF_INLINE")
namespace f4m_140b4ec70 {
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

// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateObject  // src: PC_PDB_2019 0x1420ff480 (the shared symbol map does not bind its
    // decorated name)
    void FUN_1420ff480(Value* value, const char* className, const Value* args, unsigned int argCount);
};

}  // namespace GFx
}  // namespace Scaleform





// The game's helpers for Scaleform values.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void CreateManagedString(Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* value, const char* string);
}

class DynamicMemoryManagementPol;
// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    const C* GetString() const { return pString ? pString : ""; }
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* item) : current(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *current; }
    T* operator->() const { return current; }
    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T* current;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin()
    {
        T* item = static_cast<T*>(data);
        if (!size) {
            item = 0;
        }
        return iterator(item);
    }
    iterator end()
    {
        T* item;
        if (!size) {
            item = 0;
        } else {
            item = static_cast<T*>(data) + size;
        }
        return iterator(item);
    }
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};

    // A legal document from Bethesda.net.  src: PC_PDB_2019 (class name); layout src: reasoned (0x40 bytes; the id,
    // title and text the menu reads)
    class BSLegalDocument {
    public:
        int id;               // +00
        BSString title;       // +08
        uint64_t pad18[4];
        const char* text;     // +38
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t, const BSTArray<BSLegalDocument>&)> LegalDocsCallback;
        // src: PC_PDB_2019 (bound name)
        uint64_t GetLegalDocumentsListAsync(bool flag, LegalDocsCallback callback);
    };
}
// The platform singleton.  src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform* pinstanceS)
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ASYNC_REQUEST_TYPE : unsigned int {
        kGetLegalDocuments = 5,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name and layout)
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId = 0)
            : _ID(handle), _Type(type), _Result(0x145), _AffectedContentID(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t _ID;
        ASYNC_REQUEST_TYPE _Type;
        int _Result;
        const char* _AffectedContentID;
    };

    // The menu's movie root, its login movie, the legal documents and the EULA state.  src: reasoned
    extern Scaleform::GFx::Value DAT_145a67600;
    extern Scaleform::GFx::Value DAT_145a67620;
    extern BSTArray<BSPlatform::BSLegalDocument> DAT_145a676a0;
    extern bool DAT_145a675b1;
    extern bool DAT_145a675b3;

    // src: PC_PDB_2019 (bound names)
    void ShowSpinnerText(const char* text);
    void AddAsyncRequest_NoCreate(AsyncModRequest* apAddRequest);
    void GetLegalDocsCallbackFn(BSPlatform::BNetResult aeResult, uint64_t aRequestID,
                                const BSTArray<BSPlatform::BSLegalDocument>& arDocumentList);
    void DoStandardLogin(bool gotoQuickAccount);
    void EnterEulaScreen();
    void PopulateEULA(bool ignoreSizeZero);
}

// Asks Bethesda.net for the legal documents when the menu has none, otherwise fills the EULA pages with them and
// moves on to the EULA screen (or to the login when the user came from it).  src: PC_PDB_2019 0x140b4ec70
void CreationClub::PopulateEULA(bool ignoreSizeZero)
{
    if (!DAT_145a676a0.size && !ignoreSizeZero) {
        ShowSpinnerText("$Loading EULA...");
        uint64_t handle = DAT_145a679f0->GetLegalDocumentsListAsync(true, GetLegalDocsCallbackFn);
        if (handle != (uint64_t)-1) {
            AddAsyncRequest_NoCreate(new AsyncModRequest(kGetLegalDocuments, handle));
        }
        DAT_145a675b1 = false;
    } else {
        Scaleform::GFx::Value pages;
        Scaleform::GFx::Value unused;   // never used; the game builds and frees it too
        DAT_145a67620.GetMember("EULAPagesA", &pages);
        pages.RemoveElements(0);
        for (BSTArray<BSPlatform::BSLegalDocument>::iterator it = DAT_145a676a0.begin(), end = DAT_145a676a0.end();
             it != end; ++it) {
            Scaleform::GFx::Value page;
            Scaleform::GFx::Value text;
            DAT_145a67600.pObjectInterface->pMovieRoot->FUN_1420ff480(&page, 0, 0, 0);
            UIUtils::CreateManagedString(*DAT_145a67600.pObjectInterface->pMovieRoot, &text, it->text ? it->text : "");
            page.SetMember("text", text);
            UIUtils::CreateManagedString(*DAT_145a67600.pObjectInterface->pMovieRoot, &text, it->title.GetString());
            page.SetMember("title", text);
            page.SetMember("id", Scaleform::GFx::Value(it->id));
            pages.PushBack(page);
        }
        if (DAT_145a675b3) {
            DoStandardLogin(true);
        } else {
            EnterEulaScreen();
        }
    }
}
}   // namespace f4m_140b4ec70
#pragma pop_macro("SF_INLINE")
