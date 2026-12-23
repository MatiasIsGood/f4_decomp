// src/f4staging/f4blk_140370000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x140371380
namespace f4m_140371380 {
extern "C" {
__declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
__declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);
__declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long lReleaseCount, long* lpPreviousCount);
__declspec(dllimport) int __stdcall SetEvent(void* hEvent);
}

class NiNode;
class NiRTTI;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;

// src: reasoned (Gamebryo NiObject type queries; MSVC orders the IsNode overloads in reverse)
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
};

class NiAVObject : public NiObject
{
};

class BSGeometry : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { T* pObject = m_pObject; if (pObject) pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;              // 0x8
    unsigned short m_usMaxSize; // 0x10
    unsigned short m_usSize;    // 0x12
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    unsigned char pad_0010[0x110];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

namespace BSGraphics
{
    class Context;
    class Renderer
    {
    public:
        void SetContext(Context* pContext);
    };
}

extern BSGraphics::Renderer DAT_1461e0900;

namespace BSVisit
{
    enum BSVisitControl { BS_VISIT_CONTINUE, BS_VISIT_STOP };
}

namespace BGSCombinedCellGeometryDB
{
    class LoadTask
    {
    public:
        virtual ~LoadTask();
        unsigned int DecRefCount() { unsigned int uiCount = _InterlockedDecrement(&m_refCount); if (!uiCount) delete this; return uiCount; }
        void ProcessTriShape(BSTriShape* pTriShape);

        unsigned char pad_0008[0x28];
        long m_refCount;              // 0x30
        unsigned int m_eState;        // 0x34
        unsigned char pad_0038[0xf4];
        long m_iPendingUnpacks;       // 0x12c
        long m_iFinishedUnpacks;      // 0x130
    };

    namespace Unpacker
    {
        struct Data
        {
            NiPointer<NiAVObject> spRoot;
            NiPointer<LoadTask> spTask;
        };

        class DataQueue
        {
        public:
            virtual ~DataQueue();
            virtual bool Push(const Data& kData);
            virtual bool TryPush(const Data& kData);
            virtual bool Pop(Data& kData);
            virtual bool TryPop(Data& kData);
        };

        class ThreadData : public DataQueue
        {
        public:
            unsigned char pad_0008[0x604f8];
            void* hWorkSemaphore;     // 0x60500
            void* hQueueSemaphore;    // 0x60508
            void* hPausedEvent;       // 0x60510
            void* hResumeEvent;       // 0x60518
            unsigned char pad_60520[0x28];
            long iThreadCount;        // 0x60548
            long iRunningCount;       // 0x6054c
            unsigned char pad_60550[0x4];
            volatile bool bPause;              // 0x60554
            volatile bool bQuit;               // 0x60555
        };

        class BSThread
        {
        public:
            virtual ~BSThread();
            virtual unsigned int ThreadProc();
            unsigned char pad_0008[0x48];
        };

        class Thread : public BSThread
        {
        public:
            virtual unsigned int ThreadProc();

            ThreadData* pData;   // 0x50
        };
    }
}

// The visitor ThreadProc hands each unpacked geometry to.
struct Lambda_140361ff0
{
    BGSCombinedCellGeometryDB::LoadTask* pTask;
    BSVisit::BSVisitControl operator()(BSGeometry* pGeometry) const;
};

inline BSVisit::BSVisitControl Lambda_140361ff0::operator()(BSGeometry* pGeometry) const
{
    BGSCombinedCellGeometryDB::LoadTask* pLoadTask = pTask;
    if (pLoadTask->m_eState != 6)
    {
        BSTriShape* pTriShape = pGeometry->IsTriShape();
        if (pTriShape)
            pLoadTask->ProcessTriShape(pTriShape);
    }
    return BSVisit::BS_VISIT_CONTINUE;
}

// BSVisit::TraverseScenegraphGeometries<lambda>
BSVisit::BSVisitControl FUN_140361ff0(NiAVObject* pObject, Lambda_140361ff0& kVisitor)
{
    BSVisit::BSVisitControl eControl = BSVisit::BS_VISIT_CONTINUE;
    if (pObject)
    {
        BSGeometry* pGeometry = pObject->IsGeometry();
        if (pGeometry)
        {
            eControl = kVisitor(pGeometry);
        }
        else
        {
            NiNode* pNode = pObject->IsNode();
            if (pNode)
            {
                unsigned int uiCount = pNode->m_kChildren.GetSize();
                for (unsigned int i = 0; i < uiCount && eControl != BSVisit::BS_VISIT_STOP; ++i)
                    eControl = FUN_140361ff0(pNode->m_kChildren.GetAt(i), kVisitor);
            }
        }
    }
    return eControl;
}

// src: PC_PDB_2019 0x140371380
unsigned int BGSCombinedCellGeometryDB::Unpacker::Thread::ThreadProc()
{
    DAT_1461e0900.SetContext(0);
    _InterlockedIncrement(&pData->iThreadCount);
    _InterlockedIncrement(&pData->iRunningCount);
    while (!pData->bQuit)
    {
        WaitForSingleObject(pData->hWorkSemaphore, 0xffffffff);
        Data data;
        while (!pData->bQuit && !pData->bPause && pData->TryPop(data))
        {
            ReleaseSemaphore(pData->hQueueSemaphore, 1, 0);
            LoadTask* pTask = data.spTask;
            Lambda_140361ff0 kVisitor = { pTask };
            FUN_140361ff0(data.spRoot, kVisitor);
            _mm_mfence();
            _InterlockedIncrement(&pTask->m_iFinishedUnpacks);
            _InterlockedDecrement(&pTask->m_iPendingUnpacks);
        }
        if (pData->bPause)
        {
            if (!_InterlockedDecrement(&pData->iRunningCount))
                SetEvent(pData->hPausedEvent);
            WaitForSingleObjectEx(pData->hResumeEvent, 0xffffffff, 0);
            _InterlockedIncrement(&pData->iRunningCount);
        }
    }
    _InterlockedDecrement(&pData->iThreadCount);
    return 0;
}
}   // namespace f4m_140371380
