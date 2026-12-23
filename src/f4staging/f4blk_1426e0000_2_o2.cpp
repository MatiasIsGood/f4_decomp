// src/f4staging/f4blk_1426e0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x1426e2070
namespace f4m_1426e2070 {
extern "C" int FUN_14259b6d0(const char*, const char*);

struct Result {
    int value;
    uint8_t valid;
};

struct Scratch {
    volatile int v;
    int a;
    int b;
    int c;
};

void* FUN_1426e2070(Result* result, const char* ref)
{
    Scratch scratch;
    scratch.v = 0;

    int cmp = FUN_14259b6d0(ref, "ENTITLEMENT_BY_BUSINESS");
    if (cmp == 0) {
        result->valid = 1;
        (&result->value)[0] = cmp;
        return result;
    }

    cmp = FUN_14259b6d0(ref, "ENTITLEMENT_BY_ID");
    if (cmp == 0) {
        result->valid = 1;
        (&result->value)[0] = 0;
        return result;
    }

    cmp = FUN_14259b6d0(ref, "CURRENCY");
    if (cmp == 0) {
        result->valid = 1;
        (&result->value)[0] = 1;
        return result;
    }

    result->valid = 0;
    return result;
}
}   // namespace f4m_1426e2070

// @f4 0x1426e2110
namespace f4m_1426e2110 {
struct Slot_1426e2110 {
    void* handler;
    char pad08[0xb8];
};
extern Slot_1426e2110 DAT_14671cd50[32];

// 0 when slot index (0-31) of the table at 0x14671cd50 has a handler, otherwise 10.
uint32_t FUN_1426e2110(int32_t index)
{
    if (static_cast<uint32_t>(index) <= 31 && DAT_14671cd50[index].handler) {
        return 0;
    }
    return 10;
}
}   // namespace f4m_1426e2110

// @f4 0x1426e2140
namespace f4m_1426e2140 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430797d0[];
}

void FUN_1426e2140(void* self)
{
    *(void**)self = DAT_1430797d0;
}
}   // namespace f4m_1426e2140

// @f4 0x1426e2160
namespace f4m_1426e2160 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430797e8[];
}

void FUN_1426e2160(void* self)
{
    *(void**)self = DAT_1430797e8;
}
}   // namespace f4m_1426e2160

// @f4 0x1426e2180
namespace f4m_1426e2180 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Obj_26e2180 {
    void* vtbl;
    uint8_t unk08[0x10];
    BSSpinLock lock;
    uint8_t unk20[8];
    uint8_t sub[8];
};

extern uint8_t DAT_142d923c8;
extern uint8_t DAT_141382d00;
extern "C" void __fastcall FUN_1426e78a0(void* sub, uint64_t* tmp, uint8_t flag);
extern "C" void __fastcall FUN_14137aec0(void* sub, void* fn, uint8_t flag);

void __fastcall target_1426e2180(Obj_26e2180* self) {
    self->vtbl = &DAT_142d923c8;
    {
        LockGuard guard(&self->lock);
        uint64_t tmp;
        FUN_1426e78a0(self->sub, &tmp, 1);
    }
    FUN_14137aec0(self->sub, &DAT_141382d00, 1);
}
}   // namespace f4m_1426e2180

// @f4 0x1426e29d0
namespace f4m_1426e29d0 {
// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& arResult, unsigned __int64 auiData, unsigned int auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount
{
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::BoundScript: BSIntrusiveRefCounted first, reduced)
    class BoundScript
    {
    public:
        long iRefCount;   // 00
    };

    // src: PC_PDB_2019 (BSScript::IObjectHandlePolicy, reduced)
    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();                                                         // 00
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 ahHandle) const;        // 01
        virtual bool GetHandleType(unsigned __int64 ahHandle, unsigned int& arType) const;       // 02
        virtual bool IsHandleLoaded(unsigned __int64 ahHandle) const;                           // 03
        virtual bool IsHandleObjectAvailable(unsigned __int64 ahHandle) const;                  // 04
        virtual bool Unk_05(unsigned __int64 ahHandle);                                          // 05
        virtual unsigned __int64 EmptyHandle() const;                                            // 06
    };

    // src: PC_PDB_2019 (BSScript::IVirtualMachine, reduced)
    class IVirtualMachine
    {
    public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
        virtual IObjectHandlePolicy& GetObjectHandlePolicy();   // 33
    };
}

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arPtr) : pPtr(arPtr.pPtr)
    {
        if (arPtr.pPtr)
            _InterlockedIncrement(&arPtr.pPtr->iRefCount);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arPtr) throw();

    T* pPtr;
};

