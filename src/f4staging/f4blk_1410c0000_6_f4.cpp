// src/f4staging/f4blk_1410c0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x1410c6740
namespace f4m_1410c6740 {
// src: PC_PDB_2019 0x1410c6740
// CombatBehaviorAcquireResource::LoadGame

class BGSLoadGameBuffer;
class BGSLoadFormBuffer;
class BGSLoadFormData;
class CombatBehaviorResource;
class CombatBehaviorThread;
class CombatBehaviorController;
class CombatBehaviorTreeNode;

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* data;
};

extern void FUN_140d06d40(BGSLoadGameBuffer* buffer, BSFixedString* out);

class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* data, unsigned int size, unsigned int count);
};

class BGSLoadFormData {
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {
};

template <class T>
class NiPointer {
public:
    T* ptr;
};

template <class T>
struct CombatFlagsT {
    T value;
    void LoadGame(BGSLoadGameBuffer* buffer);
};

struct CombatBehaviorBranch {
};

class CombatBehaviorController {
public:
    bool GetResource(const BSFixedString& resourceID, NiPointer<CombatBehaviorResource>& resource);
};

class CombatBehaviorThread {
public:
    CombatBehaviorThread(CombatBehaviorController* controller, CombatBehaviorThread* parent);
    void Descend(const CombatBehaviorTreeNode* node);
    static void Load(BGSLoadFormBuffer* buffer, CombatBehaviorThread* thread);

    char pad0[0x138];
    const CombatBehaviorTreeNode* pRootNode;
    char pad1[0x18];
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
extern unsigned int DAT_1438cce00;

struct MemoryManager {
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool clear);
    friend class CombatBehaviorAcquireResource;
protected:
    static void UpdateInitState(char* data, unsigned int* fence);
public:
};

extern MemoryManager DAT_1438cc980;

class CombatBehaviorAcquireResource : public CombatBehaviorBranch {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatBehaviorResource> spResource;
    unsigned int uiPriority;
    CombatFlagsT<int> Flags;
    CombatBehaviorThread* pChildThread;
};

void CombatBehaviorAcquireResource::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    BSFixedString resourceID;
    FUN_140d06d40(apLoadGameBuffer, &resourceID);
    apLoadGameBuffer->LoadDataEndian(&uiPriority, 4, 4);
    Flags.LoadGame(apLoadGameBuffer);

    CombatBehaviorThread* currentThread = DAT_146a8c8f0;
    currentThread->pController->GetResource(resourceID, spResource);

    if (Flags.value & 0x80000000) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);

        void* memory = DAT_1438cc980.Allocate(0x198, 0, false);
        pChildThread = memory ? new (memory) CombatBehaviorThread(currentThread->pController, currentThread) : 0;
        pChildThread->Descend(currentThread->pRootNode);
        CombatBehaviorThread::Load(apLoadGameBuffer, pChildThread);
    }
}
}   // namespace f4m_1410c6740

// @f4 0x1410c6990
namespace f4m_1410c6990 {
// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    void* pHandle;
};

// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    // Reads a pooled string.  src: PC_PDB_2019 0x140d06d40 (BGSLoadGameBuffer::LoadStringA)
    void FUN_140d06d40(BSFixedString& arFixedString);
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};


// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};




// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// The stack of behavior objects of one behavior thread.  src: PC_PDB_2019 CombatBehaviorStack
class CombatBehaviorStack {
public:
    // A position on the stack.  src: PC_PDB_2019 CombatBehaviorStack::ObjectPtr
    class ObjectPtr {
    public:
        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };

    void CheckBuffer(uint32_t auiSize);

    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

class CombatBehaviorTreeNode;

// A BSTTuple<const CombatBehaviorTreeNode*, unsigned int>.  src: PC_PDB_2019 BSTTuple
struct Unknown1410c6990FrameTuple {
    const CombatBehaviorTreeNode* first;
    uint32_t second;
};

// A BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>.  src: PC_PDB_2019 BSTSmallArray
class Unknown1410c6990FrameArray {
public:
    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        Unknown1410c6990FrameTuple* heap;
        Unknown1410c6990FrameTuple local[16];
    };
    BSTArrayBase base;
};

class CombatBehaviorController;

// A thread running a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorThread
class CombatBehaviorThread {
public:
    // An object on the stack of a thread.  src: PC_PDB_2019 CombatBehaviorThread::ObjectPtr
    class ObjectPtr {
    public:
        CombatBehaviorThread* pThread;
        uint32_t uiStackIndex;
    };

    CombatBehaviorStack Stack;
    Unknown1410c6990FrameArray StackFrameArray;
    uint32_t uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    int32_t eStatus;
    int32_t eState;
    int32_t Flags;
    uint32_t uiThreadID;
    CombatBehaviorController* pController;
};

// The behavior thread of the current OS thread.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// src: PC_PDB_2019 (CombatBehaviorResource)
class CombatBehaviorResource : public NiRefObject {
};

// Runs the behavior trees of one actor.  src: PC_PDB_2019 CombatBehaviorController
class CombatBehaviorController {
public:
    bool GetResource(const BSFixedString& arName, NiPointer<CombatBehaviorResource>& arspResource);
};

// The base of every combat behavior action.  src: PC_PDB_2019 CombatBehaviorAction
class CombatBehaviorAction {
};

// A behavior that resets a named resource of the controller.  src: PC_PDB_2019 CombatBehaviorResetResource
class CombatBehaviorResetResource : public CombatBehaviorAction {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatBehaviorResource> spResource;
};

// Reads the resource name from a save game and looks the resource up again.  src: PC_PDB_2019 0x1410c6990
void CombatBehaviorResetResource::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    BSFixedString resourceID;
    apLoadGameBuffer->FUN_140d06d40(resourceID);
    DAT_146a8c8f0->pController->GetResource(resourceID, spResource);
}
}   // namespace f4m_1410c6990
