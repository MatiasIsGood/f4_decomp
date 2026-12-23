// src/f4staging/f4blk_140b60000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include "BSTArray.h"
#include <new>
#include "Setting.h"

// @f4 0x140b6b5c0
#pragma push_macro("SF_INLINE")
namespace f4m_140b6b5c0 {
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
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return (Type & VTC_TypeMask) == VT_Boolean; }
    bool IsString() const { return (Type & VTC_TypeMask) == VT_String; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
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

// The menu's data categories and its root movie object.  src: reasoned
extern Scaleform::GFx::Value DAT_145a67aa0;
extern Scaleform::GFx::Value DAT_145a67a40;

namespace ModManager {
    void RemoveFromNeedsUpdateCategory(Scaleform::GFx::Value& mod);
}

// Takes the mod out of the "needs update" category's entries and tells the movie the categories changed.
// src: PC_PDB_2019 0x140b6b5c0
void ModManager::RemoveFromNeedsUpdateCategory(Scaleform::GFx::Value& mod)
{
    Scaleform::GFx::Value entries;
    Scaleform::GFx::Value category;
    Scaleform::GFx::Value entry;
    Scaleform::GFx::Value contentId;
    Scaleform::GFx::Value entryContentId;
    DAT_145a67aa0.GetElement(2, &category);
    category.GetMember("entries", &entries);
    mod.GetMember("contentId", &contentId);
    uint32_t found = (uint32_t)-1;
    uint32_t count = entries.GetArraySize();
    for (uint32_t i = 0; found == (uint32_t)-1 && i < count; ++i) {
        entries.GetElement(i, &entry);
        entry.GetMember("contentId", &entryContentId);
        if (entryContentId.GetString() == contentId.GetString()) {
            found = i;
        }
    }
    if (found != (uint32_t)-1) {
        entries.RemoveElement(found);
    }
    Scaleform::GFx::Value categoryIndex(2u);
    DAT_145a67a40.Invoke("onDataCategoryUpdate", 0, &categoryIndex, 1);
}
}   // namespace f4m_140b6b5c0
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6b870
namespace f4m_140b6b870 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b6b870Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayHeapAllocator::~BSTArrayHeapAllocator,
// BSTArrayBase::BSTArrayBase, BSTArrayBase::~BSTArrayBase)
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();

// A BSTArray on the heap allocator.  src: f4decomp_symbols.json (PluginsFile::WriteOut)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
    }
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

namespace Scaleform {
namespace GFx {

// A user-interface value: an interface, a type whose bit 6 marks managed data, and the data.
// src: f4decomp_symbols.json (Scaleform::GFx::Value::ObjectInterface)
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pobj);
        unsigned GetArraySize(void* pdata) const;
        bool GetElement(void* pdata, unsigned idx, Value* pval) const;
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
    };

    enum ValueType {
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f
    };

    Value() : pObjectInterface(nullptr), Type(0) {}
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = nullptr;
    }

    const char* GetString() const { return IsManagedValue() ? *pStringManaged : pString; }
    unsigned GetArraySize() const { return IsArray() ? pObjectInterface->GetArraySize(pData) : 0; }
    bool GetElement(unsigned idx, Value* pval) const { return pObjectInterface->GetElement(pData, idx, pval); }
    bool GetMember(const char* name, Value* pval) const { return pObjectInterface->GetMember(pData, name, pval, IsDisplayObject()); }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        const char* pString;
        const char** pStringManaged;
    };
    uint64_t DataAux;
};

}
}

class TESFile;

// src: f4decomp_symbols.json (TESDataHandler::GetListFile, TESDataHandler::SortAndLoadPluginsFromPluginsFile)
class TESDataHandler {
public:
    TESFile* GetListFile(const char* apName);
    bool SortAndLoadPluginsFromPluginsFile(bool abMergePlugins);
};

// The data handler singleton.
extern TESDataHandler* DAT_1458cf080;

// src: f4decomp_symbols.json (PluginsFile members)
namespace PluginsFile {
enum BackupRestoreType {
    BRT_DEFAULT
};

bool WriteOut(const BSTArray<TESFile*, BSTArrayHeapAllocator>& arPlugins);
bool SupportsBackup();
bool Backup(BackupRestoreType aeType);
}

// The menu's list of plugins, each an object with a filename.
extern Scaleform::GFx::Value DAT_145a67a80;
// Set once the plugins were written out and loaded again.
extern bool DAT_145a67a14;

namespace ModManager {
void PopulateLibraryPluginList();
void SetLoadedPlugins(bool abRefreshData);
}

