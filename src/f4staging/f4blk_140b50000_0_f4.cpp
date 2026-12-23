// src/f4staging/f4blk_140b50000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include "BSTArray.h"
#include <new>

// @f4 0x140b50010
namespace f4m_140b50010 {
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
// CreationClub::HandleStorePurchasesComplete  // src: modding community (Buffout 4 PDB)
void HandleStorePurchasesComplete();

// Leaves the credit screen of the movie and stops the credits animation.
void HandleStorePurchasesComplete()
{
    Scaleform::GFx::Value arg(DAT_145a675c0);
    DAT_145a67600.Invoke("OnExitCreditScreen", 0, &arg, 1);
    DAT_145a675cc = 0.0f;
}
}
}   // namespace f4m_140b50010

// @f4 0x140b500b0
namespace f4m_140b500b0 {
// src: PC_PDB_2019 0x140b500b0
class ISteamFriends
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf30();
    virtual void ActivateGameOverlayToStore(unsigned int nAppID, int eFlag); // slot 31
};
extern "C" __declspec(dllimport) ISteamFriends* SteamFriends();

namespace BSPlatform { namespace Steam { unsigned int QCcPackAppId(); } }

namespace Scaleform { namespace GFx {
class Value
{
public:
    enum ValueType { VT_Int = 3, VT_DisplayObject = 0x0a, VTC_ManagedBit = 0x40, VTC_TypeMask = 0x8f };
    class ObjectInterface
    {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }
    bool IsManagedValue() const { return (Type >> 6) & 1; }
    void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool Invoke(const char* pmethodName, const Value* pargs, unsigned __int64 nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, 0, pmethodName, pargs, nargs, IsDisplayObject());
    }
    ObjectInterface* pObjectInterface; // +0x00
    unsigned int Type;                 // +0x08
    union
    {
        int IValue;
        void* pData;
    } mValue;                          // +0x10
    unsigned __int64 DataAux;          // +0x18
};
} }

extern const char DAT_142d1f8c8[]; // "OnExitCreditScreen"
extern int DAT_145a675c0;                    // credits balance
extern Scaleform::GFx::Value DAT_145a67600;  // credit screen movie object

namespace CreationClub {

void OpenStoreDialog()
{
    if (SteamFriends())
    {
        SteamFriends()->ActivateGameOverlayToStore(BSPlatform::Steam::QCcPackAppId(), 0);
    }
    else
    {
        Scaleform::GFx::Value credits(DAT_145a675c0);
        DAT_145a67600.Invoke(DAT_142d1f8c8, &credits, 1);
    }
}

}
}   // namespace f4m_140b500b0

// @f4 0x140b50190
#pragma push_macro("SF_INLINE")
namespace f4m_140b50190 {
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




// src: PC_PDB_2019 (bound name)
void* AllocateDefaultAlignedBytes(size_t size);

class DynamicMemoryManagementPol;
// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray;
class BSTArrayHeapAllocator;

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> StringList;
        // src: PC_PDB_2019 (bound names)
        uint64_t GetCreationClubCategoriesListAsync(std::function<void (BNetResult, uint64_t, const StringList&)> callback);
        uint64_t GetWalletBalanceAsync(std::function<void (BNetResult, uint64_t, int)> callback);
    };
}

