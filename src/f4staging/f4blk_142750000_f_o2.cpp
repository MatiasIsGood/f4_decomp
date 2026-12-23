// src/f4staging/f4blk_142750000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14275f150
namespace f4m_14275f150 {
// The five captured quadwords shared by the visitor and its copy.  src: reasoned name
struct VisitorBase
{
    uint64_t m_auCapture[5];  // 0x00
};

// The visitor the caller passes in.  src: reasoned name
struct Visitor
{
    VisitorBase m_kBase;      // 0x00
    bool m_bResult;           // 0x28
};

// The visitor copy with the run context.  src: reasoned name
struct VisitorCopy
{
    VisitorBase m_kBase;      // 0x00
    void* m_pContext;         // 0x28
    bool m_bState;            // 0x30
};

// The small array of 8-byte elements.  src: reasoned name
struct SmallArray
{
    uint32_t m_uiCount;       // 0x00
    union
    {
        uint64_t m_auInline[1];  // 0x08
        uint64_t* m_pData;       // 0x08
    };
};

// Invokes the visitor for each element.  src: reasoned name
extern "C" int32_t FUN_14275ee90(VisitorCopy* pVisitor, const void* pElement);

// Visits each element of the small array.  src: reasoned name
int32_t FUN_14275f150(Visitor* pVisitor, void* pContext, SmallArray* pArray)
{
    VisitorCopy kCopy;
    kCopy.m_kBase = pVisitor->m_kBase;
    kCopy.m_pContext = pContext;
    kCopy.m_bState = true;

    uint64_t* pData = pArray->m_uiCount > 1 ? pArray->m_pData : pArray->m_auInline;
    int32_t iResult = 1;
    uint32_t i = 0;
    if (pArray->m_uiCount != 0)
    {
        do
        {
            if (iResult != 1)
                break;
            iResult = FUN_14275ee90(&kCopy, &pData[i]);
            ++i;
        } while (i < pArray->m_uiCount);
    }
    pVisitor->m_bResult = pVisitor->m_bResult && kCopy.m_bState;
    int32_t iReturn = pVisitor->m_bResult != 0;
    return iReturn;
}
}   // namespace f4m_14275f150

// @f4 0x14275f220
namespace f4m_14275f220 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

// src: PC_PDB_2019 (BSTSmallSharedArray<T>: the count, then one element in place or a pointer to the elements)
template <class T>
class BSTSmallSharedArray
{
public:
    const T* QData() const { return uiSize > 1 ? pExternalStorage : reinterpret_cast<const T*>(InternalStorage); }

    // Calls the functor on every element until it asks to stop.
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& arFunctor) const
    {
        const T* pElements = QData();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (unsigned int i = 0; i < uiSize && eResult == BSContainer::kContinue; ++i)
            eResult = arFunctor(pElements[i]);
        return eResult;
    }

    unsigned int uiSize;                      // 0x00
    union
    {
        T* pExternalStorage;                  // 0x08
        unsigned char InternalStorage[8];
    };
};

class BSStorage;

namespace BSScript
{
    class Object;

    namespace Internal
    {
        class IVMSaveLoadInterface;

        // src: PC_PDB_2019 (AttachedScript: the script object, its low bit a flag)
        class AttachedScript
        {
        public:
            Object* QObject() const { return reinterpret_cast<Object*>(uiBits & ~static_cast<uint64_t>(1)); }

            uint64_t uiBits;
        };

        namespace
        {
            // Writes one script object of a handle (it carries the writer's four context pointers along).
            // src: PC_PDB_2019 (anonymous WriteSingleObjectFunctor)
            class WriteSingleObjectFunctor
            {
            public:
                WriteSingleObjectFunctor(void* apData0, void* apData8, void* apData10, void* apData18, uint64_t akObjHandle)
                    : pData0(apData0), pData8(apData8), pData10(apData10), pData18(apData18), uiHandle(akObjHandle), bSuccess(true)
                {
                }

                BSContainer::ForEachResult operator()(const AttachedScript& arScript)
                {
                    WriteObjectToDisk(arScript.QObject());
                    return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
                }

            private:
                void WriteObjectToDisk(const Object* apObject);

            public:
                void* pData0;      // 0x00
                void* pData8;      // 0x08
                void* pData10;     // 0x10
                void* pData18;     // 0x18
                uint64_t uiHandle; // 0x20
                bool bSuccess;     // 0x28
            };

