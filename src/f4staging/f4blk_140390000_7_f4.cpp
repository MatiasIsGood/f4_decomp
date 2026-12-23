// src/f4staging/f4blk_140390000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include <new>

// @f4 0x1403979a0
namespace f4m_1403979a0 {
class NiPoint2 { public: float x, y; };
class NiBound { public: NiPoint3 center; float radius; };
class NiTransform { public: float rotate[3][4]; NiPoint3 translate; float scale; };
class NiNode;
class NiTimeController;
class NiExtraDataContainer;

class NiObject
{
public:
    virtual ~NiObject();
    void IncRefCount() { _InterlockedIncrement(&refCount); }

protected:
    NiObject();

private:
    long refCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* object) : ptr(object)
    {
        if (ptr)
            ptr->IncRefCount();
    }
    ~NiPointer();

private:
    T* ptr;
};

class NiObjectNET : public NiObject
{
    const char* name;
    NiPointer<NiTimeController> controllers;
    NiExtraDataContainer* extra;
};

class NiAVObject : public NiObjectNET
{
public:
    const NiBound& GetWorldBound() const { return m_kWorldBound; }

private:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
};

class ImageSpaceModifierInstance : public NiObject
{
public:
    virtual ~ImageSpaceModifierInstance();

protected:
    ImageSpaceModifierInstance(float strength, NiAVObject* target)
        : fStrength(strength), spTarget(target), fAge(0.0f), flags(0)
    {}

private:
    float fStrength;
    NiPointer<NiAVObject> spTarget;
    float fAge;
    uint32_t flags;
};

class __declspec(novtable) ImageSpaceModifierInstanceTemp : public ImageSpaceModifierInstance
{
protected:
    ImageSpaceModifierInstanceTemp(float strength, NiAVObject* target, float duration)
        : ImageSpaceModifierInstance(strength, target), fDuration(duration)
    {}

private:
    float fDuration;
};

class ImageSpaceModData
{
public:
    struct DepthOfField
    {
        float strength, distance, range, vignetteRadius, vignetteStrength, mode;
    };

    float fadeAmount, fadeR, fadeG, fadeB;
    float blurRadius, doubleVisionStrength;
    float radiusBlurStrength, radiusBlurRampUp, radiusBlurStart, radiusBlurRampDown, radiusBlurDownStart;
    float radiusBlurCenterX, radiusBlurCenterY;
    DepthOfField depthOfField;
    float motionBlurStrength;
};

class ImageSpaceManager
{
public:
    static void GetRadialBlurCenterFromWorldBound(const NiBound& bound, NiPoint2& center);
};

class ImageSpaceModifierInstanceRB : public ImageSpaceModifierInstanceTemp
{
public:
    ImageSpaceModifierInstanceRB(float afStrength, NiAVObject* apTarget, float afDuration, float afRampup,
        float afStart, float afRampdown, float afDownStart, const NiPoint2& aCenter);
    virtual ~ImageSpaceModifierInstanceRB();

private:
    ImageSpaceModData kData;
};

// src: PC_PDB_2019 0x1403979a0
ImageSpaceModifierInstanceRB::ImageSpaceModifierInstanceRB(float afStrength, NiAVObject* apTarget, float afDuration,
    float afRampup, float afStart, float afRampdown, float afDownStart, const NiPoint2& aCenter)
    : ImageSpaceModifierInstanceTemp(afStrength, apTarget, afDuration), kData()
{
    NiPoint2 kparams;
    if (apTarget)
        ImageSpaceManager::GetRadialBlurCenterFromWorldBound(apTarget->GetWorldBound(), kparams);

    kData.radiusBlurStrength = afStrength;
    kData.radiusBlurStart = afStart;
    kData.radiusBlurRampUp = afRampup;
    kData.radiusBlurRampDown = afRampdown;
    kData.radiusBlurDownStart = afDownStart;
    kData.radiusBlurCenterX = aCenter.x;
    kData.radiusBlurCenterY = aCenter.y;
}
}   // namespace f4m_1403979a0

// @f4 0x140397b70
namespace f4m_140397b70 {
extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Allocator DAT_1438cc980;
inline void* Allocate(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);return DAT_1438cc980.FUN_141b0efd0(n,0,false);}
extern __declspec(thread) unsigned DAT_146a8c9c0;struct MemoryContext{unsigned old;MemoryContext(unsigned n):old(DAT_146a8c9c0){DAT_146a8c9c0=n;}~MemoryContext(){DAT_146a8c9c0=old;}};
class NiPoint2{public:float x,y;NiPoint2():x(0),y(0){}};class NiAVObject;
class ImageSpaceModifierInstanceRB{public:virtual void Delete(unsigned);virtual void Release();long refs;unsigned unk0c;unsigned long long unk10;unsigned long long unk18;unsigned long long unk20;unsigned long long unk28;unsigned long long unk30;unsigned long long unk38;unsigned long long unk40;unsigned long long unk48;unsigned long long unk50;unsigned long long unk58;unsigned long long unk60;unsigned long long unk68;unsigned long long unk70;unsigned long long unk78;
ImageSpaceModifierInstanceRB(float,NiAVObject*,float,float,float,float,float,const NiPoint2&);static void* operator new(size_t n){return Allocate(n);}static ImageSpaceModifierInstanceRB* Trigger(float,float,float,float,float,NiAVObject*,float);
void Add(){_InterlockedIncrement(&refs);}void Drop(){if(!_InterlockedDecrement(&refs))Release();}};
struct Smart{ImageSpaceModifierInstanceRB* ptr;Smart(){}Smart(ImageSpaceModifierInstanceRB* p):ptr(p){if(p){p->Add();ptr=p;}}};
typedef BSSimpleList<Smart> List; struct Node:List{Node(ImageSpaceModifierInstanceRB* p){new(&m_item)Smart(p);m_pkNext=0;}static void* operator new(size_t n){return Allocate(n);}};
struct Manager{unsigned long long unk00;unsigned long long unk08;unsigned long long unk10;unsigned long long unk18;unsigned long long unk20;unsigned long long unk28;unsigned long long unk30;unsigned long long unk38;unsigned long long unk40;unsigned long long unk48;unsigned long long unk50;unsigned long long unk58;unsigned long long unk60;unsigned long long unk68;unsigned long long unk70;unsigned long long unk78;unsigned long long unk80;unsigned long long unk88;unsigned long long unk90;unsigned long long unk98;List list;};extern Manager* DAT_145aa4288;
// src: PC_PDB_2019 0x140397b70
ImageSpaceModifierInstanceRB* ImageSpaceModifierInstanceRB::Trigger(float strength,float rampup,float start,float rampdown,float downstart,NiAVObject* target,float duration){MemoryContext context(0x1f);ImageSpaceModifierInstanceRB* p=new ImageSpaceModifierInstanceRB(strength,target,duration,rampup,start,rampdown,downstart,NiPoint2());if(p){p->Add();List* last=&DAT_145aa4288->list;while(last->m_pkNext)last=last->m_pkNext;if(last->m_item.ptr){last->m_pkNext=new Node(p);}else{p->Add();last->m_item.ptr=p;}p->Drop();}return p;}
}   // namespace f4m_140397b70
