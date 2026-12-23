// src/f4staging/f4blk_140400000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140404410
namespace f4m_140404410 {
class NiAVObject;
class TESObjectWEAP;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* ptr) : current(ptr) {}
        T& operator*() const { return *current; }
        T* operator->() const { return current; }
        iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const iterator& other) const { return current != other.current; }

        T* current;
    };

    iterator begin() { return iterator(size == 0 ? 0 : (T*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)data + size); }
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    volatile unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class TESForm
{
public:
    unsigned char pad00[0x1a];
    unsigned char formType;
};

class TESBoundObject : public TESForm
{
};

class TESObjectWEAP : public TESBoundObject
{
public:
    // Weapon data flag 19: the weapon can be embedded in a target.
    bool GetEmbeddedWeapon() const { return ((uiWeaponFlags >> 19) & 1) != 0; }

    unsigned char pad1b[0x2a8 - 0x1b];
    unsigned int uiWeaponFlags;
    unsigned char pad2ac[0x2e0 - 0x2ac];
    NiAVObject* pEmbeddedNode;
};

struct BGSInventoryItem
{
    TESBoundObject* pObject;
    void* pStackData;
};

class BGSInventoryList
{
public:
    unsigned char pad00[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> data;
    unsigned char pad70[0x8];
    BSReadWriteLock rwLock;
};

class TESObjectREFR : public TESForm
{
public:
    bool MakeInventoryChanges();
    void AttachEmbeddedWeapon(TESObjectWEAP* apWeapon, NiAVObject* apRef3D);
    void AttachEmbeddedWeapons(NiAVObject* apRef3D);

    unsigned char pad1b[0xf8 - 0x1b];
    BGSInventoryList* pInventoryList;
};

// Attaches every embeddable weapon this actor carries to its 3D.
// src: PC_PDB_2019 0x140404410
void TESObjectREFR::AttachEmbeddedWeapons(NiAVObject* apRef3D)
{
    TESObjectREFR* pActor = formType == 0x41 ? this : 0;
    if (pActor && apRef3D && MakeInventoryChanges())
    {
        BGSInventoryList* pList = pInventoryList;
        BSAutoReadLock lock(&pList->rwLock);
        for (BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if (it->pObject->formType == 0x2b)
            {
                TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(it->pObject);
                if (pWeapon->GetEmbeddedWeapon() && pWeapon->pEmbeddedNode)
                    AttachEmbeddedWeapon(pWeapon, apRef3D);
            }
        }
    }
}
}   // namespace f4m_140404410
