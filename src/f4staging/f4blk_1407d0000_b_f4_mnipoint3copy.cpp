// src/f4staging/f4blk_1407d0000_b_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <string.h>
#include "NiRefObject.h"
#include <math.h>
#include <stdlib.h>

// @f4 0x1407db7b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1407db7b0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// The base of every reference-counted scene object.  src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
    // The count of live objects (ms_uiObjects).  src: modding community (Gamebryo)
    static long DAT_145c08e70;
};
// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis();
    }
    NiPointer& operator=(T* object)
    {
        T* old = pObject;
        if (old != object) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            pObject = object;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& other) { return *this = other.pObject; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};

// A reference count kept in the object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : refCount(0) {}
    long refCount;
};
// A counted pointer to an object with its own count.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    BSTSmartPointer& operator=(T* object)
    {
        T* old = pointer;
        if (object != old) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            pointer = object;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
    T* operator->() const { return pointer; }
    T* pointer;
};

// A plane: its normal and its distance from the origin.  src: PC_PDB_2019 (class name); layout src: modding community (Gamebryo)
class NiPlane {
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
};
// src: PC_PDB_2019 (class name)
class NiTexture : public NiRefObject {
};

// The base of the shader materials.  src: PC_PDB_2019 (class name)
class BSShaderMaterial : public BSIntrusiveRefCounted {
public:
    virtual ~BSShaderMaterial();
    // The rest of the base material.  src: reasoned
    char unk10[0x28];
};
// The material of a water surface.  src: PC_PDB_2019 (class name, field names)
class BSWaterShaderMaterial : public BSShaderMaterial {
public:
    NiPointer<NiTexture> spStaticReflectionMap;
    NiPointer<NiTexture> spNormalMap01;
    NiPointer<NiTexture> spNormalMap02;
    NiPointer<NiTexture> spNormalMap03;
    // The colours and parameters up to the reflection plane (NiColorA kShallowColor to kNormalsAmplitude).  src: reasoned
    char kShallowColor[0xf0];
    NiPlane kReflectPlane;
    int uwTexOffsetX;
    int uwTexOffsetY;
    bool bUpdateConstants;
    bool bUseDefaultReflectionTexture;
    bool bUseSSR;
};

// The engine's resource loaders.  src: PC_PDB_2019 (namespace name)
namespace BSResource {
    // src: PC_PDB_2019 (enum name)
    enum ErrorCode { RC_OK = 0 };
}
// The texture loader.  src: PC_PDB_2019 (namespace name)
namespace BSTextureDB {
    // src: PC_PDB_2019 (bound name); parameter names src: reasoned
    BSResource::ErrorCode Demand(const char* name, NiPointer<NiTexture>& texture, bool a3, bool a4, unsigned int a5,
                                 bool a6, bool a7, bool a8);
}

// Set when the reflections must be rebuilt.  src: reasoned
extern bool DAT_145a57a90;

// src: PC_PDB_2019 (class name)
class BSCubeMapCamera : public NiRefObject {
};
// src: PC_PDB_2019 (class name)
class BSShaderAccumulator : public NiRefObject {
};
// src: PC_PDB_2019 (class name)
class BSCullingProcess;

// The reflection of the world in one water plane.  src: PC_PDB_2019 (class name, field names)
class TESWaterReflections : public NiRefObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESWaterReflections(const NiPlane& arPlane, BSWaterShaderMaterial* apMaterial, unsigned short ausFlags,
                        const char* apReflectionTexture);
    // One face of the reflection cube, in the order they are drawn.  src: PC_PDB_2019 (class name); layout src: reasoned
    struct CubeMapSide {
        union {
            uint32_t uiSide;
            void* pData;
        };
    };
    // src: reasoned
    bool GetFlag(unsigned int uiBit) const { return (uint8_t)(usFlags >> uiBit) & 1; }
    unsigned short usFlags;
    NiPlane ReflectWaterPlane;
    NiPointer<BSCubeMapCamera> spCubeMapCamera;
    NiPointer<BSShaderAccumulator> spSorter;
    BSCullingProcess* pCullingProcess;
    BSTSmartPointer<BSWaterShaderMaterial> spWaterMaterial;
    float fReflectionUpdateTimer;
    unsigned int uiCurrentCubeMapFace;
    CubeMapSide SortedCubeMapSideA[6];
    bool bActiveThisFrame;
};

