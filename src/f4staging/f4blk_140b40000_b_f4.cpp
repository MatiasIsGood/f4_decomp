// src/f4staging/f4blk_140b40000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include <string.h>
#include <memory>
#include <functional>
#include "BSSpinLock.h"

// @f4 0x140b4b130
namespace f4m_140b4b130 {
class BSStorage {
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual int Seek(size_t offset, int origin) const;
    virtual int Read(size_t size, unsigned char* destination) const;
};

class BSSystemFileStorage : public BSStorage {
public:
    bool IsGood() const;
};

extern void** AssignStringHandle(void** handle, const char* value);

class BSFixedStringCS {
public:
    BSFixedStringCS();
    BSFixedStringCS(const char*);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS&);
    void** Assign(const char* value) { return AssignStringHandle(&pData, value); }
    void* pData;
};

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char*);
    BSFixedString(const BSFixedStringCS&);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&&);
    const char* QString() const;
    void* pData;
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned Add(T&&);
};
template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

extern BSFixedStringCS DAT_1458d0680;
extern unsigned DAT_1458d0688;
extern void FUN_142b543f0();
extern const char DAT_142c4bb83[];

extern const char DAT_142d1f4b4[];  // Master file extension in the shared suffix pool.
template<class T>
inline int ReadValue(const BSSystemFileStorage& manifest, T& result)
{
    T value;
    int error = manifest.Read(sizeof(value), reinterpret_cast<unsigned char*>(&value));
    if (!error)
        result = value;
    return error;
}

namespace CreationClubPluginUtility {
// src: named symbol for the manifest plugin reader
void GetPluginFilesFromManifest(const BSSystemFileStorage& manifest, BSScrapArray<BSFixedString>& plugins)
{
    if (!manifest.IsGood())
        return;
    manifest.Seek(0, 0);
    BSFixedString path;
    for (;;) {
        int error;
        {
            BSFixedStringCS record;
            unsigned short length = 0;
            error = ReadValue(manifest, length);
            unsigned count = length;
            if (!error) {
                if (count) {
                    MemoryManager::AutoScrapBuffer buffer(count + 1, 8);
                    char* chars = static_cast<char*>(buffer.pPtr);
                    error = manifest.Read(count, reinterpret_cast<unsigned char*>(chars));
                    chars[count] = '\0';
                    record.Assign(chars);
                } else {
                    if (!(DAT_1458d0688 & 1)) {
                        DAT_1458d0688 |= 1;
                        new (&DAT_1458d0680) BSFixedStringCS(DAT_142c4bb83);
                        atexit(FUN_142b543f0);
                    }
                    record = DAT_1458d0680;
                }
            }
            path = BSFixedString(record);
        }
        if (error)
            break;
        const char* slash = strrchr(path.QString(), '/');
        const char* extension = strrchr(path.QString(), '.');
        if (!slash)
            slash = strrchr(path.QString(), '\\');
        if (extension && *extension && slash && *slash &&
            (!_stricmp(extension, DAT_142d1f4b4) ||
             !_stricmp(extension, ".esp") || !_stricmp(extension, ".esl")))
            plugins.Add(BSFixedString(slash + 1));
    }
}
}
}   // namespace f4m_140b4b130

// @f4 0x140b4b390
namespace f4m_140b4b390 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)

class BSFixedStringCS;
extern uint32_t DAT_1458d0688;
extern BSFixedStringCS DAT_1458d0680;
extern "C" void FUN_142b543f0();

namespace BSStringPool { class Entry; }

class BSFixedStringCS {
public:
    BSFixedStringCS();
    BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& arRhs);
    BSFixedStringCS& operator<<(const char* apString);

    static const BSFixedStringCS& QEmptyString()
    {
        if (!(DAT_1458d0688 & 1)) {
            DAT_1458d0688 |= 1;
            new (&DAT_1458d0680) BSFixedStringCS("");
            atexit(FUN_142b543f0);
        }
        return DAT_1458d0680;
    }

    BSStringPool::Entry* pData;
};

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedStringCS& arString);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arRhs);
    const char* QString() const;

    BSStringPool::Entry* pData;
};

class FixedLengthMemoryManagementPol;

