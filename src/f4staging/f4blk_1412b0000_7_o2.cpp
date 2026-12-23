// src/f4staging/f4blk_1412b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "Setting.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1412b7070
namespace f4m_1412b7070 {
// src: Gamebryo NiFrustum (PC_PDB_2019 constructor NiFrustum::NiFrustum 0x141bae200)
class NiFrustum
{
public:
    NiFrustum(bool bOrtho = false);

    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

// src: Gamebryo NiCamera (only the members used here; SetViewFrustum 0x141bac520)
class NiCamera
{
public:
    void SetViewFrustum(const NiFrustum& kFrustum);
    void SetMaxFarNearRatio(float fMaxFarNearRatio) { m_fMaxFarNearRatio = fMaxFarNearRatio; }

    unsigned char pad00[0x180];
    float m_fMaxFarNearRatio;   // 0x180
};

template <class T> class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (UI3DSceneManager, 288 bytes; only the members used here)
class UI3DSceneManager
{
public:
    void SetCameraFrustumForPipboy();

    unsigned char pad00[0x18];
    NiPointer<NiCamera> spUICamera;   // 0x18
};

extern SettingT<INISettingCollection> fUICameraNearDistance;
extern SettingT<INISettingCollection> fUICameraFarDistance;
extern SettingT<INISettingCollection> fDefaultFOV;
extern SettingT<INIPrefSettingCollection> uPipboyTargetHeight;
extern SettingT<INIPrefSettingCollection> DAT_1438ca500;   // src: reasoned name uPipboyTargetWidth (not in the map)
extern float DAT_143809f40;   // src: reasoned (the scale the game applies to the FOV setting; meaning unknown)

// src: PC_PDB_2019 0x1412b7070
void UI3DSceneManager::SetCameraFrustumForPipboy()
{
    if (spUICamera)
    {
        NiFrustum fr(false);
        fr.m_fFar = fUICameraFarDistance.uValue.f;   // Q14: far read before near (the game loads the far distance first)
        fr.m_fNear = fUICameraNearDistance.uValue.f;
        spUICamera->SetMaxFarNearRatio(fr.m_fFar / fr.m_fNear);
        const float fAspect = (float)uPipboyTargetHeight.uValue.u / (float)DAT_1438ca500.uValue.u;
        const float fTan = tanf(fDefaultFOV.uValue.f * DAT_143809f40 * 0.15f);
        fr.m_bOrtho = false;
        fr.m_fLeft = -(fTan * 0.75f);
        fr.m_fRight = fTan * 0.75f;
        fr.m_fBottom = -(fTan * fAspect * 0.75f);
        fr.m_fTop = fTan * fAspect * 0.75f;
        spUICamera->SetViewFrustum(fr);
    }
}
}   // namespace f4m_1412b7070

// @f4 0x1412b7220
namespace f4m_1412b7220 {
struct SceneCamera;
struct WorldPosition;
struct WorldDirection;

struct ScreenPoint
{
    float x;
    float y;
};

struct CameraView
{
    void* dispatch;
    void* owner;
    void* viewport;
    SceneCamera* camera;
};

extern uint32_t DAT_146541f68;
extern uint32_t DAT_146541f6c;

bool FUN_141bacba0(SceneCamera* camera, int32_t x, int32_t y, WorldDirection* direction,
                   WorldPosition* origin, float viewportWidth, float viewportHeight);

bool FUN_1412b7220(CameraView* view, WorldPosition* origin, WorldDirection* direction, const ScreenPoint& point)
{
    return FUN_141bacba0(view->camera, static_cast<int32_t>(point.x), static_cast<int32_t>(point.y),
                         direction, origin, static_cast<float>(DAT_146541f68), static_cast<float>(DAT_146541f6c));
}
}   // namespace f4m_1412b7220

// @f4 0x1412b7280
namespace f4m_1412b7280 {
// The smoothing constant.  src: data in the executable
extern "C" float DAT_142c89518;

// Runs the interpolation with the two records and the constant.  src: traced callee
extern "C" void FUN_141badab0(void* pTarget, void* pSource, void* pRecord,
                              void* pField4, void* pField8, float fConstant);

// The three-word record.  src: reasoned name
struct Record {
    uint32_t m_uField0;   // +0x00
    uint32_t m_uField4;   // +0x04
    uint32_t m_uField8;   // +0x08
};

// The owner holding the target.  src: reasoned name
struct Owner {
    uint8_t m_pad00[0x18];
    void* m_pField18;   // +0x18
};

// Forwards the record to the interpolation routine.  src: reasoned name
void FUN_1412b7280(Owner* self, Record* pRecord, void* pSource)
{
    FUN_141badab0(self->m_pField18, pSource, pRecord,
                  (char*)pRecord + 4, (char*)pRecord + 8, DAT_142c89518);
}
}   // namespace f4m_1412b7280

// @f4 0x1412b72c0
namespace f4m_1412b72c0 {
struct PointerArray_1412b72c0
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    int Find(void* item) const
    {
        int index = -1;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i)
        {
            if (index != -1)
                break;
            if (data[i] == item)
                index = i;
        }
        return index;
    }
};

