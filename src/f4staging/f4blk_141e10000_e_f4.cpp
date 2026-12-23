// src/f4staging/f4blk_141e10000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include <type_traits>
#include "BSTArray.h"
#include <new>

// @f4 0x141e1e7e0
namespace f4m_141e1e7e0 {
// src: PC_PDB_2019 0x141e1e7e0
extern long DAT_145c08e70;extern unsigned DAT_146577360;
class NiRefObject{public:virtual ~NiRefObject(){_InterlockedDecrement(&DAT_145c08e70);}long refs;unsigned fC;};class NiObject:public NiRefObject{public:virtual ~NiObject(){}};
class hkReferencedObject{public:virtual void slot0();virtual void slot1();virtual void slot2();virtual void Release();union Count{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;}count;void FUN_141a71f90(void*);void AddReference(){if(count.words.size){long before,after;do{before=count.bits;Count next;next.bits=before;++next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);}}void RemoveReference(){if(count.words.size){long before,after;do{before=count.bits;Count next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);if((unsigned short)after==0)Release();}}};
template<class T>class hkRefPtr{public:T*value;void Reset(){if(value)value->RemoveReference();value=0;}~hkRefPtr(){Reset();}};class bhkCharacterRigidBody:public NiObject{public:hkRefPtr<hkReferencedObject>spCharRigidObject;virtual ~bhkCharacterRigidBody();};
bhkCharacterRigidBody::~bhkCharacterRigidBody(){if(spCharRigidObject.value)spCharRigidObject.value->FUN_141a71f90(0);spCharRigidObject.Reset();--DAT_146577360;}
}   // namespace f4m_141e1e7e0

// @f4 0x141e1e8c0
namespace f4m_141e1e8c0 {
class bhkCharacterRigidBody;

// src: PC_PDB_2019
struct hknpCharacterRigidBodyCinfo
{
private:
    std::aligned_storage<0xa0, 16>::type m_data; // src: reasoned opaque construction data
};

// src: PC_PDB_2019
struct bhkCharacterRigidBodyCinfo : hknpCharacterRigidBodyCinfo
{
};

// src: PC_PDB_2019
class __declspec(align(16)) hknpBSCharacterRigidBody : public hkReferencedObject
{
public:
    // src: PC_PDB_2019 0x141e1f410
    explicit hknpBSCharacterRigidBody(const hknpCharacterRigidBodyCinfo& info) throw(); // Q14: No constructor cleanup.

private:
    std::aligned_storage<0x90, 16>::type m_characterState; // src: reasoned opaque character state

public:
    bhkCharacterRigidBody* m_owner; // src: reasoned from the back pointer set during initialization

private:
    std::aligned_storage<0x10, 16>::type m_extensionState; // src: reasoned opaque derived state
};

// src: PC_PDB_2019
class NiObject : public NiRefObject
{
};

// src: PC_PDB_2019
class bhkCharacterRigidBody : public NiObject
{
public:
    void Init(const bhkCharacterRigidBodyCinfo& arInfo);

private:
    hkRefPtr<hkReferencedObject> spCharRigidObject; // src: PC_PDB_2019
};

// src: PC_PDB_2019
enum MEM_CONTEXT
{
    MEM_CONTEXT_CHARACTER_RIGID_BODY = 0x38 // src: reasoned allocation context for the character rigid body
};

// src: PC_PDB_2019 AutoMemContext
class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : m_previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = m_previousContext;
    }

private:
    uint32_t m_previousContext; // src: reasoned from restoring the previous allocation context
};

// src: PC_PDB_2019 0x141e1e8c0
void bhkCharacterRigidBody::Init(const bhkCharacterRigidBodyCinfo& arInfo)
{
    AutoMemContext context(MEM_CONTEXT_CHARACTER_RIGID_BODY);

    hknpBSCharacterRigidBody* body = new hknpBSCharacterRigidBody(arInfo);
    body->m_owner = this;
    spCharRigidObject.setAndDontIncrementRefCount(body);
}
}   // namespace f4m_141e1e8c0

