// src/f4staging/f4blk_140b60000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include "BSTArray.h"
#include <string.h>
#include "BSScrapArray.h"
#include <new>

// @f4 0x140b6c020
#pragma push_macro("SF_INLINE")
namespace f4m_140b6c020 {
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

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kCreateQuickAccount = 14,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        virtual ~AsyncModRequest();

        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        uint32_t timeout;
        const char* contentId;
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
    extern BSTArray<LegalDocument> DAT_145a67b00;

    // src: PC_PDB_2019 (bound names)
    void ShowSpinnerText(const char* text);
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    void ReturnToLoginAfterFailure(BSPlatform::BNetResult result, ASYNC_REQUEST_TYPE type);

    void CreateQuickAccount(Scaleform::GFx::Value& astrEmailAddress, bool aCoppaChecked, bool aNewsChecked);
}

// Logs out, then asks Bethesda.net for a quick account with the given email and the accepted legal documents; the
// email value is kept for the answer.  src: PC_PDB_2019 0x140b6c020
void ModManager::CreateQuickAccount(Scaleform::GFx::Value& astrEmailAddress, bool aCoppaChecked, bool aNewsChecked)
{
    DAT_145a679f0->Logout();
    ShowSpinnerText("$Creating quick account...");
    BSPlatform::BSBNetAccountInfo info;
    info.email.Set(astrEmailAddress.GetString(), 0);
    info.coppaChecked = aCoppaChecked;
    info.newsChecked = aNewsChecked;
    for (uint32_t i = 0; i < DAT_145a67b00.size; ++i) {
        info.AcceptLegalDocument(DAT_145a67b00[i].id);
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
}   // namespace f4m_140b6c020
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6c6c0
namespace f4m_140b6c6c0 {
namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool GetElement(void* pdata, unsigned int idx, Value* pval) const;
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(0) {}
    Value(bool v) : pObjectInterface(0), Type(2) { mValue.BValue = v; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsDisplayObject() const { return (Type & 0x8F) == 0xA; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    void SetUndefined()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = 0;
    }

    bool GetElement(unsigned int idx, Value* pval) const
    {
        return pObjectInterface->GetElement(mValue.pData, idx, pval);
    }
    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        bool BValue;
    } mValue;
    unsigned __int64 DataAux;
};

}
}

struct FixedLengthMemoryManagementPol;
extern const char DAT_142c4bb83[1];

template <class T, unsigned int N, class Pol>
class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    const T* c_str() const { return pString ? pString : DAT_142c4bb83; }

    T acBuffer[N];
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

int FUN_140046b70(BSStringT<char, 260, FixedLengthMemoryManagementPol>* apString, const char* apFormat, ...);
int FUN_1400431d0(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);

class BSGameDataSystemUtility
{
public:
    static BSGameDataSystemUtility& QInstance();

    char pad[0x44c];
    char acDataPath[0x104];
};

namespace BSSystemFile
{
    enum ErrorCode { kErrorNone = 0 };
}

class BSSystemFile_FUN_141b474c0
{
public:
    static BSSystemFile::ErrorCode FUN_141b474c0(const char* apPath);
};

struct BSSystemDirFindData
{
    uint32_t dwFileAttributes;
    char pad04[0x28];
    char cFileName[260];
    char pad130[0x140 - 0x130];
};

class BSSystemDir
{
public:
    BSSystemDir(const char* apPath) { FUN_141b56a10(apPath); }
    ~BSSystemDir();
    void FUN_141b56a10(const char* apPath);
    BSSystemFile::ErrorCode NextEntry(bool& abIsComplete);

    char pad000[0x110];
    BSSystemDirFindData kFindData;
    char pad250[0x254 - 0x250];
    BSSystemFile::ErrorCode eLastError;
    char pad258[0x260 - 0x258];
};

enum BSContainer_ForEachResult
{
    kStop = 0,
    kContinue = 1
};

template <class F>
__forceinline void ForEachFileInDir(const char* apPath, F&& arFunctor)
{
    BSContainer_ForEachResult eresult = kContinue;
    BSSystemDir dir(apPath);
    if (dir.eLastError == BSSystemFile::kErrorNone)
    {
        bool bisComplete = false;
        while (eresult == kContinue && !bisComplete && dir.eLastError == BSSystemFile::kErrorNone)
        {
            if (dir.NextEntry(bisComplete) == BSSystemFile::kErrorNone && !bisComplete && (dir.kFindData.dwFileAttributes & 0x2a0))
            {
                char acfullPath[260];
                FUN_1400431d0(acfullPath, 0x104, "%s/%s", apPath, dir.kFindData.cFileName);
                eresult = arFunctor(acfullPath);
            }
        }
    }
}

