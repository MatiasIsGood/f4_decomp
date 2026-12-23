// src/f4staging/f4blk_1403c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1403c78f0
namespace f4m_1403c78f0 {
class NiNode;
class NiRTTI;
class NiTimeController;
class BSFadeNode;
class TESObjectREFR;

class NiObjectNET
{
public:
    NiTimeController* GetController(const NiRTTI* apRTTI) const;
};

class Main
{
public:
    bool IsRoomVisible(NiNode* apRoom);
};

class BSFadeNode : public NiObjectNET
{
public:
    uint8_t pad00[0x28];
    NiNode* pParent;                 // +0x28
    uint8_t pad30[0x108 - 0x30];
    uint64_t uiFlags;                // +0x108
    uint8_t pad110[0x1b0 - 0x110];
    int32_t iLastVisibleFrame;       // +0x1b0
    bool GetBit(unsigned int n) const { return ((uiFlags >> n) & 1) != 0; }
    bool GetBitU(unsigned int n) const { return static_cast<bool>((uiFlags >> n) & 1); }
    uint8_t GetBitB(unsigned int n) const { return static_cast<uint8_t>((uiFlags >> n) & 1); }

};

struct LoadedData_1403c78f0
{
    uint8_t pad00[0x20];
    uint16_t usFlags;                // +0x20
    bool GetBit(unsigned int n) const { return ((usFlags >> n) & 1) != 0; }
    bool GetBitU(unsigned int n) const { return static_cast<bool>((usFlags >> n) & 1); }
    uint8_t GetBitB(unsigned int n) const { return static_cast<uint8_t>((usFlags >> n) & 1); }
};

class TESObjectREFR
{
public:
    virtual void unk000(); virtual void unk008(); virtual void unk010(); virtual void unk018(); virtual void unk020();
    virtual void unk028(); virtual void unk030(); virtual void unk038(); virtual void unk040(); virtual void unk048();
    virtual void unk050(); virtual void unk058(); virtual void unk060(); virtual void unk068(); virtual void unk070();
    virtual void unk078(); virtual void unk080(); virtual void unk088(); virtual void unk090(); virtual void unk098();
    virtual void unk0a0(); virtual void unk0a8(); virtual void unk0b0(); virtual void unk0b8(); virtual void unk0c0();
    virtual void unk0c8(); virtual void unk0d0(); virtual void unk0d8(); virtual void unk0e0(); virtual void unk0e8();
    virtual void unk0f0(); virtual void unk0f8(); virtual void unk100(); virtual void unk108(); virtual void unk110();
    virtual void unk118(); virtual void unk120(); virtual void unk128(); virtual void unk130(); virtual void unk138();
    virtual void unk140(); virtual void unk148(); virtual void unk150(); virtual void unk158(); virtual void unk160();
    virtual void unk168(); virtual void unk170(); virtual void unk178(); virtual void unk180(); virtual void unk188();
    virtual void unk190(); virtual void unk198(); virtual void unk1a0(); virtual void unk1a8(); virtual void unk1b0();
    virtual void unk1b8(); virtual void unk1c0(); virtual void unk1c8(); virtual void unk1d0(); virtual void unk1d8();
    virtual void unk1e0(); virtual void unk1e8(); virtual void unk1f0(); virtual void unk1f8(); virtual void unk200();
    virtual void unk208(); virtual void unk210(); virtual void unk218(); virtual void unk220(); virtual void unk228();
    virtual void unk230(); virtual void unk238(); virtual void unk240(); virtual void unk248(); virtual void unk250();
    virtual void unk258(); virtual void unk260(); virtual void unk268(); virtual void unk270(); virtual void unk278();
    virtual void unk280(); virtual void unk288(); virtual void unk290(); virtual void unk298(); virtual void unk2a0();
    virtual void unk2a8(); virtual void unk2b0(); virtual void unk2b8(); virtual void unk2c0(); virtual void unk2c8();
    virtual void unk2d0(); virtual void unk2d8(); virtual void unk2e0(); virtual void unk2e8(); virtual void unk2f0();
    virtual void unk2f8(); virtual void unk300(); virtual void unk308(); virtual void unk310(); virtual void unk318();
    virtual void unk320(); virtual void unk328(); virtual void unk330(); virtual void unk338(); virtual void unk340();
    virtual void unk348(); virtual void unk350(); virtual void unk358(); virtual void unk360(); virtual void unk368();
    virtual void unk370(); virtual void unk378(); virtual void unk380(); virtual void unk388(); virtual void unk390();
    virtual void unk398(); virtual void unk3a0(); virtual void unk3a8(); virtual void unk3b0(); virtual void unk3b8();
    virtual void unk3c0(); virtual void unk3c8(); virtual void unk3d0(); virtual void unk3d8(); virtual void unk3e0();
    virtual void unk3e8(); virtual void unk3f0(); virtual void unk3f8(); virtual void unk400(); virtual void unk408();
    virtual void unk410(); virtual void unk418(); virtual void unk420(); virtual void unk428(); virtual void unk430();
    virtual void unk438(); virtual void unk440(); virtual void unk448(); virtual void unk450(); virtual void unk458();
    virtual BSFadeNode* GetFadeNode_1403c78f0() const;   // slot 0x460
    uint8_t pad08[0xf0 - 0x08];
    LoadedData_1403c78f0* pLoadedData;   // +0xf0
    bool Has13A() const { return pLoadedData && pLoadedData->GetBit(13); }
    bool Has13B() const { return pLoadedData ? pLoadedData->GetBitU(13) : false; }
    bool Has13C() const { if (pLoadedData) return pLoadedData->GetBitB(13) != 0; return false; }
    bool Has13D() const { LoadedData_1403c78f0* p = pLoadedData; return p != 0 && ((p->usFlags >> 13) & 1); }
};

class NiTimeController
{
public:
    uint8_t pad00[0x90];
    TESObjectREFR* pTarget;          // +0x90
};

extern int32_t DAT_1438c4e6c;
extern Main* DAT_145aa4278;
extern bool DAT_1436d9990;
extern NiRTTI DAT_1458d4be0;

// Q14: the game's last step re-enters this function through its full entry (a tail jump, prologue run again), not
// the loop the compiler makes from a call it can see is to itself; the same function declared once more under
// another scope gives that call. It is ShouldUpdateFadeNode, at this address.
namespace reenter { bool FUN_1403c78f0(TESObjectREFR const& arRef, BSFadeNode& arFadeNode); }

namespace {

// src: PC_PDB_2019 0x1403c78f0
bool ShouldUpdateFadeNode(TESObjectREFR const& arRef, BSFadeNode& arFadeNode)
{
    if (arFadeNode.GetBit(25) || arFadeNode.GetBit(28) || arFadeNode.iLastVisibleFrame >= DAT_1438c4e6c - 1
        || DAT_145aa4278->IsRoomVisible(arFadeNode.pParent))
        return true;

    if (arRef.Has13B() && DAT_1436d9990)
    {
        if (NiTimeController* controller = arFadeNode.GetController(&DAT_1458d4be0))
        {
            if (BSFadeNode* fadeNode = controller->pTarget->GetFadeNode_1403c78f0())
                return reenter::FUN_1403c78f0(*controller->pTarget, *fadeNode);
        }
    }
    return false;
}

}
}   // namespace f4m_1403c78f0

