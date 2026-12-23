// src/f4staging/f4blk_140b40000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include "BSTArray.h"

// @f4 0x140b4f120
#pragma push_macro("SF_INLINE")
namespace f4m_140b4f120 {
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


// src: PC_PDB_2019 (bound name)
void* AllocateDefaultAlignedBytes(size_t size);

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t)> Callback;
        // src: PC_PDB_2019 (bound name)
        uint64_t AcceptLegalDocumentAsync(int document, Callback callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kAcceptLegalDocument = 0x10,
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

    // A request that keeps a number for its answer.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct GetIntRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        GetIntRequest(ASYNC_REQUEST_TYPE type, uint64_t handle) : AsyncModRequest(type, handle) {}
        virtual ~GetIntRequest();
        int value;
    };

    // src: PC_PDB_2019 (bound names)
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    void AcceptLegalDocument(int aiLegalDocIndex);
}

// Tells Bethesda.net that the user accepted a legal document, keeping the document's index for the answer.
// src: PC_PDB_2019 0x140b4f120
void CreationClub::AcceptLegalDocument(int aiLegalDocIndex)
{
    uint64_t handle = DAT_145a679f0->AcceptLegalDocumentAsync(aiLegalDocIndex, StandardBnetCallbackFn);
    GetIntRequest* request;
    if (handle == (uint64_t)-1) {
        request = 0;
    } else {
        request = new GetIntRequest(kAcceptLegalDocument, handle);
        AddAsyncRequest_NoCreate(request);
    }
    request->value = aiLegalDocIndex;
}
}   // namespace f4m_140b4f120
#pragma pop_macro("SF_INLINE")

// @f4 0x140b4f1e0
#pragma push_macro("SF_INLINE")
namespace f4m_140b4f1e0 {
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


// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator  src: PC_PDB_2019 (bound names; not
// declared by BSTArray.h yet)
void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }

    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

class DynamicMemoryManagementPol;

// The engine's string.  src: PC_PDB_2019 (class name)
template <class C, int N, class Policy>
class BSStringT {
public:
    ~BSStringT()
    {
        C* string = data;
        if (string) {
            MemoryManager::GetSingleton().Deallocate(string, false);
            data = 0;
        }
    }

    // src: PC_PDB_2019 (bound name)
    bool Set(const C* string, size_t length);

    C* data;
    uint16_t size;
    uint16_t capacity;
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};

    // What a new Bethesda.net account is made with.  src: PC_PDB_2019 (class name); layout src: reasoned (the
    // constructor and the inlined destructor)
    class BSBNetAccountInfo {
    public:
        // src: PC_PDB_2019 (bound names)
        BSBNetAccountInfo();
        void AcceptLegalDocument(int document);

        BSStringT<char, -1, DynamicMemoryManagementPol> email;      // +00
        BSStringT<char, -1, DynamicMemoryManagementPol> password;   // +10
        bool newsChecked;                                            // +20
        bool coppaChecked;                                           // +21
        BSTArray<int> acceptedDocuments;                             // +28
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t)> Callback;

        // src: PC_PDB_2019 (bound names)
        BNetResult Logout();
        uint64_t CreateQuickAccountAsync(const BSBNetAccountInfo& info, Callback callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kCreateQuickAccount = 6,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name and layout)
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        virtual ~AsyncModRequest();

        uint64_t _ID;
        ASYNC_REQUEST_TYPE _Type;
        BSPlatform::BNetResult _Result;
        const char* _AffectedContentID;
    };

    // A request that keeps a movie value for its answer.  src: PC_PDB_2019 (class name); layout src: reasoned (the
    // value at +0x20)
    struct SavedGFxValueRequest : AsyncModRequest {
        // src: PC_PDB_2019 (bound name)
        SavedGFxValueRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, Scaleform::GFx::Value value, const char* contentId);

        Scaleform::GFx::Value _Value;   // +20
    };

    // A legal document the user must accept.  src: reasoned (0x40 bytes, its id first)
    struct LegalDocument {
        int id;
        uint8_t pad04[0x3c];
    };
    // The legal documents shown on the EULA screen.  src: reasoned
    extern BSTArray<LegalDocument> DAT_145a676a0;

    // src: PC_PDB_2019 (bound names)
    void ShowSpinnerText(const char* text);
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    void ReturnToLoginAfterFailure(BSPlatform::BNetResult result, ASYNC_REQUEST_TYPE type);

    void CreateQuickAccount(Scaleform::GFx::Value& astrEmailAddress, bool aCoppaChecked, bool aNewsChecked);
}

