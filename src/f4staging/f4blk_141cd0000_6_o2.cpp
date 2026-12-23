// src/f4staging/f4blk_141cd0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSFixedString.h"

// @f4 0x141cd60a0
namespace f4m_141cd60a0 {
class Item_141cd60a0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void Handle(void* arg, uint32_t flag);     // 0x180

    uint32_t state;                     // 0x08
    char pad0c[0x17e - 0xc];
    uint8_t active;                     // 0x17e
};

struct Array_141cd60a0
{
    void* pad00;
    Item_141cd60a0** data;              // 0x08
};

int FUN_141cd74a0(Item_141cd60a0* item);
void FUN_141b9a460(Array_141cd60a0* array, uint32_t index, Item_141cd60a0** value);

class Owner_141cd60a0
{
public:
    void FUN_141cd60a0(void* arg, uint32_t index);

    char pad00[0x120];
    Array_141cd60a0 items;              // 0x120
};

void Owner_141cd60a0::FUN_141cd60a0(void* arg, uint32_t index)
{
    Item_141cd60a0** slot = &items.data[index];
    Item_141cd60a0* item = *slot;
    if (item)
    {
        if (item->active && item->state <= 2 && FUN_141cd74a0(item) == 0)
        {
            Item_141cd60a0* empty = 0;
            FUN_141b9a460(&items, index, &empty);
        }
        else
        {
            (*slot)->Handle(arg, 0);
        }
    }
}
}   // namespace f4m_141cd60a0

// @f4 0x141cd6140
namespace f4m_141cd6140 {
struct Element_141cd6140
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180(void* context, int flags);

    uint32_t type;           
    uint8_t unk0c[0x172];    
    uint8_t flag;            
};

struct Owner_141cd6140
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210(void* context);

    uint8_t reserved08[0x118];     
    uint64_t subObject;            
    Element_141cd6140** elements;  
    uint16_t reserved130;          
    uint16_t count;                
};

extern uint8_t DAT_14609a038;

void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
int FUN_141cd74a0(Element_141cd6140* element);
void FUN_141b9a460(void* target, uint32_t index, uint64_t* value);

void FUN_141cd6140(Owner_141cd6140* owner, void* context)
{
    FUN_141b10930(&DAT_14609a038);

    uint16_t count = owner->count;
    for (uint32_t index = 0; index < count; ++index)
    {
        Element_141cd6140* element = owner->elements[index];
        if (element == 0)
            continue;

        if (element->flag != 0 && element->type <= 2 && FUN_141cd74a0(element) == 0)
        {
            uint64_t value = 0;
            FUN_141b9a460(&owner->subObject, index, &value);
        }
        else
        {
            element->unk180(context, 0);
        }
    }

    owner->unk210(context);
    return FUN_141b10bf0(&DAT_14609a038);
}
}   // namespace f4m_141cd6140

// @f4 0x141cd6220
namespace f4m_141cd6220 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (data name "BSNonReentrantSpinLock AddQueueLock")
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0)
        {
            if (spins < 10000)
            {
                ++spins;
                Sleep(0);
            }
            else
                Sleep(1);
        }
        _mm_mfence();
    }
    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }

    long lock;
};

extern BSNonReentrantSpinLock DAT_14609a040;

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    void RemoveFast(uint32_t index, uint32_t count = 1)
    {
        uint32_t tail = size - index - count;
        uint32_t moved = tail < count ? tail : count;
        MoveItems(data, index, size - moved, moved, sizeof(T));
        size -= count;
    }
};

class NiRTTI;
extern NiRTTI DAT_14609be78;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

class NiAVObject : public NiObject
{
public:
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0A0();
    virtual void unk0A8();
    virtual void unk0B0();
    virtual void unk0B8();
    virtual void unk0C0();
    virtual void unk0C8();
    virtual void unk0D0();
    virtual void unk0D8();
    virtual void unk0E0();
    virtual void unk0E8();
    virtual void unk0F0();
    virtual void unk0F8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1A0();
    virtual void unk1A8();
    virtual void unk1B0();
    virtual void unk1B8();
    virtual void unk1C0();
    virtual void unk1C8();
    virtual void AttachChild(NiAVObject* child, bool firstAvail);

