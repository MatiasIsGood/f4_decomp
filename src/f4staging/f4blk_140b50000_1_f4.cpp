// src/f4staging/f4blk_140b50000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <functional>

// @f4 0x140b510f0
#pragma push_macro("SF_INLINE")
namespace f4m_140b510f0 {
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




// The engine's ref-counted string handle.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    // BSFixedString::operator const char*, inline in the game.  src: modding community (Buffout 4 PDB)
    operator const char*() const { return QString(); }
    void* data;
};

// A file opened from the system.  src: PC_PDB_2019 (class name); layout src: reasoned (the size of the local, which
// ends at the saved registers)
class BSSystemFileStorage {
public:
    // src: PC_PDB_2019 (bound names)
    BSSystemFileStorage(const char* path, unsigned int accessMode, unsigned int openMode);
    virtual ~BSSystemFileStorage();
    bool IsGood() const;
    uint8_t pad08[0x38];
};

class ScrapHeap;
// A BSTArray block taken from a scrap heap.  src: PC_PDB_2019 (class name and layout)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    // BSScrapArrayAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void Deallocate();
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase, called by placeholder as BSTArray.h says.
// src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase& array);
void FUN_141b10fc0(BSTArrayBase* array);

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

// A BSTArray on a scrap heap.  src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    BSScrapArray() { FUN_141b10d00(*this); }
    ~BSScrapArray()
    {
        if (data) {
            T* item = static_cast<T*>(data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                item[i].~T();
            }
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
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
// BSStringT<char,260,FixedLengthMemoryManagementPol>::SPrintF (src: PC_PDB_2019 0x140046b70), under the name the shared
// symbol map binds.  src: modding community (Buffout 4 PDB)
int FormatFixedString260(FixedStringBuffer260* buffer, const char* format, ...);

// The game's data folders.  src: PC_PDB_2019 (class name); layout src: reasoned (the root folder's text)
class BSGameDataSystemUtility {
public:
    // src: PC_PDB_2019 (bound name)
    static BSGameDataSystemUtility& QInstance();
    uint8_t pad000[0x44c];
    char rootPath[260];   // +44C
};

// How a file is opened.  src: PC_PDB_2019 (class and enum names)
class NiFile {
public:
    enum OpenMode {
        READ_ONLY = 0,
    };
};

// A plugin file.  src: PC_PDB_2019 (class name); layout src: reasoned (the allocation size and the test before
// AddToDataHandler)
class TESFile {
public:
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    // src: PC_PDB_2019 (bound names)
    TESFile(const char* path, const char* name, unsigned int flags, NiFile::OpenMode mode, TESFile* parent);
    void SetChecked(bool checked);
    void AddToDataHandler();

    uint8_t pad000[0x50];
    void* file;   // +50
    uint8_t pad058[0x368];
};
// The game's loaded data.  src: PC_PDB_2019 (class name)
class TESDataHandler {
public:
    // src: PC_PDB_2019 (bound name)
    TESFile* GetListFile(const char* name);
};
// The data handler.  src: PC_PDB_2019 (TESDataHandler* pinstanceS)
extern TESDataHandler* DAT_1458cf080;

// The Creation Club's plugin helpers.  src: PC_PDB_2019 (namespace name)
namespace CreationClubPluginUtility {
    // src: PC_PDB_2019 (bound names)
    void GetManifestFilepath(Scaleform::GFx::Value& entry, BSFixedString& path);
    void GetPluginFilesFromManifest(const BSSystemFileStorage& manifest, BSScrapArray<BSFixedString>& plugins);
}

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    bool InstallCreation_NoUpdate(Scaleform::GFx::Value& arModEntry);
}

// Loads each plugin the creation's manifest lists (adding the ones the game does not know yet), then checks them and
// marks the entry as installed, unless the entry says an update disabled it.
// src: PC_PDB_2019 0x140b510f0
bool CreationClub::InstallCreation_NoUpdate(Scaleform::GFx::Value& arModEntry)
{
    bool result = true;
    BSFixedString manifestPath;
    CreationClubPluginUtility::GetManifestFilepath(arModEntry, manifestPath);
    BSSystemFileStorage manifest(manifestPath.QString(), 0, 0);
    if (manifest.IsGood()) {
        BSScrapArray<BSFixedString> plugins;
        CreationClubPluginUtility::GetPluginFilesFromManifest(manifest, plugins);
        for (BSScrapArray<BSFixedString>::iterator it = plugins.begin(); result && it != plugins.end(); ++it) {
            if (!DAT_1458cf080->GetListFile(it->QString())) {
                FixedStringBuffer260 dataPath;
                FormatFixedString260(&dataPath, "%sdata/", BSGameDataSystemUtility::QInstance().rootPath);
                TESFile* file = new TESFile(dataPath.GetString(), *it, 0x4000, NiFile::READ_ONLY, 0);
                if (file->file) {
                    file->AddToDataHandler();
                }
            }
        }
        Scaleform::GFx::Value wasDisabled;
        if (arModEntry.GetMember("update_wasDisabled", &wasDisabled) && wasDisabled.IsBool() && wasDisabled.GetBool()) {
            result = false;
        }
        for (BSScrapArray<BSFixedString>::iterator it = plugins.begin(); result && it != plugins.end(); ++it) {
            TESFile* file = DAT_1458cf080->GetListFile(it->QString());
            if (file) {
                file->SetChecked(true);
            }
        }
        if (result) {
            Scaleform::GFx::Value notQueued;
            arModEntry.SetMember("uninstallQueued", notQueued);
            arModEntry.SetMember("installQueued", Scaleform::GFx::Value(true));
        }
    }
    return result;
}
}   // namespace f4m_140b510f0
#pragma pop_macro("SF_INLINE")