// Logs out, then asks Bethesda.net for a quick account with the given email and the accepted legal documents; the
// email value is kept for the answer.  src: PC_PDB_2019 0x140b4f1e0
void CreationClub::CreateQuickAccount(Scaleform::GFx::Value& astrEmailAddress, bool aCoppaChecked, bool aNewsChecked)
{
    DAT_145a679f0->Logout();
    ShowSpinnerText("$Creating quick account...");
    BSPlatform::BSBNetAccountInfo info;
    info.email.Set(astrEmailAddress.GetString(), 0);
    info.coppaChecked = aCoppaChecked;
    info.newsChecked = aNewsChecked;
    for (uint32_t i = 0; i < DAT_145a676a0.size; ++i) {
        info.AcceptLegalDocument(DAT_145a676a0[i].id);
    }
    uint64_t handle;
    SavedGFxValueRequest* request =
        (handle = DAT_145a679f0->CreateQuickAccountAsync(info, BSPlatform::BSBethesdaPlatform::Callback(StandardBnetCallbackFn)))
            != (uint64_t)-1
        ? new SavedGFxValueRequest(kCreateQuickAccount, handle, Scaleform::GFx::Value(static_cast<const char*>(0)), 0)
        : 0;
    if (handle != (uint64_t)-1) {
        AddAsyncRequest_NoCreate(request);
    }
    if (request) {
        request->_Value = astrEmailAddress;
    } else {
        ReturnToLoginAfterFailure(static_cast<BSPlatform::BNetResult>(0x142), kCreateQuickAccount);
    }
}
}   // namespace f4m_140b4f1e0
#pragma pop_macro("SF_INLINE")

// @f4 0x140b4f7d0
#pragma push_macro("SF_INLINE")
namespace f4m_140b4f7d0 {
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



// src: PC_PDB_2019 (bound name)
void* AllocateDefaultAlignedBytes(size_t size);

class DynamicMemoryManagementPol;
// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    // src: PC_PDB_2019 (bound name)
    bool Set(const C* string, uint64_t length);
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound name)
        uint64_t DownloadImageAsync(const char* url, unsigned char* buffer, uint64_t size,
            std::function<void (BNetResult, uint64_t)> callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum ASYNC_REQUEST_TYPE : unsigned int {
        kDownloadImage = 14,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: PC_PDB_2019
    struct AsyncModRequest {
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

    // A request for an image.  src: PC_PDB_2019 (struct name); layout src: reasoned (the inlined constructor)
    struct DownloadImageRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        DownloadImageRequest(const char* contentId)
            : AsyncModRequest(kDownloadImage, 0, contentId), buffer(0), size(0), pad3C(0)
        {
        }
        virtual ~DownloadImageRequest();
        BSString textureName;   // +20
        unsigned char* buffer;  // +30
        unsigned int size;      // +38
        unsigned int pad3C;
    };

    // A texture downloaded for the menu.  src: PC_PDB_2019 (class name and layout)
    class DownloadedTextureData {
    public:
        // How the texture is used.  src: PC_PDB_2019 (enum name); value src: reasoned
        enum USAGE {
            kInUse = 1,
        };
        uint8_t pad00[0x18];
        USAGE _Usage;               // +18
        unsigned int _UserCount;    // +1C
        unsigned int _CurrAge;      // +20
    };

    // src: PC_PDB_2019 (bound names)
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    DownloadedTextureData* GetDownloadedTexture(const char* name);
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void LoadThumbnail(Scaleform::GFx::Value& arDataObj);
}

// Shows a creation's thumbnail: reuses the texture when it is already downloaded, otherwise starts the download.
// src: PC_PDB_2019 0x140b4f7d0
void CreationClub::LoadThumbnail(Scaleform::GFx::Value& arDataObj)
{
    Scaleform::GFx::Value contentId;
    Scaleform::GFx::Value imageTextureName;
    Scaleform::GFx::Value thumbnailURL;
    Scaleform::GFx::Value thumbnailSize;
    if (arDataObj.GetMember("contentId", &contentId) && arDataObj.GetMember("thumbnailURL", &thumbnailURL)
        && arDataObj.GetMember("thumbnailSize", &thumbnailSize)) {
        DownloadedTextureData* texture;
        if (arDataObj.GetMember("imageTextureName", &imageTextureName)
            && (texture = GetDownloadedTexture(imageTextureName.GetString())) != 0) {
            ++texture->_UserCount;
            texture->_Usage = DownloadedTextureData::kInUse;
            arDataObj.SetMember("imageLoadState", Scaleform::GFx::Value(2.0));
        } else {
            DownloadImageRequest* request = new DownloadImageRequest(contentId.GetString());
            request->textureName.Set(imageTextureName.GetString(), 0);
            request->size = (unsigned int)thumbnailSize.GetNumber();
            request->buffer = new unsigned char[(size_t)thumbnailSize.GetNumber()];
            request->_ID = DAT_145a679f0->DownloadImageAsync(thumbnailURL.GetString(), request->buffer,
                (unsigned int)thumbnailSize.GetNumber(), StandardBnetCallbackFn);
            AddAsyncRequest_NoCreate(request);
            arDataObj.SetMember("imageLoadState", Scaleform::GFx::Value(1.0));
        }
    }
}
}   // namespace f4m_140b4f7d0
#pragma pop_macro("SF_INLINE")

