#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Actor.h"

#include "BSTSingletonImplicit.h"
class NiAVObject : public NiRefObject
{
};

template <class T> class NiPointer
{
  public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

struct ModelEntry
{
    unsigned char pad_0000[0xc];
    volatile unsigned uFlags; // The model handle is read again after this state check.
    unsigned char pad_0010[0x10];
    NiAVObject* pModel;
    bool IsReady() const
    {
        unsigned uState = uFlags & 0x70000000;
        return uState == 0x30000000 || uState == 0x40000000;
    }
};
struct ModelHandle
{
    ModelEntry* pEntry;
    ModelHandle* pNext;
};
struct LOADED_REF_DATA
{
    ModelHandle* pHead;
};

struct RACE_DATA
{
    unsigned char pad_0000[0x20];
    unsigned uiFlags;
    unsigned char pad_0024[0x34];
    unsigned uiFlags2;
};
class TESRace
{
  public:
    unsigned char pad_0000[0x180];
    RACE_DATA Data;
    bool GetFlag(unsigned auiBit) const { return ((Data.uiFlags >> auiBit) & 1) != 0; }
    bool GetFlag2(unsigned auiBit) const { return ((Data.uiFlags2 >> auiBit) & 1) != 0; }
};

class bhkWorld;
class TESObjectCELL
{
  public:
    bhkWorld* GetbhkWorld() const;
};

struct hkQuat
{
    float x, y, z, w;
};
struct __declspec(align(16)) hkVec4
{
    float v[4];
};
class bhkCharacterControllerCinfo
{
  public:
    virtual ~bhkCharacterControllerCinfo();
    virtual void SetPosition(const hkVec4& arPosition);
    virtual void SetRotation(const hkQuat& arRotation);
    void Init();

    NiAVObject* pObject;
    unsigned char pad_0010[0x8];
    bhkWorld* pWorld;
    float fAcrobatics;
    unsigned char pad_0024[0x20];
    float fScale;
    unsigned char pad_0048[0x4];
    unsigned iPriority;
    unsigned char pad_0050[0x14];
    // The flag updates touch individual bits of uiFlags.
    unsigned bit0 : 1;
    unsigned pad_bits : 24;
    unsigned bit25 : 1;
    unsigned bit26 : 1;
    unsigned char pad_0068[0x2c];
    bool bKeepScaledCharacterStep;
    bool bAllowCustomControllerShapes;
    unsigned char pad_0096;
    bool bCalculateRotationCenter;
    unsigned char bImmobile; // The mask result is stored directly before the test.
    unsigned char ScaleCustomShape;
};

#include "NiMatrix3.h"
class NiQuaternion
{
  public:
    float m_fW, m_fX, m_fY, m_fZ;
    void FromRotation(const NiMatrix3& arRot);
};

class BGSKeyword;
class BGSDefaultObjectManager
{
  public:
    unsigned char pad_0000[0x670];
    BGSKeyword* pKeyword;
};

// The keyword query uses the second virtual slot with a null context.
struct KeywordView
{
    virtual void slot0();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, void* apContext) const;
};

#define SLOTS8(n) virtual void Slot##n##a(); virtual void Slot##n##b(); virtual void Slot##n##c(); virtual void Slot##n##d(); virtual void Slot##n##e(); virtual void Slot##n##f(); virtual void Slot##n##g(); virtual void Slot##n##h();
// The actor calls use primary slots 126 and 233.
struct ActorVirtualView : public Actor
{
    SLOTS8(74) SLOTS8(82) SLOTS8(90) SLOTS8(98) SLOTS8(106) SLOTS8(114)
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual bool IsChild() const;
    SLOTS8(127)
    SLOTS8(135) SLOTS8(143) SLOTS8(151) SLOTS8(159) SLOTS8(167) SLOTS8(175) SLOTS8(183) SLOTS8(191)
    SLOTS8(199) SLOTS8(207) SLOTS8(215) SLOTS8(223)
    virtual void Slot231();
    virtual void Slot232();
    virtual float GetAcrobatics() const;
    // The actor flag test reads the four bytes as one word.
    bool GetFlag(unsigned auiBit) const
    {
        return ((reinterpret_cast<const unsigned&>(m_uFlags) >> auiBit) & 1) != 0;
    }
};