            // Writes the script objects of every handle.
            // src: PC_PDB_2019 (anonymous WriteObjectsFunctor)
            class WriteObjectsFunctor
            {
            public:
                BSContainer::ForEachResult operator()(uint64_t akObjHandle, const BSTSmallSharedArray<AttachedScript>& akList);

                void* pData0;      // 0x00
                void* pData8;      // 0x08
                void* pData10;     // 0x10
                void* pData18;     // 0x18
                bool bSuccess;     // 0x20
            };

            // src: PC_PDB_2019 0x14275f220
            BSContainer::ForEachResult WriteObjectsFunctor::operator()(uint64_t akObjHandle, const BSTSmallSharedArray<AttachedScript>& akList)
            {
                WriteSingleObjectFunctor kfunctor(pData0, pData8, pData18, pData10, akObjHandle);
                akList.ForEach(kfunctor);
                bSuccess = bSuccess && kfunctor.bSuccess;
                return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
            }
        }
    }
}
}   // namespace f4m_14275f220

// @f4 0x14275f2f0
namespace f4m_14275f2f0 {
struct Object_14275f2f0 {
    char pad00[0x28];
    bool found;  // 28
};
void FUN_14274b470(Object_14275f2f0* object, void* value);

// Runs FUN_14274b470 for the value and answers the flag at +0x28.
bool FUN_14275f2f0(Object_14275f2f0* object, void** value)
{
    FUN_14274b470(object, *value);
    return object->found != 0;
}
}   // namespace f4m_14275f2f0

// @f4 0x14275f310
namespace f4m_14275f310 {
uint64_t FUN_14274b470(uint64_t, uint64_t);

bool FUN_14275f310(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    FUN_14274b470(arg1, (value1 & 0xfffffffffffffffeULL));
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg1 + 0x28);
    return value3 != static_cast<uint8_t>(0);
}
}   // namespace f4m_14275f310

// @f4 0x14275f7c0
namespace f4m_14275f7c0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSStorage;

namespace BSScript
{
    class IVMSaveLoadInterface;

    namespace Internal
    {
        struct SuspendedStack
        {
            bool WriteStack(BSStorage& arStorage, const IVMSaveLoadInterface& arSaveLoad) const;
        };

        namespace
        {
            // src: PC_PDB_2019 (WriteSuspendedStackFunctor, fields reasoned from use)
            class WriteSuspendedStackFunctor
            {
            public:
                BSContainer::ForEachResult operator()(const SuspendedStack& akStack);

                BSStorage* pStorage;                       // 00
                const IVMSaveLoadInterface* pSaveLoad;     // 08
                bool bSuccess;                             // 10
            };

            // src: PC_PDB_2019 0x14275f7c0
            BSContainer::ForEachResult WriteSuspendedStackFunctor::operator()(const SuspendedStack& akStack)
            {
                bSuccess = bSuccess && akStack.WriteStack(*pStorage, *pSaveLoad);
                return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
            }
        }
    }
}
}   // namespace f4m_14275f7c0

// @f4 0x14275f830
namespace f4m_14275f830 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14275aef0(void*, int);

void* FUN_14275f830(void* apArg1, int apArg2)
{
    FUN_14275aef0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14275f830

// @f4 0x14275f890
namespace f4m_14275f890 {
// The event sink's virtual table.
extern const void* const DAT_14307d5c0[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* FUN_14275f890(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = DAT_14307d5c0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, sink, 0);
    }
    return sink;
}
}   // namespace f4m_14275f890

// @f4 0x14275f8e0
namespace f4m_14275f8e0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

namespace BSScript { namespace Internal { struct SuspendedStack { char data[0x38]; }; } }

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue() throw() {}
    virtual void Unk08();
};

template <class T, uint32_t N>
class BSTCommonStaticMessageQueue : public BSTMessageQueue<T>
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    virtual ~BSTCommonStaticMessageQueue() throw() { used = 0; }
    void* FUN_14275f8e0(uint32_t flags);

    char pad08[0x1c80 - 0x08];
    uint64_t used;      // 0x1c80
};

typedef BSTCommonStaticMessageQueue<BSScript::Internal::SuspendedStack, 128> Queue;