struct Owner_1412b72c0
{
    char pad000[0xa8];
    PointerArray_1412b72c0 items;   // 0xA8
};

void FUN_1412b7bf0(PointerArray_1412b72c0* array, void** item);

// Appends the item to the owner's list unless it is null or already present.
void FUN_1412b72c0(Owner_1412b72c0* owner, void** item)
{
    if (*item)
    {
        PointerArray_1412b72c0* items = &owner->items;
        if (items->Find(*item) == -1)
            FUN_1412b7bf0(items, item);
    }
}
}   // namespace f4m_1412b72c0

// @f4 0x1412b73c0
namespace f4m_1412b73c0 {
// Runs the sub-object's update.  src: reasoned name
extern "C" void FUN_1412b7560(void* aSub);

// Runs the shared update.  src: reasoned name
extern "C" void FUN_1428101e0(void* a28, void* a8);

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x08];
    void* m_p8;           // 0x08
    char pad010[0x18];
    void* m_p28;          // 0x28
    char pad030[0x40];
    void** m_p70;         // 0x70
    char pad078[0x10];
    unsigned int m_u88;   // 0x88
};

// Updates the active sub-object and runs the shared update.
// src: reasoned name
void FUN_1412b73c0(Self* self)
{
    unsigned int n = self->m_u88;
    if (n != 0)
    {
        void* sub = self->m_p70[n];
        if (sub != NULL)
            FUN_1412b7560(sub);
    }

    FUN_1428101e0(self->m_p28, self->m_p8);
}
}   // namespace f4m_1412b73c0

// @f4 0x1412b7400
namespace f4m_1412b7400 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct MemoryContextGuard
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

extern "C" {
bool FUN_141b10ff0(void* alloc, uint32_t newCap, uint32_t elemSize);
bool FUN_141b11070(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t growBy, uint32_t minCap, uint32_t elemSize);
}

class MenuLight;

class MenuLightArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Resize(uint32_t newSize)
    {
        if (size != newSize && capacity < newSize)
        {
            bool ok;
            if (capacity == 0)
            {
                ok = FUN_141b10ff0(this, newSize, sizeof(MenuLight*));
            }
            else
            {
                ok = FUN_141b11070(this, newSize, size, 0, 0, sizeof(MenuLight*));
            }
            if (!ok)
            {
                return;
            }
        }
        size = newSize;
    }

    MenuLight*& operator[](uint32_t idx)
    {
        return static_cast<MenuLight**>(data)[idx];
    }
};

class UI3DSceneManager
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t pSchemeParentNodesA[8];
    MenuLightArray LightingSchemes;

protected:
    void InitLightingSchemes();
};

// src: PC_PDB_2019 0x1412b7400
void UI3DSceneManager::InitLightingSchemes()
{
    MemoryContextGuard guard;
    guard.Enter(0x42);

    LightingSchemes.Resize(8);
    for (uint32_t i = 0; i < 8; ++i)
    {
        LightingSchemes[i] = 0;
    }

    guard.Leave();
}
}   // namespace f4m_1412b7400

// @f4 0x1412b7560
namespace f4m_1412b7560 {
struct Handle_1412b7560
{
    virtual void unk00();
    virtual void unk08();

    long refCount;                  
    uint32_t unk0c;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
    uint64_t unk40;                 
    uint64_t unk48;                 
    uint64_t unk50;                 
    uint64_t unk58;                 
    uint64_t unk60;                 
    uint64_t unk68;                 
    uint64_t unk70;                 
    uint64_t unk78;                 
    uint64_t unk80;                 
    uint64_t unk88;                 
    uint64_t unk90;                 
    uint64_t unk98;                 
    uint64_t unka0;                 
    uint64_t unka8;                 
    uint64_t unkb0;                 
    void* unkb8;                    
};

struct Manager_1412b7560
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8(void* arg);
};

struct Object_1412b7560
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    Handle_1412b7560* unk20;         
    Object_1412b7560* unk28;         
    Manager_1412b7560* unk30;        
    uint8_t unk38;                   
};

struct Global_1412b7560
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    Manager_1412b7560* unk28;        
};

