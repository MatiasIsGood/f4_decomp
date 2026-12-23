// src/f4staging/f4blk_141290000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141297750
namespace f4m_141297750 {
extern "C" {
    extern uint8_t DAT_145adbe10;
    extern uint8_t DAT_145adbe0c;
}

extern "C" uint8_t FUN_141297750()
{
    if (DAT_145adbe10 != 0 || DAT_145adbe0c != 0)
    {
        return 1;
    }

    return 0;
}
}   // namespace f4m_141297750

// @f4 0x141297ae0
namespace f4m_141297ae0 {
void FUN_142110390(void* target, const char* name, int argument);

// Calls FUN_142110390 on target with the name "requestLoadingText" and 0.  src: STRING "requestLoadingText"
void CallRequestLoadingText(void* target)
{
    FUN_142110390(target, "requestLoadingText", 0);
}
}   // namespace f4m_141297ae0

// @f4 0x141297b00
namespace f4m_141297b00 {
struct FUN_141297b00_Item
{
    uint8_t unk00[0x30];
    int32_t count; // 0x30
};

// Reasoned: handles the item only while its count is 0.
struct FUN_141297b00_Owner
{
    void FUN_1412985d0(FUN_141297b00_Item* item);
    void FUN_141297b00(FUN_141297b00_Item* item);
};

void FUN_141297b00_Owner::FUN_141297b00(FUN_141297b00_Item* item)
{
    if (item->count == 0)
        FUN_1412985d0(item);
}
}   // namespace f4m_141297b00

// @f4 0x141297b20
namespace f4m_141297b20 {
struct FUN_141297b20_Settings
{
    uint8_t unk00[0x25];
    bool    enabled; // 0x25
};

extern FUN_141297b20_Settings* DAT_145aa4278;

struct FUN_141297b20_Form
{
    bool IsFlag() const { return flag ? true : false; }
    uint8_t  unk00[0x10];
    uint32_t unkLow : 10;
    uint32_t flag   : 1;
    uint32_t unkHigh : 21;
};

bool FUN_1404dff40(FUN_141297b20_Form* form);

// Reasoned: the form's flag (bit 10 at 0x10) when enabled, else the general check.
struct FUN_141297b20_Object
{
    bool FUN_141297b20(FUN_141297b20_Form* form) const;
};

bool FUN_141297b20_Object::FUN_141297b20(FUN_141297b20_Form* form) const
{
    if (DAT_145aa4278->enabled)
        return form->IsFlag();
    return FUN_1404dff40(form);
}
}   // namespace f4m_141297b20

// @f4 0x141297b50
namespace f4m_141297b50 {
void FUN_1400fb180(char*, char*, uint32_t, uint32_t);
void FUN_140d38b40(char*);
void FUN_1400fb360(char*, uint32_t, uint32_t, float, uint8_t);
extern char* DAT_145aa4278;
extern char* DAT_145aa4288;
extern char* DAT_145aa4388;
extern float DAT_142c4b1f0;
extern uint8_t DAT_145adbe0c;
extern void* DAT_142c175b8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141297b50()
{
    char* value1 = DAT_145aa4388;
    char* value2 = DAT_145aa4288;
    DAT_145adbe0c = 1;
    char* value3 = *reinterpret_cast<char**>((value1 + 0xCC8));
    FUN_1400fb180(value2, value3, 0, 0);
    uint8_t value5 = DAT_145adbe0c;
    if (value5 != 0) {
        for (;;) {
            char* value6 = DAT_145aa4278;
            FUN_140d38b40(value6);
            reinterpret_cast<void (*)(uint32_t)>(DAT_142c175b8)(0x32);
            uint8_t value9 = DAT_145adbe0c;
            if (value9 == 0) {
                break;
            }
            continue;
        }
    }
    char* value10 = DAT_145aa4288;
    float value11 = DAT_142c4b1f0;
    FUN_1400fb360(value10, 0, 0, value11, 0x0);
}
}   // namespace f4m_141297b50