typedef BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> BoundScriptPtr;

// BSTSmartPointer<BoundScript>::`scalar deleting destructor'
void* FUN_141324470(BoundScriptPtr* apPtr, unsigned int auiFlags) throw();

// src: PC_PDB_2019 (BSTSmallSharedArray<T>): one inline element or a shared buffer.
template <class T>
class BSTSmallSharedArray
{
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1)
            FUN_141324470(&Local(), 0);
    }
    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& arArray)
    {
        if (arArray.uiSize == 1)
        {
            if (uiSize == 1)
                Local() = arArray.Local();
            else
                new (&Local()) T(arArray.Local());
        }
        else
        {
            if (uiSize == 1)
                FUN_141324470(&Local(), 0);
            pBuffer = arArray.pBuffer;
        }
        uiSize = arArray.uiSize;
        return *this;
    }
    unsigned int GetSize() const { return uiSize; }

    unsigned int uiSize;    // 00
    void* pBuffer;          // 08 (or the single element, in place)

    T& Local() { return *reinterpret_cast<T*>(&pBuffer); }
    const T& Local() const { return *reinterpret_cast<const T*>(&pBuffer); }
};

typedef BSTSmallSharedArray<BoundScriptPtr> BoundScriptArray;

// src: PC_PDB_2019 (BSTScatterTableEntry<unsigned __int64, BoundScriptArray>)
struct AttachedScriptsEntry
{
    unsigned __int64 key;            // 00
    BoundScriptArray value;          // 08
    AttachedScriptsEntry* pNext;     // 18
};

// src: PC_PDB_2019 (BSTHashMap<unsigned __int64, BSTSmallSharedArray<...>>, reduced)
struct AttachedScriptsMap
{
    __forceinline bool GetAt(unsigned __int64 auiKey, BoundScriptArray& arValue) const
    {
        AttachedScriptsEntry* pEntry = find(auiKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    __forceinline AttachedScriptsEntry* find(unsigned __int64 auiKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        AttachedScriptsEntry* pResult = 0;
        if (pEntries)
        {
            AttachedScriptsEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == auiKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    unsigned __int64 unk00;            // 00
    unsigned int unk08;                // 08
    unsigned int uiCapacity;           // 0c
    unsigned int uiFree;               // 10
    unsigned int uiLastFree;           // 14
    AttachedScriptsEntry* pSentinel;   // 18
    void* pAllocatorData;              // 20
    AttachedScriptsEntry* pEntries;    // 28
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::ObjectBindPolicy, reduced)
    class ObjectBindPolicy
    {
    public:
        virtual ~ObjectBindPolicy();
        bool HasBoundInfo(unsigned __int64 auiCObjHandle) const throw();

        IVirtualMachine* pVM;                     // 08
        void* pBindInterface;                     // 10
        mutable BSSpinLock kAttachedScriptsLock;  // 18
        AttachedScriptsMap kAttachedScripts;      // 20
    };

    // src: PC_PDB_2019 0x1426e29d0
    bool ObjectBindPolicy::HasBoundInfo(unsigned __int64 auiCObjHandle) const throw()
    {
        bool bResult = false;
        if (auiCObjHandle != pVM->GetObjectHandlePolicy().EmptyHandle())
        {
            BSAutoLock<BSSpinLock> lock(kAttachedScriptsLock);
            BoundScriptArray attachedScripts;
            bResult = kAttachedScripts.GetAt(auiCObjHandle, attachedScripts) && attachedScripts.GetSize() != 0;
        }
        return bResult;
    }
}
}   // namespace f4m_1426e29d0
