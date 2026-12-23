// src/f4staging/f4blk_140650000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include <string.h>
#include "BSTArray.h"

// @f4 0x140654220
namespace f4m_140654220 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // the thread's memory context

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPreviousContext; }

    uint32_t uiPreviousContext;
};

// src: Gamebryo NiPointer (the engine's intrusive smart pointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

extern const char DAT_142c4bb83[];   // the engine's shared empty string (a literal "" does not bind to it here)

// src: PC_PDB_2019 (DynamicMemoryManagementPol<T,N>: the heap policy of the engine's strings; Allocate is protected)
template <class T, int N>
class DynamicMemoryManagementPol
{
protected:
    unsigned __int64 Allocate(unsigned __int64 auiSize, T*& arpString);
};

// src: PC_PDB_2019 0x140043110
// @f4-second-body 0x140043110
template <class T, int N>
unsigned __int64 DynamicMemoryManagementPol<T, N>::Allocate(unsigned __int64 auiSize, T*& arpString)
{
    if (auiSize > static_cast<unsigned __int64>(N))
        auiSize = static_cast<unsigned __int64>(N);
    arpString = static_cast<T*>(MemoryManager::Instance().Allocate(auiSize, 0, false));
    return arpString ? auiSize : 0;
}

// src: PC_PDB_2019 (BSStringT<T,N,Policy>: text, length and capacity; 0xFFFF in the length means "count it")
template <class T, int N, template <class, int> class Policy>
class BSStringT : public Policy<T, N>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT()
    {
        if (pString)
            MemoryManager::Instance().Deallocate(pString, false);
    }

    bool Set(const T* apString, unsigned __int64 auiMaxLen = 0);
    BSStringT& operator+=(const T* apString);

    // src: PC_PDB_2019 (BSStringT::QLength: 0xFFFF means the text is longer and is counted)
    unsigned int QLength() const { return sLen == 0xFFFF ? static_cast<unsigned int>(strlen(pString)) : sLen; }

    // src: reasoned name (the empty text when no buffer is allocated)
    operator const T*() const { return pString ? pString : DAT_142c4bb83; }

    T* pString;                // 0x0
    unsigned short sLen;       // 0x8
    unsigned short sMaxLen;    // 0xA
};

// src: PC_PDB_2019 0x140044040 (the parameters apString and auiMaxLen)
// @f4-second-body 0x140044040
template <class T, int N, template <class, int> class Policy>
bool BSStringT<T, N, Policy>::Set(const T* apString, unsigned __int64 auiMaxLen)
{
    unsigned __int64 uiLength = apString ? strlen(apString) : 0;
    // Q14: the zero test first, as the kept copy lays the two blocks out (a ternary or the other order moves them)
    if (!auiMaxLen)
        auiMaxLen = uiLength + 1;
    else
        ++auiMaxLen;
    T* pOldString = pString;
    if (auiMaxLen > sMaxLen)
    {
        const unsigned __int64 uiAllocated = this->Allocate(auiMaxLen, pString);
        sMaxLen = static_cast<unsigned short>(uiAllocated <= 0xFFFF ? uiAllocated : 0xFFFF);
        if (sMaxLen < auiMaxLen)
            auiMaxLen = sMaxLen;
    }
    if (auiMaxLen <= uiLength)
        uiLength = auiMaxLen - 1;
    if (pString)
    {
        if (apString)
        {
            if (sMaxLen >= 1)
            {
                const unsigned __int64 uiDestSize = sMaxLen < uiLength ? sMaxLen : uiLength;
                if (apString + uiLength > pString && pString + uiDestSize > apString)
                    memmove_s(pString, uiDestSize, apString, uiLength);
                else
                    memcpy_s(pString, uiDestSize, apString, uiLength);
                pString[uiLength] = 0;
                sLen = static_cast<unsigned short>(uiLength <= 0xFFFF ? uiLength : 0xFFFF);
            }
            else
            {
                sLen = 0;
            }
        }
        else if (auiMaxLen)
        {
            *pString = 0;
            sLen = 0;
        }
        else
        {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }
        if (pOldString != pString && pOldString)
            MemoryManager::Instance().Deallocate(pOldString, false);
    }
    return uiLength != 0;
}

