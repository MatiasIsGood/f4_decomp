// src/f4staging/f4blk_140fe0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140fe3ab0
namespace f4m_140fe3ab0 {
extern float DAT_142c48d60;
extern float DAT_1438457d0;
extern float DAT_1438457d4;
extern float DAT_1437b32e8;

struct BGSCameraShot {
    unsigned char unk0[0x70];
    float unk70;
    bool IsInitialized() const;
};

struct Unk48 {
    unsigned char unk0[0x18];
    BGSCameraShot* shot;
};

struct Counted1402bfcd0 {
    unsigned int unk0;
    int type;
};

extern void Release1402bfcd0(Counted1402bfcd0* p);

class VATSCommand;
template <typename T>
struct SmartCmd {
    Counted1402bfcd0* ptr;
    SmartCmd() : ptr(0) {}
    ~SmartCmd() { Release1402bfcd0(ptr); }
};

struct VATS;
extern bool FUN_140fe2290(const VATS* self, SmartCmd<VATSCommand>& out);

struct VATS {
    unsigned char unk0[0x40];
    int mode40;
    unsigned int unk44;
    Unk48* unk48;
    unsigned char unk50[0x34];
    float unk84;
    float unk88;
    unsigned char unk8C[0x44];
    BSSpinLock lock;

    float GetPlayerUpdateMult();
};

// src: PC_PDB_2019 0x140fe3ab0
float VATS::GetPlayerUpdateMult() {
    float mult = DAT_142c48d60;
    if (mode40 == 1) {
        BSAutoLock<BSSpinLock> guard(lock);
        if (unk48->shot && unk48->shot->IsInitialized()) {
            float v = unk48->shot->unk70;
            if (v > 0.0f) {
                mult = v;
            }
        }
    }
    if (unk84 > 0.0f) {
        mult *= unk88 / unk84;
    }
    if (DAT_1438457d0 > 0.0f) {
        mult *= DAT_1438457d4 / DAT_1438457d0;
    } else {
        mult = 0.0f;
    }
    SmartCmd<VATSCommand> cmd;
    if (mult > 0.0f && DAT_1438457d0 > 0.0f && FUN_140fe2290(this, cmd) && cmd.ptr->type == 5) {
        float scaled = DAT_1438457d0 * mult;
        scaled = (scaled > DAT_1437b32e8) ? scaled : DAT_1437b32e8;
        mult = scaled / DAT_1438457d0;
    }
    return mult;
}
}   // namespace f4m_140fe3ab0

// @f4 0x140fe3c00
namespace f4m_140fe3c00 {
class VATS;
class BGSCameraShot;
class VATSCommand;
extern bool FUN_14000ab60(void * aHandle, void * spSmartPointerOut);
extern float FUN_140fe3ab0(VATS const *self);
extern void FUN_1402bfcd0(class VATSCommand * apPtr);
extern bool FUN_1404a34c0(BGSCameraShot const *self);

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void DecRefCount() {
        unsigned count = _InterlockedDecrement(&refCount);
        if (!(count & 0x3ff))
            DeleteThis();
    }
};
struct TESObjectREFR {
    char form[0x20];
    BSHandleRefObject handleRef;
};
class VATSCommand {
public:
    long refCount;
    int eAction;
    unsigned hTarget;
    char actionData[0x116];
    unsigned char bShotFired : 1, bCriticalAttack : 1, bSyncedAnim : 1;
};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy> class BSTSmartPointer {
public:
    T *ptr;
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() { FUN_1402bfcd0(ptr); }
};
typedef BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> CommandPtr;
struct TargetPtr {
    TESObjectREFR *ptr;
    explicit TargetPtr(TESObjectREFR *p) : ptr(p) {}
    ~TargetPtr() { if (ptr) ptr->handleRef.DecRefCount(); }
};
class BGSCameraShot {
public:
    char shotData[0x74];
    float targetUpdateMult;
};
struct VATSCameraContext {
    void *pForceCameraPath, *pCameraPath, *pCameraList;
    BGSCameraShot *pCamera;
};
class VATS {
public:
    char eventSinks[0x28];
    struct { CommandPtr *data; unsigned __int64 capacity; unsigned size; } CommandsA;
    int eMode;
    VATSCameraContext &rCameraContext;
    char playbackState[0x80];
    mutable BSSpinLock kSpinLock;
    bool GetCurrentAction(CommandPtr &aspCommand) const {
        BSAutoLock<BSSpinLock> guard(kSpinLock);
        if (aspCommand.ptr) {
            VATSCommand *old = aspCommand.ptr;
            aspCommand.ptr = 0;
            FUN_1402bfcd0(old);
        }
        if (CommandsA.size) {
            VATSCommand *command = CommandsA.data[0].ptr;
            VATSCommand *old = aspCommand.ptr;
            if (command != old) {
                if (command) _InterlockedIncrement(&command->refCount);
                aspCommand.ptr = command;
                FUN_1402bfcd0(old);
            }
        }
        return aspCommand.ptr != 0;
    }
    float GetTargetUpdateMult(const TESObjectREFR *apUpdatingRef) const;
};
extern float DAT_1438457d0, DAT_1438457d4;

