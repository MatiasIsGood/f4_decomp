// src/f4staging/f4blk_140ec0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140ec7bc0
namespace f4m_140ec7bc0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

    static void* AllocAligned(size_t size, uint32_t alignment)
    {
        if (DAT_1438cce00 != 2)
        {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(size, alignment, true);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

class TESForm
{
public:
    virtual void VFunc000();
    void SetTemporary();

    uint64_t form08;
    uint64_t form10;
    uint64_t form18;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }

    volatile long refCount;
};

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

class TESObjectREFR : public TESForm
{
public:
    TESObjectREFR();

    static void* operator new(size_t size)
    {
        return MemoryManager::AllocAligned(size, 0x10);
    }

    static void operator delete(void*);

    virtual void VFunc000(); virtual void VFunc001(); virtual void VFunc002(); virtual void VFunc003();
    virtual void VFunc004(); virtual void VFunc005(); virtual void VFunc006(); virtual void VFunc007();
    virtual void VFunc008(); virtual void VFunc009(); virtual void VFunc010(); virtual void VFunc011();
    virtual void VFunc012(); virtual void VFunc013(); virtual void VFunc014(); virtual void VFunc015();
    virtual void VFunc016(); virtual void VFunc017(); virtual void VFunc018(); virtual void VFunc019();
    virtual void VFunc020(); virtual void VFunc021(); virtual void VFunc022(); virtual void VFunc023();
    virtual void VFunc024(); virtual void VFunc025(); virtual void VFunc026(); virtual void VFunc027();
    virtual void VFunc028(); virtual void VFunc029(); virtual void VFunc030(); virtual void VFunc031();
    virtual void VFunc032(); virtual void VFunc033(); virtual void VFunc034(); virtual void VFunc035();
    virtual void VFunc036(); virtual void VFunc037(); virtual void VFunc038(); virtual void VFunc039();
    virtual void VFunc040(); virtual void VFunc041(); virtual void VFunc042(); virtual void VFunc043();
    virtual void VFunc044(); virtual void VFunc045(); virtual void VFunc046(); virtual void VFunc047();
    virtual void VFunc048(); virtual void VFunc049(); virtual void VFunc050(); virtual void VFunc051();
    virtual void VFunc052(); virtual void VFunc053(); virtual void VFunc054(); virtual void VFunc055();
    virtual void VFunc056(); virtual void VFunc057(); virtual void VFunc058(); virtual void VFunc059();
    virtual void VFunc060(); virtual void VFunc061(); virtual void VFunc062(); virtual void VFunc063();
    virtual void VFunc064(); virtual void VFunc065(); virtual void VFunc066(); virtual void VFunc067();
    virtual void VFunc068(); virtual void VFunc069(); virtual void VFunc070(); virtual void VFunc071();
    virtual void VFunc072(); virtual void VFunc073(); virtual void VFunc074(); virtual void VFunc075();
    virtual void VFunc076(); virtual void VFunc077(); virtual void VFunc078(); virtual void VFunc079();
    virtual void VFunc080(); virtual void VFunc081(); virtual void VFunc082(); virtual void VFunc083();
    virtual void VFunc084(); virtual void VFunc085(); virtual void VFunc086(); virtual void VFunc087();
    virtual void VFunc088(); virtual void VFunc089(); virtual void VFunc090(); virtual void VFunc091();
    virtual void VFunc092(); virtual void VFunc093(); virtual void VFunc094(); virtual void VFunc095();
    virtual void VFunc096(); virtual void VFunc097(); virtual void VFunc098(); virtual void VFunc099();
    virtual void VFunc100(); virtual void VFunc101(); virtual void VFunc102(); virtual void VFunc103();
    virtual void VFunc104(); virtual void VFunc105(); virtual void VFunc106(); virtual void VFunc107();
    virtual void VFunc108(); virtual void VFunc109(); virtual void VFunc110(); virtual void VFunc111();
    virtual void VFunc112(); virtual void VFunc113(); virtual void VFunc114(); virtual void VFunc115();
    virtual void VFunc116(); virtual void VFunc117(); virtual void VFunc118(); virtual void VFunc119();
    virtual void VFunc120(); virtual void VFunc121(); virtual void VFunc122(); virtual void VFunc123();
    virtual void VFunc124(); virtual void VFunc125(); virtual void VFunc126(); virtual void VFunc127();
    virtual void VFunc128(); virtual void VFunc129(); virtual void VFunc130(); virtual void VFunc131();
    virtual void VFunc132(); virtual void VFunc133(); virtual void VFunc134(); virtual void VFunc135();
    virtual void VFunc136(); virtual void VFunc137(); virtual void VFunc138(); virtual void VFunc139();
    virtual void VFunc140(); virtual void VFunc141(); virtual void VFunc142(); virtual void VFunc143();
    virtual void VFunc144(); virtual void VFunc145(); virtual void VFunc146(); virtual void VFunc147();
    virtual void VFunc148(); virtual void VFunc149(); virtual void VFunc150(); virtual void VFunc151();
    virtual void VFunc152(); virtual void VFunc153(); virtual void VFunc154(); virtual void VFunc155();
    virtual void VFunc156(); virtual void VFunc157(); virtual void VFunc158(); virtual void VFunc159();
    virtual void VFunc160(); virtual void VFunc161(); virtual void VFunc162(); virtual void VFunc163();
    virtual void VFunc164(); virtual void VFunc165(); virtual void VFunc166(); virtual void VFunc167();
    virtual void VFunc168(); virtual void VFunc169();
    virtual void SetObjectReference(TESForm* baseForm); // +0x550

    void SetLocationOnReference(const NiPoint3& location);

    BSHandleRefObject refHandle; // +0x20
    uint64_t refr30; uint64_t refr38; uint64_t refr40; uint64_t refr48;
    uint64_t refr50; uint64_t refr58; uint64_t refr60; uint64_t refr68;
    uint64_t refr70; uint64_t refr78; uint64_t refr80; uint64_t refr88;
    uint64_t refr90; uint64_t refr98; uint64_t refrA0; uint64_t refrA8;
    uint64_t refrB0; uint64_t refrB8; uint64_t refrC0; uint64_t refrC8;
    uint64_t refrD0; uint64_t refrD8; uint64_t refrE0; uint64_t refrE8;
    uint64_t refrF0; uint64_t refrF8; uint64_t refr100; uint64_t refr108;
};

// Check size: TESForm has no virtuals -> vtable is at +0x00, TESForm data at +0x08..0x27?
// Wait: let's fix layout so refHandle is at +0x20 and sizeof(TESObjectREFR) == 0x110!
class TESObjectCELL
{
public:
    void AddReference(TESObjectREFR* ref, bool flag);
};

class TESAmmo;
class BGSProjectile;

class TESObjectWEAP
{
public:
    struct InstanceData;
    BGSProjectile* GetProjectile(const TESAmmo* ammo, const InstanceData* instanceData) const;
};

template <class T>
class BGSObjectInstanceT
{
public:
    T* object;
    typename T::InstanceData* instanceData;
};

class BGSEquipIndex
{
public:
    BGSEquipIndex() : index(0) {}
    uint32_t index;
};

class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() { this->handle = 0; }
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* object);
};

