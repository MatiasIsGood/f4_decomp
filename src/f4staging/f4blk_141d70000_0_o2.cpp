// src/f4staging/f4blk_141d70000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "BSTArray_inst.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "hkPlanarPrelude.h"

// @f4 0x141d705c0
namespace f4m_141d705c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void* DAT_142c175d0;
extern "C" void* DAT_146542c48;
extern "C" uint32_t DAT_145b02960;

extern "C" void FUN_141d705c0()
{
    if (DAT_146542c48 == nullptr)
        return;
    void* value = TlsGetValue(DAT_145b02960);
    if (value == nullptr)
        return;
    void* obj = DAT_146542c48;
    void** vtable = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void (*)(void*, void*)>(vtable[0xC])(obj, value);
}
}   // namespace f4m_141d705c0

// @f4 0x141d70600
namespace f4m_141d70600 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

extern "C" void* DAT_146542c48;
extern "C" uint32_t DAT_145b02960;

extern "C" void FUN_141d70600()
{
    if (DAT_146542c48 == nullptr)
        return;
    void* value = TlsGetValue(DAT_145b02960);
    if (value == nullptr)
        return;
    void** obj = reinterpret_cast<void**>(DAT_146542c48);
    void** vtable = reinterpret_cast<void**>(*obj);
    typedef void (*Func)(void*);
    Func func = reinterpret_cast<Func>(vtable[0x70 / 8]);
    func(obj);
}
}   // namespace f4m_141d70600

// @f4 0x141d70a50
namespace f4m_141d70a50 {
class NiNode;
class NiCollisionObject;
class NiTimeController;
class bhkNPCollisionObject;
class bhkWorld;
struct bhkIAddToWorld;

class NiObject : public NiRefObject // src: PC_PDB_2019 bhkWorld base
{
};

class NiExtraData : public NiObject // src: reasoned from named extra data base
{
public:
    BSFixedString m_kName;
};

class NiObjectNET : public NiObject // src: PC_PDB_2019 NiAVObject base
{
public:
    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** m_ppkExtra;
};

class NiBound // src: PC_PDB_2019 NiAVObject::m_kWorldBound type
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject : public NiObjectNET // src: PC_PDB_2019 0x141d70a50
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiIntegerExtraData : public NiExtraData // src: reasoned from BSXFlags base
{
public:
    int m_iValue;
};

class BSXFlags : public NiIntegerExtraData // src: PC_PDB_2019 0x141cadef0
{
public:
    static BSXFlags* Find(NiObjectNET* apObject); // src: PC_PDB_2019 0x141cadef0

    enum { Havok = 2 }; // src: modding community, BSX Havok flag
};

class hkTaskQueue;
class hkbnpPhysicsInterface;
class hknpBSWorld;
class hclBSWorld;
class bhkIWorldStepListener;
class bhkTrapListener;
class bhkCharProxyController;
class bhkCharRigidBodyController;

class hknpWorld // src: PC_PDB_2019 bhkWorld member type
{
public:
    enum AdditionMode : int;
};

// src: PC_PDB_2019 bhkWorld::CharProxyManager layout
class bhkCharProxyManager
{
    struct ThreadLocalCharRBDeferredCmds;
    struct DeferredHkObjectInteractionsCmd;
    struct HandleBumpedCharacterCmd;

public:
    virtual ~bhkCharProxyManager();
private:
    bhkWorld* pWorld;
    BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator> Controllers;
    BSTArray<ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> ThreadCommands;
    BSTArray<DeferredHkObjectInteractionsCmd, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> InteractionCommands;
    BSTArray<HandleBumpedCharacterCmd, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> BumpedCharacterCommands;
};

// src: PC_PDB_2019 bhkWorld::CharRigidBodyManager layout
class bhkCharRigidBodyManager
{
    struct ThreadLocalCharRBDeferredCmds;
    struct AddConstraintImmediateCmd;
    struct SetCharRBLinVelCmd;

public:
    virtual ~bhkCharRigidBodyManager();
private:
    bhkWorld* pWorld;
    BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator> Controllers;
    BSTArray<ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> ThreadCommands;
    BSTArray<AddConstraintImmediateCmd, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> ConstraintCommands;
    BSTArray<SetCharRBLinVelCmd, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> VelocityCommands;
};

namespace bhkWorldNS
{
    enum OBJECTACTION // src: PDB 1.10.155
    {
        OA_ADD = 0,
    };