// Writes the plugins the menu lists to the plugins file and loads them again.  src: PC_PDB_2019 0x140b6b870
void ModManager::SetLoadedPlugins(bool abRefreshData)
{
    if (abRefreshData) {
        PopulateLibraryPluginList();
    }
    Scaleform::GFx::Value pluginDataEntry;
    Scaleform::GFx::Value pluginNameVal;
    BSTArray<TESFile*, BSTArrayHeapAllocator> modfileA;
    uint32_t count = DAT_145a67a80.GetArraySize();
    for (uint32_t i = 0; i < count; ++i) {
        DAT_145a67a80.GetElement(i, &pluginDataEntry);
        pluginDataEntry.GetMember("filename", &pluginNameVal);
        TESFile* modfile = DAT_1458cf080->GetListFile(pluginNameVal.GetString());
        if (modfile) {
            Unknown140b6b870Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &modfileA;
            uint32_t index = modfileA.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), modfileA.capacity, sizeof(TESFile*));
            functor.vtable = DAT_142c496c8;
            if (index != 0xffffffff) {
                new (static_cast<TESFile**>(modfileA.data) + index) TESFile*(modfile);
            }
        }
    }
    PluginsFile::WriteOut(modfileA);
    if (PluginsFile::SupportsBackup()) {
        PluginsFile::Backup(PluginsFile::BRT_DEFAULT);
    }
    DAT_1458cf080->SortAndLoadPluginsFromPluginsFile(true);
    if (!abRefreshData) {
        PopulateLibraryPluginList();
    }
    DAT_145a67a14 = true;
}
}   // namespace f4m_140b6b870

// @f4 0x140b6bac0
#pragma push_macro("SF_INLINE")
namespace f4m_140b6bac0 {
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

// The current time in milliseconds.  src: reasoned
extern uint64_t DAT_145b5b6d8;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ASYNC_REQUEST_TYPE : unsigned int {
        kGetLegalDocuments = 21,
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

    // The menu's login movie, the legal documents and the EULA state.  src: reasoned
    extern Scaleform::GFx::Value DAT_145a67a60;
    extern BSTArray<BSPlatform::BSLegalDocument> DAT_145a67b00;
    extern float DAT_145a67a28;
    extern bool DAT_145a67a16;
    extern bool DAT_145a67a19;
    extern bool DAT_145a67a1b;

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
// moves on to the EULA screen (or to the login when the user came from it).  src: PC_PDB_2019 0x140b6bac0
void ModManager::PopulateEULA(bool ignoreSizeZero)
{
    if (!DAT_145a67b00.size && !ignoreSizeZero) {
        ShowSpinnerText("$Loading EULA...");
        uint64_t handle = DAT_145a679f0->GetLegalDocumentsListAsync(true, GetLegalDocsCallbackFn);
        if (handle != (uint64_t)-1) {
            AddAsyncRequest_NoCreate(new AsyncModRequest(kGetLegalDocuments, handle));
        }
        DAT_145a67a1b = true;
        DAT_145a67a28 = DAT_145b5b6d8 * 0.001f;
        DAT_145a67a16 = false;
    } else {
        DAT_145a67a28 = 0.0f;
        DAT_145a67a1b = false;
        Scaleform::GFx::Value pages;
        DAT_145a67a60.GetMember("EULAPagesA", &pages);
        pages.RemoveElements(0);
        for (BSTArray<BSPlatform::BSLegalDocument>::iterator it = DAT_145a67b00.begin(), end = DAT_145a67b00.end();
             it != end; ++it) {
            Scaleform::GFx::Value page;
            Scaleform::GFx::Value text;
            DAT_145a67a60.pObjectInterface->pMovieRoot->FUN_1420ff480(&page, 0, 0, 0);
            UIUtils::CreateManagedString(*DAT_145a67a60.pObjectInterface->pMovieRoot, &text, it->text ? it->text : "");
            page.SetMember("text", text);
            UIUtils::CreateManagedString(*DAT_145a67a60.pObjectInterface->pMovieRoot, &text, it->title.GetString());
            page.SetMember("title", text);
            page.SetMember("id", Scaleform::GFx::Value(it->id));
            pages.PushBack(page);
        }
        if (DAT_145a67a19) {
            DoStandardLogin(true);
        } else {
            EnterEulaScreen();
        }
    }
}
}   // namespace f4m_140b6bac0
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6bf60
#pragma push_macro("SF_INLINE")
namespace f4m_140b6bf60 {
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
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kAcceptLegalDocument = 0x16,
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

// Tells Bethesda.net that the user accepted a legal aiLegalDocIndex, keeping the aiLegalDocIndex's id for the answer.
// src: PC_PDB_2019 0x140b6bf60
void ModManager::AcceptLegalDocument(int aiLegalDocIndex)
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
}   // namespace f4m_140b6bf60
#pragma pop_macro("SF_INLINE")
