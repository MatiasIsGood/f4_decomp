// src/f4staging/f4blk_140b50000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include "BSTArray.h"
#include <string.h>
#include "BSSimpleList.h"

// @f4 0x140b56b80
#pragma push_macro("SF_INLINE")
namespace f4m_140b56b80 {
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




class DynamicMemoryManagementPol;
// The engine's string.  src: PC_PDB_2019 (class name)
template <class C, int N, class Policy>
class BSStringT {
public:
    const C* c_str() const { return data ? data : ""; }
    C* data;
    uint16_t size;
    uint16_t capacity;
};

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // The actions waiting for the menu's next update (bits).  src: reasoned
    enum QUEUED_ACTION {
        kFinishInit = 0,
        kPopulateData = 1,
        kClose = 2,
        kTextEntered = 3,
        kInitDone = 4,
    };

    // The queued actions, the menu's movie root, the text the user typed and three menu states.  src: reasoned
    extern uint32_t DAT_145a675d4;
    extern Scaleform::GFx::Value DAT_145a67620;
    extern BSStringT<char, -1, DynamicMemoryManagementPol> DAT_145a676e0;
    extern bool DAT_145a675b5;
    extern bool DAT_145a675b6;
    extern void* DAT_1458cf080;
    extern bool DAT_145aa425d;

    // src: PC_PDB_2019 (bound names)
    void FinishInitCreationClubMenu();
    void CloseCreationClub();
    void PopulateCCData();
    void HandleQueuedActions();
}

// Runs the actions queued for the menu: finishing its start, closing it, filling it with data, and passing on the
// text typed on the virtual keyboard.  src: PC_PDB_2019 0x140b56b80
void CreationClub::HandleQueuedActions()
{
    if ((((DAT_145a675d4 >> kFinishInit) & 1) ? true : false) && !(((DAT_145a675d4 >> kInitDone) & 1) ? true : false) && DAT_1458cf080 && DAT_145aa425d) {
        FinishInitCreationClubMenu();
    }
    if ((((DAT_145a675d4 >> kClose) & 1) ? true : false) && DAT_145aa425d && !DAT_145a675b6) {
        DAT_145a675b5 = true;
        CloseCreationClub();
    }
    if ((((DAT_145a675d4 >> kPopulateData) & 1) ? true : false) && DAT_1458cf080 && DAT_145aa425d) {
        PopulateCCData();
    }
    if (((DAT_145a675d4 >> kTextEntered) & 1) ? true : false) {
        Scaleform::GFx::Value text(DAT_145a676e0.c_str());
        DAT_145a67620.Invoke("onVKBTextEntered", 0, &text, 1);
        DAT_145a675d4 &= ~(1u << kTextEntered);
    }
}
}   // namespace f4m_140b56b80
#pragma pop_macro("SF_INLINE")

// @f4 0x140b56cf0
#pragma push_macro("SF_INLINE")
namespace f4m_140b56cf0 {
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




// The engine's reader-writer lock.  src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound names)
    void LockForWrite();
    void UnlockWrite();
    uint32_t threadID;
    int lockValue;
};

// A position in a BSTArray.  src: PC_PDB_2019 (class name; the game passes it by address, so it has a copy
// constructor)
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* item) : current(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T* current;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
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
    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound name)
        void CancelRequest(uint64_t handle);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kLoadThumbnail = 0xe,
        kLoadImage = 0xf,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        uint32_t result;
        const char* contentId;
    };

    // A request for an image.  src: reasoned (the state at +0x3c)
    struct ImageRequest : AsyncModRequest {
        uint8_t pad20[0x1c];
        uint32_t state;
    };

    // A texture downloaded for the menu.  src: PC_PDB_2019 (class name); layout src: reasoned
    class DownloadedTextureData {
    public:
        uint8_t pad00[0x18];
        uint32_t state;      // +18
        uint32_t refCount;   // +1C
    };

    // The pending requests and their lock.  src: reasoned
    extern BSTArray<AsyncModRequest*> DAT_145a67850;
    extern BSReadWriteLock DAT_145a67880;

    // src: PC_PDB_2019 (bound names)
    DownloadedTextureData* GetDownloadedTexture(const char* name);
    void UnregisterImage(Scaleform::GFx::Value& arDataObj);
}

