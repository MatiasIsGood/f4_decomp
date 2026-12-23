// src/f4staging/f4blk_140f10000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x140f15030
namespace f4m_140f15030 {
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
struct bhkBlendCollisionObject;
struct bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
struct bhkNiCollisionObject;
struct bhkRigidBody;

class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual NiRTTI const * GetRTTI() const;
    virtual NiNode const * IsNode() const;
    virtual NiNode * IsNode();
    virtual NiSwitchNode * IsSwitchNode();
    virtual BSFadeNode * IsFadeNode();
    virtual BSMultiBoundNode * IsMultiBoundNode();
    virtual BSGeometry * IsGeometry();
    virtual NiTriStrips * IsTriStrips();
    virtual BSTriShape * IsTriShape();
    virtual BSDynamicTriShape * IsDynamicTriShape();
    virtual BSSegmentedTriShape * IsSegmentedTriShape();
    virtual BSSubIndexTriShape * IsSubIndexTriShape();
    virtual NiGeometry * IsNiGeometry();
    virtual NiTriBasedGeom * IsNiTriBasedGeom();
    virtual NiTriShape * IsNiTriShape();
    virtual NiParticles * IsParticlesGeom();
    virtual NiParticleSystem * IsParticleSystem();
    virtual BSLines * IsLinesGeom();
    virtual NiLight * IsLight();
    virtual bhkNiCollisionObject * IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject * IsBhkBlendCollisionObject();
    virtual bhkRigidBody * IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint * IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject * IsbhkNPCollisionObject();
    virtual NiObject * CreateClone(NiCloningProcess & __formal);
    virtual void LinkObject(NiStream & __formal);
    virtual void unresolved_vfunc_28();
    virtual bool RegisterStreamables(NiStream & stream);
    virtual void SaveBinary(NiStream & __formal);
    virtual bool IsEqual(NiObject * pObject);
    virtual void ProcessClone(NiCloningProcess & kCloning);
    virtual unsigned int GetBlockAllocationSize() const;
    virtual void PostLinkObject(NiStream & __formal);
    virtual NiRTTI const * GetStreamableRTTI() const;
    virtual void SetGroup(NiObjectGroup * __formal);
    virtual NiObjectGroup * GetGroup() const;
    virtual NiControllerManager * IsNiControllerManager();
    virtual void unresolved_vfunc_39();
};
class NiAVObject;
class TESObjectCELL;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
enum TEMP_EFFECT_TYPE { TEMP_EFFECT_PARTICLE = 4 };

// src: PC_PDB_2019 0x140f15030
class BSTempEffect : public NiObject {
public:
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual bool Update(float);
    virtual NiAVObject* Get3D() const;
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual bool GetClearWhenCellIsUnloaded() const;
    virtual TEMP_EFFECT_TYPE GetType() const;

    float fLifetime;
    TESObjectCELL* pCell;
    float fAge;
    bool bInitialized;
    unsigned uiEffectID;
};

class NiAVObject : public NiObject {
public:
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void unresolved_vfunc_44();
    virtual void SetAppCulled(bool);
};

template<class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* object) : m_pObject(object) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

class NiPoint4 { public: float x, y, z, w; };
class NiMatrix3 { public: NiPoint4 m_pEntry[3]; };
class BGSParticleObjectCloneTask;
class BSTempEffectParticle : public BSTempEffect {
public:
    NiPointer<NiAVObject> spParticleObject;
    NiPointer<BGSParticleObjectCloneTask> spCloneTask;
    void* ModelHandle;
    NiPointer<NiNode> spParentNode;
    NiMatrix3 Rotation;
    NiPoint3 Position;
    float fScale;
    unsigned uiFlags;
    NiPointer<NiAVObject> spFollowObject;
};

extern "C" void FUN_140d24370(const NiPointer<BSTempEffect>& effect);

namespace BSContainer { enum ForEachResult { Stop, Continue, SkipChildren }; }