// @f4 0x141e1e9b0
namespace f4m_141e1e9b0 {
class hknpBSWorld;
extern __declspec(thread) bool DAT_146a8d539;
extern "C" void FUN_141d6d890(hknpBSWorld* world);
extern "C" void FUN_141d6d8b0(hknpBSWorld* world);
extern "C" void FUN_141d6d8f0(hknpBSWorld* world);

class bhkWorldLock
{
public:
    explicit bhkWorldLock(hknpBSWorld* world) : m_world(world), m_mode(kWrite)
    {
        if (!DAT_146a8d539) {
            if (m_world) {
                FUN_141d6d890(m_world);
            }
        } else {
            m_world = nullptr;
            m_mode = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (m_world) {
            if (m_mode == kRead) {
                FUN_141d6d8f0(m_world);
            } else {
                FUN_141d6d8b0(m_world);
            }
        }
    }

private:
    enum Mode { kRead, kWrite, kNone };
    hknpBSWorld* m_world;
    Mode m_mode;
};

template <unsigned Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    typedef BSTArrayHeapAllocator Storage;

    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor
    {
        explicit AllocatorFunctor(Storage* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount,
                        uint32_t itemSize);
        void Deallocate();

    private:
        Storage* allocator;
    };
};

template <class T, class Heap>
class BSTArray : public Heap, public BSTArrayBase
{
public:
    uint32_t Add(const T& value)
    {
        BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor allocator(this);
        const uint32_t index = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != uint32_t(-1)) {
            T* element = static_cast<T*>(this->data) + index;
            if (element) {
                ::new (element) T(value);
            }
        }
        return index;
    }
};

class hknpCharacterRigidBody;
class bhkCharRigidBodyManager
{
public:
    struct SetCharRBLinVelCmd {
        hknpCharacterRigidBody* body;
        hkVector4f velocity;
        float deltaTime;
    };

    struct ThreadLocalCharRBDeferredCmds {
        BSTArray<SetCharRBLinVelCmd, BSTAlignedHeapArrayAllocator<16>::Storage> setLinearVelocity;
    };
};

class hknpCharacterRigidBody : public hkReferencedObject
{
public:
    void setLinearVelocity(const hkVector4f& velocity, const hkSimdFloat32& deltaTime, hkBool useAcceleration);

protected:
    hkUint8 m_bodyState[0x20 - sizeof(hkReferencedObject)];
    hknpBSWorld* m_world;
};

class hknpBSCharacterRigidBody : public hknpCharacterRigidBody
{
public:
    hknpBSWorld* getWorld() const { return m_world; }
    bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* GetDeferredCommands() const { return m_deferredCommands; }

private:
    hkUint8 m_characterState[0xb0 - sizeof(hknpCharacterRigidBody)];
    bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* m_deferredCommands;
};

class bhkCharacterRigidBody
{
public:
    void SetLinearVelocity(const hkVector4f& velocity, float deltaTime);

private:
    hkUint8 objectState[0x10];
    hkRefPtr<hknpBSCharacterRigidBody> spCharacter;
};

// src: PC_PDB_2019 0x141e1e9b0
void bhkCharacterRigidBody::SetLinearVelocity(const hkVector4f& velocity, float deltaTime)
{
    hknpBSCharacterRigidBody* character = spCharacter;
    if (character) {
        const bhkWorldLock lock(character->getWorld());
        bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* deferred = character->GetDeferredCommands();
        if (deferred) {
            const bhkCharRigidBodyManager::SetCharRBLinVelCmd command = { character, velocity, deltaTime };
            deferred->setLinearVelocity.Add(command);
        } else {
            character->setLinearVelocity(velocity, hkSimdFloat32(deltaTime), false);
        }
    }
}
}   // namespace f4m_141e1e9b0
