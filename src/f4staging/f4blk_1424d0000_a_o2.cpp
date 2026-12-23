// src/f4staging/f4blk_1424d0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <type_traits>

// @f4 0x1424da020
namespace f4m_1424da020 {
struct Object;

struct Object
{
	char pad00[0x50];
	BSTArrayHeapAllocator k50;
	unsigned int u60;
	char pad64[0x34];
	unsigned __int64 u98;
	unsigned __int64 ua0;
	unsigned __int64 ua8;
	unsigned char ub0;
};

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void*, unsigned long, int);
void FUN_1424e55a0(void*, unsigned int, unsigned int);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void*);

void FUN_1424da020(Object* apThis, unsigned int auiArg1)
{
	apThis->ub0 = 1;
	if (apThis->ua8)
	{
	WaitForSingleObjectEx((void*)apThis->ua0, (unsigned int)auiArg1 | 0xffffffff, 0);
	}
	if (apThis->k50.data)
	{
	FUN_1424e55a0(&apThis->k50, 0, apThis->u60);
	apThis->k50.Deallocate();
	apThis->u60 = 0;
	}
	SetEvent((void*)apThis->u98);
}
}   // namespace f4m_1424da020

// @f4 0x1424da0a0
namespace f4m_1424da0a0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* h, unsigned long ms, int alertable);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* h);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* h);

class BSEventFlag
{
public:
    void Wait()  { WaitForSingleObjectEx(handle, 0xFFFFFFFF, 0); }
    void Reset() { ResetEvent(handle); }
    void Set()   { SetEvent(handle); }

    void* handle;
};

class BSThread
{
public:
    virtual ~BSThread();
    virtual unsigned int ThreadProc();

    char pad08[0x40];
    bool IsRunning() const { return running; }
    volatile bool running;                   // 0x48
    char pad49[0x50 - 0x49];
};

namespace DynamicNavmesh
{
    class BuildTask;

    class BuildThread : public BSThread
    {
    public:
        virtual unsigned int ThreadProc();
        void Build();

        char arrays[0x98 - 0x50];
        BSEventFlag HasWork;        // 0x98
        BSEventFlag WorkComplete;   // 0xa0
        BuildTask* spBuildTask;     // 0xa8
        bool Exiting;               // 0xb0
    };

    // src: PC_PDB_2019 0x1424da0a0
    unsigned int BuildThread::ThreadProc()
    {
        while (running && !Exiting)
        {
            HasWork.Wait();
            HasWork.Reset();
            WorkComplete.Reset();
            if (spBuildTask && !Exiting)
                Build();
            WorkComplete.Set();
        }
        return 0;
    }
}
}   // namespace f4m_1424da0a0

// @f4 0x1424da1f0
namespace f4m_1424da1f0 {
// src: RTTI
class BSThread {
public:
    virtual ~BSThread();

private:
    // The derived class layout gives the extent of the thread state.
    std::aligned_storage<0x48, 8>::type threadState;
};

class TESFile;

// src: RTTI
class TESChildCell {
public:
    virtual ~TESChildCell();
};

// src: RTTI
class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual unsigned int GetNavmeshID() const;  // src: reasoned name
};

// src: RTTI
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {};

class NavMeshInfo {
public:
    unsigned int GetNavmeshID() const { return navmeshID; }  // src: reasoned name

private:
    unsigned int navmeshID;
};

class BSNavmeshObstacleData;

template <class T>
class NiPointer {
    T* pointer;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pointer; }
    T* get() const { return pointer; }

private:
    T* pointer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    T& operator[](unsigned int index) { return GetData()[index]; }
};

namespace DynamicNavmesh {
class BuildThread : public BSThread {
    struct NavmeshReplacementRecord {
        NavMeshInfo* pInfo;
        BSTSmartPointer<NavMesh> spNewNavmesh;
        BSTSmartPointer<NavMesh> spOriginalNavmesh;
        BSTArray<NiPointer<BSNavmeshObstacleData>> spObstaclesA;
    };

    NavmeshReplacementRecord* GetNavmeshReplacementRecord(unsigned int aNavmeshID);

    BSTArray<NavmeshReplacementRecord> CurrentNavmeshReplacementsA;
};
}

// src: PC_PDB_2019 0x1424da1f0
DynamicNavmesh::BuildThread::NavmeshReplacementRecord*
DynamicNavmesh::BuildThread::GetNavmeshReplacementRecord(unsigned int aNavmeshID)
{
    NavmeshReplacementRecord* result = nullptr;
    const unsigned int count = CurrentNavmeshReplacementsA.size;
    unsigned int i = 0;
    for (__int64 index = 0; index < count; ++i, ++index) {
        const NavmeshReplacementRecord& record = CurrentNavmeshReplacementsA.GetData()[index];
        if (record.spOriginalNavmesh->GetNavmeshID() == aNavmeshID ||
            (record.spNewNavmesh.get() && record.spNewNavmesh->GetNavmeshID() == aNavmeshID) ||
            record.pInfo->GetNavmeshID() == aNavmeshID) {
            result = &CurrentNavmeshReplacementsA[i];
            break;
        }
    }
    return result;
}
}   // namespace f4m_1424da1f0
