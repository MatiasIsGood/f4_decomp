// src/f4staging/f4blk_1413f0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <stdlib.h>
#include <new>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1413ff920
#pragma push_macro("VSLOT")
namespace f4m_1413ff920 {
#define VSLOT(n) virtual void VirtualSlot##n();

class NiAVObject : public NiRefObject
{
};

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

namespace BSScript
{
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning,
            kError,
            kFatal
        };
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) : kMessage(aMessage) {}
            virtual void GetErrorMessage(BSFixedString& arMessage) const;

            T kMessage;                            // 08
            mutable BSFixedString sCachedMessage;  // 10
        };
    }

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        Variable(const Variable& arOther)
        {
            kValue.p = 0;
            Assign(arOther);
        }
        ~Variable();

    private:
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };

    class IVirtualMachine
    {
    public:
        VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
        VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
        VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
        VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
        VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
        VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
        virtual void TraceStack(const ICachedErrorMessage& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);   // +0x1e0

        void TraceStack(const char* apMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity)
        {
            TraceStack(Internal::CachedErrorMessageImpl<const char*>(apMessage), auiStackID, aeSeverity);
        }
    };
}

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (apObject)
            apObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

class TESObjectCELL;
class TESWorldSpace;

struct OBJ_REFR
{
    NiPoint3 angle;      // 00
    NiPoint3 location;   // 0C
    void* pObjectReference;   // 18
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESWorldSpace* GetWorldspace();

    uint8_t pad030[0xb8 - 0x30];
    TESObjectCELL* pParentCell;   // B8
    OBJ_REFR data;                // C0
};

extern unsigned int DAT_1438cce04;   // the null handle value

// TESForm::GetFormByNumericID (static; the shared TESForm.h does not declare it)
TESForm* FUN_140152c90(unsigned int auiFormID);

class BSPathingLocation;

struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool AcceptTriangle() const;
};

struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter
{
    FindTriangleForLocationTraversableFilter(unsigned char aucTraversalFlags, float afMinHeight, float afMaxHeight);

    unsigned char ucTraversalFlags;   // 08
    float fMinHeight;                 // 0C
    float fMaxHeight;                 // 10
};

class BSPathingLocation
{
public:
    ~BSPathingLocation();
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter& arFilter);

    uint8_t pad00[0x38];
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const TESObjectREFR* apRef);
};

// Pathing::pinstanceS (no decorated name in the shared symbol map)
extern Pathing* DAT_1458cd038;

extern const float DAT_142c4b1c4;   // the traversable filter's height limit

// GameScript::`anonymous namespace'::MoveObjectTo (no decorated name in the shared symbol map)
void FUN_1413fe7e0(TESObjectREFR* apObj, const BSPointerHandle<TESObjectREFR>& arTarget, TESObjectCELL* apCell, TESWorldSpace* apWorld, const BSPathingLocation& arLocation, const NiPoint3& arAngle);

namespace GameScript
{
    void LogFormError(const TESForm* apForm, unsigned short ausUniqueID, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

    class DelayFunctor
    {
    public:
        virtual ~DelayFunctor();
        virtual BSScript::Variable operator()() = 0;

        volatile unsigned int uiRefCount;   // 08
        unsigned int uiStackID;             // 0C
    };

    namespace
    {
        // stand-in for the shared base of the MoveTo* functors
        class MoveFunctorBase_1413ff920 : public DelayFunctor
        {
        public:
            virtual BSScript::Variable MoveObject(TESObjectREFR& arObj) = 0;

            BSScript::IVirtualMachine* pVM;   // 10
            unsigned int uiObjFormID;         // 18
            unsigned short usObjUniqueID;     // 1C
        };

        class MoveToNearestNavmeshLocFunctor : public MoveFunctorBase_1413ff920
        {
        public:
            virtual BSScript::Variable MoveObject(TESObjectREFR& arObj);
        };
    }
}

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

// src: PC_PDB_2019 0x1413ff920
BSScript::Variable GameScript::MoveToNearestNavmeshLocFunctor::MoveObject(TESObjectREFR& arObj)
{
    BSPathingLocation location = DAT_1458cd038->MakePathingLocation(&arObj);
    FindTriangleForLocationTraversableFilter filter(1, 0.0f, DAT_142c4b1c4);
    if (location.ResolveToClosestNavmeshAndTriangle(filter))
    {
        BSPointerHandle<TESObjectREFR> hNone;
        hNone.kHandle.iHandle = DAT_1438cce04;
        TESObjectCELL* pcell = arObj.pParentCell;
        FUN_1413fe7e0(&arObj, hNone, pcell, arObj.GetWorldspace(), location, arObj.data.angle);
    }
    else
    {
        unsigned int uiID = uiStackID;
        BSScript::IVirtualMachine* pvm = pVM;
        LogFormError(FUN_140152c90(uiObjFormID), usObjUniqueID, "No Navmesh found, object not moved", pvm, uiID, BSScript::ErrorLogger::kError);
    }

    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
        atexit(DAT_142bd23c0);
    }
    return DAT_145a69250;
}
}   // namespace f4m_1413ff920
#pragma pop_macro("VSLOT")