    union UDATA // src: PDB 1.10.155
    {
        unsigned int i;
        void* p;
    };

    struct ObjectRecData // src: PDB 1.10.155
    {
        bhkWorld* pWorld;
        OBJECTACTION eAction;
        UDATA uDataA[5];
        bool bRecurse;
    };

    typedef void (*POBJECTRECFUNC)(bhkNPCollisionObject*, ObjectRecData&);
}

extern bhkWorldNS::POBJECTRECFUNC DAT_143851e90;

class bhkWorld : public NiObject // src: PC_PDB_2019 0x141d70a50
{
public:
    bool AddObjects(NiAVObject* apObject, bool abRecurse, bool abNotify, unsigned int aiGroup, bool abForce,
        const bhkIAddToWorld* apAddToWorld);
    static void DoObjectRec(NiAVObject* apObject, bhkWorldNS::ObjectRecData& arData,
        bhkWorldNS::POBJECTRECFUNC apFunc); // src: PC_PDB_2019 0x141d71b90

private:
    hkRefPtr<hkTaskQueue> spTaskQueue;
    BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator> StepListenerA;
    hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
    hkVector4f Origin;
    hkRefPtr<hknpBSWorld> spWorldNP;
    bhkCharProxyManager CharProxyManager;
    bhkCharRigidBodyManager CharRigidBodyManager;
    hkRefPtr<hclBSWorld> spClothWorld;
    char* pClothStepBuffer;
    int iClothStepBufferSize;
    hknpWorld::AdditionMode eAdditionMode;
    bhkTrapListener* pTrapListener;
    float fOriginalTau;
    float fOriginalDamping;
    bool bGlobalWindActivated;
    bool bAdded;
    bool bEnabled;
};

// src: PC_PDB_2019 0x141d70a50
bool bhkWorld::AddObjects(NiAVObject* apObject, bool abRecurse, bool abNotify, unsigned int aiGroup, bool abForce,
    const bhkIAddToWorld* apAddToWorld)
{
    bool bRet = false;
    if (apObject) {
        // Q14: Keep the masked flag as an integer until the branch.
        int iFlags = BSXFlags::Havok;
        if (!abForce) {
            const BSXFlags* pFlags = BSXFlags::Find(apObject);
            iFlags = pFlags ? pFlags->m_iValue & BSXFlags::Havok : 0;
        }
        if (iFlags != 0) {
            bRet = true;
            bAdded = true;

            bhkWorldNS::ObjectRecData recData;
            recData.pWorld = this;
            recData.bRecurse = abRecurse;
            recData.eAction = bhkWorldNS::OA_ADD;
            recData.uDataA[0].i = abNotify ? 1u : 0u;
            if (!apObject->m_spCollisionObject) {
                recData.uDataA[0].i = 0;
            }
            recData.uDataA[1].i = aiGroup;
            recData.uDataA[2].i = 0;
            recData.uDataA[3].i = 1;
            recData.uDataA[4].p = const_cast<bhkIAddToWorld*>(apAddToWorld);

            bhkWorldNS::POBJECTRECFUNC pFunc = DAT_143851e90;
            if (pFunc) {
                DoObjectRec(apObject, recData, pFunc);
            }
        }
    }
    return bRet;
}
}   // namespace f4m_141d70a50

// @f4 0x141d70d60
namespace f4m_141d70d60 {
class NiObjectNET;
class NiAVObject;
class bhkNPCollisionObject;

class BSXFlags
{
public:
    static BSXFlags* Find(NiObjectNET* apObject);

