// src/f4staging/f4blk_140e20000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e2d800
namespace f4m_140e2d800 {
struct Owner_140e33e70;
struct Point { float x, y, z; };
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (((uint32_t)_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    uint32_t GetHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pold = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESForm
{
public:
    virtual ~TESForm();
    char pad08[0x20 - 0x08];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        ACTIVE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class HandleManager;

struct BSHandleEntry
{
    uint32_t uiBits;
    NiPointer<BSHandleRefObject> spPointer;
};

extern BSHandleEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspSmartPointerOut)
    {
        const uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            const uint32_t uiIndex = uiHandle & BSPointerHandle<T>::INDEX_MASK;
            const uint32_t uiAge = uiHandle & BSPointerHandle<T>::AGE_MASK;
            BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!(rEntry.uiBits & BSPointerHandle<T>::ACTIVE_BIT)
                || (rEntry.uiBits & BSPointerHandle<T>::AGE_MASK) != uiAge
                || (aspSmartPointerOut->GetHandleIndex()) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspSmartPointerOut = 0;
            }
        }
        else
        {
            aspSmartPointerOut = 0;
        }
        return aspSmartPointerOut != 0;
    }
};

template class BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>;

typedef TESObjectREFR Reference;
typedef NiPointer<TESObjectREFR> RefPtr;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandles;
struct Actor {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07(); 
    virtual void V08(); virtual void V09(); virtual void V0A(); virtual void V0B(); virtual void V0C(); virtual void V0D(); virtual void V0E(); virtual void V0F(); 
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17(); 
    virtual void V18(); virtual void V19(); virtual void V1A(); virtual void V1B(); virtual void V1C(); virtual void V1D(); virtual void V1E(); virtual void V1F(); 
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); 
    virtual void V28(); virtual void V29(); virtual void V2A(); virtual void V2B(); virtual void V2C(); virtual void V2D(); virtual void V2E(); virtual void V2F(); 
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37(); 
    virtual void V38(); virtual void V39(); virtual void V3A(); virtual void V3B(); virtual void V3C(); virtual void V3D(); virtual void V3E(); virtual void V3F(); 
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47(); 
    virtual void V48(); virtual void V49(); virtual void V4A(); virtual void V4B(); virtual void V4C(); virtual void V4D(); virtual void V4E(); virtual void V4F(); 
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55(); virtual void V56(); virtual void V57(); 
    virtual void V58(); virtual void V59(); virtual void V5A(); virtual void V5B(); virtual void V5C(); virtual void V5D(); virtual void V5E(); virtual void V5F(); 
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67(); 
    virtual void V68();
    virtual Point* GetRotation(Point*);
};
struct Package {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07(); 
    virtual void V08(); virtual void V09(); virtual void V0A(); virtual void V0B(); virtual void V0C(); virtual void V0D(); virtual void V0E(); virtual void V0F(); 
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17(); 
    virtual void V18(); virtual void V19(); virtual void V1A(); virtual void V1B(); virtual void V1C(); virtual void V1D(); virtual void V1E(); virtual void V1F(); 
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); 
    virtual void V28(); virtual void V29(); virtual void V2A(); virtual void V2B(); virtual void V2C(); virtual void V2D(); virtual void V2E(); virtual void V2F(); 
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37(); 
    virtual void V38(); virtual void V39(); virtual void V3A(); virtual void V3B(); virtual void V3C(); virtual void V3D(); virtual void V3E(); virtual void V3F(); 
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47(); 
    virtual void V48(); virtual void V49();
    virtual bool AtDestination(Actor*,int,float,bool);
    virtual bool CanUse(Reference*,Actor*,void*,float,bool);
};
struct HeadingForm {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07(); 
    virtual void V08(); virtual void V09(); virtual void V0A(); virtual void V0B(); virtual void V0C(); virtual void V0D(); virtual void V0E(); virtual void V0F(); 
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17(); 
    virtual void V18(); virtual void V19(); virtual void V1A(); virtual void V1B(); virtual void V1C(); virtual void V1D();
    virtual bool UsesHeading();
};
struct PackageNode {
    void* value; PackageNode* next;
    bool IsEmpty() const { return !next && !value; }
};
struct ReferenceCounter {
    virtual void Destroy();
    virtual void DeleteThis();
    long count;
};
template<class T> static T& Field(void* object, size_t offset) {
    return *reinterpret_cast<T*>(static_cast<char*>(object)+offset);
}
struct Process {
    void* methods;
    void* middle;
    void* high;
    void* runtime;
    Package* basePackage;
    char timing[0x10];
    float startTime;
    char evaluation[0x24];
    int lastProcedure;
    PackageNode tasks;
};
extern Reference* DAT_145aa4388;
extern void* DAT_1458d0ac0;
extern int DAT_14371af28;
extern float DAT_14371b000, DAT_14371afe8, DAT_145b5b6d0;
extern float DAT_145ac73e4;
extern int DAT_145ac73e8, DAT_145ac73ec;
extern char DAT_145ac73e1;
extern const int* DAT_143797790[];
Owner_140e33e70* ReleaseOwner(Owner_140e33e70*, unsigned);
extern int FUN_140e2a740(Process*);
extern bool FUN_140e28f80(Process*,Actor*,bool);
extern void FUN_140e77520(Process*,Actor*);
extern void FUN_140d904b0(Actor*);
extern void FUN_140e29280(Process*,Actor*,int);
extern void FUN_140e2cd70(Process*,Actor*);
extern bool FUN_140e2cc80(Process*,Actor*,Package*);
extern Reference* FUN_140726700(void*);
extern int FUN_140726610(void*);
extern bool FUN_140daf800(Actor*);
extern bool FUN_140daf7e0(Actor*);
extern void FUN_140152c90(int);
extern float FUN_140d1dae0(void*);
extern unsigned char FUN_140d1dac0(void*);
extern float FUN_14071e690(Package*,Actor*,int);
extern void* FUN_14071a150(Package*,Actor*);
extern void* FUN_14071a3c0(Package*,Actor*);
extern Point* FUN_14071a5e0(Package*,Point*,Actor*);
extern void FUN_140dae3f0(Actor*,Point*,void*,void*,float,void*);
extern int FUN_140db8920(Actor*);
extern void FUN_140d720c0(Actor*,float);
extern void FUN_140e2a800(Process*,Actor*,int32_t);
extern void FUN_140e30010(Process*,Actor*);
extern void FUN_140d892e0(Actor*,int);
extern void* FUN_140717ee0(Package*);
extern void FUN_140e2fb40(Process*,Actor*,bool);
extern void FUN_140e6fe70(Process*,Actor*);
extern void FUN_140e29f90(Process*,Actor*,Package*);
extern void FUN_140e7c950(Process*,Actor*);
extern void FUN_140e2aa30(Process*,Actor*);
extern void FUN_140e2fa20(Process*,Actor*);
extern void FUN_140e30650(Process*,Actor*);
extern void FUN_140e30080(Process*,Actor*);
extern void FUN_140e302e0(Process*,Actor*);
extern void FUN_140e7ec20(Process*,Actor*,unsigned);
extern void FUN_140e2f020(Process*,Actor*,unsigned);
extern void FUN_140e2ee10(Process*,Actor*);
extern void FUN_140e817d0(Process*,Actor*);
extern bool FUN_140eb18d0(Reference*,Actor*);
extern int FUN_140eb1840(Reference*);
extern void FUN_140717950(Package*,int);
extern int FUN_1407295d0(void*);
extern float FUN_14040f6f0(Actor*,Reference*,void*,void*,bool);
extern void FUN_140e30a70(Process*,Actor*);
extern void FUN_140e47d80(Process*,Actor*);
extern void FUN_140e307b0(Process*,Actor*,bool,bool,float);
extern int FUN_140d73dd0(Actor*);
extern void FUN_140e43b10(Process*,Actor*,Package*);
extern bool FUN_140717cc0(Package*);
extern bool FUN_140717cf0(Package*);
extern void FUN_140da6e10(Actor*,Package*,unsigned char);
extern void FUN_140e34610(PackageNode*,void**,void*,void*);
extern void FUN_140e2a770(Process*,int);

