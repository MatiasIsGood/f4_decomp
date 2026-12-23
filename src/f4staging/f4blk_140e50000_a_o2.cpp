// src/f4staging/f4blk_140e50000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140e5aea0
namespace f4m_140e5aea0 {
// AIProcess::ProcessSurfaceOneHour_High  // src: PDB 1.10.155

extern const float DAT_142c5c8d8;
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// BSPathingRequest // src: PDB 1.10.155
struct PathingRequest
{
    virtual void Destroy(int) = 0;  // +0x00 (deleting destructor)
    volatile long uiRefCount;       // +0x08
    unsigned char pad_0x0C[0x7C];
    float fZDelta;                  // +0x88 (Goal.fZDelta)
};

float __fastcall FUN_140410b80(Actor*);
void __fastcall FUN_141b0f450(unsigned char*, unsigned*);
void* __fastcall FUN_141b0efd0(void*, unsigned __int64, unsigned int, bool);
PathingRequest* __fastcall FUN_14077b570(void*);
void* __fastcall FUN_14040f290(Actor*);
void __fastcall FUN_140daf050(Actor*, PathingRequest**, NiPoint3*, void*, void*, float, void*, bool);
void __fastcall FUN_140dae310(Actor*, PathingRequest**);
void __fastcall FUN_140e72c50(void*, Actor*);

void __fastcall FUN_140e5aea0(void* this_, Actor* apActor)
{
    if (apActor == nullptr)
        return;

    NiPoint3 surfacepos = apActor->data.Location;
    surfacepos.z = FUN_140410b80(apActor) + 25.0f;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    PathingRequest* request;
    void* memory = FUN_141b0efd0(DAT_1438cc980, 0x140, 0, false);
    if (memory != nullptr)
    {
        request = FUN_14077b570(memory);
        if (request != nullptr)
            _InterlockedIncrement(&request->uiRefCount);
    }
    else
    {
        request = nullptr;
    }
    PathingRequest* apActora = request;
    if (request != nullptr)
        _InterlockedIncrement(&request->uiRefCount);

    void* parentCell = apActor->pParentCell;
    void* worldSpace = FUN_14040f290(apActor);
    FUN_140daf050(apActor, &apActora, &surfacepos, parentCell, worldSpace, 25.0f, nullptr, false);

    PathingRequest* v10 = apActora;
    if (apActora != nullptr && _InterlockedDecrement(&apActora->uiRefCount) == 0)
        v10->Destroy(1);

    request->fZDelta = 25.0f;
    PathingRequest* goal = request;
    _InterlockedIncrement(&goal->uiRefCount);
    FUN_140dae310(apActor, &goal);
    PathingRequest* v11 = goal;
    if (goal != nullptr && _InterlockedDecrement(&goal->uiRefCount) == 0)
        v11->Destroy(1);

    FUN_140e72c50(this_, apActor);

    if (_InterlockedDecrement(&request->uiRefCount) == 0)
        request->Destroy(1);
}
}   // namespace f4m_140e5aea0
