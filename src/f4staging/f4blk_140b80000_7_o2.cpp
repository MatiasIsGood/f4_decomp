// src/f4staging/f4blk_140b80000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b87b20
namespace f4m_140b87b20 {
// src: PC_PDB_2019 0x140b87b20
extern __declspec(thread) uint32_t DAT_146a8c9c0; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
    uint32_t previous;
};

class NiTexture;

class BSScaleformExternalTexture
{
public:
    NiTexture* QGamebryoTexture() const throw();
    char data[0x18];
};

namespace Scaleform { namespace GFx {
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj) throw();
    };
    enum { VT_DisplayObject = 0x0a, VTC_TypeMask = 0x8f };
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool Invoke(const char* name, Value* presult = 0)
    {
        return pObjectInterface->Invoke(pData, presult, name, 0, 0, IsDisplayObject());
    }
    ObjectInterface* pObjectInterface; // +0x00
    unsigned int Type;                 // +0x08
    void* pData;                       // +0x10
    void* pad18;
};
} }

extern BSScaleformExternalTexture* DAT_145a67ec0;

class PipboySubMenu
{
public:
    char pad[0x18];
};

class PipboyMapMenu : public PipboySubMenu
{
public:
    void CheckForMapTexturesLoaded();
    BSScaleformExternalTexture WorldMapTexture; // +0x18
    Scaleform::GFx::Value MapPageObj;           // +0x30
    unsigned int CenteredQuestMarkerID;         // +0x50
    unsigned int CenteredMapMarkerID;           // +0x54
    unsigned int uiQueuedFastTravelId;          // +0x58
    bool bMapTexturesSentToMenu;                // +0x5c
    bool bRequestedDelayedLocalMapRender;       // +0x5d
};

void PipboyMapMenu::CheckForMapTexturesLoaded()
{
    MemoryContextScope kContext(0x44);
    if (!bMapTexturesSentToMenu && WorldMapTexture.QGamebryoTexture() && DAT_145a67ec0 && DAT_145a67ec0->QGamebryoTexture()
        && MapPageObj.IsDisplayObject())
    {
        MapPageObj.Invoke("onMapTexturesLoaded");
        bMapTexturesSentToMenu = true;
    }
}
}   // namespace f4m_140b87b20
