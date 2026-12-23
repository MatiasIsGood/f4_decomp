// src/f4staging/f4blk_140b60000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <new>
#include <stdlib.h>
#include <string.h>
#include <memory>
#include "BSTArray.h"
#include "Setting.h"
#include <functional>

// @f4 0x140b64670
namespace f4m_140b64670 {
class BSFixedStringCS;

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedStringCS& arOther);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arOther);
    const char* QString() const;

private:
    void* pData;
};

void** AssignStringHandle(void** appHandle, const char* apString);

class BSFixedStringCS {
public:
    static const BSFixedStringCS& QEmptyString();
    BSFixedStringCS();
    BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& arOther);

    BSFixedStringCS& operator=(const char* apString)
    {
        AssignStringHandle(&pData, apString);
        return *this;
    }

private:
    void* pData;
};

extern BSFixedStringCS DAT_1458d0680;
extern unsigned int DAT_1458d0688;
extern const char DAT_142c4bb83[];
extern void FUN_142b543f0();

inline const BSFixedStringCS& BSFixedStringCS::QEmptyString()
{
    // Q14: Use the shared empty string, its initialization guard, and its exit callback.
    if (!(DAT_1458d0688 & 1)) {
        DAT_1458d0688 |= 1;
        new (&DAT_1458d0680) BSFixedStringCS(DAT_142c4bb83);
        atexit(FUN_142b543f0);
    }
    return DAT_1458d0680;
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(T&& arItem);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

namespace BSStorageDefs {
enum ErrorCode { kSuccess };
enum SeekMode { kBegin };
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t aOffset, BSStorageDefs::SeekMode aMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t aSize, unsigned char* apBuffer) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t aSize, const unsigned char* apBuffer);

    template <class T>
    __forceinline BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        T value;
        BSStorageDefs::ErrorCode result = Read(sizeof(T), reinterpret_cast<unsigned char*>(&value));
        arValue = T();
        if (result == BSStorageDefs::kSuccess)
            arValue = value;
        return result;
    }

    __forceinline BSStorageDefs::ErrorCode ReadString(BSFixedStringCS& arString, bool aShortLength) const
    {
        uint32_t length;
        BSStorageDefs::ErrorCode result;
        if (aShortLength) {
            uint16_t shortLength;
            result = Read(shortLength);
            length = shortLength;
        } else {
            result = Read(length);
        }

        if (result == BSStorageDefs::kSuccess) {
            if (length) {
                MemoryManager::AutoScrapBuffer buffer(length + 1, 8);
                unsigned char* text = static_cast<unsigned char*>(buffer.pPtr);
                result = Read(length, text);
                text[length] = 0;
                arString = reinterpret_cast<const char*>(text);
            } else {
                arString = BSFixedStringCS::QEmptyString();
            }
        }
        return result;
    }

    __forceinline BSStorageDefs::ErrorCode ReadString(BSFixedString& arString, bool aShortLength) const
    {
        BSFixedStringCS string;
        BSStorageDefs::ErrorCode result = ReadString(string, aShortLength);
        arString = BSFixedString(string);
        return result;
    }
};

class BSSystemFileStorage : public BSStorage {
public:
    bool IsGood() const;
};

namespace ModManagerPluginUtility {
void GetPluginFilesFromManifest(const BSSystemFileStorage& arManifestFile, BSScrapArray<BSFixedString>& aPluginFiles);
}

// src: PC_PDB_2019 0x140b64670
void ModManagerPluginUtility::GetPluginFilesFromManifest(const BSSystemFileStorage& arManifestFile, BSScrapArray<BSFixedString>& aPluginFiles)
{
    if (arManifestFile.IsGood()) {
        arManifestFile.Seek(0, BSStorageDefs::kBegin);
        BSFixedString stringHolder;
        while (arManifestFile.ReadString(stringHolder, true) == BSStorageDefs::kSuccess) {
            const char* slash = strrchr(stringHolder.QString(), '/');
            const char* dot = strrchr(stringHolder.QString(), '.');
            if (!slash)
                slash = strrchr(stringHolder.QString(), '\\');
            if (dot && *dot && slash && *slash) {
                if (!_stricmp(dot, ".esm") || !_stricmp(dot, ".esp") || !_stricmp(dot, ".esl"))
                    aPluginFiles.Add(BSFixedString(slash + 1));
            }
        }
    }
}
}   // namespace f4m_140b64670

// @f4 0x140b648d0
namespace f4m_140b648d0 {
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

// src: PC_PDB_2019 0x140b648d0
void DeleteFilesUsingManifest(const char* strManifestFilename)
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
}   // namespace f4m_140b648d0

// @f4 0x140b64fa0
#pragma push_macro("SF_INLINE")
namespace f4m_140b64fa0 {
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
        virtual ~ObjectInterface();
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

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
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

// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateObject  // src: PC_PDB_2019 0x1420ff480 (the shared symbol map does not bind its
    // decorated name)
    void FUN_1420ff480(Value* value, const char* className, const Value* args, unsigned int argCount);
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

// The game's data folders.  src: PC_PDB_2019 (class name); layout src: reasoned (the free space read by the menu)
class BSGameDataSystemUtility {
public:
    // src: PC_PDB_2019 (bound name)
    static BSGameDataSystemUtility& QInstance();
    uint8_t pad000[0x430];
    unsigned int freeSpace;   // +430
};

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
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

    // The menu's textures, movie values, state and two login states.  src: reasoned
    extern DownloadedTextureData* DAT_145a67a00;
    extern Scaleform::GFx::Value DAT_145a67a40;
    extern Scaleform::GFx::Value DAT_145a67ac0;
    extern Scaleform::GFx::Value DAT_145a67ae0;
    extern int DAT_145a67a2c;
    extern bool DAT_145a67a16;
    extern bool DAT_145a67a17;

    // src: PC_PDB_2019 (bound names)
    void InitModsStagingFolders();
    void PopulateLibraryPluginList();
    void ShowSpinnerText(const char* text);
    void SteamAuthLoginCallback(int result);
    void DoStandardLogin(bool gotoQuickAccount);
    void FinishInitModManager();
}

// Makes the menu's textures, staging folders and data objects, fills the library, then logs in: through Steam when
// there is a Steam ticket, otherwise with the saved login, otherwise on the login screen; then shows the free space.
// src: PC_PDB_2019 0x140b64fa0
void ModManager::FinishInitModManager()
{
    DAT_145a67a2c = 0;
    DAT_145a67a00 = new DownloadedTextureData[125];
    InitModsStagingFolders();
    DAT_145a67a40.pObjectInterface->pMovieRoot->FUN_1420ff480(&DAT_145a67ac0, 0, 0, 0);
    DAT_145a67a40.pObjectInterface->pMovieRoot->FUN_1420ff480(&DAT_145a67ae0, 0, 0, 0);
    PopulateLibraryPluginList();
    DAT_145a67a16 = false;
    DAT_145a67a17 = true;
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
        ShowSpinnerText("$Waiting for data...");
        DAT_145a67a2c |= 2;
    } else {
        DAT_145a67a17 = false;
        DoStandardLogin(false);
    }
    Scaleform::GFx::Value freeSpace(BSGameDataSystemUtility::QInstance().freeSpace * 1024.0);
    DAT_145a67a40.Invoke("SetLibraryFreeSpace", 0, &freeSpace, 1);
}
}   // namespace f4m_140b64fa0
#pragma pop_macro("SF_INLINE")
