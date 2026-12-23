// src/f4staging/f4blk_140700000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>

// @f4 0x14070a020
namespace f4m_14070a020 {
struct Point { float x, y, z; };
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long uiRefCount;
};

class TESObjectREFR {
public:
    void IncRefCount() { handleRefObject.IncRefCount(); }
    void DecRefCount() { handleRefObject.DecRefCount(); }

    void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint32_t formState;
    BSHandleRefObject handleRefObject;
    char referenceData[0x88];
    void* cell;
    Point rotation;
    float rotationPadding;
    Point position;
};

class Actor : public TESObjectREFR {
public:
    uint8_t actorData[0x300 - sizeof(TESObjectREFR)];
    void* process;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    void Release()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject) {
            if (pObject)
                pObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int BITS, int GEN>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle handle;
};

struct BSHandleEntry {
    uint32_t uiHandleBits;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern BSHandleEntry DAT_1438cd030[];

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arPointer)
    {
        const uint32_t uiBits = arHandle.handle.uiHandle;
        if (uiBits) {
            const uint32_t uiIndex = uiBits & 0x1fffff;
            BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arPointer = rEntry.pObject ? reinterpret_cast<T*>(reinterpret_cast<char*>(rEntry.pObject) - 0x20) : 0;
            if ((rEntry.uiHandleBits & 0x4000000) == 0 || (rEntry.uiHandleBits & 0x3e00000) != (uiBits & 0x3e00000)
                || (static_cast<uint32_t>(arPointer.m_pObject->handleRefObject.uiRefCount) >> 11) != uiIndex)
                arPointer = 0;
        } else {
            arPointer = 0;
        }
        return arPointer.m_pObject != 0;
    }
};

class BGSProcessContext { public: Actor** actor; };
struct PathRequest {
    virtual void Destroy(unsigned flags);
    long count;
    char goalData[0x3c];
    float heading;
    float orientation[2];
    float tolerance;
    char pathData[0x2b];
    unsigned char flags;
    void Release() {
        if (!_InterlockedDecrement(&count)) Destroy(1);
    }
};
// src: PC_PDB_2019
class BGSProcedureUseIdleMarkerExecState {
    void* procedureTable;
    void* eventTable;
    bool newPackage;
    BSPointerHandle<TESObjectREFR> actorHandle, targetHandle;
    void* currentIdle;
    int idleNumber;
    PathRequest* request;
protected:
    void ProcessLow(BGSProcessContext& context);
};

extern void FUN_140dae8e0(Actor*, PathRequest**);
extern PathRequest* FUN_14077b570(void*);
extern void* FUN_14040f290(TESObjectREFR*);
extern bool FUN_140dae310(Actor*, PathRequest**);
extern void FUN_140daf050(Actor*, PathRequest**, const Point*, void*, void*, float, void*, bool);
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980;
extern void FUN_141b0f450(char*, unsigned*);
extern void* FUN_141b0efd0(char*, size_t, unsigned, bool);
extern __declspec(thread) int DAT_146a8c9c0;
extern float DAT_14371c2d8;
extern const float DAT_143741758;
struct AllocationContextScope {
    int previous;
    void Enter(int context) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = context; }
    void Leave() { DAT_146a8c9c0 = previous; }
};

void BGSProcedureUseIdleMarkerExecState::ProcessLow(BGSProcessContext& context) {
    Actor* actor = *context.actor;
    void* process = actor->process;
    NiPointer<TESObjectREFR> target;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(targetHandle, target);
    if (process && target.m_pObject) {
        PathRequest* current = 0;
        FUN_140dae8e0(actor, &current);
        if (request != current && request) {
            PathRequest* old = request;
            request = 0;
            old->Release();
        }
        if (!request) {
            AllocationContextScope scope;
            scope.Enter(74);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x140, 0, false);
            PathRequest* fresh = memory ? FUN_14077b570(memory) : 0;
            PathRequest* old = request;
            if (fresh != old) {
                if (fresh) _InterlockedIncrement(&fresh->count);
                request = fresh;
                if (old) old->Release();
            }
            PathRequest* build = request;
            if (build) _InterlockedIncrement(&build->count);
            TESObjectREFR* marker = target.m_pObject;
            void* cell = marker->cell;
            void* world = FUN_14040f290(marker);
            FUN_140daf050(actor, &build, &marker->position, cell, world, 25.0f, 0, false);
            if (build) build->Release();
            PathRequest* goal = request;
            goal->flags &= ~2;
            goal->flags |= 1;
            float tolerance = DAT_143741758 * DAT_14371c2d8;
            float heading = target->rotation.z;
            goal = request;
            goal->flags &= ~8;
            goal->flags |= 4;
            goal->heading = heading;
            if (tolerance != FLT_MIN) goal->tolerance = tolerance;
            PathRequest* queued = request;
            if (queued) _InterlockedIncrement(&queued->count);
            FUN_140dae310(actor, &queued);
            if (queued) queued->Release();
            scope.Leave();
        }
        if (current) current->Release();
    }
    currentIdle = 0;
    target.Release();
}
}   // namespace f4m_14070a020
