// src/f4staging/f4blk_140e30000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"

// @f4 0x140e3cd00
namespace f4m_140e3cd00 {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// The null handle (bss).
extern const ObjectRefHandle DAT_1438cce04;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (the smart pointer
    // stays in a register across later calls instead of being re-read from the stack); noalias makes callers here
    // assume the same.
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

class TESForm {
public:
    virtual ~TESForm();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
};

class TESBoundObject;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool ActivateRef(TESObjectREFR* apActivator, TESBoundObject* apObjectToGet, int aiCount, bool abDefaultProcessingOnly,
                     bool abFromScript, bool abLooping);
};

class Actor : public TESObjectREFR {
};

// Actor pointer in uninitialized data (set at runtime).
extern Actor* DAT_1459d6fd0;

struct UnknownBlock100 {
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
};

class HighProcessData {
public:
    UnknownBlock100 Unknown000;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    ObjectRefHandle hLastDoor;          // +0x178
    uint32_t uiUnknown17C;
    UnknownBlock100 Unknown180[3];
    void* pUnknown480;
    void* pUnknown488;
    void* pUnknown490;
    void* pUnknown498;
    void* pUnknown4A0;
    uint32_t uiUnknown4A8;
    uint32_t uiUnknown4AC;              // +0x4ac
    void* pUnknown4B0;
    void* pUnknown4B8;
    void* pUnknown4C0;
    void* pUnknown4C8;
    void* pUnknown4D0;
    void* pUnknown4D8;
    void* pUnknown4E0;
    void* pUnknown4E8;
    void* pUnknown4F0;
    void* pUnknown4F8;
    void* pUnknown500;
    void* pUnknown508;
    void* pUnknown510;
    void* pUnknown518;
    void* pUnknown520;
    void* pUnknown528;
    void* pUnknown530;
    void* pUnknown538;
    void* pUnknown540;
    void* pUnknown548;
    void* pUnknown550;
    void* pUnknown558;
    void* pUnknown560;
    void* pUnknown568;
    void* pUnknown570;
    void* pUnknown578;
    void* pUnknown580;
    void* pUnknown588;
    bool bUnknown590;                   // +0x590
};

class AIProcess {
public:
    bool ActivateLastDoor(Actor* apActor);

    void* pMiddleLow;                   // +0x00
    void* pMiddleHigh;                  // +0x08
    HighProcessData* pHigh;             // +0x10
};

// src: PC_PDB_2019 0x140e3cd00
bool AIProcess::ActivateLastDoor(Actor* apActor)
{
    bool bActivated = false;
    if (pHigh) {
        NiPointer<TESObjectREFR> spdoor;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pHigh->hLastDoor, spdoor);
        if (spdoor) {
            pHigh->uiUnknown4AC = 0;
            pHigh->hLastDoor = DAT_1438cce04;
            if (apActor != DAT_1459d6fd0) {
                spdoor->ActivateRef(apActor, nullptr, 1, false, false, false);
                bActivated = true;
                pHigh->bUnknown590 = false;
            }
        }
    }
    return bActivated;
}
}   // namespace f4m_140e3cd00

// @f4 0x140e3cfb0
namespace f4m_140e3cfb0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <unsigned A, unsigned B> class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

template <class T, class Base = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Base
{
};

class Actor : public TESObjectREFR
{
public:
    bool IsinDialogue();
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspSmartPointer);
};

struct ActorPackage_140e3cfb0
{
    char pad000[0x24];
    unsigned char type;
    char pad025[0xc8 - 0x25];
    BSPointerHandle<Actor> hTarget;
};

struct HighProcessData_140e3cfb0
{
    char pad000[0x3cc];
    char soundHandle[0x570 - 0x3cc];
    bool bFlag;
};

bool FUN_141ac81f0(void* soundHandle);

class AIProcess
{
public:
    void* pMiddleLow;
    void* pMiddleHigh;
    HighProcessData_140e3cfb0* pHigh;

    ActorPackage_140e3cfb0* FUN_140e2a710();
    bool IsTalking(Actor* apActor);
};

// src: PC_PDB_2019 0x140e3cfb0
bool AIProcess::IsTalking(Actor* apActor)
{
    bool result = false;
    if (pHigh)
    {
        if (apActor && apActor->IsinDialogue())
        {
            ActorPackage_140e3cfb0* pkg = FUN_140e2a710();
            if (pkg && pkg->type == 0x1c)
            {
                NiPointer<Actor> sptalkingactor;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pkg->hTarget, sptalkingactor);
                result = (sptalkingactor == apActor);
            }
        }
        else if (FUN_141ac81f0(&pHigh->soundHandle[0]) || (pHigh && pHigh->bFlag))
        {
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_140e3cfb0
