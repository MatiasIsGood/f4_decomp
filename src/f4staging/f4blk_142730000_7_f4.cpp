// src/f4staging/f4blk_142730000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x142737720
namespace f4m_142737720 {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

struct BSIntrusiveRefCounted
{
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = aRhs.pPtr;
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

namespace BSScript
{
    class ErrorLogger;
    struct IMemoryPagePolicy;

    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
    };

    class ObjectTypeInfo : public IComplexType
    {
    public:
        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo> pParentTypeInfo;
    };

    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        // Whether the handle refers to an object of the given type id (name guessed).
        virtual bool HandleMatchesType(uint32_t auiTypeID, unsigned __int64 auiHandle) const = 0;
        virtual void UnknownVirtual10() = 0;   // slots 2-5: not used here
        virtual void UnknownVirtual18() = 0;
        virtual void UnknownVirtual20() = 0;
        virtual void UnknownVirtual28() = 0;
        // The handle value that refers to no object (name guessed).
        virtual unsigned __int64 GetNullHandle() const = 0;
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void UnknownVirtual08();   // slots 1-7: not used here
        virtual void UnknownVirtual10();
        virtual void UnknownVirtual18();
        virtual void UnknownVirtual20();
        virtual void UnknownVirtual28();
        virtual void UnknownVirtual30();
        virtual void UnknownVirtual38();
        virtual bool GetScriptObjectType(const BSFixedString& asTypeName, BSTSmartPointer<ObjectTypeInfo>& arTypeInfo) = 0;
        virtual void UnknownVirtual48();   // slots 9-11: not used here
        virtual void UnknownVirtual50();
        virtual void UnknownVirtual58();
        // Looks the script type name up in the type-id table (name guessed).
        virtual bool GetTypeIDForType(const BSFixedString& asTypeName, uint32_t& auiTypeID) = 0;
    };

    class IVMObjectBindInterface
    {
    public:
        virtual ~IVMObjectBindInterface();
        virtual void UnknownVirtual08();   // slot 1: not used here
        virtual bool TypeCanBeBound(const BSFixedString& asObjType, unsigned __int64 auiCObjHandle) = 0;
    };

    namespace Internal
    {
        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface
        {
        public:
            virtual bool GetScriptObjectType(const BSFixedString& asTypeName, BSTSmartPointer<ObjectTypeInfo>& arTypeInfo);
            virtual bool GetTypeIDForType(const BSFixedString& asTypeName, uint32_t& auiTypeID);
            virtual bool TypeCanBeBound(const BSFixedString& asObjType, unsigned __int64 auiCObjHandle);

            uint64_t uiUnknown18;   // other bases: not used here
            uint64_t uiUnknown20;
            uint64_t uiUnknown28;
            uint64_t uiUnknown30;
            uint64_t uiUnknown38;
            uint64_t uiUnknown40;
            uint64_t uiUnknown48;
            uint64_t uiUnknown50;
            uint64_t uiUnknown58;
            uint64_t uiUnknown60;
            uint64_t uiUnknown68;
            uint64_t uiUnknown70;
            uint64_t uiUnknown78;
            ErrorLogger& rkErrorLogger;
            IMemoryPagePolicy& rkMemoryPagePolicy;
            IObjectHandlePolicy& rkHandlePolicy;
        };
    }
}

// src: PC_PDB_2019 0x142737720
bool BSScript::Internal::VirtualMachine::TypeCanBeBound(const BSFixedString& asObjType, unsigned __int64 auiCObjHandle)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(22), false, 0, 0);
    bool bCanBind = false;
    if (auiCObjHandle != rkHandlePolicy.GetNullHandle())
    {
        BSTSmartPointer<ObjectTypeInfo> pobjType;
        if (GetScriptObjectType(asObjType, pobjType) && pobjType)
        {
            bool bFound = false;
            while (pobjType && !bFound)
            {
                uint32_t uitypeID = 0;
                if (GetTypeIDForType(pobjType->sName, uitypeID))
                {
                    bFound = true;
                    bCanBind = rkHandlePolicy.HandleMatchesType(uitypeID, auiCObjHandle);
                }
                pobjType = pobjType->pParentTypeInfo;
            }
        }
    }
    else
    {
        bCanBind = true;
    }
    return bCanBind;
}
}   // namespace f4m_142737720