extern NiAVObject* FUN_140405e50(const TESObjectREFR* self);
extern float FUN_1403f8540(const TESObjectREFR* self);
extern NiPoint3& FUN_140d70650(const Actor* self, NiPoint3& arRotation);
extern Actor* DAT_1459d6fd0;
extern BGSKeyword* DAT_1459dae78;
extern const __m128 DAT_145ac67d0;
extern const float DAT_142c48d60;

// src: PC_PDB_2019 0x140dcb200
void FillCharacterControllerCInfo(const Actor& arActorC, bhkCharacterControllerCinfo& arInfo,
                                  bool abAllowCustomShapes)
{
    const Actor* self = &arActorC;
    TESRace* race = self->pRace;
    NiAVObject* oldModel = FUN_140405e50(self);
    NiPointer<NiAVObject> sp3D(oldModel);
    LOADED_REF_DATA* loaded = self->pLoadedData;
    if (loaded && loaded->pHead && loaded->pHead->pEntry && loaded->pHead->pEntry->IsReady())
    {
        NiAVObject* newModel = loaded->pHead->pEntry->pModel;
        if (oldModel != newModel)
        {
            if (newModel)
                newModel->IncRefCount();
            sp3D.m_pObject = newModel;
            if (oldModel)
                oldModel->DecRefCount();
        }
    }
    arInfo.pObject = sp3D;
    hkVec4 position;
    _mm_store_ps(position.v, _mm_mul_ps(DAT_145ac67d0, _mm_load_ps(&self->data.Location.x)));
    arInfo.SetPosition(position);
    const ActorVirtualView* view = static_cast<const ActorVirtualView*>(self);
    arInfo.fAcrobatics = view->GetAcrobatics();
    unsigned type;
    if (self == DAT_1459d6fd0)
        type = 2;
    else if (view->GetFlag(26))
        type = 1;
    else if (race && race->GetFlag2(21))
        type = 0;
    else
        type = 3;
    arInfo.iPriority = type;
    const KeywordView* keywords =
        reinterpret_cast<const KeywordView*>(static_cast<const IKeywordFormBase*>(self));
    BGSDefaultObjectManager& defaults = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
    bool hasKeyword = keywords->HasKeyword(defaults.pKeyword, 0);
    float scale;
    if (hasKeyword && !view->IsChild())
        scale = DAT_142c48d60;
    else
        scale = FUN_1403f8540(self);
    arInfo.fScale = scale;
    bool keepScaledStep = hasKeyword && view->IsChild();
    arInfo.bKeepScaledCharacterStep = keepScaledStep;
    arInfo.ScaleCustomShape = keywords->HasKeyword(DAT_1459dae78, 0);
    if (race)
    {
        if (race->GetFlag(3))
            arInfo.bit25 = 1;
        else
            arInfo.bit25 = 0;
        if (race->GetFlag(4))
            arInfo.bit26 = 1;
        else
            arInfo.bit26 = 0;
        arInfo.bCalculateRotationCenter = !((race->Data.uiFlags2 >> 14) & 1);
        if (race->GetFlag2(20))
            arInfo.bit0 = 1;
        else
            arInfo.bit0 = 0;
    }
    arInfo.bAllowCustomControllerShapes = abAllowCustomShapes;
    unsigned char bRotates = self->pRace ? ((self->pRace->Data.uiFlags >> 9) & 1) : 0;
    arInfo.bImmobile = bRotates;
    if (bRotates)
    {
        NiPoint3 actorRotation;
        NiPoint3& rotation = FUN_140d70650(self, actorRotation);
        NiMatrix3 orientationMatrix;
        orientationMatrix.FromEulerAnglesZXY(rotation.z, rotation.x, rotation.y);
        NiQuaternion orientation;
        orientation.FromRotation(orientationMatrix);
        hkQuat hkRotation;
        hkRotation.x = orientation.m_fX;
        hkRotation.y = orientation.m_fY;
        hkRotation.z = orientation.m_fZ;
        hkRotation.w = orientation.m_fW;
        arInfo.SetRotation(hkRotation);
    }
    bhkWorld* world = 0;
    if (self->pParentCell)
        world = self->pParentCell->GetbhkWorld();
    arInfo.pWorld = world;
    arInfo.Init();
}

