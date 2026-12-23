// src/f4staging/f4blk_140b50000_1_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"

// @f4 0x140b51f70
namespace f4m_140b51f70 {
namespace Scaleform {
namespace GFx {
class Value;
class Movie {
public:
    void CreateArray(Value* pvalue);
};
class Value {
public:
    enum ValueTypeControl {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };
    enum ValueType {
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
        VT_DisplayObject = 0x0A,
        VT_Closure = 0x0B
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
    class ObjectInterface {
    public:
        void* vftable;
        Movie* pMovieRoot;

        void ObjectRelease(Value* pval, void* pdata);
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
        uint32_t GetArraySize(void* pdata) const;
        bool GetElement(void* pdata, uint32_t idx, Value* pval) const;
        bool PushBack(void* pdata, const Value& value);
        bool RemoveElements(void* pdata, uint32_t idx, int32_t count);
    };

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux) {}
    // Q14: returns a copy of a temporary value: the login argument is built as a temporary and copied, as in the original
    static Value Make(const Value& v) { return v; }

    ~Value() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }

    const Value& operator=(const Value& src);

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsObject() const { return GetType() == VT_Object || GetType() == VT_Array || GetType() == VT_DisplayObject || GetType() == VT_Closure; }

    bool GetBool() const { return mValue.BValue; }
    int32_t GetInt() const { return mValue.IValue; }
    uint32_t GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* pval) const {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& val) {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* presult = 0, const Value* pargs = 0, size_t nargs = 0) {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }
    uint32_t GetArraySize() const {
        return pObjectInterface->GetArraySize(mValue.pData);
    }
    bool GetElement(uint32_t idx, Value* pval) const {
        return pObjectInterface->GetElement(mValue.pData, idx, pval);
    }
    bool PushBack(const Value& val) {
        return pObjectInterface->PushBack(mValue.pData, val);
    }
    bool RemoveElements(uint32_t idx, int32_t count = -1) {
        return pObjectInterface->RemoveElements(mValue.pData, idx, count);
    }
};
}
}

void FUN_1420ff480(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value* pvalue, const char* className, const Scaleform::GFx::Value* pargs, unsigned nargs);

class DynamicMemoryManagementPol {};
class FixedLengthMemoryManagementPol {};

template <class T, int Size, class Policy>
class BSStringT;



template <>
class BSStringT<char, -1, DynamicMemoryManagementPol> {
public:
    char* pData;
    uint16_t sLen;
    uint16_t sMaxLen;

    BSStringT() : pData(0), sLen(0), sMaxLen(0) {}
    BSStringT(const char* apString) : pData(0), sLen(0), sMaxLen(0) {
        Set(apString, 0);
    }
    ~BSStringT() {
        char* p = pData;
        if (p) {
            MemoryManager::Instance().Deallocate(p, false);
            pData = 0;
        }
    }
    bool Set(const char* apString, size_t auiSize = 0);
    // Q14: template member body visible in this unit (matches BSString.h); lets the compiler prove `this` does not escape
    int SPrintF(const char* apFormat, ...) {
        va_list args;
        va_start(args, apFormat);
        char buf[4096];
        int len = _vsnprintf_s(buf, sizeof(buf), _TRUNCATE, apFormat, args);
        va_end(args);
        if (len > 0) {
            if (pData && sMaxLen <= len) {
                MemoryManager::Instance().Deallocate(pData, false);
                pData = 0;
            }
            if (!pData) {
                pData = static_cast<char*>(MemoryManager::Instance().Allocate(len + 1, 0, false));
                sMaxLen = static_cast<uint16_t>(len + 1);
            }
            memcpy(pData, buf, len + 1);
            sLen = static_cast<uint16_t>(len);
        }
        return len;
    }
    const char* c_str() const { return pData ? pData : ""; }
    bool operator==(const char* apStr) const {
        const char* lhs = c_str();
        if (apStr) {
            if (_stricmp(lhs, apStr) == 0) return true;
            return false;
        }
        if (!pData) return true;
        return false;
    }
};

template <>
class BSStringT<char, 260, FixedLengthMemoryManagementPol> {
public:
    char buffer[260];
    char* pData;
    uint16_t sLen;
    uint16_t sMaxLen;

    BSStringT() : pData(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() { pData = 0; }
    int SPrintF(const char* apFormat, ...);
    const char* c_str() const { return pData ? pData : ""; }
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
typedef BSStringT<char, 260, FixedLengthMemoryManagementPol> BSString260;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& aVal);
    T& operator[](uint32_t aIdx) { return static_cast<T*>(data)[aIdx]; }
    const T& operator[](uint32_t aIdx) const { return static_cast<const T*>(data)[aIdx]; }
};