TESWaterReflections::TESWaterReflections(const NiPlane& arPlane, BSWaterShaderMaterial* apMaterial, unsigned short ausFlags,
                                         const char* apReflectionTexture)
    : usFlags(ausFlags), ReflectWaterPlane(arPlane), pCullingProcess(0), fReflectionUpdateTimer(0.0f), uiCurrentCubeMapFace(0)
{
    spWaterMaterial = apMaterial;
    spWaterMaterial->kReflectPlane = ReflectWaterPlane;
    DAT_145a57a90 = false;
    bActiveThisFrame = false;
    if (GetFlag(1)) {
        NiPointer<NiTexture> sptex;
        if (BSTextureDB::Demand(apReflectionTexture, sptex, true, true, 0, false, false, true) == BSResource::RC_OK) {
            spWaterMaterial->spStaticReflectionMap = sptex;
            if (!spWaterMaterial->spStaticReflectionMap) {
                uint32_t uiFlags = usFlags & ~2;
                usFlags = uiFlags;
                if (GetFlag(3))
                    usFlags = uiFlags | 0x400;
                else
                    usFlags = uiFlags | 4;
            }
        }
    }
    if (GetFlag(2)) {
        for (uint32_t i = 0; i < 6; ++i)
            SortedCubeMapSideA[i].uiSide = i;
    } else {
        memset(SortedCubeMapSideA, 0, sizeof(SortedCubeMapSideA));
    }
}
}   // namespace f4m_1407db7b0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x1407dba50
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1407dba50 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (NiColor)
struct NiColor
{
    float r;
    float g;
    float b;
};

// src: PC_PDB_2019 (NiColorA); member-wise assignment as in Gamebryo
struct NiColorA
{
    NiColorA(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}
    NiColorA& operator=(const NiColorA& kColor)
    {
        r = kColor.r;
        g = kColor.g;
        b = kColor.b;
        a = kColor.a;
        return *this;
    }

    float r;
    float g;
    float b;
    float a;
};

// src: PC_PDB_2019 (NiMatrix3: three 16-byte rows)
struct __declspec(align(16)) NiMatrix3
{
    float m_pEntry[3][4];
};

// src: PC_PDB_2019 (NiTransform)
struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PC_PDB_2019 (NiFrustum)
class NiFrustum
{
public:
    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

// src: PC_PDB_2019 (NiBound)
struct NiBound
{
    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

// src: PC_PDB_2019 (NiPlane)
class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
};

// src: PC_PDB_2019 (NiTFlags<unsigned __int64, NiAVObject>); Gamebryo's bit helpers
template <class T, class OWNER>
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
    bool GetBit(T uMask) const { return (m_uFlags & uMask) != 0; }

    T m_uFlags;
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* pObject);   // map: NiPointer<BSCubeMapCamera>::operator= 0x1407e3ef0
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (NiTObjectArray<T>: Gamebryo NiTArray layout)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    unsigned int GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode;

// src: PC_PDB_2019 (NiAVObject layout); only the virtual this function calls is named, the other slots are placeholders
class NiAVObject : public NiRefObject
{
public:
    static void* operator new(size_t stSize);   // map: NiAVObject::operator new 0x140042a00

    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void SetAppCulled(bool bAppCulled);   // slot 45 (+0x168), map 0x141ba3d30
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();

    // src: reasoned name (flag 0x800 of m_uFlags; setting it also resets the bound radius, as both sites here show)
    bool GetAlwaysDraw() const { return m_uFlags.GetBit(0x800); }
    void SetAlwaysDraw(bool bAlwaysDraw)
    {
        m_uFlags.SetBit(bAlwaysDraw, 0x800);
        if (bAlwaysDraw)
            m_kWorldBound.m_fRadius = 1.0f;
    }

    char pad_010[0x18];   // NiObjectNET: m_kName, m_spControllers, pExtra
    NiNode* m_pkParent;   // 0x28
    NiTransform m_kLocal;   // 0x30
    NiTransform m_kWorld;   // 0x70
    NiBound m_kWorldBound;   // 0xb0
    NiTransform m_kPreviousWorld;   // 0xc0
    void* m_spCollisionObject;   // 0x100 (NiPointer<NiCollisionObject>)
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;   // 0x108
    unsigned __int64 uiUserData;   // 0x110
    float fFadeAmount;   // 0x118
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

// src: PC_PDB_2019 (NiNode layout); GetAt as in Gamebryo
class NiNode : public NiAVObject
{
public:
    NiAVObject* GetAt(unsigned int i) const
    {
        return m_kChildren.GetSize() <= i ? static_cast<NiAVObject*>(0) : static_cast<NiAVObject*>(m_kChildren.GetAt(i));
    }

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
    unsigned int DirtyState;   // 0x138
    float fMeshLODFadeAmount;   // 0x13c
};

// src: PC_PDB_2019 (NiCamera layout)
class NiCamera : public NiAVObject
{
public:
    void SetViewFrustum(const NiFrustum& kFrustum);   // map 0x141bac520

