// src/f4staging/f4blk_1407d0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1407df1d0
namespace f4m_1407df1d0 {
class TESWaterObject; class TESWaterReflections; class TESWaterNormals; class TESWaterDisplacement;
class TESWaterForm; class TESObjectCELL; class TESWorldSpace; class BSFixedString;
class NiAVObject; class NiNode; class BSMultiBoundAABB;
class NiPoint2 {public:float x,y;};
class NiPlane {public:NiPoint3 m_kNormal;float m_fConstant;};

class NiRefObject
{
public:
 virtual ~NiRefObject();
 virtual void DeleteThis();
 void IncRefCount(){_InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));}
 void DecRefCount(){const unsigned int newRefCount=_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));if(newRefCount==0)DeleteThis();}
 unsigned int m_uiRefCount;
};
template<class T>class NiPointer
{
public:
 NiPointer():m_pObject(0){}
 NiPointer(T* object):m_pObject(object){if(object)object->IncRefCount();}
 NiPointer(const NiPointer& other):m_pObject(other.m_pObject){if(m_pObject)m_pObject->IncRefCount();}
 template<class U>NiPointer(const NiPointer<U>& other):m_pObject(other.m_pObject){if(m_pObject)m_pObject->IncRefCount();}
 ~NiPointer(){T* object=m_pObject;if(object)object->DecRefCount();}
 void reset(){T* old=m_pObject;if(old){m_pObject=0;old->DecRefCount();}}
 T* m_pObject;
};

template<class T,class Allocator=BSTArrayHeapAllocator>class BSTArray:public Allocator,public BSTArrayBase
{
public:
 T& operator[](unsigned int index){return static_cast<T*>(this->data)[index];}
 const T& operator[](unsigned int index)const{return static_cast<const T*>(this->data)[index];}
 void DestructItems(unsigned int index,unsigned int count)
 {
  for(unsigned int i=0;i<count;++i)(*this)[index+i].~T();
 }
 void RemoveFast(unsigned int index,unsigned int count)
 {
  unsigned int numToMove=count;
  const unsigned int remaining=this->size-index-count;
  if(remaining<numToMove)numToMove=remaining;
  this->DestructItems(index,count);
  this->MoveItems(this->data,index,this->size-numToMove,numToMove,sizeof(T));
  this->size-=count;
 }
};
template<>void BSTArray<NiPointer<TESWaterDisplacement>,BSTArrayHeapAllocator>::RemoveFast(unsigned int,unsigned int);

class NiObject:public NiRefObject {};
class NiObjectNET:public NiObject {};
class NiAVObject:public NiObjectNET
{
public:
 virtual void ReservedSceneVirtual02();
 virtual void ReservedSceneVirtual03();
 virtual void ReservedSceneVirtual04();
 virtual void ReservedSceneVirtual05();
 virtual void ReservedSceneVirtual06();
 virtual void ReservedSceneVirtual07();
 virtual void ReservedSceneVirtual08();
 virtual void ReservedSceneVirtual09();
 virtual void ReservedSceneVirtual10();
 virtual void ReservedSceneVirtual11();
 virtual void ReservedSceneVirtual12();
 virtual void ReservedSceneVirtual13();
 virtual void ReservedSceneVirtual14();
 virtual void ReservedSceneVirtual15();
 virtual void ReservedSceneVirtual16();
 virtual void ReservedSceneVirtual17();
 virtual void ReservedSceneVirtual18();
 virtual void ReservedSceneVirtual19();
 virtual void ReservedSceneVirtual20();
 virtual void ReservedSceneVirtual21();
 virtual void ReservedSceneVirtual22();
 virtual void ReservedSceneVirtual23();
 virtual void ReservedSceneVirtual24();
 virtual void ReservedSceneVirtual25();
 virtual void ReservedSceneVirtual26();
 virtual void ReservedSceneVirtual27();
 virtual void ReservedSceneVirtual28();
 virtual void ReservedSceneVirtual29();
 virtual void ReservedSceneVirtual30();
 virtual void ReservedSceneVirtual31();
 virtual void ReservedSceneVirtual32();
 virtual void ReservedSceneVirtual33();
 virtual void ReservedSceneVirtual34();
 virtual void ReservedSceneVirtual35();
 virtual void ReservedSceneVirtual36();
 virtual void ReservedSceneVirtual37();
 virtual void ReservedSceneVirtual38();
 virtual void ReservedSceneVirtual39();
 virtual void ReservedSceneVirtual40();
 virtual void ReservedSceneVirtual41();
 virtual void ReservedSceneVirtual42();
 virtual void ReservedSceneVirtual43();
 virtual void ReservedSceneVirtual44();
 virtual void SetAppCulled(bool);
};
class NiNode:public NiAVObject
{
public:
 virtual void ReservedNodeVirtual46();
 virtual void ReservedNodeVirtual47();
 virtual void ReservedNodeVirtual48();
 virtual void ReservedNodeVirtual49();
 virtual void ReservedNodeVirtual50();
 virtual void ReservedNodeVirtual51();
 virtual void ReservedNodeVirtual52();
 virtual void ReservedNodeVirtual53();
 virtual void ReservedNodeVirtual54();
 virtual void ReservedNodeVirtual55();
 virtual void ReservedNodeVirtual56();
 virtual void ReservedNodeVirtual57();
 virtual void ReservedNodeVirtual58();
 virtual void ReservedNodeVirtual59();
 virtual void ReservedNodeVirtual60();
 virtual void DetachChild(NiAVObject*);
};
class TESWaterReflections:public NiRefObject {};
class TESWaterNormals:public NiRefObject {};
class TESWaterDisplacement:public NiRefObject
{
public:
 void* spWaterMaterial;
 TESWaterForm* pWaterType;
 float fHeight;
 unsigned int uiStencilBit;
 unsigned char ucFlags;
 NiPointer<NiAVObject> spDisplacementGeometry;
};
class TESWaterObject:public NiRefObject
{
public:
 NiPlane kWaterPlane;
 NiPointer<NiAVObject> spWaterObject,spWaterRipplesObject;
 TESWaterForm* pWaterType;
 NiPointer<TESWaterReflections> spWaterReflections;
 NiPointer<TESWaterNormals> spWaterNormals;
 NiPointer<TESWaterDisplacement> spWaterDisplacement;
 BSTArray<NiPointer<BSMultiBoundAABB> > MultiBoundShapeA;
 unsigned char ucFlags;
};
class NiObjectGarbage
{
public:static bool Add(const NiPointer<NiRefObject>&);
};

