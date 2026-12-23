// src/f4staging/f4blk_141d30000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141d312d0
namespace f4m_141d312d0 {
extern bool DAT_14384fd20;
extern unsigned DAT_1438cce00;
extern const void *DAT_142c4a948[], *DAT_142c496c8[];
class MemoryManager {
public:
  static void FUN_141b0f450(char *, unsigned *);
  void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
namespace BSGraphics {
struct CubeMapRenderTargetProperties {
  unsigned uiWidth, uiHeight, eFormat, uiMultiSample;
  bool bSampleable;
  int iAlias, i360Alias, i360Group, i360TileHeight;
  bool operator==(const CubeMapRenderTargetProperties &rhs) const {
    return uiWidth == rhs.uiWidth && uiHeight == rhs.uiHeight &&
           eFormat == rhs.eFormat && uiMultiSample == rhs.uiMultiSample &&
           bSampleable == rhs.bSampleable && iAlias == rhs.iAlias &&
           i360Alias == rhs.i360Alias && i360Group == rhs.i360Group &&
           i360TileHeight == rhs.i360TileHeight;
  }
};
class Renderer {
  friend class RenderTargetManager;

protected:
  unsigned CreateCubeMapRenderTarget(int, const wchar_t *,
                                     const CubeMapRenderTargetProperties &);
};
class RenderTargetManager {
  char targetData[3488];
  CubeMapRenderTargetProperties pCubeMapRenderTargetDataA[1];
  unsigned RenderTargetIdA[100], DepthStencilTargetIdA[12],
      CubeMapRenderTargetIdA[1];

public:
  template <class Props> struct TTargetHandles {
    Props Properties;
    void *TargetHandleL;
    TTargetHandles() : TargetHandleL(0) {}
  };
  enum TARGET_PERSISTENCY : signed char { Temporary, Persistent, External };
  void CreateCubeMapRenderTarget(int, const CubeMapRenderTargetProperties &,
                                 TARGET_PERSISTENCY);
};
typedef RenderTargetManager::TTargetHandles<CubeMapRenderTargetProperties>
    CubeHandles;
struct HandleIterator {
  CubeHandles **current;
  bool operator!=(const HandleIterator &other) const {
    return current != other.current;
  }
  HandleIterator &operator++() {
    ++current;
    return *this;
  }
  CubeHandles *&operator*() const { return *current; }
  HandleIterator(const HandleIterator &other) : current(other.current) {}
};
struct HandleArray : BSTArrayHeapAllocator, BSTArrayBase {
  HandleIterator FUN_141d355d0();
  HandleIterator FUN_141d35650();
  struct AllocatorFunctor {
    const void **vtable;
    BSTArrayHeapAllocator *allocator;
    AllocatorFunctor(BSTArrayHeapAllocator *owner)
        : vtable(DAT_142c4a948), allocator(owner) {}
    ~AllocatorFunctor() { vtable = DAT_142c496c8; }
  };
  void append(CubeHandles *h) {
    unsigned i;
    {
      AllocatorFunctor alloc(this);
      i = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(alloc),
                           capacity, sizeof(h));
    }
    if (i != ~0u)
      ::new (static_cast<CubeHandles **>(data) + i) CubeHandles *(h);
  }
};
} // namespace BSGraphics
extern BSGraphics::HandleArray DAT_146542af8;
extern BSGraphics::Renderer DAT_1461e0900;
extern BSGraphics::CubeHandles *DAT_146542650[];
extern void *DAT_146542658[];
struct TargetMode {
  signed char mode;
  bool active;
};
extern TargetMode DAT_146542ac0[];
namespace BSGraphics {
// src: PC_PDB_2019 0x141d312d0
void RenderTargetManager::CreateCubeMapRenderTarget(
    int aIndex, const CubeMapRenderTargetProperties &arProperties,
    TARGET_PERSISTENCY aPersistent) {
  if (DAT_14384fd20)
    aPersistent = Persistent;
  pCubeMapRenderTargetDataA[aIndex] = arProperties;
  DAT_146542ac0[aIndex].mode = aPersistent;
  switch (aPersistent) {
  case Persistent:
    CubeMapRenderTargetIdA[aIndex] = DAT_1461e0900.CreateCubeMapRenderTarget(
        aIndex, L"Cubemap target", pCubeMapRenderTargetDataA[aIndex]);
    break;
  case External:
    DAT_146542658[aIndex] = 0;
    DAT_146542650[aIndex] = 0;
    break;
  case Temporary: {
    CubeMapRenderTargetIdA[aIndex] = ~0u;
    DAT_146542658[aIndex] = 0;
    CubeHandles *handles = 0;
    HandleIterator it = DAT_146542af8.FUN_141d355d0();
    HandleIterator end = DAT_146542af8.FUN_141d35650();
    auto visit = [&](CubeHandles *entry) {
      if (entry->Properties == arProperties) {
        handles = entry;
        return true;
      }
      return false;
    };
    for (HandleIterator cursor(it), last(end); cursor != last; ++cursor) {
      if (visit(*cursor))
        break;
    }
    if (!handles) {
      if (DAT_1438cce00 != 2)
        MemoryManager::FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980),
                                     &DAT_1438cce00);
      handles = ::new (DAT_1438cc980.Allocate(sizeof(CubeHandles), 0, false))
          CubeHandles;
      handles->Properties = arProperties;
      DAT_146542af8.append(handles);
    }
    DAT_146542650[aIndex] = handles;
    break;
  }
  }
}
} // namespace BSGraphics
}   // namespace f4m_141d312d0