    float m_aafWorldToCam[4][4];   // 0x120
    NiFrustum m_kViewFrustum;   // 0x160
    float m_fMinNearPlaneDist;   // 0x17c
    float m_fMaxFarNearRatio;   // 0x180
    float m_kPort[4];   // 0x184 (NiRect<float>)
    float m_fLODAdjust;   // 0x194
};

// src: PC_PDB_2019 (BSCubeMapCamera); slot 58 (+0x1d0, 0x14288aeb0) is its first new virtual and has no map name
class BSCubeMapCamera : public NiCamera
{
public:
    BSCubeMapCamera();   // map 0x14288aba0
    void AddCubeMapScene(NiAVObject* pScene);   // map 0x1407e4b50
    virtual void RenderFaces(unsigned int uiFaceMask, bool bSilhouette, bool bSecondPass, bool bSkyOnly);   // slot 58, src: reasoned name

    char pad_1a0[0x30];
    NiColorA kSilhouetteColor;   // 0x1d0
};

// src: PC_PDB_2019 (PlayerCharacter); primary vftable: the three virtuals this function calls, the other slots are placeholders
enum ACTOR_LOS_LOCATION
{
};

class PlayerCharacter
{
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460), src: reasoned name
    virtual void unresolved_vfunc_141();
    virtual bool Is3rdPersonVisible() const;   // slot 142 (+0x470), src: reasoned name
    virtual void unresolved_vfunc_143();
    virtual void unresolved_vfunc_144();
    virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146();
    virtual void unresolved_vfunc_147();
    virtual void unresolved_vfunc_148();
    virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151();
    virtual void unresolved_vfunc_152();
    virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154();
    virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156();
    virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158();
    virtual void unresolved_vfunc_159();
    virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163();
    virtual void unresolved_vfunc_164();
    virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167();
    virtual void unresolved_vfunc_168();
    virtual void unresolved_vfunc_169();
    virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171();
    virtual void unresolved_vfunc_172();
    virtual void unresolved_vfunc_173();
    virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175();
    virtual void unresolved_vfunc_176();
    virtual void unresolved_vfunc_177();
    virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179();
    virtual void unresolved_vfunc_180();
    virtual void unresolved_vfunc_181();
    virtual void unresolved_vfunc_182();
    virtual void unresolved_vfunc_183();
    virtual void unresolved_vfunc_184();
    virtual void unresolved_vfunc_185();
    virtual void unresolved_vfunc_186();
    virtual void unresolved_vfunc_187();
    virtual void unresolved_vfunc_188();
    virtual void unresolved_vfunc_189();
    virtual void unresolved_vfunc_190();
    virtual void unresolved_vfunc_191();
    virtual void unresolved_vfunc_192();
    virtual void unresolved_vfunc_193();
    virtual void unresolved_vfunc_194();
    virtual void unresolved_vfunc_195();
    virtual void unresolved_vfunc_196();
    virtual void unresolved_vfunc_197();
    virtual void unresolved_vfunc_198();
    virtual void unresolved_vfunc_199();
    virtual void unresolved_vfunc_200();
    virtual void unresolved_vfunc_201();
    virtual void unresolved_vfunc_202();
    virtual void unresolved_vfunc_203();
    virtual void unresolved_vfunc_204();
    virtual void unresolved_vfunc_205();
    virtual void unresolved_vfunc_206();
    virtual void unresolved_vfunc_207();
    virtual void unresolved_vfunc_208();
    virtual void unresolved_vfunc_209();
    virtual void unresolved_vfunc_210();
    virtual void unresolved_vfunc_211();
    virtual void unresolved_vfunc_212();
    virtual void unresolved_vfunc_213();
    virtual void unresolved_vfunc_214();
    virtual void unresolved_vfunc_215();
    virtual void unresolved_vfunc_216();
    virtual void unresolved_vfunc_217();
    virtual void unresolved_vfunc_218();
    virtual void unresolved_vfunc_219();
    virtual void unresolved_vfunc_220();
    virtual void unresolved_vfunc_221();
    virtual void unresolved_vfunc_222();
    virtual void unresolved_vfunc_223();
    virtual void unresolved_vfunc_224();
    virtual void unresolved_vfunc_225();
    virtual void unresolved_vfunc_226();
    virtual void unresolved_vfunc_227();
    virtual void unresolved_vfunc_228();
    virtual void unresolved_vfunc_229();
    virtual void unresolved_vfunc_230();
    virtual void unresolved_vfunc_231();
    virtual void unresolved_vfunc_232();
    virtual void unresolved_vfunc_233();
    virtual void unresolved_vfunc_234();
    virtual void unresolved_vfunc_235();
    virtual void unresolved_vfunc_236();
    virtual void unresolved_vfunc_237();
    virtual void unresolved_vfunc_238();
    virtual void unresolved_vfunc_239();
    virtual void unresolved_vfunc_240();
    virtual void unresolved_vfunc_241();
    virtual void unresolved_vfunc_242();
    virtual void unresolved_vfunc_243();
    virtual void unresolved_vfunc_244();
    virtual void unresolved_vfunc_245();
    virtual void unresolved_vfunc_246();
    virtual void unresolved_vfunc_247();
    virtual void unresolved_vfunc_248();
    virtual void unresolved_vfunc_249();
    virtual void unresolved_vfunc_250();
    virtual void unresolved_vfunc_251();
    virtual void unresolved_vfunc_252();
    virtual void unresolved_vfunc_253();
    virtual void unresolved_vfunc_254();
    virtual void unresolved_vfunc_255();
    virtual void unresolved_vfunc_256();
    virtual void unresolved_vfunc_257();
    virtual void unresolved_vfunc_258();
    virtual void unresolved_vfunc_259();
    virtual void unresolved_vfunc_260();
    virtual void unresolved_vfunc_261();
    virtual void unresolved_vfunc_262();
    virtual void unresolved_vfunc_263();
    virtual void unresolved_vfunc_264();
    virtual void unresolved_vfunc_265();
    virtual void unresolved_vfunc_266();
    virtual void unresolved_vfunc_267();
    virtual void unresolved_vfunc_268();
    virtual void unresolved_vfunc_269();
    virtual void unresolved_vfunc_270();
    virtual void unresolved_vfunc_271();
    virtual void unresolved_vfunc_272();
    virtual void unresolved_vfunc_273();
    virtual void unresolved_vfunc_274();
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION eLocation) const;   // slot 275 (+0x898), map 0x140eba5f0
};

