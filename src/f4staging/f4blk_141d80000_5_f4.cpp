// src/f4staging/f4blk_141d80000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"

// @f4 0x141d850a0
namespace f4m_141d850a0 {
class NiObject;
class NiCloningProcess;
class NiNode;
class BSGeometry;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    bool GetAt(K akKey, V& arValue) const
    {
        unsigned int uiHash;
        const unsigned __int64 uiKeyBits = reinterpret_cast<unsigned __int64>(akKey);
        BSCRC32::GenerateCRC(uiHash, uiKeyBits, 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t uiUnk00;
    unsigned int uiSize;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class and member names)
class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
};

// src: PC_PDB_2019 (class name).  Only the slots this function calls are named (RTTI casts).
class NiObject {
protected:
    NiObject();

public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual NiNode* IsNode();               // slot 4
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual BSGeometry* IsGeometry();       // slot 8
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);   // slot 26
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void ProcessClone(NiCloningProcess& kCloning);   // slot 32
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void PostLinkObject(NiObject* apObject);   // slot 42 (reasoned name)

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(const NiPointer& kPtr)
    {
        if (m_pObject != kPtr.m_pObject) {
            if (kPtr.m_pObject) {
                kPtr.m_pObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = kPtr.m_pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

class hknpPhysicsSystemData : public hkReferencedObject {
};
class hknpPhysicsSystem : public hkReferencedObject {
};

// src: PC_PDB_2019 (class and member names)
class bhkPhysicsSystem : public NiObject {
public:
    bhkPhysicsSystem() : ActivateOnAdd(false) {}

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }

    virtual NiObject* CreateClone(NiCloningProcess& arCloning);

    hkRefPtr<hknpPhysicsSystemData> spSystemData;
    hkRefPtr<hknpPhysicsSystem> spSystemInstance;
    bool ActivateOnAdd;
};

// src: PC_PDB_2019 (class and member names)
class bhkRagdollSystem : public bhkPhysicsSystem {
public:
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    void CopyMembers(bhkRagdollSystem* apDest, NiCloningProcess& arCloning);
};

// src: PC_PDB_2019 0x141d850a0
NiObject* bhkRagdollSystem::CreateClone(NiCloningProcess& arCloning)
{
    ScopedMemoryContext kContext(0x32);
    NiObject* pkClone = nullptr;
    arCloning.m_kCloneMap.GetAt(this, pkClone);
    if (pkClone) {
        return pkClone;
    }
    bhkRagdollSystem* pkNew = new bhkRagdollSystem;
    CopyMembers(pkNew, arCloning);
    return pkNew;
}
}   // namespace f4m_141d850a0

// @f4 0x141d85d20
namespace f4m_141d85d20 {
class hkbnpPhysicsInterface;

// Private views of the classes involved (layouts per the development-build symbols).
class hknpWorld;
class hknpRagdoll : public hkReferencedObject
{
public:
    void* pUnknown10;
    hknpWorld* m_world;  // 18 (private view)
};

class hkbnpRagdollInterface : public hkReferencedObject
{
public:
    hkbnpRagdollInterface(hkbnpPhysicsInterface* physicsInterface, hknpRagdoll* ragdoll);
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
};

class bhkWorld;
class hknpWorld
{
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    void* pUnknown1E0;
    void* pUnknown1E8;
    void* pUnknown1F0;
    void* pUnknown1F8;
    void* pUnknown200;
    void* pUnknown208;
    void* pUnknown210;
    void* pUnknown218;
    void* pUnknown220;
    void* pUnknown228;
    void* pUnknown230;
    void* pUnknown238;
    void* pUnknown240;
    void* pUnknown248;
    void* pUnknown250;
    void* pUnknown258;
    void* pUnknown260;
    void* pUnknown268;
    void* pUnknown270;
    void* pUnknown278;
    void* pUnknown280;
    void* pUnknown288;
    void* pUnknown290;
    void* pUnknown298;
    void* pUnknown2A0;
    void* pUnknown2A8;
    void* pUnknown2B0;
    void* pUnknown2B8;
    void* pUnknown2C0;
    void* pUnknown2C8;
    void* pUnknown2D0;
    void* pUnknown2D8;
    void* pUnknown2E0;
    void* pUnknown2E8;
    void* pUnknown2F0;
    void* pUnknown2F8;
    void* pUnknown300;
    void* pUnknown308;
    void* pUnknown310;
    void* pUnknown318;
    void* pUnknown320;
    void* pUnknown328;
    void* pUnknown330;
    void* pUnknown338;
    void* pUnknown340;
    void* pUnknown348;
    void* pUnknown350;
    void* pUnknown358;
    void* pUnknown360;
    void* pUnknown368;
    void* pUnknown370;
    void* pUnknown378;
    void* pUnknown380;
    void* pUnknown388;
    void* pUnknown390;
    void* pUnknown398;
    void* pUnknown3A0;
    void* pUnknown3A8;
    void* pUnknown3B0;
    void* pUnknown3B8;
    void* pUnknown3C0;
    void* pUnknown3C8;
    void* pUnknown3D0;
    void* pUnknown3D8;
    void* pUnknown3E0;
    void* pUnknown3E8;
    void* pUnknown3F0;
    void* pUnknown3F8;
    void* pUnknown400;
    void* pUnknown408;
    void* pUnknown410;
    void* pUnknown418;
    void* pUnknown420;
    void* pUnknown428;
    void* pUnknown430;
    void* pUnknown438;
    void* pUnknown440;
    void* pUnknown448;
    void* pUnknown450;
    void* pUnknown458;
    void* pUnknown460;
    void* pUnknown468;
    void* pUnknown470;
    void* pUnknown478;
    void* pUnknown480;
    void* pUnknown488;
    void* pUnknown490;
    void* pUnknown498;
    void* pUnknown4A0;
    void* pUnknown4A8;
    void* pUnknown4B0;
    void* pUnknown4B8;
    void* pUnknown4C0;
    void* pUnknown4C8;
    void* pUnknown4D0;
    void* pUnknown4D8;
    void* pUnknown4E0;
    void* pUnknown4E8;
    void* pUnknown4F0;
    void* pUnknown4F8;
    void* pUnknown500;
    void* pUnknown508;
    void* pUnknown510;
    void* pUnknown518;
    void* pUnknown520;
    void* pUnknown528;
    void* pUnknown530;
    void* pUnknown538;
    void* pUnknown540;
    void* pUnknown548;
    void* pUnknown550;
    void* pUnknown558;
    void* pUnknown560;
    void* pUnknown568;
    void* pUnknown570;
    void* pUnknown578;
    void* pUnknown580;
    void* pUnknown588;
    void* pUnknown590;
    void* pUnknown598;
    void* pUnknown5A0;
    void* pUnknown5A8;
    void* pUnknown5B0;
    void* pUnknown5B8;
    void* pUnknown5C0;
    void* pUnknown5C8;
    void* pUnknown5D0;
    void* pUnknown5D8;
    void* pUnknown5E0;
    void* pUnknown5E8;
    void* pUnknown5F0;
    void* pUnknown5F8;
    void* pUnknown600;
    void* pUnknown608;
    void* pUnknown610;
    void* pUnknown618;
    void* pUnknown620;
    void* pUnknown628;
    void* pUnknown630;
    void* pUnknown638;
    void* pUnknown640;
    void* pUnknown648;
    void* pUnknown650;
    void* pUnknown658;
    void* pUnknown660;
    void* pUnknown668;
    void* pUnknown670;
    void* pUnknown678;
    void* pUnknown680;
    void* pUnknown688;
    void* pUnknown690;
    void* pUnknown698;
    void* pUnknown6A0;
    void* pUnknown6A8;
    void* pUnknown6B0;
    void* pUnknown6B8;
    void* pUnknown6C0;
    void* pUnknown6C8;
    bhkWorld* pOwner;  // 6D0 (owning bhkWorld)
};

class bhkWorld
{
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    hkbnpPhysicsInterface* pPhysicsInterface;  // 30
};


class bhkRagdollSystem
{
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    hknpRagdoll* pRagdoll;  // 18
    bhkWorld* GetWorld() const
    {
        bhkWorld* world = 0;
        if (pRagdoll && pRagdoll->m_world)
            world = pRagdoll->m_world->pOwner;
        return world;
    }
    hkbnpRagdollInterface* CreateRagdollInterface() const;
};

// src: PC_PDB_2019 0x141d85d20
hkbnpRagdollInterface* bhkRagdollSystem::CreateRagdollInterface() const
{
    hkbnpRagdollInterface* ragdollInterface = 0;
    if (pRagdoll)
        ragdollInterface = new hkbnpRagdollInterface(GetWorld()->pPhysicsInterface, pRagdoll);
    return ragdollInterface;
}
}   // namespace f4m_141d85d20
