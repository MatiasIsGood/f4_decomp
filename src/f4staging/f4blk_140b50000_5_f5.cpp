// src/f4staging/f4blk_140b50000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <math.h>
#include <string.h>

// @f4 0x140b559b0
namespace f4m_140b559b0 {
extern const void* const DAT_142c4a948[];
extern const void* const DAT_142c496c8[];

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct iterator {
        T* value;
        iterator(T* p) : value(p) {}
        T& operator*() const { return *value; }
        bool operator!=(const iterator& other) const { return value != other.value; }
        iterator& operator++() {
            ++value;
            return *this;
        }
    };
    bool empty() const { return size == 0; }
    T* entries() const { return static_cast<T*>(data); }
    T& operator[](uint32_t index) const { return entries()[index]; }
    iterator begin() const { return empty() ? 0 : entries(); }
    iterator end() const { return empty() ? 0 : entries() + size; }
    void Remove(uint32_t index) {
        if (size == 1) {
            if (data) size = 0;
        } else {
            MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
    T* erase(T* it) {
        uint32_t index = static_cast<uint32_t>(it - entries());
        Remove(index);
        if (!size) return 0;
        return entries() + index;
    }
    void Add(const T& item) {
        struct Functor {
            const void* const* vtable;
            BSTArrayHeapAllocator* allocator;
        };
        Functor functor = {DAT_142c4a948, this};
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            T* slot = entries() + index;
            if (slot) *slot = item;
        }
    }
    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

namespace Scaleform {
namespace GFx {
class Value;

class ObjectInterface {
public:
    virtual ~ObjectInterface();
};

bool FUN_1420a8060(ObjectInterface* self, void* data, const char* name, Value* value, bool isDisplayObject);
bool FUN_1420d05e0(ObjectInterface* self, void* data, const char* name, const Value& value, bool isDisplayObject);
void FUN_1420b9c80(ObjectInterface* self, Value* value, void* data);
bool FUN_1420b1d20(ObjectInterface* self, void* data, Value* result, const char* name, const Value* args, size_t numArgs,
                   bool isDisplayObject);
unsigned int FUN_1420a1e60(ObjectInterface* self, void* data);
bool FUN_1420a5b50(ObjectInterface* self, void* data, unsigned int index, Value* value);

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
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0f
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(int value) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = value; }
    Value(unsigned int value) : pObjectInterface(0), Type(VT_UInt) { mValue.UValue = value; }
    Value(double value) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = value; }
    Value(bool value) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = value; }
    ~Value() {
        if (IsManagedValue()) ReleaseManagedValue();
        Type = VT_Undefined;
    }

