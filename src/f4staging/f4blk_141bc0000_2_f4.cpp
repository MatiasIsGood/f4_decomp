// src/f4staging/f4blk_141bc0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "NiRefObject.h"

// @f4 0x141bc2ae0
namespace f4m_141bc2ae0 {
// src: checked FO4 clone template; target RTTI identifies NiDirectionalLight. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct __declspec(align(16)) Ctor_FUN_141bb5ae0{virtual ~Ctor_FUN_141bb5ae0();void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;Ctor_FUN_141bb5ae0();void FUN_141bb57d0(Ctor_FUN_141bb5ae0*,Clone*);};struct Point{float x,y,z;Point& operator=(const Point& p){x=p.x;y=p.y;z=p.z;return *this;}Point(){}Point(float a,float b,float c):x(a),y(b),z(c){}};
struct NiDirectionalLight:Ctor_FUN_141bb5ae0{Point direction,other;NiDirectionalLight(){other=Point(0,0,0);direction=Point(1,0,0);}virtual ~NiDirectionalLight();NiDirectionalLight* FUN_141bc2ae0(Clone&);};
NiDirectionalLight* NiDirectionalLight::FUN_141bc2ae0(Clone& clone){Tag tag(0x3b);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void* memory=DAT_1438cc980.FUN_141b0efd0(sizeof(NiDirectionalLight),16,true);NiDirectionalLight* result=memory?new(memory)NiDirectionalLight:0;FUN_141bb57d0(result,&clone);result->direction=direction;return result;}
}   // namespace f4m_141bc2ae0

// @f4 0x141bc2ca0
namespace f4m_141bc2ca0 {
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initState);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

enum MEM_CONTEXT
{
    MC_DIRECTIONAL_LIGHT = 0x3b
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0x10, true);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::GetSingleton().Deallocate(memory, true);
    }
};

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    float x, y, z;
};

class NiColor
{
public:
    NiColor(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f) : r(fR), g(fG), b(fB) {}

    float r, g, b;
};

class __declspec(align(16)) NiLight : public NiObject
{
public:
    NiLight();

    unsigned char unk10[0x160];
};

class NiDirectionalLight : public NiLight
{
public:
    static NiObject* CreateObject();
    virtual ~NiDirectionalLight();

protected:
    NiDirectionalLight();

    NiPoint3 m_kWorldDir;
    NiColor kEffectColor;
};

inline NiDirectionalLight::NiDirectionalLight()
{
    m_kWorldDir.x = 1.0f;
    m_kWorldDir.y = 0.0f;
    m_kWorldDir.z = 0.0f;
}

// src: PC_PDB_2019 0x141bc2ca0
NiObject* NiDirectionalLight::CreateObject()
{
    AutoMemContext context(MC_DIRECTIONAL_LIGHT);
    return new NiDirectionalLight;
}
}   // namespace f4m_141bc2ca0