// @f4 0x141d31540
namespace f4m_141d31540 {
extern "C" {
    extern uint8_t DAT_140000000[];
}

extern "C" void FUN_141d31540(void* unused_rcx, int32_t index, uint8_t value)
{
    uint8_t* base = DAT_140000000;
    if (*reinterpret_cast<int64_t*>(&base[0x6542660 + (index * 8)]) != -1)
    {
        base[0x65429e1 + (index * 2)] = value;
    }
}
}   // namespace f4m_141d31540

// @f4 0x141d31570
namespace f4m_141d31570 {
// src: PC_PDB_2019 0x141d31570
// unsigned int BSGraphics::RenderTargetManager::QCurrentRenderTargetWidth() const
// (BSGraphics/BSGraphicsRenderTargetManager.cpp): the width of the render target bound in the current context's
// shadow state, else of its depth-stencil target, else 0.

namespace BSGraphics {

// Renderer state as last set (layout reduced to what this needs).
struct RendererShadowState
{
    char unk00[0x84];
    int32_t iRenderTarget;     // 84
    int32_t iDepthStencil;     // 88
};

// The renderer context; the shadow state sits at +0x1b70.
struct Context
{
    char unk0000[0x1b70];
    RendererShadowState ShadowState;   // 1b70
};

// src: PC_PDB_2019 (BSGraphics::RenderTargetProperties, 32 bytes)
struct RenderTargetProperties
{
    unsigned int uiWidth;    // 00
    unsigned int uiHeight;   // 04
    char unk08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSGraphics::DepthStencilTargetProperties, 24 bytes)
struct DepthStencilTargetProperties
{
    unsigned int uiWidth;    // 00
    unsigned int uiHeight;   // 04
    char unk08[0x18 - 0x08];
};

}   // namespace BSGraphics

extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;   // the thread's current renderer context
extern BSGraphics::Context* DAT_1461ddc68;                       // the default renderer context

namespace BSGraphics {

inline RendererShadowState* GetCurrentShadowState()
{
    Context* context = DAT_146a8cb20;
    if (context)
        return &context->ShadowState;
    return &DAT_1461ddc68->ShadowState;
}

// src: PC_PDB_2019 (BSGraphics::RenderTargetManager)
class RenderTargetManager
{
public:
    unsigned int QCurrentRenderTargetWidth() const;

    RenderTargetProperties pRenderTargetDataA[100];               // 000
    DepthStencilTargetProperties pDepthStencilTargetDataA[12];    // c80
};

unsigned int RenderTargetManager::QCurrentRenderTargetWidth() const
{
    RendererShadowState* state = GetCurrentShadowState();
    if (state->iRenderTarget >= 0)
        return pRenderTargetDataA[state->iRenderTarget].uiWidth;
    if (state->iDepthStencil > 0)
        return pDepthStencilTargetDataA[state->iDepthStencil].uiWidth;
    return 0;
}

}   // namespace BSGraphics
}   // namespace f4m_141d31570

// @f4 0x141d315e0
namespace f4m_141d315e0 {
// src: PC_PDB_2019 0x141d315e0
// unsigned int BSGraphics::RenderTargetManager::QCurrentRenderTargetHeight() const
// (BSGraphics/BSGraphicsRenderTargetManager.cpp): the height of the render target bound in the current context's
// shadow state, else of its depth-stencil target, else 0.

namespace BSGraphics {

// Renderer state as last set (layout reduced to what this needs).
struct RendererShadowState
{
    char unk00[0x84];
    int32_t iRenderTarget;     // 84
    int32_t iDepthStencil;     // 88
};

// The renderer context; the shadow state sits at +0x1b70.
struct Context
{
    char unk0000[0x1b70];
    RendererShadowState ShadowState;   // 1b70
};

// src: PC_PDB_2019 (BSGraphics::RenderTargetProperties, 32 bytes)
struct RenderTargetProperties
{
    unsigned int uiWidth;    // 00
    unsigned int uiHeight;   // 04
    char unk08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSGraphics::DepthStencilTargetProperties, 24 bytes)
struct DepthStencilTargetProperties
{
    unsigned int uiWidth;    // 00
    unsigned int uiHeight;   // 04
    char unk08[0x18 - 0x08];
};

}   // namespace BSGraphics

extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;   // the thread's current renderer context
extern BSGraphics::Context* DAT_1461ddc68;                       // the default renderer context

namespace BSGraphics {

inline RendererShadowState* GetCurrentShadowState()
{
    Context* context = DAT_146a8cb20;
    if (context)
        return &context->ShadowState;
    return &DAT_1461ddc68->ShadowState;
}

// src: PC_PDB_2019 (BSGraphics::RenderTargetManager)
class RenderTargetManager
{
public:
    unsigned int QCurrentRenderTargetHeight() const;