struct ModInfoCollector
{
    BSContainer_ForEachResult FUN_140b6f7e0(const char* apPath);
    BSContainer_ForEachResult operator()(const char* apPath) { return FUN_140b6f7e0(apPath); }

    ModInfoCollector(char* apstrTemp, bool* apwaitingOnInfo) : pstrTemp(apstrTemp), pwaitingOnInfo(apwaitingOnInfo) {}

    char* pstrTemp;
    bool* pwaitingOnInfo;
};

struct StaleModFileRemover
{
    BSContainer_ForEachResult operator()(const char* apPath)
    {
        const char* pext = strrchr(apPath, '.');
        if (pext && !_stricmp(pext, ".ckm"))
            BSSystemFile_FUN_141b474c0::FUN_141b474c0(apPath);
        return kContinue;
    }

    bool bunused;
};

extern const char* DAT_14377fe48;
extern const char DAT_142c57a60[5];
extern const char* DAT_145a67b40;
extern Scaleform::GFx::Value DAT_145a67aa0;

namespace ModManager
{
// src: PC_PDB_2019 0x140b6c6c0
void RefreshDownloadedModsInfo()
{
    bool waitingOnInfo = false;
    char strTemp[260];
    memset(strTemp, 0, sizeof(strTemp));
    BSStringT<char, 260, FixedLengthMemoryManagementPol> strPath;
    const char* pmodsFolder = DAT_14377fe48;
    FUN_140046b70(&strPath, DAT_142c57a60, BSGameDataSystemUtility::QInstance().acDataPath, pmodsFolder);

    ForEachFileInDir(strPath.c_str(), ModInfoCollector(strTemp, &waitingOnInfo));
    StaleModFileRemover kRemover;
    StaleModFileRemover* apRemover[1] = { &kRemover };
    *apRemover[0] = StaleModFileRemover();
    ForEachFileInDir(DAT_145a67b40 ? DAT_145a67b40 : DAT_142c4bb83, StaleModFileRemover());

    if (!waitingOnInfo)
    {
        Scaleform::GFx::Value entryArray;
        Scaleform::GFx::Value categoryObj;
        DAT_145a67aa0.GetElement(2, &categoryObj);
        categoryObj.SetMember("loaded", Scaleform::GFx::Value(true));
        categoryObj.SetUndefined();
    }
}
}
}   // namespace f4m_140b6c6c0

// @f4 0x140b6c9f0
namespace f4m_140b6c9f0 {
namespace Scaleform {
namespace GFx {
class Value;

class ObjectInterface {
public:
  virtual ~ObjectInterface();
};

bool FUN_1420a8060(ObjectInterface *self, void *data, const char *name,
                   Value *value, bool isDisplayObject) throw();
void FUN_1420b9c80(ObjectInterface *self, Value *value, void *data) throw();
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
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };

