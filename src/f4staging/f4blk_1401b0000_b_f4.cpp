// src/f4staging/f4blk_1401b0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x1401bbe40
namespace f4m_1401bbe40 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
class MemoryManager {
protected:static void UpdateInitState(char*,unsigned int*);
public:static MemoryManager& GetSingleton(){if(DAT_1438cce00!=2)UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980),&DAT_1438cce00);return DAT_1438cc980;}
 void* Allocate(size_t,unsigned int,bool);
};
class ScopedMemoryContext {unsigned int previous;public:explicit ScopedMemoryContext(unsigned int value):previous(DAT_146a8c9c0){DAT_146a8c9c0=value;}~ScopedMemoryContext(){DAT_146a8c9c0=previous;}};
class NiPoint3 {
public:float x,y,z;
 NiPoint3(){}NiPoint3(float ax,float ay,float az):x(ax),y(ay),z(az){}
 NiPoint3 operator*(float value)const{return NiPoint3(x*value,y*value,z*value);}
};
class NiColorA {public:float r,g,b,a;};
class BSFadeNode;
template<class T>class NiPointer {public:T* m_pObject;NiPointer():m_pObject(0){}~NiPointer();};
class BGSPrimitiveBox;
class BGSPrimitive {
public:
 virtual ~BGSPrimitive();virtual void SetColor(const NiColorA&);virtual void SetRadii(const NiPoint3&);
 enum PRIMITIVE_TYPE { NONE=0,BOX=1 };
 PRIMITIVE_TYPE eType;NiPoint3 Radii;NiPointer<BSFadeNode> spNode;
 BGSPrimitive():eType(NONE){}
 static void* operator new(size_t bytes)throw(){return MemoryManager::GetSingleton().Allocate(bytes,0,false);}
 static BGSPrimitiveBox* CreateBox(const NiPoint3& aSize,const NiColorA& aColor);
};
class BGSPrimitiveBox:public BGSPrimitive {public:BGSPrimitiveBox(){eType=BOX;}};
// src: PC_PDB_2019 0x1401bbe40
BGSPrimitiveBox* BGSPrimitive::CreateBox(const NiPoint3& aSize,const NiColorA& aColor) {
 ScopedMemoryContext context(29);
 BGSPrimitiveBox* box=new BGSPrimitiveBox();
 NiPoint3 size=aSize*0.5f;
 box->eType=BOX;
 box->SetRadii(size);
 box->SetColor(aColor);
 return box;
}

}   // namespace f4m_1401bbe40
