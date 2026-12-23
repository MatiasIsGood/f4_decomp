// src/f4staging/f4blk_140d30000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140d3c380
namespace f4m_140d3c380 {
class NiDirectionalLight {
public:
  virtual ~NiDirectionalLight();
  virtual void DeleteThis();
  long m_uiRefCount;
  void DecRefCount() {
    long count = _InterlockedDecrement(&m_uiRefCount);
    if (!count)
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer(T *p = 0) : m_pObject(p) {
    if (p)
      _InterlockedIncrement(&p->m_uiRefCount);
  }
  NiPointer(const NiPointer &rhs) {
    T *p = rhs.m_pObject;
    if (p)
      _InterlockedIncrement(&p->m_uiRefCount);
    m_pObject = p;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
};

class BSFogProperty;
class ShadowSceneNode;
class NiAVObject;
struct NiUpdateData {
  float fTime;
  void *pCamera;
  unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
  NiUpdateData()
      : fTime(0), pCamera(0), uiFlags(0), uiRenderObjects(0),
        uiFadeNodeDepth(0) {}
};
class BSMultiBoundNode;
struct NiNodeOps {
  void *objectMethods[58];
  void (*AttachChild)(BSMultiBoundNode *, NiAVObject *, bool);
};
class BSMultiBoundNode {
public:
  NiNodeOps *ops;
};
struct Sun {
  void *skyObject[2];
  NiAVObject *spSunBaseNode, *spSunGlareNode, *spSunBase, *spSunQuery,
      *spSunGlare;
  NiPointer<NiDirectionalLight> spLight, spCloudLight;
};
struct Sky {
  char rootAndWeather[128];
  Sun *pSun;
};
extern Sky *DAT_145aa4250;
extern BSMultiBoundNode *DAT_145aa4370, *DAT_145aa4378;
extern BSFogProperty *DAT_145aa4380;
extern ShadowSceneNode *DAT_146721b70;
extern void FUN_14064d560(Sky *, BSMultiBoundNode *, BSFogProperty *);
extern void FUN_142811360(ShadowSceneNode *, NiDirectionalLight *);
extern void FUN_142811510(ShadowSceneNode *, NiDirectionalLight *);
extern void FUN_141ba3be0(BSMultiBoundNode *, NiUpdateData &);
extern __declspec(thread) unsigned DAT_146a8c9c0;
class MemoryContext {
  unsigned previous;

public:
  MemoryContext(unsigned c) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = c; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class Main {
public:
  static void InitSky();
};

// src: PC_PDB_2019 0x140d3c380
void Main::InitSky() {
  MemoryContext context(90);
  FUN_14064d560(DAT_145aa4250, DAT_145aa4370, DAT_145aa4380);
  DAT_145aa4378->ops->AttachChild(DAT_145aa4378,
                                  DAT_145aa4250->pSun->spSunGlareNode, true);
  FUN_142811360(DAT_146721b70, DAT_145aa4250->pSun
                                   ? DAT_145aa4250->pSun->spLight
                                   : NiPointer<NiDirectionalLight>());
  FUN_142811510(DAT_146721b70, DAT_145aa4250->pSun
                                   ? DAT_145aa4250->pSun->spCloudLight
                                   : NiPointer<NiDirectionalLight>());
  NiUpdateData SkyUpdateData;
  FUN_141ba3be0(DAT_145aa4370, SkyUpdateData);
  NiUpdateData WeatherUpdateData;
  FUN_141ba3be0(DAT_145aa4378, WeatherUpdateData);
}
}   // namespace f4m_140d3c380

// @f4 0x140d3cbe0
namespace f4m_140d3cbe0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

enum MEM_CONTEXT { MEM_CONTEXT_RENDER = 0x18 };

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext)
    {
        ePrevious = (MEM_CONTEXT)DAT_146a8c9c0;
        DAT_146a8c9c0 = aeContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = ePrevious; }
    MEM_CONTEXT ePrevious;
};

class BSFixedString;

class UI
{
public:
    bool GetMenuOpen(const BSFixedString& arMenu);