class ParticlePredicate {
public:
    NiAVObject* const& followObject;
    BSContainer::ForEachResult operator()(const NiPointer<BSTempEffect>& entry, bool& remove) const {
        BSTempEffectParticle* particle = entry.m_pObject->GetType() == TEMP_EFFECT_PARTICLE
            ? static_cast<BSTempEffectParticle*>(entry.m_pObject) : 0;
        if (particle && particle->spFollowObject.m_pObject == followObject) {
            if (particle->spParticleObject.m_pObject)
                particle->spParticleObject.m_pObject->SetAppCulled(true);
            particle->pCell = 0;
            FUN_140d24370(particle);
            remove = true;
        }
        return BSContainer::Continue;
    }

};

template<class T> class BSTArrayConstIterator {
public:
    const T* pCurrent;
    // src: PDB 1.10.155, destructor at 0x140185e50
    ~BSTArrayConstIterator() {}
    explicit BSTArrayConstIterator(const T* p) : pCurrent(p) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : pCurrent(other.pCurrent) {}
    bool operator!=(const BSTArrayConstIterator& other) const { return pCurrent != other.pCurrent; }
};

template<class T> class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    // src: PDB 1.10.155, destructor at 0x140185e80
    ~BSTArrayIterator() {}
    explicit BSTArrayIterator(T* p) : BSTArrayConstIterator<T>(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : BSTArrayConstIterator<T>(other) {}
    const BSTArrayIterator& operator=(const BSTArrayIterator& other) {
        pCurrent = other.pCurrent;
        return *this;
    }
    T& operator*() const { return *const_cast<T*>(pCurrent); }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    T* buffer() { return static_cast<T*>(data); }
    iterator at(unsigned index) {
        if (size == 0)
            return iterator(0);
        return iterator(buffer() + index);
    }
    iterator begin() { return iterator(size == 0 ? 0 : buffer()); }
    iterator end() { return iterator(size == 0 ? 0 : buffer() + size); }
    void Remove(unsigned index, unsigned count);
    iterator RemoveAt(iterator pos) {
        unsigned index = static_cast<unsigned>(pos.pCurrent - buffer());
        Remove(index, 1);
        return at(index);
    }
    iterator RemoveFast(iterator pos) {
        unsigned index = static_cast<unsigned>(pos.pCurrent - buffer());
        unsigned tail = size - index - 1;
        unsigned count = tail < 1 ? tail : 1;
        buffer()[index].~T();
        MoveItems(data, index, size - count, count, sizeof(T));
        --size;
        return at(index);
    }
    template<class Predicate> void ConditionalRemove(const Predicate&, bool);
};

// src: PC_PDB_2019 0x140f15030
template<> template<>
void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ConditionalRemove(
    const ParticlePredicate& aFunctor, bool abRemoveFast) {
    iterator curr = begin();
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (result == BSContainer::Continue && curr != end()) {
        bool remove = false;
        result = aFunctor(*curr, remove);
        if (remove) {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        } else {
            ++curr;
        }
    }
}
}   // namespace f4m_140f15030

// @f4 0x140f158e0
namespace f4m_140f158e0 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(this->data)[auiIndex + i].~T();
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator curr = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (curr != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*curr, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    curr = RemoveFast(curr);
                else
                    curr = RemoveAt(curr);
            }
            else
            {
                ++curr;
            }
        }
    }

};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiRTTI;
class NiStream;
class NiCloningProcess;
class TESObjectCELL;

