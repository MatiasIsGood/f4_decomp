// src/f4staging/f4blk_140090000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <new>
#include "Setting.h"

// @f4 0x140095130
namespace f4m_140095130 {
// src: PDB 1.10.155 (base)
class NiObject : public NiRefObject
{
};

// src: PDB 1.10.155 (base)
class bhkWorld : public NiObject
{
};

// src: PDB 1.10.155 (base)
class CellHfCollision : public NiRefObject
{
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion, Acquire, Release and their parameters)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (members)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;      // 08
    uint16_t usFlags;        // 10
    uint8_t cEtype;          // 12
    uint8_t unknown013[0x5];
};

// src: PDB 1.10.155 (members)
class ExtraHavok : public BSExtraData
{
public:
    NiPointer<bhkWorld> spWorld;                    // 18
    NiPointer<CellHfCollision> spCellHfCollision;   // 20
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(uint8_t acType) const;
    CellHfCollision* GetCellHfCollision() const;
};

// src: PC_PDB_2019 0x140095130
CellHfCollision* ExtraDataList::GetCellHfCollision() const
{
    ExtraHavok* pExtra = static_cast<ExtraHavok*>(GetExtraData(1));
    return pExtra ? pExtra->spCellHfCollision : NiPointer<CellHfCollision>();
}
}   // namespace f4m_140095130

// @f4 0x1400951e0
namespace f4m_1400951e0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_1400951e0
{
    explicit ScopedMemoryContext_1400951e0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1400951e0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class TESRegionList
{
public:
    virtual ~TESRegionList();
};

class BSExtraData
{
public:
    char pad00[0x18];
};

class ExtraRegionList : public BSExtraData
{
public:
    ExtraRegionList(TESRegionList* apList) throw();

    TESRegionList* pRegionList;     // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(uint8_t type) const throw();
    BSExtraData* AddExtra(BSExtraData* apExtra) throw();
    bool RemoveExtra(uint8_t type) throw();
    void SetRegionList(TESRegionList* apList);
};

// src: PC_PDB_2019 0x1400951e0
void ExtraDataList::SetRegionList(TESRegionList* apList)
{
    ScopedMemoryContext_1400951e0 scope(0x5e);
    if (apList)
    {
        ExtraRegionList* extra = (ExtraRegionList*)GetExtraData(4);
        if (extra)
        {
            TESRegionList* old = extra->pRegionList;
            if (old && old != apList)
                delete old;
            extra->pRegionList = apList;
        }
        else
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
            extra = memory ? new (memory) ExtraRegionList(apList) : 0;
            AddExtra(extra);
        }
    }
    else
    {
        RemoveExtra(4);
    }
}
}   // namespace f4m_1400951e0

// @f4 0x140095540
namespace f4m_140095540 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};
enum EXTRA_DATA_TYPE {
    kExtraData_CellSkyRegion = 0x08
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    BSExtraData() : pNext(nullptr) {}
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

class TESRegion;

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraCellSkyRegion : public BSExtraData {
public:
    explicit ExtraCellSkyRegion(TESRegion* apRegion);
    virtual ~ExtraCellSkyRegion();

    TESRegion* pSkyRegion;  // 18
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetSkyRegion(TESRegion* apRegion);
};

// src: PC_PDB_2019 0x140095540
void ExtraDataList::SetSkyRegion(TESRegion* apRegion)
{
    ScopedMemoryContext context(94);
    if (apRegion) {
        ExtraCellSkyRegion* pExtra = static_cast<ExtraCellSkyRegion*>(FUN_1400436a0(this, kExtraData_CellSkyRegion));
        if (pExtra) {
            pExtra->pSkyRegion = apRegion;
        } else {
            AddExtra(new ExtraCellSkyRegion(apRegion));
        }
    } else {
        RemoveExtra(kExtraData_CellSkyRegion);
    }
}
}   // namespace f4m_140095540

// @f4 0x1400959c0
namespace f4m_1400959c0 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};
enum EXTRA_DATA_TYPE {
    kExtraData_NavMeshPortal = 0x57
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

class NavMesh;

// Reasoned layout.
struct NavMeshPortalData {
    NavMeshPortalData(const NavMeshPortalData& arData) : pNavMesh(arData.pNavMesh), usTriangle(arData.usTriangle) {}

    NavMesh* pNavMesh;    // 00
    uint16_t usTriangle;  // 08
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraNavMeshPortal : public BSExtraData {
public:
    explicit ExtraNavMeshPortal(NavMeshPortalData aData) : BSExtraData(kExtraData_NavMeshPortal), kData(aData) {}
    virtual ~ExtraNavMeshPortal();

    NavMeshPortalData kData;  // 18
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetNavMeshPortal(ExtraNavMeshPortal* apPortal);
};

// src: PC_PDB_2019 0x1400959c0
void ExtraDataList::SetNavMeshPortal(ExtraNavMeshPortal* apPortal)
{
    ScopedMemoryContext context(94);
    if (!FUN_1400436a0(this, kExtraData_NavMeshPortal)) {
        ExtraNavMeshPortal* pExtra = new ExtraNavMeshPortal(apPortal->kData);
        AddExtra(pExtra);
    }
}
}   // namespace f4m_1400959c0

// @f4 0x140095ab0
namespace f4m_140095ab0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern const char DAT_142c52cb0[];

struct ScopedMemoryContext_140095ab0
{
    explicit ScopedMemoryContext_140095ab0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140095ab0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

void SaveGameWarning(const char* fmt, ...);

class BSExtraData
{
public:
    char pad00[0x18];
};

class ExtraSavedAnimation : public BSExtraData
{
public:
    ExtraSavedAnimation() throw();
    void DeleteBuffer() throw();

    void* buffer;       // 0x18
};

class BGSLoadGameSubBuffer
{
public:
    void* Buffer;
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(uint8_t type) const throw();
    bool RemoveExtra(uint8_t type) throw();
    BSExtraData* AddExtra(BSExtraData* extra) throw();

    void SetSavedAnimation(const BGSLoadGameSubBuffer& arBuffer);
};

// src: PC_PDB_2019 0x140095ab0
void ExtraDataList::SetSavedAnimation(const BGSLoadGameSubBuffer& arBuffer)
{
    ScopedMemoryContext_140095ab0 scope(0x5e);
    if (!arBuffer.Buffer)
    {
        RemoveExtra(0x41);
        return;
    }
    ExtraSavedAnimation* extra = (ExtraSavedAnimation*)GetExtraData(0x41);
    if (extra)
    {
        SaveGameWarning(DAT_142c52cb0);
        extra->DeleteBuffer();
    }
    else
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
        extra = memory ? new (memory) ExtraSavedAnimation() : 0;
        AddExtra(extra);
    }
    extra->buffer = arBuffer.Buffer;
}
}   // namespace f4m_140095ab0