    void BeginRender();
    void ScreenSpace_RenderMenus();
    void EndRender();
};

extern UI* DAT_1458d0898;

bool IsDwordAt1ECPositive(const unsigned int* apValue);


namespace InterfaceStrings { const BSFixedString& QPipboyMenu(); }
namespace nsPipboy_LocalMap { void RenderLocalMap(); }

namespace DrawWorld
{
    void Begin();
    void Render_PreUI();
    void NotifyDoneRendering();
    void FUN_142857700();
    void FUN_142857710();
    void ClearSunShadowFocusTargets();
}

class ImageSpaceManager
{
public:
    static void Copy(int aiSource, int aiTarget);
};

namespace JobListManager
{
    enum RUNNING_STATE { RS_NONE = 0, RS_RUNNING = 1 };
    bool CheckState(RUNNING_STATE aeState);
}

class BSThreadStagesManager
{
public:
    static void SetThreadStage(unsigned int auiStage);
    static void WaitOnThreadStage(unsigned int auiThread, unsigned int auiStage);
};

class Renderer_DAT_1461e0900
{
public:
    void FUN_141d0b3b0();
    void FUN_141d0b390();
};

extern Renderer_DAT_1461e0900 DAT_1461e0900;

class ScrapHeap
{
public:
    void ClearKeepPages();
};

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
    static char DAT_1438cc980[];
    static unsigned int DAT_1438cce00;
};

extern bool DAT_14609a270;
extern bool DAT_14378e4f8;
extern bool DAT_145aa42ac;
extern bool DAT_145aa467c;
extern bool DAT_145aa4267;
extern int DAT_14378f30c;
extern int DAT_146541f98;

class Main
{
public:
    void DrawWorld_And_UI(bool abBackground);
protected:
    bool DrawGamePause();

    void* pVTable;
    char pad08[0x18];
    unsigned int uiLocalMapRenderDelay;
};

// src: PC_PDB_2019 0x140d3cbe0
void Main::DrawWorld_And_UI(bool abBackground)
{
    {
        AutoMemContext context(MEM_CONTEXT_RENDER);
        DAT_14609a270 = true;
        if (!DrawGamePause())
        {
            DrawWorld::Begin();
            bool bFreezeFrame;
            if (!(DAT_14378e4f8 && IsDwordAt1ECPositive((const unsigned int*)DAT_1458d0898)) && !DAT_145aa42ac)
            {
                bFreezeFrame = false;
                if (DAT_145aa467c)
                {
                    DAT_145aa467c = false;
                    DAT_146541f98 = DAT_14378f30c;
                }
            }
            else
            {
                bFreezeFrame = true;
                if (!DAT_145aa467c)
                {
                    DAT_145aa467c = true;
                    DAT_14378f30c = DAT_146541f98;
                    DAT_146541f98 = 0;
                }
            }
            if (!bFreezeFrame || !DAT_145aa4267)
            {
                DrawWorld::Render_PreUI();
                if (bFreezeFrame)
                    ImageSpaceManager::Copy(1, 15);
            }
            DAT_145aa4267 = bFreezeFrame;
            if (!abBackground)
            {
                DrawWorld::NotifyDoneRendering();
                BSThreadStagesManager::SetThreadStage(5);
            }
            if (DAT_145aa4267)
                ImageSpaceManager::Copy(15, 1);
            if (JobListManager::CheckState(JobListManager::RS_RUNNING))
            {
                DAT_1461e0900.FUN_141d0b3b0();
                BSThreadStagesManager::WaitOnThreadStage(0, 1);
                DAT_1461e0900.FUN_141d0b390();
            }
            DAT_1458d0898->BeginRender();
            DrawWorld::FUN_142857700();
            if (uiLocalMapRenderDelay && --uiLocalMapRenderDelay == 0)
            {
                UI* pUI = DAT_1458d0898;
                if (pUI->GetMenuOpen(InterfaceStrings::QPipboyMenu()))
                    nsPipboy_LocalMap::RenderLocalMap();
            }
            DrawWorld::FUN_142857710();
            DrawWorld::ClearSunShadowFocusTargets();
        }
        else
        {
            DrawGamePause();
        }
    }
    DAT_14609a270 = false;
    if (!abBackground)
        MemoryManager::GetSingleton().GetThreadScrapHeap()->ClearKeepPages();
    DAT_1458d0898->ScreenSpace_RenderMenus();
    DAT_1458d0898->EndRender();
}
}   // namespace f4m_140d3cbe0