class BSMultiBoundNode : public NiNode
{
};

// src: PC_PDB_2019 (Sky layout: spRoot at 0x8, SkyColor at 0xa8)
class Sky
{
public:
    void* pad_000;
    NiPointer<BSMultiBoundNode> spRoot;   // 0x08
    char pad_010[0x98];
    NiColor SkyColor[19];   // 0xa8
};

class TESWorldSpace;
class BGSTerrainManager;

// src: PC_PDB_2019 (TES layout: pSky at 0x98)
class TES
{
public:
    TESWorldSpace* GetWorldSpace() const;   // map 0x1400f7a80

    char pad_000[0x98];
    Sky* pSky;   // 0x98
};

class TESWorldSpace
{
public:
    BGSTerrainManager* GetTerrainManager(bool bCreate);   // map 0x140493070
};

// src: reasoned layout (the water object's scene node at 0x20)
class TESWaterObject
{
public:
    char pad_000[0x20];
    NiPointer<NiAVObject> spWaterObject;   // 0x20
};

// src: PC_PDB_2019 (TESWaterSystem layout: WaterObjects at 0x18, pCustomWorldSpace at 0xa0, bWaterVisible at 0xb2)
class TESWaterSystem
{
public:
    // src: reasoned name (shows or culls every water object; inlined at both sites, no kept copy in the map)
    void SetWaterVisible(bool bVisible)
    {
        bWaterVisible = bVisible;
        for (unsigned int i = 0; i < uiWaterObjectCount; ++i)
            ppWaterObjects[i]->spWaterObject->SetAppCulled(!bVisible);
    }

    char pad_000[0x18];
    TESWaterObject** ppWaterObjects;   // 0x18 (BSTArray<NiPointer<TESWaterObject>> WaterObjects)
    unsigned int uiWaterObjectCapacity;   // 0x20
    unsigned int pad_024;
    unsigned int uiWaterObjectCount;   // 0x28
    char pad_02c[0xa0 - 0x2c];
    TESWorldSpace* pCustomWorldSpace;   // 0xa0
    char pad_0a8[10];
    bool bWaterVisible;   // 0xb2
};