class Actor
{
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& weapon) const;

    uint64_t actor00; uint64_t actor08; uint64_t actor10; uint64_t actor18;
    uint64_t actor20; uint64_t actor28; uint64_t actor30; uint64_t actor38;
    uint64_t actor40; uint64_t actor48; uint64_t actor50; uint64_t actor58;
    uint64_t actor60; uint64_t actor68; uint64_t actor70; uint64_t actor78;
    uint64_t actor80; uint64_t actor88; uint64_t actor90; uint64_t actor98;
    uint64_t actorA0; uint64_t actorA8; uint64_t actorB0;
    TESObjectCELL* parentCell;  // 0xb8
};

extern TESForm* DAT_145a01568;
extern float DAT_143729258;
extern Actor* DAT_145aa4388;
extern uint32_t DAT_145ac7c1c;
extern BGSProjectile* DAT_145ac7bb8;
extern uint32_t DAT_145ac7c38;

namespace PerkUtilities
{
    void RemoveGrenadeTrajectory();
    void CreateGrenadeTrajectory(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
}

// src: PC_PDB_2019 0x140ec7bc0
void PerkUtilities::CreateGrenadeTrajectory(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    RemoveGrenadeTrajectory();
    TESForm* baseForm = DAT_145a01568;
    if (baseForm)
    {
        TESObjectREFR* ref = new TESObjectREFR();
        if (ref)
        {
            ref->refHandle.IncRefCount();
        }
        ref->SetTemporary();
        ref->SetObjectReference(baseForm);
        NiPoint3 loc(0.0f, 0.0f, DAT_143729258);
        ref->SetLocationOnReference(loc);
        DAT_145aa4388->parentCell->AddReference(ref, false);
        DAT_145ac7c1c = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(ref).handle;
        DAT_145ac7bb8 = arWeapon.object->GetProjectile(0, arWeapon.instanceData);
        DAT_145ac7c38 = DAT_145aa4388->GetWeaponEquipIndex(arWeapon).index;
        ref->refHandle.DecRefCount();
    }
}
}   // namespace f4m_140ec7bc0
