// src/f4staging/f4blk_140b60000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <functional>
#include "Setting.h"

// @f4 0x140b6d030
namespace f4m_140b6d030 {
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

class DynamicMemoryManagementPol;
// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    const C* c_str() const { return pString ? pString : ""; }
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // The content ids of the mods that may not be installed.  src: reasoned
    extern BSTArray<BSString> DAT_145a67b80;

    // src: PC_PDB_2019 (bound name)
    bool IsModBlacklisted(const char* strContentId);
}

// Whether the mod's content id is on the blacklist.  src: PC_PDB_2019 0x140b6d030
bool ModManager::IsModBlacklisted(const char* strContentId)
{
    bool found = false;
    for (BSTArray<BSString>::iterator it = DAT_145a67b80.begin(), end = DAT_145a67b80.end(); it != end; ++it) {
        found = strcmp((*it).c_str(), strContentId) == 0;
        if (found) {
            break;
        }
    }
    return found;
}
}   // namespace f4m_140b6d030

// @f4 0x140b6d0c0
namespace f4m_140b6d0c0 {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool FUN_1420a8060(void* data, const char* name, Value* value, bool isDisplayObject) const throw();
        bool FUN_1420d05e0(void* data, const char* name, const Value& value, bool isDisplayObject) throw();
        void FUN_1420b9c80(Value* value, void* data) throw();
    };

    Value() throw() : interface(0), type(0) {}
    explicit Value(uint32_t number) throw() : interface(0), type(4) { data.uintValue = number; }

    ~Value() throw()
    {
        if (IsManaged()) {
            interface->FUN_1420b9c80(this, data.object);
            interface = 0;
        }
        type = 0;
    }

    bool IsManaged() const throw() { return (type >> 6) & 1; }
    bool IsDisplayObject() const throw() { return (type & 0x8f) == 10; }
    const char* GetString() const throw() { return IsManaged() ? *data.managedString : data.string; }
    uint32_t GetUInt() const throw() { return data.uintValue; }

    bool GetMember(const char* name, Value* value) const throw()
    {
        return interface->FUN_1420a8060(data.object, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value) throw()
    {
        return interface->FUN_1420d05e0(data.object, name, value, IsDisplayObject());
    }

private:
    ObjectInterface* interface;
    uint32_t type;
    union {
        void* object;
        const char* string;
        const char** managedString;
        uint32_t uintValue;
    } data;
    uint64_t dataAux;
};
}
}

namespace BSPlatform
{
    enum BNetResult
    {
        BNET_NONE = 0x145,
    };
}

// Engine string: heap buffer plus length and capacity.  src: PDB 1.10.155
struct BSStringT
{
    BSStringT() throw() : string(0), length(0), capacity(0) {}

    char* string;       // 0x00
    uint16_t length;    // 0x08
    uint16_t capacity;  // 0x0a
};

void* AllocateDefaultAlignedBytes(size_t size) throw();

namespace ModManager
{
    enum ASYNC_REQUEST_TYPE
    {
        ART_DOWNLOAD_IMAGE = 0x13,
    };

    // src: PDB 1.10.155 (CreationClub::AsyncModRequest layout)
    class AsyncModRequest
    {
    public:
        AsyncModRequest(ASYNC_REQUEST_TYPE type, const char* affectedContentID) throw()
            : id(0), type(type), result(BSPlatform::BNET_NONE), affectedContentID(affectedContentID) {}
        virtual ~AsyncModRequest() throw();

        uint64_t id;                        // 0x08
        ASYNC_REQUEST_TYPE type;            // 0x10
        BSPlatform::BNetResult result;      // 0x14
        const char* affectedContentID;      // 0x18
    };

    class DownloadImageRequest : public AsyncModRequest
    {
    public:
        static void* operator new(size_t size) throw() { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block) throw();

        explicit DownloadImageRequest(const char* contentID) throw()
            : AsyncModRequest(ART_DOWNLOAD_IMAGE, contentID), buffer(0), size(0), reserved(0) {}
        virtual ~DownloadImageRequest() throw();

        BSStringT textureName;      // 0x20
        void* buffer;               // 0x30
        uint32_t size;              // 0x38
        uint32_t reserved;          // 0x3c
    };
}

struct ThumbnailImage_140b6d0c0
{
    char pad00[0x18];
    uint32_t loadState;     // 0x18
    uint32_t refCount;      // 0x1c
};

typedef std::function<void (BSPlatform::BNetResult, uint64_t)> BNetRequestCallback;

extern void* DAT_145a679f0;

ThumbnailImage_140b6d0c0* FUN_140b6da70(const char* textureName) throw();
void FUN_140044040(BSStringT* string, const char* text, uint32_t length) throw();
void* FUN_140042ee0(uint32_t size) throw();
void FUN_140b6ed40(BSPlatform::BNetResult result, uint64_t id);
uint64_t FUN_1425765d0(void* platform, const char* url, void* buffer, uint32_t size, BNetRequestCallback callback) throw();
void FUN_140b6e8c0(ModManager::DownloadImageRequest* request) throw();