// @f4 0x1427378a0
namespace f4m_1427378a0 {
// src: PC_PDB_2019 0x1427378a0

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct ScopedMemoryContext
{
    ScopedMemoryContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->iRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pPtr && !_InterlockedDecrement(&pPtr->iRefCount))
            delete pPtr;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        if (rhs.pPtr != pPtr) {
            T* pOld = pPtr;
            pPtr = rhs.pPtr;
            if (pPtr)
                _InterlockedIncrement(&pPtr->iRefCount);
            if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
                delete pOld;
        }
        return *this;
    }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSScript
{
    namespace Internal
    {
        class VirtualMachine;
    }

    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        long iRefCount;                                                       // 08
        BSFixedString kName;                                                    // 10
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spParent;  // 18
    };

    class Object
    {
        friend class Internal::VirtualMachine;

        void SetHandle(uint64_t auiHandle);

    public:

        uint32_t uiUnknown00;                                                   // 00
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spType;    // 08
    };

    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(uint32_t auiTypeID, uint64_t auiHandle) const = 0;
        virtual void VirtualSlot02() = 0;
        virtual void VirtualSlot03() = 0;
        virtual void VirtualSlot04() = 0;
        virtual void VirtualSlot05() = 0;
        virtual uint64_t EmptyHandle() const = 0;
    };

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void VirtualSlot10();
        virtual void VirtualSlot11();
        virtual bool GetTypeIDForScriptObject(const BSFixedString& akName, uint32_t& auiTypeID) const;

        long iRefCount;                                                       // 08
    };

    class IVMObjectBindInterface
    {
    public:
        virtual ~IVMObjectBindInterface();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void BindObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apObj, uint64_t auiCObjHandle, bool abLoadedFromDisk) = 0;
        virtual void HandleLoadedBinding(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apObj, uint64_t auiCObjHandle, bool abLoadedFromDisk) = 0;
    };

    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
    };

    class IVMDebugInterface
    {
    public:
        virtual ~IVMDebugInterface();
    };

    struct StatsEvent;
    class ErrorLogger;
    class IMemoryPagePolicy;
}

// The sinks of an event source (layout of BSTArray<BSTEventSink<T>*>).
struct EventSinkArrayAllocator
{
    void* pBuffer;          // 00
    uint32_t uiCapacity;    // 08
};

struct EventSinkArray
{
    EventSinkArrayAllocator kAllocator;     // 00
    uint32_t uiSize;                        // 10
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock kLock;                       // 00
    EventSinkArray kSinks;                  // 08
    EventSinkArray kPendingRegisters;       // 20
    EventSinkArray kPendingUnregisters;     // 38
    bool bNotifying;                        // 50
};

namespace BSScript
{
    namespace Internal
    {
        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface, public IVMDebugInterface, public BSTEventSource<StatsEvent>
        {
        public:
            virtual void BindObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apObj, uint64_t auiCObjHandle, bool abLoadedFromDisk);
            virtual void HandleLoadedBinding(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apObj, uint64_t auiCObjHandle, bool abLoadedFromDisk);

            ErrorLogger& rkErrorLogger;                                         // 80
            IMemoryPagePolicy& rkMemoryPagePolicy;                              // 88
            IObjectHandlePolicy& rkHandlePolicy;                                // 90
        };

        void VirtualMachine::BindObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apObj, uint64_t auiCObjHandle, bool abLoadedFromDisk)
        {
            if (apObj) {
                ScopedMemoryContext kContext(0x16);
                HandleLoadedBinding(apObj, auiCObjHandle, abLoadedFromDisk);

                BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spType;
                spType = apObj->spType;
                bool bBound = false;
                while (spType && !bBound) {
                    uint32_t uitypeID = 0;
                    if (GetTypeIDForScriptObject(spType->kName, uitypeID))
                        bBound = rkHandlePolicy.HandleIsType(uitypeID, auiCObjHandle);
                    spType = spType->spParent;
                }
                if (!bBound)
                    apObj->SetHandle(rkHandlePolicy.EmptyHandle());
            }
        }
    }
}
}   // namespace f4m_1427378a0
