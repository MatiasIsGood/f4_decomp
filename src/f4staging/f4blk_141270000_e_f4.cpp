// src/f4staging/f4blk_141270000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <memory>

// @f4 0x14127e120
namespace f4m_14127e120 {
class MemoryManager { protected: static void UpdateInitState(char*,unsigned*); public: static MemoryManager& Get(); void* Allocate(size_t,unsigned,bool); };
extern MemoryManager DAT_1438cc980; extern unsigned DAT_1438cce00;
inline MemoryManager& MemoryManager::Get() { if(DAT_1438cce00 != 2) UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980),&DAT_1438cce00); return DAT_1438cc980; }
namespace Scaleform { namespace GFx { class Value {}; } }
class BSGFxDisplayObject { public: virtual ~BSGFxDisplayObject(); char objectState[72]; };
template<class E> class BSTEventSink { public: virtual ~BSTEventSink(); };
struct ApplyColorUpdateEvent;
class BSTValueEventSink_DirectionalHitIndicatorResultEvent { public: BSTValueEventSink_DirectionalHitIndicatorResultEvent(); char eventState[56]; };
class HUDComponentBase : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    static void* operator new(size_t n) throw() { return MemoryManager::Get().Allocate(n,0,false); }
    static void operator delete(void*);
    char componentState[184];
};
class FlashDirectionalHitIndicators : public HUDComponentBase { public: FlashDirectionalHitIndicators(const Scaleform::GFx::Value&,const char*); };
class DirectionalHitIndicators : public FlashDirectionalHitIndicators {
    BSTValueEventSink_DirectionalHitIndicatorResultEvent sink;
public: DirectionalHitIndicators(const Scaleform::GFx::Value& parent,const char* member):FlashDirectionalHitIndicators(parent,member) {} virtual ~DirectionalHitIndicators();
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
// src: PC_PDB_2019 0x14127e120
template<> void HUDMenu::AddHUDObject<DirectionalHitIndicators>(const char* member) {
    const Scaleform::GFx::Value& parent = root->value;
    {
        std::unique_ptr<HUDComponentBase> widget(new DirectionalHitIndicators(parent,member));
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
}   // namespace f4m_14127e120

// @f4 0x14127e2a0
namespace f4m_14127e2a0 {
class MemoryManager { protected: static void UpdateInitState(char*,unsigned*); public: static MemoryManager& Get(); void* Allocate(size_t,unsigned,bool); };
extern MemoryManager DAT_1438cc980; extern unsigned DAT_1438cce00;
inline MemoryManager& MemoryManager::Get() { if(DAT_1438cce00 != 2) UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980),&DAT_1438cce00); return DAT_1438cc980; }
namespace Scaleform { namespace GFx { class Value {}; } }
class BSGFxDisplayObject { public: virtual ~BSGFxDisplayObject(); char objectState[72]; };
template<class E> class BSTEventSink { public: virtual ~BSTEventSink(); };
struct ApplyColorUpdateEvent;
class BSTValueEventSink_ExplosiveIndicatorResultEvent { public: BSTValueEventSink_ExplosiveIndicatorResultEvent(); char eventState[56]; };
class HUDComponentBase : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    static void* operator new(size_t n) throw() { return MemoryManager::Get().Allocate(n,0,false); }
    static void operator delete(void*);
    char componentState[184];
};
class FlashExplosiveIndicators : public HUDComponentBase { public: FlashExplosiveIndicators(const Scaleform::GFx::Value&,const char*); };
class ExplosiveIndicators : public FlashExplosiveIndicators {
    BSTValueEventSink_ExplosiveIndicatorResultEvent sink;
public: ExplosiveIndicators(const Scaleform::GFx::Value& parent,const char* member):FlashExplosiveIndicators(parent,member) {} virtual ~ExplosiveIndicators();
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
// src: PC_PDB_2019 0x14127e2a0
template<> void HUDMenu::AddHUDObject<ExplosiveIndicators>(const char* member) {
    const Scaleform::GFx::Value& parent = root->value;
    {
        std::unique_ptr<HUDComponentBase> widget(new ExplosiveIndicators(parent,member));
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
}   // namespace f4m_14127e2a0