    char padAV[0x130];
};

class BSMasterParticleSystem : public NiAVObject
{
public:
    void AddEmitterObj(NiAVObject* emitter);

    char pad140[0x30];
    uint32_t unk170;
    char pad174[8];
    uint16_t unk17C;
    bool unk17E;
};

class BSValueNode
{
public:
    void ReserveAssociatedObject(NiObject* object);
};

struct ModelEntry
{
    void* unk00;
    uint32_t unk08;
    volatile uint32_t flags;
    void* unk10;
    void* unk18;
    NiAVObject* root;
};

namespace
{
    struct CullChildMarkersFunctor
    {
        bool cull;
    };
}

namespace BSVisit
{
    template <class F> void TraverseScenegraphAVObjects(NiAVObject* root, F& functor);
}
void FUN_141cd6db0(NiAVObject* root, CullChildMarkersFunctor& functor);

class BSParticleSystemManager : public NiAVObject
{
public:
    struct QueuedMPS
    {
        ~QueuedMPS();

        BSTArray<NiAVObject*> emitters;
        ModelEntry* model;
        BSValueNode* valueNode;
        uint16_t unk28;
        uint32_t unk2C;
        bool unk30;
    };

    void FlushAddQueue();

    BSTArray<QueuedMPS*> AddQueue;
};

// src: PC_PDB_2019 0x141cd6220
void BSParticleSystemManager::FlushAddQueue()
{
    DAT_14609a040.Lock();
    for (int i = AddQueue.size - 1; i >= 0; --i)
    {
        QueuedMPS* queued = AddQueue[i];
        if (queued && queued->model)
        {
            uint32_t state = queued->model->flags & 0x70000000;
            if (state == 0x30000000 || state == 0x40000000)
            {
                NiAVObject* root = queued->model->root;
                if (root)
                    root->IncRefCount();
                if (root)
                {
                    CullChildMarkersFunctor functor;
                    functor.cull = true;
                    FUN_141cd6db0(root, functor);
                    if (root->GetRTTI() == &DAT_14609be78)
                    {
                        BSMasterParticleSystem* system = static_cast<BSMasterParticleSystem*>(root);
                        system->unk17E = !queued->unk30;
                        system->unk170 = queued->unk2C;
                        system->unk17C = queued->unk28;
                        AttachChild(system, true);
                        if (queued->valueNode)
                            queued->valueNode->ReserveAssociatedObject(system);
                        for (uint32_t j = 0; j < queued->emitters.size; ++j)
                            system->AddEmitterObj(queued->emitters[j]);
                    }
                }
                queued->~QueuedMPS();
                MemoryManager::Instance().Deallocate(queued, false);
                AddQueue.RemoveFast(i);
                if (root)
                    root->DecRefCount();
            }
        }
    }
    DAT_14609a040.Unlock();
}
}   // namespace f4m_141cd6220

// @f4 0x141cd6500
namespace f4m_141cd6500 {
// The type descriptor.  src: reasoned name
extern "C" char DAT_14609be78[];

// Runs the typed operation.  src: reasoned name
extern "C" bool FUN_141cd6950(void* aObj, void* aObj2);

// The object's virtual table.  src: reasoned name
struct ObjVtbl
{
    char pad000[0x10];
    void* (*m_pfn10)(void* aSelf);  // 0x10
};

// The object.  src: reasoned name
struct Obj
{
    ObjVtbl* m_pVtbl;  // 0x00
};

// Runs the typed operation when the object has the expected type.
// src: reasoned name
bool FUN_141cd6500(Obj* obj)
{
    if (obj != NULL)
    {
        void* type = obj->m_pVtbl->m_pfn10(obj);
        if (type == DAT_14609be78)
            return FUN_141cd6950(obj, obj);
    }
    return false;
}
}   // namespace f4m_141cd6500

