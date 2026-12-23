// src/f4staging/f4blk_141270000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <memory>

// @f4 0x14127f780
namespace f4m_14127f780 {
class MemoryManager { protected: static void UpdateInitState(char*,unsigned*); public: static MemoryManager& Get(); void* Allocate(size_t,unsigned,bool); };
extern MemoryManager DAT_1438cc980; extern unsigned DAT_1438cce00;
inline MemoryManager& MemoryManager::Get() { if(DAT_1438cce00 != 2) UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980),&DAT_1438cce00); return DAT_1438cc980; }
namespace Scaleform { namespace GFx { class Value {}; } }
class BSGFxDisplayObject { public: virtual ~BSGFxDisplayObject(); char objectState[72]; };
template<class E> class BSTEventSink { public: virtual ~BSTEventSink(); };
struct ApplyColorUpdateEvent;
struct LocationQueue { void* first; void** tail; void* entries[4]; unsigned count;
    LocationQueue(): first(0),tail(&first) { for(unsigned i=0;i<4;++i) entries[i]=0; count=0; }
};
class HUDComponentBase : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    static void* operator new(size_t n) throw() { return MemoryManager::Get().Allocate(n,0,false); }
    static void operator delete(void*);
    char componentState[184];
};
class FlashLocationText : public HUDComponentBase { public: FlashLocationText(const Scaleform::GFx::Value&,const char*); };
class HUDLocationText : public FlashLocationText {
    LocationQueue queue;
public: HUDLocationText(const Scaleform::GFx::Value& parent,const char* member):FlashLocationText(parent,member) {} virtual ~HUDLocationText();
};
template<unsigned N> class BSTSmallArrayHeapAllocator { public:
    unsigned capacity; union { void* heap; void* local[N / sizeof(void*)]; } storage;
    void** data() {return capacity & 0x80000000u ? storage.local : static_cast<void**>(storage.heap);}
};
struct HUDDisplayRoot { void* movie; Scaleform::GFx::Value value; };
template<class Allocator> struct WidgetArray : Allocator, BSTArrayBase {
    unsigned append(unsigned capacity) { BSTArrayAllocatorFunctor<Allocator> functor(this); return AddUninitialized(functor,capacity,sizeof(void*)); }
    void* back() { return data()[size-1]; }
};
class HUDMenu {
    char menuState[112]; WidgetArray<BSTArrayHeapAllocator> components; HUDDisplayRoot* root;
    char hudState[96]; WidgetArray<BSTSmallArrayHeapAllocator<256> > objects;
    template<class T> void AddHUDObject(const char*);
};
// src: PC_PDB_2019 0x14127f780
template<> void HUDMenu::AddHUDObject<HUDLocationText>(const char* member) {
    const Scaleform::GFx::Value& parent = root->value;
    {
        std::unique_ptr<HUDComponentBase> widget(new HUDLocationText(parent,member));
        unsigned index = objects.append(objects.capacity & 0x7fffffffu);
        void** slot = objects.data() + index;
        if (slot) new(slot) std::unique_ptr<HUDComponentBase>(std::move(widget));
    }
    void* last = objects.back();
    unsigned index = components.append(components.capacity);
    if (index != ~0u) {
        void** slot = static_cast<void**>(components.data) + index;
        if (slot) *slot = last;
    }
}
}   // namespace f4m_14127f780
