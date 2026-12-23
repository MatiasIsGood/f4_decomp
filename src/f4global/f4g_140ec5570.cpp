#include "f4_common.h"

class DoorTeleportData;
class NiPoint3;
class TES;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
uint64_t FUN_140ec5570(uint64_t *a1,uint8_t *a2);
class DoorTeleportData {
public:
    ::NiPoint3 const & GetTeleportPosition();
    ::TESObjectCELL * GetTeleportCell();
    ::TESWorldSpace * GetTeleportWorldSpace();
};
class TES {
public:
    bool ClearOldestBufferedCell();
    ::TESWorldSpace * GetWorldSpace() const;
    void PreloadWorld(::TESWorldSpace *, int, int, bool);
};
class TESObjectREFR {
public:
    ::DoorTeleportData * GetTeleport() const;
};

extern uint8_t * DAT_145aa4288;

uint8_t FUN_140ec5440(uint64_t, uint8_t *);

uint64_t FUN_140ec5570(uint64_t *a1,uint8_t *a2)
{
    uint8_t *v1;
    uint8_t *v2;
    uint8_t *v3;
    uint8_t *v4;
    uint8_t *v5;
    float v6;
    float v7;

    if (*(char *)*a1 == '\0') {
        v1 = ((uint8_t *)(((::TESObjectREFR *)(a2))->GetTeleport()));
        v2 = ((uint8_t *)(((::DoorTeleportData *)(v1))->GetTeleportWorldSpace()));
        if (v2 != (uint8_t *)0x0) {
            v3 = ((uint8_t *)(((::TES *)(DAT_145aa4288))->GetWorldSpace()));
            if (!((v3 == (uint8_t *)0x0) || (v3 = ((uint8_t *)(((::TES *)(DAT_145aa4288))->GetWorldSpace())), v3 == v2))) {
                ((::TES *)(DAT_145aa4288))->ClearOldestBufferedCell();
            }
            else {
                v1 = ((uint8_t *)(((::TESObjectREFR *)(a2))->GetTeleport()));
                v4 = ((uint8_t *)&(((::DoorTeleportData *)(v1))->GetTeleportPosition()));
                v7 = (float)(int)*(float *)(v4 + 4);
                if (!(0.0f <= *(float *)(v4 + 4) - v7)) {
                    v7 = v7 - 1.0f;
                }
                v6 = (float)(int)*(float *)v4;
                if (!(0.0f <= *(float *)v4 - v6)) {
                    v6 = v6 - 1.0f;
                }
                ((::TES *)(DAT_145aa4288))->PreloadWorld((::TESWorldSpace *)(v2), (int)v6 >> 0xc, (int)v7 >> 0xc, false);
            }
            *(uint8_t *)*a1 = 1;
        }
    }
    v1 = ((uint8_t *)(((::TESObjectREFR *)(a2))->GetTeleport()));
    v5 = ((uint8_t *)(((::DoorTeleportData *)(v1))->GetTeleportCell()));
    FUN_140ec5440(a1[1],v5);
    return 1;
}