// @f4 0x141cd66c0
namespace f4m_141cd66c0 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};
typedef void (*Callback)(__int64, __int64, __int64);

extern unsigned char DAT_14609a038[];
void FUN_141b10930(__int64);
void FUN_141b10bf0(__int64);

void FUN_141cd66c0(__int64 obj, int value)
{
    __int64 ptr;
    __int64 value4;
    __int64 ptr2;
    __int64 value5;
    __int64 ptr3;
    int value6;
    FUN_141b10930((__int64)DAT_14609a038);
    unsigned int value2 = *(unsigned short*)((char*)obj + 0x130);
    __int64 value3 = 0;
    if ((unsigned int)(__int64)(unsigned int)value < value2) {
        value3 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x128) + (__int64)(unsigned int)value * 8);
    }
    FUN_141b10bf0((__int64)DAT_14609a038);
    if (value3 != 0) {
        ptr = *(__int64*)obj;
        value4 = (__int64)&ptr2;
        value5 = value3;
        ptr2 = 0;
        ((Callback)*(__int64*)((char*)ptr + 0x1e0))(obj, value5, value4);
        ptr3 = ptr2;
        if (ptr3 != 0) {
            value6 = _InterlockedDecrement((long*)((char*)ptr3 + 8));
            if (value6 == 0) {
                ((VObject*)ptr3)->Unk_01();
            }
        }
    }
}
}   // namespace f4m_141cd66c0

// @f4 0x141cd6760
namespace f4m_141cd6760 {
struct ReadWriteLock
{
    uint64_t lockData;
};

void FUN_141b10930(ReadWriteLock* lock) throw();
void FUN_141b10bf0(ReadWriteLock* lock) throw();

// Holds a read lock for the scope.
struct ReadLocker
{
    explicit ReadLocker(ReadWriteLock* l) : lock(l) { FUN_141b10930(lock); }
    ~ReadLocker()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }

    ReadWriteLock* lock;
};

// The lock that guards scene-graph child lists.
extern ReadWriteLock DAT_14609a038;

struct SceneObject;

// Scene node (NiNode): its children array and its capacity.
struct SceneNode
{
    uint8_t headerData[0x128];
    SceneObject** children;  // 0x128
    uint16_t capacity;       // 0x130

    SceneObject* FUN_141cd6760(uint32_t index);
};

// Returns the child in slot index (null when out of range), under the child-list lock.
SceneObject* SceneNode::FUN_141cd6760(uint32_t index)
{
    ReadLocker locker(&DAT_14609a038);
    SceneObject* child = 0;
    if (index < capacity)
        child = children[index];
    return child;
}
}   // namespace f4m_141cd6760

// @f4 0x141cd67c0
namespace f4m_141cd67c0 {
extern "C" unsigned char DAT_14609a038[];
extern "C" void FUN_141b10930(void*);
extern "C" void FUN_141b10bf0(void*);

struct Object
{
    uint8_t pad0[0x128];
    void** m128;
    uint8_t pad130[0x2];
    unsigned short m132;
};

unsigned int FUN_141cd67c0(Object* apManager, void* apChild)
{
    unsigned int index;
    unsigned int count;
    void** child;

    FUN_141b10930(DAT_14609a038);

    index = 0;
    count = apManager->m132;
    if (count != 0)
    {
        child = apManager->m128;
        do
        {
            if (*child == apChild)
            {
                goto found;
            }
            ++index;
            child = (void**)((uint8_t*)child + 8);
        } while (index < count);
    }
    index = 0xffffffff;

found:
    FUN_141b10bf0(DAT_14609a038);
    return index;
}
}   // namespace f4m_141cd67c0