template <class T, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() { pString = 0; }
    operator const T*() const { return pString ? pString : ""; }
    int SPrintF(const T* apFormat, ...);

private:
    T cBuffer[N];
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

class BSIntrusiveRefCounted {
    uint32_t uiRefCount;
};

namespace BSStorageDefs {
    enum ErrorCode { kSuccess };   // other values unknown
    enum SeekMode : int;
    class StreamBuffer;
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t, BSStorageDefs::SeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t auiNumBytes, uint8_t* apBuffer) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t auiNumBytes, const uint8_t* apBuffer);

    template <class T> BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        T value;
        T result = T();
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<uint8_t*>(&value));
        if (eResult == BSStorageDefs::kSuccess)
            result = value;
        arValue = result;
        return eResult;
    }

    // Body rebuilt from the game's out-of-line copy (0x1404666e0).
    BSStorageDefs::ErrorCode ReadString(BSFixedStringCS& arString, bool abShortLength) const
    {
        uint32_t uiLength;
        BSStorageDefs::ErrorCode eResult;
        if (abShortLength) {
            uint16_t usLength;
            eResult = Read(usLength);
            uiLength = usLength;
        } else {
            eResult = Read(uiLength);
        }
        if (eResult == BSStorageDefs::kSuccess) {
            if (uiLength) {
                MemoryManager::AutoScrapBuffer buffer(uiLength + 1, 8);
                char* pText = static_cast<char*>(buffer.pPtr);
                eResult = Read(uiLength, reinterpret_cast<uint8_t*>(pText));
                pText[uiLength] = '\0';
                arString << pText;
            } else {
                arString = BSFixedStringCS::QEmptyString();
            }
        }
        return eResult;
    }

protected:
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

class BSSystemFile {
public:
    enum ErrorCode { kSuccess };   // other values unknown
    enum AccessMode { kAccessRead };   // name guessed; other values unknown
    enum OpenMode { kOpenDefault };    // name guessed; other values unknown

    static ErrorCode DeleteFileA(const char* apPath);

    unsigned int uiFlags;
    void* hFile;
};

class BSSystemFileStorage : public BSStorage {
public:
    BSSystemFileStorage(const char* apPath, BSSystemFile::AccessMode aAccess, BSSystemFile::OpenMode aOpen);
    virtual ~BSSystemFileStorage();
    bool IsGood() const;

    BSSystemFile kFile;   // name guessed
    bool bUnknown30;      // meaning unknown
    bool bUnknown31;      // meaning unknown
    bool bUnknown32;      // meaning unknown
};

class BSGameDataSystemUtility {
public:
    static BSGameDataSystemUtility& QInstance();
    virtual ~BSGameDataSystemUtility();

    uint16_t usUnknown08;    // meaning unknown
    uint8_t ucUnknown0A;     // meaning unknown
    uint32_t uiUnknown0C;    // meaning unknown
    char cUnknown10[0x420];  // text buffer (the constructor clears its first byte); meaning unknown
    uint64_t uiUnknown430;   // meaning unknown
    uint64_t uiUnknown438;   // meaning unknown
    uint64_t uiUnknown440;   // meaning unknown
    uint32_t uiUnknown448;   // meaning unknown
    char cDataPath[260];     // name guessed: folder the manifest paths are relative to
};

class TESFile {
public:
    void SetChecked(bool abChecked);
    bool CloseTES(bool abForce);
};

class TESDataHandler {
public:
    TESFile* GetListFile(const char* apFileName);
    bool RemoveListFile(TESFile* apFile);
    void CloseRegisteredArchive(const BSFixedString& arName);
};

class FileFinder {
public:
    enum FILE_LOCATION { kNotFound };   // other values unknown
    FILE_LOCATION Exist(const char* apPath, char* apFullPath, unsigned int auiFlags, unsigned int auiLocations);
};

extern TESDataHandler* DAT_1458cf080;   // TESDataHandler pinstanceS
extern FileFinder* DAT_145be8060;       // FileFinder instance (real name unknown)