// @f4 0x140b4fb70
#pragma push_macro("SF_INLINE")
namespace f4m_140b4fb70 {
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



// src: PC_PDB_2019 (bound name)
void* AllocateDefaultAlignedBytes(size_t size);

class DynamicMemoryManagementPol;
// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    // src: PC_PDB_2019 (bound name)
    bool Set(const C* string, uint64_t length);
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound name)
        uint64_t DownloadImageAsync(const char* url, unsigned char* buffer, uint64_t size,
            std::function<void (BNetResult, uint64_t)> callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum ASYNC_REQUEST_TYPE : unsigned int {
        kDownloadImage = 14,
        kDownloadGalleryImage = 15,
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

    // A request for an image.  src: PC_PDB_2019 (struct name); layout src: reasoned (the inlined constructor)
    struct DownloadImageRequest : AsyncModRequest {
        DownloadImageRequest(ASYNC_REQUEST_TYPE type, const char* contentId)
            : AsyncModRequest(type, 0, contentId), buffer(0), size(0), pad3C(0)
        {
        }
        virtual ~DownloadImageRequest();
        BSString textureName;   // +20
        unsigned char* buffer;  // +30
        unsigned int size;      // +38
        unsigned int pad3C;
    };

    // A texture downloaded for the menu.  src: PC_PDB_2019 (class name and layout)
    class DownloadedTextureData {
    public:
        // How the texture is used.  src: PC_PDB_2019 (enum name); value src: reasoned
        enum USAGE {
            kInUse = 1,
        };
        uint8_t pad00[0x18];
        USAGE _Usage;               // +18
        unsigned int _UserCount;    // +1C
        unsigned int _CurrAge;      // +20
    };

    // src: PC_PDB_2019 (bound names)
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    DownloadedTextureData* GetDownloadedTexture(const char* name);
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void LoadGalleryImage(Scaleform::GFx::Value& arDataObj, const char* astrContentId);
}

// Shows one of a creation's gallery images: reuses the texture when it is already downloaded, otherwise starts the
// download.  src: PC_PDB_2019 0x140b4fb70
void CreationClub::LoadGalleryImage(Scaleform::GFx::Value& arDataObj, const char* astrContentId)
{
    Scaleform::GFx::Value imageTextureName;
    Scaleform::GFx::Value imageURL;
    Scaleform::GFx::Value imageSize;
    if (arDataObj.GetMember("imageURL", &imageURL) && arDataObj.GetMember("imageSize", &imageSize)) {
        DownloadedTextureData* texture;
        if (arDataObj.GetMember("imageTextureName", &imageTextureName)
            && (texture = GetDownloadedTexture(imageTextureName.GetString())) != 0) {
            ++texture->_UserCount;
            texture->_Usage = DownloadedTextureData::kInUse;
            arDataObj.SetMember("imageLoadState", Scaleform::GFx::Value(2.0));
        } else {
            DownloadImageRequest* request = new DownloadImageRequest(kDownloadGalleryImage, astrContentId);
            request->textureName.Set(imageTextureName.GetString(), 0);
            request->size = (unsigned int)imageSize.GetNumber();
            request->buffer = new unsigned char[request->size];
            request->_ID = DAT_145a679f0->DownloadImageAsync(imageURL.GetString(), request->buffer, request->size,
                StandardBnetCallbackFn);
            AddAsyncRequest_NoCreate(request);
            arDataObj.SetMember("imageLoadState", Scaleform::GFx::Value(1.0));
        }
    }
}
}   // namespace f4m_140b4fb70
#pragma pop_macro("SF_INLINE")