// src: reasoned layout (global at 0x146721b70: the light whose color tints the silhouette, at +0x230, color at +0x3c)
struct WaterLight
{
    char pad_000[0x3c];
    NiColor kColor;   // 0x3c
};
struct WaterLightOwner
{
    char pad_000[0x230];
    WaterLight* pLight;   // 0x230
};

namespace BSGraphics
{
class Renderer
{
public:
    void SetClearColor(float fR, float fG, float fB, float fA);   // map 0x141d0b770
    void RestorePreviousClearColor();   // map 0x141d0b800
};
extern Renderer gRenderer;
}

class BSPrecisionTimer
{
public:
    static __int64 GetTimer();   // map 0x141b158f0
};

extern TES* tes;
extern NiPointer<PlayerCharacter> pPlayer;
// Q14: the scene-graph root (no map name) is a NiPointer<NiNode> read through operator->, as in 0x140d3b800
extern NiPointer<NiNode> DAT_145aa4358;
extern TESWaterSystem* DAT_1458d0ab0;   // TESWaterSystem::pinstanceS (PDB data name)
extern WaterLightOwner* DAT_146721b70;
extern NiAVObject* DAT_145a544d0;
extern NiAVObject* DAT_145a544d8;
extern NiAVObject* DAT_145a544b8;
extern bool DAT_14374a728;   // TESWaterSystem::bReflectLODLand value
extern bool DAT_14374a740;   // TESWaterSystem::bReflectLODObjects value
extern bool DAT_14374a758;   // TESWaterSystem::bReflectLODTrees value
extern bool DAT_14374a770;   // TESWaterSystem::bReflectSky value
extern const float DAT_142c48d60;
extern const float DAT_142c5fdb4;
extern float DAT_14374a710;
extern float DAT_146721b9c;
extern float DAT_143845854;

NiCamera* FUN_140d3c6b0();   // src: PC_PDB_2019 Main::MenuRootCamera (no map name)
int FUN_1407e2d90(const void* pA, const void* pB);   // qsort comparator of the sides (no map name)

// src: PC_PDB_2019 (TESWaterReflections layout)
class TESWaterReflections : public NiRefObject
{
public:
    struct CubeMapSide
    {
        unsigned int uiFace;
        float fRenderTime;
    };

    // src: reasoned names (usFlags bit tests)
    bool QFlag(unsigned int uiBit) const { return ((usFlags >> uiBit) & 1) != 0; }
    // Q14: the not-set test written on the inverted shifted flags gives the game's shr / not / test al,1
    bool QFlagClear(unsigned int uiBit) const { return (~(usFlags >> uiBit) & 1) != 0; }

    bool Update();

    unsigned short usFlags;   // 0x10
    NiPlane ReflectWaterPlane;   // 0x14
    NiPointer<BSCubeMapCamera> spCubeMapCamera;   // 0x28
    void* spSorter;   // 0x30
    void* pCullingProcess;   // 0x38
    void* spWaterMaterial;   // 0x40
    float fReflectionUpdateTimer;   // 0x48
    unsigned int uiCurrentCubeMapFace;   // 0x4c
    CubeMapSide SortedCubeMapSideA[6];   // 0x50
    bool bActiveThisFrame;   // 0x80
};