// src: PC_PDB_2019 0x14006e150
// @f4-second-body 0x14006e150
template <class T, int N, template <class, int> class Policy>
BSStringT<T, N, Policy>& BSStringT<T, N, Policy>::operator+=(const T* apString)
{
    if (apString)
    {
        unsigned __int64 uiCount = strlen(apString);
        unsigned __int64 uiNewLength = QLength() + uiCount;
        if (uiNewLength >= sMaxLen)
        {
            Set(pString, uiNewLength);
            const unsigned __int64 uiMax = static_cast<unsigned __int64>(sMaxLen) - 1;
            uiNewLength = uiNewLength < uiMax ? uiNewLength : uiMax;
            uiCount = uiNewLength - QLength();
        }
        if (pString)
        {
            // Q14: the length kept as QLength's 32-bit value and the free space widened before the subtraction (kept copy)
            const unsigned int uiLength = QLength();
            T* pDest = pString + uiLength;
            const unsigned __int64 uiSpace = static_cast<unsigned __int64>(sMaxLen) - uiLength;
            const unsigned __int64 uiDestSize = uiSpace < uiCount ? uiSpace : uiCount;
            // the kept copy's overlap test ends the destination at pString + uiDestSize, not pDest + uiDestSize
            if (apString + uiCount > pDest && pString + uiDestSize > apString)
                memmove_s(pDest, uiDestSize, apString, uiCount);
            else
                memcpy_s(pDest, uiDestSize, apString, uiCount);
            pString[uiNewLength] = 0;
            sLen = static_cast<unsigned short>(uiNewLength <= 0xFFFF ? uiNewLength : 0xFFFF);
        }
        else
        {
            Set(apString);
        }
    }
    return *this;
}

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: Gamebryo NiTexture (reference counted through NiRefObject; nothing else is used here)
class NiTexture : public NiRefObject
{
};

// src: Gamebryo NiTFlags (the flag word with its bit setter)
template <class T, class O>
class NiTFlags
{
public:
    void SetBit(bool bVal, T uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }

    T m_uFlags;
};

// src: PC_PDB_2019 NiAVObject (m_uFlags at 0x108)
class NiAVObject : public NiRefObject
{
public:
    // src: Gamebryo NiAVObject (DISPLAY_OBJECT_MASK)
    enum { DISPLAY_OBJECT_MASK = 0x20 };

    void SetDisplayObject(bool bDisplay) { m_uFlags.SetBit(bDisplay, DISPLAY_OBJECT_MASK); }

    unsigned char pad10[0x108 - 0x10];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;   // 0x108
};

// src: modding community (BSSkyShaderProperty: its base texture at 0x80)
class BSSkyShaderProperty : public NiRefObject
{
public:
    void SetTexture(unsigned int auiIndex, NiTexture* apTexture);

    unsigned char pad10[0x80 - 0x10];
    NiPointer<NiTexture> spBaseTexture;   // 0x80
};

// src: PC_PDB_2019 BSGeometry (spProperties at 0x130; [1] is the shader property)
class BSGeometry : public NiAVObject
{
public:
    BSSkyShaderProperty* GetShaderProperty() const { return static_cast<BSSkyShaderProperty*>(static_cast<NiRefObject*>(spProperties[1])); }

    unsigned char pad110[0x130 - 0x110];
    NiPointer<NiRefObject> spProperties[2];   // 0x130
};

class TESWeather;
class TESRegion;
class Atmosphere;

// src: modding community (TESTexture: a texture name with its default folder)
class TESTexture : public BaseFormComponent
{
public:
    virtual unsigned int GetMaxAllowedSize();                // slot 7 (+0x38)
    virtual const char* GetAsNormalFile(BSString& arName) const;   // slot 8 (+0x40)
    virtual const char* GetDefaultPath() const;              // slot 9 (+0x48)

    BSFixedString textureName;   // 0x8
};

// src: modding community (TESModel: GetModel is its first new slot)
class TESModel : public BaseFormComponent
{
public:
    virtual const char* GetModel() const;   // slot 7 (+0x38)

    BSFixedString cModel;   // 0x8
    unsigned char pad10[0x30 - 0x10];
};

// src: modding community (TESClimate: night sky model at 0x20, sun and glare textures at 0x60)
class TESClimate : public TESForm
{
public:
    TESModel mNightSky;             // 0x20
    unsigned char weatherList[0x10];
    TESTexture txSkyObjects[2];     // 0x60: the sun, the sun glare
};

// src: PC_PDB_2019 Clouds
class Clouds
{
public:
    void SetBaseTexturesFromWeather(const TESWeather& arWeather);
};

class Stars
{
public:
    void LoadGeometry(const char* apModel);
};

// src: modding community (Moon: the meshes at 0x28 and 0x30, the texture update state at 0xd0)
class Moon
{
public:
    enum UpdateStatus { US_NONE, US_UPDATE, US_INITIALIZE };

    unsigned char skyObject[0x28];
    BSGeometry* spMoonMesh;      // 0x28
    BSGeometry* spShadowMesh;    // 0x30
    unsigned char pad38[0xd0 - 0x38];
    UpdateStatus eUpdateMoonTexture;   // 0xd0
};

