// src/f4staging/f4blk_140530000_5_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>

// @f4 0x140535cb0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140535cb0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// The game's BSTArray over the scrap heap: the allocator, then the count.
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray(uint32_t auiInitialCount)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        InitialReserve(functor, auiInitialCount, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (QBuffer()) {
            T* pItem = static_cast<T*>(QBuffer());
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i) {
                pItem->~T();
                ++pItem;
            }
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
    }
    void push_back(const T& aItem)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, QAllocSize(), sizeof(T));
        if (uiIndex != 0xFFFFFFFF) {
            T* pSlot = static_cast<T*>(QBuffer()) + uiIndex;
            if (pSlot)
                new (pSlot) T(aItem);
        }
    }
};

template <unsigned int N>
class BSStaticStringT {
public:
    ~BSStaticStringT()
    {
        if (pString)
            pString = 0;
    }

    char cBuffer[N];
    char* pString;
    uint32_t uiLength;
};

class BSHandleRefObject : public NiRefObject {
public:
    uint32_t GetIndex() const { return m_uiRefCount >> 11; }
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRef()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& aPtr) : m_pObject(aPtr.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRef();
        m_pObject = aPtr.m_pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRef();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRef();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HANDLE {
};

class HandleManager;

template <class T, class MANAGER>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

class BSTEventSinkBase {
public:
    virtual ~BSTEventSinkBase();
};

class IAnimationStreamWrite;

namespace {
    class ForceReloadLoadingTask;
}

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    bool HasAnimationGraphManager() const;
    bool SaveAnimationGraphManager(IAnimationStreamWrite& arStream, bool abSaveState) const;
protected:
    void ClearAnimationGraphManager();
    friend class ForceReloadLoadingTask;
};

class BGSLoadGameSubBuffer;
class ExtraDataList {
public:
    void SetSavedAnimation(const BGSLoadGameSubBuffer& arBuffer);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSinkBase {
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual void unresolved_vfunc_140();
    virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142();
    // slot 143 (+0x478): fills the animation graph project paths to load for this reference
    virtual bool GetAnimationGraphProjects(bool abForceDefault, BSScrapArray<BSStaticStringT<260> >& arProjects);

    BSTEventSinkBase* pAnimGraphEventSink;      // 0x38
    BSTEventSinkBase* pInventoryEventSink;      // 0x40
    IAnimationGraphManagerHolder animGraphHolder;   // 0x48
    void* pKeywordFormBase;                     // 0x50
    void* pActorValueOwner;                     // 0x58
    uint8_t cReferenceData[0xa0];               // 0x60
    ExtraDataList* pExtraList;                  // 0x100
};

class Actor : public TESObjectREFR {
};
uint32_t FUN_140db8920(const Actor* apActor);

class BGSChangeFlags {
public:
    BGSChangeFlags(uint32_t auiFlags) : uiFlags(auiFlags) {}
    uint32_t uiFlags;
};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    char* pBuffer;                  // 0x8
    uint32_t uiBufferSize;          // 0x10
    uint32_t uiBufferPosition;      // 0x14
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    void SetHeader(uint32_t auiFormID, BGSChangeFlags aChangeFlags, ENUM_FORM_ID aeFormType, uint8_t acVersion);

    uint32_t uiFormID;              // 0x18
    uint32_t uiChangeFlags;         // 0x1c
    uint32_t uiDataLength;          // 0x20
    TESForm* pForm;                 // 0x28
};

class BGSSaveLoadManager {
public:
    uint8_t GetMinorVersion();
};
extern BGSSaveLoadManager* DAT_145a735c8;

class BGSLoadGameSubBuffer {
public:
    BGSLoadGameSubBuffer(BGSSaveFormBuffer& arBuffer);

    char* pBuffer;
};

class IAnimationStreamWrite {
public:
    virtual ~IAnimationStreamWrite();
};

class AnimationStreamSaveGame : public IAnimationStreamWrite {
public:
    AnimationStreamSaveGame(BGSSaveFormBuffer& arBuffer) : rBuffer(arBuffer) {}
    virtual ~AnimationStreamSaveGame();

    BGSSaveFormBuffer& rBuffer;
};

enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_LOW = 3
};