    ValueType GetType() const { return static_cast<ValueType>(Type & VTC_TypeMask); }
    bool IsManagedValue() const { return ((static_cast<unsigned int>(Type) >> 6) & 1) != 0; }
    bool IsUndefined() const { return GetType() == VT_Undefined; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsObject() const { return GetType() >= VT_Object && GetType() <= VT_Closure; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }
    void ReleaseManagedValue() {
        FUN_1420b9c80(pObjectInterface, this, mValue.pData);
        pObjectInterface = 0;
    }
    bool GetMember(const char* name, Value* value) const {
        return FUN_1420a8060(pObjectInterface, mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value) {
        return FUN_1420d05e0(pObjectInterface, mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, size_t numArgs) {
        return FUN_1420b1d20(pObjectInterface, mValue.pData, result, name, args, numArgs, IsDisplayObject());
    }
    unsigned int GetArraySize() const { return IsArray() ? FUN_1420a1e60(pObjectInterface, mValue.pData) : 0; }
    bool GetElement(unsigned int index, Value* value) const {
        return FUN_1420a5b50(pObjectInterface, mValue.pData, index, value);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

using Scaleform::GFx::Value;

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
    unsigned int uiWriterThread;
    unsigned int uiLock;
};

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock& lock) : pLock(&lock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { pLock->UnlockWrite(); }
    BSReadWriteLock* pLock;
};

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    BSStringPool::Entry* pData;
};

class BSString {
public:
    const char* c_str() const { return pString ? pString : ""; }
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

class BSFixedLengthString260 {
public:
    BSFixedLengthString260() : pString(0), sLen(0), sMaxLen(0) {}
    const char* c_str() const { return pString ? pString : ""; }
    char cBuffer[260];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
extern int FUN_140046b70(BSFixedLengthString260* self, const char* apFormat, ...);

class BSSystemFileStorage {
public:
    BSSystemFileStorage(const char* apName, unsigned int aAccessMode, unsigned int aOpenMode);
    virtual ~BSSystemFileStorage();
    bool IsGood() const;
    char storageState[24];
    char TheFile[16];
    bool ReadSupported, WriteSupported, FileIsGood;
};
extern int FUN_141b61c30(const BSSystemFileStorage& aSource, const char* apDestinationFolder, const void* apExtensionBlacklist,
                         BSSystemFileStorage* apFileManifest);
extern int FUN_141b474c0(const char* apcPath);

class BSGameDataSystemUtility {
public:
    static BSGameDataSystemUtility& QInstance();
    char systemState[0x44c];
    char cDataPath[260];
};

class TESDataHandler {
public:
    bool SortAndLoadPluginsFromPluginsFile(bool abSortOnly);
};

namespace BSPlatform {
class BSBethesdaPlatform {
public:
    float GetRequestProgress(unsigned __int64 auiRequestId) const;
};
}  // namespace BSPlatform

namespace CreationClub {
struct AsyncModRequest {
    virtual ~AsyncModRequest();
    unsigned __int64 uiRequestId;
    int eType;
    int eResult;
    const char* pContentId;
    BSString strFilePath;
    char requestData[0xc];
    int eImageState;
};
}  // namespace CreationClub
using CreationClub::AsyncModRequest;

extern BSReadWriteLock DAT_145a67880;
extern BSTArray<AsyncModRequest*> DAT_145a67850;
extern BSTArray<AsyncModRequest*> DAT_145a67868;
extern BSTArray<Value*> DAT_145a67838;
extern Value DAT_145a67660;
extern Value DAT_145a67600;
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;
extern TESDataHandler* DAT_1458cf080;
extern const char* DAT_14377e820;
extern bool DAT_145a675b7;
extern int DAT_145a675d0;

extern void FUN_140b51f70(AsyncModRequest* apRequest, Value& arDataObj, bool& arShouldRemoveRequest, bool& arShouldShowError);
extern void FUN_140b4c8e0(int aResult, int aType);
extern void FUN_140b4af20(Value& arModDataObj, BSFixedString& arManifestFile);
extern void FUN_140b50ea0(Value& arModEntry);
extern void FUN_140b51730(const char* astrErrorText, int aErrorType, int aErrorResult);
extern bool FUN_140b510f0(Value& arModEntry);
extern void FUN_140b51ae0();
extern bool FUN_140b55890(int aType);
extern void FUN_140b509d0(Value& arCreation);

template <class T>
inline T Min(T a, T b) {
    return a < b ? a : b;
}
template <class T>
inline T Max(T a, T b) {
    return a > b ? a : b;
}

namespace CreationClub {
void HandleAsyncCallbackResults();
}

// src: PC_PDB_2019 0x140b559b0
void CreationClub::HandleAsyncCallbackResults() {
    BSAutoWriteLock lock(DAT_145a67880);
    for (BSTArray<AsyncModRequest*>::iterator it = DAT_145a67850.begin(); it != DAT_145a67850.end();) {
        AsyncModRequest* request = *it;
        Value dataObj;
        // the handler reports through shouldShowError and shouldRemoveRequest; the loop works on its own copies
        bool showError = true;
        bool removeRequest = false;
        bool shouldShowError = showError;
        bool shouldRemoveRequest;
        if (request) {
            DAT_145a67660.GetMember(request->pContentId, &dataObj);
            if (request->eResult != 0x145 && (!request->pContentId || !dataObj.IsUndefined())) {
                shouldRemoveRequest = true;
                FUN_140b51f70(request, dataObj, shouldRemoveRequest, shouldShowError);
                removeRequest = shouldRemoveRequest;
                showError = shouldShowError;
            }
            if (request->eType == 0x12 && !dataObj.IsUndefined()) {
                if (request->eResult == 0x145) {
                    Value prevProgress;
                    dataObj.GetMember("downloadProgress", &prevProgress);
                    unsigned int progress =
                        static_cast<unsigned int>(floorf(DAT_145a679f0->GetRequestProgress(request->uiRequestId) * 1.0526316f));
                    progress = Min(Max(progress, 0u), 100u);
                    if (!prevProgress.IsUInt() || progress > prevProgress.GetUInt()) {
                        Value owner;
                        if (dataObj.GetMember("bundleDownloadOwnerID", &owner)) {
                            DAT_145a67660.GetMember(owner.GetString(), &owner);
                            owner.SetMember("downloadProgress", Value(progress));
                            owner.SetMember("downloaded", Value(true));
                            owner.SetMember("installed", Value(true));
                        }
                        dataObj.SetMember("downloadProgress", Value(progress));
                    }
                    DAT_145a67600.Invoke("onDataObjectChange", 0, &dataObj, 1);
                } else if (request->eResult == 0) {
                    Value owner;
                    if (dataObj.GetMember("bundleDownloadOwnerID", &owner)) {
                        Value numDownloads;
                        Value totalDownloads;
                        Value undefinedVal;
                        DAT_145a67660.GetMember(owner.GetString(), &owner);
                        owner.GetMember("bundleDownloadsFinished", &numDownloads);
                        owner.SetMember("bundleDownloadsFinished", Value(numDownloads.GetUInt() + 1));
                        owner.GetMember("numBundleDownloads", &totalDownloads);
                        if (numDownloads.GetUInt() + 1 == totalDownloads.GetUInt()) {
                            owner.SetMember("downloadProgress", undefinedVal);
                            dataObj.SetMember("bundleDownloadOwnerID", undefinedVal);
                        } else {
                            owner.SetMember("downloadProgress", Value(0u));
                        }
                    }
                    removeRequest = true;
                    BSFixedString strmanifestName;
                    FUN_140b4af20(dataObj, strmanifestName);
                    int extractResult = 0;
                    {
                        BSSystemFileStorage sourceFile(request->strFilePath.c_str(), 0, 0);
                        BSSystemFileStorage manifestFile(strmanifestName.QString(), 1, 2);
                        if (sourceFile.IsGood() && manifestFile.IsGood()) {
                            const char* dataFolder = DAT_14377e820;
                            BSFixedLengthString260 strExtractPath;
                            FUN_140046b70(&strExtractPath, "%s%s", BSGameDataSystemUtility::QInstance().cDataPath, dataFolder);
                            extractResult = FUN_141b61c30(sourceFile, strExtractPath.c_str(), 0, &manifestFile);
                        }
                    }
                    FUN_141b474c0(request->strFilePath.c_str());
                    if (extractResult != 0) {
                        Value undefinedVal;
                        dataObj.SetMember("downloadProgress", undefinedVal);
                        FUN_140b50ea0(dataObj);
                        DAT_145a67600.Invoke("onDataObjectChange", 0, &dataObj, 1);
                        switch (extractResult) {
                        case 1:
                        case 2:
                            FUN_140b51730("$DetailsPageError_ExtractInvalidMod", 0, 0x145);
                            break;
                        case 3:
                        case 4:
                        case 5:
                            FUN_140b51730("$DetailsPageError_Generic", 0, 0x145);
                            break;
                        case 6:
                            FUN_140b51730("$DetailsPageError_ModTooLarge", 0, 0x145);
                            break;
                        }
                    } else {
                        FUN_140b510f0(dataObj);
                        Value undefinedVal;
                        dataObj.SetMember("downloadProgress", undefinedVal);
                        dataObj.SetMember("update_wasDisabled", undefinedVal);
                        dataObj.SetMember("downloaded", Value(true));
                        dataObj.SetMember("needsUpdate", Value(false));
                        Value version;
                        dataObj.GetMember("version", &version);
                        dataObj.SetMember("localVersion", Value(version.GetInt()));
                        DAT_145a67600.Invoke("onDataObjectChange", 0, &dataObj, 1);
                        FUN_140b51ae0();
                        DAT_1458cf080->SortAndLoadPluginsFromPluginsFile(true);
                        DAT_145a675b7 = true;
                    }
                } else {
                    switch (request->eResult) {
                    case 0xf:
                        break;
                    case 0x10d:
                        FUN_140b51730("$DetailsPageError_ModDeleted", 0, 0x145);
                        break;
                    case 0x114:
                        FUN_140b51730("$DetailsPageError_ModDownloadFail", 0, 0x145);
                        break;
                    default:
                        FUN_140b51730("$DetailsPageError_Generic", 0x12, request->eResult);
                        break;
                    }
                    FUN_141b474c0(request->strFilePath.c_str());
                    FUN_140b50ea0(dataObj);
                    Value tempVal;
                    dataObj.SetMember("downloadProgress", tempVal);
                    DAT_145a67600.Invoke("onDataObjectChange", 0, &dataObj, 1);
                    showError = false;
                    removeRequest = true;
                }
            } else if ((request->eType == 0xe || request->eType == 0xf) && request->eImageState == 4) {
                if (request->eType == 0xe && dataObj.IsObject()) {
                    dataObj.SetMember("imageLoadState", Value(0.0));
                } else if (request->eType == 0xf) {
                    Value detailImagesArray;
                    Value detailImagesData;
                    dataObj.GetMember("detailedImages", &detailImagesArray);
                    unsigned int numImages = detailImagesArray.GetArraySize();
                    for (unsigned int i = 0; i < numImages; ++i) {
                        Value tempVal;
                        detailImagesArray.GetElement(i, &detailImagesData);
                        detailImagesData.GetMember("imageTextureName", &tempVal);
                        if (_stricmp(tempVal.GetString(), request->strFilePath.c_str()) == 0) {
                            detailImagesData.SetMember("imageLoadState", Value(0.0));
                        }
                    }
                }
                showError = false;
                removeRequest = true;
            }
        } else {
            removeRequest = true;
        }
        if (request && showError && request->eResult != 0 && request->eResult != 0x145) {
            FUN_140b4c8e0(request->eResult, request->eType);
            it = DAT_145a67850.end();
        } else if (removeRequest) {
            delete request;
            it = DAT_145a67850.erase(it.value);
        } else {
            ++it;
        }
    }
    if (!FUN_140b55890(0x12) && DAT_145a67838.size > 0) {
        FUN_140b509d0(*DAT_145a67838[0]);
        Value* creation = DAT_145a67838[0];
        if (creation) {
            creation->~Value();
            MemoryManager::Instance().Deallocate(creation, false);
        }
        DAT_145a67838.Remove(0);
    }
    for (BSTArray<AsyncModRequest*>::iterator it = DAT_145a67868.begin(), end = DAT_145a67868.end(); it != end; ++it) {
        DAT_145a67850.Add(*it);
    }
    DAT_145a67868.Clear();
    if (DAT_145a675d0 == 1 && !FUN_140b55890(0x13) && !FUN_140b55890(9)) {
        Value temp;
        DAT_145a67600.Invoke("onInitDataComplete", 0, &temp, 1);
        DAT_145a675d0 = 2;
    }
}
}   // namespace f4m_140b559b0