extern Global_1412b7560* DAT_145aa4730;

void FUN_14280fe80(Manager_1412b7560* manager, Handle_1412b7560** handle);

void FUN_1412b7560(Object_1412b7560* object)
{
    if (object->unk28)
        FUN_1412b7560(object->unk28);

    if (object->unk20)
    {
        Global_1412b7560* global = DAT_145aa4730;
        FUN_14280fe80(global->unk28, &object->unk20);

        Manager_1412b7560* manager;
        if (object->unk38 && object->unk30)
            manager = object->unk30;
        else
            manager = DAT_145aa4730->unk28;

        manager->unk1e8(object->unk20->unkb8);

        (&object->unk30)[0] = 0;

        Handle_1412b7560* handle = object->unk20;
        if (handle)
        {
            object->unk20 = 0;
            long count0 = _InterlockedDecrement(&handle->refCount);
            if (count0 == 0)
                handle->unk08();
        }

        object->unk38 = 0;
    }
}
}   // namespace f4m_1412b7560

// @f4 0x1412b7610
namespace f4m_1412b7610 {
// src: PC_PDB_2019 0x1412b7610

template <class T> struct NiPointer
{
    T* pObject;
};

struct NiColor
{
    float r, g, b;
};

class NiAVObject;
class NiNode;
class NiLight;

// NiAVObject's interface as the image lays out its vtable: the 58 slots a node inherits.
class NiAVObject
{
public:
    virtual void Destroy();                              // 0
    virtual void DeleteThis();                           // 1
    virtual const void* GetRTTI() const;                 // 2
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual int ReturnZero11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual int ReturnZero21();
    virtual void Unused22();
    virtual int ReturnZero23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void LoadBinary();                           // 27
    virtual void LinkObject();                           // 28
    virtual bool RegisterStreamables();                  // 29
    virtual void SaveBinary();                           // 30
    virtual bool IsEqual(NiAVObject* pObject);           // 31
    virtual void ProcessClone();                         // 32
    virtual void PostLinkObject();                       // 33
    virtual void Unused34();
    virtual const void* GetStreamableRTTI() const;       // 35
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void SetAppCulled(bool bCulled);             // 45
    virtual void Unused46();
    virtual void SetSelectiveUpdateFlags(bool& a, bool b, bool c);   // 47
    virtual void Unused48();
    virtual void UpdateSelectedDownwardPass();           // 49
    virtual void Unused50();
    virtual void Unused51();
    virtual void UpdateWorldData();                      // 52
    virtual void Unused53();
    virtual void UpdateTransforms();                     // 54
    virtual void Unused55();
    virtual void Unused56();
    virtual void OnVisible();                            // 57
};

// The node interface proper: the children operations follow NiAVObject's slots.
class NiNode : public NiAVObject
{
public:
    virtual void AttachChild(NiAVObject* pkChild, bool bUseFirstFreeIndex);      // 58
    virtual void Unused59();
    virtual void DetachChild(NiAVObject* pkChild);                                // 60
    virtual void DetachChild(NiAVObject* pkChild, NiPointer<NiAVObject>& spObject);   // 61
    virtual void DetachChildAt(unsigned int uiIndex, NiPointer<NiAVObject>& spObject);  // 62
    virtual void Unused63();
    virtual void SetAt(unsigned int uiIndex, NiAVObject* pkChild, NiPointer<NiAVObject>& spObject);  // 64
    virtual void Unused65();
    virtual void Unused66();

    uint8_t pad0[0x120];
    void* m_kChildren;        // 0x120
    uint8_t pad128[0x14];
    float fMeshLODFadeAmount; // 0x13c
};

class NiLight : public NiAVObject
{
};

class ShadowSceneNode : public NiNode
{
};

class NiCamera;
class BSShaderAccumulator;

struct UI3DSceneManager
{
    void* pUnused0;                                   // 0x00
    void* p3dInterfaceCullingProcess;                 // 0x08
    NiPointer<BSShaderAccumulator> sp3dInterfaceAccum;  // 0x10
    NiPointer<NiCamera> spUICamera;                   // 0x18
    BSSpinLock ScenegraphLock;                        // 0x20
    ShadowSceneNode* pShadowNode;                     // 0x28
};

extern UI3DSceneManager* DAT_145aa4730;

struct BSLight
{
    void* pVtable;                    // 0x00
    volatile long uiRefCount;         // 0x08
    uint32_t uiPad0c;                 // 0x0c
    float fLODDimmer;                 // 0x10
    float fLuminance;                 // 0x14
    uint32_t usFrustumCull;           // 0x18
    uint32_t uiPad1c;                 // 0x1c
    float kGoboProjection[16];        // 0x20
    float kShapeRotation[9];          // 0x60
    uint32_t uiPad84[3];              // 0x84
    float bPointPosition[3];          // 0x90
    uint32_t uiPad9c;                 // 0x9c
    float fCenterAndHalfExtents[6];   // 0xa0
    NiPointer<NiLight> spLight;       // 0xb8
};

class MenuLight
{
public:
    NiColor Color;             // 0x00
    NiPoint3 Location;         // 0x0c
    float fRadius;             // 0x18
    float fDimmerValue;        // 0x1c
    NiPointer<BSLight> spLight;   // 0x20
    MenuLight* pNext;          // 0x28
    NiNode* pNode;             // 0x30
    bool bAttachedToNode;      // 0x38

