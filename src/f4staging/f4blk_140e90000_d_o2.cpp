// src/f4staging/f4blk_140e90000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140e9d2c0
namespace f4m_140e9d2c0 {
struct TESWorldSpace;
struct TESObjectCELL;
struct DoorTeleportData;
struct TESObjectREFR;
struct PlayerCharacter;

struct __declspec(align(8)) NiPoint3A : NiPoint3 {
};

struct BSUntypedPointerHandle {
    unsigned int iBits;
};

template <class T>
struct BSPointerHandle : BSUntypedPointerHandle {
};

template <class T>
struct NiPointer {
    T* m_pObject;
};

struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    void* pObjectReference;
};

struct NiRefObject {
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct BSHandleRefObject : NiRefObject {
};

struct TESObjectREFR {
    char m_pad00[0x20];
    BSHandleRefObject handleRefObject;
    char m_pad30[0x88];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

struct TESObjectCELL {
    char m_pad00[0x40];
    unsigned short sCellFlags;
};

struct TES {
    char m_pad00[0xc5];
    bool bRunningCellTests;
    bool bRunningCellTests2;
};

struct PLAYER_TARGET_LOC {
    TESWorldSpace* pWorld;
    TESObjectCELL* pInterior;
    DoorTeleportData* pTransitionTel;
    NiPoint3 Location;
    NiPoint3 Angle;
    TESObjectREFR* pWalkThroughDoor;
    void(__fastcall* pfnArrivalFunc)(__int64);
    __int64 iArrivalFuncData;
    BSPointerHandle<TESObjectREFR> hFurnitureRef;
    BSPointerHandle<TESObjectREFR> hFastTravelMarker;
    float fFastTravelDist;
    bool bResetWeather;
    bool bAllowAutoSave;
    bool bPreventLoadMenu;
    bool bSkyTransition;
    bool bIsValid;
};

struct PlayerCharacter {
    void QueueFastTravel(BSPointerHandle<TESObjectREFR>* ahMarkerRef, bool abAllowAutoSave);
};

extern "C" void FUN_14000ab60(BSPointerHandle<TESObjectREFR>* ahHandle, NiPointer<TESObjectREFR>* aspOut);
extern "C" TESWorldSpace* FUN_14040f290(TESObjectREFR* apRefr);
extern "C" void FUN_140e9c100(PlayerCharacter* apPlayer, PLAYER_TARGET_LOC* apLoc);

extern unsigned int DAT_1438cce04;
extern TES* DAT_145aa4288;
extern PlayerCharacter* DAT_145aa4388;

// src: PC_PDB_2019 0x140e9d2c0
void PlayerCharacter::QueueFastTravel(BSPointerHandle<TESObjectREFR>* ahMarkerRef, bool abAllowAutoSave)
{
    NiPointer<TESObjectREFR> spref;
    spref.m_pObject = nullptr;
    FUN_14000ab60(ahMarkerRef, &spref);
    TESObjectREFR* refr = spref.m_pObject;
    if (refr != nullptr)
    {
        TES* tes = DAT_145aa4288;
        if (tes != nullptr && !tes->bRunningCellTests && !tes->bRunningCellTests2)
        {
            PLAYER_TARGET_LOC loc;
            float y = refr->data.Location.y;
            uint32_t hFurn = DAT_1438cce04;
            loc.fFastTravelDist = 0.0f;
            float x = refr->data.Location.x;
            loc.Location.y = y;
            loc.hFurnitureRef.iBits = hFurn;
            TESObjectCELL* cell = refr->pParentCell;
            loc.pWorld = nullptr;
            loc.pTransitionTel = nullptr;
            loc.pWalkThroughDoor = nullptr;
            loc.pfnArrivalFunc = nullptr;
            float ax = refr->data.Angle.x;
            loc.Location.x = x;
            float z = refr->data.Location.z;
            loc.Angle.x = ax;
            float az = refr->data.Angle.z;
            loc.Location.z = z;
            float ay = refr->data.Angle.y;
            loc.Angle.z = az;
            loc.Angle.y = ay;
            loc.iArrivalFuncData = 0;
            *(uint16_t*)&loc.bPreventLoadMenu = 0;
            loc.bIsValid = true;
            loc.bResetWeather = true;
            loc.pInterior = cell;
            if (loc.pInterior == nullptr || (loc.pInterior->sCellFlags & 1) == 0)
            {
                loc.pInterior = nullptr;
                loc.pWorld = FUN_14040f290(refr);
            }
            loc.hFastTravelMarker.iBits = ahMarkerRef->iBits;
            loc.bAllowAutoSave = abAllowAutoSave;
            FUN_140e9c100(DAT_145aa4388, &loc);
        }
        BSHandleRefObject* refObject = &refr->handleRefObject;
        if ((_InterlockedExchangeAdd(&refObject->m_uiRefCount, -1) - 1) & 0x3FF)
            return;
        refObject->DeleteThis();
    }
}
}   // namespace f4m_140e9d2c0

// @f4 0x140e9d430
namespace f4m_140e9d430 {
extern "C" void* FUN_1403b30f0(void* self);
extern "C" void FUN_1403b6420(void* self, void* arg);
extern "C" void FUN_1400f6f50(void* self);
extern "C" void* FUN_1400f08f0();
extern "C" void FUN_140d54490(void* self, void* arg2, uint32_t arg3, uint8_t arg4);
extern "C" void FUN_1400f68f0(void* self, uint32_t arg2, uint8_t arg3);
extern "C" void FUN_140d541f0(void* self);
extern "C" void FUN_140d54510(void* self, void* flags);
extern "C" void* DAT_145aa4388;
extern "C" void* DAT_145aa4288;

struct Cls_140e9d430 {
    uint8_t unk00[0xb8];
    void* unk_b8;
};

extern "C" void FUN_140e9d430(Cls_140e9d430* self, void* arg)
{
    if (arg != nullptr) {
        void* r = FUN_1403b30f0(arg);
        if (r != nullptr) {
            return;
        }
    }

    void* rdi = self->unk_b8;
    if (rdi != nullptr) {
        FUN_1403b6420(rdi, DAT_145aa4388);
        self->unk_b8 = rdi;
        FUN_1400f6f50(DAT_145aa4288);
        self->unk_b8 = nullptr;
        void** vtbl = *reinterpret_cast<void***>(DAT_145aa4388);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0x84])(DAT_145aa4388, 0);
    }

    void** vtbl2 = *reinterpret_cast<void***>(self);
    void* rbx = reinterpret_cast<void*(*)(void*, uint8_t)>(vtbl2[0x8b])(self, 1);
    if (rbx != nullptr) {
        void** vtbl3 = *reinterpret_cast<void***>(rbx);
        void* rax = reinterpret_cast<void*(*)(void*)>(vtbl3[4])(rbx);
        if (rax != nullptr) {
            void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x28);
            if (rcx != nullptr) {
                void** vtbl4 = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, void*)>(vtbl4[0x3d])(rcx, rbx);
            }
        }
    }

    void* rax2 = FUN_1400f08f0();
    uint8_t flags[8];
    FUN_140d54490(rax2, flags, 0, 1);
    FUN_1400f68f0(DAT_145aa4288, 0, 1);
    FUN_140d541f0(rax2);
    FUN_140d54510(rax2, flags);
}
}   // namespace f4m_140e9d430
