// src/f4staging/f4blk_140b50000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140b5a580
namespace f4m_140b5a580 {
// src: PC_PDB_2019 0x140b5a580
// Game/Interface/Menus/CreationClubMenu.cpp

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void FUN_141b10fd0(BSTArrayHeapAllocator* pAllocator);
void FUN_141b10d00(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
    }
};

namespace BSPlatform
{
    struct BSCreation;
}

namespace CreationClub
{
    enum ASYNC_REQUEST_TYPE
    {
    };

    // Layout from its subclasses' constructors; member names are placeholders (the real ones are not known).
    struct AsyncModRequest
    {
        AsyncModRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char* aAffectedContent)
            : uiID(aID), eType(aType), uiStatus(0x145), pAffectedContent(aAffectedContent)
        {
        }
        virtual ~AsyncModRequest();

        unsigned __int64 uiID;
        ASYNC_REQUEST_TYPE eType;
        unsigned int uiStatus;
        const char* pAffectedContent;
    };

    struct CreationListRequest : public AsyncModRequest
    {
        CreationListRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char* aAffectedContent);
        virtual ~CreationListRequest();

        BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> _ReturnedContentList;
    };

    struct CategorySearchRequest : public CreationListRequest
    {
        CategorySearchRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char* aAffectedContent);
        virtual ~CategorySearchRequest();

        unsigned int _QueriedCategory;
    };

    inline CreationListRequest::CreationListRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char* aAffectedContent)
        : AsyncModRequest(aType, aID, aAffectedContent)
    {
    }

    CategorySearchRequest::CategorySearchRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char* aAffectedContent)
        : CreationListRequest(aType, aID, aAffectedContent), _QueriedCategory(0)
    {
    }
}
}   // namespace f4m_140b5a580

// @f4 0x140b5a600
namespace f4m_140b5a600 {
// src: PC_PDB_2019 0x140b5a600
// Game/Interface/Menus/CreationClubMenu.cpp

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void FUN_141b10fd0(BSTArrayHeapAllocator* pAllocator);
void FUN_141b10d00(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
    }
};

namespace BSPlatform
{
    struct BSCreation;
}

namespace CreationClub
{
    enum ASYNC_REQUEST_TYPE
    {
    };

    // Layout from its subclasses' constructors; member names are placeholders (the real ones are not known).
    struct AsyncModRequest
    {
        AsyncModRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char* aAffectedContent)
            : uiID(aID), eType(aType), uiStatus(0x145), pAffectedContent(aAffectedContent)
        {
        }
        virtual ~AsyncModRequest();

        unsigned __int64 uiID;
        ASYNC_REQUEST_TYPE eType;
        unsigned int uiStatus;
        const char* pAffectedContent;
    };

    struct CreationListRequest : public AsyncModRequest
    {
        CreationListRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char* aAffectedContent);
        virtual ~CreationListRequest();

        BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> _ReturnedContentList;
    };

    struct CategorySearchRequest : public CreationListRequest
    {
        CategorySearchRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char* aAffectedContent);
        virtual ~CategorySearchRequest();

        unsigned int _QueriedCategory;
    };

    CreationListRequest::CreationListRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char* aAffectedContent)
        : AsyncModRequest(aType, aID, aAffectedContent)
    {
    }
}
}   // namespace f4m_140b5a600

// @f4 0x140b5a7a0
#pragma push_macro("SF_INLINE")
namespace f4m_140b5a7a0 {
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



namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };
}

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {};

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : handle(handle), type(type), result(BSPlatform::kResultPending), contentId(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        BSPlatform::BNetResult result;
        const char* contentId;
    };

    // A request that keeps a movie value for its answer.  src: PC_PDB_2019 (class name); layout src: reasoned
    struct SavedGFxValueRequest : AsyncModRequest {
        // src: PC_PDB_2019 (bound name)
        SavedGFxValueRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, Scaleform::GFx::Value value, const char* aAffectedContent);
        virtual ~SavedGFxValueRequest();
        Scaleform::GFx::Value _Value;   // +20
    };
}

// Makes the request and keeps a copy of the movie value.  src: PC_PDB_2019 0x140b5a7a0
CreationClub::SavedGFxValueRequest::SavedGFxValueRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, Scaleform::GFx::Value value,
                                                   const char* aAffectedContent)
    : AsyncModRequest(aType, aID, aAffectedContent), _Value(value)
{
}
}   // namespace f4m_140b5a7a0
#pragma pop_macro("SF_INLINE")