// @f4 0x1413ffa90
#pragma push_macro("VSLOT")
namespace f4m_1413ffa90 {
#define VSLOT(n) virtual void VirtualSlot##n();

class NiAVObject : public NiRefObject
{
};

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

namespace BSScript
{
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning,
            kError,
            kFatal
        };
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) : kMessage(aMessage) {}
            virtual void GetErrorMessage(BSFixedString& arMessage) const;

            T kMessage;                            // 08
            mutable BSFixedString sCachedMessage;  // 10
        };
    }

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        Variable(const Variable& arOther)
        {
            kValue.p = 0;
            Assign(arOther);
        }
        ~Variable();

    private:
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };

    class IVirtualMachine
    {
    public:
        VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
        VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
        VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
        VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
        VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
        VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
        virtual void TraceStack(const ICachedErrorMessage& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);   // +0x1e0

        void TraceStack(const char* apMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity)
        {
            TraceStack(Internal::CachedErrorMessageImpl<const char*>(apMessage), auiStackID, aeSeverity);
        }
    };
}

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (apObject)
            apObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // noalias: the caller never reloads the smart pointer after this call (NOALIAS-ON-ADDRESS-TAKER recipe, as verified 0x140811bc0)
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

class ActorValueInfo;

class TaskQueueInterface
{
public:
    void QueueUpdateDestructibleObject(TESObjectREFR* __restrict apRef, float afDamage, const ActorValueInfo* apActorValue, bool abSendEvent);
};

// TaskQueueInterface singleton (no name in the shared symbol map)
extern TaskQueueInterface* DAT_145ac64f0;

namespace GameScript
{
    class DelayFunctor
    {
    public:
        virtual ~DelayFunctor();
        virtual BSScript::Variable operator()() = 0;

        volatile unsigned int uiRefCount;   // 08
        unsigned int uiStackID;             // 0C
    };

    namespace
    {
        class DamageObjectFunctor : public DelayFunctor
        {
        public:
            virtual BSScript::Variable operator()();

            BSPointerHandle<TESObjectREFR> hRef;   // 10
            float fDamage;                         // 14
            BSScript::IVirtualMachine* pVM;        // 18
        };
    }
}

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

// src: PC_PDB_2019 0x1413ffa90
BSScript::Variable GameScript::DamageObjectFunctor::operator()()
{
    NiPointer<TESObjectREFR> pobjToDamage;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, pobjToDamage);
    if (!pobjToDamage)
    {
        pVM->TraceStack("Cannot damage a None object", uiStackID, BSScript::ErrorLogger::kError);
    }
    else
    {
        DAT_145ac64f0->QueueUpdateDestructibleObject(pobjToDamage, fDamage, 0, true);
    }

    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
        atexit(DAT_142bd23c0);
    }
    return DAT_145a69250;
}
}   // namespace f4m_1413ffa90
#pragma pop_macro("VSLOT")