// @f4 0x1403c79e0
namespace f4m_1403c79e0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class TESObjectREFR;
class BSFadeNode;
class NiObjectNET;
class bhkNPCollisionObject;
class bhkAutoWorldMark;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (NiAVObject: its flags at 0x108; slot 6 is IsFadeNode)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void* GetRTTI() const;
    virtual void* IsNode() const;
    virtual void* IsNode();
    virtual void* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();   // slot 6

    bool GetKeyframed() const { return ((uiFlags >> 14) & 1) != 0; }   // name assumed

    char cData08[0x108 - 8];
    uint64_t uiFlags;   // 0x108
};

// src: PC_PDB_2019 (BSXFlags: the flags at 0x18)
class BSXFlags
{
public:
    static BSXFlags* Find(NiObjectNET* apObject) throw();

    char cExtraData[0x18];
    unsigned int uiFlags;   // 0x18
};

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject) throw();
    void UpdateBodyVelocities(NiAVObject* apObject, bhkAutoWorldMark* apWorldMark) throw();
}

// src: PC_PDB_2019 (LOADED_REF_DATA: its flags at 0x20)
struct LOADED_REF_DATA
{
    char cData00[0x20];
    unsigned short usFlags;   // 0x20

    bool GetFlag13() const { return ((usFlags >> 13) & 1) != 0; }   // name assumed
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20, the loaded data at 0xf0)
class TESObjectREFR
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cReferenceData[0xf0 - 0x30];
    LOADED_REF_DATA* pLoadedData;         // 0xf0
};

extern bool DAT_1436d9990;   // a physics setting that turns on velocity updates for flagged references

namespace
{
    // Updates the physics body velocities of a keyframed fade node when its flags (or its reference) ask for it.
    // src: PC_PDB_2019 0x1403c79e0
    void UpdateKeyframedPhysicsVelocities(BSPointerHandle<TESObjectREFR> aHandle, NiAVObject* apNode)
    {
        if (apNode->GetKeyframed() && apNode->IsFadeNode())
        {
            NiPointer<TESObjectREFR> sphRef;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aHandle, sphRef);
            const bool bRefWants = sphRef && (sphRef->pLoadedData ? sphRef->pLoadedData->GetFlag13() : false) && DAT_1436d9990;
            BSXFlags* pFlags = BSXFlags::Find(reinterpret_cast<NiObjectNET*>(apNode));
            const unsigned int uiFlags = pFlags ? pFlags->uiFlags & 3 : 0;
            if ((uiFlags & 1) || bRefWants)
            {
                if ((uiFlags & 2) || bhkUtilFunctions::FindFirstCollisionObject(apNode))
                    bhkUtilFunctions::UpdateBodyVelocities(apNode, 0);
            }
        }
    }
}
}   // namespace f4m_1403c79e0