// @f4 0x141cd6830
namespace f4m_141cd6830 {
// Reference: saved confirmed F03 FUN_00aae800 traversal; target omits logging/world checks and instead marks system and assigns modifier context.
extern const unsigned char DAT_145c0bd50[],DAT_14609a138[];
struct Modifier {virtual void slot0();virtual void slot1();virtual const void* GetRTTI();
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
Modifier* next;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* context;};
struct Object {virtual void slot0();virtual void slot1();virtual const void* GetRTTI();virtual void slot3();virtual Object* AsNode();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void* Category();void* field8;void* field10;Modifier* modifiers;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
Object** children;unsigned short capacity,count,field134,field136;
void* field138;
void* field140;
void* field148;
void* field150;
void* field158;
void* field160;
void* field168;
void* field170;
void* field178;
void* field180;
void* field188;
void* field190;
unsigned field198;unsigned short field19c;bool marked;};
bool FUN_141cd6830(Object* object,void* context){if(!object)return false;if(object->Category()){if(object->GetRTTI()==DAT_145c0bd50){object->marked=true;Modifier* modifier=object->modifiers;while(modifier){if(modifier->GetRTTI()==DAT_14609a138){modifier->context=context;return true;}modifier=modifier->next;}}return false;}else{Object* node=object?object->AsNode():0;if(node){unsigned count=node->count;for(unsigned i=0;i<count;++i){Object* child=node->children[i];if(child && !FUN_141cd6830(child,context))return false;}}}return true;}
}   // namespace f4m_141cd6830

// @f4 0x141cd6950
namespace f4m_141cd6950 {
// src: modding community and the named scene graph and particle layouts.
struct NiRTTI
{
    const char* m_pcName;         // 0x00
    const NiRTTI* m_pkBaseRTTI;   // 0x08
};

template <typename T>
struct NiPointer
{
    T* m_pObject;                 // 0x00
};

class NiAVObject;
class NiCollisionObject;
class NiNode;
class NiParticles;
class NiParticleSystem;
class NiPSysModifier;
class NiExtraDataContainer;
class NiInterpolator;
class NiFloatInterpolator;
class NiBoolInterpolator;
class NiParticlesData;
class NiSkinInstance;
class BSShaderProperty;
class NiAlphaProperty;
class BSMasterParticleSystem;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;   // 02
    virtual const NiNode* IsNodeConst() const;   // 03, the const form of the node cast
    virtual NiNode* IsNode();                // 04
    virtual void* IsSwitchNode();            // 05
    virtual void* IsFadeNode();              // 06
    virtual void* IsMultiBoundNode();        // 07
    virtual void* IsGeometry();              // 08
    virtual void* IsTriStrips();             // 09
    virtual void* IsTriShape();              // 0A
    virtual void* IsDynamicTriShape();       // 0B
    virtual void* IsSegmentedTriShape();     // 0C
    virtual void* IsSubIndexTriShape();      // 0D
    virtual void* IsNiGeometry();            // 0E
    virtual void* IsNiTriBasedGeom();        // 0F
    virtual void* IsNiTriShape();            // 10
    virtual NiParticles* IsParticlesGeom();  // 11
};

class NiTimeController;

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;   // 0x18
    NiExtraDataContainer* m_pkExtraData;
};

struct NiMatrix3
{
    float m_pEntry[3][4];         // 0x00
};

struct NiTransform
{
    NiMatrix3 m_kRotate;          // 0x00
    NiPoint3 m_kTranslate;        // 0x30
    float m_fScale;               // 0x3c
};

struct NiBound
{
    NiPoint3 m_kCenter;           // 0x00
    float m_fRadius;              // 0x0c
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;                          // 0x28
    NiTransform m_kLocal;                        // 0x30
    NiTransform m_kWorld;                        // 0x70
    NiBound m_kWorldBound;                       // 0xb0
    NiTransform m_kPreviousWorld;                // 0xc0
    NiPointer<NiCollisionObject> m_spCollisionObject;   // 0x100
    unsigned __int64 m_uFlags;                   // 0x108
    unsigned __int64 uiUserData;                 // 0x110
    float fFadeAmount;                           // 0x118
    unsigned char eMultType;                     // 0x11c
    unsigned char cMeshLODFadingLevel;           // 0x11d
    unsigned char ucCurrentMeshLODLevel;         // 0x11e
    unsigned char ucPreviousMeshLODLevel;        // 0x11f
};

