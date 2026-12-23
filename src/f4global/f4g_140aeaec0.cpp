#include "BSTArray.h"
#include "BSSpinLock.h"
class BSReadWriteLock {
public:unsigned int writerThread,lockState;
 void LockForRead();void LockForWrite();void UnlockRead();void UnlockWrite();
};
template<class T>struct BSAutoReadLockPolicy {static void Lock(T& lock){lock.LockForRead();}static void Unlock(T& lock){lock.UnlockRead();}};
template<class T>struct BSAutoWriteLockPolicy {static void Lock(T& lock){lock.LockForWrite();}static void Unlock(T& lock){lock.UnlockWrite();}};
template<int N>class BSTAlignedHeapArrayAllocator {public:class Allocator;};
template<int N>class BSTAlignedHeapArrayAllocator<N>::Allocator {public:void* data;unsigned int capacity;};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:T& operator[](unsigned int index)const{return static_cast<T*>(this->data)[index];}
 void Clear(){if(this->data)this->size=0;}
};
struct UIShaderFXInfo;
struct RenderInterfacePass;
namespace Interface3D {
class Renderer {
public:
 BSTArray<UIShaderFXInfo,BSTAlignedHeapArrayAllocator<16>::Allocator> ColorFXInfosA,BackgroundFXInfosA;
 BSReadWriteLock CachedQuadsLock;
 float ClearColor[4];float OpacityAlpha;
 bool bEnabled,_Offscreen3DEnabled,bHideScreenWhenDisabled,bUsePremultAlpha,bClearRenderTarget,bClearDepthStencilMainScreen,bClearDepthStencilOffscreen,bPostAA;
private:
 friend struct ::RenderInterfacePass;
 void RenderPrepassesAndMenus();void RenderMain(unsigned int);
};
template<class F>unsigned int EnumerateRenderersT(const F& arFn,bool abEnabledOnly);
}
extern BSReadWriteLock DAT_145a66b50;
extern BSTArray<Interface3D::Renderer*> DAT_145a66b58;
// Reasoned callback name for the PC_PDB_2019 lambda in Interface3DRenderer.cpp.
struct RenderInterfacePass {
 unsigned int passFlags;bool postAA;
 void operator()(Interface3D::Renderer* renderer)const {
  if(renderer->bPostAA==postAA) {
   if(renderer->bEnabled){renderer->RenderPrepassesAndMenus();renderer->RenderMain(passFlags);}
   BSAutoLock<BSReadWriteLock,BSAutoWriteLockPolicy> lock(renderer->CachedQuadsLock);
   renderer->ColorFXInfosA.Clear();renderer->BackgroundFXInfosA.Clear();
  }
 }
};
// src: PC_PDB_2019 0x140aeaec0
template<>unsigned int Interface3D::EnumerateRenderersT<RenderInterfacePass>(const RenderInterfacePass& arFn,bool abEnabledOnly) {
 BSAutoLock<BSReadWriteLock,BSAutoReadLockPolicy> lock(DAT_145a66b50);
 unsigned int visited=0;
 for(unsigned int index=0;index<DAT_145a66b58.size;++index) {
  if(!abEnabledOnly||DAT_145a66b58[index]->bEnabled){arFn(DAT_145a66b58[index]);++visited;}
 }
 return visited;
}