// @f4 0x140b51830
#pragma push_macro("SF_INLINE")
namespace f4m_140b51830 {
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
extern Scaleform::GFx::Value DAT_145a67640;
extern Scaleform::GFx::Value DAT_145a67600;

namespace CreationClub {
    void RemoveFromNeedsUpdateCategory(Scaleform::GFx::Value& mod);
}

// Takes the mod out of the "needs update" category's entries and tells the movie the categories changed.
// src: PC_PDB_2019 0x140b51830
void CreationClub::RemoveFromNeedsUpdateCategory(Scaleform::GFx::Value& mod)
{
    Scaleform::GFx::Value entries;
    Scaleform::GFx::Value category;
    Scaleform::GFx::Value entry;
    Scaleform::GFx::Value contentId;
    Scaleform::GFx::Value entryContentId;
    DAT_145a67640.GetElement(1, &category);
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
    Scaleform::GFx::Value categoryIndex(1u);
    DAT_145a67600.Invoke("onDataCategoryUpdate", 0, &categoryIndex, 1);
}
}   // namespace f4m_140b51830
#pragma pop_macro("SF_INLINE")

// @f4 0x140b51ae0
#pragma push_macro("SF_INLINE")
namespace f4m_140b51ae0 {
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
extern Scaleform::GFx::Value DAT_145a67600;
extern Scaleform::GFx::Value DAT_145a67680;
// The Creation Club folder's name.  src: reasoned
extern const char* DAT_14377e808;

// The menu's two folder lambdas, written as classes named after their types (lambda types cannot be named); each
// calls its out-of-line body.  src: PC_PDB_2019 (class names)
struct _lambda_4cc1b7ebbb233c6074adad8e271d6326_ {
    bool* captured;
    VisitResult operator()(const char* path) { return FUN_140b56fc0(path); }
    // _lambda_4cc1b7ebbb233c6074adad8e271d6326_::operator()  // src: PC_PDB_2019 0x140b56fc0
    VisitResult FUN_140b56fc0(const char* path);
};
struct _lambda_b1f9f1be5bfa667e5816c3fc5490d7a8_ {
    char* captured;
    VisitResult operator()(const char* path) { return FUN_140b57310(path); }
    // _lambda_b1f9f1be5bfa667e5816c3fc5490d7a8_::operator()  // src: PC_PDB_2019 0x140b57310
    VisitResult FUN_140b57310(const char* path);
};

namespace CreationClub {
    void PopulateLibraryPluginList();
}

// Fills the library list with the plugins of the data folder and the Creation Club folder, then tells the movie.
// src: PC_PDB_2019 0x140b51ae0
void CreationClub::PopulateLibraryPluginList()
{
    DAT_145a67680.RemoveElements(0);
    FixedStringBuffer260 folder;
    FormatFixedString260(&folder, "%sdata", BSGameDataSystemUtility::QInstance().rootPath);
    // Captured by the data folder lambda.  src: reasoned
    bool dataFlag;
    {
        _lambda_4cc1b7ebbb233c6074adad8e271d6326_ dataVisitor = { &dataFlag };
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
    char found[260] = "";
    const char* ccFolder = DAT_14377e808;
    FormatFixedString260(&folder, "%s%s", BSGameDataSystemUtility::QInstance().rootPath, ccFolder);
    {
        _lambda_b1f9f1be5bfa667e5816c3fc5490d7a8_ ccVisitor = { found };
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
    DAT_145a67600.Invoke("onLibraryArrayChange", 0, 0, 0);
}
}   // namespace f4m_140b51ae0
#pragma pop_macro("SF_INLINE")
