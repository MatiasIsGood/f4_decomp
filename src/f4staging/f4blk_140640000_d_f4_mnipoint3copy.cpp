// src/f4staging/f4blk_140640000_d_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x14064d560
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_14064d560 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiNode;
class NiAlphaProperty;
class NiObjectNET;
struct NodeMethods {
    void *destroy;
    void (*deleteThis)(NiObjectNET *);
    void *objectMethods[40];
    void (*attachProperty)(NiNode *, NiAlphaProperty *);
    void *sceneMethods[15];
    void (*attachChild)(NiNode *, NiNode *, bool);
    void *childrenMethods[2];
    void (*detachChild)(NiNode *, NiNode *);
};
class NiObjectNET : public NiRefObject {
protected:
    NiObjectNET();

public:
    void *m_kName, *m_spControllers, *m_ppkExtra;
};

class NiNode : public NiObjectNET {
public:
    NodeMethods *Methods() { return *reinterpret_cast<NodeMethods **>(this); }
    NiNode *parent;
    char transformState[0x60 - 0x30];
    NiPoint3 localTranslate;
    char worldState[0x108 - 0x6c];
    unsigned __int64 flags;
    char childData[0x140 - 0x110];
    NiNode(unsigned capacity);
    static void *operator new(size_t bytes) throw() { return MemoryManager::Instance().Allocate(bytes, 16, true); }
};
class BSMultiBoundNode : public NiNode {
public:
    void *multiBound;
    unsigned cullingMode;
    BSMultiBoundNode();
};

class NiProperty : public NiObjectNET {
public:
    virtual ~NiProperty();
};
template <class T, class Base> class NiTFlags {
public:
    T m_flags;
    NiTFlags(T f = 0) : m_flags(f) {}
    void SetField(T value, T mask, unsigned pos) { m_flags = (m_flags & ~mask) | (value << pos); }
    void SetBit(bool b, T mask) {
        if (b)
            m_flags |= mask;
        else
            m_flags &= ~mask;
    }
};
class NiAlphaProperty : public NiProperty {
public:
    NiTFlags<unsigned short, NiProperty> m_uFlags;
    unsigned char m_ucAlphaTestRef;
    virtual ~NiAlphaProperty();
    void SetSrcBlendMode(unsigned short mode) { m_uFlags.SetField(mode, 30, 1); }
    void SetDestBlendMode(unsigned short mode) { m_uFlags.SetField(mode, 480, 5); }
    void SetAlphaBlending(bool enable) { m_uFlags.SetBit(enable, 1); }
    void SetNoSorter(bool enable) { m_uFlags.SetBit(enable, 8192); }
    void SetTestRef(unsigned char ref) { m_ucAlphaTestRef = ref; }
    NiAlphaProperty() {
        SetAlphaBlending(false);
        SetSrcBlendMode(6);
        SetDestBlendMode(7);
        SetNoSorter(false);
        SetTestRef(0);
    }
    static void *operator new(size_t bytes) throw() { return MemoryManager::Instance().Allocate(bytes, 0, false); }
};
template <class T> class NiPointer {
public:
    T *m_pObject;
    T *operator->() const { return m_pObject; }
    void Acquire(T *p) {
        if (p)
            p->IncRefCount();
    }
    void Release(T *p) {
        if (p)
            p->DecRefCount();
    }
    NiPointer(T *p) : m_pObject(p) { Acquire(m_pObject); }
    ~NiPointer() { Release(m_pObject); }
    NiPointer &operator=(T *value) {
        T *old = m_pObject;
        if (old != value) {
            if (value)
                value->IncRefCount();
            m_pObject = value;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};
class SkyObject {
public:
    virtual ~SkyObject();
    static void *operator new(size_t bytes) throw() { return MemoryManager::Instance().Allocate(bytes, 0, false); }
};
class BSFogProperty;
class Atmosphere : public SkyObject {
    char atmosphereState[0x30];

public:
    Atmosphere();
    void Init(NiNode *, BSFogProperty *);
};
class Stars : public SkyObject {
    char starsState[0x18];

public:
    Stars();
    void Init(NiNode *);
};
class Sun : public SkyObject {
    char sunState[0x50];

public:
    Sun();
    void Init(NiNode *);
};
class Clouds : public SkyObject {
    char cloudState[0x510];

public:
    Clouds();
    void Init(NiNode *);
};
class Precipitation : public SkyObject {
    friend class Sky;
    char precipitationState[0x98];
    Precipitation();
};
class Moon;

extern bool DAT_143718ee8, DAT_143718f48, DAT_1459db920;
extern float DAT_1438c9f18, DAT_1438c9f1c;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct SkyMemoryContext {
    unsigned prior;
    SkyMemoryContext() : prior(DAT_146a8c9c0) { DAT_146a8c9c0 = 90; }
    ~SkyMemoryContext() { DAT_146a8c9c0 = prior; }
};
class Sky {
    void *vtable;
    NiPointer<BSMultiBoundNode> spRoot;
    NiPointer<NiNode> spMoonsRoot;
    char climateData[0x70 - 0x18];
    Atmosphere *pAtmosphere;
    Stars *pStars;
    Sun *pSun;
    Clouds *pClouds;
    Moon *pMasser, *pSecunda;
    Precipitation *pPrecip;
    char weatherState[0x300 - 0xa8];
    float fLastExtWetness;

public:
    void Initialize(BSMultiBoundNode *apRoot, BSFogProperty *apFog);
    void InitMoons();
};
// src: PC_PDB_2019 0x14064d560
void Sky::Initialize(BSMultiBoundNode *apRoot, BSFogProperty *apFog) {
    SkyMemoryContext context;
    if (spRoot.m_pObject) {
        NiNode *parent = spRoot->parent;
        if (parent)
            parent->Methods()->detachChild(parent, spRoot.m_pObject);
        spRoot = 0;
    }
    if (apRoot)
        spRoot = apRoot;
    else {
        spRoot = new BSMultiBoundNode;
        spRoot->cullingMode = 1;
        spRoot->flags |= 1ull << 44;
        spRoot->flags |= 2;
    }
    spRoot->localTranslate = NiPoint3::ZERO;
    delete pAtmosphere;
    pAtmosphere = new Atmosphere;
    pAtmosphere->Init(spRoot.m_pObject, apFog);
    delete pStars;
    pStars = new Stars;
    pStars->Init(spRoot.m_pObject);
    delete pSun;
    pSun = new Sun;
    pSun->Init(spRoot.m_pObject);
    spMoonsRoot = new NiNode(0);
    spRoot->Methods()->attachChild(spRoot.m_pObject, spMoonsRoot.m_pObject, true);
    InitMoons();
    delete pPrecip;
    if (DAT_143718ee8)
        pPrecip = new Precipitation;
    else
        pPrecip = 0;
    fLastExtWetness = 0.0f;
    delete pClouds;
    pClouds = new Clouds;
    pClouds->Init(spRoot.m_pObject);
    {
        NiAlphaProperty *created = new NiAlphaProperty;
        const NiPointer<BSMultiBoundNode> &root = spRoot;
        NiPointer<NiAlphaProperty> alpha(created);
        // Enable blending with source alpha and inverse source alpha, without sorting.
        alpha->m_uFlags.m_flags &= 0xfeed;
        alpha->m_uFlags.m_flags |= 0x20ed;
        root->Methods()->attachProperty(root.m_pObject, alpha.m_pObject);
    }
    DAT_1459db920 = DAT_143718f48;
    DAT_1438c9f18 = 1.0f;
    DAT_1438c9f1c = 1.0f;
}
}   // namespace f4m_14064d560
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