    RenderTargetProperties pRenderTargetDataA[100];               // 000
    DepthStencilTargetProperties pDepthStencilTargetDataA[12];    // c80
};

unsigned int RenderTargetManager::QCurrentRenderTargetHeight() const
{
    RendererShadowState* state = GetCurrentShadowState();
    if (state->iRenderTarget >= 0)
        return pRenderTargetDataA[state->iRenderTarget].uiHeight;
    if (state->iDepthStencil > 0)
        return pDepthStencilTargetDataA[state->iDepthStencil].uiHeight;
    return 0;
}

}   // namespace BSGraphics
}   // namespace f4m_141d315e0

// @f4 0x141d31650
namespace f4m_141d31650 {
extern __declspec(thread) uint64_t DAT_146a8cb20;
extern uint64_t DAT_1461ddc68;

uint32_t FUN_141d31650()
{
    const uint64_t value241 = DAT_146a8cb20;
    if (!(value241 == 0)) {
        const uint32_t value331 = *reinterpret_cast<const uint32_t*>(value241 + 0x1bf4);
        return value331;
    } else {
        const uint64_t value401 = DAT_1461ddc68;
        const uint32_t value471 = *reinterpret_cast<const uint32_t*>(value401 + 0x1bf4);
        return value471;
    }
}
}   // namespace f4m_141d31650

// @f4 0x141d31690
namespace f4m_141d31690 {
// src: reasoned
struct RenderThreadState {
    char pad[0x1bf4];
    int32_t currentTarget;
};

// src: PC_PDB_2019 0x141d31690
struct RenderTargetManager {
    char pad[3524];
    uint32_t RenderTargetIdA[100];
    int QCurrentPlatformRenderTarget() const;
};

extern "C" uint32_t _tls_index;
extern __declspec(thread) RenderThreadState* DAT_146a8cb20;
extern RenderThreadState* DAT_1461ddc68;

int RenderTargetManager::QCurrentPlatformRenderTarget() const
{
    RenderThreadState* state = DAT_146a8cb20;
    int index;
    if (state)
        index = state->currentTarget;
    else
        index = DAT_1461ddc68->currentTarget;
    return RenderTargetIdA[index];
}
}   // namespace f4m_141d31690

// @f4 0x141d316e0
namespace f4m_141d316e0 {
extern __declspec(thread) void *DAT_146a8cb20;
extern void *DAT_1461ddc68;

uint32_t FUN_141d316e0() {
  char *entry = static_cast<char *>(DAT_146a8cb20);
  if (entry) {
    return *reinterpret_cast<uint32_t *>(entry + 0x1bf8);
  }
  return *reinterpret_cast<uint32_t *>(static_cast<char *>(DAT_1461ddc68) +
                                       0x1bf8);
}
}   // namespace f4m_141d316e0

// @f4 0x141d31720
namespace f4m_141d31720 {
// src: reasoned
struct RenderThreadState {
    char pad[0x1bf8];
    int32_t currentDepthStencilTarget;
};

// src: PC_PDB_2019 0x141d31720
struct RenderTargetManager {
    char pad[3924];
    uint32_t DepthStencilTargetIdA[12];
    int QCurrentPlatformDepthStencilTarget() const;
};

extern "C" uint32_t _tls_index;
extern __declspec(thread) RenderThreadState* DAT_146a8cb20;
extern RenderThreadState* DAT_1461ddc68;

int RenderTargetManager::QCurrentPlatformDepthStencilTarget() const
{
    RenderThreadState* state = DAT_146a8cb20;
    int index;
    if (state)
        index = state->currentDepthStencilTarget;
    else
        index = DAT_1461ddc68->currentDepthStencilTarget;
    return DepthStencilTargetIdA[index];
}
}   // namespace f4m_141d31720

// @f4 0x141d31770
namespace f4m_141d31770 {
// Returns the fixed value 0x6; what the value means is not known yet.
int FUN_141d31770()
{
    return 0x6;
}
}   // namespace f4m_141d31770

// @f4 0x141d31780
namespace f4m_141d31780 {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* DAT_146a8cb20;
extern RenderThreadContext* DAT_1461ddc68;

namespace BSGraphics
{
struct CubeMapRenderTargetProperties
{
    uint32_t width;     // 00
    uint32_t height;    // 04
    uint32_t unk008, unk00C, unk010, unk014, unk018, unk01C, unk020;
};

class RenderTargetManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98;
    CubeMapRenderTargetProperties cubeMapRenderTargetData[1];   // DA0
    int renderTargetIndex[100];    // DC4
    int depthStencilIndex[12];     // F54
    int cubeMapIndex[1];           // F84
    uint32_t unkF88, unkF8C, unkF90, unkF94, unkF98, unkF9C, unkFA0;
    uint8_t unkFA4;
    uint8_t unkFA5;
    uint8_t unkFA6;
    bool useDynamicResolutionViewportAsDefaultViewport;   // FA7

    uint32_t QCurrentCubeMapRenderTargetWidth() const;
};
}

// src: PC_PDB_2019 0x141d31780
uint32_t BSGraphics::RenderTargetManager::QCurrentCubeMapRenderTargetWidth() const
{
    RenderThreadContext* context = DAT_146a8cb20;
    RendererShadowState* state;
    if (context) {
        state = &context->shadowState;
    } else {
        state = &DAT_1461ddc68->shadowState;
    }
    return cubeMapRenderTargetData[state->currentCubeMapRenderTarget].width;
}
}   // namespace f4m_141d31780