// src: modding community (Sun: billboard nodes at 0x10 and 0x18, base and glare meshes at 0x20 and 0x30)
class Sun
{
public:
    unsigned char skyObject[0x10];
    NiAVObject* spSunBaseNode;    // 0x10
    NiAVObject* spSunGlareNode;   // 0x18
    BSGeometry* spSunBase;        // 0x20
    BSGeometry* spSunQuery;       // 0x28
    BSGeometry* spSunGlare;       // 0x30
};

// src: PC_PDB_2019 Sky (fields at their PDB offsets)
class Sky
{
public:
    virtual ~Sky();

    void ReloadAllTextures();

    void* spRoot;                      // 0x08 NiPointer<BSMultiBoundNode>
    void* spMoonsRoot;                 // 0x10 NiPointer<NiNode>
    void* spAuroraRoot;                // 0x18 NiPointer<NiNode>
    void* hAurora3d;                   // 0x20 BSResource handle
    void* pExtLightingOverride;        // 0x28 BGSLightingTemplate*
    unsigned int hCurrentRoom;         // 0x30 BSPointerHandle<TESObjectREFR>
    unsigned int hPreviousRoom;        // 0x34
    float fLightingTransition;         // 0x38
    float fLightingTransitionTimer;    // 0x3c
    TESClimate* pCurrentClimate;   // 0x40
    TESWeather* pCurrentWeather;   // 0x48
    TESWeather* pLastWeather;      // 0x50
    TESWeather* pDefaultWeather;   // 0x58
    TESWeather* pOverrideWeather;  // 0x60
    TESRegion* pCurrentRegion;     // 0x68
    Atmosphere* pAtmosphere;       // 0x70
    Stars* pStars;                 // 0x78
    Sun* pSun;                     // 0x80
    Clouds* pClouds;               // 0x88
    Moon* pMasser;                 // 0x90
    Moon* pSecunda;                // 0x98
};

// src: reasoned (the save/load manager: only its global flag word at 0x360 is read; bit 1 is tested)
class BGSSaveLoadGame
{
public:
    unsigned char pad00[0x360];
    unsigned int iGlobalFlags;   // 0x360
};
extern BGSSaveLoadGame* DAT_145a73360;

class BSShaderManager
{
public:
    static void GetTexture(const char* apName, bool abDemand, NiPointer<NiTexture>& arspTexture, bool abForceSRGB, bool abSearch, bool abLoad);
};

extern const char DAT_142cbf908[];   // the moons' shadow texture name

// src: PC_PDB_2019 0x140654220
void Sky::ReloadAllTextures()
{
    MemoryContextScope kContext(90);

    if (pClouds && !static_cast<bool>((DAT_145a73360->iGlobalFlags >> 1) & 1))
    {
        // Q14: the last weather, else the current one, chosen in the condition (a ternary lays the tests out differently)
        TESWeather* pWeather = pLastWeather;
        if (pWeather || (pWeather = pCurrentWeather) != 0)
            pClouds->SetBaseTexturesFromWeather(*pWeather);
    }

    if (pMasser)
    {
        BSSkyShaderProperty* pProperty = pMasser->spShadowMesh->GetShaderProperty();
        NiPointer<NiTexture> spTex;
        BSShaderManager::GetTexture(DAT_142cbf908, true, spTex, false, true, false);
        NiTexture* pTexture = spTex;   // Q14: read once; the game tests the same value for the property and the flag
        if (pTexture)
            pProperty->spBaseTexture = pTexture;
        pMasser->spShadowMesh->SetDisplayObject(pTexture != 0);
        pMasser->eUpdateMoonTexture = Moon::US_INITIALIZE;
    }

    if (pSecunda)
    {
        BSSkyShaderProperty* pProperty = pSecunda->spShadowMesh->GetShaderProperty();
        NiPointer<NiTexture> spTex;
        BSShaderManager::GetTexture(DAT_142cbf908, true, spTex, false, true, false);
        NiTexture* pTexture = spTex;   // Q14: as for Masser
        if (pTexture)
            pProperty->spBaseTexture = pTexture;
        pSecunda->spShadowMesh->SetDisplayObject(pTexture != 0);
        pSecunda->eUpdateMoonTexture = Moon::US_INITIALIZE;
    }

    if (pSun && pCurrentClimate)
    {
        BSSkyShaderProperty* pProperty = pSun->spSunBase->GetShaderProperty();
        BSString strfilename;
        NiPointer<NiTexture> spTex;
        NiTexture* pTexture = spTex;
        TESTexture* pSkyTexture = &pCurrentClimate->txSkyObjects[0];
        if (pSkyTexture && pSkyTexture->textureName.QLength())
        {
            strfilename.Set(pSkyTexture->GetDefaultPath());
            strfilename += pSkyTexture->textureName.QString();
            BSShaderManager::GetTexture(strfilename, true, spTex, false, true, false);
            pTexture = spTex;
            if (pTexture)
                pProperty->SetTexture(0, pTexture);
        }
        pSun->spSunBaseNode->SetDisplayObject(pTexture != 0);

        pProperty = pSun->spSunGlare->GetShaderProperty();
        pSkyTexture = &pCurrentClimate->txSkyObjects[1];
        if (pSkyTexture && pSkyTexture->textureName.QLength())
        {
            strfilename.Set(pSkyTexture->GetDefaultPath());
            strfilename += pSkyTexture->textureName.QString();
            NiPointer<NiTexture> spTex2;
            BSShaderManager::GetTexture(strfilename, true, spTex2, false, true, false);
            // Q14: the glare texture in its own local, handed on to pTexture after SetTexture (assigning pTexture
            // first lets the compiler give it the load's register and rotates three callee-saved registers)
            NiTexture* pGlareTexture = spTex2;
            if (pGlareTexture)
                pProperty->SetTexture(0, pGlareTexture);
            pTexture = pGlareTexture;
        }
        pSun->spSunGlareNode->SetDisplayObject(pTexture != 0);
    }

    if (pStars && pCurrentClimate)
        pStars->LoadGeometry(pCurrentClimate->mNightSky.GetModel());
}
}   // namespace f4m_140654220