class BSGeometry : public NiAVObject
{
public:
    NiBound kModelBound;                         // 0x120
    NiPointer<BSShaderProperty> spShaderProperty;
    NiPointer<NiAlphaProperty> spAlphaProperty;
    NiPointer<NiSkinInstance> spSkinInstance;
    void* pRendererData;                         // 0x148
    unsigned __int64 uiVertexDesc;               // 0x150
    unsigned char ucType;                        // 0x158
    bool Registered;                             // 0x159
};

class NiParticles : public BSGeometry
{
public:
    NiPointer<NiParticlesData> m_spModelData;
    unsigned short sFarFadeBegin;                // 0x168
    unsigned short sFarFadeEnd;                  // 0x16a
    unsigned short sNearFadeBegin;               // 0x16c
    unsigned short sNearFadeEnd;                 // 0x16e
};

template <typename T>
class NiTPointerList
{
public:
    struct Node;
    Node* m_pkHead;
    Node* m_pkTail;
    unsigned int m_uiCount;                      // 0x10
};

class NiParticleSystem : public NiParticles
{
public:
    NiTPointerList<NiPSysModifier*> m_kModifierList;   // 0x170
    float fLODEmitScale;                         // 0x188
    float fLODLastEmitScale;                     // 0x18c
    float fLODSizeScale;                         // 0x190
    float fEmitScale;                            // 0x194
    float m_fLastTime;                           // 0x198
    bool m_bResetSystem;                         // 0x19c
    bool m_bDynamicBounds;                       // 0x19d
    bool m_bWorldSpace;                          // 0x19e
};

template <typename T>
class NiTArray
{
public:
    virtual ~NiTArray();
    T* m_pBase;                                  // 0x08
    unsigned short m_usMaxSize;                  // 0x10
    unsigned short m_usSize;                     // 0x12
    unsigned short m_usESize;                    // 0x14
    unsigned short m_usGrowBy;                   // 0x16
};

class NiNode : public NiAVObject
{
public:
    NiTArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
    unsigned int DirtyState;                     // 0x138
    float fMeshLODFadeAmount;                    // 0x13c
};

class NiTimeController : public NiObject
{
public:
    unsigned short m_uFlags;                     // 0x10
    float m_fFrequency;                          // 0x14
    float m_fPhase;                              // 0x18
    float m_fLoKeyTime;                          // 0x1c
    float m_fHiKeyTime;                          // 0x20
    float m_fStartTime;                          // 0x24
    float m_fLastTime;                           // 0x28
    float m_fWeightedLastTime;                   // 0x2c
    float m_fScaledTime;                         // 0x30
    NiObjectNET* m_pkTarget;                     // 0x38
    NiPointer<NiTimeController> m_spNext;        // 0x40
};

class NiInterpController : public NiTimeController
{
};

class NiSingleInterpController : public NiInterpController
{
public:
    NiPointer<NiInterpolator> m_spInterpolator;
};

class NiPSysModifierCtlr : public NiSingleInterpController
{
public:
    BSFixedString m_kModifierName;
    NiPSysModifier* m_pkModifier;                // 0x58
};

class NiPSysEmitterCtlr : public NiPSysModifierCtlr
{
public:
    NiPointer<NiBoolInterpolator> m_spEmitterActiveInterpolator;
    NiFloatInterpolator* m_pkLastBirthRateInterpolator;
    float m_fLastScaledTime;                     // 0x70
    float fFracParticle;                         // 0x74
    bool m_bLastActive;                          // 0x78
};

class BSPSysMultiTargetEmitterCtlr : public NiPSysEmitterCtlr
{
public:
    BSMasterParticleSystem* pMasterParticleSystem;   // 0x80
    unsigned short usMaxFullEmitters;                // 0x88
};

class NiPSysModifier : public NiObject
{
};

class BSMasterParticleSystem : public NiNode
{
};

