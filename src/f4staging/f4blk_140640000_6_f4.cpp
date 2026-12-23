// src/f4staging/f4blk_140640000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <stdlib.h>
#include <new>
#include "NiPoint3.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140646520
namespace f4m_140646520 {
class BSFixedString {
    const char* data;
public:
    BSFixedString(const char*);
    BSFixedString& operator=(const BSFixedString&);
};
class NiTexture : public NiRefObject {};
template<class T>
class NiPointer {
    T* object;
public:
    operator T*() const { return object; }
    NiPointer& operator=(T* next) {
        if (next != object) {
            if (next) next->IncRefCount();
            T* old = object;
            object = next;
            if (old) old->DecRefCount();
        }
        return *this;
    }
};
class BSSkyShaderProperty {
public:
    NiPointer<NiTexture>& CloudTexture() { return *reinterpret_cast<NiPointer<NiTexture>*>(reinterpret_cast<char*>(this) + 0x80); }
    BSFixedString& TextureName() { return *reinterpret_cast<BSFixedString*>(reinterpret_cast<char*>(this) + 0x98); }
};
class BSGeometry {
public:
    BSSkyShaderProperty* SkyProperty() const { return *reinterpret_cast<BSSkyShaderProperty* const*>(reinterpret_cast<const char*>(this) + 0x138); }
};
class SkyObject {
protected:
    virtual ~SkyObject();
    class NiNode* root;
};
struct NiColor { float r, g, b; };
class Clouds : public SkyObject {
    NiPointer<BSGeometry> spClouds[32];
    class TextureEntry* hTransTexture[32];
    NiPointer<NiTexture> spTransTexture[32];
    NiColor pColors[32];
    float fAlpha[32];
    unsigned short usNumLayers;
    bool bForceUpdate;
public:
    void RemoveTextures();
};

extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
void DAT_142b57d10();

// src: PC_PDB_2019 0x140646520
void Clouds::RemoveTextures()
{
    for (int layer = 0; layer < usNumLayers; ++layer) {
        BSGeometry* geometry = spClouds[layer];
        if (!geometry)
            continue;
        BSSkyShaderProperty* property = geometry->SkyProperty();
        property->CloudTexture() = nullptr;
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString("");
            atexit(DAT_142b57d10);
        }
        property->TextureName() = DAT_1458d4170;
    }
}
}   // namespace f4m_140646520

// @f4 0x140646710
namespace f4m_140646710 {
class NiTexture : public NiRefObject {};
class NiNode;
class NiCollisionObject;
class BSFadeNode;
class BSEffectShaderData;
class BSShaderMaterial;
class BSGeometry;

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        T* p = m_pObject;
        if (p) p->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& arPointer) {
        T* pold = m_pObject;
        if (pold != arPointer.m_pObject) {
            if (arPointer.m_pObject) arPointer.m_pObject->IncRefCount();
            m_pObject = arPointer.m_pObject;
            if (pold) pold->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* apObject) {
        T* pold = m_pObject;
        if (pold != apObject) {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pold) pold->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;
    unsigned int QLength() const;

    BSStringPool::Entry* pData;
};

class FixedLengthMemoryManagementPol;

template <class T, unsigned int N, class Pol>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMax(0) {}
    bool Set(const char* apString, unsigned __int64 auiLength);
    BSStringT& operator+=(const char* apString);
    const char* QString() const { return pString ? pString : ""; }

    T cBuffer[N];
    T* pString;
    unsigned short sLen;
    unsigned short sMax;
};

class BSShaderManager {
public:
    static void GetTexture(const char* apName, bool abLoadNow, NiPointer<NiTexture>& arspTexture, bool abNormalMap,
                           bool abCubeMap, bool abErrorIfMissing);
};

struct NiColor {
    float r;
    float g;
    float b;
};

struct NiColorA {
    float r;
    float g;
    float b;
    float a;
};