    void AttachLightsToNode(NiNode* apNode);
};

void MenuLight::AttachLightsToNode(NiNode* apNode)
{
    if (pNext)
        pNext->AttachLightsToNode(apNode);

    if (spLight.pObject && apNode)
    {
        NiNode* pParent;
        if (bAttachedToNode && pNode)
            pParent = pNode;
        else
            pParent = DAT_145aa4730->pShadowNode;

        pParent->DetachChild(spLight.pObject->spLight.pObject);
        apNode->AttachChild(spLight.pObject->spLight.pObject, true);
        pNode = apNode;
        bAttachedToNode = true;
    }
}
}   // namespace f4m_1412b7610

// @f4 0x1412b76a0
namespace f4m_1412b76a0 {
// src: PC_PDB_2019 0x1412b76a0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
void FUN_1412b76a0(uint8_t*);
void FUN_141b0f2e0(uint8_t*, uint8_t*, bool);
void FUN_141b0f450(uint8_t*, uint8_t*);

void FUN_1412b76a0(uint8_t* self)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    if ((*(uint64_t*)(self + 0x28) != (uint64_t)0)) {
        FUN_1412b76a0((uint8_t*)*(uint64_t*)(self + 0x28));
    }
    t0 = *(uint64_t*)(self + 0x28);
    if ((t0 != (uint64_t)0)) {
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x20);
        if ((t1 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
            }
        }
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)t0, false);
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    *(uint64_t*)(self + 0x28) = (uint64_t)0;
}
}   // namespace f4m_1412b76a0

// @f4 0x1412b7720
namespace f4m_1412b7720 {
struct Owner
{
    uint8_t unknown000[0x28];
    void* child;
};

void FUN_1412b7720(Owner* object, void* child)
{
    void* previous = object->child;
    if (previous)
        FUN_1412b7720((Owner*)previous, child);
    object->child = child;
}
}   // namespace f4m_1412b7720

// @f4 0x1412b77d0
namespace f4m_1412b77d0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1412b77d0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1412b77d0

// @f4 0x1412b7820
namespace f4m_1412b7820 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_1412b7820(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1412b7820

// @f4 0x1412b7870
namespace f4m_1412b7870 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1412b7870: construct the array allocator and base, then return it.
void* FUN_1412b7870(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1412b7870

// @f4 0x1412b7890
namespace f4m_1412b7890 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1412b7890: construct the array allocator and base, then return it.
void* FUN_1412b7890(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1412b7890

// @f4 0x1412b78b0
namespace f4m_1412b78b0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1412b78b0: construct the array allocator and base, then return it.
void* FUN_1412b78b0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1412b78b0

// @f4 0x1412b7940
namespace f4m_1412b7940 {
struct MenuLight;  // MenuLight
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<MenuLight*, BSTArrayHeapAllocator>
struct MenuLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1412b7940();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void MenuLightPtrArray::FUN_1412b7940()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1412b7940

// @f4 0x1412b7980
namespace f4m_1412b7980 {
struct RefBase_1412b7980 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1412b7980 { RefBase_1412b7980* obj; };

struct ScrapArr_1412b7980 {
    Elem_1412b7980* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_1412b7980();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1412b7980::FUN_1412b7980() {
    Elem_1412b7980* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_1412b7980

// @f4 0x1412b79f0
namespace f4m_1412b79f0 {
struct INTERFACE_LIGHT_SCHEME;  // INTERFACE_LIGHT_SCHEME
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>
struct INTERFACE_LIGHT_SCHEMEArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1412b79f0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void INTERFACE_LIGHT_SCHEMEArray::FUN_1412b79f0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1412b79f0

// @f4 0x1412b7b10
namespace f4m_1412b7b10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1412b7b10(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1412b7b10

// @f4 0x1412b7b80
namespace f4m_1412b7b80 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x20];
	NiRefObject* p20;
};


Object* FUN_1412b7b80(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p20 = apThis->p20)
	{
		if (_InterlockedDecrement(&p20->m_uiRefCount) == 0)
			p20->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1412b7b80

// @f4 0x1412b7bf0
namespace f4m_1412b7bf0 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class ImageSpaceModifierInstance : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>
struct ImageSpaceModifierInstanceNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<ImageSpaceModifierInstance>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t ImageSpaceModifierInstanceNiPtrArray::Add(const NiPointer<ImageSpaceModifierInstance>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<ImageSpaceModifierInstance>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<ImageSpaceModifierInstance>*>(data)[index]) NiPointer<ImageSpaceModifierInstance>(item);
    }
    return index;
}
}   // namespace f4m_1412b7bf0

// @f4 0x1412b7c60
namespace f4m_1412b7c60 {
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t FUN_1412b7c60(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}
}   // namespace f4m_1412b7c60

// @f4 0x1412b7cc0
namespace f4m_1412b7cc0 {
struct NiPointerImageSpaceModifierInstance;  // NiPointer<ImageSpaceModifierInstance>

// BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>
struct NiPointerImageSpaceModifierInstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerImageSpaceModifierInstanceArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<ImageSpaceModifierInstance>) */);
}
}   // namespace f4m_1412b7cc0

// @f4 0x1412b7d00
namespace f4m_1412b7d00 {
struct INTERFACE_LIGHT_SCHEME;  // INTERFACE_LIGHT_SCHEME

// BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>
struct INTERFACE_LIGHT_SCHEMEArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t INTERFACE_LIGHT_SCHEMEArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(INTERFACE_LIGHT_SCHEME) */);
}
}   // namespace f4m_1412b7d00

