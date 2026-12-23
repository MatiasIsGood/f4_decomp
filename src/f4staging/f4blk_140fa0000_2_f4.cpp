// src/f4staging/f4blk_140fa0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140fa2f20
namespace f4m_140fa2f20 {
class TESForm
{
public:
    virtual ~TESForm();

private:
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t loadFlags;
    uint8_t formType;
    uint8_t formState;
    uint32_t changeFlags;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();

private:
    long referenceCount;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual uint32_t ProcessEvent(const Event& event, void* source);
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    virtual void Predestroy();
};

class Projectile : public TESObjectREFR
{
public:
    virtual ~Projectile();

private:
    uint8_t projectileState[0x210];
};

void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

template <class Element, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

class BarrierProjectile : public Projectile
{
public:
    virtual ~BarrierProjectile();
    void OnLeaveBarrier(uint32_t index);

private:
    struct CollisionData;
    float fWidth;
    BSTArray<CollisionData, BSTArrayHeapAllocator> CollisionDataA;
};

// src: PC_PDB_2019 0x140fa2f20
BarrierProjectile::~BarrierProjectile()
{
    while (CollisionDataA.size)
        OnLeaveBarrier(0);
    TESObjectREFR::Predestroy();
}
}   // namespace f4m_140fa2f20
