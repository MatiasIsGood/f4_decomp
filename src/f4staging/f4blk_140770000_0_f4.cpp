// src/f4staging/f4blk_140770000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140770770
namespace f4m_140770770 {
class NiPoint3_140770770 {
public:
    float x;
    float y;
    float z;
};

struct BSNavmesh_140770770 {
    virtual ~BSNavmesh_140770770();
    volatile long refCount;
};

struct BSNavmeshBounds_140770770 {
    NiPoint3_140770770 minPt;
    NiPoint3_140770770 maxPt;
    uint64_t f18;
    uint64_t f20;
    uint32_t f28;
    uint32_t pad2c;

    BSNavmeshBounds_140770770();
    ~BSNavmeshBounds_140770770();
};

struct BSNavmeshInfo_140770770 {
    uint32_t NavMeshID;
    NiPoint3_140770770 ApproxLocation;
    void* pConnectedDoorsA;
    uint32_t* pAdjacentMeshesA;
    BSTArrayHeapAllocator AdjacentDynamicMeshesAlloc;
    BSTArrayBase AdjacentDynamicMeshesBase;
    uint32_t pad34;
    uint16_t usConnectedDoorCount;
    uint16_t usAdjacentMeshCount;

    uint16_t GetAdjacentMeshCount() const {
        return (uint16_t)(usAdjacentMeshCount + (uint16_t)AdjacentDynamicMeshesBase.size);
    }

    uint32_t GetAdjacentMeshID(uint16_t idx) const {
        uint32_t id = 0;
        if (idx < usAdjacentMeshCount) {
            if (pAdjacentMeshesA) {
                id = pAdjacentMeshesA[idx];
            }
        } else {
            uint16_t dynIdx = (uint16_t)(idx - usAdjacentMeshCount);
            if (dynIdx < AdjacentDynamicMeshesBase.size) {
                id = static_cast<uint32_t*>(AdjacentDynamicMeshesAlloc.data)[dynIdx];
            }
        }
        return id;
    }
};

struct BSNavmeshInfoMap_140770770 {
    virtual void vf0();
    virtual void vf1();
    virtual const BSNavmeshInfo_140770770* GetNavmeshInfo(uint32_t id);
};

struct BSPathing_140770770;
struct Functor_140770770;

extern "C" {
extern BSNavmeshInfoMap_140770770* DAT_145a05f90;
extern BSPathing_140770770* DAT_1458ceb18;

int FUN_140773450(Functor_140770770* functor, const BSNavmeshInfo_140770770* info);
void FUN_142510150(BSNavmeshBounds_140770770* bounds);
void FUN_142510190(BSNavmeshBounds_140770770* bounds);
bool FUN_14250ee30(const BSNavmeshInfo_140770770* info, BSNavmeshBounds_140770770* bounds);
bool FUN_14250edb0(const BSNavmeshInfo_140770770* info, BSNavmesh_140770770** outMesh);
bool FUN_1424b1cd0(const BSNavmesh_140770770* mesh, NiPoint3_140770770* outMin, NiPoint3_140770770* outMax);
bool FUN_14248f400(BSPathing_140770770* pathing, const NiPoint3_140770770* minA, const NiPoint3_140770770* maxA, const NiPoint3_140770770* minB, const NiPoint3_140770770* maxB);
}

inline BSNavmeshBounds_140770770::BSNavmeshBounds_140770770() {
    FUN_142510150(this);
}

inline BSNavmeshBounds_140770770::~BSNavmeshBounds_140770770() {
    FUN_142510190(this);
}

struct NavmeshSmartPtr_140770770 {
    BSNavmesh_140770770* ptr;

