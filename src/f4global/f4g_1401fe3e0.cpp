#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x1401fe3e0 (the function name and its parameters)
// src: PDB 1.10.155 (class, struct, member, method and virtual function names, the layouts of the stand-in types;
// untouched ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41e60 (the destructor); src: PDB 1.10.155 (its member): the shared header declares only the
// member
class BSFixedString
{
public:
    ~BSFixedString();

private:
    BSStringPool::Entry* pData;
};

class NiExtraData;

// src: PDB 1.10.155 (class): its virtual list is partial here, the vtable is not compared
class NiObjectNET
{
public:
    virtual ~NiObjectNET();

    NiExtraData* GetExtraData(const BSFixedString& kKey) const;

    uint8_t unknown008[0x20];
};

// src: PDB 1.10.155 (base; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    uint8_t unknown028[0xF8];
};

// src: PDB 1.10.155 (base; the size, 0x18)
class NiExtraData
{
public:
    virtual ~NiExtraData();

    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (the members, the constructors, the destructor, the conversion and the assignment)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    bool operator!=(const T* apPtr) const { return pPtr != apPtr; }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        T* pNewPtr = aRhs.pPtr;
        T* pOldPtr = pPtr;
        if (pNewPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(pNewPtr);
            pPtr = pNewPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

namespace BSConnectPoint
{
    // src: PDB 1.10.155 (base, the members)
    class Parent : public BSIntrusiveRefCounted
    {
    public:
        BSFixedString ParentName;  // 8
        BSFixedString Name;        // 10
        uint8_t unknown018[0x20];   // Rot, Pos and fScale
    };

    // src: PDB 1.10.155 (base, the member; FindMatch is called)
    class Parents : public NiExtraData
    {
    public:
        BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> FindMatch(const BSFixedString& arName,
                                                                            const char* apSuffix) const;

        uint8_t unknown018[0x18];  // pParentA
    };
}

// The connect point extra data's name (src: PDB 1.10.155): a static the shared map does not name, read through its
// placeholder.
extern BSFixedString DAT_146542bc0;

// src: PDB 1.10.155 (class; the primary vtable up to Get3D at 0x460, each slot the PDB's order; the size, 0x110): a
// private stand-in because the shared header emits no virtual list for this class
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual NiAVObject* Get3D() const;

    uint8_t unknownData[0x108];
};

namespace
{
    // src: PC_PDB_2019 0x1401fe3e0 (the function and its parameters)
    bool GetSpecialSnapPoint(const TESObjectREFR& arRefr, const BSFixedString& arString,
                             BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arspPoint)
    {
        bool found = false;
        NiAVObject* p3d = arRefr.Get3D();
        if (p3d)
        {
            BSConnectPoint::Parents* pParents = static_cast<BSConnectPoint::Parents*>(p3d->GetExtraData(DAT_146542bc0));
            if (pParents)
            {
                BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> ppoint =
                    pParents->FindMatch(arString, 0);
                if (ppoint != 0)
                {
                    arspPoint = ppoint;
                    found = true;
                }
            }
        }
        return found;
    }
}
