// src/f4staging/f4blk_141250000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include <new>
#include "BSTArray.h"

// @f4 0x141259250
namespace f4m_141259250 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(float vx, float vy, float vz) : x(vx), y(vy), z(vz) {}
    NiPoint3(const NiPoint3 &other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3 &operator=(const NiPoint3 &other) { x=other.x; y=other.y; z=other.z; return *this; }
};
struct NiPoint4 {
  float x, y, z, w;
  void Set(float newX, float newY, float newZ, float newW) {
    x = newX;
    y = newY;
    z = newZ;
    w = newW;
  }
  NiPoint4 &operator=(const NiPoint4 &other) {
    Set(other.x, other.y, other.z, other.w);
    return *this;
  }
};
struct NiMatrix3 {
    NiPoint4 row[3];
    NiMatrix3 &operator=(const NiMatrix3 &o) {
        for (int i = 0; i < 3; i++) {
            row[i] = o.row[i];
        }
        return *this;
    }
};


struct NiColor {
    float r, g, b;
    NiColor(float vr, float vg, float vb) : r(vr), g(vg), b(vb) {}
    NiColor(const NiColor &other) : r(other.r), g(other.g), b(other.b) {}
    NiColor &operator=(const NiColor &other) { r=other.r; g=other.g; b=other.b; return *this; }
};
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    long refCount;
    void Release() { unsigned remaining = _InterlockedDecrement(&refCount); if (remaining == 0) DeleteThis(); }
};
class NiAVObject : public NiObject {
public:
    char objectNet[0x30-sizeof(NiObject)];
    NiMatrix3 rotation;
    NiPoint3 translation;
    float scale;
};
template <class T> struct NiPointer {
    T *p;
    NiPointer() : p(0) {}
    ~NiPointer() { if (p) p->Release(); }
    void Set(T *next) {
        T *old = p;
        if (old != next) {
            if (next) _InterlockedIncrement(&next->refCount);
            p = next;
            if (old) old->Release();
        }
    }
};
struct ModelArgs {
    ModelArgs() throw()
        : iLODFadeMult(0), uiLoadLevel(0), bPrepareAfterLoad(true), bFaceGenModel(false), bUseErrorMarker(true),
          bPerformProcess(true), bCreateFadeNode(true), bLoadTextures(true) {}
    int iLODFadeMult;
    unsigned uiLoadLevel;
    unsigned char bPrepareAfterLoad : 1;
    unsigned char bFaceGenModel : 1;
    unsigned char bUseErrorMarker : 1;
    unsigned char bPerformProcess : 1;
    unsigned char bCreateFadeNode : 1;
    unsigned char bLoadTextures : 1;
};
struct ModelPathTable { void *slots[7]; const char *(*GetPath)(void *); };
struct InventoryArt { char form[0x68]; ModelPathTable *model; char textureData[0x28]; class BGSMaterialSwap *swap; };
struct Book { char data[0x180]; unsigned offsetX, offsetY; InventoryArt *art; };
extern Book *DAT_145adb198;
extern NiPoint3 DAT_145adb1e0;
extern NiMatrix3 DAT_145adb1f0;
extern float DAT_143805574;
extern bool DAT_1459da13c;
extern unsigned DAT_1459da134,DAT_1459da138;
extern class UI3DSceneManager *DAT_145aa4730;
struct TextureManager { char state[0x1b0]; unsigned loads; };
extern TextureManager *DAT_1467220e8;
class NiUpdateData {
public:
    float time;
    void *camera;
    unsigned flags, renderObjects, fadeNodeDepth;
    NiUpdateData() : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};