    NavmeshSmartPtr_140770770() : ptr(0) {}
    ~NavmeshSmartPtr_140770770() {
        BSNavmesh_140770770* p = ptr;
        if (p && _InterlockedExchangeAdd(&p->refCount, -1) - 1 == 0) {
            delete p;
        }
    }
};

// Recursively traverses connected navmeshes overlapping the query AABB and invokes the functor.
// src: PC_PDB_2019 0x140770770
bool ForEachConnectedNavmeshWithinRadiusRecursive_140770770(
    const BSNavmeshInfo_140770770* apNavmeshInfo,
    const NiPoint3_140770770& arAABBMin,
    const NiPoint3_140770770& arAABBMax,
    Functor_140770770& arFunctor)
{
    bool bContinue = (apNavmeshInfo != 0);
    if (bContinue && FUN_140773450(&arFunctor, apNavmeshInfo) == 1) {
        for (uint16_t i = 0; bContinue && i < apNavmeshInfo->GetAdjacentMeshCount(); ++i) {
            BSNavmeshInfoMap_140770770* pMap = DAT_145a05f90;
            const BSNavmeshInfo_140770770* pAdj = pMap->GetNavmeshInfo(apNavmeshInfo->GetAdjacentMeshID(i));
            if (pAdj) {
                BSNavmeshBounds_140770770 bounds;
                if (FUN_14250ee30(pAdj, &bounds)) {
                    if (FUN_14248f400(DAT_1458ceb18, &bounds.minPt, &bounds.maxPt, &arAABBMin, &arAABBMax)) {
                        bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive_140770770(pAdj, arAABBMin, arAABBMax, arFunctor);
                    }
                } else {
                    NavmeshSmartPtr_140770770 spmesh;
                    if (FUN_14250edb0(pAdj, &spmesh.ptr)) {
                        NiPoint3_140770770 boundsMin;
                        NiPoint3_140770770 boundsMax;
                        if (FUN_1424b1cd0(spmesh.ptr, &boundsMin, &boundsMax)) {
                            if (FUN_14248f400(DAT_1458ceb18, &boundsMin, &boundsMax, &arAABBMin, &arAABBMax)) {
                                bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive_140770770(pAdj, arAABBMin, arAABBMax, arFunctor);
                            }
                        }
                    }
                }
            }
        }
    }
    return bContinue;
}
}   // namespace f4m_140770770

// @f4 0x1407709c0
namespace f4m_1407709c0 {
class NiPoint3_1407709c0 {
public:
    float x;
    float y;
    float z;
};

struct BSNavmesh_1407709c0 {
    virtual ~BSNavmesh_1407709c0();
    volatile long refCount;
};

struct BSNavmeshBounds_1407709c0 {
    NiPoint3_1407709c0 minPt;
    NiPoint3_1407709c0 maxPt;
    uint64_t f18;
    uint64_t f20;
    uint32_t f28;
    uint32_t pad2c;

    BSNavmeshBounds_1407709c0();
    ~BSNavmeshBounds_1407709c0();
};

struct BSNavmeshInfo_1407709c0 {
    uint32_t NavMeshID;
    NiPoint3_1407709c0 ApproxLocation;
    void* pConnectedDoorsA;
    uint32_t* pAdjacentMeshesA;
    BSTArrayHeapAllocator AdjacentDynamicMeshesAlloc;
    BSTArrayBase AdjacentDynamicMeshesBase;
    uint32_t pad34;
    uint16_t usConnectedDoorCount;
    uint16_t usAdjacentMeshCount;

    uint16_t GetAdjacentMeshCount() const {
        return (uint16_t)(usAdjacentMeshCount + (uint16_t)AdjacentDynamicMeshesBase.size);
    }

