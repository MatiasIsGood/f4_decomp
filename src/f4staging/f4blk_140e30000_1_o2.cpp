// src/f4staging/f4blk_140e30000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140e310b0
namespace f4m_140e310b0 {
void FUN_140e2a800(void*, void*, int);

void FUN_140e310b0(void* apArg1, void* apArg2)
{
    FUN_140e2a800(apArg1, apArg2, 1);
}
}   // namespace f4m_140e310b0

// @f4 0x140e31600
namespace f4m_140e31600 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140e31600(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140e31600

// @f4 0x140e31630
namespace f4m_140e31630 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140e31630(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140e31630

// @f4 0x140e31a20
namespace f4m_140e31a20 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_140e31a20: notify the optional object, then report success.
int FUN_140e31a20(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140e31a20

// @f4 0x140e31a50
namespace f4m_140e31a50 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_140e31a50(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140e31a50

// @f4 0x140e31cd0
namespace f4m_140e31cd0 {
// src: PC_PDB_2019 0x140e31cd0

class TESObjectCELL;
class TESWorldSpace;

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (BSHandleRefObject: the low 10 bits of the count are references)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: modding community (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->handleRefObject.DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI and reference layout
class TESObjectREFR
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual void Unk192();
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();

    TESWorldSpace* GetWorldspace() throw();
    const NiPoint3& GetPosition() const { return location; }
    TESObjectCELL* GetParentCell() const { return parentCell; }

    // The rest of the form data is opaque here.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    BSHandleRefObject handleRefObject;

private:
    // Opaque reference subobjects and state preceding the parent cell.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

    TESObjectCELL* parentCell;
    NiPoint3 rotation;
    uint32_t : 32;
    NiPoint3 location;
};

// src: PC_PDB_2019 (INTERACTION_EXIT)
enum INTERACTION_EXIT
{
    INTERACTION_EXIT_NORMAL,
    INTERACTION_EXIT_FAST,
    INTERACTION_EXIT_INSTANT
};

class Actor : public TESObjectREFR
{
public:
    virtual void Unk198();
    virtual float GetHeading() const throw();

    bool Dismount(INTERACTION_EXIT eExit) throw();
    void WarpTo(const NiPoint3& rkPos, float fAngleZ, float fAngleX, TESObjectCELL* pCell, TESWorldSpace* pWorld,
                bool bResetWeapon, bool bUpdate3D, bool bResetAI) throw();
};

class PlayerCharacter;
extern PlayerCharacter* DAT_1459d6fd0;   // the player

// src: PC_PDB_2019 (RefrInteraction, intrusive count after the vtable)
class RefrInteraction
{
public:
    virtual ~RefrInteraction();

    bool GetActor(NiPointer<Actor>& rspActor) const throw();

    volatile long refCount;
};

// src: PC_PDB_2019 (BSTSmartPointer with BSTSmartPointerIntrusiveRefCount)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& rhs);
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->refCount) == 0)
            delete pOld;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

// The lambda's closure: it captures the reference by reference.
struct WarpRiderClosure
{
    Actor*& mount;
    BSContainer::ForEachResult FUN_140e31cd0(BSTSmartPointer<RefrInteraction> aspInteraction) const throw();
};

BSContainer::ForEachResult WarpRiderClosure::FUN_140e31cd0(BSTSmartPointer<RefrInteraction> aspInteraction) const throw()
{
    NiPointer<Actor> sprider;
    if (aspInteraction != 0 && aspInteraction->GetActor(sprider))
    {
        Actor* pRider = sprider;
        if (pRider == (Actor*)DAT_1459d6fd0)
        {
            pRider->Dismount(INTERACTION_EXIT_INSTANT);
        }
        else
        {
            pRider->WarpTo(mount->GetPosition(), mount->GetHeading(), 0.0f, mount->GetParentCell(),
                           mount->GetWorldspace(), false, true, false);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140e31cd0

// @f4 0x140e31e70
namespace f4m_140e31e70 {
extern "C" void FUN_140e6f680(void* self, int value);
extern "C" void FUN_140e79aa0(void* self, void* data);

struct Cls_140e31e70 {
    void* unk00;
    uint8_t unk08[0x10];
    uint32_t unk18;
    uint8_t unk1c[0x04];
    void* unk20;
};

extern "C" int FUN_140e31e70(void* self, Cls_140e31e70* arg)
{
    void* p = *reinterpret_cast<void**>(arg);
    void* rdi = *reinterpret_cast<void**>(self);
    if (*reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(p) + 0x1a) == 0x2b) {
        FUN_140e6f680(arg->unk20, 0);
        uint32_t v = arg->unk18;
        struct {
            uint32_t a;
            uint32_t b;
        } local;
        local.a = 0;
        local.b = v;
        FUN_140e79aa0(rdi, &local);
    }
    return 1;
}
}   // namespace f4m_140e31e70

// @f4 0x140e31ee0
namespace f4m_140e31ee0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140e31ee0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140e31ee0

// @f4 0x140e31f60
namespace f4m_140e31f60 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e31f60(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e31f60