template <class T>
class BSScrapArray {
public:
    void* pHeap;
    BSTArrayHeapAllocator kAllocator;
    BSTArrayBase kBase;

    ~BSScrapArray();
    struct iterator {
        T* ptr;
        iterator(T* p) : ptr(p) {}
        iterator(const iterator& o) : ptr(o.ptr) {}
        T& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& o) const { return ptr != o.ptr; }
    };
    iterator begin() { return iterator(kBase.size == 0 ? 0 : static_cast<T*>(kAllocator.data)); }
    iterator end() { return iterator(kBase.size == 0 ? 0 : static_cast<T*>(kAllocator.data) + kBase.size); }
};


class BSSystemFileStorage {
public:
    uint32_t uiFlags;
    uint64_t uiPos;
    bool bSwapped;
    struct {
        uint32_t uiFlags;
        void* hFile;
    } kFile;
    bool bRead;
    bool bWrite;
    bool bValid;

    BSSystemFileStorage(const char* apFilename, uint32_t auiMode, uint32_t auiShare);
    virtual ~BSSystemFileStorage();
    bool IsGood() const;
};

class BSSystemUtility {
public:
    static BSSystemUtility& QInstance();
    virtual ~BSSystemUtility();
    virtual void GetAuthID(const char** appAuthID, const char** appSize);
};

class BSGameDataSystemUtility {
public:
    static BSGameDataSystemUtility& QInstance();
    char pad[0x44c];
    char cDataDir[1];
};

class TESFile {
public:
    bool GetChecked() const;
};

class TESDataHandler {
public:
    TESFile* GetListFile(const char* apName);
};
extern TESDataHandler* DAT_1458cf080;

namespace UIUtils {
void CreateManagedString(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value* apValue, const char* apString);
}

void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);

namespace BSPlatform {
enum BNetResult {
    BNET_OK = 0
};

class BSCreation {
public:
    bool bOwned;
    bool bPurchased;
    bool bBundled;
    BSString strTitle;
    BSString strDescription;
    BSString strAuthor;
    BSString strSummary;
    BSString strDisplayName;
    uint64_t uiTimestamp;
    BSTArray<BSString, BSTArrayHeapAllocator> kGallery;
    uint32_t uiCategory;
    BSTArray<BSString, BSTArrayHeapAllocator> kDownloads;
    BSString strContentID;
    uint64_t uiFileSize;
    BSString strThumbnail;
    uint16_t usSettings;
    BSString strPlatform;
    uint64_t uiRequestID;
    int32_t iVersion;
    uint64_t uiDownloadSize;
    bool bAvailable;
    uint32_t uiState;
    uint64_t uiInstalledSize;
    uint64_t uiUpdatedAt;

    BSCreation();
    BSCreation(const BSCreation& arOther);
    ~BSCreation();
    BSCreation& operator=(const BSCreation& arOther);
    const char* GetDetailedImageURL(uint32_t auiIndex) const;
    uint64_t GetDetailedImageSize(uint32_t auiIndex) const;
    bool IsDownloadable() const;
};

class BSSearchParams {
public:
    uint32_t uiPage;
    uint32_t uiPageSize;
    uint32_t uiCategory;
    BSString strFilter;
    BSString strSort;
    BSTArray<BSString, BSTArrayHeapAllocator> kTags;

    BSSearchParams() : uiPage(1), uiPageSize(500), uiCategory(0) {
        FUN_141b10fd0(&kTags);
        FUN_141b10d00(&kTags);
    }
    ~BSSearchParams();
};

class BSBethesdaPlatform {
public:
    bool IsLoggedIn(bool abCheck) const;
    BNetResult GetCreation(const char* apContentID, BSCreation& arOut);
    uint64_t GetCreationAsync(const char* apContentID, std::function<void(BNetResult, uint64_t, const BSCreation&)> aCallback);
    uint64_t GetWalletBalanceAsync(std::function<void(BNetResult, uint64_t, int32_t)> aCallback);
    uint64_t GetPurchasedCreationsListAsync(const BSSearchParams& arParams, std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> aCallback);
    uint64_t GetBundleChildCreationsAsync(const char* apContentID, std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> aCallback);
};
}

const char* FUN_142576d70(BSPlatform::BNetResult aResult);
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;

namespace CreationClubPluginUtility {
void GetPluginFilesFromManifest(const BSSystemFileStorage& arFile, BSScrapArray<BSFixedString>& arOut);
}

