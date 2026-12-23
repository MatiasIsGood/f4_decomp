// src/f4staging/f4blk_140f70000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140f71b00
namespace f4m_140f71b00 {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct Container {
    char field_00[0x40];
    ElementList list;
    char field_58[0x70];
    BSSpinLock lock;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
uint32_t FUN_1408213b0(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~TagScope() { DAT_146a8c9c0 = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void FUN_140f71b00(Container* container, void* context)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&container->lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < container->list.base.size && result == 1; ++index)
            result = FUN_1408213b0(context, &container->list.begin()[index]);
    }
}
}   // namespace f4m_140f71b00

// @f4 0x140f71da0
namespace f4m_140f71da0 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class TESForm {public:virtual ~TESForm();void* SourceFiles;unsigned int formFlags,formID;unsigned short inGameFlags;unsigned char formType;};
class TESBoundObject:public TESForm {};
class TBO_InstanceData;
struct BGSObjectInstance {TESBoundObject* object;TBO_InstanceData* instanceData;};
class BGSEquipSlot;
struct BGSEquipIndex {unsigned int value;};
class EquippedItemData;
class EquippedWeaponData {
public:unsigned int AttackState()const{return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this)+56);}
};
template<class T>class NiPointer {public:T* object;};
class EquippedItem {public:BGSObjectInstance Item;const BGSEquipSlot* pEquipSlot;BGSEquipIndex EquipIndex;NiPointer<EquippedItemData> spData;};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}const T* operator->()const{return item;}
 bool operator!=(const T* end)const{return item!=end;}BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
};
struct AttackStateResult {
 bool& found;
 BSContainer::ForEachResult operator()(const EquippedItemData* data)const {
  unsigned int state=reinterpret_cast<const EquippedWeaponData*>(data)->AttackState();
  found=found||(state>=1&&state<=6);
  return state!=0&&state>=15&&state<=17?BSContainer::Stop:BSContainer::Continue;
 }
};
struct EquippedAttackVisitor {
 AttackStateResult& result;
 BSContainer::ForEachResult operator()(const EquippedItem& item)const{return result(item.spData.object);}
};
class AIProcess {public:template<class F>BSContainer::ForEachResult ForEachEquippedItem(unsigned char,const F&)const;};
BSSpinLock* FUN_140e7ace0(const AIProcess*);
const BSTArray<EquippedItem>* FUN_140e7ad00(const AIProcess*);
// src: PC_PDB_2019 0x140f71da0
// src: reasoned names for attack-state visitor captures
template<>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<EquippedAttackVisitor>(unsigned char aeFormType,const EquippedAttackVisitor& arFunctor)const {
 BSAutoLock<BSSpinLock> lock(FUN_140e7ace0(this));
 const BSTArray<EquippedItem>* items=FUN_140e7ad00(this);
 BSContainer::ForEachResult result=BSContainer::Continue;
 if(items){
  BSTArrayConstIterator<EquippedItem> current=items->begin();const EquippedItem* end=items->end();
  for(;current!=end;++current){
   if(current->Item.object->formType==aeFormType){if(arFunctor(*current)==BSContainer::Stop){result=BSContainer::Stop;break;}}
  }
 }
 return result;
}



}   // namespace f4m_140f71da0
