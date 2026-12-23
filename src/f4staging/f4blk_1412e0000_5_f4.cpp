// src/f4staging/f4blk_1412e0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1412e5b40
namespace f4m_1412e5b40 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
class ActiveEffect:public BSIntrusiveRefCounted {public:virtual ~ActiveEffect();unsigned char omittedMembers[128];unsigned short usUniqueID;};struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {
 T* pPtr;
public:
 T* get()const{return pPtr;}
 BSTSmartPointer& operator=(T* next){T* old=pPtr;if(next!=old){if(next)_InterlockedIncrement(reinterpret_cast<long*>(&next->uiRefCount));pPtr=next;if(old&&_InterlockedDecrement(reinterpret_cast<long*>(&old->uiRefCount))==0)delete old;}return *this;}
 bool operator!()const{return pPtr==0;}
};
template<class T> class BSTArrayConstIterator {
protected: const T* pCurrent;
public:
    explicit BSTArrayConstIterator(const T* value=0):pCurrent(value){}
    BSTArrayConstIterator(const BSTArrayConstIterator& other):pCurrent(other.pCurrent){}
    ~BSTArrayConstIterator() {}
    const T& operator*()const{return *pCurrent;}
    BSTArrayConstIterator& operator++(){++pCurrent;return *this;}
    bool operator!=(const T* last)const{return pCurrent!=last;}
};
template<class T> class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    explicit BSTArrayIterator(T* value=0):BSTArrayConstIterator<T>(value){}
    BSTArrayIterator(const BSTArrayIterator& other):BSTArrayConstIterator<T>(other){}
    ~BSTArrayIterator() {}
    T& operator*()const{return const_cast<T&>(*this->pCurrent);}
    BSTArrayIterator& operator++(){++this->pCurrent;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayIterator<T> begin(){return BSTArrayIterator<T>(size==0?0:static_cast<T*>(this->data));}
 T* end(){if(size==0)return 0;return static_cast<T*>(this->data)+size;}
 BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(F&);
};
namespace GameScript {namespace {
class FindActiveEffectFunctor {
public:unsigned short usEffectID;BSTSmartPointer<ActiveEffect> spEffect;
 BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect>& entry) {
  ActiveEffect* effect=entry.get();
  if(effect&&effect->usUniqueID==usEffectID)spEffect=effect;
  return static_cast<BSContainer::ForEachResult>(!spEffect);
 }
};
}}
namespace BSContainer {
template<class Iterator,class End,class F>inline ForEachResult ForEach(Iterator& current,const End& finish,F& functor) {
 ForEachResult result=Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=Continue)break;}
 return result;
}
}
// src: PC_PDB_2019 0x1412e5b40
template<>
template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<GameScript::FindActiveEffectFunctor>(GameScript::FindActiveEffectFunctor& functor) {
 BSTArrayIterator<BSTSmartPointer<ActiveEffect> > current=begin();BSTSmartPointer<ActiveEffect>* finish=end();
 return BSContainer::ForEach(current,finish,functor);
}


}   // namespace f4m_1412e5b40