// @f4 0x1413ffd30
namespace f4m_1413ffd30 {
class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase {
public:
    explicit BSTArrayIterator(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    BSTArrayIterator& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

template <class T>
struct Array_1413ffd30 {
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(!size ? 0 : data); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(!size ? 0 : data + size); }

    T* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

struct Entry_1413ffd30 {
    uint32_t key;      // form id
    uint32_t value;    // fade status
};

extern BSSpinLock DAT_145adedd8;
extern Array_1413ffd30<Entry_1413ffd30> DAT_145adede0;

// GameScript::(anonymous namespace)::GetFadeStatus in the 2019 build's symbols (internal linkage, so it keeps its
// placeholder name here). The fade status stored for the form (0 when it has none), looked up under the table's lock.
uint32_t FUN_1413ffd30(uint32_t auiFormID)
{
    BSAutoLock<BSSpinLock> guard(DAT_145adedd8);
    uint32_t value = 0;
    for (Entry_1413ffd30& entry : DAT_145adede0) {
        if (entry.key == auiFormID) {
            value = entry.value;
            break;
        }
    }
    return value;
}
}   // namespace f4m_1413ffd30

// @f4 0x1413ffdd0
namespace f4m_1413ffdd0 {
class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase {
public:
    explicit BSTArrayIterator(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    BSTArrayIterator& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

template <class T>
struct Array_1413ffdd0 {
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(!size ? 0 : data); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(!size ? 0 : data + size); }

    void Push(const T& a_value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(this));
        const uint32_t index = reinterpret_cast<BSTArrayBase*>(&size)->AddUninitialized(functor, capacity, sizeof(T));
        new (data + index) T(a_value);
    }

    T* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

struct Entry_1413ffdd0 {
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    uint32_t key;
    uint32_t value;
};

extern BSSpinLock DAT_145adedd8;
extern Array_1413ffdd0<Entry_1413ffdd0> DAT_145adede0;

// GameScript::(anonymous namespace)::SetFadeStatus in the 2019 build's symbols (internal linkage, so it keeps its
// placeholder name here). Stores the fade status for the form (adding the form when it is new), under the table's
// lock; status 0 is ignored.
void FUN_1413ffdd0(uint32_t auiFormID, uint32_t aeFadeType)
{
    if (aeFadeType) {
        BSAutoLock<BSSpinLock> guard(DAT_145adedd8);
        for (Entry_1413ffdd0& entry : DAT_145adede0) {
            if (entry.key == auiFormID) {
                entry.value = aeFadeType;
                return;
            }
        }
        Entry_1413ffdd0 entry = { auiFormID, aeFadeType };
        DAT_145adede0.Push(entry);
    }
}
}   // namespace f4m_1413ffdd0

// @f4 0x1413ffef0
namespace f4m_1413ffef0 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(this->data)[auiIndex + i].~T();
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }
};

namespace GameScript
{
// src: PC_PDB_2019 (GameScript::`anonymous namespace'::FadeStatus, 8 bytes: a form id and a FadeStatus::Type)
struct FadeStatus
{
    enum Type
    {
    };

    uint32_t uiFormID;   // src: reasoned name (compared with the form id)
    Type eType;          // src: reasoned name (GetFadeStatus returns a FadeStatus::Type)
};

// The closure ConditionalRemove gets: marks the entry of the form and stops there.
// src: PC_PDB_2019 (<lambda_4026017d7ffcfc1e1c1a43afef87772c>: the map has ConditionalRemove<lambda_4026017d...> on the
// FadeStatus array at 0x14141bd70, the only lambda it is instantiated with; captures by reference as that copy reads it)
struct lambda_4026017d7ffcfc1e1c1a43afef87772c
{
    BSContainer::ForEachResult operator()(FadeStatus& arStatus, bool& abShouldDelete) const
    {
        abShouldDelete = arStatus.uiFormID == auiFormID;
        return abShouldDelete ? BSContainer::kStop : BSContainer::kContinue;
    }

    const uint32_t& auiFormID;   // captured by reference
};

// The fade states and their lock.  src: reasoned names (globals of the anonymous namespace, not in the map)
extern BSSpinLock DAT_145adedd8;
extern BSTArray<FadeStatus, BSTArrayHeapAllocator> DAT_145adede0;

// src: PC_PDB_2019 0x1413ffef0 (in an anonymous namespace in the game)
void RemoveFadeStatus(uint32_t auiFormID)
{
    BSAutoLock<BSSpinLock> kLock(DAT_145adedd8);
    const lambda_4026017d7ffcfc1e1c1a43afef87772c kRemove = { auiFormID };
    DAT_145adede0.ConditionalRemove(kRemove, true);
}
}
}   // namespace f4m_1413ffef0