namespace CreationClub {
enum ASYNC_REQUEST_TYPE : uint32_t {
    ASYNC_REQ_NONE = 0,
    ASYNC_REQ_MAX = 0xFFFFFFFFU
};

struct AsyncModRequest {
    virtual ~AsyncModRequest();
    uint64_t _ID;
    ASYNC_REQUEST_TYPE _Type;
    BSPlatform::BNetResult _Result;
    const char* _AffectedContentID;

    AsyncModRequest(uint64_t aID, ASYNC_REQUEST_TYPE aType)
        : _ID(aID), _Type(aType), _Result(BSPlatform::BNetResult(325)), _AffectedContentID(0) {}
};

struct GetCreationRequest : public AsyncModRequest {
    BSString _Name;
    BSPlatform::BSCreation _Creation;
    int32_t _LocalVersion;
    virtual ~GetCreationRequest();
    GetCreationRequest(uint64_t aID) : AsyncModRequest(aID, ASYNC_REQUEST_TYPE(11)) {}
};

struct GetIntRequest : public AsyncModRequest {
    int32_t _Value;
    virtual ~GetIntRequest();
    GetIntRequest(uint64_t aID) : AsyncModRequest(aID, ASYNC_REQUEST_TYPE(8)) {}
};

struct CategorySearchRequest : public AsyncModRequest {
    BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> _Creations;
    uint32_t _Category;
    CategorySearchRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, const char* apContentID);
};

struct BundleChildrenRequest : public AsyncModRequest {
    BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> _Children;
    BSPlatform::BSCreation _Bundle;
    BundleChildrenRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, const char* apContentID);
};

struct DownloadImageRequest : public AsyncModRequest {
    BSString _ImageName;
    uint32_t _Unknown1;
    uint32_t _Unknown2;
    uint32_t _Unknown3;
    uint32_t _ImageState;
};

struct EulaRequest : public AsyncModRequest {
    uint32_t _EulaID;
};

struct StringRequest : public AsyncModRequest {
    BSString _Str;
};

struct PurchaseRequest : public AsyncModRequest {
    uint64_t _Req;
    uint64_t _Entry;
    BSPlatform::BSCreation _Creation;
};

struct NewAccountRequest : public AsyncModRequest {
    Scaleform::GFx::Value _Value;
};

void BnetInt32CallbackFn(BSPlatform::BNetResult, uint64_t, int32_t);
void BnetCreationCallbackFn(BSPlatform::BNetResult, uint64_t, const BSPlatform::BSCreation&);
void BnetCreationListCallbackFn(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>&);

void LinkAccount();
void onLoginSuccess();
void PopulateEULA(bool abFlag);
void PopulateEmail(const char* apEmail);
void DoLinkedLogin();
void EnterEulaScreen();
void UpdateCreationCredits(int32_t aiCredits);
void AddDataEntries(BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>& arCreations, Scaleform::GFx::Value& arEntries);
void AddCreationInfoToMap(const BSPlatform::BSCreation& arCreation);
void AddAsyncRequest_NoCreate(AsyncModRequest* apRequest);
// Q14: mirrors CreationClub::AddAsyncRequest in CreationClubMenu.cpp so GetCreationRequest inlines naturally
static AsyncModRequest* AddAsyncRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, const char* apContentID = 0) {
    AsyncModRequest* req = 0;
    if (aType == 11) {
        req = new GetCreationRequest(aID);
    } else if (aType == 9) {
        req = new CategorySearchRequest(aType, aID, apContentID);
    } else if (aType == 8) {
        req = new GetIntRequest(aID);
    } else if (aType == 13) {
        req = new BundleChildrenRequest(aType, aID, apContentID);
    }
    AddAsyncRequest_NoCreate(req);
    return req;
}

void QueueCreationDownload(Scaleform::GFx::Value& arItem);
void QueueBundleDownload(Scaleform::GFx::Value& arItem);
void LoadThumbnail(Scaleform::GFx::Value& arItem);
void LoadGalleryImage(Scaleform::GFx::Value& arImage, const char* apContentID);
bool AttemptLogin(const char* apUser, const char* apPass, bool abFlag);
void ReturnToLoginAfterFailure(BSPlatform::BNetResult aResult, ASYNC_REQUEST_TYPE aType);

void HandleAsyncRequests(AsyncModRequest* apRequest, Scaleform::GFx::Value& arDataObj, bool& arShouldRemoveRequest, bool& arShouldShowError);
}

