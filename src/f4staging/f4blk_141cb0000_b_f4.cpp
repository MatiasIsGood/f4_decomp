// src/f4staging/f4blk_141cb0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141cbbce0
namespace f4m_141cbbce0 {
extern long DAT_145c08e70;
class NiRefObject {
public:
    virtual ~NiRefObject();
    unsigned int m_uiRefCount;
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
};
void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);
template<class T> class PortalArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    PortalArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
};
template<class T> struct NiPointer { T* pObject; NiPointer() : pObject(0) {} };
struct PortalMapTraits {};
struct PortalHashPolicy {};
class PortalMapKernel : public PortalMapTraits, public PortalHashPolicy {
public:
    unsigned int uiSize, uiFree, uiLastFree;
    void* pTerminator;
    PortalMapKernel(void* terminator) : pTerminator(terminator) { uiSize=0; uiFree=0; uiLastFree=0; }
};
struct PortalMapAllocator {};
class PortalScatterTable : public PortalMapKernel, public PortalMapAllocator {
public:
    void* pTable;
    PortalScatterTable(void* terminator) : PortalMapKernel(terminator), pTable(0) {}
};
struct PortalHashMapTraits {};
class PortalVisibilityMap : public PortalHashMapTraits, public PortalScatterTable {
public:
    PortalVisibilityMap(void* terminator) : PortalScatterTable(terminator) {}
};
class NiPlane { public: NiPoint3 m_kNormal; float m_fConstant; };
class NiFrustumPlanes { public: NiPlane m_akCullingPlanes[6]; unsigned int m_uiActivePlanes, m_uiBasePlaneStates, m_Pad[2]; };
class NiCamera;
namespace BSCoreUtils { class BSCPUFeatures; }
class BSCompoundFrustum {
public:
    struct FunctionOp;
    PortalArray<NiFrustumPlanes> kPlanes;
    PortalArray<FunctionOp> kFunctionOperators;
    NiFrustumPlanes kViewFrustum;
    NiPoint3 kViewPosition;
    const NiCamera* pCamera;
    const BSCoreUtils::BSCPUFeatures* pCPUFeatures;
    int iFreePlane, iFreeOp, iFirstOp;
    bool bSkipViewFrustum, bPrethreaded;
    BSCompoundFrustum();
};
class BSPortalGraph;
class BSMultiBoundRoom;
extern unsigned int DAT_14384e288;
class BSPortalGraphEntry : public NiRefObject {
public:
    BSPortalGraph* pPortalGraph;
    PortalArray<NiPointer<BSMultiBoundRoom> > lMultiBoundRoomAccumList;
    NiPointer<BSMultiBoundRoom> spMultiBoundRoomRoot;
    PortalVisibilityMap kVisibilityMap;
    BSCompoundFrustum kCompoundFrustum;
    bool bVisibleUnboundSpace, bEnableAccumulation;
    enum PGE_ROOTVIS { ROOT_NONE=0 } kRootVisibilityType;
    unsigned int uiWorldID;
    BSPortalGraphEntry();
    virtual ~BSPortalGraphEntry();
};
// src: PC_PDB_2019 0x141cbbce0
BSPortalGraphEntry::BSPortalGraphEntry() : kVisibilityMap(&DAT_14384e288)
{
    pPortalGraph = 0;
    uiWorldID = 0;
    bVisibleUnboundSpace = true;
    bEnableAccumulation = true;
}
}   // namespace f4m_141cbbce0
