// src/f4staging/f4blk_140b40000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include "MemoryManager.h"

// @f4 0x140b4c0b0
#pragma push_macro("SF_INLINE")
namespace f4m_140b4c0b0 {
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


// The system's platform services (Steam on PC).  src: PC_PDB_2019 (class name)
class BSSystemUtility {
public:
    // BSSystemUtility::QInstance  src: PC_PDB_2019 (bound name)
    static BSSystemUtility& QInstance();
    virtual ~BSSystemUtility();
    // Gives the signed-in user's encrypted app ticket and its size.  src: reasoned (the Steam version stores a buffer
    // and its length)
    virtual void GetEncryptedAppTicket(unsigned char*& ticket, uint64_t& size);
    // src: PC_PDB_2019 (bound name)
    void AuthenticateUser();

    uint8_t pad08[0xa0];
    // Called when AuthenticateUser has an answer.  src: reasoned
    void (*authenticateCallback)(int result);   // +A8
};

// A texture the game gives to Scaleform movies by name.  src: PC_PDB_2019 (class name)
class BSScaleformExternalTexture {
public:
    // src: PC_PDB_2019 (bound names)
    BSScaleformExternalTexture();
    ~BSScaleformExternalTexture();

    void* pad00[3];
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound names)
        BNetResult Logout();
        bool IsLoggedIn(bool flag) const;
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // A texture downloaded for the menu.  src: PC_PDB_2019 (class name and layout)
    class DownloadedTextureData {
    public:
        // How the texture is used.  src: PC_PDB_2019 (enum name); values src: reasoned
        enum USAGE {
            kFreed = 3,
        };

        static void* operator new[](size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete[](void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        DownloadedTextureData() : _Usage(kFreed), _UserCount(0), _CurrAge(0) {}

        BSScaleformExternalTexture _SFTexture;  // +00
        USAGE _Usage;                           // +18
        unsigned int _UserCount;                // +1C
        unsigned int _CurrAge;                  // +20
    };

    // The menu's textures, the number in use, and two login states.  src: reasoned
    extern DownloadedTextureData* DAT_145a675e8;
    extern int DAT_145a675d4;
    extern bool DAT_145a675b1;
    extern bool DAT_145a675b2;

    // src: PC_PDB_2019 (bound names)
    void InitCreationStagingFolders();
    void ShowSpinnerText(const char* text);
    void SteamAuthLoginCallback(int result);
    void onLoginSuccess();
    void DoStandardLogin(bool gotoQuickAccount);
    void FinishInitCreationClubMenu();
}

// Makes the menu's textures and staging folders, then logs in: through Steam when there is a Steam ticket, otherwise
// with the saved login, otherwise on the login screen.  src: PC_PDB_2019 0x140b4c0b0
void CreationClub::FinishInitCreationClubMenu()
{
    DAT_145a675d4 = 0;
    DAT_145a675e8 = new DownloadedTextureData[125];
    InitCreationStagingFolders();
    DAT_145a675b1 = false;
    DAT_145a675b2 = true;
    unsigned char* ticket;
    uint64_t ticketSize;
    BSSystemUtility::QInstance().GetEncryptedAppTicket(ticket, ticketSize);
    if (ticket && *ticket) {
        DAT_145a679f0->Logout();
        ShowSpinnerText("$Logging you in...");
        BSSystemUtility::QInstance().authenticateCallback = SteamAuthLoginCallback;
        BSSystemUtility::QInstance().AuthenticateUser();
        if (DAT_145a679f0->IsLoggedIn(true)) {
            ShowSpinnerText("$Verifying Connection");
        }
    } else if (DAT_145a679f0->IsLoggedIn(true)) {
        onLoginSuccess();
    } else {
        DAT_145a675b2 = false;
        DoStandardLogin(false);
    }
}
}   // namespace f4m_140b4c0b0
#pragma pop_macro("SF_INLINE")

// @f4 0x140b4c230
namespace f4m_140b4c230 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int32_t* a_state);

// Heap string: buffer, length, capacity.
struct BSStringT
{
    char* data;         // 00
    uint16_t size;      // 08
    uint16_t capacity;  // 0A

    void FUN_140044040(const char* a_text, uint32_t a_length);
};

// Scaleform GFx::Value as laid out in the game: object interface, type, payload, aux data.
namespace Scaleform { namespace GFx {
class Value
{
public:
    class ObjectInterface;

    enum
    {
        kManagedBit = 0x40,
        kTypeMask = 0x8F,
        kDisplayObject = 10
    };

    Value() : objectInterface(0), type(0) {}
    ~Value();
    bool IsManaged() const { return (type & kManagedBit) != 0; }
    bool IsDisplayObject() const { return (type & kTypeMask) == kDisplayObject; }