    uint32_t GetAdjacentMeshID(uint16_t idx) const {
        uint32_t id = 0;
        if (idx < usAdjacentMeshCount) {
            if (pAdjacentMeshesA) {
                id = pAdjacentMeshesA[idx];
            }
        } else {
            uint16_t dynIdx = (uint16_t)(idx - usAdjacentMeshCount);
            if (dynIdx < AdjacentDynamicMeshesBase.size) {
                id = static_cast<uint32_t*>(AdjacentDynamicMeshesAlloc.data)[dynIdx];
            }
        }
        return id;
    }
};

struct BSNavmeshInfoMap_1407709c0 {
    virtual void vf0();
    virtual void vf1();
    virtual const BSNavmeshInfo_1407709c0* GetNavmeshInfo(uint32_t id);
};

struct BSPathing_1407709c0;
struct Functor_1407709c0;

extern "C" {
extern BSNavmeshInfoMap_1407709c0* DAT_145a05f90;
extern BSPathing_1407709c0* DAT_1458ceb18;

int FUN_140773540(Functor_1407709c0* functor, const BSNavmeshInfo_1407709c0* info);
void FUN_142510150(BSNavmeshBounds_1407709c0* bounds);
void FUN_142510190(BSNavmeshBounds_1407709c0* bounds);
bool FUN_14250ee30(const BSNavmeshInfo_1407709c0* info, BSNavmeshBounds_1407709c0* bounds);
bool FUN_14250edb0(const BSNavmeshInfo_1407709c0* info, BSNavmesh_1407709c0** outMesh);
bool FUN_1424b1cd0(const BSNavmesh_1407709c0* mesh, NiPoint3_1407709c0* outMin, NiPoint3_1407709c0* outMax);
bool FUN_14248f400(BSPathing_1407709c0* pathing, const NiPoint3_1407709c0* minA, const NiPoint3_1407709c0* maxA, const NiPoint3_1407709c0* minB, const NiPoint3_1407709c0* maxB);
}

inline BSNavmeshBounds_1407709c0::BSNavmeshBounds_1407709c0() {
    FUN_142510150(this);
}

inline BSNavmeshBounds_1407709c0::~BSNavmeshBounds_1407709c0() {
    FUN_142510190(this);
}

struct NavmeshSmartPtr_1407709c0 {
    BSNavmesh_1407709c0* ptr;

    NavmeshSmartPtr_1407709c0() : ptr(0) {}
    ~NavmeshSmartPtr_1407709c0() {
        BSNavmesh_1407709c0* p = ptr;
        if (p && _InterlockedExchangeAdd(&p->refCount, -1) - 1 == 0) {
            delete p;
        }
    }
};

// Recursively traverses connected navmeshes overlapping the query AABB and invokes the functor.
// src: PC_PDB_2019 0x1407709c0
bool ForEachConnectedNavmeshWithinRadiusRecursive_1407709c0(
    const BSNavmeshInfo_1407709c0* apNavmeshInfo,
    const NiPoint3_1407709c0& arAABBMin,
    const NiPoint3_1407709c0& arAABBMax,
    Functor_1407709c0& arFunctor)
{
    bool bContinue = (apNavmeshInfo != 0);
    if (bContinue && FUN_140773540(&arFunctor, apNavmeshInfo) == 1) {
        for (uint16_t i = 0; bContinue && i < apNavmeshInfo->GetAdjacentMeshCount(); ++i) {
            BSNavmeshInfoMap_1407709c0* pMap = DAT_145a05f90;
            const BSNavmeshInfo_1407709c0* pAdj = pMap->GetNavmeshInfo(apNavmeshInfo->GetAdjacentMeshID(i));
            if (pAdj) {
                BSNavmeshBounds_1407709c0 bounds;
                if (FUN_14250ee30(pAdj, &bounds)) {
                    if (FUN_14248f400(DAT_1458ceb18, &bounds.minPt, &bounds.maxPt, &arAABBMin, &arAABBMax)) {
                        bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive_1407709c0(pAdj, arAABBMin, arAABBMax, arFunctor);
                    }
                } else {
                    NavmeshSmartPtr_1407709c0 spmesh;
                    if (FUN_14250edb0(pAdj, &spmesh.ptr)) {
                        NiPoint3_1407709c0 boundsMin;
                        NiPoint3_1407709c0 boundsMax;
                        if (FUN_1424b1cd0(spmesh.ptr, &boundsMin, &boundsMax)) {
                            if (FUN_14248f400(DAT_1458ceb18, &boundsMin, &boundsMax, &arAABBMin, &arAABBMax)) {
                                bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive_1407709c0(pAdj, arAABBMin, arAABBMax, arFunctor);
                            }
                        }
                    }
                }
            }
        }
    }
    return bContinue;
}
}   // namespace f4m_1407709c0