namespace ModManagerPluginUtility {

// src: PC_PDB_2019 0x140b4b390
void DeleteFilesUsingManifest_140b4b390(const char* strManifestFilename)
{
    BSSystemFile::ErrorCode eDeleteResult = BSSystemFile::kSuccess;
    BSSystemFileStorage manifestFile(strManifestFilename, BSSystemFile::kAccessRead, BSSystemFile::kOpenDefault);
    if (manifestFile.IsGood()) {
        BSFixedString strpath;
        BSStringT<char, 260, FixedLengthMemoryManagementPol> strFilename;
        do {
            BSStorageDefs::ErrorCode eReadResult;
            {
                BSFixedStringCS stringHolder;
                eReadResult = manifestFile.ReadString(stringHolder, true);
                strpath = BSFixedString(stringHolder);
            }
            if (eReadResult != BSStorageDefs::kSuccess)
                break;

            const char* pSlash = strrchr(strpath.QString(), '/');
            const char* pExtension = strrchr(strpath.QString(), '.');
            if (!pSlash)
                pSlash = strrchr(strpath.QString(), '\\');

            if (pExtension && *pExtension && pSlash && *pSlash) {
                if (!_stricmp(pExtension, ".esm") || !_stricmp(pExtension, ".esp") || !_stricmp(pExtension, ".esl")) {
                    TESFile* pFile = DAT_1458cf080->GetListFile(pSlash + 1);
                    if (pFile) {
                        pFile->SetChecked(false);
                        pFile->CloseTES(true);
                        DAT_1458cf080->RemoveListFile(pFile);
                    }
                } else if (!_stricmp(pExtension, ".ba2")) {
                    DAT_1458cf080->CloseRegisteredArchive(pSlash + 1);
                }
            }

            BSGameDataSystemUtility& gameDataUtility = BSGameDataSystemUtility::QInstance();
            strFilename.SPrintF("%s%s", gameDataUtility.cDataPath, strpath.QString());
            if (DAT_145be8060->Exist(strFilename, 0, 1, 0xFFFFFFFF))
                eDeleteResult = BSSystemFile::DeleteFileA(strFilename);
        } while (eDeleteResult == BSSystemFile::kSuccess);
    }
}

}
}   // namespace f4m_140b4b390

// @f4 0x140b4b910
#pragma push_macro("SF_INLINE")
namespace f4m_140b4b910 {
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



// The system's platform services (Steam on PC).  src: PC_PDB_2019 (class name)
class BSSystemUtility {
public:
    // BSSystemUtility::QInstance  src: PC_PDB_2019 (bound name)
    static BSSystemUtility& QInstance();
    virtual ~BSSystemUtility();
    // Gives the signed-in user's encrypted app ticket and its size.  src: reasoned (the Steam version stores a buffer
    // and its length)
    virtual void GetEncryptedAppTicket(unsigned char*& ticket, uint64_t& size);
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultFailed = 0x142,
        kResultPending = 0x145,
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t)> Callback;
        // src: PC_PDB_2019 (bound name)
        uint64_t LoginSteamAsync(unsigned char* ticket, uint64_t size, Callback callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kLoginSteam = 2,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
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

    // src: PC_PDB_2019 (bound names)
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    void ReturnToLoginAfterFailure(BSPlatform::BNetResult result, ASYNC_REQUEST_TYPE type);
    void DoStandardLogin(bool flag);
    void SteamAuthLoginCallback(int result);
}

// Logs in to Bethesda.net with the user's Steam ticket; with no ticket, logs in the standard way.
// src: PC_PDB_2019 0x140b4b910
void CreationClub::SteamAuthLoginCallback(int result)
{
    unsigned char* ticket;
    uint64_t ticketSize;
    BSSystemUtility::QInstance().GetEncryptedAppTicket(ticket, ticketSize);
    if (ticket && *ticket) {
        uint64_t handle = DAT_145a679f0->LoginSteamAsync(ticket, ticketSize, StandardBnetCallbackFn);
        if (handle != (uint64_t)-1) {
            AsyncModRequest* request = new AsyncModRequest(kLoginSteam, handle);
            AddAsyncRequest_NoCreate(request);
            if (request) {
                return;
            }
        }
        ReturnToLoginAfterFailure(BSPlatform::kResultFailed, kLoginSteam);
    } else {
        DoStandardLogin(false);
    }
}
}   // namespace f4m_140b4b910
#pragma pop_macro("SF_INLINE")