// The platform singleton.  src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform* pinstanceS)
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); values src: reasoned (the request type each
    // one makes)
    enum ASYNC_REQUEST_TYPE : unsigned int {
        kRequest6 = 6,
        kRequest7 = 7,
        kRequest8 = 8,
        kCategorySearch = 9,
        kRequest10 = 10,
        kRequest11 = 11,
        kRequest12 = 12,
        kBundleChildren = 13,
        kRequest14 = 14,
        kRequest15 = 15,
        kRequest16 = 16,
        kRequest17 = 17,
        kDownloadCreation = 18,
        kRequest19 = 19,
        kRequest20 = 20,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: PC_PDB_2019
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : _ID(handle), _Type(type), _Result(BSPlatform::kResultPending), _AffectedContentID(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t _ID;
        ASYNC_REQUEST_TYPE _Type;
        BSPlatform::BNetResult _Result;
        const char* _AffectedContentID;
    };

    // The requests that keep more for their answer.  src: PC_PDB_2019 (struct names); layouts src: reasoned (sizes
    // from the allocations)
    struct CategorySearchRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        // src: PC_PDB_2019 (bound name)
        CategorySearchRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId);
        virtual ~CategorySearchRequest();
        uint64_t pad20[4];
    };
    struct BundleChildrenRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        // src: PC_PDB_2019 (bound name)
        BundleChildrenRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId);
        virtual ~BundleChildrenRequest();
        uint64_t pad20[0x24];
    };
    struct GetCreationRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        // src: PC_PDB_2019 (bound name)
        GetCreationRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId);
        virtual ~GetCreationRequest();
        uint64_t pad20[0x24];
    };
    struct GetIntRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        GetIntRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~GetIntRequest();
        int value;
    };
    struct SavedGFxValueRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        // src: PC_PDB_2019 (bound name)
        SavedGFxValueRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, Scaleform::GFx::Value value, const char* aAffectedContent);
        virtual ~SavedGFxValueRequest();
        Scaleform::GFx::Value _Value;   // +20
    };
    struct StringStringRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        StringStringRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~StringStringRequest();
        BSString first;    // +20
        BSString second;   // +30
    };
    struct DownloadCreationRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        DownloadCreationRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~DownloadCreationRequest();
        BSString path;     // +20
    };

    // How long the store dialog has been polled, the time since the last poll, and the limits of both.
    // src: reasoned
    extern float DAT_145a675cc;
    extern float DAT_145a675c8;
    extern float DAT_14377e8f8;
    extern float DAT_14377e8e0;

    // src: PC_PDB_2019 (bound names)
    void BnetInt32CallbackFn(BSPlatform::BNetResult result, uint64_t handle, int value);
    void AddAsyncRequest_NoCreate(AsyncModRequest* apAddRequest);
    AsyncModRequest* AddAsyncRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, const char* aAffectedContent);
    void PollStoreDialog();
}

// The time of the last frame.  src: reasoned
extern float DAT_145b5b6d0;

// CreationClub::AddAsyncRequest (src: PC_PDB_2019 0x140b54b80), written out here so the compiler can inline it as
// the game's build did; marked inline so that this file defines only the function being matched.
// Makes the request object that fits the request type and adds it to the pending requests; null when Bethesda.net
// did not start the request.  src: PC_PDB_2019 0x140b54b80
inline CreationClub::AsyncModRequest* CreationClub::AddAsyncRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, const char* aAffectedContent)
{
    if (aID == (uint64_t)-1) {
        return 0;
    }
    AsyncModRequest* request;
    switch (aType) {
    case kCategorySearch:
        request = new CategorySearchRequest(aType, aID, aAffectedContent);
        break;
    case kBundleChildren:
        request = new BundleChildrenRequest(aType, aID, aAffectedContent);
        break;
    case kRequest10:
    case kRequest11:
    case kRequest12:
    case kRequest19:
        request = new GetCreationRequest(aType, aID, aAffectedContent);
        break;
    case kRequest8:
    case kRequest16:
    case kRequest20:
        request = new GetIntRequest(aType, aID, aAffectedContent);
        break;
    case kRequest6:
        request = new SavedGFxValueRequest(aType, aID, Scaleform::GFx::Value(aAffectedContent), 0);
        break;
    case kRequest17:
        request = new StringStringRequest(aType, aID, aAffectedContent);
        break;
    case kDownloadCreation:
        request = new DownloadCreationRequest(aType, aID, aAffectedContent);
        break;
    default:
        request = new AsyncModRequest(aType, aID, aAffectedContent);
        break;
    }
    AddAsyncRequest_NoCreate(request);
    return request;
}

