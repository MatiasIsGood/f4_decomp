// src/f4staging/f4blk_141dc0000_5_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x141dc5ef0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141dc5ef0 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }

    // Makes room for auiCount elements in all.
    void Reserve(uint32_t auiCount)
    {
        if (auiCount > this->capacity)
            SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
    }

    // Appends a copy of arItem.
    void Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        new (&static_cast<T*>(this->data)[uiIndex]) T(arItem);
    }
};

// src: PC_PDB_2019 (BSScrapArray: a BSTArray on the scrap heap)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: Havok SDK (hknpThreadSafetyCheck)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBodyId
{
    int m_serialAndIndex;
};

// Holds a read check of the world for its scope.
class hknpReadLock
{
public:
    explicit hknpReadLock(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireReadAccess(); }
    ~hknpReadLock() { rCheck.releaseReadAccess(); }

    hknpThreadSafetyCheck& rCheck;
};

// src: Havok SDK (hknpBody, 0x90 bytes)
class hknpBody
{
public:
    char cData[0x90];
};

// src: Havok SDK (hknpWorld)
class hknpWorld
{
public:
    char cData00[0x20];
    hknpBody* m_bodies;                          // 0x20
    char cData28[0x690 - 0x28];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

// src: Havok SDK (hknpCharacterProxy contact, 0x40 bytes)
struct hknpCharacterProxyContact
{
    char cData00[0x28];
    hknpBodyId m_bodyId;   // 0x28
    char cData2C[0x40 - 0x2c];
};

// src: Havok SDK (hknpCharacterProxy)
class hknpCharacterProxy
{
public:
    char cData00[0x10];
    hknpCharacterProxyContact* m_manifold;   // 0x10
    int m_manifoldSize;                      // 0x18
};

// src: PC_PDB_2019 (bhkWorld: the game's wrapper of the Havok world)
class bhkWorld
{
public:
    char cData00[0x60];
    hknpWorld* pWorld;   // 0x60
};

// src: Havok SDK (hknpCharacterProxyListener: the proxy's callback interface, 0x10 bytes)
class hknpCharacterProxyListener
{
public:
    virtual ~hknpCharacterProxyListener();

    unsigned __int64 uiMemSizeAndRefCount;
};

// src: PC_PDB_2019 (bhkCharacterProxy: the game's holder of the Havok character proxy)
class bhkCharacterProxy
{
public:
    virtual ~bhkCharacterProxy();

    unsigned __int64 uiRefCount;            // 0x08
    hknpCharacterProxy* pCharacterProxy;    // 0x10
};

// src: PC_PDB_2019 (bhkCharacterController; vtable slots from the image: 63 SetWorldImpl, 69 GetCurrentCollisionsImpl)
class bhkCharacterController
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void SetWorldImpl(bhkWorld* apWorld);
    virtual bhkWorld* GetWorldImpl();   // the counterpart of SetWorldImpl
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();

private:
    virtual bool GetCurrentCollisionsImpl(BSScrapArray<const hknpBody*>& arColA) = 0;

protected:
    char cData008[0x450 - 0x8];
};

// src: PC_PDB_2019 (bhkCharProxyController, 0x8c0 bytes)
class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController
{
private:
    virtual bool GetCurrentCollisionsImpl(BSScrapArray<const hknpBody*>& arColA);

    char cData460[0x470 - 0x460];
    bhkCharacterProxy Proxy;   // 0x470
};

// src: PC_PDB_2019 0x141dc5ef0
bool bhkCharProxyController::GetCurrentCollisionsImpl(BSScrapArray<const hknpBody*>& arColA)
{
    hknpCharacterProxy* pProxy = Proxy.pCharacterProxy;
    hknpWorld* pHavokWorld = GetWorldImpl() ? GetWorldImpl()->pWorld : 0;
    arColA.Reserve(arColA.QSize() + pProxy->m_manifoldSize);
    if (pHavokWorld)
    {
        for (int i = 0; i < pProxy->m_manifoldSize; ++i)
        {
            hknpBodyId kBodyId = pProxy->m_manifold[i].m_bodyId;
            const hknpBody* pBody;
            {
                hknpReadLock kLock(pHavokWorld->m_threadSafetyCheck);
                pBody = &pHavokWorld->m_bodies[kBodyId.m_serialAndIndex];
            }
            arColA.Add(pBody);
        }
    }
    return true;
}
}   // namespace f4m_141dc5ef0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