// @f4 0x141297be0
namespace f4m_141297be0 {
class NiCamera;
struct NiPoint4 {
  float x, y, z, w;
  NiPoint4 &operator=(const NiPoint4 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
    return *this;
  }
};
struct NiColor {
  float r, g, b;
  NiColor &operator=(const NiColor &c) {
    r = c.r;
    g = c.g;
    b = c.b;
    return *this;
  }
};
namespace BSGraphics {
struct FogStateType {
  NiPoint4 rangeData;
  NiColor nearLowColor;
  float power;
  NiColor nearHighColor;
  float clamp;
  NiColor farLowColor;
  float highDensityScale;
  NiColor farHighColor;
  float padding;
  NiPoint4 highLowRangeData;
};
class State {
public:
  unsigned frameData[5];
  FogStateType FogState;
  char screenData[0x34];
  unsigned TaaState;
  void SetCameraData(NiCamera const *, bool, float, float);
  void UpdateTemporalData();
};
class Renderer {
public:
  void SetClearColor(float, float, float, float);
  void Flush();
  void ResetState();
};
enum SetRenderTargetMode { Default = 0 };
class RenderTargetManager {
public:
  void SetCurrentRenderTarget(int, int, SetRenderTargetMode);
  void SetCurrentViewportForceToRenderTargetDimensions();
  void SetCurrentViewportDefault();
};
} // namespace BSGraphics
namespace Interface3D {
class Renderer {
public:
  char renderData[0x56];
  bool bDefRenderMainScreen, EnableAO;
  char cameraData[0x158];
  NiCamera *spCamera_NativeAspect;
  void Enable(bool);
  void Disable();
};
} // namespace Interface3D
class BackgroundScreenModel {
public:
  Interface3D::Renderer *GetRenderer();
};
class UI {
public:
  void ScreenSpace_SetRenderTarget();
  void BeginRender();
  void EndRender();
  void ScreenSpace_RenderMenus();
};
class BSScaleformRenderer {
public:
  char rendererData[0x390];
  bool bInitialized;
  void Initialize();
};
struct BSScaleformManager {
  char managerData[0x18];
  BSScaleformRenderer *renderer;
};
struct ShadowSceneNode {
  char sceneData[0x2f8];
  float fWorldWetnessLevel;
};
class Main {
public:
  void DrawWorld_And_UI(bool);
};
class ImageSpaceManager;
class ImageSpaceEffectParam;
struct LightRoot {
  struct Methods {
    void *nodeMethods[45];
    void (*setHidden)(LightRoot *, bool);
  } *methods;
};
namespace BSDFCompositeShaderEnvmapAccumulator {
void CopyPendingTexturesToArray();
}
class VatsEffectControl {
public:
  static void RenderQueriesAndMask(NiCamera *);
};
extern void FUN_140ae6c60(unsigned);
extern void FUN_140ae6c70(unsigned);
extern void FUN_1427da0d0(ImageSpaceManager *, int, int, int,
                          ImageSpaceEffectParam *);
extern BSGraphics::Renderer DAT_1461e0900;
extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern BSGraphics::State DAT_146541ef0;
extern BSScaleformManager *DAT_1458de410;
extern UI *DAT_1458d0898;
extern Main *DAT_145aa4278;
extern ShadowSceneNode *DAT_146721b70;
extern bool DAT_145adbe0f, DAT_1438086a8;
extern unsigned DAT_1458df4d8;
extern unsigned char DAT_146721c19;
extern bool DAT_146732e06, DAT_146732e04;
extern BackgroundScreenModel *DAT_145a5f890;
extern LightRoot *DAT_145adbe38;
extern ImageSpaceManager *DAT_1467220e8;

class LoadingMenu {
public:
  static void Render();
};

// src: PC_PDB_2019 0x141297be0
void LoadingMenu::Render() {
  if (DAT_146721b70)
    DAT_146721b70->fWorldWetnessLevel = 0.0f;
  if (!DAT_1458de410->renderer->bInitialized) {
    DAT_14384fd30.SetCurrentRenderTarget(0, 0, BSGraphics::Default);
    DAT_1458d0898->ScreenSpace_SetRenderTarget();
    DAT_14384fd30.SetCurrentViewportForceToRenderTargetDimensions();
    DAT_1458de410->renderer->Initialize();
    return;
  }
  BSGraphics::FogStateType fst;
  memset(&fst, 0, sizeof(fst));
  fst.rangeData.x = 1.0e9f;
  fst.rangeData.y = 1.0e9f;
  fst.rangeData.z = 0.0f;
  fst.rangeData.w = 1.0f;
  fst.highLowRangeData.x = fst.highLowRangeData.y = fst.highLowRangeData.z =
      fst.highLowRangeData.w = 0.0f;
  DAT_146541ef0.FogState = fst;
  BSDFCompositeShaderEnvmapAccumulator::CopyPendingTexturesToArray();
  if (DAT_145adbe0f) {
    DAT_145aa4278->DrawWorld_And_UI(true);
    return;
  }
  DAT_1461e0900.SetClearColor(0, 0, 0, 1);
  DAT_14384fd30.SetCurrentRenderTarget(0, 2, BSGraphics::Default);
  DAT_14384fd30.SetCurrentViewportForceToRenderTargetDimensions();
  DAT_1461e0900.Flush();
  DAT_1458d0898->BeginRender();
  Interface3D::Renderer *renderer = DAT_145a5f890->GetRenderer();
  if (renderer) {
    DAT_1461e0900.ResetState();
    renderer->bDefRenderMainScreen = DAT_1438086a8;
    renderer->EnableAO = DAT_1458df4d8 <= 0;
    if (DAT_1458df4d8 > 0) {
      DAT_146721c19 = 4;
      DAT_146541ef0.SetCameraData(renderer->spCamera_NativeAspect, false, 0, 1);
      DAT_14384fd30.SetCurrentViewportDefault();
      DAT_1461e0900.Flush();
      VatsEffectControl::RenderQueriesAndMask(renderer->spCamera_NativeAspect);
    }
    DAT_146541ef0.UpdateTemporalData();
    renderer->Enable(false);
    if (DAT_145adbe38 && DAT_1458df4d8 > 0) {
      DAT_145adbe38->methods->setHidden(DAT_145adbe38, true);
      FUN_140ae6c60(37);
      DAT_145adbe38->methods->setHidden(DAT_145adbe38, false);
    }
    FUN_140ae6c60(2);
    renderer->Disable();
    renderer->bDefRenderMainScreen = false;
    renderer->EnableAO = false;
  }
  bool temporalAA = DAT_146541ef0.TaaState == 1;
  if (DAT_1458df4d8 > 0) {
    DAT_146732e06 = true;
    DAT_146732e04 = true;
    FUN_1427da0d0(DAT_1467220e8, 68, 26, 2, 0);
    if (temporalAA) {
      FUN_1427da0d0(DAT_1467220e8, 15, 2, 1, 0);
      FUN_1427da0d0(DAT_1467220e8, 18, 1, 0, 0);
    } else {
      FUN_1427da0d0(DAT_1467220e8, 15, 2, 0, 0);
    }
    DAT_146732e06 = false;
  } else {
    if (temporalAA) {
      FUN_1427da0d0(DAT_1467220e8, 15, 2, 1, 0);
      FUN_1427da0d0(DAT_1467220e8, 18, 1, 0, 0);
    } else {
      FUN_1427da0d0(DAT_1467220e8, 15, 2, 0, 0);
    }
  }
  DAT_1461e0900.SetClearColor(0, 0, 0, 1);
  DAT_14384fd30.SetCurrentRenderTarget(0, 32, BSGraphics::Default);
  DAT_1461e0900.Flush();
  FUN_140ae6c70(0);
  DAT_1458d0898->ScreenSpace_RenderMenus();
  DAT_1458d0898->EndRender();
}
}   // namespace f4m_141297be0
