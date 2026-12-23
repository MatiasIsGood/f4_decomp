// src/f4staging/f4blk_142800000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x14280f950
namespace f4m_14280f950 {
// src: PC_PDB_2019 0x14280f950

extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;
class MemoryContext
{
public:
    MemoryContext(unsigned int context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
private:
    unsigned int previous;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
template<class T> class NiPointer
{
public:
    NiPointer(T* value) : ptr(value) { if (value) _InterlockedIncrement(&value->refCount); }
    T* ptr;
};
class NiLight;
class BSLight : public NiRefObject
{
public:
    virtual void SetLight(NiLight*);
    virtual bool IsShadowLight() const;
    unsigned char prefix[168];
    NiPointer<NiLight> spLight;
    unsigned char properties[177];
    bool bAmbientLight;
    unsigned char rest[30];
};
template<class T> class BSTArray
{
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
    class iterator
    {
    public:
        explicit iterator(T* p) : current(p) {}
        T& operator*() const { return *current; }
        iterator& operator++() { ++current; return *this; }
        bool operator!=(const iterator& other) const { return current != other.current; }
        T* current;
    };
    bool empty() const { return count.size == 0; }
    iterator begin() { return iterator(empty() ? 0 : static_cast<T*>(allocator.data)); }
    iterator end() { return iterator(empty() ? 0 : static_cast<T*>(allocator.data) + count.size); }
    template<class U> void Emplace(U* value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        unsigned int index = count.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != ~0u)
            new (static_cast<T*>(allocator.data) + index) T(value);
    }
};
class NiNode { public: unsigned char state[344]; };
class ShadowSceneNode : public NiNode
{
public:
    BSTArray<NiPointer<BSLight> > lLightList, lShadowLightList, lAmbientLightList;
    unsigned char sceneState[400];
    BSLight* AddQueuedLight(BSLight* apLight);
    void UpdateQueuedLight(BSLight*);
};
static_assert(sizeof(BSLight) == 400, "packet light layout");
static_assert(sizeof(ShadowSceneNode) == 816, "packet node layout");

BSLight* ShadowSceneNode::AddQueuedLight(BSLight* apLight)
{
    MemoryContext context(27);
    BSTArray<NiPointer<BSLight> >* list = &lLightList;
    if (apLight->IsShadowLight())
        list = &lShadowLightList;
    else if (apLight->bAmbientLight)
        list = &lAmbientLightList;
    auto&& it = list->begin();
    auto&& last = list->end();
    for (; it != last; ++it)
    {
        BSLight* current = (*it).ptr;
        if (current && current->spLight.ptr == apLight->spLight.ptr)
            return current;
    }
    list->Emplace(apLight);
    UpdateQueuedLight(apLight);
    return 0;
}
}   // namespace f4m_14280f950