// Drops one use of an image's texture, and cancels the download of that image if one is waiting.
// src: PC_PDB_2019 0x140b56cf0
void CreationClub::UnregisterImage(Scaleform::GFx::Value& arDataObj)
{
    Scaleform::GFx::Value textureName;
    arDataObj.GetMember("imageTextureName", &textureName);
    if (textureName.IsString()) {
        DownloadedTextureData* texture = GetDownloadedTexture(textureName.GetString());
        if (texture) {
            if (texture->refCount) {
                --texture->refCount;
            }
            if (texture->refCount == 0) {
                texture->state = 2;
            }
        }
        DAT_145a67880.LockForWrite();
        bool found = false;
        for (BSTArray<AsyncModRequest*>::iterator it = DAT_145a67850.begin(); !found && it != DAT_145a67850.end(); ++it) {
            if ((*it)->type == kLoadThumbnail || (*it)->type == kLoadImage) {
                if (!_stricmp((*it)->contentId, textureName.GetString())) {
                    DAT_145a679f0->CancelRequest((*it)->handle);
                    found = true;
                    static_cast<ImageRequest*>(*it)->state = 4;
                }
            }
        }
        DAT_145a67880.UnlockWrite();
    }
}
}   // namespace f4m_140b56cf0
#pragma pop_macro("SF_INLINE")

// @f4 0x140b56fc0
namespace f4m_140b56fc0 {
namespace Scaleform
{
namespace GFx
{
class Movie;

class Value
{
public:
    enum ValueType
    {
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
        VT_DisplayObject = 0x0a,
        VT_Closure = 0x0b,
        VT_ManagedBit = 0x40,
        VT_ConvertBit = 0x80,
        VT_TypeMask = VT_ConvertBit | 0x0f
    };

    class ObjectInterface
    {
    public:
        virtual ~ObjectInterface();

        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool PushBack(void* pdata, const Value& value);
        void ObjectRelease(Value* val, void* pobj);

        Movie* pMovieRoot;
    };

    union ValueUnion
    {
        int IValue;
        unsigned int UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }

    void SetUndefined()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VT_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VT_ManagedBit) != 0; }

    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }
    bool PushBack(const Value& val) { return pObjectInterface->PushBack(mValue.pData, val); }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
}
}

class TESFile
{
public:
    bool GetChecked() const;
};

class TESDataHandler
{
public:
    TESFile* GetListFile(const char* apFileName);
    unsigned __int64 GetModFileSize(const char* apFileName);
};

namespace UIUtils
{
void CreateManagedString(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value* apValue, const char* apString);
}

class BSGameDataSystemUtility
{
public:
    static bool IsDLCMasterOrCCFile(const char* apFileName);
};

const char* BSstristr(const char* apString, const char* apSubString);
void FUN_1420ff480(Scaleform::GFx::Movie* apMovie, Scaleform::GFx::Value* apValue, const char* apClassName,
                   const Scaleform::GFx::Value* apArgs, unsigned int auiNumArgs);

extern TESDataHandler* DAT_1458cf080;
extern const char* DAT_14378e408;
extern Scaleform::GFx::Value DAT_145a67680;

struct CreationClubMenuAddFileFunctor
{
    int operator()(const char* apFilePath) const;
};

// src: PC_PDB_2019 0x140b56fc0
int CreationClubMenuAddFileFunctor::operator()(const char* apFilePath) const
{
    const char* fileName = strrchr(apFilePath, '/') + 1;
    const char* extension = strrchr(apFilePath, '.');
    Scaleform::GFx::Value newTextObj;
    Scaleform::GFx::Value newTitleObj;
    if (extension && *extension
        && (!_stricmp(extension, ".ESM") || !_stricmp(extension, ".ESP") || !_stricmp(extension, ".ESL"))
        && !BSstristr(fileName, DAT_14378e408) && !BSGameDataSystemUtility::IsDLCMasterOrCCFile(fileName))
    {
        TESFile* file = DAT_1458cf080->GetListFile(fileName);
        FUN_1420ff480(DAT_145a67680.pObjectInterface->pMovieRoot, &newTextObj, 0, 0, 0);
        UIUtils::CreateManagedString(*DAT_145a67680.pObjectInterface->pMovieRoot, &newTitleObj, fileName);
        newTextObj.SetMember("text", newTitleObj);
        newTextObj.SetMember("filename", newTitleObj);
        newTextObj.SetMember("fileSizeDisplay", Scaleform::GFx::Value((double)DAT_1458cf080->GetModFileSize(fileName)));
        newTextObj.SetMember("checked", Scaleform::GFx::Value(file->GetChecked()));
        unsigned int sortIndex = 0;
        bool found = false;
        for (BSSimpleList<TESFile*>* entry = (BSSimpleList<TESFile*>*)((char*)DAT_1458cf080 + 0xfb0); !found && entry;
             entry = entry->m_pkNext)
        {
            if (entry->m_item == file)
                found = true;
            else
                ++sortIndex;
        }
        newTextObj.SetMember("sortIndex", Scaleform::GFx::Value(sortIndex));
        DAT_145a67680.PushBack(newTextObj);
    }
    newTitleObj.SetUndefined();
    return 1;
}
}   // namespace f4m_140b56fc0