// @f4 0x140770c10
namespace f4m_140770c10 {
class NiPoint3_140770c10 {
public:
    float x;
    float y;
    float z;
};

struct BSNavmesh_140770c10 {
    virtual ~BSNavmesh_140770c10();
    volatile long refCount;
};

struct BSNavmeshBounds_140770c10 {
    NiPoint3_140770c10 minPt;
    NiPoint3_140770c10 maxPt;
    uint64_t f18;
    uint64_t f20;
    uint32_t f28;
    uint32_t pad2c;

    BSNavmeshBounds_140770c10();
    ~BSNavmeshBounds_140770c10();
};

struct BSNavmeshInfo_140770c10 {
    uint32_t NavMeshID;
    NiPoint3_140770c10 ApproxLocation;
    void* pConnectedDoorsA;
    uint32_t* pAdjacentMeshesA;
    BSTArrayHeapAllocator AdjacentDynamicMeshesAlloc;
    BSTArrayBase AdjacentDynamicMeshesBase;
    uint32_t pad34;
    uint16_t usConnectedDoorCount;
    uint16_t usAdjacentMeshCount;

    uint16_t GetAdjacentMeshCount() const {
        return (uint16_t)(usAdjacentMeshCount + (uint16_t)AdjacentDynamicMeshesBase.size);
    }

    uint32_t GetAdjacentMeshID(uint16_t idx) const {
        uint32_t id = 0;
        if (idx < usAdjacentMeshCount) {
            if (pAdjacentMeshesA) {
                id = pAdjacentMeshesA[idx];
            }
        } else {
            uint16_t dynIdx = (uint16_t)(idx - usAdjacentMeshCount);
            if (dynIdx < AdjacentDynamicMeshesBase.size) {
                id = static_cast<uint32_t*>(AdjacentDynamicMeshesAlloc.data)[dynIdx];
            }
        }
        return id;
    }
};

struct BSNavmeshInfoMap_140770c10 {
    virtual void vf0();
    virtual void vf1();
    virtual const BSNavmeshInfo_140770c10* GetNavmeshInfo(uint32_t id);
};

struct BSPathing_140770c10;
struct Functor_140770c10;

extern "C" {
extern BSNavmeshInfoMap_140770c10* DAT_145a05f90;
extern BSPathing_140770c10* DAT_1458ceb18;

int FUN_140773690(Functor_140770c10* functor, const BSNavmeshInfo_140770c10* info);
void FUN_142510150(BSNavmeshBounds_140770c10* bounds);
void FUN_142510190(BSNavmeshBounds_140770c10* bounds);
bool FUN_14250ee30(const BSNavmeshInfo_140770c10* info, BSNavmeshBounds_140770c10* bounds);
bool FUN_14250edb0(const BSNavmeshInfo_140770c10* info, BSNavmesh_140770c10** outMesh);
bool FUN_1424b1cd0(const BSNavmesh_140770c10* mesh, NiPoint3_140770c10* outMin, NiPoint3_140770c10* outMax);
bool FUN_14248f400(BSPathing_140770c10* pathing, const NiPoint3_140770c10* minA, const NiPoint3_140770c10* maxA, const NiPoint3_140770c10* minB, const NiPoint3_140770c10* maxB);
}

inline BSNavmeshBounds_140770c10::BSNavmeshBounds_140770c10() {
    FUN_142510150(this);
}

inline BSNavmeshBounds_140770c10::~BSNavmeshBounds_140770c10() {
    FUN_142510190(this);
}

struct NavmeshSmartPtr_140770c10 {
    BSNavmesh_140770c10* ptr;