// @f4 0x141d317d0
namespace f4m_141d317d0 {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* DAT_146a8cb20;
extern RenderThreadContext* DAT_1461ddc68;

namespace BSGraphics
{
struct CubeMapRenderTargetProperties
{
    uint32_t width;     // 00
    uint32_t height;    // 04
    uint32_t unk008, unk00C, unk010, unk014, unk018, unk01C, unk020;
};

class RenderTargetManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98;
    CubeMapRenderTargetProperties cubeMapRenderTargetData[1];   // DA0
    int renderTargetIndex[100];    // DC4
    int depthStencilIndex[12];     // F54
    int cubeMapIndex[1];           // F84
    uint32_t unkF88, unkF8C, unkF90, unkF94, unkF98, unkF9C, unkFA0;
    uint8_t unkFA4;
    uint8_t unkFA5;
    uint8_t unkFA6;
    bool useDynamicResolutionViewportAsDefaultViewport;   // FA7

    uint32_t QCurrentCubeMapRenderTargetHeight() const;
};
}

// src: PC_PDB_2019 0x141d317d0
uint32_t BSGraphics::RenderTargetManager::QCurrentCubeMapRenderTargetHeight() const
{
    RenderThreadContext* context = DAT_146a8cb20;
    RendererShadowState* state;
    if (context) {
        state = &context->shadowState;
    } else {
        state = &DAT_1461ddc68->shadowState;
    }
    return cubeMapRenderTargetData[state->currentCubeMapRenderTarget].height;
}
}   // namespace f4m_141d317d0

// @f4 0x141d31820
namespace f4m_141d31820 {
extern __declspec(thread) uint64_t DAT_146a8cb20;
extern uint64_t DAT_1461ddc68;

uint32_t FUN_141d31820()
{
    const uint64_t value241 = DAT_146a8cb20;
    if (!(value241 == 0)) {
        const uint32_t value331 = *reinterpret_cast<const uint32_t*>(value241 + 0x1bfc);
        return value331;
    } else {
        const uint64_t value401 = DAT_1461ddc68;
        const uint32_t value471 = *reinterpret_cast<const uint32_t*>(value401 + 0x1bfc);
        return value471;
    }
}
}   // namespace f4m_141d31820

// @f4 0x141d31860
namespace f4m_141d31860 {
struct RendererState {
    uint8_t unk00;
};

extern __declspec(thread) RendererState* DAT_146a8cb20;
extern RendererState* DAT_1461ddc68;

// The renderer state block of the calling thread, or the default one when the thread has none.
inline uint8_t* GetShadowState()
{
    RendererState* state = DAT_146a8cb20;
    if (state)
        return reinterpret_cast<uint8_t*>(state) + 0x1b70;
    return reinterpret_cast<uint8_t*>(DAT_1461ddc68) + 0x1b70;
}

// Holds a table of values (at +0xF84) indexed by a renderer state index.
struct PerModeValues {
    const uint32_t* GetValues() const { return reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0xf84); }

    uint32_t FUN_141d31860() const;
};

// The table entry selected by the index at +0x8C of the calling thread's renderer state block.
uint32_t PerModeValues::FUN_141d31860() const
{
    int32_t mode = *reinterpret_cast<const int32_t*>(GetShadowState() + 0x8c);
    return GetValues()[mode];
}
}   // namespace f4m_141d31860

// @f4 0x141d318b0
namespace f4m_141d318b0 {
// src: PC_PDB_2019 0x141d318b0
// void BSGraphics::RenderTargetManager::SetCurrentRenderTarget(int aIndex, int aRenderTarget, SetRenderTargetMode)
// (BSGraphics/BSGraphicsRenderTargetManager.cpp): records the render target in the current context's shadow state
// (slot 0 only; the cube-map target is cleared) and binds the target's id through the renderer.

namespace BSGraphics {

enum SetRenderTargetMode
{
};

// Renderer state as last set (layout reduced to what this needs).
struct RendererShadowState
{
    char unk00[0x84];
    int32_t iRenderTarget;          // 84
    int32_t iDepthStencil;          // 88
    int32_t iCubeMapRenderTarget;   // 8c
};

// The renderer context; the shadow state sits at +0x1b70.
struct Context
{
    char unk0000[0x1b70];
    RendererShadowState ShadowState;   // 1b70
};

class RenderTargetManager;

// src: PC_PDB_2019 (BSGraphics::Renderer)
class Renderer
{
    friend class RenderTargetManager;

protected:
    void SetRenderTarget(RendererShadowState& arState, unsigned int auiIndex, int aiTarget,
                         SetRenderTargetMode aMode);
};

}   // namespace BSGraphics

extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;   // the thread's current renderer context
extern BSGraphics::Context* DAT_1461ddc68;                       // the default renderer context
extern BSGraphics::Renderer DAT_1461e0900;                       // the renderer

namespace BSGraphics {

inline RendererShadowState* GetCurrentShadowState()
{
    Context* context = DAT_146a8cb20;
    if (context)
        return &context->ShadowState;
    return &DAT_1461ddc68->ShadowState;
}

// src: PC_PDB_2019 (BSGraphics::RenderTargetManager)
class RenderTargetManager
{
public:
    void SetCurrentRenderTarget(int aIndex, int aRenderTarget, SetRenderTargetMode aMode);