    ObjectInterface* objectInterface;  // 00
    uint32_t type;                     // 08
    union ValueUnion { void* data; double number; } value;  // 10
    uint64_t dataAux;                  // 18
};

class MovieRoot;
}}
void FUN_1412c1230(Scaleform::GFx::MovieRoot* a_movie, Scaleform::GFx::Value* a_value, const char* a_text);
namespace Scaleform { namespace GFx {

class Value::ObjectInterface
{
public:
    void* unk00;          // 00
    MovieRoot* movieRoot;  // 08

    bool FUN_1420d05e0(void* a_data, const char* a_name, const Value& a_value, bool a_isDisplayObject);
    void FUN_1420b9c80(Value* a_value, void* a_data);
};

class MovieRoot
{
public:
    void FUN_1412c1230(Value* a_value, const char* a_text);
};

inline Value::~Value()
{
    if (IsManaged()) {
        objectInterface->FUN_1420b9c80(this, value.data);
    }
}
} }

extern BSStringT DAT_145a67828;
extern Scaleform::GFx::Value DAT_145a67620;
void FUN_140b4ec70(void* a_arg);
extern char DAT_142c4bb83[];

void FUN_140b4c230(const char* a_email)
{
    BSStringT text;
    text.data = 0;
    text.size = 0;
    text.capacity = 0;
    text.FUN_140044040(a_email, 0);

    char* old = DAT_145a67828.data;
    DAT_145a67828.data = text.data;
    DAT_145a67828.size = text.size;
    DAT_145a67828.capacity = text.capacity;
    if (old) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(old, false);
    }

    Scaleform::GFx::Value value;
    FUN_1412c1230(DAT_145a67620.objectInterface->movieRoot, &value, DAT_145a67828.data ? DAT_145a67828.data : DAT_142c4bb83);
    DAT_145a67620.objectInterface->FUN_1420d05e0(DAT_145a67620.value.data, "DefaultEmail", value, DAT_145a67620.IsDisplayObject());
    FUN_140b4ec70(0);
}
}   // namespace f4m_140b4c230

// @f4 0x140b4c3e0
#pragma push_macro("SF_INLINE")
namespace f4m_140b4c3e0 {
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

    // The menu's movie root.  src: reasoned
    extern Scaleform::GFx::Value DAT_145a67600;

    // src: PC_PDB_2019 (bound names)
    void ShowSpinnerText(const char* text);
    void BnetStringListCallbackFn(BSPlatform::BNetResult result, uint64_t handle,
                                  const BSPlatform::BSBethesdaPlatform::StringList& list);
    void BnetInt32CallbackFn(BSPlatform::BNetResult result, uint64_t handle, int value);
    void AddAsyncRequest_NoCreate(AsyncModRequest* apAddRequest);
    AsyncModRequest* AddAsyncRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, const char* aAffectedContent);
    void onLoginSuccess();
}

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

// After a login: tells the movie, then asks Bethesda.net for the Creation Club categories and the wallet balance.
// src: PC_PDB_2019 0x140b4c3e0
void CreationClub::onLoginSuccess()
{
    ShowSpinnerText("$Waiting for data...");
    DAT_145a67600.Invoke("OnLoginSuccess", 0, 0, 0);
    AddAsyncRequest(kRequest7, DAT_145a679f0->GetCreationClubCategoriesListAsync(BnetStringListCallbackFn), 0);
    AddAsyncRequest(kRequest8, DAT_145a679f0->GetWalletBalanceAsync(BnetInt32CallbackFn), 0);
}
}   // namespace f4m_140b4c3e0
#pragma pop_macro("SF_INLINE")

// @f4 0x140b4c570
#pragma push_macro("SF_INLINE")
namespace f4m_140b4c570 {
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




namespace BSPlatform {
    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound name)
        bool GetDefaultNewsOptIn() const;
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;
// An empty message.  src: reasoned (points at an empty string)
extern const char* DAT_14377fe90;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // The menu's movie root.  src: reasoned
    extern Scaleform::GFx::Value DAT_145a67620;

    // src: PC_PDB_2019 (bound name)
    void DoStandardLogin(bool gotoQuickAccount);
}

// Tells the movie whether news is wanted by default, then shows the quick account page or the login screen.
// src: PC_PDB_2019 0x140b4c570
void CreationClub::DoStandardLogin(bool gotoQuickAccount)
{
    DAT_145a67620.SetMember("GetNewsByDefault", Scaleform::GFx::Value(DAT_145a679f0->GetDefaultNewsOptIn()));
    if (gotoQuickAccount) {
        DAT_145a67620.Invoke("ShowNewAccountPage", 0, 0, 0);
    } else {
        Scaleform::GFx::Value message(DAT_14377fe90);
        DAT_145a67620.Invoke("ShowLoginScreen", 0, &message, 1);
    }
}
}   // namespace f4m_140b4c570
#pragma pop_macro("SF_INLINE")