// @f4 0x1403c7ae0
namespace f4m_1403c7ae0 {
extern "C" bool FUN_1403f4d10(void* self);
extern "C" bool FUN_1403b5990(void* self, void* refr);
extern "C" bool FUN_1404033c0(void* refr);
extern "C" void FUN_1400e3d80(void* self, void* refr, uint32_t a, uint8_t b);
extern "C" void* DAT_1458cee90;

extern "C" void FUN_1403c7ae0(void* self, void** refrPtr, uint32_t a, uint8_t b)
{
    void* refr = *refrPtr;
    void** vtbl = *reinterpret_cast<void***>(refr);
    void* rax = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(refr);
    if (rax == nullptr || FUN_1403f4d10(*refrPtr)) {
        if (FUN_1403b5990(self, *refrPtr)) {
            if (b != 0) {
                if (!FUN_1404033c0(*refrPtr)) {
                    return;
                }
            }
            FUN_1400e3d80(DAT_1458cee90, *refrPtr, a, 1);
        }
    } else {
        if (!FUN_1403b5990(self, *refrPtr)) {
            void* r = *refrPtr;
            void** vt = *reinterpret_cast<void***>(r);
            reinterpret_cast<void(*)(void*, uint32_t, uint8_t)>(vt[0x88])(r, 0, 1);
        }
    }
}
}   // namespace f4m_1403c7ae0

// @f4 0x1403c7b90
namespace f4m_1403c7b90 {
extern "C" float DAT_145aa4260;
extern "C" void* DAT_14609a030;
extern "C" void FUN_141cd60a0(void* a, void* b, uint32_t c);

extern "C" void FUN_1403c7b90(uint32_t flags)
{
    struct {
        float f00;
        uint32_t pad04;
        void* p08;
        uint64_t q10;
        uint32_t d18;
        uint32_t pad1c;
    } local;
    local.f00 = DAT_145aa4260;
    local.p08 = nullptr;
    local.q10 = 1;
    local.d18 = 0;
    FUN_141cd60a0(DAT_14609a030, &local, flags);
}
}   // namespace f4m_1403c7b90

// @f4 0x1403c7d00
namespace f4m_1403c7d00 {
struct Target_1403c7d00;

struct Entry_1403c7d00
{
    Target_1403c7d00* target;   // 0x00
    uint32_t id;                // 0x08
    float value;                // 0x0C
    uint32_t flags;             // 0x10
    uint32_t pad14;
};

struct Request_1403c7d00
{
    float value;                // 0x00
    uint64_t unknown08;         // 0x08
    uint64_t flags;             // 0x10
    uint32_t unknown18;         // 0x18
};

struct Handle_1403c7d00
{
    void FUN_1403c79e0(Target_1403c7d00* target);

    uint32_t id;
};

extern Entry_1403c7d00* DAT_1459d6d28;

void FUN_141ba3c40(Target_1403c7d00* target, Request_1403c7d00* request);
void FUN_141d6c760(bool enable);

void FUN_1403c7d00(uint32_t index)
{
    Entry_1403c7d00* entries = DAT_1459d6d28;
    Entry_1403c7d00& entry = entries[index];
    Target_1403c7d00* target = entry.target;
    if (target)
    {
        Request_1403c7d00 request;
        request.value = entry.value;
        request.unknown08 = 0;
        request.flags = 0x202;
        request.unknown18 = 0;
        FUN_141ba3c40(target, &request);
        entry.flags = (uint32_t)request.flags & 0x30000;
        FUN_141d6c760(true);
        Handle_1403c7d00 handle;
        handle.id = entry.id;
        handle.FUN_1403c79e0(target);
        FUN_141d6c760(false);
    }
}
}   // namespace f4m_1403c7d00

// @f4 0x1403c7da0
namespace f4m_1403c7da0 {
struct AnimJobEntry
{
    void* pSceneGraphJob;
    uint32_t uiRefHandle;
    uint32_t uiPad0C;
    uint64_t uiPad10;
};

extern "C" AnimJobEntry* DAT_1459d6d28;
extern "C" bool FUN_14000ab60(uint32_t& arHandle, TESObjectREFR*& arRef);
extern "C" void FUN_140431890(TESObjectREFR* apRef);
extern "C" void FUN_1403c7d00(void* apData);

namespace CELLJobs
{
    // src: PC_PDB_2019 0x1403c7da0
    void UpdateAnimationJob(void* apData)
    {
        uint32_t uiIndex = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(apData));
        AnimJobEntry& rEntry = DAT_1459d6d28[uiIndex];
        TESObjectREFR* pRaw = 0;
        FUN_14000ab60(rEntry.uiRefHandle, pRaw);
        TESObjectREFR* pRef = pRaw;
        if (pRef)
        {
            FUN_140431890(pRef);
            if (rEntry.pSceneGraphJob)
            {
                FUN_1403c7d00(apData);
            }
            pRef->DecRefCount();
        }
    }
}
}   // namespace f4m_1403c7da0