// RTTI records the traversal compares against.
extern const NiRTTI DAT_145c0bd50;   // NiParticleSystem
extern const NiRTTI DAT_145c0c388;   // NiPSysVolumeEmitter
extern const NiRTTI DAT_14609a138;   // BSPSysMultiTargetEmitterCtlr

class BSParticleSystemManager
{
protected:
    // src: PC_PDB_2019 0x141cd6950
    static bool CheckEmitterRecurse(NiAVObject* apObject, BSMasterParticleSystem* apMasterSystem);
};

// src: PC_PDB_2019 0x141cd6950
bool BSParticleSystemManager::CheckEmitterRecurse(NiAVObject* apObject, BSMasterParticleSystem* apMasterSystem)
{
    // Q14: The traversal and its early exits preserve the original branch layout.
    if (apObject == nullptr)
        return false;

    if (apObject->IsParticlesGeom() != nullptr)
    {
        if (apObject->GetRTTI() != &DAT_145c0bd50)
            return false;

        NiParticleSystem* pParticleSystem = static_cast<NiParticleSystem*>(apObject);
        if (!pParticleSystem->m_bWorldSpace)
            return false;

        NiTimeController* pController = pParticleSystem->m_spControllers.m_pObject;
        if (!pController)
            return false;

        while (pController ? pController->GetRTTI() != &DAT_14609a138 : false)
        {
            NiTimeController* nextController = pController->m_spNext.m_pObject;
            if (!nextController)
                return false;
            pController = nextController;
        }
        if (!pController)
            return false;

        BSPSysMultiTargetEmitterCtlr* pEmitterCtlr = static_cast<BSPSysMultiTargetEmitterCtlr*>(pController);
        NiPSysModifier* pModifier = pEmitterCtlr->m_pkModifier;

        if (apMasterSystem != nullptr && pEmitterCtlr->pMasterParticleSystem != apMasterSystem)
            return false;
        if (pModifier == nullptr)
            return false;

        const NiRTTI* pRTTI = pModifier->GetRTTI();
        while (pRTTI != nullptr)
        {
            if (pRTTI == &DAT_145c0c388)
                return true;
            pRTTI = pRTTI->m_pkBaseRTTI;
        }
        return false;
    }
    else
    {
        NiNode* pNode = apObject->IsNode();
        if (pNode != nullptr)
        {
            unsigned int uiChildren = pNode->m_kChildren.m_usSize;
            for (unsigned int i = 0; i < uiChildren; ++i)
            {
                NiAVObject* pChild = pNode->m_kChildren.m_pBase[i].m_pObject;
                if (pChild != nullptr && !CheckEmitterRecurse(pChild, apMasterSystem))
                    return false;
            }
        }
        return true;
    }
}
}   // namespace f4m_141cd6950

// @f4 0x141cd6ab0
namespace f4m_141cd6ab0 {
void* FUN_141cd6db0(void* object, const bool* flag);

// src: reasoned; FUN_141cd6db0 with the address of a copy of the flag. Name unknown.
void* FUN_141cd6ab0(void* object, bool flag)
{
    bool local = flag;
    return FUN_141cd6db0(object, &local);
}
}   // namespace f4m_141cd6ab0

// @f4 0x141cd6ae0
namespace f4m_141cd6ae0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141cd6ae0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141cd6ae0