  union ValueUnion {
    double NValue;
    bool BValue;
    int IValue;
    uint32_t UValue;
    const char *pString;
    const char **pStringManaged;
    void *pData;
  };

  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }

  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  bool GetBool() const { return mValue.BValue; }
  const char *GetString() const {
    return IsManagedValue() ? *mValue.pStringManaged : mValue.pString;
  }
  unsigned GetType() const { return Type & VTC_TypeMask; }
  void ReleaseManagedValue() {
    FUN_1420b9c80(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool GetMember(const char *name, Value *value) const {
    return FUN_1420a8060(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};
} // namespace GFx
} // namespace Scaleform

using Scaleform::GFx::Value;
extern bool FUN_1420b1d20(void *, void *, Value *, const char *, const Value *,
                          size_t, bool) throw();
extern unsigned FUN_1420a1e60(void *, void *) throw();
extern bool FUN_1420a5b50(void *, void *, unsigned, Value *) throw();
class BSFixedString {
public:
  BSFixedString() throw();
  BSFixedString(const BSFixedString &) throw();
  ~BSFixedString() throw();
  const char *QString() const throw();
  const char *data;
};
class BSSystemFileStorage {
public:
  BSSystemFileStorage(const char *, unsigned, unsigned) throw();
  virtual ~BSSystemFileStorage() throw();
  bool IsGood() const throw();
  char storageState[24];
  char TheFile[16];
  bool ReadSupported, WriteSupported, FileIsGood;
};
extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
struct IteratorBase {
  ~IteratorBase() {}
};
template <class T> struct ArrayIterator : IteratorBase {
  T *current;
  ArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  T *operator->() const { return current; }
  void operator++() { ++current; }
  bool operator!=(const ArrayIterator &p) const { return current != p.current; }
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() {
    heap = 0;
    data = 0;
    capacity = 0;
    FUN_141b10d00(this);
  }
  ~BSScrapArray() {
    if (data) {
      T *p = static_cast<T *>(data);
      if (size) {
        size_t n = size;
        do {
          p->~T();
          ++p;
        } while (--n);
      }
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
  typedef ArrayIterator<T> Iterator;
  Iterator begin() const {
    T *p = static_cast<T *>(data);
    if (!size)
      p = 0;
    return p;
  }
  Iterator end() const {
    T *p = 0;
    if (size)
      p = static_cast<T *>(data) + size;
    return p;
  }
};
extern const void *DAT_142c4a948[], *DAT_142c496c8[];
template <class T> struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
  typedef ArrayIterator<T> Iterator;
  Iterator begin() const {
    T *p = static_cast<T *>(data);
    if (!size)
      p = 0;
    return p;
  }
  Iterator end() const {
    T *p = size == 0 ? 0 : static_cast<T *>(data) + size;
    return p;
  }
  __forceinline void AddUnique(const T &item) throw() {
    const unsigned count = size;
    unsigned found = ~0u;
    for (unsigned i = 0; i < count && found == ~0u; ++i)
      if (static_cast<T *>(data)[i].data == item.data)
        found = i;
    if (found == ~0u) {
      struct Functor {
        const void **vtable;
        BSTArrayHeapAllocator *allocator;
      } f = {DAT_142c4a948, this};
      unsigned i = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(f),
                                    capacity, sizeof(T));
      f.vtable = DAT_142c496c8;
      if (i != ~0u)
        new (static_cast<T *>(data) + i) T(item);
    }
  }
};
struct BlacklistEntry {
  const char *name;
  unsigned __int64 modId;
};
extern HeapArray<BlacklistEntry> DAT_145a67b80;
extern HeapArray<BSFixedString> DAT_145a67b98;
extern Value DAT_145a67ae0, DAT_145a67a80, DAT_145a67a40;
extern void FUN_140b6a3e0(Value &) throw();
extern void FUN_140b64460(Value &, BSFixedString &) throw();
extern void FUN_140b64670(const BSSystemFileStorage &,
                          BSScrapArray<BSFixedString> &) throw();
class TESFile;
class TESDataHandler {
public:
  TESFile *GetListFile(const char *) throw();
};
extern TESDataHandler *DAT_1458cf080;
extern bool FUN_140b64cf0(TESFile *) throw();
extern void FUN_140b67650() throw();
extern void FUN_140b6b870(bool) throw();
namespace ModManager {
// src: PC_PDB_2019 0x140b6c9f0
void UninstallBlacklistedMods() {
  bool changed = false;
  for (BlacklistEntry &entry : DAT_145a67b80) {
    Value modDataObj, isInstalledVal;
    if (DAT_145a67ae0.GetMember(entry.name ? entry.name : "", &modDataObj)) {
      if (modDataObj.GetMember("installed", &isInstalledVal) &&
          isInstalledVal.GetType() == 2 && isInstalledVal.GetBool()) {
        FUN_140b6a3e0(modDataObj);
        changed = true;
      }
      BSFixedString strmanifestName;
      FUN_140b64460(modDataObj, strmanifestName);
      BSSystemFileStorage manifestFile(strmanifestName.QString(), 0, 0);
      if (manifestFile.IsGood()) {
        BSScrapArray<BSFixedString> pluginFiles;
        FUN_140b64670(manifestFile, pluginFiles);
        for (const BSFixedString &file : pluginFiles)
          DAT_145a67b98.AddUnique(file);
      }
    }
    Value pluginDataEntry, dataModObj, pluginNameVal, installedVal;
    unsigned count = DAT_145a67a80.GetType() == 9
                         ? FUN_1420a1e60(DAT_145a67a80.pObjectInterface,
                                         DAT_145a67a80.mValue.pData)
                         : 0;
    for (unsigned i = 0; i < count; ++i) {
      FUN_1420a5b50(DAT_145a67a80.pObjectInterface, DAT_145a67a80.mValue.pData,
                    i, &pluginDataEntry);
      pluginDataEntry.GetMember("filename", &pluginNameVal);
      pluginDataEntry.GetMember("dataObj", &dataModObj);
      if (dataModObj.GetType() != 0 &&
          !FUN_140b64cf0(
              DAT_1458cf080->GetListFile(pluginNameVal.GetString())) &&
          dataModObj.GetMember("installed", &installedVal) &&
          installedVal.GetBool()) {
        FUN_140b6a3e0(dataModObj);
        FUN_1420b1d20(DAT_145a67a40.pObjectInterface,
                      DAT_145a67a40.mValue.pData, 0, "onDataObjectChange",
                      &dataModObj, 1, DAT_145a67a40.IsDisplayObject());
        changed = true;
      }
    }
  }
  if (changed) {
    FUN_140b67650();
    FUN_140b6b870(true);
  }
}
} // namespace ModManager
}   // namespace f4m_140b6c9f0