struct NiMatrix3 {
    float m_pEntry[3][4];
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiObject : public NiRefObject {};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    void* m_spControllers;
    void* m_pExtra;
};

class NiProperty : public NiObjectNET {};

class NiShadeProperty : public NiProperty {};

class BSNonReentrantSpinLock {
public:
    uint32_t uiLock;
};

class BSShaderProperty : public NiShadeProperty {
public:
    float fAlpha;
    int iLastRenderPassState;
    uint64_t ulFlags;
    void* kRenderPassList;
    void* kDebugRenderPassList;
    BSFadeNode* pFadeNode;
    BSEffectShaderData* pEffectData;
    BSShaderMaterial* pMaterial;
    uint32_t uiLastAccumTime;
    float fLODFade;
    BSNonReentrantSpinLock ClearRenderPassesLock;
    uint32_t uiAlign;
};

class BSSkyShaderProperty : public BSShaderProperty {
public:
    NiColorA VertexColor;
    NiPointer<NiTexture> spTexture[3];
    BSFixedString TextureFilename;
    float fBlendValue;
    uint16_t usCloudLayer;
    bool bFadeSecondTexture;
    int SkyObjectType;
};

class NiAVObject : public NiObjectNET {
public:
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual void SetAppCulled(bool abAppCulled);

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

class BSGeometry : public NiAVObject {
public:
    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
};

class TESTexture {
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual const char* GetDefaultPath() const;

    BSFixedString strTextureName;
};

class TESTexture1024 : public TESTexture {};

class TESWeather : public TESForm {
public:
    int32_t eContext;
    TESTexture1024 cloudTexture[32];
    uint8_t ucCloudLayerSpeedY[32];
    uint8_t ucCloudLayerSpeedX[32];
    uint32_t uiCloudColorData[32][8];
    float fCloudAlpha[32][8];
    uint32_t uiCloudLayerDisabledBits;
};

extern NiTexture* DAT_146541fa8;

class SkyObject {
public:
    virtual ~SkyObject();
    NiPointer<NiNode> spRoot;
};

class Clouds : public SkyObject {
public:
    void SetBaseTexturesFromWeather(const TESWeather& arWeather);

    NiPointer<BSGeometry> spClouds[32];
    void* hTransTexture[32];
    NiPointer<NiTexture> spTransTexture[32];
    NiColor pColors[32];
    float fAlpha[32];
    uint16_t usNumLayers;
    bool bForceUpdate;
};

// src: PC_PDB_2019 0x140646710
void Clouds::SetBaseTexturesFromWeather(const TESWeather& arWeather) {
    for (int i = 0; i < usNumLayers; ++i) {
        BSSkyShaderProperty* pproperty = static_cast<BSSkyShaderProperty*>(spClouds[i].m_pObject->spProperties[1].m_pObject);
        if (!(arWeather.uiCloudLayerDisabledBits & (1 << i))) {
            BSStringT<char, 260, FixedLengthMemoryManagementPol> strfilename;
            const TESTexture* ptexture = &arWeather.cloudTexture[i];
            if (ptexture && ptexture->strTextureName.QLength()) {
                strfilename.Set(ptexture->GetDefaultPath(), 0);
                strfilename += ptexture->strTextureName.QString();
                NiPointer<NiTexture> spTex;
                BSShaderManager::GetTexture(strfilename.QString(), true, spTex, false, true, false);
                if (spTex) {
                    pproperty->spTexture[0] = spTex.m_pObject;
                    pproperty->TextureFilename = BSFixedString(strfilename.QString());
                    pproperty->fBlendValue = 0.0f;
                }
            }
            spClouds[i].m_pObject->SetAppCulled(false);
        } else {
            pproperty->spTexture[0] = DAT_146541fa8;
            spClouds[i].m_pObject->SetAppCulled(true);
        }
    }
}
}   // namespace f4m_140646710