// The scene-graph object base. Slots the shared map names carry their names; the rest are unresolved placeholders that
// only keep the vftable order (40 slots, counted from the game's NiObject vftable 0x142e142c8).
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;   // slot 2
    virtual void UnresolvedSlot3();
    virtual void UnresolvedSlot4();
    virtual void UnresolvedSlot5();
    virtual void UnresolvedSlot6();
    virtual void UnresolvedSlot7();
    virtual void UnresolvedSlot8();
    virtual void UnresolvedSlot9();
    virtual void UnresolvedSlot10();
    virtual void UnresolvedSlot11();
    virtual void UnresolvedSlot12();
    virtual void UnresolvedSlot13();
    virtual void UnresolvedSlot14();
    virtual void UnresolvedSlot15();
    virtual void UnresolvedSlot16();
    virtual void UnresolvedSlot17();
    virtual void UnresolvedSlot18();
    virtual void UnresolvedSlot19();
    virtual void UnresolvedSlot20();
    virtual void UnresolvedSlot21();
    virtual void UnresolvedSlot22();
    virtual void UnresolvedSlot23();
    virtual void UnresolvedSlot24();
    virtual void UnresolvedSlot25();
    virtual void UnresolvedSlot26();
    virtual void UnresolvedSlot27();
    virtual void UnresolvedSlot28();
    virtual bool RegisterStreamables(NiStream& arStream);   // slot 29
    virtual void SaveBinary(NiStream& arStream);   // slot 30
    virtual bool IsEqual(NiObject* apObject);   // slot 31
    virtual void ProcessClone(NiCloningProcess& arCloning);   // slot 32
    virtual void UnresolvedSlot33();
    virtual void UnresolvedSlot34();
    virtual const NiRTTI* GetStreamableRTTI() const;   // slot 35
    virtual void UnresolvedSlot36();
    virtual void UnresolvedSlot37();
    virtual void UnresolvedSlot38();
    virtual void UnresolvedSlot39();
};

// A temporary effect placed in a cell. Its new slots in the order of the game's vftable 0x142cfcf68 (Update, SaveGame and
// LoadGame are named there; the others are the community names for that order). Only the members used here.
class BSTempEffect : public NiObject
{
public:
    virtual void Initialize();   // slot 40
    virtual void Attach();   // slot 41
    virtual void Detach();   // slot 42
    virtual bool Update(float afTime);   // slot 43
    virtual void* Get3D() const;   // slot 44
    virtual bool GetManagerHandlesSaveLoad() const;   // slot 45
    virtual bool GetClearWhenCellIsUnloaded() const;   // slot 46

    float fLifetime;   // 0x10
    TESObjectCELL* pCell;   // 0x18
};

// Queues an effect for the temp-effect cleanup (it tests the pointer itself).
void FUN_140d24370(const NiPointer<BSTempEffect>& arspEffect);

// Picks the effects of one cell: it unhooks them from the cell and says whether they go with it.
// src: PC_PDB_2019 (RemoveMatchingCellFunctor, in an anonymous namespace of the source file; member name inferred)
struct RemoveMatchingCellFunctor
{
    bool operator()(BSTempEffect* apEffect) const
    {
        if (apEffect->pCell != pCell)
            return false;
        apEffect->pCell = 0;
        return apEffect->GetClearWhenCellIsUnloaded();
    }

    TESObjectCELL* pCell;
};

// The functor ClearEffectsIf<RemoveMatchingCellFunctor> (0x140f14c90) passes: it drops the effects the cell functor picks
// (and empty slots), queueing the dropped effects for cleanup.
// src: PC_PDB_2019 (<lambda_d8d3e44b2bc95c132638f1d5ee33569c>; capture name inferred)
struct lambda_d8d3e44b2bc95c132638f1d5ee33569c
{
    BSContainer::ForEachResult operator()(const NiPointer<BSTempEffect>& arspEffect, bool& abShouldDelete) const
    {
        abShouldDelete = !arspEffect || rFunctor(arspEffect);
        if (abShouldDelete && arspEffect)
            FUN_140d24370(arspEffect);
        return BSContainer::kContinue;
    }

    RemoveMatchingCellFunctor& rFunctor;
};

// src: PC_PDB_2019 0x140f158e0
template void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ConditionalRemove<const lambda_d8d3e44b2bc95c132638f1d5ee33569c>(
    const lambda_d8d3e44b2bc95c132638f1d5ee33569c& aFunctor, bool abRemoveFast);
}   // namespace f4m_140f158e0
