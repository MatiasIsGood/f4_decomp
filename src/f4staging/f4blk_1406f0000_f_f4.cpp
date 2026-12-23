// src/f4staging/f4blk_1406f0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1406ff250
#pragma push_macro("VF1")
namespace f4m_1406ff250 {
#define VF1(n) virtual void vf##n();

class TESPackage;
class Actor;
class AIProcess;
class TESObjectREFR;
class BGSPackageDataList;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    uint32_t uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *apObject) {
        T *pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
    T *m_pObject;
};

template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H {};

template <class H>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};

// src: PC_PDB_2019 0x14000ac90
template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
            spSmartPointerOut = 0;
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

// src: PC_PDB_2019 0x14000ab60
template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
public:
    BSPointerHandleSmartPointer(const typename Interface::HandleType &aHandle) {
        Interface::GetSmartPointer(aHandle, *this);
    }
};

class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

extern bool FUN_140d71a40(const Actor *self);
extern bool FUN_14047c9d0(const TESObjectREFR *self);
extern bool FUN_140db8230(Actor *self, int aeState);

class AIProcess {
public:
    ObjectHandle FUN_140e753a0() const;
    ObjectHandle FUN_140e75370() const;
};

struct AITargetContext {
    class Actor *pActor;
    TESPackage *pPackage;
    AITargetContext(Actor *apActor, TESPackage *apPackage) : pActor(apActor), pPackage(apPackage) {}
};

class IAITarget {
public:
    virtual ~IAITarget();
    VF1(1) VF1(2) VF1(3)
    virtual ObjectHandle GetTargetHandle(const AITargetContext &arContext) const;
    VF1(5) VF1(6)
    virtual bool IsAtTarget(const AITargetContext &arContext, TESObjectREFR *apRef) const;
};

class IPackageData {
public:
    virtual ~IPackageData();
    unsigned char flags;
};

class BGSPackageDataTarget : public IAITarget, public IPackageData {
};

class Actor : public TESObjectREFR {
public:
    VF1(1000) VF1(1001) VF1(1002) VF1(1003) VF1(1004) VF1(1005) VF1(1006) VF1(1007) VF1(1008) VF1(1009) VF1(1010) VF1(1011)
    VF1(1012) VF1(1013) VF1(1014) VF1(1015) VF1(1016) VF1(1017) VF1(1018) VF1(1019) VF1(1020) VF1(1021) VF1(1022) VF1(1023)
    VF1(1024) VF1(1025) VF1(1026) VF1(1027) VF1(1028) VF1(1029) VF1(1030) VF1(1031) VF1(1032) VF1(1033) VF1(1034) VF1(1035)
    VF1(1036) VF1(1037) VF1(1038) VF1(1039) VF1(1040) VF1(1041) VF1(1042) VF1(1043) VF1(1044) VF1(1045) VF1(1046) VF1(1047)
    VF1(1048) VF1(1049) VF1(1050) VF1(1051) VF1(1052) VF1(1053) VF1(1054) VF1(1055) VF1(1056) VF1(1057) VF1(1058) VF1(1059)
    VF1(1060) VF1(1061) VF1(1062) VF1(1063) VF1(1064) VF1(1065) VF1(1066) VF1(1067) VF1(1068) VF1(1069) VF1(1070) VF1(1071)
    VF1(1072) VF1(1073) VF1(1074) VF1(1075) VF1(1076) VF1(1077) VF1(1078) VF1(1079) VF1(1080) VF1(1081) VF1(1082) VF1(1083)
    VF1(1084) VF1(1085) VF1(1086) VF1(1087) VF1(1088)
    virtual void vf2d0();
    VF1(2000) VF1(2001) VF1(2002) VF1(2003) VF1(2004) VF1(2005) VF1(2006) VF1(2007) VF1(2008) VF1(2009) VF1(2010) VF1(2011) VF1(2012) VF1(2013) VF1(2014) VF1(2015) VF1(2016) VF1(2017) VF1(2018) VF1(2019) VF1(2020) VF1(2021) VF1(2022) VF1(2023) VF1(2024) VF1(2025) VF1(2026) VF1(2027) VF1(2028) VF1(2029) VF1(2030) VF1(2031) VF1(2032) VF1(2033) VF1(2034) VF1(2035) VF1(2036) VF1(2037) VF1(2038) VF1(2039) VF1(2040) VF1(2041) VF1(2042) VF1(2043) VF1(2044) VF1(2045) VF1(2046) VF1(2047) VF1(2048) VF1(2049) VF1(2050) VF1(2051) VF1(2052) VF1(2053) VF1(2054) VF1(2055) VF1(2056) VF1(2057) VF1(2058) VF1(2059) VF1(2060) VF1(2061) VF1(2062) VF1(2063) VF1(2064) VF1(2065) VF1(2066) VF1(2067) VF1(2068) VF1(2069) VF1(2070) VF1(2071) VF1(2072) VF1(2073) VF1(2074) VF1(2075) VF1(2076) VF1(2077) VF1(2078) VF1(2079) VF1(2080) VF1(2081) VF1(2082) VF1(2083) VF1(2084) VF1(2085) VF1(2086)
    virtual void *vf590();
    char pad30[0x300 - 0x30];
    AIProcess *pCurrentProcess;
};