    char pRenderTargetDataA[0xdc4];       // 000 RenderTargetProperties[100], DepthStencil..., CubeMap...
    unsigned int RenderTargetIdA[100];    // dc4
};

void RenderTargetManager::SetCurrentRenderTarget(int aIndex, int aRenderTarget, SetRenderTargetMode aMode)
{
    RendererShadowState* state = GetCurrentShadowState();
    state->iCubeMapRenderTarget = -1;
    if (aIndex == 0)
        state->iRenderTarget = aRenderTarget;
    int id = -1;
    if (aRenderTarget != -1)
        id = RenderTargetIdA[aRenderTarget];
    DAT_1461e0900.SetRenderTarget(*state, aIndex, id, aMode);
}

}   // namespace BSGraphics
}   // namespace f4m_141d318b0

// @f4 0x141d31940
namespace f4m_141d31940 {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* DAT_146a8cb20;
extern RenderThreadContext* DAT_1461ddc68;

namespace BSGraphics
{
struct CubeMapRenderTargetProperties
{
    uint32_t width;     // 00
    uint32_t height;    // 04
    uint32_t unk008, unk00C, unk010, unk014, unk018, unk01C, unk020;
};

class RenderTargetManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98;
    CubeMapRenderTargetProperties cubeMapRenderTargetData[1];   // DA0
    int renderTargetIndex[100];    // DC4
    int depthStencilIndex[12];     // F54
    int cubeMapIndex[1];           // F84
    uint32_t unkF88, unkF8C, unkF90, unkF94, unkF98, unkF9C, unkFA0;
    uint8_t unkFA4;
    uint8_t unkFA5;
    uint8_t unkFA6;
    bool useDynamicResolutionViewportAsDefaultViewport;   // FA7

    void SetCurrentDepthStencilTarget(int target, SetRenderTargetMode mode, int slice, bool copy);
};
}

// src: PC_PDB_2019 0x141d31940
void BSGraphics::RenderTargetManager::SetCurrentDepthStencilTarget(int target, SetRenderTargetMode mode, int slice, bool copy)
{
    RenderThreadContext* context = DAT_146a8cb20;
    RendererShadowState* state;
    if (context) {
        state = &context->shadowState;
    } else {
        state = &DAT_1461ddc68->shadowState;
    }
    state->currentDepthStencilTarget = target;
    int platformTarget = depthStencilIndex[target];
    if (state->depthStencilTarget != platformTarget || state->depthStencilTargetMode != mode || mode != SRTM_RESTORE || state->depthStencilSlice != slice) {
        state->stateUpdateFlags |= 1;
        state->depthStencilTarget = platformTarget;
        state->depthStencilTargetMode = mode;
        state->depthStencilSlice = slice;
    }
}
}   // namespace f4m_141d31940

// @f4 0x141d319c0
namespace f4m_141d319c0 {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* DAT_146a8cb20;
extern RenderThreadContext* DAT_1461ddc68;

namespace BSGraphics
{
struct RenderTargetData
{
    void* resourceView;            // 00
    void* copyResourceView;        // 08
    void* unorderedAccessView;     // 10
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct DepthStencilTargetData
{
    void* depthResourceView;       // 00
    void* stencilResourceView;     // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048;
    uint64_t unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088;
    uint64_t unk090;
};

struct CubeMapRenderTargetData
{
    uint64_t unk00;
    void* resourceView;            // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038;
};

class Renderer
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    RenderTargetData renderTargets[103];               // A80
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    DepthStencilTargetData depthStencilTargets[12];    // 1DE0
    uint64_t unk2500, unk2508, unk2510, unk2518, unk2520, unk2528, unk2530, unk2538;
    CubeMapRenderTargetData cubeMapRenderTargets[1];   // 2540
    uint64_t unk2580;

    // src: PC_PDB_2019 0x141d0b020
    void UpdateViewPort(RendererShadowState& state, uint32_t width, uint32_t height, bool forceRenderTargetDimensions);
};

struct CubeMapRenderTargetProperties
{
    uint32_t width;     // 00
    uint32_t height;    // 04
    uint32_t unk008, unk00C, unk010, unk014, unk018, unk01C, unk020;
};

class RenderTargetManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98;
    CubeMapRenderTargetProperties cubeMapRenderTargetData[1];   // DA0
    int renderTargetIndex[100];    // DC4
    int depthStencilIndex[12];     // F54
    int cubeMapIndex[1];           // F84
    uint32_t unkF88, unkF8C, unkF90, unkF94, unkF98, unkF9C, unkFA0;
    uint8_t unkFA4;
    uint8_t unkFA5;
    uint8_t unkFA6;
    bool useDynamicResolutionViewportAsDefaultViewport;   // FA7

    void SetCurrentCubeMapRenderTarget(int target, SetRenderTargetMode mode, int view);
};
}

extern BSGraphics::Renderer DAT_1461e0900;