    char m_pad0[0x18];
    int iFlags;
};

namespace bhkWorldNS
{
    struct ObjectRecData
    {
        void* pWorld;
        int iCount;
        char m_pad0c[0x38 - 0x0c];
        bool bRecurse;
    };
}

extern void (*DAT_143851e98)(bhkNPCollisionObject*, bhkWorldNS::ObjectRecData&);

class bhkWorld
{
public:
    static bool RemoveObjects(NiAVObject* apObject, bool abRecurse, bool abForce);
    static void DoObjectRec(NiAVObject* apObject, bhkWorldNS::ObjectRecData& arData,
        void (*apFunc)(bhkNPCollisionObject*, bhkWorldNS::ObjectRecData&));
};

// src: PC_PDB_2019 0x141d70d60
bool bhkWorld::RemoveObjects(NiAVObject* apObject, bool abRecurse, bool abForce)
{
    bool bResult = false;
    if (apObject)
    {
        int iRemove = 1;
        if (!abForce)
        {
            BSXFlags* pFlags = BSXFlags::Find((NiObjectNET*)apObject);
            iRemove = pFlags ? pFlags->iFlags & 2 : 0;
        }
        if (iRemove)
        {
            bhkWorldNS::ObjectRecData recData;
            recData.pWorld = 0;
            recData.bRecurse = abRecurse;
            recData.iCount = 1;
            if (DAT_143851e98)
                DoObjectRec(apObject, recData, DAT_143851e98);
            bResult = abForce;
        }
    }
    return bResult;
}
}   // namespace f4m_141d70d60

// @f4 0x141d70df0
namespace f4m_141d70df0 {
extern unsigned char DAT_143851ec0[];
uint64_t FUN_141cadef0();
void* FUN_141d71b90(uint64_t, uint64_t, uint64_t);

struct Flags
{
    uint64_t m0;
    uint64_t m8;
    uint64_t m10;
    volatile uint32_t m18;
};

template<class T> inline T QLoad(const T& v) { return v; }

bool FUN_141d70df0(void* apObject, unsigned int aiGroup, uint8_t abRecurse, uint8_t abForce)
{
    struct { __int64 q[8]; } recData;
    bool result = false;
    if (apObject != nullptr)
    {
        if (abForce == 0)
        {
            Flags* pFlags = (Flags*)FUN_141cadef0();
            unsigned int af1 = (pFlags) ? (unsigned int)((QLoad(pFlags->m18)) & 2) : 0;
            if ((af1) == 0) goto done;
        }
        {
          __int64 zero;
          zero = (unsigned int)((unsigned int)0);
          *(__int64*)((char*)((__int64)&recData)) = (__int64)(zero);
          *(unsigned char*)((char*)((__int64)&recData) + 0x38) = (unsigned char)((unsigned char)(abRecurse));
          *(int*)((char*)((__int64)&recData) + 0x8) = (int)((int)6);
          *(int*)((char*)((__int64)&recData) + 0x10) = (int)((unsigned int)(aiGroup));
        }
        if (*(void**)DAT_143851ec0 != nullptr)
        {
            auto t1 = *(uint64_t*)DAT_143851ec0;
            FUN_141d71b90((uint64_t)apObject, (uint64_t)&recData, t1);
        }
        result = true;
    }
done:
    return result;
}
}   // namespace f4m_141d70df0

// @f4 0x141d70e90
namespace f4m_141d70e90 {
// Reference: saved FNV creature_o2_variant.cpp conditional traversal-context callback; target gate tests state bit2 and uses a 64-byte context prefix.
struct Object;struct State {void* field0;void* field8;void* field10;unsigned flags;};extern State* FUN_141cadef0(Object*);
struct Context {Object* current;unsigned traversalFlags,fieldc;int value;unsigned field14;int option;unsigned field1c;void* field20;void* field28;void* field30;bool recurse;};
struct Callback;extern Callback* DAT_143851eb8;extern void FUN_141d71b90(Object*,Context*,Callback*);
inline unsigned IsEnabled(Object* object){State* state=FUN_141cadef0(object);return state?(state->flags&2):0;}
bool FUN_141d70e90(Object* object,int value,bool recurse,bool force,bool option){bool result=false;if(object && (force || IsEnabled(object))){Context context;result=true;context.current=0;context.recurse=recurse;context.traversalFlags=5;context.value=value;context.option=option;if(DAT_143851eb8)FUN_141d71b90(object,&context,DAT_143851eb8);}return result;}
}   // namespace f4m_141d70e90

// @f4 0x141d70f30
namespace f4m_141d70f30 {
struct NiRTTI;
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
};
class NiObjectNET : public NiObject {};
class NiAVObject : public NiObjectNET {};