// @f4 0x140654680
namespace f4m_140654680 {
class TESObjectCELL;
class NiPoint3;
class TESWeather;
class TESClimate;

class TESForm {
public:
    static TESForm* GetFormByNumericID(unsigned int id);
};

class TESRegion {
public:
    TESWeather* SelectWeather() const;
};

class TESWeatherList {
public:
    TESWeather* GetRandomWeather();
};

class Clouds {
public:
    void SetBaseTexturesFromWeather(const TESWeather& weather);
};

void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);
void FUN_141b10fc0(BSTArrayBase*);
void FUN_141b11250(BSTArrayHeapAllocator*);

struct RegionArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;

    RegionArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&elements);
    }

    ~RegionArray() {
        if (allocator.data) {
            allocator.Deallocate();
            elements.size = 0;
        }
        FUN_141b10fc0(&elements);
        FUN_141b11250(&allocator);
    }
};

class PlayerRegionState {
public:
    struct Data {
        RegionArray regions;
        RegionArray regionalSounds;
        TESRegion* weatherRegion;
        TESRegion* musicRegion;
        float weatherBlend;
        float regionWeight;
        bool hasWeather;
        bool hasMusic;

        Data() : weatherRegion(0), musicRegion(0), weatherBlend(0), hasWeather(false), hasMusic(false) {}
    };

    static void DetermineRegionStateFromLocation(TESObjectCELL& cell, const NiPoint3& location, Data& result);
};

class Sky {
public:
    void Preload(TESObjectCELL* apCell, const NiPoint3& arLoc);
    void InitMoons();
    void ReloadAllTextures();

private:
    void* vtable;
    void* spRoot;
    void* spMoonsRoot;
    void* spAuroraRoot;
    void* hAurora3d;
    void* pExtLightingOverride;
    unsigned hCurrentRoom;
    unsigned hPreviousRoom;
    float fLightingTransition;
    float fLightingTransitionTimer;
    TESClimate* pCurrentClimate;
    TESWeather* pCurrentWeather;
    TESWeather* pLastWeather;
    TESWeather* pDefaultWeather;
    TESWeather* pOverrideWeather;
    TESRegion* pCurrentRegion;
    void* pAtmosphere;
    void* pStars;
    void* pSun;
    Clouds* pClouds;
};

// src: PC_PDB_2019 0x140654680
void Sky::Preload(TESObjectCELL* apCell, const NiPoint3& arLoc) {
    if (pClouds && !pCurrentWeather) {
        TESWeather* weather = pOverrideWeather;
        if (!weather) {
            if (apCell) {
                PlayerRegionState::Data regionData;
                PlayerRegionState::DetermineRegionStateFromLocation(*apCell, arLoc, regionData);
                if (regionData.weatherRegion)
                    weather = regionData.weatherRegion->SelectWeather();
            }
            if (!weather && pCurrentClimate) {
                if (!pDefaultWeather) {
                    TESWeatherList* weatherList = reinterpret_cast<TESWeatherList*>(
                        reinterpret_cast<char*>(pCurrentClimate) + 0x50);
                    pDefaultWeather = weatherList->GetRandomWeather();
                    if (!pDefaultWeather)
                        pDefaultWeather = reinterpret_cast<TESWeather*>(TESForm::GetFormByNumericID(0x15e));
                }
                weather = pDefaultWeather;
            }
        }
        if (weather)
            pClouds->SetBaseTexturesFromWeather(*weather);
    }
    InitMoons();
    ReloadAllTextures();
}
}   // namespace f4m_140654680