void* Queue::FUN_14275f8e0(uint32_t flags)
{
    this->Queue::~Queue();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_14275f8e0

// @f4 0x14275f940
namespace f4m_14275f940 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSScript {
    namespace Internal {
        struct FunctionMessage;
    }
}

template <class T> class BSTFreeList;

// src: RTTI (.?AV?$BSTFreeList@UFunctionMessage@Internal@BSScript@@@@)
template <>
class BSTFreeList<BSScript::Internal::FunctionMessage> {
public:
    virtual ~BSTFreeList() {}
};

// src: RTTI (slot 0 of BSTFreeList<BSScript::Internal::FunctionMessage>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTFreeList<BSScript::Internal::FunctionMessage>* object, unsigned int flags)
{
    object->BSTFreeList<BSScript::Internal::FunctionMessage>::~BSTFreeList();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14275f940

// @f4 0x14275f990
namespace f4m_14275f990 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSScript {
    namespace Internal {
        struct FunctionMessage;
    }
}

template <class T> class BSTMessageQueue;

// src: RTTI (.?AV?$BSTMessageQueue@UFunctionMessage@Internal@BSScript@@@@)
template <>
class BSTMessageQueue<BSScript::Internal::FunctionMessage> {
public:
    virtual ~BSTMessageQueue() {}
};

// src: RTTI (slot 0 of BSTMessageQueue<BSScript::Internal::FunctionMessage>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTMessageQueue<BSScript::Internal::FunctionMessage>* object, unsigned int flags)
{
    object->BSTMessageQueue<BSScript::Internal::FunctionMessage>::~BSTMessageQueue();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14275f990

// @f4 0x14275f9e0
namespace f4m_14275f9e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSScript {
    namespace Internal {
        struct SuspendedStack;
    }
}

template <class T> class BSTMessageQueue;

// src: RTTI (.?AV?$BSTMessageQueue@USuspendedStack@Internal@BSScript@@@@)
template <>
class BSTMessageQueue<BSScript::Internal::SuspendedStack> {
public:
    virtual ~BSTMessageQueue() {}
};

// src: RTTI (slot 0 of BSTMessageQueue<BSScript::Internal::SuspendedStack>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTMessageQueue<BSScript::Internal::SuspendedStack>* object, unsigned int flags)
{
    object->BSTMessageQueue<BSScript::Internal::SuspendedStack>::~BSTMessageQueue();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14275f9e0

// @f4 0x14275fa30
namespace f4m_14275fa30 {
class MemoryManager;

struct SharedScriptStorage {
    volatile long referenceCount;
};

struct SharedScriptStorageOwner {
    void* unknown00;
    SharedScriptStorage* storage;
    void* value;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_142703a20(SharedScriptStorage* storage);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// src: reasoned name from dropping shared script storage and optionally freeing its owner.
SharedScriptStorageOwner* DestroySharedScriptStorageOwner(SharedScriptStorageOwner* owner, uint32_t flags)
{
    SharedScriptStorage* storage = owner->storage;
    owner->value = nullptr;
    if (storage && _InterlockedDecrement(&storage->referenceCount) == 0) {
        FUN_142703a20(storage);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, storage, false);
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, owner, false);
    }
    return owner;
}
}   // namespace f4m_14275fa30

// @f4 0x14275fae0
namespace f4m_14275fae0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14275baa0(void*, int);

void* FUN_14275fae0(void* apArg1, int apArg2)
{
    FUN_14275baa0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14275fae0

// @f4 0x14275fb40
namespace f4m_14275fb40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14275b830(void*, int);

void* FUN_14275fb40(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_14275b830(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14275fb40

// @f4 0x14275fba0
namespace f4m_14275fba0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_142718050(void*, int);

Object* FUN_14275fba0(Object* apArg1, int apArg2)
{
    Object2* value = apArg1->m8;
    apArg1->m18 = 0;
    if (value != 0)
    {
        if (_InterlockedDecrement((long*)&value->m0) == 0)
        {
            FUN_142718050(value, apArg2);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value, 0);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14275fba0

// @f4 0x14275fc50
namespace f4m_14275fc50 {
// src: PC_PDB_2019 0x14275fc50
// BSScript/BSScriptInternalVirtualMachine.cpp
// BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<BSScript::Internal::AttachedScript>,
//                      BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace BSScript
{
namespace Internal
{
struct AttachedScript
{
    // AttachedScript's `scalar deleting destructor', called with 0 to destroy the element in place.
    void* FUN_142761180(unsigned int uiFlags);

    void* pBoundScript;
};
}
}

// A shared array that stores a single element in place.
struct BSTSmallSharedArray_AttachedScript
{
    ~BSTSmallSharedArray_AttachedScript()
    {
        if (uiSize == 1)
            reinterpret_cast<BSScript::Internal::AttachedScript*>(&kData)->FUN_142761180(0);
    }

    unsigned int uiSize;
    union
    {
        BSScript::Internal::AttachedScript* pHeap;
        unsigned __int64 auiLocal[(sizeof(BSScript::Internal::AttachedScript) + 7) / 8];
    } kData;
};

struct AttachedScriptEntry
{
    ~AttachedScriptEntry() { pNext = 0; }

    unsigned __int64 kKey;
    BSTSmallSharedArray_AttachedScript kValue;
    AttachedScriptEntry* pNext;
};

void* FUN_14275fc50(AttachedScriptEntry* pEntry, unsigned int uiFlags)
{
    pEntry->~AttachedScriptEntry();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pEntry, false);
    return pEntry;
}
}   // namespace f4m_14275fc50

// @f4 0x14275fcc0
namespace f4m_14275fcc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14275bba0(void*, int);

void* FUN_14275fcc0(void* apArg1, int apArg2)
{
    FUN_14275bba0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14275fcc0

// @f4 0x14275fd20
namespace f4m_14275fd20 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_1426ebfa0(void*);
int FUN_1426ed210(void*, int);

Object* FUN_14275fd20(Object* apArg1, int apArg2)
{
    void* value = apArg1->m8;
    apArg1->m10 = 0;
    if (value != 0)
    {
        int result = FUN_1426ed210(value, apArg2);
        if (result == 0)
        {
            FUN_1426ebfa0(value);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value, 0);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14275fd20

// @f4 0x14275fdd0
namespace f4m_14275fdd0 {
struct SharedBlock {
    long refCount;
};

struct OwnedBlock {
    void* field_00;
    SharedBlock* block;
    void* field_10;
};

struct HeapManager;

extern int DAT_1438cce00;
extern HeapManager DAT_1438cc980;

void FUN_14271b7e0(SharedBlock* block);
void FUN_141b0f450(HeapManager* heap, int* initState);
void FUN_141b0f2e0(HeapManager* heap, void* memory, int alignment);

OwnedBlock* FUN_14275fdd0(OwnedBlock* object, unsigned int flags)
{
    SharedBlock* block = object->block;
    object->field_10 = 0;
    if (block) {
        if (_InterlockedDecrement(&block->refCount) == 0) {
            FUN_14271b7e0(block);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14275fdd0

// @f4 0x14275fe80
namespace f4m_14275fe80 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<unsigned___int64, unsigned___int64>: one slot of the hash table.
struct UInt64UInt64Entry {
    uint64_t key;
    uint64_t value;
    UInt64UInt64Entry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UInt64UInt64Entry* FUN_14275fe80(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UInt64UInt64Entry* UInt64UInt64Entry::FUN_14275fe80(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_14275fe80

// @f4 0x14275fed0
namespace f4m_14275fed0 {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: modding community (BSTSmartPointer with the intrusive reference count: one counted reference)
struct IntrusiveCountedPointer {
    IntrusiveCountedObject* object;
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one intrusively counted
// reference, written out). Drops the reference, deleting the object when it was the last, and returns the holder's
// memory to the engine heap when bit 0 of flags is set.
IntrusiveCountedPointer* FUN_14275fed0(IntrusiveCountedPointer* holder, uint32_t flags)
{
    IntrusiveCountedObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_14275fed0

// @f4 0x14275ff40
namespace f4m_14275ff40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct Object_14275ff40 {
    void* member;  // 00
};
void FUN_1427696e0(void* member);

// Destroys the object (FUN_1427696e0 on its member), freeing it on the engine heap when flags bit 0 is set.
Object_14275ff40* FUN_14275ff40(Object_14275ff40* object, uint32_t flags)
{
    FUN_1427696e0(object->member);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14275ff40

// @f4 0x14275ffa0
namespace f4m_14275ffa0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_14307d5a0[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink14275ffa0 {
    const void* const* vftable;

    EventSink14275ffa0* FUN_14275ffa0(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink14275ffa0* EventSink14275ffa0::FUN_14275ffa0(uint32_t flags)
{
    vftable = DAT_14307d5a0;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14275ffa0

// @f4 0x14275fff0
namespace f4m_14275fff0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_0333d019 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_0333d019* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_0333d019* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_0333d019* CachedErrorMessageImpl_0333d019::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14275fff0