// src: PC_PDB_2019 0x141d319c0
void BSGraphics::RenderTargetManager::SetCurrentCubeMapRenderTarget(int target, SetRenderTargetMode mode, int view)
{
    RenderThreadContext* context = DAT_146a8cb20;
    RendererShadowState* state;
    if (context) {
        state = &context->shadowState;
    } else {
        state = &DAT_1461ddc68->shadowState;
    }
    state->currentCubeMapRenderTarget = target;
    int platformTarget = target == -1 ? -1 : cubeMapIndex[target];
    if (state->cubeMapRenderTarget != platformTarget || state->cubeMapRenderTargetMode != mode || state->cubeMapRenderTargetView != view) {
        state->stateUpdateFlags |= 1;
        state->cubeMapRenderTarget = platformTarget;
        state->cubeMapRenderTargetView = view;
        state->cubeMapRenderTargetMode = mode;
    }
    DAT_1461e0900.UpdateViewPort(*state, 0, 0, false);
}
}   // namespace f4m_141d319c0

// @f4 0x141d31a60
namespace f4m_141d31a60 {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* DAT_146a8cb20;
extern RenderThreadContext* DAT_1461ddc68;

namespace BSGraphics
{
struct RenderTargetData
{
    void* resourceView;            // 00
    void* copyResourceView;        // 08
    void* unorderedAccessView;     // 10
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct DepthStencilTargetData
{
    void* depthResourceView;       // 00
    void* stencilResourceView;     // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048;
    uint64_t unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088;
    uint64_t unk090;
};

struct CubeMapRenderTargetData
{
    uint64_t unk00;
    void* resourceView;            // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038;
};

class Renderer
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    RenderTargetData renderTargets[103];               // A80
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    DepthStencilTargetData depthStencilTargets[12];    // 1DE0
    uint64_t unk2500, unk2508, unk2510, unk2518, unk2520, unk2528, unk2530, unk2538;
    CubeMapRenderTargetData cubeMapRenderTargets[1];   // 2540
    uint64_t unk2580;

    // src: PC_PDB_2019 0x141d0b020
    void UpdateViewPort(RendererShadowState& state, uint32_t width, uint32_t height, bool forceRenderTargetDimensions);
};

struct CubeMapRenderTargetProperties
{
    uint32_t width;     // 00
    uint32_t height;    // 04
    uint32_t unk008, unk00C, unk010, unk014, unk018, unk01C, unk020;
};

class RenderTargetManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98;
    CubeMapRenderTargetProperties cubeMapRenderTargetData[1];   // DA0
    int renderTargetIndex[100];    // DC4
    int depthStencilIndex[12];     // F54
    int cubeMapIndex[1];           // F84
    uint32_t unkF88, unkF8C, unkF90, unkF94, unkF98, unkF9C, unkFA0;
    uint8_t unkFA4;
    uint8_t unkFA5;
    uint8_t unkFA6;
    bool useDynamicResolutionViewportAsDefaultViewport;   // FA7

    void SetCurrentViewportCustomDimensions(uint32_t width, uint32_t height);
};
}

extern BSGraphics::Renderer DAT_1461e0900;

// src: PC_PDB_2019 0x141d31a60
void BSGraphics::RenderTargetManager::SetCurrentViewportCustomDimensions(uint32_t width, uint32_t height)
{
    RenderThreadContext* context = DAT_146a8cb20;
    RendererShadowState* state;
    if (context) {
        state = &context->shadowState;
    } else {
        state = &DAT_1461ddc68->shadowState;
    }
    DAT_1461e0900.UpdateViewPort(*state, width, height, false);
}
}   // namespace f4m_141d31a60

// @f4 0x141d31ac0
namespace f4m_141d31ac0 {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* DAT_146a8cb20;
extern RenderThreadContext* DAT_1461ddc68;

namespace BSGraphics
{
struct RenderTargetData
{
    void* resourceView;            // 00
    void* copyResourceView;        // 08
    void* unorderedAccessView;     // 10
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct DepthStencilTargetData
{
    void* depthResourceView;       // 00
    void* stencilResourceView;     // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048;
    uint64_t unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088;
    uint64_t unk090;
};

struct CubeMapRenderTargetData
{
    uint64_t unk00;
    void* resourceView;            // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038;
};

class Renderer
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    RenderTargetData renderTargets[103];               // A80
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    DepthStencilTargetData depthStencilTargets[12];    // 1DE0
    uint64_t unk2500, unk2508, unk2510, unk2518, unk2520, unk2528, unk2530, unk2538;
    CubeMapRenderTargetData cubeMapRenderTargets[1];   // 2540
    uint64_t unk2580;

    // src: PC_PDB_2019 0x141d0b020
    void UpdateViewPort(RendererShadowState& state, uint32_t width, uint32_t height, bool forceRenderTargetDimensions);
};

struct CubeMapRenderTargetProperties
{
    uint32_t width;     // 00
    uint32_t height;    // 04
    uint32_t unk008, unk00C, unk010, unk014, unk018, unk01C, unk020;
};

class RenderTargetManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98;
    CubeMapRenderTargetProperties cubeMapRenderTargetData[1];   // DA0
    int renderTargetIndex[100];    // DC4
    int depthStencilIndex[12];     // F54
    int cubeMapIndex[1];           // F84
    uint32_t unkF88, unkF8C, unkF90, unkF94, unkF98, unkF9C, unkFA0;
    uint8_t unkFA4;
    uint8_t unkFA5;
    uint8_t unkFA6;
    bool useDynamicResolutionViewportAsDefaultViewport;   // FA7

    void SetCurrentViewportDefault();
};
}

extern BSGraphics::Renderer DAT_1461e0900;

