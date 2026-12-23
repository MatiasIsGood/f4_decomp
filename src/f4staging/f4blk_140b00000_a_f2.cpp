// src/f4staging/f4blk_140b00000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140b0aa80
namespace f4m_140b0aa80 {
// src: PC_PDB_2019 0x140b0aa80
extern const float DAT_14377d3b8; // thumbstick dead zone (0.35)
extern const float DAT_14377d388; // maximum zoom (40.0)
extern const float DAT_14377d370; // zoom speed (35.0)
extern const float DAT_14377d3a0; // minimum zoom (-40.0)
extern float DAT_145a670b0;       // current zoom
extern float DAT_145a670b4;       // frame time

class IDEvent
{
public:
    char pad00[0x24];
    int iHandled;          // +0x24
    char pad28[0x8];
    unsigned int uiIDCode; // +0x30
    unsigned int pad34;
};

class ThumbstickEvent : public IDEvent
{
public:
    float fXValue;         // +0x38
    float fYValue;         // +0x3c
};

class Inventory3DManager
{
public:
    bool GetModelAvailable() const;
    void Zoom(float afDelta);
};

class ContainerMenuBase
{
public:
    virtual void HandleEvent(const ThumbstickEvent* apEvent);
    char pad008[0x290 - 0x8];
    Inventory3DManager kInventory3D; // +0x290
};

void ContainerMenuBase::HandleEvent(const ThumbstickEvent* apEvent)
{
    if (apEvent->uiIDCode == 0xc && kInventory3D.GetModelAvailable())
    {
        float fY = apEvent->fYValue;
        if (fabsf(fY) > DAT_14377d3b8)
        {
            float fZoom = DAT_145a670b0 - DAT_145a670b4 * fY * DAT_14377d370;
            if (fZoom > DAT_14377d388)
                fZoom = DAT_14377d388;
            else if (fZoom < DAT_14377d3a0)
                fZoom = DAT_14377d3a0;
            float fDelta = fZoom - DAT_145a670b0;
            if (fabsf(fDelta) > 0.0f)
            {
                DAT_145a670b0 = fZoom;
                kInventory3D.Zoom(fDelta);
            }
            const_cast<ThumbstickEvent*>(apEvent)->iHandled = 2;
        }
    }
}
}   // namespace f4m_140b0aa80