extern Scaleform::GFx::Value DAT_145a67600;
extern Scaleform::GFx::Value DAT_145a67620;
extern Scaleform::GFx::Value DAT_145a67640;
extern Scaleform::GFx::Value DAT_145a67660;
extern bool DAT_145a675b0;
extern bool DAT_145a675b1;
extern bool DAT_145a675b2;
extern bool DAT_145a675b3;
extern bool DAT_145a675b4;
extern uint32_t DAT_145a675d4;
extern int32_t DAT_145a675c0;
extern const char* DAT_143808b20;
extern const char* DAT_14377fe90;
extern BSString DAT_145a67818;
extern BSPlatform::BSCreation DAT_145a67710;
extern uint32_t DAT_14377e7e0;
extern int32_t DAT_14377e7e4;
extern const char* DAT_14377e808;
// Q14: 64-byte EULA record; only the id at offset 0 is read here, the rest is unnamed
struct EulaEntry {
    uint32_t uiEulaID;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};
extern BSTArray<EulaEntry, BSTArrayHeapAllocator> DAT_145a676a0;
extern BSTArray<bool, BSTArrayHeapAllocator> DAT_145a676b8;
extern const char* DAT_145a676f0;
extern const char* DAT_145a67700;
extern BSReadWriteLock DAT_145a67888;
extern BSTArray<CreationClub::DownloadImageRequest*, BSTArrayHeapAllocator> DAT_145a67890;
// Q14: unit-local flags of the menu source file (the second is retryImageAfterError in the debug info); internal
// linkage lets the image-state load move above their stores as in the original
static bool DAT_14377e941 = true;
static bool DAT_14377e942 = true;