// @f4 0x140b4c6c0
namespace f4m_140b4c6c0 {
extern char DAT_1438cc980[]; // src: PC_PDB_2019, memory manager storage
extern unsigned int DAT_1438cce00; // src: PC_PDB_2019, memory manager initialization fence

// src: PC_PDB_2019
class MemoryManager {
public:
    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* fence);
};

class DynamicMemoryManagementPol; // src: PC_PDB_2019

// src: PC_PDB_2019
template <class Char, int MaxLength, class MemoryPolicy>
class BSStringT {
public:
    explicit BSStringT(const Char* text) : data(nullptr), length(0), capacity(0)
    {
        Set(text, 0);
    }

    BSStringT& operator=(BSStringT&& other)
    {
        Char* oldData = data;
        data = other.data;
        length = other.length;
        capacity = other.capacity;
        if (oldData)
            MemoryManager::GetSingleton()->Deallocate(oldData, false);
        return *this;
    }

    bool Set(const Char* text, unsigned __int64 length);

private:
    Char* data;
    unsigned short length;
    unsigned short capacity;
};

namespace BSPlatform {
// src: PC_PDB_2019; enumerator inferred from the failed login path.
enum BNetResult { kLoginRequestFailed = 0x142 };

// src: PC_PDB_2019
class BSBethesdaPlatform {
public:
    BNetResult Logout();
    unsigned __int64 LoginAsync(const char* username, const char* password,
                                std::function<void(BNetResult, unsigned __int64)> callback);
};
}

extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0; // src: PC_PDB_2019, platform singleton
extern BSStringT<char, -1, DynamicMemoryManagementPol> DAT_145a676f0; // src: reasoned name, stored username
extern BSStringT<char, -1, DynamicMemoryManagementPol> DAT_145a67700; // src: reasoned name, stored password
extern int DAT_145a675bc; // src: reasoned name, pending authentication result

namespace CreationClub {
// src: PC_PDB_2019; enumerators inferred from the two login modes.
enum ASYNC_REQUEST_TYPE { kDevLogin = 1, kLogin = 3 };
struct AsyncModRequest; // src: PC_PDB_2019

// src: PC_PDB_2019
void StandardBnetCallbackFn(BSPlatform::BNetResult result, unsigned __int64 requestID);
void ShowSpinnerText(const char* text);
AsyncModRequest* AddAsyncRequest(ASYNC_REQUEST_TYPE type, unsigned __int64 requestID, const char* identifier);
bool ProcessAuthResult();
void ReturnToLoginAfterFailure(BSPlatform::BNetResult result, ASYNC_REQUEST_TYPE type);

// src: PC_PDB_2019 0x140b4c6c0
bool AttemptLogin(const char* astrUsername, const char* astrPassword, bool aIsDevLogin)
{
    bool loggedIn = false;
    if (astrUsername && *astrUsername && astrPassword && *astrPassword) {
        DAT_145a679f0->Logout();
        BSPlatform::BSBethesdaPlatform* platform = DAT_145a679f0;
        const unsigned __int64 requestID = platform->LoginAsync(
            astrUsername, astrPassword, std::function<void(BSPlatform::BNetResult, unsigned __int64)>(StandardBnetCallbackFn));

        DAT_145a676f0 = BSStringT<char, -1, DynamicMemoryManagementPol>(astrUsername);
        DAT_145a67700 = BSStringT<char, -1, DynamicMemoryManagementPol>(astrPassword);

        if (requestID != static_cast<unsigned __int64>(-1)) {
            ShowSpinnerText("$Logging you in...");
            AddAsyncRequest(aIsDevLogin ? kDevLogin : kLogin, requestID, nullptr);
            loggedIn = true;
        } else if (DAT_145a675bc) {
            ProcessAuthResult();
        } else {
            ReturnToLoginAfterFailure(BSPlatform::kLoginRequestFailed, aIsDevLogin ? kDevLogin : kLogin);
        }
    }
    return loggedIn;
}
}
}   // namespace f4m_140b4c6c0

// @f4 0x140b4cca0
namespace f4m_140b4cca0 {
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

// The login movie object.  src: reasoned
extern Scaleform::GFx::Value DAT_145a67620;
// The result of the last sign-in (0 when it worked).  src: reasoned
extern int32_t DAT_145a675bc;

namespace CreationClub {
// CreationClub::ProcessAuthResult  // src: modding community (Buffout 4 PDB)
bool ProcessAuthResult();

// After a failed sign-in, shows the login screen again with the error; true when the sign-in worked.
bool ProcessAuthResult()
{
    Scaleform::GFx::Value arg("BNET_UNKNOWN_ERROR");
    if (DAT_145a675bc != 0) {
        DAT_145a67620.Invoke("ShowLoginScreen_AfterFailure", 0, &arg, 1);
    }
    return DAT_145a675bc == 0;
}
}
}   // namespace f4m_140b4cca0
