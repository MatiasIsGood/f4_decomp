// src/f4staging/f4blk_140b60000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>

// @f4 0x140b67650
#pragma push_macro("SF_INLINE")
namespace f4m_140b67650 {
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



// A string kept in a fixed buffer of 260 characters: BSStringT<char,260,FixedLengthMemoryManagementPol> in the
// game's source (src: PC_PDB_2019), named here as the shared symbol map binds it.  src: modding community (Buffout 4
// PDB); layout src: reasoned (the string pointer and its lengths after the buffer)
class FixedStringBuffer260 {
public:
    FixedStringBuffer260() : pString(0), sLen(0), sMaxLen(0) {}
    const char* GetString() const { return pString ? pString : ""; }
    char buffer[260];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
// BSStringT<char,260,FixedLengthMemoryManagementPol>::SPrintF (src: PC_PDB_2019 0x140046b70) and BSsprintf
// (src: PC_PDB_2019 0x1400431d0), under the names the shared symbol map binds.  src: modding community (Buffout 4 PDB)
int FormatFixedString260(FixedStringBuffer260* buffer, const char* format, ...);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// The game's data folders.  src: PC_PDB_2019 (class name); layout src: reasoned (the root folder's text)
class BSGameDataSystemUtility {
public:
    // src: PC_PDB_2019 (bound name)
    static BSGameDataSystemUtility& QInstance();
    uint8_t pad000[0x44c];
    char rootPath[260];   // +44C
};

namespace BSSystemFile {
    // The result of a file system call.  src: PC_PDB_2019 (enum name)
    enum ErrorCode {
        kErrorNone = 0,
    };
}

// A folder being read.  src: PC_PDB_2019 (class name); layout src: reasoned (the find data at +110, the state at
// +254)
class BSSystemDir {
public:
    // src: PC_PDB_2019 (bound names)
    ~BSSystemDir();
    BSSystemFile::ErrorCode NextEntry(bool& done);
    uint8_t pad000[0x110];
    unsigned int fileAttributes;   // +110
    uint8_t pad114[0x28];
    char fileName[260];            // +13C
    uint8_t pad240[0x14];
    BSSystemFile::ErrorCode state; // +254
};
// The files of a folder.  src: modding community (Buffout 4 PDB: the name the shared symbol map binds for the
// BSSystemDir constructor, src: PC_PDB_2019 0x141b56a10)
class FileList : public BSSystemDir {
public:
    FileList(const char* path);
};

// What a visitor returns.  src: reasoned
enum VisitResult {
    kVisitStop = 0,
    kVisitContinue = 1,
};

// The menu's movie values.  src: reasoned
extern Scaleform::GFx::Value DAT_145a67a40;
extern Scaleform::GFx::Value DAT_145a67a80;
// The second plugin folder's name.  src: reasoned
extern const char* DAT_14377fe48;

// The menu's two folder lambdas, written as classes named after their types (lambda types cannot be named); each
// calls its out-of-line body.  src: PC_PDB_2019 (class names)
struct _lambda_9a1c741bfada78049310d1077689a9ab_ {
    bool* captured;
    VisitResult operator()(const char* path) { return FUN_140b6fb70(path); }
    // _lambda_9a1c741bfada78049310d1077689a9ab_::operator()  // src: PC_PDB_2019 0x140b6fb70
    VisitResult FUN_140b6fb70(const char* path);
};
struct _lambda_aab07fd17b7a864ed4f41b5f1033cba3_ {
    char* captured;
    VisitResult operator()(const char* path) { return FUN_140b70130(path); }
    // _lambda_aab07fd17b7a864ed4f41b5f1033cba3_::operator()  // src: PC_PDB_2019 0x140b70130
    VisitResult FUN_140b70130(const char* path);
};

namespace ModManager {
    void PopulateLibraryPluginList();
}

// Fills the library list with the plugins of the data folder and the second plugin folder, then tells the movie.
// src: PC_PDB_2019 0x140b67650
void ModManager::PopulateLibraryPluginList()
{
    DAT_145a67a80.RemoveElements(0);
    FixedStringBuffer260 folder;
    FormatFixedString260(&folder, "%sdata", BSGameDataSystemUtility::QInstance().rootPath);
    // Captured by the data folder lambda.  src: reasoned
    bool dataFlag;
    {
        _lambda_9a1c741bfada78049310d1077689a9ab_ dataVisitor = { &dataFlag };
        VisitResult result = kVisitContinue;
        const char* path = folder.GetString();
        FileList list(path);
        if (list.state == BSSystemFile::kErrorNone) {
        bool done = false;
        while (result == kVisitContinue && !done && list.state == BSSystemFile::kErrorNone) {
            if (list.NextEntry(done) == BSSystemFile::kErrorNone && !done && (list.fileAttributes & 0x2a0)) {
                char filePath[260];
                FormatTextBuffer(filePath, 260, "%s/%s", path, list.fileName);
                result = dataVisitor(filePath);
            }
        }
        }
    }
    char found[260] = {};
    const char* ccFolder = DAT_14377fe48;
    FormatFixedString260(&folder, "%s%s", BSGameDataSystemUtility::QInstance().rootPath, ccFolder);
    {
        _lambda_aab07fd17b7a864ed4f41b5f1033cba3_ ccVisitor = { found };
        VisitResult result = kVisitContinue;
        const char* path = folder.GetString();
        FileList list(path);
        if (list.state == BSSystemFile::kErrorNone) {
        bool done = false;
        while (result == kVisitContinue && !done && list.state == BSSystemFile::kErrorNone) {
            if (list.NextEntry(done) == BSSystemFile::kErrorNone && !done && (list.fileAttributes & 0x2a0)) {
                char filePath[260];
                FormatTextBuffer(filePath, 260, "%s/%s", path, list.fileName);
                result = ccVisitor(filePath);
            }
        }
        }
    }
    DAT_145a67a40.Invoke("onLibraryArrayChange", 0, 0, 0);
}
}   // namespace f4m_140b67650
#pragma pop_macro("SF_INLINE")

// @f4 0x140b678e0
#pragma push_macro("SF_INLINE")
namespace f4m_140b678e0 {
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

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };

    // A mod's details from Bethesda.net.  src: PC_PDB_2019 (class name); layout src: reasoned (0x160 bytes)
    class BSUserContent {
    public:
        // src: PC_PDB_2019 (bound name)
        BSUserContent();
        uint64_t pad00[0x2c];
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound name)
        uint64_t GetUGCAsync(const char* contentId, std::function<void (BNetResult, uint64_t, const BSUserContent&)> callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kGetDetails = 0x11,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : handle(handle), type(type), result(BSPlatform::kResultPending), contentId(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        BSPlatform::BNetResult result;
        const char* contentId;
    };

    // A request that keeps a mod's details for its answer.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct GetDetailsRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        GetDetailsRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~GetDetailsRequest();
        BSPlatform::BSUserContent details;   // +20
    };

    // src: PC_PDB_2019 (bound names)
    void GetUGCCallbackFn(BSPlatform::BNetResult result, uint64_t handle, const BSPlatform::BSUserContent& content);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    void PopulateDetailedInfo(Scaleform::GFx::Value& arModEntry);
}

// Asks Bethesda.net for the details of the mod.  src: PC_PDB_2019 0x140b678e0
void ModManager::PopulateDetailedInfo(Scaleform::GFx::Value& arModEntry)
{
    Scaleform::GFx::Value contentId;
    if (arModEntry.GetMember("contentId", &contentId)) {
        const char* id = contentId.GetString();
        uint64_t handle = DAT_145a679f0->GetUGCAsync(contentId.GetString(), GetUGCCallbackFn);
        if (handle != (uint64_t)-1) {
            AddAsyncRequest_NoCreate(new GetDetailsRequest(kGetDetails, handle, id));
        }
    }
}
}   // namespace f4m_140b678e0
#pragma pop_macro("SF_INLINE")