// @f4 0x1412b7d40
namespace f4m_1412b7d40 {
struct MenuLight;  // MenuLight

// BSTArray<MenuLight*, BSTArrayHeapAllocator>
struct MenuLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void MenuLightPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1412b7d40

// @f4 0x1412b7d70
namespace f4m_1412b7d70 {
struct RefBase_1412b7d70 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1412b7d70 {
    RefBase_1412b7d70* obj;
};
struct Elem16_1412b7d70 {
    RefBase_1412b7d70* obj;
    uint64_t unk08;
};

struct ScrapArr_1412b7d70 {
    Elem8_1412b7d70* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_1412b7d70(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1412b7d70::FUN_1412b7d70(bool freeMem) {
    Elem8_1412b7d70* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_1412b7d70

// @f4 0x1412b7df0
namespace f4m_1412b7df0 {
struct INTERFACE_LIGHT_SCHEME;  // INTERFACE_LIGHT_SCHEME

// BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>
struct INTERFACE_LIGHT_SCHEMEArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void INTERFACE_LIGHT_SCHEMEArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1412b7df0

// @f4 0x1412b7e40
namespace f4m_1412b7e40 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1412b7e40(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1412b7e40

// @f4 0x1412b7ef0
namespace f4m_1412b7ef0 {
struct NiPointerImageSpaceModifierInstance;  // NiPointer<ImageSpaceModifierInstance>

// BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>
struct NiPointerImageSpaceModifierInstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerImageSpaceModifierInstanceArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<ImageSpaceModifierInstance>) */);
}
}   // namespace f4m_1412b7ef0

// @f4 0x1412b7f20
namespace f4m_1412b7f20 {
struct INTERFACE_LIGHT_SCHEME;  // INTERFACE_LIGHT_SCHEME

// BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>
struct INTERFACE_LIGHT_SCHEMEArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void INTERFACE_LIGHT_SCHEMEArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(INTERFACE_LIGHT_SCHEME) */);
}
}   // namespace f4m_1412b7f20

// @f4 0x1412b7fa0
namespace f4m_1412b7fa0 {
extern "C" long _InterlockedDecrement(long volatile* value);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class ImageSpaceModifierInstance : public NiRefObject {};
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x1412b7fa0
void BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>::Remove(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef NiPointer<ImageSpaceModifierInstance> Item;
    if (aiHowMany == size) {
        Item* item = static_cast<Item*>(data);
        if (item) {
            const unsigned total = size;
            for (unsigned i = 0; i < total; ++i)
                item[i].~Item();
            size = 0;
        }
    } else {
        Item* item = static_cast<Item*>(data) + aiIndex;
        if (aiHowMany) {
            size_t count = aiHowMany;
            do {
                item->~Item();
                ++item;
            } while (--count);
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(Item));
        size -= aiHowMany;
    }
}
}   // namespace f4m_1412b7fa0