// src: PC_PDB_2019 0x141d31ac0
void BSGraphics::RenderTargetManager::SetCurrentViewportDefault()
{
    RenderThreadContext* context = DAT_146a8cb20;
    RendererShadowState* state;
    if (context) {
        state = &context->shadowState;
    } else {
        state = &DAT_1461ddc68->shadowState;
    }
    DAT_1461e0900.UpdateViewPort(*state, 0, 0, !useDynamicResolutionViewportAsDefaultViewport);
}
}   // namespace f4m_141d31ac0

// @f4 0x141d31b20
namespace f4m_141d31b20 {
struct RenderState_141d31b20 {
    char pad[0x1b70];
};

struct Context_141d31b20 {
    char pad[0x1b70];
    RenderState_141d31b20 state;
};

extern __declspec(thread) Context_141d31b20* DAT_146a8cb20;
extern Context_141d31b20* DAT_1461ddc68;
extern char DAT_1461e0900[];

void FUN_141d0b020(void* a, void* state, uint64_t b, uint64_t c, bool flag);

void FUN_141d31b20()
{
    RenderState_141d31b20& s = DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
    FUN_141d0b020(DAT_1461e0900, &s, 0, 0, true);
}
}   // namespace f4m_141d31b20

// @f4 0x141d31b80
namespace f4m_141d31b80 {
struct Obj {
    char m_pad[0xfa7];
    unsigned char m_value;
};

void FUN_141d31b80(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_141d31b80

// @f4 0x141d31e20
namespace f4m_141d31e20 {
// name: interlocked count at +0xfb4

// src: reasoned name (reference-count adjust on a field at 0xfb4: increment when not releasing,

void AdjustUsageCount_141d31e20(void* object, bool release)
{
    uint32_t* refCount = (uint32_t*)((char*)object + 0xfb4);
    if (!release) {
        _InterlockedIncrement((long*)refCount);
    } else if (*refCount > 0) {
        _InterlockedDecrement((long*)refCount);
    }
}
}   // namespace f4m_141d31e20

// @f4 0x141d31e50
namespace f4m_141d31e50 {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* DAT_146a8cb20;
extern RenderThreadContext* DAT_1461ddc68;

namespace BSGraphics
{
struct RenderTargetData
{
    void* resourceView;            // 00
    void* copyResourceView;        // 08
    void* unorderedAccessView;     // 10
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct DepthStencilTargetData
{
    void* depthResourceView;       // 00
    void* stencilResourceView;     // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048;
    uint64_t unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088;
    uint64_t unk090;
};

struct CubeMapRenderTargetData
{
    uint64_t unk00;
    void* resourceView;            // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038;
};

class Renderer
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    RenderTargetData renderTargets[103];               // A80
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    DepthStencilTargetData depthStencilTargets[12];    // 1DE0
    uint64_t unk2500, unk2508, unk2510, unk2518, unk2520, unk2528, unk2530, unk2538;
    CubeMapRenderTargetData cubeMapRenderTargets[1];   // 2540
    uint64_t unk2580;

    // src: PC_PDB_2019 0x141d35160
    void SetTextureRenderTarget(uint32_t slot, int target, bool copy)
    {
        void* view = copy ? renderTargets[target].copyResourceView : renderTargets[target].resourceView;
        RenderThreadContext* context = DAT_146a8cb20;
        RendererShadowState* state;
        if (context) {
            state = &context->shadowState;
        } else {
            state = &DAT_1461ddc68->shadowState;
        }
        if (state->psTexture[slot] != view) {
            state->psTexture[slot] = view;
            state->psResourceModifiedBits |= 1 << slot;
            if (state->psTextureMinLodMode[slot] != 0) {
                state->psTextureMinLodMode[slot] = 0;
                state->psSamplerModifiedBits |= 1 << slot;
            }
        }
    }
};

struct CubeMapRenderTargetProperties
{
    uint32_t width;     // 00
    uint32_t height;    // 04
    uint32_t unk008, unk00C, unk010, unk014, unk018, unk01C, unk020;
};

class RenderTargetManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98;
    CubeMapRenderTargetProperties cubeMapRenderTargetData[1];   // DA0
    int renderTargetIndex[100];    // DC4
    int depthStencilIndex[12];     // F54
    int cubeMapIndex[1];           // F84
    uint32_t unkF88, unkF8C, unkF90, unkF94, unkF98, unkF9C, unkFA0;
    uint8_t unkFA4;
    uint8_t unkFA5;
    uint8_t unkFA6;
    bool useDynamicResolutionViewportAsDefaultViewport;   // FA7

    void SetTextureRenderTarget(uint32_t slot, int target, bool copy);
};
}

extern BSGraphics::Renderer DAT_1461e0900;

// src: PC_PDB_2019 0x141d31e50
void BSGraphics::RenderTargetManager::SetTextureRenderTarget(uint32_t slot, int target, bool copy)
{
    DAT_1461e0900.SetTextureRenderTarget(slot, renderTargetIndex[target], copy);
}
}   // namespace f4m_141d31e50

// @f4 0x141d31f00
namespace f4m_141d31f00 {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* DAT_146a8cb20;
extern RenderThreadContext* DAT_1461ddc68;

namespace BSGraphics
{
struct RenderTargetData
{
    void* resourceView;            // 00
    void* copyResourceView;        // 08
    void* unorderedAccessView;     // 10
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct DepthStencilTargetData
{
    void* depthResourceView;       // 00
    void* stencilResourceView;     // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048;
    uint64_t unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088;
    uint64_t unk090;
};

struct CubeMapRenderTargetData
{
    uint64_t unk00;
    void* resourceView;            // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038;
};

class Renderer
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    RenderTargetData renderTargets[103];               // A80
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    DepthStencilTargetData depthStencilTargets[12];    // 1DE0
    uint64_t unk2500, unk2508, unk2510, unk2518, unk2520, unk2528, unk2530, unk2538;
    CubeMapRenderTargetData cubeMapRenderTargets[1];   // 2540
    uint64_t unk2580;

