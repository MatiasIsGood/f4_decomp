// src/f4staging/f4blk_140b40000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include <type_traits>

// @f4 0x140b4c350
namespace f4m_140b4c350 {
struct GFxObjectInterface;
struct GFxValue;

bool FUN_1420b1d20(GFxObjectInterface* objectInterface, void* object, GFxValue* result, const char* name,
                   const GFxValue* args, uint64_t argCount, bool isDisplayObject) throw();
void FUN_1420b9c80(GFxObjectInterface* objectInterface, GFxValue* value, const void* data) throw();

// Scaleform value: interface pointer, type tag (bit 6 marks managed values) and data.
struct GFxValue
{
    enum
    {
        kType_Null = 1,
        kType_String = 6,
        kType_DisplayObject = 10,
        kTypeMask = 0x8f,
        kManagedBit = 0x40,
    };

    GFxObjectInterface* objectInterface;  // 0x00
    uint32_t type;                        // 0x08
    const void* data;                     // 0x10

    GFxValue(const char* string) : objectInterface(0), type(kType_String), data(string) {}
    ~GFxValue()
    {
        if (IsManaged())
            FUN_1420b9c80(objectInterface, this, data);
    }

    uint32_t GetType() const { return type & kTypeMask; }
    bool IsManaged() const { return (type >> 6) & 1; }
    bool IsDisplayObject() const { return GetType() == kType_DisplayObject; }

    bool Invoke(const char* name, GFxValue* result, const GFxValue* args, uint64_t argCount)
    {
        return FUN_1420b1d20(objectInterface, (void*)data, result, name, args, argCount, IsDisplayObject());
    }
};

extern GFxValue DAT_145a67620;

// Calls ShowSpinner on the global movie object with the given text, when the object is set.
void FUN_140b4c350(const char* text)
{
    if (DAT_145a67620.GetType() > GFxValue::kType_Null)
    {
        GFxValue argument(text);
        DAT_145a67620.Invoke("ShowSpinner", 0, &argument, 1);
    }
}
}   // namespace f4m_140b4c350

// @f4 0x140b4c8e0
namespace f4m_140b4c8e0 {
extern char DAT_142c4bb83[];        // the empty string a null string falls back to
extern const char DAT_142d1f6b4[];  // "_STEAM"
extern const char DAT_142d1f6c0[];  // "CClubMenu.AsyncRequestHandler: Did not handle: %s [ART: %u]"
extern const char DAT_142d1f700[];  // "BackToLogin"
extern const char DAT_142d1f710[];  // "ShowLoginScreen_AfterFailure"

extern const char* FUN_142576d70(int aResult) throw();
extern void FUN_142576cb0(unsigned int auLevel, unsigned __int64 auType, __int64 aResult, const char* apFormat,
                          const char* apMessage, unsigned int auType2) throw();
extern void FUN_142572dd0(void* apPlatform) throw();
extern void FUN_142576a50(void* apPlatform, __int64 auiRequestID) throw();
extern void FUN_141b109b0(BSReadWriteLock* apLock) throw();
extern void FUN_141b10c00(BSReadWriteLock* apLock) throw();
extern void FUN_140044040(void* apString, const char* apSource, unsigned int auiLength) throw();
extern void* FUN_14006e150(void* apString, const char* apSource) throw();
extern bool FUN_1420b1d20(void* apObjectInterface, void* apData, void* apMovie, const char* apMethod, void* apArgs,
                          unsigned __int64 auiNumArgs, bool abIsDisplayObject) throw();
extern void FUN_1420b9c80(void* apObjectInterface, void* apValue, void* apData) throw();

namespace BSPlatform
{
// src: PDB 1.10.155
enum BNetResult
{
    kBNetResult_None = 0
};
}

namespace CreationClub
{
// src: PDB 1.10.155
enum ASYNC_REQUEST_TYPE : unsigned int
{
    kAsyncRequest_None = 0
};
}

namespace Scaleform
{
namespace GFx
{

// A Scaleform value: a managed payload plus its type. Q5: not in the shared headers yet.
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_String = 6,
        VT_DisplayObject = 0xA
    };

    union ValueUnion
    {
        const char* pString;
        void* pData;
    };

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsDisplayObject() const { return (Type & 0x8F) == VT_DisplayObject; }

    void SetString(const char* apString)
    {
        pObjectInterface = 0;
        Type = VT_String;
        mValue.pString = apString;
    }

    void ReleaseManagedValue()
    {
        FUN_1420b9c80(pObjectInterface, this, mValue.pData);
        pObjectInterface = 0;
    }

    void SetUndefined()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool Invoke(const char* apMethod, Value* apArgs, unsigned __int64 auiNumArgs)
    {
        return FUN_1420b1d20(pObjectInterface, mValue.pData, 0, apMethod, apArgs, auiNumArgs, IsDisplayObject());
    }

    void* pObjectInterface;
    unsigned int Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

}
}

// src: reasoned
class DynamicMemoryManagementPol;

// The engine's heap-backed string, BSStringT<char,-1,DynamicMemoryManagementPol>.
// Q5: not in the shared headers yet.
template <class T, int N, class Pol>
class BSStringT;