    NavmeshSmartPtr_140770c10() : ptr(0) {}
    ~NavmeshSmartPtr_140770c10() {
        BSNavmesh_140770c10* p = ptr;
        if (p && _InterlockedExchangeAdd(&p->refCount, -1) - 1 == 0) {
            delete p;
        }
    }
};

// Recursively traverses connected navmeshes overlapping the query AABB and invokes the functor.
// src: PC_PDB_2019 0x140770c10
bool ForEachConnectedNavmeshWithinRadiusRecursive_140770c10(
    const BSNavmeshInfo_140770c10* apNavmeshInfo,
    const NiPoint3_140770c10& arAABBMin,
    const NiPoint3_140770c10& arAABBMax,
    Functor_140770c10& arFunctor)
{
    bool bContinue = (apNavmeshInfo != 0);
    if (bContinue && FUN_140773690(&arFunctor, apNavmeshInfo) == 1) {
        for (uint16_t i = 0; bContinue && i < apNavmeshInfo->GetAdjacentMeshCount(); ++i) {
            BSNavmeshInfoMap_140770c10* pMap = DAT_145a05f90;
            const BSNavmeshInfo_140770c10* pAdj = pMap->GetNavmeshInfo(apNavmeshInfo->GetAdjacentMeshID(i));
            if (pAdj) {
                BSNavmeshBounds_140770c10 bounds;
                if (FUN_14250ee30(pAdj, &bounds)) {
                    if (FUN_14248f400(DAT_1458ceb18, &bounds.minPt, &bounds.maxPt, &arAABBMin, &arAABBMax)) {
                        bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive_140770c10(pAdj, arAABBMin, arAABBMax, arFunctor);
                    }
                } else {
                    NavmeshSmartPtr_140770c10 spmesh;
                    if (FUN_14250edb0(pAdj, &spmesh.ptr)) {
                        NiPoint3_140770c10 boundsMin;
                        NiPoint3_140770c10 boundsMax;
                        if (FUN_1424b1cd0(spmesh.ptr, &boundsMin, &boundsMax)) {
                            if (FUN_14248f400(DAT_1458ceb18, &boundsMin, &boundsMax, &arAABBMin, &arAABBMax)) {
                                bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive_140770c10(pAdj, arAABBMin, arAABBMax, arFunctor);
                            }
                        }
                    }
                }
            }
        }
    }
    return bContinue;
}
}   // namespace f4m_140770c10

// @f4 0x140770e60
namespace f4m_140770e60 {
class NiPoint3_140770e60 {
public:
    float x;
    float y;
    float z;
};

struct BSNavmesh_140770e60 {
    virtual ~BSNavmesh_140770e60();
    volatile long refCount;
};

struct BSNavmeshBounds_140770e60 {
    NiPoint3_140770e60 minPt;
    NiPoint3_140770e60 maxPt;
    uint64_t f18;
    uint64_t f20;
    uint32_t f28;
    uint32_t pad2c;

    BSNavmeshBounds_140770e60();
    ~BSNavmeshBounds_140770e60();
};

struct BSNavmeshInfo_140770e60 {
    uint32_t NavMeshID;
    NiPoint3_140770e60 ApproxLocation;
    void* pConnectedDoorsA;
    uint32_t* pAdjacentMeshesA;
    BSTArrayHeapAllocator AdjacentDynamicMeshesAlloc;
    BSTArrayBase AdjacentDynamicMeshesBase;
    uint32_t pad34;
    uint16_t usConnectedDoorCount;
    uint16_t usAdjacentMeshCount;

    uint16_t GetAdjacentMeshCount() const {
        return (uint16_t)(usAdjacentMeshCount + (uint16_t)AdjacentDynamicMeshesBase.size);
    }