void FUN_140b6d0c0(Scaleform::GFx::Value& entry)
{
    Scaleform::GFx::Value contentId;
    Scaleform::GFx::Value textureName;
    Scaleform::GFx::Value thumbnailURL;
    Scaleform::GFx::Value thumbnailSize;
    if (entry.GetMember("contentId", &contentId) && entry.GetMember("thumbnailURL", &thumbnailURL)
        && entry.GetMember("thumbnailSize", &thumbnailSize))
    {
        ThumbnailImage_140b6d0c0* image;
        if (entry.GetMember("imageTextureName", &textureName)
            && (image = FUN_140b6da70(textureName.GetString())) != 0)
        {
            ++image->refCount;
            image->loadState = 1;
            entry.SetMember("imageLoadState", Scaleform::GFx::Value(2));
        }
        else
        {
            ModManager::DownloadImageRequest* request = new ModManager::DownloadImageRequest(contentId.GetString());
            FUN_140044040(&request->textureName, textureName.GetString(), 0);
            request->size = thumbnailSize.GetUInt();
            request->buffer = FUN_140042ee0(thumbnailSize.GetUInt());
            request->id = FUN_1425765d0(DAT_145a679f0, thumbnailURL.GetString(), request->buffer, thumbnailSize.GetUInt(),
                                        BNetRequestCallback(FUN_140b6ed40));
            FUN_140b6e8c0(request);
            entry.SetMember("imageLoadState", Scaleform::GFx::Value(1));
        }
    }
}
}   // namespace f4m_140b6d0c0

// @f4 0x140b6d420
#pragma push_macro("SF_INLINE")
namespace f4m_140b6d420 {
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
    unsigned int GetUInt() const { return mValue.UIValue; }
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

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum ASYNC_REQUEST_TYPE : unsigned int {
        kDownloadDetailedImage = 20,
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
    void LoadDetailedImage(Scaleform::GFx::Value& arDataObj, const char* astrContentId);
}

// Shows one of a mod's detail images: reuses the texture when it is already downloaded, otherwise starts the
// download.  src: PC_PDB_2019 0x140b6d420
void ModManager::LoadDetailedImage(Scaleform::GFx::Value& arDataObj, const char* astrContentId)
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
            arDataObj.SetMember("imageLoadState", Scaleform::GFx::Value(2u));
        } else {
            DownloadImageRequest* request = new DownloadImageRequest(kDownloadDetailedImage, astrContentId);
            request->textureName.Set(imageTextureName.GetString(), 0);
            request->size = imageSize.GetUInt();
            request->buffer = new unsigned char[imageSize.GetUInt()];
            request->_ID = DAT_145a679f0->DownloadImageAsync(imageURL.GetString(), request->buffer, request->size,
                StandardBnetCallbackFn);
            AddAsyncRequest_NoCreate(request);
            arDataObj.SetMember("imageLoadState", Scaleform::GFx::Value(1u));
        }
    }
}
}   // namespace f4m_140b6d420
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6d750
#pragma push_macro("SF_INLINE")
namespace f4m_140b6d750 {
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
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kLoadThumbnail = 0x13,
        kLoadImage = 0x14,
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
    extern BSTArray<AsyncModRequest*> DAT_145a67bd0;
    extern BSReadWriteLock DAT_145a67c00;

    // src: PC_PDB_2019 (bound names)
    DownloadedTextureData* GetDownloadedTexture(const char* name);
    void UnregisterImage(Scaleform::GFx::Value& arDataObj);
}

// Drops one use of an image's texture, and cancels the download of that image if one is waiting.
// src: PC_PDB_2019 0x140b6d750
void ModManager::UnregisterImage(Scaleform::GFx::Value& arDataObj)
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
        DAT_145a67c00.LockForWrite();
        bool found = false;
        for (BSTArray<AsyncModRequest*>::iterator it = DAT_145a67bd0.begin(); !found && it != DAT_145a67bd0.end(); ++it) {
            if ((*it)->type == kLoadThumbnail || (*it)->type == kLoadImage) {
                if (!_stricmp((*it)->contentId, textureName.GetString())) {
                    DAT_145a679f0->CancelRequest((*it)->handle);
                    found = true;
                    static_cast<ImageRequest*>(*it)->state = 4;
                }
            }
        }
        DAT_145a67c00.UnlockWrite();
    }
}
}   // namespace f4m_140b6d750
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6ddf0
#pragma push_macro("SF_INLINE")
namespace f4m_140b6ddf0 {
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
        VT_Null = 1,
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