// src: PC_PDB_2019 0x1407dba50
bool TESWaterReflections::Update()
{
    if (QFlagClear(11))
    {
        bool bCubeMap = QFlag(2);
        float fTimer = 0;
        if ((!bCubeMap && QFlag(0)) || (bCubeMap && (fTimer = fReflectionUpdateTimer) >= DAT_14374a710))
        {
            NiAVObject* pSkyRoot = tes->pSky->spRoot;
            bool bWasAlwaysDraw = pSkyRoot->GetAlwaysDraw();
            float fRadius = pSkyRoot->m_kWorldBound.m_fRadius;
            pSkyRoot->SetAlwaysDraw(true);
            pSkyRoot->m_kWorldBound.m_fRadius = fRadius;
            if (bCubeMap)
            {
                if (pPlayer->Get3D())
                    pPlayer->Get3D()->SetAppCulled(true);
                bool bWaterVisible = DAT_1458d0ab0->bWaterVisible;
                DAT_1458d0ab0->SetWaterVisible(false);
                if (!spCubeMapCamera)
                {
                    spCubeMapCamera = new BSCubeMapCamera;
                }
                NiPoint3 kPosition;
                if (QFlag(12))
                    kPosition = DAT_145aa4358->GetAt(0)->m_kLocal.m_Translate;
                else
                    kPosition = pPlayer->CalculateLOSLocation(static_cast<ACTOR_LOS_LOCATION>(1));
                float fFar = FUN_140d3c6b0()->m_kViewFrustum.m_fFar;
                spCubeMapCamera->m_kLocal.m_Translate = kPosition;
                NiFrustum kfrustum = spCubeMapCamera->m_kViewFrustum;
                kfrustum.m_fFar = fFar;
                spCubeMapCamera->SetViewFrustum(kfrustum);
                TESWorldSpace* pWorld = DAT_1458d0ab0->pCustomWorldSpace;
                if (!pWorld)
                    pWorld = tes->GetWorldSpace();
                if (QFlag(12))
                    spCubeMapCamera->AddCubeMapScene(tes->pSky->spRoot);
                else if (pWorld)
                {
                    if (pWorld->GetTerrainManager(false))
                    {
                        if (DAT_14374a728)
                            spCubeMapCamera->AddCubeMapScene(DAT_145a544d0);
                        if (DAT_14374a740)
                            spCubeMapCamera->AddCubeMapScene(DAT_145a544d8);
                        if (DAT_14374a758)
                            spCubeMapCamera->AddCubeMapScene(DAT_145a544b8);
                    }
                    if (DAT_14374a770)
                        spCubeMapCamera->AddCubeMapScene(pSkyRoot);
                }
                Sky* pSky = tes->pSky;
                NiColorA kClear(powf(pSky->SkyColor[7].r, DAT_142c5fdb4), powf(pSky->SkyColor[7].g, DAT_142c5fdb4),
                    powf(pSky->SkyColor[7].b, DAT_142c5fdb4), 0.0f);
                BSGraphics::gRenderer.SetClearColor(kClear.r, kClear.g, kClear.b, kClear.a);
                if (QFlag(4))
                {
                    const NiColor& kSun = tes->pSky->SkyColor[3];
                    const NiColor& kLight = DAT_146721b70->pLight->kColor;
                    BSCubeMapCamera* pCamera = spCubeMapCamera;
                    NiColorA kSilhouette(kLight.r * kSun.r, kLight.g * kSun.g, kLight.b * kSun.b, DAT_142c48d60);
                    pCamera->kSilhouetteColor = kSilhouette;
                }
                for (unsigned int i = 0; i < 2; ++i)
                {
                    bool bSecondPass = false;
                    CubeMapSide* pSide;
                    if (!i)
                        pSide = &SortedCubeMapSideA[uiCurrentCubeMapFace];
                    else
                    {
                        bSecondPass = true;
                        pSide = &SortedCubeMapSideA[5 - uiCurrentCubeMapFace];
                    }
                    unsigned int uiMask = 1u << pSide->uiFace;
                    __int64 iStart = BSPrecisionTimer::GetTimer();
                    bool bSkyOnly = !(QFlag(12) || DAT_14374a770);
                    spCubeMapCamera->RenderFaces(uiMask, QFlag(4), bSecondPass, bSkyOnly);
                    pSide->fRenderTime = static_cast<float>(BSPrecisionTimer::GetTimer() - iStart) * DAT_143845854;
                }
                ++uiCurrentCubeMapFace;
                BSGraphics::gRenderer.RestorePreviousClearColor();
                if (pPlayer->Is3rdPersonVisible() && pPlayer->Get3D())
                    pPlayer->Get3D()->SetAppCulled(false);
                DAT_1458d0ab0->SetWaterVisible(bWaterVisible);
                if (uiCurrentCubeMapFace >= 3)
                {
                    usFlags &= ~1;
                    uiCurrentCubeMapFace = 0;
                    fReflectionUpdateTimer = 0;
                    qsort(SortedCubeMapSideA, 6, sizeof(CubeMapSide), FUN_1407e2d90);
                }
            }
            bActiveThisFrame = true;
            pSkyRoot = tes->pSky->spRoot;
            pSkyRoot->SetAlwaysDraw(bWasAlwaysDraw);
        }
        else
        {
            if (bCubeMap)
                fReflectionUpdateTimer = DAT_146721b9c + fTimer;
            bActiveThisFrame = false;
        }
    }
    else
    {
        usFlags &= 0xf7fe;
        bActiveThisFrame = false;
    }
    return bActiveThisFrame;
}
}   // namespace f4m_1407dba50
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