struct PackageContext {
    Actor *pActor;
    TESPackage *pPackage;
    BGSPackageDataList *pData;
};

class BGSProcessContext {
public:
    PackageContext *pPackageContext;
};

class BGSVisitProceduresInitActorLocation;
extern void FUN_140716f70(BGSVisitProceduresInitActorLocation *self, const IAITarget *apTarg);

class BGSProcedureBase {
public:
    struct ParameterArray {
        void *entries;
        unsigned capacity;
        unsigned size;
        bool bPointerMode;
        IPackageData *FUN_1406c09e0(unsigned aiIndex, BGSPackageDataList &aPackageDataList) const;
    };
    virtual ~BGSProcedureBase();
    ParameterArray Parameters;
};

class BGSProcedureSit : public BGSProcedureBase {
public:
    virtual void InitActorLocation(BGSProcessContext &arContext, BGSVisitProceduresInitActorLocation &arVisitor) const;
};

// src: PC_PDB_2019 0x1406ff250
void BGSProcedureSit::InitActorLocation(BGSProcessContext &arContext, BGSVisitProceduresInitActorLocation &arVisitor) const {
    BGSPackageDataList &rData = *arContext.pPackageContext->pData;
    Actor *pActor = arContext.pPackageContext->pActor;
    IPackageData *pData = Parameters.FUN_1406c09e0(0, rData);
    if (!pData)
        return;
    IAITarget *pTarget = static_cast<BGSPackageDataTarget *>(pData);
    if (!pTarget)
        return;
    AITargetContext targContext(pActor, arContext.pPackageContext->pPackage);
    BSPointerHandleSmartPointer<RefManager> spoccupiedFurniture(pActor->pCurrentProcess->FUN_140e753a0());
    bool bAtFurniture = spoccupiedFurniture && pTarget->IsAtTarget(targContext, spoccupiedFurniture);
    if (pActor->vf590() && bAtFurniture)
        return;
    FUN_140716f70(&arVisitor, pTarget);
    if (FUN_140d71a40(pActor)) {
        BSPointerHandleSmartPointer<RefManager> spcurrentFurniture(pActor->pCurrentProcess->FUN_140e75370());
        if (!(spcurrentFurniture && pTarget->IsAtTarget(targContext, spcurrentFurniture))) {
            ObjectHandle hfurniture = pTarget->GetTargetHandle(targContext);
            NiPointer<TESObjectREFR> spfurniture;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hfurniture, spfurniture);
            if (spfurniture && FUN_14047c9d0(spfurniture))
                FUN_140db8230(pActor, 5);
        }
    }
}
}   // namespace f4m_1406ff250
#pragma pop_macro("VF1")