class QueuedFile {
public:
    virtual ~QueuedFile();
    __forceinline void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    void IncRef() { _InterlockedIncrement(&iRefCount); }

    uint8_t cTaskData[0x28];        // 0x8
    long iRefCount;                 // 0x30
    uint8_t cFileData[0x2c];        // 0x34
};

namespace BSResource {
    class IEntryDB {
    public:
        class PostFlushNotify {
        public:
            virtual ~PostFlushNotify();
        };
    };
}

class IAnimationGraphManagerLoadingTask : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
protected:
    IAnimationGraphManagerLoadingTask(const BSScrapArray<BSStaticStringT<260> >& arProjects, IO_TASK_PRIORITY aePriority);
public:
    virtual ~IAnimationGraphManagerLoadingTask();

    uint8_t cLoadData[0x2b0];       // 0x68
};

namespace {
    class ForceReloadLoadingTask : public IAnimationGraphManagerLoadingTask {
    public:
        ForceReloadLoadingTask(const BSScrapArray<BSStaticStringT<260> >& arProjects, Actor* apActor)
            : IAnimationGraphManagerLoadingTask(arProjects, IO_TASK_PRIORITY_LOW), pActor(apActor)
        {
            apActor->animGraphHolder.ClearAnimationGraphManager();
        }
        virtual ~ForceReloadLoadingTask();

        Actor* pActor;              // 0x318
    };
}

// One slot of the handle manager's table: the in-use and age bits, and the object.
struct HandleEntry {
    uint32_t iBits;
    BSHandleRefObject* pPointer;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x140023740
template <class T, class MANAGER>
bool BSPointerHandleManagerInterface<T, MANAGER>::GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
{
    uint32_t uiHandle = arHandle.iHandle;
    if (uiHandle) {
        uint32_t uiIndex = uiHandle & 0x1FFFFF;
        uint32_t uiAge = uiHandle & 0x3E00000;
        HandleEntry& rEntry = DAT_1438cd030[uiIndex];
        arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
        if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3E00000) != uiAge || arSmartPointerOut->GetIndex() != uiIndex) {
            arHandle.iHandle = 0;
            arSmartPointerOut = 0;
        }
    } else {
        arSmartPointerOut = 0;
    }
    return arSmartPointerOut != 0;
}

// The closure of the console command's lambda: everything is captured by reference.
struct ForceReloadAnimationsSaver {
    BGSSaveFormBuffer& rSaveBuffer;
    BSScrapArray<ForceReloadLoadingTask*>& rTasks;
    BSScrapArray<NiPointer<Actor> >& rActors;

    BSContainer::ForEachResult operator()(BSPointerHandle<Actor>& arhActorHandle) const;
};

// src: PC_PDB_2019 0x140535cb0
BSContainer::ForEachResult ForceReloadAnimationsSaver::operator()(BSPointerHandle<Actor>& arhActorHandle) const
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arhActorHandle, spactor);
    if (spactor && FUN_140db8920(spactor) <= 1 && spactor->animGraphHolder.HasAnimationGraphManager()) {
        rSaveBuffer.uiBufferPosition = 0;
        ENUM_FORM_ID eFormType = static_cast<ENUM_FORM_ID>(spactor->cFormType);
        const BGSChangeFlags& changeFlags = BGSChangeFlags(0);
        uint32_t uiFormID = spactor->iFormID;
        rSaveBuffer.SetHeader(uiFormID, changeFlags, eFormType, DAT_145a735c8->GetMinorVersion());
        rSaveBuffer.pForm = spactor;
        AnimationStreamSaveGame saveStream(rSaveBuffer);
        spactor->animGraphHolder.SaveAnimationGraphManager(saveStream, true);
        BSScrapArray<BSStaticStringT<260> > projectsToLoad(2);
        if (spactor->GetAnimationGraphProjects(false, projectsToLoad)) {
            BGSLoadGameSubBuffer subBuffer(rSaveBuffer);
            spactor->pExtraList->SetSavedAnimation(subBuffer);
            ForceReloadLoadingTask* ptask = new ForceReloadLoadingTask(projectsToLoad, spactor);
            ptask->IncRef();
            rTasks.push_back(ptask);
            rActors.push_back(spactor);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140535cb0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
