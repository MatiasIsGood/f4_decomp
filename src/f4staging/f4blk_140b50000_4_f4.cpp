// src/f4staging/f4blk_140b50000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>

// @f4 0x140b54b80
#pragma push_macro("SF_INLINE")
namespace f4m_140b54b80 {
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

class DynamicMemoryManagementPol;
// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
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
}

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); values src: reasoned (the request type each
    // one makes)
    enum ASYNC_REQUEST_TYPE : unsigned int {
        kRequest6 = 6,
        kRequest7 = 7,
        kRequest8 = 8,
        kCategorySearch = 9,
        kRequest10 = 10,
        kRequest11 = 11,
        kRequest12 = 12,
        kBundleChildren = 13,
        kRequest14 = 14,
        kRequest15 = 15,
        kRequest16 = 16,
        kRequest17 = 17,
        kDownloadCreation = 18,
        kRequest19 = 19,
        kRequest20 = 20,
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

    // The requests that keep more for their answer.  src: PC_PDB_2019 (struct names); layouts src: reasoned (sizes
    // from the allocations)
    struct CategorySearchRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        // src: PC_PDB_2019 (bound name)
        CategorySearchRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId);
        virtual ~CategorySearchRequest();
        uint64_t pad20[4];
    };
    struct BundleChildrenRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        // src: PC_PDB_2019 (bound name)
        BundleChildrenRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId);
        virtual ~BundleChildrenRequest();
        uint64_t pad20[0x24];
    };
    struct GetCreationRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        // src: PC_PDB_2019 (bound name)
        GetCreationRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId);
        virtual ~GetCreationRequest();
        uint64_t pad20[0x24];
    };
    struct GetIntRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        GetIntRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~GetIntRequest();
        int value;
    };
    struct SavedGFxValueRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        // src: PC_PDB_2019 (bound name)
        SavedGFxValueRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, Scaleform::GFx::Value value, const char* aAffectedContent);
        virtual ~SavedGFxValueRequest();
        Scaleform::GFx::Value _Value;   // +20
    };
    struct StringStringRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        StringStringRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~StringStringRequest();
        BSString first;    // +20
        BSString second;   // +30
    };
    struct DownloadCreationRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        DownloadCreationRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~DownloadCreationRequest();
        BSString path;     // +20
    };

    // src: PC_PDB_2019 (bound names)
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    AsyncModRequest* AddAsyncRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, const char* aAffectedContent);
}

// Makes the request object that fits the request type and adds it to the pending requests; null when Bethesda.net
// did not start the request.  src: PC_PDB_2019 0x140b54b80
CreationClub::AsyncModRequest* CreationClub::AddAsyncRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, const char* aAffectedContent)
{
    if (aID == (uint64_t)-1) {
        return 0;
    }
    AsyncModRequest* request;
    switch (aType) {
    case kCategorySearch:
        request = new CategorySearchRequest(aType, aID, aAffectedContent);
        break;
    case kBundleChildren:
        request = new BundleChildrenRequest(aType, aID, aAffectedContent);
        break;
    case kRequest10:
    case kRequest11:
    case kRequest12:
    case kRequest19:
        request = new GetCreationRequest(aType, aID, aAffectedContent);
        break;
    case kRequest8:
    case kRequest16:
    case kRequest20:
        request = new GetIntRequest(aType, aID, aAffectedContent);
        break;
    case kRequest6:
        request = new SavedGFxValueRequest(aType, aID, Scaleform::GFx::Value(aAffectedContent), 0);
        break;
    case kRequest17:
        request = new StringStringRequest(aType, aID, aAffectedContent);
        break;
    case kDownloadCreation:
        request = new DownloadCreationRequest(aType, aID, aAffectedContent);
        break;
    default:
        request = new AsyncModRequest(aType, aID, aAffectedContent);
        break;
    }
    AddAsyncRequest_NoCreate(request);
    return request;
}
}   // namespace f4m_140b54b80
#pragma pop_macro("SF_INLINE")

// @f4 0x140b54f60
namespace f4m_140b54f60 {
void* AllocateDefaultAlignedBytes(size_t size);

namespace Scaleform {
namespace GFx {

// src: RTTI
// Movie value: interface, type flags and payload.
class Value {
public:
    // src: RTTI
    class ObjectInterface {
    public:
        bool FUN_1420a8060(void* object, const char* name, Value* value, bool isDisplayObject) const;
        void FUN_1420b9c80(Value* value, void* object);
    };