// @f4 0x141cd6b70
namespace f4m_141cd6b70 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141cd6b70 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141cd6b70 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141cd6b70* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry141cd6b70* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_141cd6b70(void* context, Entry141cd6b70** item)
{
    EntryManager141cd6b70* manager = DAT_1458cd0a0;
    Entry141cd6b70* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141cd6b70

// @f4 0x141cd6bc0
namespace f4m_141cd6bc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141cd6bc0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141cd6bc0

// @f4 0x141cd6c20
namespace f4m_141cd6c20 {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141cd7060(Element* element);
void FUN_141b0f450(char* heap, int* state);
void FUN_141b0f2e0(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void FUN_141cd6c20(ElementList* list, bool freeStorage)
{
    for (Element* element : *list) {
        if (element) {
            FUN_141cd7060(element);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, element, false);
        }
    }
    if (list->allocator.data) {
        if (freeStorage)
            list->allocator.Deallocate();
        list->base.size = 0;
    }
}
}   // namespace f4m_141cd6c20

// @f4 0x141cd6d20
namespace f4m_141cd6d20 {
// FUN_141cd6d20: destroys every item an array points to with FUN_141cd7060 and returns its memory to the heap;
// empty slots are passed over. Returns 1. The array and its items are private stand-ins; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class Item;

void FUN_141cd7060(Item* item);

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_141cd6d20(ItemArray* items)
{
    for (Item* item : *items)
    {
        if (item)
        {
            FUN_141cd7060(item);
            GetMemoryManager().Deallocate(item, false);
        }
    }
    return 1;
}
}   // namespace f4m_141cd6d20

// @f4 0x141cd6db0
namespace f4m_141cd6db0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_141cd71a0(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_141cd6db0(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_141cd71a0(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_141cd6db0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141cd6db0

// @f4 0x141cd6e90
namespace f4m_141cd6e90 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_141cd6e90(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141cd6e90

// @f4 0x141cd6f10
namespace f4m_141cd6f10 {
// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

class NiRefObject {
public:
    virtual ~NiRefObject();

    volatile long m_uiRefCount;  // 08
};

class NiAVObject;
class NiNode;

class BSValueNode : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer(T* object) : m_pObject(object)
    {
        if (m_pObject) {
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
        }
    }

    T* m_pObject;
};

namespace BSModelDB {
struct DBTraits;
}

namespace BSResource {

template <class Traits>
class EntryDB;

template <class Traits, class DB>
class EntryDBTraits {
public:
    struct CArgs;
};

template <class T, class Args>
class Entry;

template <class EntryType, class DB>
class RHandleType {
public:
    RHandleType(RHandleType& other)
    {
        EntryType* entry = other.pEntry;
        other.pEntry = 0;
        pEntry = entry;
    }

    EntryType* pEntry;
};

}

typedef BSResource::RHandleType<
    BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BSModelDB::DBTraits> > ModelHandle;

// BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> with an initial reserve.
struct EmitterArray {
    EmitterArray(uint32_t reserve)
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        FUN_141b10d50(&base, functor, reserve, sizeof(NiAVObject*));
    }

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

class BSParticleSystemManager {
public:
    struct QueuedMPS {
        QueuedMPS(ModelHandle& aHandle, BSValueNode* apValueNode, unsigned int auiParticleCap, unsigned int auiIndex, bool abAlwaysLoaded);

        EmitterArray pEmitters;              // 00
        ModelHandle Handle;                  // 18
        NiPointer<BSValueNode> spValueNode;  // 20
        unsigned int uiParticleCap;          // 28
        unsigned int uiIndex;                // 2C
        bool bAlwaysLoaded;                  // 30
    };
};

// src: PC_PDB_2019 0x141cd6f10
BSParticleSystemManager::QueuedMPS::QueuedMPS(ModelHandle& aHandle, BSValueNode* apValueNode, unsigned int auiParticleCap, unsigned int auiIndex, bool abAlwaysLoaded)
    : pEmitters(16), Handle(aHandle), spValueNode(apValueNode), uiParticleCap(auiParticleCap), uiIndex(auiIndex), bAlwaysLoaded(abAlwaysLoaded)
{
}
}   // namespace f4m_141cd6f10

// @f4 0x141cd6fc0
namespace f4m_141cd6fc0 {
struct BSParticleSystemManager_QueuedMPS;  // BSParticleSystemManager::QueuedMPS
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSParticleSystemManager::QueuedMPS*, BSTArrayHeapAllocator>
struct BSParticleSystemManager_QueuedMPSPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141cd6fc0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSParticleSystemManager_QueuedMPSPtrArray::FUN_141cd6fc0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141cd6fc0