class BSFixedString { const char *name; };
class SimpleAnimationGraphManagerHolder { char graphState[0x18]; };
struct Rect { float left,top,right,bottom; };
extern float DAT_1436f1054,DAT_1436f1070,DAT_1436f1074,DAT_1436f1078;
extern float DAT_143805650,DAT_143805668,DAT_143805680,DAT_143805698,DAT_1438056b0,DAT_1438056c8,DAT_1438056e0,DAT_143805728;
extern void FUN_141ba55b0(bool aAllowDegrade);
extern int FUN_141c8e0c0(char const * apNameText, void * arResult, void * arArgs);
extern class NiObject * FUN_141b94b00(NiObject *self);
extern bool FUN_1408218e0(SimpleAnimationGraphManagerHolder *self, class NiAVObject & ar3DForInfo, int aePriority);
extern void FUN_1400531b0(class NiAVObject * ap3D, class BGSMaterialSwap const * apSwap, float afBaseColorRemappingIndex, float afColorRemappingIndexOverride, void * apRequestOnlyTask);
extern void FUN_141ba3be0(NiAVObject *self, class NiUpdateData & arData);
extern void FUN_1412b6710(UI3DSceneManager *self, class NiAVObject * apNewChild, int aeLightScheme);
extern void * FUN_140ae59b0(class BSFixedString const & astrName, int aeDepth, float aFOV, bool aAlwaysRenderWhenEnabled);
extern void FUN_140ae5bc0(void *self, bool aUnhideGeometries);
extern void FUN_140ae5eb0(void *self, int aeMode);
extern void FUN_140ae5ec0(void *self, class NiAVObject * apRoot3D);
extern void FUN_140ae63d0(void *self, int aeSize);
extern void FUN_140ae6420(void *self, int aeMode, char const * apScreenGeomName, char const * apScreenMaterialName);
extern void FUN_140ae6470(void *self, int aeEffect);
extern bool FUN_1420b1d20(void *self, void * pdata, void * presult, char const * name, void * pargs, unsigned __int64 nargs, bool isdobj);
extern void FUN_140ae5f80(void *self, NiPoint3 aTranslation, NiColor aDiffuse, float aRadius, float afDimmerVal);
extern void FUN_1420b9c80(void *self, void * val, void * pobj);
struct GFxValue {
    void *iface;
    unsigned type;
    union { double number; void *object; };
    void *aux;
    GFxValue(double n) : iface(0),type(5),number(n) {}
    bool Invoke(const char *method, GFxValue *values, unsigned count) const { return FUN_1420b1d20(iface,object,0,method,values,count,(type & 0x8f)==10); }
    bool IsManaged(unsigned bit) const { return ((type >> bit) & 1) != 0; }
    ~GFxValue() {
        if (IsManaged(6)) { FUN_1420b9c80(iface,this,object); iface=0; }
        type=0;
    }
};
struct Renderer { char settings[0x70]; unsigned enabledTargets; };
struct MenuTable { void *slots[18]; void (*SetRenderArea)(void *,Rect &); };
class BookMenu {
    MenuTable *vt;
    char baseMenu[0x18];
    GFxValue menuObj;
    void *movie;
    BSFixedString name;
    char gameMenu[0xe0-0x50];
    SimpleAnimationGraphManagerHolder graphHolder;
    char textureState[0x118-0xf8];
    NiPointer<NiAVObject> spBookModel;
    char bookState[0x10];
    unsigned uiOffsetX,uiOffsetY;
protected:
    void LoadBook();
};
// src: PC_PDB_2019 0x141259250
void BookMenu::LoadBook() {
    FUN_141ba55b0(false);
    ModelArgs dbArgs;
    NiPointer<NiAVObject> spdbBook;
    InventoryArt *art = DAT_145adb198 ? DAT_145adb198->art : 0;
    if (art)
        FUN_141c8e0c0(art->model->GetPath(&art->model), &spdbBook, &dbArgs);
    else
        FUN_141c8e0c0("Note01/Note01.nif", &spdbBook, &dbArgs);
    spBookModel.Set(static_cast<NiAVObject *>(FUN_141b94b00(spdbBook.p)));
    if (spBookModel.p && DAT_145adb198) {
        FUN_1408218e0(&graphHolder,*spBookModel.p,0);
        InventoryArt *currentArt = DAT_145adb198->art;
        if (currentArt) FUN_1400531b0(spBookModel.p,currentArt->swap,FLT_MAX,FLT_MAX,0);
    }
    spBookModel.p->translation = DAT_145adb1e0;
    spBookModel.p->scale = DAT_143805574 < 0.0f ? -DAT_143805574 : DAT_143805574;
    spBookModel.p->rotation = DAT_145adb1f0;
    NiUpdateData update;
    FUN_141ba3be0(spBookModel.p, update);
    FUN_1412b6710(DAT_145aa4730,spBookModel.p,3);
    Renderer *render = static_cast<Renderer *>(FUN_140ae59b0(name,2,0.0f,false));
    if (render && spBookModel.p) {
        FUN_140ae5bc0(render,false);
        FUN_140ae5eb0(render,0);
        FUN_140ae5ec0(render,spBookModel.p);
        FUN_140ae63d0(render,2);
        FUN_140ae6420(render,2,"Base Page1",0);
        FUN_140ae6470(render,0);
        render->enabledTargets=1;
        Rect renderArea = {DAT_1436f1054,DAT_1436f1070,DAT_1436f1074,DAT_1436f1078};
        if (!DAT_1459da13c && DAT_145adb198) {
            DAT_1459da134=DAT_145adb198->offsetX;
            DAT_1459da138=DAT_145adb198->offsetY;
        }
        uiOffsetX=DAT_1459da134;
        uiOffsetY=DAT_1459da138;
        GFxValue args[2] = {double(uiOffsetX),double(uiOffsetY)};
        menuObj.Invoke("SetTextOffset",args,2);
        vt->SetRenderArea(this,renderArea);
        NiPoint3 location(DAT_143805650,DAT_143805668,DAT_143805680);
        NiColor diffuse(DAT_143805698,DAT_1438056b0,DAT_1438056c8);
        FUN_140ae5f80(render,location,diffuse,DAT_1438056e0,DAT_143805728);
    }
    ++DAT_1467220e8->loads;
    FUN_141ba55b0(true);
}
}   // namespace f4m_141259250

// @f4 0x141259ec0
namespace f4m_141259ec0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add();
};

// src: PC_PDB_2019
class BSScaleformExternalTexture {
public:
    // src: PC_PDB_2019
    BSScaleformExternalTexture();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// src: PC_PDB_2019 0x141259ec0
template <>
uint32_t BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator>::Add()
{
    ArrayAllocatorFunctor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSScaleformExternalTexture));
    functor.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSScaleformExternalTexture*>(data) + index) BSScaleformExternalTexture();
    }
    return index;
}
}   // namespace f4m_141259ec0