    void SetNull() { ChangeType(VT_Null); }
    void ChangeType(ValueType type)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = type;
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
    volatile int lockValue;
};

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
    void clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {
    // The Bethesda.net service.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound name)
        void CancelRequest(uint64_t aID);
    };
}
// The Bethesda.net service object.  src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform* pinstanceS)
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;

// The game's input map.  src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 (bound name)
    void SetTextEntryMode(bool enable);
};
// The input map singleton.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* DAT_1459da210;

// A receiver of a message box's answer.  src: PC_PDB_2019 (class name)
class IMessageBoxCallback {
public:
    virtual ~IMessageBoxCallback();
};

// How a message box warns.  src: PC_PDB_2019 (enum name)
enum WARNING_TYPES {
    kWarning_ModManager = 0x14,
};

// Shows the game's message boxes.  src: PC_PDB_2019 (class name)
class MessageMenuManager {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateOKMessage(const char* title, const char* body, IMessageBoxCallback* callback, WARNING_TYPES type, bool flag);
};
// The message box singleton.  src: PC_PDB_2019 (MessageMenuManager* pinstanceS)
extern MessageMenuManager* DAT_1458d0ae8;

// How many frames a released image waits before it is freed.  src: PC_PDB_2019 (setting name)
extern SettingT<INISettingCollection> uNumFramesBeforeImageRelease;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name and layout)
    struct AsyncModRequest {
        virtual ~AsyncModRequest();
        uint64_t _ID;
    };

    // Resets the game after the mods changed, once the user confirms.  src: PC_PDB_2019 (class name); layout src:
    // reasoned (0x10 bytes)
    class ModsChanged_ConfirmResetCallback : public IMessageBoxCallback {
    public:
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        ModsChanged_ConfirmResetCallback() : answer(0) {}
        int answer;
    };

    // The menu's locks, request lists, movie values and state.  src: reasoned
    extern BSReadWriteLock DAT_145a67c00;
    extern BSReadWriteLock DAT_145a67bb0;
    extern BSTArray<AsyncModRequest*> DAT_145a67bd0;
    extern BSTArray<AsyncModRequest*> DAT_145a67be8;
    extern BSTArray<void*> DAT_145a67bb8;
    extern Scaleform::GFx::Value DAT_145a67a40;
    extern Scaleform::GFx::Value DAT_145a67a60;
    extern Scaleform::GFx::Value DAT_145a67a80;
    extern Scaleform::GFx::Value DAT_145a67aa0;
    extern Scaleform::GFx::Value DAT_145a67ac0;
    extern Scaleform::GFx::Value DAT_145a67ae0;
    extern int DAT_145a67a30;
    extern unsigned int DAT_145a67a20;
    extern unsigned int DAT_145a67a2c;
    extern bool DAT_145a67a14;

    // src: PC_PDB_2019 (bound name)
    void CloseModManager();
}

// Cancels and frees every request, drops the menu's movie values and, when the plugins changed, asks the user to
// reset the game.  src: PC_PDB_2019 0x140b6ddf0
void ModManager::CloseModManager()
{
    DAT_145a67c00.LockForWrite();
    DAT_145a67bb0.LockForWrite();
    for (BSTArray<AsyncModRequest*>::iterator it = DAT_145a67bd0.begin(), end = DAT_145a67bd0.end(); it != end; ++it) {
        DAT_145a679f0->CancelRequest((*it)->_ID);
    }
    for (BSTArray<AsyncModRequest*>::iterator it = DAT_145a67bd0.begin(), end = DAT_145a67bd0.end(); it != end; ++it) {
        delete *it;
    }
    DAT_145a67bd0.clear();
    for (BSTArray<AsyncModRequest*>::iterator it = DAT_145a67be8.begin(), end = DAT_145a67be8.end(); it != end; ++it) {
        delete *it;
    }
    DAT_145a67be8.clear();
    DAT_145a67bb8.clear();
    DAT_145a67bb0.UnlockWrite();
    DAT_145a67c00.UnlockWrite();
    DAT_145a67a80.SetNull();
    DAT_145a67a40.SetNull();
    DAT_145a67a60.SetNull();
    DAT_145a67aa0.SetNull();
    DAT_145a67ac0.SetNull();
    DAT_145a67ae0.SetNull();
    DAT_1459da210->SetTextEntryMode(false);
    DAT_145a67a30 = 0;
    DAT_145a67a20 = uNumFramesBeforeImageRelease.uValue.u;
    DAT_145a67a2c |= 0x10;
    if (DAT_145a67a14) {
        DAT_1458d0ae8->CreateOKMessage("", "$ChangedMods_ConfirmReset", new ModsChanged_ConfirmResetCallback(),
                                       kWarning_ModManager, false);
        DAT_145a67a14 = false;
    }
    DAT_145a67a2c &= ~4u;
}
}   // namespace f4m_140b6ddf0
#pragma pop_macro("SF_INLINE")