template <class T, class Pol>
class BSStringT<T, -1, Pol>
{
public:
    const T* c_str() const throw() { return pString ? pString : reinterpret_cast<const T*>(DAT_142c4bb83); }

    void Set(const T* apSource, unsigned int auiLength) throw() { FUN_140044040(this, apSource, auiLength); }
    BSStringT& operator+=(const T* apSource) throw()
    {
        FUN_14006e150(this, apSource);
        return *this;
    }

    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// A request still in flight; the array owns it and the platform holds its handle.
// src: reasoned
class AsyncRequest
{
public:
    virtual ~AsyncRequest();

    __int64 uiRequestID;
};

// src: reasoned
struct RequestArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Scaleform::GFx::Value DAT_145a67600;  // CreationClub::ManagerObj
extern Scaleform::GFx::Value DAT_145a67620;  // CreationClub::LoginObj
extern int DAT_145a675d0;                    // CreationClub::ModDataInitState
extern unsigned char DAT_145a675b6;          // CreationClub::bDeletingMod

extern RequestArray DAT_145a67838;           // CreationClub::QueuedDownloads
extern RequestArray DAT_145a67850;           // CreationClub::AsyncRequestLog
extern RequestArray DAT_145a67868;           // CreationClub::PendingRequests
extern RequestArray DAT_145a67890;

extern BSReadWriteLock DAT_145a67880;        // CreationClub::AsyncLogLock
extern BSReadWriteLock DAT_145a67888;        // CreationClub::LoadImageLock
extern void* DAT_145a679f0;                  // BSPlatform::BSBethesdaPlatform::QInstance()

struct ValueIterator
{
    Scaleform::GFx::Value** pCurrent;

    bool operator!=(const ValueIterator& other) const { return pCurrent != other.pCurrent; }
    ValueIterator& operator++() { ++pCurrent; return *this; }
    Scaleform::GFx::Value* operator*() const { return *pCurrent; }
};

namespace CreationClub
{
// src: PC_PDB_2019 0x140b4c8e0
void ReturnToLoginAfterFailure(BSPlatform::BNetResult aResult, ASYNC_REQUEST_TYPE aType)
{
    const char* pBnetResult = FUN_142576d70(aResult);
    BSStringT<char, -1, DynamicMemoryManagementPol> pBnetResultString;
    pBnetResultString.pString = 0;
    pBnetResultString.sLen = 0;
    pBnetResultString.sMaxLen = 0;
    pBnetResultString.Set(pBnetResult, 0);
    if (aResult == 149 && aType == 4)
        pBnetResultString += DAT_142d1f6b4;

    char* pString = pBnetResultString.pString;
    FUN_142576cb0(2, aType, aResult, DAT_142d1f6c0, pString ? pString : DAT_142c4bb83, aType);

    Scaleform::GFx::Value errorString;
    DAT_145a67600.Invoke(DAT_142d1f700, 0, 0);
    errorString.SetString(pString ? pString : DAT_142c4bb83);
    DAT_145a67620.Invoke(DAT_142d1f710, &errorString, 1);

    DAT_145a675d0 = 0;
    DAT_145a675b6 = 0;
    FUN_141b109b0(&DAT_145a67880);
    FUN_141b109b0(&DAT_145a67888);

    // Cancels the requests still in flight, then deletes them.
    AsyncRequest** pCancelBuffer = (AsyncRequest**)DAT_145a67850.allocator.data;
    unsigned int uiCancelCount = DAT_145a67850.base.size;
    AsyncRequest** pCancelBegin = !uiCancelCount ? 0 : pCancelBuffer;
    AsyncRequest** pCancelEnd = !uiCancelCount ? 0 : pCancelBuffer + uiCancelCount;
    while (pCancelBegin != pCancelEnd)
    {
        FUN_142576a50(DAT_145a679f0, (*pCancelBegin)->uiRequestID);
        ++pCancelBegin;
    }

    AsyncRequest** pDeleteBuffer = (AsyncRequest**)DAT_145a67850.allocator.data;
    unsigned int uiDeleteCount = DAT_145a67850.base.size;
    AsyncRequest** pDeleteBegin = !uiDeleteCount ? 0 : pDeleteBuffer;
    AsyncRequest** pDeleteEnd = !uiDeleteCount ? 0 : pDeleteBuffer + uiDeleteCount;
    while (pDeleteBegin != pDeleteEnd)
    {
        AsyncRequest* pRequest = *pDeleteBegin;
        if (pRequest)
            delete pRequest;
        ++pDeleteBegin;
    }
    if (DAT_145a67850.allocator.data)
    {
        DAT_145a67850.allocator.Deallocate();
        DAT_145a67850.base.size = 0;
    }

    AsyncRequest** pPendingBuffer = (AsyncRequest**)DAT_145a67868.allocator.data;
    unsigned int uiPendingCount = DAT_145a67868.base.size;
    AsyncRequest** pPendingBegin = !uiPendingCount ? 0 : pPendingBuffer;
    AsyncRequest** pPendingEnd = !uiPendingCount ? 0 : pPendingBuffer + uiPendingCount;
    while (pPendingBegin != pPendingEnd)
    {
        AsyncRequest* pRequest = *pPendingBegin;
        if (pRequest)
            delete pRequest;
        ++pPendingBegin;
    }
    if (DAT_145a67868.allocator.data)
    {
        DAT_145a67868.allocator.Deallocate();
        DAT_145a67868.base.size = 0;
    }

    Scaleform::GFx::Value** pValueBuffer = (Scaleform::GFx::Value**)DAT_145a67838.allocator.data;
    unsigned int uiValueCount = DAT_145a67838.base.size;
    ValueIterator itBegin;
    itBegin.pCurrent = !uiValueCount ? 0 : pValueBuffer;
    Scaleform::GFx::Value** pValueEnd = !uiValueCount ? 0 : pValueBuffer + uiValueCount;
    while (itBegin.pCurrent != pValueEnd)
    {
        Scaleform::GFx::Value* pValue = *itBegin;
        if (pValue)
        {
            pValue->SetUndefined();
            MemoryManager::Instance().Deallocate(pValue, false);
        }
        ++itBegin;
    }
    if (DAT_145a67838.allocator.data)
    {
        DAT_145a67838.allocator.Deallocate();
        DAT_145a67838.base.size = 0;
    }

    if (DAT_145a67890.allocator.data)
    {
        DAT_145a67890.allocator.Deallocate();
        DAT_145a67890.base.size = 0;
    }

    FUN_142572dd0(DAT_145a679f0);
    FUN_141b10c00(&DAT_145a67888);
    FUN_141b10c00(&DAT_145a67880);

    errorString.SetUndefined();
    if (pString)
        MemoryManager::Instance().Deallocate(pString, false);
}
}
}   // namespace f4m_140b4c8e0