// src: PC_PDB_2019 0x140fe3c00
float VATS::GetTargetUpdateMult(const TESObjectREFR *apUpdatingRef) const
{
    float updateMult = 1.0f;
    bool synced = false;
    if (eMode == 1) {
        BSAutoLock<BSSpinLock> guard(kSpinLock);
        if (apUpdatingRef) {
            CommandPtr spcommand;
            if (GetCurrentAction(spcommand) && spcommand.ptr->bSyncedAnim) {
                TESObjectREFR *target = 0;
                FUN_14000ab60(&spcommand.ptr->hTarget, &target);
                TargetPtr sptarget(target);
                synced = sptarget.ptr == apUpdatingRef;
                if (synced)
                    updateMult = FUN_140fe3ab0(this);
            }
        }
        if (!synced && rCameraContext.pCamera && FUN_1404a34c0(rCameraContext.pCamera)) {
            float multiplier = rCameraContext.pCamera->targetUpdateMult;
            if (multiplier > 0.0f)
                updateMult = multiplier;
        }
    }
    if (!synced) {
        if (DAT_1438457d0 > 0.0f)
            updateMult *= DAT_1438457d4 / DAT_1438457d0;
        else
            return 0.0f;
    }
    return updateMult;
}
}   // namespace f4m_140fe3c00

// @f4 0x140fe3f00
namespace f4m_140fe3f00 {
struct LockGuard {
    BSSpinLock* target;
    LockGuard(BSSpinLock* lock) : target(lock) {
        target->Lock(nullptr);
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
};

struct S_140fe3f00 {
    uint64_t m_o0;
    uint64_t m_o8;
    uint64_t m_o10;
    uint64_t m_o18;
    uint64_t m_o20;
    uint64_t m_o28;
    uint64_t m_o30;
    uint32_t m_o38;
    uint32_t m_o3c;
    uint64_t m_o40;
    uint64_t m_o48;
    uint64_t m_o50;
    uint64_t m_o58;
    uint64_t m_o60;
    uint64_t m_o68;
    uint64_t m_o70;
    uint64_t m_o78;
    uint64_t m_o80;
    uint64_t m_o88;
    uint64_t m_o90;
    uint64_t m_o98;
    uint64_t m_oa0;
    uint64_t m_oa8;
    uint64_t m_ob0;
    uint64_t m_ob8;
    uint64_t m_oc0;
    uint64_t m_oc8;
    BSSpinLock m_od0;
};

void FUN_140febcb0(void*, uint32_t, uint32_t);

void FUN_140fe3f00(S_140fe3f00* a1) {
    LockGuard guard(&a1->m_od0);
    FUN_140febcb0(&a1->m_o28, a1->m_o38 - 1, 1);
    --a1->m_o38;
}
}   // namespace f4m_140fe3f00

// @f4 0x140fe3fb0
namespace f4m_140fe3fb0 {
class VATSCommand
{
public:
    volatile long uiRefCount;  // +0x000
    uint8_t unk004[0x121 - 0x4];
    uint8_t ucFlags121;        // +0x121
    uint8_t ucFlags122;        // +0x122
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* object) { _InterlockedIncrement(&object->uiRefCount); }
    static void Release(T* object);
};

template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(pObject); }

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        if (pObject != other.pObject)
        {
            T* old = pObject;
            pObject = other.pObject;
            if (pObject)
                RefManager<T>::Acquire(pObject);
            RefManager<T>::Release(old);
        }
        return *this;
    }

    T* operator->() const { return pObject; }
    T* get() const { return pObject; }

    T* pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

class VATS
{
public:
    enum VATS_MODE_ENUM
    {
        VATS_MODE_NONE
    };

    virtual ~VATS();

    bool CanActivateCriticals() const;

    uint8_t unk08[0x28 - 0x8];
    BSTArray<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> CommandsA;  // +0x28
    VATS_MODE_ENUM eMode;  // +0x40
    uint8_t unk44[0xd0 - 0x44];
    mutable BSSpinLock kSpinLock;  // +0xd0
};

// src: PC_PDB_2019 0x140fe3fb0
bool VATS::CanActivateCriticals() const
{
    bool result = true;
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> command;
    bool hasCommand;
    {
        BSAutoLock<BSSpinLock> lock(kSpinLock);
        if (CommandsA.size != 0)
            command = CommandsA[0];
        hasCommand = command.get() != 0;
    }
    if (hasCommand)
    {
        if (!(command->ucFlags121 & 1) && (!(command->ucFlags122 & 1) || CommandsA.size > 1))
            result = true;
        else
            result = false;
    }
    return result;
}
}   // namespace f4m_140fe3fb0