// src: PC_PDB_2019 0x140b51f70
void CreationClub::HandleAsyncRequests(AsyncModRequest* apRequest, Scaleform::GFx::Value& arDataObj, bool& arShouldRemoveRequest, bool& arShouldShowError) {
    switch (apRequest->_Type) {
    case 1:
    case 3:
        if (apRequest->_Result == 0) {
            if (!DAT_145a675b0 && DAT_145a675b2) {
                LinkAccount();
            }
            onLoginSuccess();
        } else if (apRequest->_Result == 110) {
            DAT_145a675b4 = true;
            DAT_145a675b3 = false;
            PopulateEULA(false);
            arShouldShowError = false;
        }
        break;
    case 2:
        if (apRequest->_Result == 0) {
            DAT_145a675b0 = true;
            onLoginSuccess();
        } else if (apRequest->_Result == 110) {
            DAT_145a675b3 = false;
            DAT_145a675b4 = false;
            PopulateEULA(false);
            arShouldShowError = false;
        } else if (apRequest->_Result == 107 || apRequest->_Result == 108) {
            DAT_145a675b3 = true;
            DAT_145a675b0 = false;
            PopulateEmail(DAT_143808b20);
            arShouldShowError = false;
        }
        break;
    case 4:
        if (apRequest->_Result == 0) {
            DAT_145a675b0 = true;
            if (DAT_145a675b1) {
                PopulateEULA(false);
            } else if (DAT_145a675b3) {
                DoLinkedLogin();
            }
        } else if ((apRequest->_Result == 107 || apRequest->_Result == 108) && DAT_145a679f0->IsLoggedIn(true)) {
            arShouldShowError = false;
            onLoginSuccess();
        }
        break;
    case 5:
        if (apRequest->_Result == 0) {
            PopulateEULA(true);
        }
        break;
    case 6:
        if (apRequest->_Result == 0) {
            LinkAccount();
        } else if (apRequest->_Result == 120) {
            DAT_145a675b3 = false;
            arShouldShowError = false;
            DAT_145a67620.Invoke("HideSpinner");
            Scaleform::GFx::Value arg = Scaleform::GFx::Value::Make(DAT_14377fe90);
            DAT_145a67620.Invoke("ShowLoginScreen", 0, &arg, 1);
        } else if (apRequest->_Result == 110) {
            DAT_145a675b1 = true;
            arShouldShowError = false;
            LinkAccount();
            EnterEulaScreen();
        } else {
            DAT_145a67620.Invoke("HideSpinner");
            Scaleform::GFx::Value args[2];
            args[0] = static_cast<NewAccountRequest*>(apRequest)->_Value;
            args[1] = Scaleform::GFx::Value(FUN_142576d70(apRequest->_Result));
            DAT_145a67620.Invoke("ShowNewAccountPage", 0, args, 2);
        }
        break;
    case 7:
        DAT_145a675d4 |= 2;
        break;
    case 8:
        UpdateCreationCredits(static_cast<GetIntRequest*>(apRequest)->_Value);
        break;
    case 20: {
        UpdateCreationCredits(static_cast<GetIntRequest*>(apRequest)->_Value);
        Scaleform::GFx::Value credits(DAT_145a675c0);
        DAT_145a67600.Invoke("OnExitCreditScreen", 0, &credits, 1);
        break;
    }
    case 9:
        if (apRequest->_Result == 0) {
            CategorySearchRequest* req = static_cast<CategorySearchRequest*>(apRequest);
            BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>& creations = req->_Creations;
            uint32_t category = req->_Category;
            Scaleform::GFx::Value categoryObj, entryArray, tempCategory, isLoadedVal;
            for (uint32_t i = 0; i < DAT_145a67640.GetArraySize(); ++i) {
                Scaleform::GFx::Value categoryVal;
                DAT_145a67640.GetElement(i, &categoryObj);
                categoryObj.GetMember("category", &categoryVal);
                if (static_cast<uint32_t>(categoryVal.GetInt()) == category) {
                    break;
                }
            }
            categoryObj.GetMember("loaded", &isLoadedVal);
            categoryObj.GetMember("entries", &entryArray);
            bool notify = entryArray.GetArraySize() != 0 || (isLoadedVal.GetType() == Scaleform::GFx::Value::VT_Boolean && isLoadedVal.GetBool());
            entryArray.RemoveElements(0, -1);
            AddDataEntries(creations, entryArray);
            categoryObj.SetMember("loaded", Scaleform::GFx::Value(true));
            if (notify) {
                Scaleform::GFx::Value arg(static_cast<double>(req->_Category));
                DAT_145a67600.Invoke("onDataCategoryUpdate", 0, &arg, 1);
            }
        }
        break;
    case 10:
        if (apRequest->_Result == 0) {
            GetCreationRequest* req = static_cast<GetCreationRequest*>(apRequest);
            uint64_t id = DAT_145a679f0->GetCreationAsync(req->_Name.c_str(), &BnetCreationCallbackFn);
            if (id != ~uint64_t(0)) {
                GetCreationRequest* newReq = static_cast<GetCreationRequest*>(AddAsyncRequest(ASYNC_REQUEST_TYPE(11), id, 0));
                if (newReq) {
                    newReq->_Name.Set(DAT_145a67818.c_str(), 0);
                }
            }
            BSPlatform::BSSearchParams params;
            params.uiCategory = DAT_14377e7e0;
            params.uiPageSize = DAT_14377e7e4 > 0 ? DAT_14377e7e4 : 1;
            id = DAT_145a679f0->GetPurchasedCreationsListAsync(params, &BnetCreationListCallbackFn);
            if (id != ~uint64_t(0)) {
                CategorySearchRequest* listReq = static_cast<CategorySearchRequest*>(AddAsyncRequest(ASYNC_REQUEST_TYPE(9), id, 0));
                if (listReq) {
                    listReq->_Category = 2;
                }
            }
            id = DAT_145a679f0->GetWalletBalanceAsync(&BnetInt32CallbackFn);
            if (id != ~uint64_t(0)) {
                AddAsyncRequest(ASYNC_REQUEST_TYPE(8), id, 0);
            }
            Scaleform::GFx::Value CurrModObj;
            DAT_145a67660.GetMember(req->_Name.c_str(), &CurrModObj);
            if (!req->_Creation.bBundled) {
                QueueCreationDownload(CurrModObj);
            } else {
                QueueBundleDownload(CurrModObj);
            }
        } else if (apRequest->_Result == 321) {
            arShouldShowError = false;
            DAT_145a67600.Invoke("OnModPurchase");
        }
        break;
    case 11:
        if (apRequest->_Result == 0) {
            PurchaseRequest* req = static_cast<PurchaseRequest*>(apRequest);
            req->_Creation.bPurchased = true;
            AddCreationInfoToMap(req->_Creation);
            DAT_145a67600.Invoke("OnModPurchase");
        } else {
            BSString pBnetResultString(FUN_142576d70(apRequest->_Result));
            DAT_145a67600.Invoke("OnModPurchase");
        }
        break;
    case 12:
        if (apRequest->_Result == 0) {
            GetCreationRequest* req = static_cast<GetCreationRequest*>(apRequest);
            BSPlatform::BSCreation creation(req->_Creation);
            AddCreationInfoToMap(creation);
            if (DAT_145a67818 == creation.strContentID.c_str()) {
                DAT_145a67710 = creation;
            }
            Scaleform::GFx::Value newModObj, newValue, newArray, contentId;
            if (DAT_145a67660.GetMember(creation.strContentID.c_str(), &newModObj)) {
                newModObj.GetMember("contentId", &contentId);
                UIUtils::CreateManagedString(*DAT_145a67600.pObjectInterface->pMovieRoot, &newValue, creation.strDescription.c_str());
                newModObj.SetMember("description", newValue);
                DAT_145a67600.pObjectInterface->pMovieRoot->CreateArray(&newArray);
                newModObj.SetMember("gallery", newArray);
                for (uint32_t i = 0; i < creation.kGallery.size; ++i) {
                    Scaleform::GFx::Value arrayChild;
                    BSString strdetailImageName;
                    FUN_1420ff480(DAT_145a67600.pObjectInterface->pMovieRoot, &arrayChild, 0, 0, 0);
                    newArray.PushBack(arrayChild);
                    strdetailImageName.SPrintF("%s_%u", req->_Name.c_str(), i);
                    UIUtils::CreateManagedString(*DAT_145a67600.pObjectInterface->pMovieRoot, &newValue, strdetailImageName.c_str());
                    arrayChild.SetMember("imageLoadState", Scaleform::GFx::Value(0.0));
                    arrayChild.SetMember("imageTextureName", newValue);
                    arrayChild.SetMember("imageURL", Scaleform::GFx::Value(creation.GetDetailedImageURL(i)));
                    arrayChild.SetMember("imageSize", Scaleform::GFx::Value(static_cast<double>(creation.GetDetailedImageSize(i))));
                    LoadGalleryImage(arrayChild, contentId.GetString());
                }
            }
            if (creation.bBundled) {
                uint64_t requestId = DAT_145a679f0->GetBundleChildCreationsAsync(creation.strThumbnail.c_str(), &BnetCreationListCallbackFn);
                if (requestId != ~uint64_t(0)) {
                    BundleChildrenRequest* bundleReq = static_cast<BundleChildrenRequest*>(AddAsyncRequest(ASYNC_REQUEST_TYPE(13), requestId, 0));
                    if (bundleReq) {
                        bundleReq->_Bundle = creation;
                    }
                }
            } else {
                DAT_145a67600.SetMember("HaveCreationDetails", Scaleform::GFx::Value(true));
            }
            DAT_145a67600.Invoke("onDataObjectChange", 0, &arDataObj, 1);
        }
        break;
    case 13:
        if (apRequest->_Result == 0) {
            BundleChildrenRequest* req = static_cast<BundleChildrenRequest*>(apRequest);
            Scaleform::GFx::Value arrayChild, bundleObj, newArray, tempVal;
            DAT_145a67660.GetMember(req->_Bundle.strContentID.c_str(), &bundleObj);
            DAT_145a67600.pObjectInterface->pMovieRoot->CreateArray(&newArray);
            bundleObj.SetMember("bundleIDs", newArray);
            bundleObj.SetMember("numBundleDownloads", Scaleform::GFx::Value(req->_Children.size));
            bool bcOwned = true, bcDownloaded = true, bcInstalled = true;
            for (uint32_t i = 0; i < req->_Children.size; ++i) {
                newArray.PushBack(Scaleform::GFx::Value(req->_Children[i].strContentID.c_str()));
                if (DAT_145a67660.GetMember(req->_Children[i].strContentID.c_str(), &arrayChild)) {
                    if (!arrayChild.GetMember("owned", &tempVal) || !tempVal.GetBool()) bcOwned = false;
                    if (!arrayChild.GetMember("downloaded", &tempVal) || !tempVal.GetBool()) bcDownloaded = false;
                    if (!arrayChild.GetMember("installed", &tempVal) || !tempVal.GetBool()) bcInstalled = false;
                } else {
                    bcOwned = false;
                    bcDownloaded = false;
                    BSPlatform::BSCreation bundleCreation;
                    DAT_145a679f0->GetCreation(req->_Children[i].strContentID.c_str(), bundleCreation);
                    AddCreationInfoToMap(bundleCreation);
                }
            }
            if (bcOwned) bundleObj.SetMember("owned", Scaleform::GFx::Value(true));
            if (bcDownloaded) bundleObj.SetMember("downloaded", Scaleform::GFx::Value(true));
            if (bcInstalled) bundleObj.SetMember("installed", Scaleform::GFx::Value(true));
            DAT_145a67600.SetMember("HaveCreationDetails", Scaleform::GFx::Value(true));
            DAT_145a67600.Invoke("onDataObjectChange", 0, &arDataObj, 1);
        }
        break;
    case 14:
        if (apRequest->_Result == 0) {
            DAT_14377e941 = true;
            {
                DownloadImageRequest* pdlReq = static_cast<DownloadImageRequest*>(apRequest);
                if (static_cast<DownloadImageRequest*>(apRequest)->_ImageState == 0) {
                    DAT_145a67888.LockForWrite();
                    int32_t found = -1;
                    uint32_t count = DAT_145a67890.size;
                    uint32_t i = 0;
                    if (count > 0) {
                        DownloadImageRequest** p = static_cast<DownloadImageRequest**>(DAT_145a67890.data);
                        do {
                            if (found != -1) break;
                            if (*p == apRequest) found = i;
                            ++i;
                            ++p;
                        } while (i < count);
                    }
                    if (found == -1) DAT_145a67890.Add(pdlReq);
                    static_cast<DownloadImageRequest*>(apRequest)->_ImageState = 1;
                    arShouldRemoveRequest = false;
                    DAT_145a67888.UnlockWrite();
                    break;
                }
            }
            if (static_cast<DownloadImageRequest*>(apRequest)->_ImageState == 2 || static_cast<DownloadImageRequest*>(apRequest)->_ImageState == 3) {
                arDataObj.SetMember("imageLoadState", Scaleform::GFx::Value(static_cast<double>(static_cast<DownloadImageRequest*>(apRequest)->_ImageState == 2 ? 2U : 0U)));
                DAT_145a67600.Invoke("onDataObjectChange", 0, &arDataObj, 1);
            }
        } else if (apRequest->_Result == 4 || apRequest->_Result == 279) {
            if (DAT_14377e941) {
                DAT_14377e941 = false;
                LoadThumbnail(arDataObj);
                DAT_145a67600.Invoke("onDataObjectChange", 0, &arDataObj, 1);
            }
            arShouldShowError = false;
        }
        break;
    case 15:
        if (apRequest->_Result == 0) {
            DAT_14377e942 = true;
            {
                DownloadImageRequest* pdlReq = static_cast<DownloadImageRequest*>(apRequest);
                if (static_cast<DownloadImageRequest*>(apRequest)->_ImageState == 0) {
                    DAT_145a67888.LockForWrite();
                    int32_t found = -1;
                    uint32_t count = DAT_145a67890.size;
                    uint32_t i = 0;
                    if (count > 0) {
                        DownloadImageRequest** p = static_cast<DownloadImageRequest**>(DAT_145a67890.data);
                        do {
                            if (found != -1) break;
                            if (*p == apRequest) found = i;
                            ++i;
                            ++p;
                        } while (i < count);
                    }
                    if (found == -1) DAT_145a67890.Add(pdlReq);
                    static_cast<DownloadImageRequest*>(apRequest)->_ImageState = 1;
                    arShouldRemoveRequest = false;
                    DAT_145a67888.UnlockWrite();
                    break;
                }
            }
            if (static_cast<DownloadImageRequest*>(apRequest)->_ImageState == 2 || static_cast<DownloadImageRequest*>(apRequest)->_ImageState == 3) {
                Scaleform::GFx::Value detailImagesArray, detailImagesData;
                // Q14: flag set before the gallery lookup (decides the saved-register seats)
                bool ready = true;
                arDataObj.GetMember("gallery", &detailImagesArray);
                uint32_t count = detailImagesArray.GetArraySize();
                for (uint32_t i = 0; i < count; ++i) {
                    Scaleform::GFx::Value tempVal;
                    detailImagesArray.GetElement(i, &detailImagesData);
                    detailImagesData.GetMember("imageTextureName", &tempVal);
                    if (!_stricmp(tempVal.GetString(), static_cast<DownloadImageRequest*>(apRequest)->_ImageName.c_str())) {
                        detailImagesData.SetMember("imageLoadState", Scaleform::GFx::Value(static_cast<double>(static_cast<DownloadImageRequest*>(apRequest)->_ImageState == 2 ? 2U : 0U)));
                    }
                    if (detailImagesData.GetMember("imageLoadState", &tempVal) && tempVal.GetNumber() != 2.0) {
                        ready = false;
                    } else if (ready) {
                        DAT_145a67600.Invoke("onDataObjectChange", 0, &arDataObj, 1);
                    }
                }
            }
        } else if (apRequest->_Result == 4 || apRequest->_Result == 279) {
            arShouldShowError = false;
            if (DAT_14377e942) {
                DAT_14377e942 = false;
                DownloadImageRequest* pdlReq2 = static_cast<DownloadImageRequest*>(apRequest);
                Scaleform::GFx::Value detailImagesArray, detailImagesData;
                arDataObj.GetMember("detailedImages", &detailImagesArray);
                if (detailImagesArray.IsArray()) {
                    uint32_t count = detailImagesArray.GetArraySize();
                    for (uint32_t i = 0; i < count; ++i) {
                        Scaleform::GFx::Value tempVal;
                        detailImagesArray.GetElement(i, &detailImagesData);
                        detailImagesData.GetMember("imageTextureName", &tempVal);
                        if (!_stricmp(tempVal.GetString(), pdlReq2->_ImageName.c_str())) {
                            LoadGalleryImage(detailImagesData, apRequest->_AffectedContentID);
                        }
                    }
                }
                DAT_145a67600.Invoke("onDataObjectChange", 0, &arDataObj, 1);
            }
        }
        break;
    case 16:
        if (apRequest->_Result == 0) {
            EulaRequest* req = static_cast<EulaRequest*>(apRequest);
            bool allAccepted = true;
            for (uint32_t i = 0; i < DAT_145a676a0.size; ++i) {
                if (req->_EulaID == DAT_145a676a0[i].uiEulaID) {
                    DAT_145a676b8[i] = true;
                }
            }
            if (DAT_145a676b8.size > 0) {
                uint32_t i = 0;
                do {
                    if (!allAccepted) break;
                    allAccepted = static_cast<bool*>(DAT_145a676b8.data)[i];
                    ++i;
                } while (i < DAT_145a676b8.size);
            }
            if (allAccepted) {
                const char* strAuthID;
                const char* AuthIDSize;
                BSSystemUtility::QInstance().GetAuthID(&strAuthID, &AuthIDSize);
                if (!strAuthID || !*strAuthID) {
                    onLoginSuccess();
                } else if (!DAT_145a675b4) {
                    DoLinkedLogin();
                } else {
                    AttemptLogin(DAT_145a676f0 ? DAT_145a676f0 : "", DAT_145a67700 ? DAT_145a67700 : "", false);
                }
            }
        } else {
            ReturnToLoginAfterFailure(apRequest->_Result, ASYNC_REQUEST_TYPE(16));
        }
        break;
    case 17:
        if (apRequest->_Result == 0) {
            PopulateEmail(static_cast<StringRequest*>(apRequest)->_Str.c_str());
        } else if (apRequest->_Result == 108) {
            arShouldShowError = false;
            PopulateEmail("");
        }
        break;
    case 18:
        break;
    case 19: {
        Scaleform::GFx::Value tempCategory;
        DAT_145a67640.GetElement(1, &tempCategory);
        tempCategory.SetMember("loaded", Scaleform::GFx::Value(true));
        if (apRequest->_Result == 0) {
            GetCreationRequest* req = static_cast<GetCreationRequest*>(apRequest);
            BSPlatform::BSCreation rCreation(req->_Creation);
            AddCreationInfoToMap(rCreation);
            Scaleform::GFx::Value newModObj;
            DAT_145a67660.GetMember(rCreation.strContentID.c_str(), &newModObj);
            newModObj.SetMember("localVersion", Scaleform::GFx::Value(req->_LocalVersion));
            if (newModObj.IsObject() && rCreation.iVersion != req->_LocalVersion) {
                newModObj.SetMember("needsUpdate", Scaleform::GFx::Value(true));
                Scaleform::GFx::Value entryArray;
                tempCategory.GetMember("entries", &entryArray);
                if (rCreation.IsDownloadable()) {
                    entryArray.PushBack(newModObj);
                }
                BSString260 strmanifestFilename;
                const char* pID = rCreation.strContentID.c_str();
                const char* pDir = DAT_14377e808;
                const char* dataDir = BSGameDataSystemUtility::QInstance().cDataDir;
                strmanifestFilename.SPrintF("%s%s/%s-%d.manifest", dataDir, pDir, pID, req->_LocalVersion);
                BSSystemFileStorage manifestFile(strmanifestFilename.c_str(), 0, 0);
                if (manifestFile.IsGood()) {
                    newModObj.SetMember("downloaded", Scaleform::GFx::Value(true));
                    BSScrapArray<BSFixedString> pluginFiles;
                    pluginFiles.pHeap = 0;
                    pluginFiles.kAllocator.data = 0;
                    pluginFiles.kAllocator.capacity = 0;
                    FUN_141b10d00(&pluginFiles.kBase);
                    CreationClubPluginUtility::GetPluginFilesFromManifest(manifestFile, pluginFiles);
                    for (BSFixedString& pluginFile : pluginFiles) {
                        TESFile* plugin = DAT_1458cf080->GetListFile(pluginFile.QString());
                        if (plugin && plugin->GetChecked()) {
                            newModObj.SetMember("installed", Scaleform::GFx::Value(true));
                        }
                    }
                }
            }
            if (newModObj.IsObject()) {
                Scaleform::GFx::Value descVal;
                UIUtils::CreateManagedString(*DAT_145a67600.pObjectInterface->pMovieRoot, &descVal, rCreation.strDescription.c_str());
                newModObj.SetMember("description", descVal);
            }
        } else if (apRequest->_Result == 182 || apRequest->_Result == 179) {
            arShouldShowError = false;
        }
        break;
    }
    }
}
}   // namespace f4m_140b51f70
