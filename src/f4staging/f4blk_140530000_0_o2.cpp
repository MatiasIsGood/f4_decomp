// src/f4staging/f4blk_140530000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140530b70
namespace f4m_140530b70 {
template <class T>
struct FlexSetting {
    void* vtable;
    T value;
    const char* name;
};

extern bool FUN_1404e37d0(void*, void*, unsigned int*, void*, void*, void*, void*, ...);
extern void FUN_140268280();
extern void FUN_140268b40(bool snapshot);
extern bool FUN_1402680a0();
extern void FUN_141c91e10(void* setting);
extern void FUN_141262e90(void* console, const char* format, ...);
extern void* DAT_1458e0ae0;
extern bool DAT_1458e11dd;
extern bool DAT_1458e11db;
extern bool DAT_1458e11da;
extern bool DAT_1458e11dc;
extern bool DAT_1436de2f0;
extern float DAT_1458e1234;
extern float DAT_1458e1220;
extern float DAT_1436de30c;
extern float DAT_1458e12e8;
extern float DAT_1436de310;
extern float DAT_1436de314;
extern float DAT_1436de318;
extern FlexSetting<int> DAT_1436de3e0;
extern FlexSetting<float> DAT_1436de3f8;
extern FlexSetting<int> DAT_1436de488;
extern FlexSetting<int> DAT_1436de440;
extern FlexSetting<float> DAT_1436de410;
extern FlexSetting<int> DAT_1436de4a0;
extern FlexSetting<int> DAT_1436de458;
extern FlexSetting<float> DAT_1436de428;
extern FlexSetting<int> DAT_1436de4b8;
extern FlexSetting<int> DAT_1436de470;
extern float DAT_1458e1224;
extern float DAT_1458e1228;
extern float DAT_1436de31c;
extern float DAT_1458e122c;
extern float DAT_1458e1230;
extern bool DAT_1458e11de;

bool FUN_140530b70(void* params, void* scriptData, void* subject, void* containingRef,
                   void* script, void* locals, double* result, unsigned int* offset)
{
    char command[512] = "";
    float value = -1.0f;
    if (!FUN_1404e37d0(params, scriptData, offset, subject, containingRef, script, locals, command, &value))
        return false;

    if (_stricmp(command, "off") == 0) {
        DAT_1458e11dd = true;
        FUN_140268280();
        return true;
    }

    if (_stricmp(command, "on") == 0) {
        DAT_1458e11dd = false;
        FUN_140268280();
        return true;
    }

    if (_stricmp(command, "reset") == 0) {
        FUN_140268280();
        return true;
    }

    if (_stricmp(command, "record") == 0) {
        FUN_140268b40(false);
        return true;
    }

    if (_stricmp(command, "snapshot") == 0) {
        FUN_140268b40(true);
        return true;
    }

    if (_stricmp(command, "drawParticles") == 0) {
        DAT_1458e11db = !DAT_1458e11db;
        return true;
    }

    if (_stricmp(command, "drawBounds") == 0) {
        DAT_1458e11da = !DAT_1458e11da;
        return true;
    }

    if (_stricmp(command, "drawCollision") == 0) {
        DAT_1458e11dc = !DAT_1458e11dc;
        return true;
    }

    if (_stricmp(command, "drawMeshes") == 0) {
        DAT_1436de2f0 = !DAT_1436de2f0;
        return true;
    }

    if (_stricmp(command, "adhesion") == 0) {
        if (value >= 0.0f) {
            DAT_1458e1234 = value;
        } else {
            FUN_141262e90(DAT_1458e0ae0, "  nvf adhesion %f", DAT_1458e1234);
            FUN_141262e90(DAT_1458e0ae0, "    sets how strongly particles stick to shapes");
        }
        return true;
    }

    if (_stricmp(command, "collDist") == 0) {
        if (value >= 0.0f) {
            DAT_1458e1220 = value;
        } else {
            FUN_141262e90(DAT_1458e0ae0, "  nvf collDist %f", DAT_1458e1220);
            FUN_141262e90(DAT_1458e0ae0, "    sets the distance particles maintain against shapes");
        }
        return true;
    }

    if (_stricmp(command, "damping") == 0) {
        if (value >= 0.0f) {
            DAT_1436de30c = value;
        } else {
            FUN_141262e90(DAT_1458e0ae0, "  nvf damping %f", DAT_1436de30c);
            FUN_141262e90(DAT_1458e0ae0, "    sets a drag force applied opposite to the particle velocity");
        }
        return true;
    }

    if (_stricmp(command, "dissipation") == 0) {
        if (value >= 0.0f) {
            DAT_1436de30c = value;
        } else {
            FUN_141262e90(DAT_1458e0ae0, "  nvf dissipation %f", DAT_1458e12e8);
            FUN_141262e90(DAT_1458e0ae0, "    damps particle velocity based on how many particle contacts it has");
        }
        return true;
    }

    if (_stricmp(command, "dynFric") == 0) {
        if (value >= 0.0f) {
            DAT_1436de310 = value;
        } else {
            FUN_141262e90(DAT_1458e0ae0, "  nvf dynFric %f", DAT_1436de310);
            FUN_141262e90(DAT_1458e0ae0, "    Coefficient of friction used when colliding against shapes");
        }
        return true;
    }

    if (_stricmp(command, "statFric") == 0) {
        if (value >= 0.0f) {
            DAT_1436de314 = value;
        } else {
            FUN_141262e90(DAT_1458e0ae0, "  nvf statFric %f", DAT_1436de314);
            FUN_141262e90(DAT_1458e0ae0, "    Coefficient of static friction used when colliding against shapes");
        }
        return true;
    }

    if (_stricmp(command, "partFric") == 0) {
        if (value >= 0.0f) {
            DAT_1436de318 = value;
        } else {
            FUN_141262e90(DAT_1458e0ae0, "  nvf partFric %f", DAT_1436de318);
            FUN_141262e90(DAT_1458e0ae0, "    Coefficient of friction used when colliding particles");
        }
        return true;
    }

    if (_stricmp(command, "quality") == 0) {
        if (value >= 0.0f) {
            int level = static_cast<int>(value);
            if (level < 0)
                level = 0;
            else if (level > 2)
                level = 2;
            DAT_1436de3e0.value = level;
            FUN_141c91e10(&DAT_1436de3e0);
            FUN_140268280();
        } else {
            FUN_141262e90(DAT_1458e0ae0, "  nvf quality %i", DAT_1436de3e0.value);
        }
        if (DAT_1436de3e0.value < 1)
            FUN_141262e90(DAT_1458e0ae0, "  nvf killRadius/maxNeighbors/maxParticles %f %i %i", DAT_1436de3f8.value, DAT_1436de488.value, DAT_1436de440.value);
        else if (DAT_1436de3e0.value == 1)
            FUN_141262e90(DAT_1458e0ae0, "  nvf killRadius/maxNeighbors/maxParticles %f %i %i", DAT_1436de410.value, DAT_1436de4a0.value, DAT_1436de458.value);
        else
            FUN_141262e90(DAT_1458e0ae0, "  nvf killRadius/maxNeighbors/maxParticles %f %i %i", DAT_1436de428.value, DAT_1436de4b8.value, DAT_1436de470.value);
        return true;
    }

    if (_stricmp(command, "killRadius0") == 0) {
        if (value >= 0.0f) {
            DAT_1436de3f8.value = value;
            FUN_141c91e10(&DAT_1436de3f8);
            if (DAT_1436de3e0.value == 0)
                FUN_140268280();
        }
        return true;
    }

    if (_stricmp(command, "killRadius1") == 0) {
        if (value >= 0.0f) {
            DAT_1436de410.value = value;
            FUN_141c91e10(&DAT_1436de410);
            if (DAT_1436de3e0.value == 1)
                FUN_140268280();
        }
        return true;
    }

    if (_stricmp(command, "killRadius2") == 0) {
        if (value >= 0.0f) {
            DAT_1436de428.value = value;
            FUN_141c91e10(&DAT_1436de428);
            if (DAT_1436de3e0.value == 2)
                FUN_140268280();
        }
        return true;
    }

    if (_stricmp(command, "maxNeighbors0") == 0) {
        if (value >= 0.0f) {
            DAT_1436de488.value = static_cast<int>(value);
            FUN_141c91e10(&DAT_1436de488);
            if (DAT_1436de3e0.value == 0)
                FUN_140268280();
        }
        return true;
    }

    if (_stricmp(command, "maxNeighbors1") == 0) {
        if (value >= 0.0f) {
            DAT_1436de4a0.value = static_cast<int>(value);
            FUN_141c91e10(&DAT_1436de4a0);
            if (DAT_1436de3e0.value == 1)
                FUN_140268280();
        }
        return true;
    }

    if (_stricmp(command, "maxNeighbors2") == 0) {
        if (value >= 0.0f) {
            DAT_1436de4b8.value = static_cast<int>(value);
            FUN_141c91e10(&DAT_1436de4b8);
            if (DAT_1436de3e0.value == 2)
                FUN_140268280();
        }
        return true;
    }

    if (_stricmp(command, "maxParticles0") == 0) {
        if (value >= 0.0f) {
            DAT_1436de440.value = static_cast<int>(value);
            FUN_141c91e10(&DAT_1436de440);
            if (DAT_1436de3e0.value == 0)
                FUN_140268280();
        }
        return true;
    }

    if (_stricmp(command, "maxParticles1") == 0) {
        if (value >= 0.0f) {
            DAT_1436de458.value = static_cast<int>(value);
            FUN_141c91e10(&DAT_1436de458);
            if (DAT_1436de3e0.value == 1)
                FUN_140268280();
        }
        return true;
    }

    if (_stricmp(command, "maxParticles2") == 0) {
        if (value >= 0.0f) {
            DAT_1436de470.value = static_cast<int>(value);
            FUN_141c91e10(&DAT_1436de470);
            if (DAT_1436de3e0.value == 2)
                FUN_140268280();
        }
        return true;
    }

    if (_stricmp(command, "maxSpeed") == 0) {
        if (value >= 0.0f) {
            DAT_1458e1224 = value;
        } else {
            FUN_141262e90(DAT_1458e0ae0, "  nvf maxSpeed %f", DAT_1458e1224);
            FUN_141262e90(DAT_1458e0ae0, "    Particle velocity will be clamped to this magnitude at the end of each step");
        }
        return true;
    }

    if (_stricmp(command, "radius") == 0) {
        if (value >= 0.0f) {
            DAT_1458e1228 = value;
        } else {
            FUN_141262e90(DAT_1458e0ae0, "  nvf radius %f", DAT_1458e1228);
            FUN_141262e90(DAT_1458e0ae0, "    The maximum interaction radius for particles");
        }
        return true;
    }

    if (_stricmp(command, "restitution") == 0) {
        if (value >= 0.0f) {
            DAT_1436de31c = value;
        } else {
            FUN_141262e90(DAT_1458e0ae0, "  nvf restitution %f", DAT_1436de31c);
            FUN_141262e90(DAT_1458e0ae0, "    bounce used when colliding against shapes, particle collisions are always inelastic");
        }
        return true;
    }

    if (_stricmp(command, "sleep") == 0) {
        if (value >= 0.0f) {
            DAT_1458e122c = value;
        } else {
            FUN_141262e90(DAT_1458e0ae0, "  nvf sleep %f", DAT_1458e122c);
            FUN_141262e90(DAT_1458e0ae0, "    Particles with a velocity magnitude < this threshold will be considered fixed");
        }
        return true;
    }

    if (_stricmp(command, "restDist") == 0) {
        if (value >= 0.0f) {
            DAT_1458e1230 = value;
        } else {
            FUN_141262e90(DAT_1458e0ae0, "  nvf restDist %f", DAT_1458e1230);
            FUN_141262e90(DAT_1458e0ae0, "    the distance particles attempt to maintain from each other; clamped to (0... radius]");
        }
        return true;
    }

    if (_stricmp(command, "screenShot") == 0) {
        DAT_1458e11de = !DAT_1458e11de;
        if (DAT_1458e11de)
            FUN_141262e90(DAT_1458e0ae0, "Screen Capture for shooting stuff is ON!");
        else
            FUN_141262e90(DAT_1458e0ae0, "Screen Capture for shooting stuff is OFF :(");
        return true;
    }

    if (_stricmp(command, "info") == 0) {
        FUN_141262e90(DAT_1458e0ae0, "Flex Settings");
        if (!FUN_1402680a0())
            FUN_141262e90(DAT_1458e0ae0, "  [DISABLED]");
        FUN_141262e90(DAT_1458e0ae0, "  screenShot %s", DAT_1458e11de ? "on" : "off");
        FUN_141262e90(DAT_1458e0ae0, "  adhesion = %.2f", DAT_1458e1234);
        FUN_141262e90(DAT_1458e0ae0, "  collDist = %.2f", DAT_1458e1220);
        FUN_141262e90(DAT_1458e0ae0, "  damping = %.2f", DAT_1436de30c);
        FUN_141262e90(DAT_1458e0ae0, "  dissipation = %.2f", DAT_1458e12e8);
        FUN_141262e90(DAT_1458e0ae0, "  dynFric = %.2f", DAT_1436de310);
        FUN_141262e90(DAT_1458e0ae0, "  statFric = %.2f", DAT_1436de314);
        FUN_141262e90(DAT_1458e0ae0, "  partFric = %.2f", DAT_1436de318);
        FUN_141262e90(DAT_1458e0ae0, "  maxSpeed = %.2f", DAT_1458e1224);
        FUN_141262e90(DAT_1458e0ae0, "  radius = %.2f", DAT_1458e1228);
        FUN_141262e90(DAT_1458e0ae0, "  restitution = %.2f", DAT_1436de31c);
        FUN_141262e90(DAT_1458e0ae0, "  sleep = %.2f", DAT_1458e122c);
        FUN_141262e90(DAT_1458e0ae0, "  restDist = %.2f", DAT_1458e1230);
        return true;
    }

    FUN_141262e90(DAT_1458e0ae0, "  nvf <off|on>");
    FUN_141262e90(DAT_1458e0ae0, "  screenShot toggle");
    FUN_141262e90(DAT_1458e0ae0, "  record toggle");
    FUN_141262e90(DAT_1458e0ae0, "  reset");
    FUN_141262e90(DAT_1458e0ae0, "  adhesion <J/m^2>");
    FUN_141262e90(DAT_1458e0ae0, "  collDist <m>");
    FUN_141262e90(DAT_1458e0ae0, "  damping <scale>");
    FUN_141262e90(DAT_1458e0ae0, "  dissipation <scale>");
    FUN_141262e90(DAT_1458e0ae0, "  dynFric <ratio>");
    FUN_141262e90(DAT_1458e0ae0, "  statFric <ratio>");
    FUN_141262e90(DAT_1458e0ae0, "  partFric <ratio>");
    FUN_141262e90(DAT_1458e0ae0, "  maxSpeed <m/s>");
    FUN_141262e90(DAT_1458e0ae0, "  radius <m>");
    FUN_141262e90(DAT_1458e0ae0, "  restitution <scale>");
    FUN_141262e90(DAT_1458e0ae0, "  sleep <m/s>");
    FUN_141262e90(DAT_1458e0ae0, "  restDist <m>");
    return false;
}
}   // namespace f4m_140530b70