// While the store dialog is open (up to a time limit), asks Bethesda.net for the wallet balance at a fixed interval.
// src: PC_PDB_2019 0x140b50190
void CreationClub::PollStoreDialog()
{
    if (!(DAT_145a675cc >= DAT_14377e8f8)) {
        DAT_145a675c8 += DAT_145b5b6d0;
        if (DAT_145a675c8 >= DAT_14377e8e0) {
            DAT_145a675cc += DAT_145a675c8;
            DAT_145a675c8 = 0.0f;
            AddAsyncRequest(kRequest8, DAT_145a679f0->GetWalletBalanceAsync(BnetInt32CallbackFn), 0);
        }
    }
}
}   // namespace f4m_140b50190
#pragma pop_macro("SF_INLINE")

// @f4 0x140b50290
#pragma push_macro("SF_INLINE")
namespace f4m_140b50290 {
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
        VT_Number = 5,
        VT_String = 6,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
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
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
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
    bool IsUndefined() const { return GetType() == VT_Undefined; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsObject() const
    {
        return GetType() == VT_Object || GetType() == VT_Array || GetType() == VT_DisplayObject ||
               GetType() == VT_Closure;
    }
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




// A movie value kept on the heap.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    GFxValue(const Scaleform::GFx::Value& value) : Scaleform::GFx::Value(value) {}
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t Add(T&& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(static_cast<T&&>(item));
        return index;
    }
};

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // The menu's bundle entries, and the entries waiting to download.  src: reasoned
    extern Scaleform::GFx::Value DAT_145a67660;
    extern BSTArray<GFxValue*> DAT_145a67838;

    // src: PC_PDB_2019 (bound name)
    void QueueCreationDownload(Scaleform::GFx::Value& arCreation);
}

// Queues the creation for download unless it is already downloading: resets its progress (and its bundle's) and
// keeps a copy of its entry.  src: PC_PDB_2019 0x140b50290
void CreationClub::QueueCreationDownload(Scaleform::GFx::Value& arCreation)
{
    Scaleform::GFx::Value progress;
    if (!arCreation.GetMember("downloadProgress", &progress) || !progress.IsUInt()) {
        Scaleform::GFx::Value owner;
        if (arCreation.GetMember("bundleDownloadOwnerID", &owner)) {
            DAT_145a67660.GetMember(owner.GetString(), &owner);
            owner.SetMember("downloadProgress", Scaleform::GFx::Value(0.0));
        }
        arCreation.SetMember("downloadProgress", Scaleform::GFx::Value(0.0));
        DAT_145a67838.Add(new GFxValue(arCreation));
    }
}
}   // namespace f4m_140b50290
#pragma pop_macro("SF_INLINE")

// @f4 0x140b509d0
namespace f4m_140b509d0 {
struct Movie;
struct MovieValue;
struct ObjectInterface;
bool FUN_1420d05e0(ObjectInterface*, void*, const char*, const MovieValue*, bool);
struct ObjectInterface { void* methods; Movie* movie; };
bool FUN_1420a8060(ObjectInterface*, void*, const char*, MovieValue*, bool);
void FUN_1420b9c80(ObjectInterface*, MovieValue*, void*);

struct MovieValue {
    ObjectInterface* objectInterface;
    enum ValueType { Undefined, Int = 3, StringType = 6, Boolean = 2, UInt = 4, Number = 5, DisplayObject = 10, Mask = 0x8f };
    ValueType type;
    union {
        bool boolean;
        uint32_t integer;
        int32_t signedInteger;
        double number;
        const char* string;
        const char** managedString;
        void* object;
    } data;
    void* movieState;