    Value() : objectInterface(0), type(0) {}
    ~Value()
    {
        if (HasManagedPayload())
            objectInterface->FUN_1420b9c80(this, data);
    }

    bool HasManagedPayload() const { return (type >> 6) & 1; }
    bool IsDisplayObjectType() const { return (type & 0x8f) == 10; }
    bool FindMember(const char* name, Value* value) const
    {
        return objectInterface->FUN_1420a8060(data, name, value, IsDisplayObjectType());
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* data;
    uint64_t unk18;
};

}  // namespace GFx
}  // namespace Scaleform

namespace BSPlatform {
enum BNetResult {
};
class BSCreation;
}  // namespace BSPlatform

void FUN_140b4b860(BSPlatform::BNetResult result, uint64_t handle, const BSPlatform::BSCreation& creation);

// std::function storage holding a plain function pointer callback.
struct CreationCallback {
    const void* const* vtable;
    void (*function)(BSPlatform::BNetResult, uint64_t, const BSPlatform::BSCreation&);
    void* unused;
    CreationCallback* impl;
};

extern const void* DAT_142d20158[];

struct BNetService {
    uint64_t FUN_1425750f0(const char* name, CreationCallback* callback);
};

extern BNetService* DAT_145a679f0;
extern Scaleform::GFx::Value DAT_145a67660;

// Creation record embedded in the request; built by its own constructor.
struct CreationInfo {
    void FUN_14256e890();

    uint64_t unk00[0x21];
};

extern const void* DAT_142d1f520[];
// The ".manifest" extension text.
extern const char DAT_142d1f8a8[];

struct RequestState {
    void Clear()
    {
        unk00 = 0;
        unk08 = 0;
    }

    uint64_t unk00;
    uint32_t unk08;
};

namespace CreationClub {

// src: RTTI
struct GetCreationRequest {
    const void* const* vtable;
    uint64_t handle;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    RequestState state;
    CreationInfo info;
    int32_t creationId;
};

}  // namespace CreationClub

void FUN_140b54a80(CreationClub::GetCreationRequest* request);

// Copies length characters of source into the buffer as a terminated string.
inline void CopyString(char* buffer, const char* source, size_t length)
{
    strncpy_s(buffer, length + 1, source, length);
}

// Closure of the per-file visitor: name buffer and the "request sent" flag.
struct ManifestVisitor {
    char* buffer;
    bool* requested;

    int FUN_140b54f60(const char* path) const;
};

// For "<name>-<id>.manifest" files without a matching movie member, requests the creation.
int ManifestVisitor::FUN_140b54f60(const char* path) const
{
    Scaleform::GFx::Value member;
    const char* name = strrchr(path, '/') + 1;
    const char* dash = strchr(name, '-');
    const char* extension = strrchr(path, '.');
    buffer[0] = '\0';
    if (dash && extension && _stricmp(extension, DAT_142d1f8a8) == 0) {
        CopyString(buffer, name, dash - name);
        if (!DAT_145a67660.FindMember(buffer, &member)) {
            CreationCallback callback;
            callback.vtable = DAT_142d20158;
            callback.function = FUN_140b4b860;
            callback.impl = &callback;
            uint64_t handle = DAT_145a679f0->FUN_1425750f0(buffer, &callback);
            if (handle != static_cast<uint64_t>(-1)) {
                void* memory = AllocateDefaultAlignedBytes(sizeof(CreationClub::GetCreationRequest));
                CreationClub::GetCreationRequest* request;
                if (memory) {
                    request = static_cast<CreationClub::GetCreationRequest*>(memory);
                    request->handle = handle;
                    request->unk10 = 0x13;
                    request->unk14 = 0x145;
                    request->unk18 = 0;
                    request->vtable = DAT_142d1f520;
                    request->state.Clear();
                    request->info.FUN_14256e890();
                } else {
                    request = 0;
                }
                FUN_140b54a80(request);
                if (request) {
                    CopyString(buffer, dash + 1, extension - dash - 1);
                    request->creationId = atoi(buffer);
                }
            }
            *requested = true;
        }
    }
    return 1;
}
}   // namespace f4m_140b54f60