template<class T>class BSTSingletonSDMOpStaticBuffer;
template<class T,template<class>class Op>class BSTSingletonSDM
{
public:unsigned char unk00;
};
class TESWaterSystem:public BSTSingletonSDM<TESWaterSystem,BSTSingletonSDMOpStaticBuffer>
{
public:
 BSFixedString* pTag;
 int iAccumulationCount,iGlobalGetWaterGeometryCount;
 BSTArray<NiPointer<TESWaterObject> > WaterObjects;
 BSTArray<NiPointer<TESWaterReflections> > WaterReflections;
 BSTArray<NiPointer<TESWaterNormals> > WaterNormals;
 BSTArray<NiPointer<TESWaterDisplacement> > WaterDisplacements;
 float fBlendTimer;
 NiPoint2 fLastDisplaceOffset;
 NiPointer<NiNode> spWaterRoot;
 TESWaterForm* pCurrentWaterType;
 unsigned int uiNumExteriorReflectionsAllowed,uiNumInteriorReflectionsAllowed;
 TESWorldSpace* pCustomWorldSpace;
 bool bWaterEnabled;
 int iLODWaterObjects;
 bool bUnderWater,bPartiallyUnderWater,bWaterVisible;
 unsigned int iLastFrameCounter;
 float fCameraWaterHeight;
 bool bForceWaterUpdate,bDisplayWaterSoundPlacement,bForceWaterSettings,bWaterRipplesEnabled,bClearDisplacementSimulation;
 int iMaxActorDisplacement,iActiveWaterGroups;
 float fTimeSinceLastRipplePlaced;
 unsigned __int64 unk0d0,unk0d8,unk0e0,unk0e8;
 unsigned __int64 unk0f0,unk0f8,unk100;
 bool bSkipNextUpdate;
 TESObjectCELL* pLastWaterCell;
 BSSpinLock WaterLock;
 NiPointer<NiAVObject> spDefaultDisplacementWaterObject;
 bool RemoveWater(NiAVObject* apWaterObj);
};
extern bool DAT_14374a5c0;

// src: PC_PDB_2019 0x1407df1d0
bool TESWaterSystem::RemoveWater(NiAVObject* apWaterObj)
{
 if(bWaterEnabled && DAT_14374a5c0)
 {
 BSAutoLock<BSSpinLock> guard(WaterLock);
 for(unsigned int index=0;index<WaterObjects.size;++index)
 {
  TESWaterObject* water=WaterObjects[index].m_pObject;
  if(water->spWaterObject.m_pObject!=apWaterObj)continue;
  if(!(water->ucFlags&4))
  {
   for(unsigned int i=0;i<WaterDisplacements.size;++i)
   {
    if(water->spWaterDisplacement.m_pObject==WaterDisplacements[i].m_pObject)
    {
     water->spWaterDisplacement.reset();
     if(WaterDisplacements[i].m_pObject->m_uiRefCount==1)
     {
      WaterDisplacements[i].m_pObject->spDisplacementGeometry.m_pObject->SetAppCulled(true);
      NiObjectGarbage::Add(WaterDisplacements[i].m_pObject);
      WaterDisplacements.RemoveFast(i,1);
     }
    }
   }
  }
  if(!(water->ucFlags&2))
  {
   for(unsigned int i=0;i<WaterReflections.size;++i)
   {
    if(water->spWaterReflections.m_pObject==WaterReflections[i].m_pObject)
    {
     water->spWaterReflections.reset();
     if(WaterReflections[i].m_pObject->m_uiRefCount==1)
     {
      NiObjectGarbage::Add(WaterReflections[i].m_pObject);
      WaterReflections.RemoveFast(i,1);
     }
     break;
    }
   }
  }
  for(unsigned int i=0;i<WaterNormals.size;++i)
  {
   if(water->spWaterNormals.m_pObject==WaterNormals[i].m_pObject)
   {
    water->spWaterNormals.reset();
    if(WaterNormals[i].m_pObject->m_uiRefCount==1)
    {
     NiObjectGarbage::Add(WaterNormals[i].m_pObject);
     WaterNormals.RemoveFast(i,1);
    }
    break;
   }
  }
  if(water->spWaterRipplesObject.m_pObject)spWaterRoot.m_pObject->DetachChild(water->spWaterRipplesObject.m_pObject);
  water->spWaterRipplesObject.reset();
  NiObjectGarbage::Add(WaterObjects[index].m_pObject);
  WaterObjects.RemoveFast(index,1);
  return true;
 }
 }
 return false;
}
static_assert(sizeof(BSTArray<NiPointer<TESWaterObject> >)==24,"Water array size");
static_assert(sizeof(TESWaterObject)==112,"Water object size");
static_assert(sizeof(TESWaterDisplacement)==56,"Displacement record size");
static_assert(sizeof(TESWaterSystem)==296,"Water system size");
static_assert(offsetof(TESWaterSystem,WaterLock)==280,"Water lock offset");
}   // namespace f4m_1407df1d0
