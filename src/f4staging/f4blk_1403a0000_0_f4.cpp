// src/f4staging/f4blk_1403a0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"

// @f4 0x1403a08f0
namespace f4m_1403a08f0 {
extern __declspec(thread) int DAT_146a8c9c0;
extern uint8_t DAT_1458d08b3;

class TESObjectLAND;
class TESObjectCELL;
class QueuedFile;

extern "C" TESFile* FUN_140153690(void*, int);
bool FUN_1403a61f0(TESObjectLAND*);
bool FUN_1403a09e0(TESObjectLAND*);
void FUN_1403a18f0(TESObjectLAND*, bool);

class TESChildCell
{
public:
    virtual ~TESChildCell();
};

struct OBJ_LAND
{
    unsigned int iFlags;
};

struct LoadedLandData
{
    void* ppMesh[4];
};

class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    OBJ_LAND Data;
    TESObjectCELL* pParentCell;
    QueuedFile* spQueuedTextures;
    LoadedLandData* pLoadedData;

    bool FUN_1403a08f0(bool abLoad3D, bool abCreateHavokData);
};

struct TlsGuard
{
    int saved;
    TlsGuard() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x69; }
    ~TlsGuard() { DAT_146a8c9c0 = saved; }
};

bool TESObjectLAND::FUN_1403a08f0(bool abLoad3D, bool abCreateHavokData)
{
    TlsGuard guard;
    if (DAT_1458d08b3 != 0)
    {
        abLoad3D = false;
    }

    if ((Data.iFlags & 8) != 0)
    {
        if (pLoadedData->ppMesh[0] == 0)
        {
            if (abLoad3D)
            {
                FUN_1403a18f0(this, abCreateHavokData);
            }
        }
    }
    else if (((uint8_t)(Data.iFlags >> 10) & 1) != 0 || ((Data.iFlags & 0x27) != 0 && FUN_140153690(this, -1) != 0))
    {
        FUN_1403a61f0(this);
        bool result = FUN_1403a09e0(this);
        Data.iFlags |= 8;
        if (abLoad3D)
        {
            FUN_1403a18f0(this, abCreateHavokData);
        }
        return result;
    }
    else
    {
        FUN_1403a61f0(this);
        if (abLoad3D)
        {
            FUN_1403a18f0(this, abCreateHavokData);
        }
    }

    return true;
}
}   // namespace f4m_1403a08f0