    MovieValue() : objectInterface(0), type(Undefined) {}
    bool IsManaged() const { return (static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0; }
    ValueType Type() const { return static_cast<ValueType>(type & Mask); }
    const char* String() const { return IsManaged() ? *data.managedString : data.string; }
    bool Get(const char* member, MovieValue& result) const {
        return FUN_1420a8060(objectInterface, data.object, member, &result, (type & Mask) == DisplayObject);
    }
    void Set(const char* name, MovieValue& value) {
        FUN_1420d05e0(objectInterface, data.object, name, &value, Type() == DisplayObject);
    }
    void Release() {
        if (IsManaged()) FUN_1420b9c80(objectInterface, this, data.object);
    }
    void Clear() {
        if (IsManaged()) {
            FUN_1420b9c80(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
};

class FixedStringBuffer260 {
public:
    char inlineBuffer[260];
    char* text;
    uint32_t length;
    FixedStringBuffer260() : text(0), length(0) {}
    const char* Get() const { return text ? text : ""; }
};
int FormatFixedString260(FixedStringBuffer260*, const char*, ...);
namespace BSPlatform { enum BNetResult : int; }
typedef std::function<void(BSPlatform::BNetResult, uint64_t, const char*)> DownloadCallback;
void FUN_140b4bdb0(BSPlatform::BNetResult, uint64_t, const char*);
struct ModService;
extern ModService* DAT_145a679f0;
extern const char* DAT_145a676d0;
uint64_t FUN_142576490(ModService*, const char*, int32_t, int32_t, const char*, uint64_t, DownloadCallback);

struct FixedString { const char* text; };
void FUN_141b41ca0(FixedString*);
void FUN_141b41e60(FixedString*);
const char* FUN_141b41fe0(FixedString*);
void FUN_140b4af20(MovieValue*, FixedString*);
void FUN_140b50ea0(MovieValue*);
int FUN_141b474c0(const char*);
void* AllocateDefaultAlignedBytes(size_t);

namespace CreationClub {
struct Request {
    virtual ~Request();
    uint64_t id;
    uint32_t kind, status;
    const char* content;
    Request(uint64_t requestID, uint32_t requestKind, const char* contentID) :
        id(requestID), kind(requestKind), status(325), content(contentID) {}
};
struct DynamicString { char* data; uint16_t length, capacity; DynamicString() : data(0), length(0), capacity(0) {} };
class DownloadCreationRequest : public Request {
public:
    DynamicString filename;
    virtual ~DownloadCreationRequest();
    DownloadCreationRequest(uint64_t requestID, const char* contentID) :
        Request(requestID, 18, contentID) {}
};
}
void FUN_140b54a80(CreationClub::Request*);
void FUN_140b509d0(MovieValue* mod) {
    MovieValue syncing;
    mod->Get("subscribeSyncing", syncing);
    if (syncing.Type() != MovieValue::Boolean || !syncing.data.boolean) {
        MovieValue content, project, branch, upper, lower;
        mod->Get("contentId", content);
        mod->Get("projectId", project);
        mod->Get("branchId", branch);
        mod->Get("fileSizeUpper", upper);
        mod->Get("fileSizeLower", lower);
        uint64_t size = (static_cast<uint64_t>(upper.data.integer) << 32) | lower.data.integer;
        if (content.Type() == MovieValue::StringType &&
            project.Type() == MovieValue::Int && project.data.signedInteger > -1 &&
            branch.Type() == MovieValue::Int && branch.data.signedInteger > -1 && size) {
            FixedString path;
            FUN_141b41ca0(&path);
            MovieValue localVersion;
            if (mod->Get("localVersion", localVersion)) {
                MovieValue clearedVersion;
                FUN_140b4af20(mod, &path);
                FUN_140b50ea0(mod);
                FUN_141b474c0(FUN_141b41fe0(&path));
                mod->Set("localVersion", clearedVersion);
                clearedVersion.Release();
            }
            FixedStringBuffer260 filename;
            FormatFixedString260(&filename, "%s%s-%d.ckm", DAT_145a676d0 ? DAT_145a676d0 : "", content.String(), branch.data.signedInteger);
            const char* contentID = content.String();
            uint64_t id = FUN_142576490(DAT_145a679f0, content.String(), project.data.signedInteger,
                branch.data.signedInteger, filename.Get(), size, FUN_140b4bdb0);
            if (id != ~uint64_t(0)) {
                void* storage = AllocateDefaultAlignedBytes(sizeof(CreationClub::DownloadCreationRequest));
                FUN_140b54a80(storage ? new(storage) CreationClub::DownloadCreationRequest(id,contentID) : 0);
            }
            filename.text = 0;
            localVersion.Clear();
            FUN_141b41e60(&path);
        }
        lower.Clear();
        upper.Clear();
        branch.Clear();
        project.Clear();
        content.Clear();
    }
    syncing.Clear();
}
}   // namespace f4m_140b509d0

// @f4 0x140b50ea0
#pragma push_macro("SF_INLINE")
namespace f4m_140b50ea0 {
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
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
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
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsObject() const
    {
        return GetType() == VT_Object || GetType() == VT_Array || GetType() == VT_DisplayObject ||
               GetType() == VT_Closure;
    }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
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




// The engine's ref-counted string handle.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};

// The system's file calls.  src: PC_PDB_2019 (class name)
class BSSystemFile {
public:
    // The result of a file call.  src: PC_PDB_2019 (enum name)
    enum ErrorCode {
        kErrorNone = 0,
    };
    // BSSystemFile::DeleteFile (named DeleteFileA by the Windows header's macro, as in the game).  src: PC_PDB_2019
    // (bound name)
    static ErrorCode DeleteFileA(const char* path);
};

// The game's loaded data.  src: PC_PDB_2019 (class name)
class TESDataHandler {
public:
    // src: PC_PDB_2019 (bound name)
    bool SortAndLoadPluginsFromPluginsFile(bool load);
};
// The data handler.  src: PC_PDB_2019 (TESDataHandler* pinstanceS)
extern TESDataHandler* DAT_1458cf080;

// The Creation Club's plugin helpers.  src: PC_PDB_2019 (namespace name)
namespace CreationClubPluginUtility {
    // src: PC_PDB_2019 (bound names)
    void GetManifestFilepath(Scaleform::GFx::Value& entry, BSFixedString& path);
    void DeleteFilesUsingManifest(const char* manifestPath);
}

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // The menu's movie root and two update states.  src: reasoned
    extern Scaleform::GFx::Value DAT_145a67600;
    extern bool DAT_145a675b6;
    extern bool DAT_145a675b7;

    // src: PC_PDB_2019 (bound names)
    void UninstallCreation_NoUpdate(Scaleform::GFx::Value& entry);
    void PopulateLibraryPluginList();
    void RemoveFromNeedsUpdateCategory(Scaleform::GFx::Value& entry);
    void DoDeleteCreation(Scaleform::GFx::Value& arModEntry);
}

// Uninstalls the creation, deletes its files and manifest, reloads the plugins and marks the entry as not downloaded.
// src: PC_PDB_2019 0x140b50ea0
void CreationClub::DoDeleteCreation(Scaleform::GFx::Value& arModEntry)
{
    DAT_145a675b6 = true;
    DAT_145a675b7 = true;
    UninstallCreation_NoUpdate(arModEntry);
    BSFixedString manifestPath;
    CreationClubPluginUtility::GetManifestFilepath(arModEntry, manifestPath);
    CreationClubPluginUtility::DeleteFilesUsingManifest(manifestPath.QString());
    PopulateLibraryPluginList();
    DAT_1458cf080->SortAndLoadPluginsFromPluginsFile(true);
    DAT_145a675b7 = true;
    BSSystemFile::DeleteFileA(manifestPath.QString());
    Scaleform::GFx::Value localVersion;
    if (arModEntry.GetMember("localVersion", &localVersion) && localVersion.IsInt()) {
        RemoveFromNeedsUpdateCategory(arModEntry);
    }
    Scaleform::GFx::Value noVersion;
    arModEntry.SetMember("downloaded", Scaleform::GFx::Value(false));
    arModEntry.SetMember("installed", Scaleform::GFx::Value(false));
    arModEntry.SetMember("localVersion", noVersion);
    DAT_145a67600.Invoke("onDataObjectChange", 0, &arModEntry, 1);
}
}   // namespace f4m_140b50ea0
#pragma pop_macro("SF_INLINE")