class NiExtraData : public NiObject {
public:
    BSFixedString name;
};
class NiIntegerExtraData : public NiExtraData {
public:
    int value;
};
class BSXFlags : public NiIntegerExtraData {
public:
    enum { kHavok = 1 << 1 };
    static BSXFlags* Find(NiObjectNET* object);
    static int GetFlags(NiObjectNET* object, int mask)
    {
        const BSXFlags* extra = Find(object);
        return extra ? (extra->value & mask) : 0;
    }
};

class bhkWorld;
class bhkNPCollisionObject;
struct bhkIAddToWorld;
namespace bhkWorldNS {
    struct ObjectRecData {
        enum Operation { kUpdatePosition = 2 };
        bhkWorld* world;
        Operation operation;
        uintptr_t operationArguments[4];
        const bhkIAddToWorld* addFilter;
        bool recurse;
    };
    typedef void (*ObjectCallback)(bhkNPCollisionObject*, ObjectRecData&);
}

// Indexed by ObjectRecData::Operation.
extern "C" bhkWorldNS::ObjectCallback DAT_143851e90[];

class bhkWorld {
public:
    static bool UpdatePosition(NiAVObject* object, bool recurse, bool skipFlagsCheck);
    static void DoObjectRec(NiAVObject* object, bhkWorldNS::ObjectRecData& data,
                            bhkWorldNS::ObjectCallback callback);
};

// src: PC_PDB_2019 0x141d70f30
bool bhkWorld::UpdatePosition(NiAVObject* object, bool recurse, bool skipFlagsCheck)
{
    bool updated = false;
    if (object && (skipFlagsCheck || BSXFlags::GetFlags(object, BSXFlags::kHavok))) {
        bhkWorldNS::ObjectRecData data;
        data.world = 0;
        data.recurse = recurse;
        data.operation = bhkWorldNS::ObjectRecData::kUpdatePosition;
        bhkWorldNS::ObjectCallback callback = DAT_143851e90[data.operation];
        if (callback)
            DoObjectRec(object, data, callback);
        updated = true;
    }
    return updated;
}
}   // namespace f4m_141d70f30

// @f4 0x141d70fb0
namespace f4m_141d70fb0 {
class NiObjectNET {
};

class NiAVObject : public NiObjectNET {
};

class BSXFlags {
public:
    uint8_t pad0[0x18];
    int m_iValue;

    static BSXFlags* Find(NiObjectNET* apObject);
    static int GetFlags(NiObjectNET* apObject) { BSXFlags* pFlags = Find(apObject); return pFlags ? pFlags->m_iValue : 0; }
    static bool HasHavok(NiObjectNET* apObject) { BSXFlags* pFlags = Find(apObject); return pFlags && (pFlags->m_iValue & 2); }
    static int GetHavok(NiObjectNET* apObject) { BSXFlags* pFlags = Find(apObject); return pFlags ? (pFlags->m_iValue & 2) : 0; }
};

struct Node;
struct WalkArg {
    void* pCallback;
    uint32_t uiType;
    uint32_t pad0c;
    uint32_t uiValue;
    uint8_t pad14[0x24];
    bool bRecurse;
    uint8_t pad39[7];
};

extern void* DAT_143851ea8;

void WalkTree(Node* apNode, WalkArg* apArg, void (*apCallback)(void*, WalkArg*));

class bhkWorld {
public:
    static bool Enable(NiAVObject* apObject, bool abEnable, bool abRecurse, bool abForce);
};

// src: PC_PDB_2019 0x141d70fb0
bool bhkWorld::Enable(NiAVObject* apObject, bool abEnable, bool abRecurse, bool abForce)
{
    bool bResult = false;
    if (apObject && (abForce || BSXFlags::GetHavok(apObject)))
    {
        bResult = true;
        void (*pCallback)(void*, WalkArg*) = (void (*)(void*, WalkArg*))DAT_143851ea8;
        WalkArg recData;
        recData.pCallback = 0;
        recData.bRecurse = abRecurse;
        recData.uiType = 3;
        recData.uiValue = abEnable;
        if (pCallback)
            WalkTree((Node*)apObject, &recData, pCallback);
    }
    return bResult;
}
}   // namespace f4m_141d70fb0