// @f4 0x140b4ba30
#pragma push_macro("SF_INLINE")
namespace f4m_140b4ba30 {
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



// The system's platform services (Steam on PC).  src: PC_PDB_2019 (class name)
class BSSystemUtility {
public:
    // BSSystemUtility::QInstance  src: PC_PDB_2019 (bound name)
    static BSSystemUtility& QInstance();
    virtual ~BSSystemUtility();
    // Gives the signed-in user's encrypted app ticket and its size.  src: reasoned (the Steam version stores a buffer
    // and its length)
    virtual void GetEncryptedAppTicket(unsigned char*& ticket, uint64_t& size);
};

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
        uint64_t LinkSteamAsync(unsigned char* ticket, uint64_t size, Callback callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kLinkSteam = 4,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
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

    // The menu's movie root and whether it is shown.  src: reasoned
    extern bool DAT_145a675b2;
    extern Scaleform::GFx::Value DAT_145a67620;

    // src: PC_PDB_2019 (bound names)
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    void SteamAuthLinkCallback(int result);
}

// Links the Bethesda.net account to Steam with the user's Steam ticket; with no ticket, shows the login screen with
// an error.  src: PC_PDB_2019 0x140b4ba30
void CreationClub::SteamAuthLinkCallback(int result)
{
    unsigned char* ticket;
    uint64_t ticketSize;
    BSSystemUtility::QInstance().GetEncryptedAppTicket(ticket, ticketSize);
    if (ticket && *ticket) {
        uint64_t handle = DAT_145a679f0->LinkSteamAsync(ticket, ticketSize, StandardBnetCallbackFn);
        if (handle != (uint64_t)-1) {
            AddAsyncRequest_NoCreate(new AsyncModRequest(kLinkSteam, handle));
        }
    } else if (DAT_145a675b2) {
        Scaleform::GFx::Value args[2];
        args[1] = "FAILED_TO_LINK_TO_STEAM";
        DAT_145a67620.Invoke("ShowLoginScreen", 0, args, 2);
    }
}
}   // namespace f4m_140b4ba30
#pragma pop_macro("SF_INLINE")

// @f4 0x140b4bdb0
namespace f4m_140b4bdb0 {
// A string owned by the dictionary entry (only its address is passed on here).
struct BSStringT {
    char* data;
    uint16_t length;
    uint16_t capacity;
};

// One entry of the global name dictionary.  src: FUN_140b4bdb0
struct DictionaryEntry {
    uint64_t unk00;
    uint64_t key;    // +0x08, the value searched for
    uint32_t unk10;
    int32_t value;   // +0x14, written from the first argument
    uint64_t unk18;
    BSStringT text;  // +0x20, written from the third argument
};

struct BSReadWriteLock {
    BSSpinLock spinLock;
};

extern DictionaryEntry** DAT_145a67850;  // entry table
extern uint32_t DAT_145a67860;           // entry count
extern BSReadWriteLock DAT_145a67880;    // guards the table

void FUN_141b10930(BSReadWriteLock* lock);  // lock_read
void FUN_141b10bf0(BSReadWriteLock* lock);  // unlock_read
void FUN_140044040(BSStringT* text, const char* source, uint32_t length);  // Set

// Holds the read lock for the duration of the lookup.
struct ReadLockScope {
    BSReadWriteLock* lock;

    explicit ReadLockScope(BSReadWriteLock* l) : lock(l) { FUN_141b10930(l); }
    ~ReadLockScope() { FUN_141b10bf0(lock); }
};

// src: FUN_140b4bdb0
void FUN_140b4bdb0(int32_t value, uint64_t key, const char* text) {
    ReadLockScope lock(&DAT_145a67880);

    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < DAT_145a67860 && index == 0xFFFFFFFF; ++i) {
        if (DAT_145a67850[i]->key == key)
            index = i;
    }

    if (index != 0xFFFFFFFF) {
        FUN_140044040(&DAT_145a67850[index]->text, text, 0);
        DAT_145a67850[index]->value = value;
    }
}
}   // namespace f4m_140b4bdb0