    // src: PC_PDB_2019 0x141d35160
    void SetTextureRenderTarget(uint32_t slot, int target, bool copy)
    {
        void* view = copy ? renderTargets[target].copyResourceView : renderTargets[target].resourceView;
        RenderThreadContext* context = DAT_146a8cb20;
        RendererShadowState* state;
        if (context) {
            state = &context->shadowState;
        } else {
            state = &DAT_1461ddc68->shadowState;
        }
        if (state->psTexture[slot] != view) {
            state->psTexture[slot] = view;
            state->psResourceModifiedBits |= 1 << slot;
            if (state->psTextureMinLodMode[slot] != 0) {
                state->psTextureMinLodMode[slot] = 0;
                state->psSamplerModifiedBits |= 1 << slot;
            }
        }
    }

    // src: reasoned name
    void SetTextureRenderTarget(uint32_t slot, int target, TextureAddressMode addressMode, bool copy)
    {
        SetTextureRenderTarget(slot, target, copy);
        RenderThreadContext* context = DAT_146a8cb20;
        RendererShadowState* state;
        if (context) {
            state = &context->shadowState;
        } else {
            state = &DAT_1461ddc68->shadowState;
        }
        if (state->psTextureAddressMode[slot] != addressMode) {
            state->psTextureAddressMode[slot] = addressMode;
            state->psSamplerModifiedBits |= 1 << slot;
        }
    }
};

struct CubeMapRenderTargetProperties
{
    uint32_t width;     // 00
    uint32_t height;    // 04
    uint32_t unk008, unk00C, unk010, unk014, unk018, unk01C, unk020;
};

class RenderTargetManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98;
    CubeMapRenderTargetProperties cubeMapRenderTargetData[1];   // DA0
    int renderTargetIndex[100];    // DC4
    int depthStencilIndex[12];     // F54
    int cubeMapIndex[1];           // F84
    uint32_t unkF88, unkF8C, unkF90, unkF94, unkF98, unkF9C, unkFA0;
    uint8_t unkFA4;
    uint8_t unkFA5;
    uint8_t unkFA6;
    bool useDynamicResolutionViewportAsDefaultViewport;   // FA7

    void SetTextureRenderTarget(uint32_t slot, int target, TextureAddressMode addressMode, bool copy);
};
}

extern BSGraphics::Renderer DAT_1461e0900;

// src: PC_PDB_2019 0x141d31f00
void BSGraphics::RenderTargetManager::SetTextureRenderTarget(uint32_t slot, int target, BSGraphics::TextureAddressMode addressMode, bool copy)
{
    DAT_1461e0900.SetTextureRenderTarget(slot, renderTargetIndex[target], addressMode, copy);
}
}   // namespace f4m_141d31f00

// @f4 0x141d31ff0
namespace f4m_141d31ff0 {
// One entry of the resource table (0x98 bytes); the resource pointer is the first field.  src: reasoned name
struct ResourceEntry {
    void* resource;
    char unknown008[0x90];
};

// The renderer's pending state.  src: reasoned name
struct PendingState {
    uint32_t dirty;
    char unknown004[0x10];
    uint32_t changedSlots;
    uint32_t clearedSlots;
    char unknown01c[0xc];
    bool changed;
    char unknown029[0x3b7];
    void* slots[16];
    uint32_t slotState[16];
};

// A per-thread renderer context.  src: reasoned name
struct RenderContext {
    char unknown000[0x1b70];
    PendingState state;
};

// An object mapping indices to resource-table rows at +0xf54.  src: reasoned name
struct ResourceUser {
    char unknown000[0xf54];
    int32_t rows[1];

    void FUN_141d31ff0(uint32_t slot, int32_t index);
};

extern ResourceEntry DAT_1461e26e0[];
extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;

// Binds the indexed resource to a slot of the pending renderer state, marking the slot changed.
void ResourceUser::FUN_141d31ff0(uint32_t slot, int32_t index)
{
    void* resource = DAT_1461e26e0[rows[index]].resource;
    RenderContext* context = DAT_146a8cb20;
    PendingState* state = context ? &context->state : &DAT_1461ddc68->state;
    if (state->slots[slot] != resource) {
        state->slots[slot] = resource;
        state->dirty |= 1;
        state->changed = true;
        uint32_t bit = 1 << slot;
        state->changedSlots |= bit;
        if (state->slotState[slot] != 0) {
            state->slotState[slot] = 0;
            state->clearedSlots |= bit;
        }
    }
}
}   // namespace f4m_141d31ff0