// @f4 0x140b4cd50
namespace f4m_140b4cd50 {
namespace BSPlatform
{
    // src: PC_PDB_2019 class name. The search results use the creation's string key.
    class BSCreation
    {
        // Opaque portions of the record surround the script key.
        std::aligned_storage<0x98, 8>::type leadingData;

    public:
        const char* scriptKey;  // src: reasoned from the member lookup.

    private:
        std::aligned_storage<0x68, 8>::type trailingData;
    };
}

namespace Scaleform
{
    namespace GFx
    {
        // src: PC_PDB_2019 class layout and member names.
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                bool GetMember(void* object, const char* name, Value* result, bool isDisplayObject) const;
                void ObjectRelease(Value* value, void* object);
                bool PushBack(void* array, const Value& value);
            };

            enum ValueType : unsigned int
            {
                VT_Undefined = 0,
                VT_DisplayObject = 10,
                VT_TypeMask = 0x8F
            };

            union ValueUnion
            {
                void* pObject;
            };

            void ReleaseManagedValue()
            {
                if (static_cast<unsigned char>(Type >> 6) & 1)
                    pObjectInterface->ObjectRelease(this, mValue.pObject);
            }

            bool IsDisplayObject() const { return (Type & VT_TypeMask) == VT_DisplayObject; }

            bool GetMember(const char* name, Value* result) const
            {
                return pObjectInterface->GetMember(mValue.pObject, name, result, IsDisplayObject());
            }

            bool PushBack(const Value& value)
            {
                return pObjectInterface->PushBack(mValue.pObject, value);
            }

            ObjectInterface* pObjectInterface;
            ValueType Type;
            ValueUnion mValue;
            uint64_t DataAux;
        };
    }
}

// The script object that holds creation data keyed by creation name.
extern Scaleform::GFx::Value DAT_145a67660;

namespace CreationClub
{
    // src: PC_PDB_2019 0x140b4df00
    void AddCreationInfoToMap(const BSPlatform::BSCreation& creation);

    // src: PC_PDB_2019 0x140b4cd50
    void AddDataEntries(BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>& arSearchResults,
                        Scaleform::GFx::Value& arEntryArray)
    {
        typedef BSPlatform::BSCreation Creation;
        Scaleform::GFx::Value newObject;
        for (Creation* creation = arSearchResults.size == 0 ? 0 : static_cast<Creation*>(arSearchResults.data);
             creation != (arSearchResults.size == 0 ? 0 : static_cast<Creation*>(arSearchResults.data) + arSearchResults.size);
             ++creation)
        {
            AddCreationInfoToMap(*creation);

            // Q14: Read the lookup receiver before initializing its output value.
            void* object = DAT_145a67660.mValue.pObject;
            Scaleform::GFx::Value::ObjectInterface* objectInterface = DAT_145a67660.pObjectInterface;
            newObject.pObjectInterface = 0;
            newObject.Type = Scaleform::GFx::Value::VT_Undefined;
            const char* name = creation->scriptKey;
            if (!name)
                name = "";
            objectInterface->GetMember(object, name, &newObject, DAT_145a67660.IsDisplayObject());
            if (DAT_145a67660.GetMember(creation->scriptKey ? creation->scriptKey : "", &newObject))
                arEntryArray.PushBack(newObject);
            newObject.ReleaseManagedValue();
        }
    }
}
}   // namespace f4m_140b4cd50