static bool AtDestination(Package* package,Actor* actor) {
    return package->AtDestination(actor,0,-1.0f,false);
}
static bool UsesHeading(Reference* target) {
    if (!target) return false;
    return Field<HeadingForm*>(target,0xe0)->UsesHeading();
}
static bool HasLocationType3(Package* package) {
    void* location=Field<void*>(package,0x38);
    return location && FUN_140726610(location)==3;
}
static int Procedure(Process* process,Package* package) {
    int type=Field<int>(package,0xc0);
    return DAT_143797790[type][(FUN_140e2a740(process))];
}
static void ResetMovement(Actor* actor) {
    void* state=Field<void*>(actor,0x300);
    Field<float>(state,0x48)=DAT_145ac73e4;
    Field<int>(state,0x4c)=0;
    Field<unsigned int>(state,0x50)=((DAT_145ac73ec<<4|DAT_145ac73e8)<<9)|DAT_145ac73e1;
}

static bool EnsureObject(Process* process,Actor* actor,RefPtr& object) {
    if (!object) {
        FUN_140e6fe70(process,actor);
        RefHandles::GetSmartPointer(Field<BSPointerHandle<TESObjectREFR> >(process,0xbc),object);
    }
    return object!=0;
}

void FUN_140e2d800(Process* process,Actor* actor) {
    if (!actor) return;
    if ((Field<uint32_t>(actor,0x130)&0x1e0000)!=0x60000) {
    bool changed=false;
    if (FUN_140e28f80(process,actor,false)) {
        changed=true;
        FUN_140e77520(process,actor);
        FUN_140d904b0(actor);
        FUN_140e29280(process,actor,0);
    }
    Package* package=process->basePackage;
    if (package && Field<int>(package,0xc0)!=-1 && !(Field<unsigned char>(package,0x22)&1)) {
        FUN_140e2cd70(process,actor);
        void* location=Field<void*>(process->basePackage,0x38);
        RefPtr object;
        RefHandles::GetSmartPointer(Field<BSPointerHandle<TESObjectREFR> >(process,0xbc),object);
        RefPtr destination;
        RefHandles::GetSmartPointer(Field<BSPointerHandle<TESObjectREFR> >(process,0xc0),destination);
        if (FUN_140e2cc80(process,actor,process->basePackage)) {
            switch (Procedure(process,process->basePackage)) {
            case 0: {
                Reference* target=0;
                Point points[2];
                if (location) target=FUN_140726700(location);
                if (!target) target=destination;
                if (!AtDestination(process->basePackage,actor) && !FUN_140daf800(actor)) {
                    FUN_140152c90(0x3a);
                    FUN_140d1dae0(DAT_1458d0ac0);
                    float range=FUN_14071e690((&process->basePackage)[0],actor,0);
                    Package* current=process->basePackage;
                    if (Field<unsigned char>(current,0x24)==5) range=0;
                    void* world=FUN_14071a150(current,actor);
                    void* cell=FUN_14071a3c0(current,actor);
                    FUN_140dae3f0(actor,FUN_14071a5e0(current,&points[0],actor),cell,world,range,0);
                }
                if (FUN_140db8920(actor)==2 && AtDestination(process->basePackage,actor)) {
                    if (UsesHeading(target) || HasLocationType3(process->basePackage)) {
                        FUN_140d720c0(actor,target ? Field<float>(target,0xc8) : actor->GetRotation(&points[1])->z);
                    }
                    FUN_140e2a800(process,actor,1);
                }
                break;
            }
            case 0x1b: case 0x31: FUN_140e30010(process,actor); break;
            case 0xb: FUN_140d892e0(actor,0); break;
            case 0x30:
                if (object) {
                    Reference* form=Field<unsigned char>(object,0x1a)==0x41 ? object.m_pObject : 0;
                    if (form) {
                        if (FUN_140717ee0(process->basePackage) && !process->basePackage->CanUse(form,actor,0,-1.0f,true)) break;
                        FUN_140e2fb40(process,actor,true);
                    }
                }
                break;
            case 2: FUN_140e2fb40(process,actor,true); break;
            case 0x10:
                if (EnsureObject(process,actor,object) && object.m_pObject!=DAT_145aa4388) FUN_140e29f90(process,actor,package);
                FUN_140e2a800(process,actor,1);
                break;
            case 0x28: FUN_140e2a800(process,actor,2); break;
            case 0x19: FUN_140e7c950(process,actor); break;
            case 9: FUN_140e2aa30(process,actor); break;
            case 0x21: FUN_140e2fa20(process,actor); break;
            case 0x1d: FUN_140e30650(process,actor); break;
            case 0xd: FUN_140e2fb40(process,actor,false); break;
            case 3: FUN_140e30080(process,actor); break;
            case 8: FUN_140e302e0(process,actor); break;
            case 0xe:
                if (process->middle) FUN_140e7ec20(process,actor,0);
                else FUN_140e2f020(process,actor,0);
                break;
            case 1:
                if (Field<int>(process->basePackage,0xc0)==0x18) FUN_140e2a800(process,actor,-1);
                break;
            case 6: case 0x1a: FUN_140e2ee10(process,actor); break;
            case 0x32: FUN_140e817d0(process,actor); break;
            case 0xc:
                if (!EnsureObject(process,actor,object)) { FUN_140e2a800(process,actor,1); break; }
                if (!(bool)((Field<unsigned>(object.m_pObject,0x10)>>5)&1)) {
                    if (Field<unsigned char>(package,0x22)&1) {
                        if (FUN_140eb18d0(DAT_145aa4388,actor)) break;
                        int limit=DAT_14371af28;
                        if (FUN_140eb1840(DAT_145aa4388)<limit) FUN_140717950(package,0);
                        break;
                    }
                    unsigned char type=Field<unsigned char>(package,0x24);
                    if (type!=0x1c) {
                        float limit;
                        float distance;
                        if (type==1) {
                            limit=(float)FUN_1407295d0(Field<void*>(package,0x40));
                            distance=FUN_14040f6f0(actor,object,0,0,true);
                            limit*=limit;
                        } else {
                            FUN_1407295d0(Field<void*>((&process->basePackage)[0],0x40));
                            void* extra=Field<void*>(actor,0xb8);
                            limit=(extra && (Field<unsigned char>(extra,0x40)&1)) ? DAT_14371b000 : DAT_14371afe8;
                            distance=FUN_14040f6f0(actor,object,0,0,true);
                            limit=limit*limit*0.25f;
                        }
                        if (distance>limit) break;
                    }
                }
            case 0x26: case 0x35: FUN_140e2a800(process,actor,1); break;
            case 7: FUN_140e30a70(process,actor); break;
            case 0x2e: FUN_140e47d80(process,actor); break;
            case 0x34: FUN_140e307b0(process,actor,changed,false,DAT_145b5b6d0); break;
            case 0x37: FUN_140e307b0(process,actor,changed,true,DAT_145b5b6d0); break;
            }
        }
        if (FUN_140d73dd0(actor)==2 && process->basePackage && Procedure(process,process->basePackage)==0x37) {
            if (!(Field<unsigned char>(process,0xde)&0x20)) {
                FUN_140e43b10(process,actor,process->basePackage);
                Field<unsigned char>(process,0xde)|=0x20;
            }
            Package* current=process->basePackage;
            Field<unsigned char>(process,0xde)&=~4;
            if (current && Field<int>(current,0xc0)==0 && !AtDestination(current,actor)) {
                FUN_140e2a800(process,actor,-1);
                return;
            }
            if (process->basePackage && FUN_140717cc0(process->basePackage)) {
                Package* owned=process->basePackage;
                FUN_140da6e10(actor,owned,FUN_140d1dac0(DAT_1458d0ac0));
            }
            if (process->basePackage && FUN_140717cf0(process->basePackage))
                FUN_140d892e0(actor,0);
            Owner_140e33e70*& owner=Field<Owner_140e33e70*>(process,0x88);
            if (owner) ReleaseOwner(owner,1);
            owner=0;
            while (!process->tasks.IsEmpty()) {
                void* task=process->tasks.value;
                if (task) ReleaseOwner(static_cast<Owner_140e33e70*>(task),1);
                FUN_140e34610(&process->tasks,&task,0,0);
            }
            Package* previous=process->basePackage;
            if (previous && !Field<int>(previous,0x58)) {
                FUN_140e28f80(process,actor,true);
                if (previous!=process->basePackage) FUN_140e2a770(process,0);
            }
        }
    }
    if (!FUN_140daf7e0(actor)) ResetMovement(actor);
    } else ResetMovement(actor);
}
}   // namespace f4m_140e2d800
