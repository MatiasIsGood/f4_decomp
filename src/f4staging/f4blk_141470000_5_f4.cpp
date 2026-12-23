// src/f4staging/f4blk_141470000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1414752e0
namespace f4m_1414752e0 {
// Sets the value stored for an object in a keyed list, adding a new entry when the object is not listed yet.

// A reference-counted object; the class is not identified yet.
class Unknown1414752e0Object;

void FUN_1426ed160(Unknown1414752e0Object* object);
int FUN_1426ed210(Unknown1414752e0Object* object);
void FUN_1426ebfa0(Unknown1414752e0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1414752e0Object.
class Unknown1414752e0Ref {
public:
    explicit Unknown1414752e0Ref(Unknown1414752e0Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    Unknown1414752e0Ref(Unknown1414752e0Ref&& other) : object(other.object)
    {
        other.object = 0;
    }
    ~Unknown1414752e0Ref()
    {
        Unknown1414752e0Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1414752e0Object* object;
};

struct Unknown1414752e0Entry
{
    Unknown1414752e0Entry(Unknown1414752e0Ref&& key, uint32_t value) : key(static_cast<Unknown1414752e0Ref&&>(key)), value(value) {}

    Unknown1414752e0Ref key;
    uint32_t value;
};

struct Unknown1414752e0EntryArray
{
    uint32_t Find(const Unknown1414752e0Ref& key) const
    {
        uint32_t count = base.size;
        uint32_t found = 0xFFFFFFFF;
        for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
            if (static_cast<Unknown1414752e0Entry*>(allocator.data)[i].key.object == key.object) {
                found = i;
            }
        }
        return found;
    }

    void Add(Unknown1414752e0Entry&& entry)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(Unknown1414752e0Entry));
        new (static_cast<Unknown1414752e0Entry*>(allocator.data) + index) Unknown1414752e0Entry(static_cast<Unknown1414752e0Ref&&>(entry.key), entry.value);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class Unknown1414752e0List
{
public:
    void SetValue(const Unknown1414752e0Ref& key, uint32_t value);

    uint64_t unk00;
    Unknown1414752e0EntryArray entries;
};

void Unknown1414752e0List::SetValue(const Unknown1414752e0Ref& key, uint32_t value)
{
    uint32_t index = entries.Find(key);
    if (index != 0xFFFFFFFF) {
        static_cast<Unknown1414752e0Entry*>(entries.allocator.data)[index].value = value;
    } else {
        entries.Add(Unknown1414752e0Entry(Unknown1414752e0Ref(key.object), value));
    }
}
}   // namespace f4m_1414752e0

// @f4 0x1414755d0
namespace f4m_1414755d0 {
extern const void* const DAT_142c496c8[];
extern const void* const DAT_142c4a948[];
extern const void* const DAT_142db5c78[];

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(char* apBuffer, uint32_t* apFence);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* pData;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

namespace BSScript
{
    class Object
    {
    public:
        ~Object();
        void IncRef();
        uint32_t DecRef();

        static void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage() { FUN_14270a120(); }
        ~ICachedErrorMessage() { FUN_14270a140(); }

        void FUN_14270a120();
        void FUN_14270a140();

        const void* const* pVTable;
    };

    namespace Internal
    {
        struct CachedErrorMessageBase : ICachedErrorMessage
        {
            CachedErrorMessageBase(const void* const* apVTable) { pVTable = apVTable; }
        };

        template <class F>
        struct CachedErrorMessageImpl : CachedErrorMessageBase
        {
            CachedErrorMessageImpl(const void* const* apVTable, const F& arFunctor) : CachedErrorMessageBase(apVTable), rFunctor(arFunctor) {}

            const F& rFunctor;
            BSFixedString sMessage;
        };
    }

    namespace ErrorLogger
    {
        enum Severity { kInfo = 0, kWarning = 1, kError = 2, kFatal = 3 };
    }

    class IVirtualMachine
    {
    public:
        virtual void DeleteThis(uint32_t auiFlags);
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
        virtual void VirtualSlot12();
        virtual void VirtualSlot13();
        virtual void VirtualSlot14();
        virtual void VirtualSlot15();
        virtual void VirtualSlot16();
        virtual void VirtualSlot17();
        virtual void VirtualSlot18();
        virtual void VirtualSlot19();
        virtual void VirtualSlot20();
        virtual void VirtualSlot21();
        virtual void VirtualSlot22();
        virtual void VirtualSlot23();
        virtual void VirtualSlot24();
        virtual void VirtualSlot25();
        virtual void VirtualSlot26();
        virtual void VirtualSlot27();
        virtual void VirtualSlot28();
        virtual void VirtualSlot29();
        virtual void VirtualSlot30();
        virtual void VirtualSlot31();
        virtual void VirtualSlot32();
        virtual void VirtualSlot33();
        virtual void VirtualSlot34();
        virtual void VirtualSlot35();
        virtual void VirtualSlot36();
        virtual void VirtualSlot37();
        virtual void VirtualSlot38();
        virtual void VirtualSlot39();
        virtual void VirtualSlot40();
        virtual void VirtualSlot41();
        virtual void VirtualSlot42();
        virtual void VirtualSlot43();
        virtual void VirtualSlot44();
        virtual void VirtualSlot45();
        virtual void VirtualSlot46();
        virtual void VirtualSlot47();
        virtual void VirtualSlot48();
        virtual void VirtualSlot49();
        virtual void VirtualSlot50();
        virtual void VirtualSlot51();
        virtual void VirtualSlot52();
        virtual void VirtualSlot53();
        virtual void VirtualSlot54();
        virtual void VirtualSlot55();
        virtual void VirtualSlot56();
        virtual void VirtualSlot57();
        virtual void VirtualSlot58();
        virtual void VirtualSlot59();
        virtual void VirtualSlot60();
        virtual void TraceStack(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity);

        void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }
        void DecRef()
        {
            if (_InterlockedDecrement((long*)&uiRefCount) == 0)
                DeleteThis(1);
        }

        volatile uint32_t uiRefCount;
    };

    class IVMSaveLoadInterface
    {
    public:
        virtual void VirtualSlot00();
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
        virtual bool GetObjectFromHandle(uint64_t auiHandle, BSTSmartPointer<Object>& arspObject) const;
    };

    struct IHandleReaderWriter;
}

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(T* apObject) : pObject(0) { if (apObject) { pObject = apObject; apObject->IncRef(); } }
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pObject(arPointer.pObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    BSTSmartPointer(BSTSmartPointer&& arPointer) : pObject(arPointer.pObject) { arPointer.pObject = 0; }
    ~BSTSmartPointer()
    {
        if (pObject)
            pObject->DecRef();
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

template <>
inline BSTSmartPointer<BSScript::Object>::~BSTSmartPointer()
{
    BSScript::Object* p = pObject;
    if (p && p->DecRef() == 0)
        delete p;
}

template <class A, class B>
struct BSTTuple
{
    BSTTuple(const A& arFirst, const B& arSecond) : first(arFirst), second(arSecond) {}
    BSTTuple(BSTTuple&& arOther) : first(static_cast<A&&>(arOther.first)), second(arOther.second) {}

    A first;
    B second;
};

struct HeapAllocatorFunctorBase
{
    HeapAllocatorFunctorBase(BSTArrayHeapAllocator* apAllocator) : pVTable(DAT_142c4a948), allocator(apAllocator) {}

    operator BSTArrayBase::IAllocatorFunctor&() { return *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(this); }

    const void* pVTable;
    BSTArrayHeapAllocator* allocator;
};

struct HeapAllocatorFunctor : HeapAllocatorFunctorBase
{
    HeapAllocatorFunctor(BSTArrayHeapAllocator* apAllocator) : HeapAllocatorFunctorBase(apAllocator) {}
    ~HeapAllocatorFunctor() { pVTable = DAT_142c496c8; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void push_back(T&& arItem)
    {
        uint32_t uiIndex;
        {
            HeapAllocatorFunctor functor(this);
            uiIndex = BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
        }
        new (&static_cast<T*>(data)[uiIndex]) T(static_cast<T&&>(arItem));
    }
};

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual int Read(uint64_t auiNumBytes, uint8_t* apBuffer) const;

    template <class T>
    int Read(T& arValue) const
    {
        T value;
        int error = Read(sizeof(T), (uint8_t*)&value);
        if (error == 0)
            arValue = value;
        return error;
    }

    uint64_t unk08;
    void* upStreamBuffer;
    bool UseStreamBuffer;
};

class GameVM
{
public:
    uint8_t unk00[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
};

extern GameVM* DAT_1458d3308;

class BSIntrusiveRefCounted
{
public:
    volatile uint32_t uiRefCount;
};

namespace GameScript
{
    namespace Internal
    {
        struct ObjectHandleArgs
        {
            const uint64_t& robjectHandle;
        };

        class StatsEventList : public BSIntrusiveRefCounted
        {
        public:
            bool Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter&, const BSStorage& aStorage, bool& arDataValid);

            BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object>, int>, BSTArrayHeapAllocator> Objects;
        };

        // src: PC_PDB_2019 0x1414755d0
        bool StatsEventList::Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter&, const BSStorage& aStorage, bool& arDataValid)
        {
            uint32_t uiCount = 0;
            bool bResult = aStorage.Read(uiCount) == 0;
            for (uint32_t i = 0; bResult && i < uiCount; ++i) {
                uint64_t objectHandle = 0;
                int iValue;
                bResult = aStorage.Read(objectHandle) == 0 && aStorage.Read(iValue) == 0;
                if (bResult) {
                    BSTSmartPointer<BSScript::Object> spobject;
                    if (aSaveLoadInterface.GetObjectFromHandle(objectHandle, spobject)) {
                        Objects.push_back(BSTTuple<BSTSmartPointer<BSScript::Object>, int>(spobject, iValue));
                    } else {
                        arDataValid = false;
                        BSTSmartPointer<BSScript::IVirtualMachine> spVM(DAT_1458d3308->spVM.pObject);
                        const ObjectHandleArgs args = { objectHandle };
                        spVM->TraceStack(BSScript::Internal::CachedErrorMessageImpl<ObjectHandleArgs>(DAT_142db5c78, args), BSScript::ErrorLogger::kError);
                    }
                }
            }
            return bResult;
        }
    }
}
}   // namespace f4m_1414755d0