    uint32_t GetAdjacentMeshID(uint16_t idx) const {
        uint32_t id = 0;
        if (idx < usAdjacentMeshCount) {
            if (pAdjacentMeshesA) {
                id = pAdjacentMeshesA[idx];
            }
        } else {
            uint16_t dynIdx = (uint16_t)(idx - usAdjacentMeshCount);
            if (dynIdx < AdjacentDynamicMeshesBase.size) {
                id = static_cast<uint32_t*>(AdjacentDynamicMeshesAlloc.data)[dynIdx];
            }
        }
        return id;
    }
};

struct BSNavmeshInfoMap_140770e60 {
    virtual void vf0();
    virtual void vf1();
    virtual const BSNavmeshInfo_140770e60* GetNavmeshInfo(uint32_t id);
};

struct BSPathing_140770e60;
struct Functor_140770e60;

extern "C" {
extern BSNavmeshInfoMap_140770e60* DAT_145a05f90;
extern BSPathing_140770e60* DAT_1458ceb18;

int FUN_140773730(Functor_140770e60* functor, const BSNavmeshInfo_140770e60* info);
void FUN_142510150(BSNavmeshBounds_140770e60* bounds);
void FUN_142510190(BSNavmeshBounds_140770e60* bounds);
bool FUN_14250ee30(const BSNavmeshInfo_140770e60* info, BSNavmeshBounds_140770e60* bounds);
bool FUN_14250edb0(const BSNavmeshInfo_140770e60* info, BSNavmesh_140770e60** outMesh);
bool FUN_1424b1cd0(const BSNavmesh_140770e60* mesh, NiPoint3_140770e60* outMin, NiPoint3_140770e60* outMax);
bool FUN_14248f400(BSPathing_140770e60* pathing, const NiPoint3_140770e60* minA, const NiPoint3_140770e60* maxA, const NiPoint3_140770e60* minB, const NiPoint3_140770e60* maxB);
}

inline BSNavmeshBounds_140770e60::BSNavmeshBounds_140770e60() {
    FUN_142510150(this);
}

inline BSNavmeshBounds_140770e60::~BSNavmeshBounds_140770e60() {
    FUN_142510190(this);
}

struct NavmeshSmartPtr_140770e60 {
    BSNavmesh_140770e60* ptr;

    NavmeshSmartPtr_140770e60() : ptr(0) {}
    ~NavmeshSmartPtr_140770e60() {
        BSNavmesh_140770e60* p = ptr;
        if (p && _InterlockedExchangeAdd(&p->refCount, -1) - 1 == 0) {
            delete p;
        }
    }
};

// Recursively traverses connected navmeshes overlapping the query AABB and invokes the functor.
// src: PC_PDB_2019 0x140770e60
bool ForEachConnectedNavmeshWithinRadiusRecursive_140770e60(
    const BSNavmeshInfo_140770e60* apNavmeshInfo,
    const NiPoint3_140770e60& arAABBMin,
    const NiPoint3_140770e60& arAABBMax,
    Functor_140770e60& arFunctor)
{
    bool bContinue = (apNavmeshInfo != 0);
    if (bContinue && FUN_140773730(&arFunctor, apNavmeshInfo) == 1) {
        for (uint16_t i = 0; bContinue && i < apNavmeshInfo->GetAdjacentMeshCount(); ++i) {
            BSNavmeshInfoMap_140770e60* pMap = DAT_145a05f90;
            const BSNavmeshInfo_140770e60* pAdj = pMap->GetNavmeshInfo(apNavmeshInfo->GetAdjacentMeshID(i));
            if (pAdj) {
                BSNavmeshBounds_140770e60 bounds;
                if (FUN_14250ee30(pAdj, &bounds)) {
                    if (FUN_14248f400(DAT_1458ceb18, &bounds.minPt, &bounds.maxPt, &arAABBMin, &arAABBMax)) {
                        bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive_140770e60(pAdj, arAABBMin, arAABBMax, arFunctor);
                    }
                } else {
                    NavmeshSmartPtr_140770e60 spmesh;
                    if (FUN_14250edb0(pAdj, &spmesh.ptr)) {
                        NiPoint3_140770e60 boundsMin;
                        NiPoint3_140770e60 boundsMax;
                        if (FUN_1424b1cd0(spmesh.ptr, &boundsMin, &boundsMax)) {
                            if (FUN_14248f400(DAT_1458ceb18, &boundsMin, &boundsMax, &arAABBMin, &arAABBMax)) {
                                bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive_140770e60(pAdj, arAABBMin, arAABBMax, arFunctor);
                            }
                        }
                    }
                }
            }
        }
    }
    return bContinue;
}
}   // namespace f4m_140770e60
