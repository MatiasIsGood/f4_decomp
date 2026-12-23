// src/f4staging/f4blk_141d90000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141d91140
namespace f4m_141d91140 {
int FUN_141d905c0(void* a, uint32_t b);

struct Node {
    uint32_t items[8];
    Node* kids[1];
};

int FUN_141d91140(Node* node, void** arg)
{
    uint32_t count = *(uint32_t*)((uint8_t*)node + 0x68);
    int r = 1;
    if (count != 0)
    {
        Node** kid = (Node**)((uint8_t*)node + 0x20);
        uint32_t* item = (uint32_t*)node;
        do
        {
            if (*kid)
            {
                r = FUN_141d91140(*kid, arg);
                if (r != 1)
                    return r;
            }
            r = FUN_141d905c0(*arg, *item);
            if (r != 1)
                return r;
            item++;
            kid++;
            count--;
        } while (count != 0);
        if (*kid)
            r = FUN_141d91140(*kid, arg);
        return r;
    }
    return 1;
}
}   // namespace f4m_141d91140

// @f4 0x141d911d0
namespace f4m_141d911d0 {
extern "C" void FUN_141b14580(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void FUN_141d911d0(Map* m, DestroyFn fn, bool freeMem) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                fn(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (freeMem) {
            FUN_141b14580(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace f4m_141d911d0

// @f4 0x141d913f0
namespace f4m_141d913f0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141d95110(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141d91270(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141d913f0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141d91270(table, table->entries, keyHash, key, value, extra)) {
        FUN_141d95110(table);
    }
}
}   // namespace f4m_141d913f0

// @f4 0x141d91ef0
namespace f4m_141d91ef0 {
struct SceneObject;
struct SceneNode;

// Reference-counted base: the count follows the vtable and slot 1 frees the object.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    long refCount;
};

// The object attached to a scene object at 0x100; it points back at its owner.
struct AttachedObject : RefCountedObject
{
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void SetOwner(SceneObject* owner);

    SceneObject* owner;
};

struct SceneObject : RefCountedObject
{
    virtual void Slot10();
    virtual void Slot18();
    virtual SceneNode* AsNode();

    void ClearAttached()
    {
        AttachedObject* old = attached;
        if (old != NULL)
        {
            attached = NULL;
            old->DecRefCount();
        }
        if (attached != NULL && attached->owner != this)
            attached->SetOwner(this);
    }

    uint8_t unknown010[0xF0];
    AttachedObject* attached;
};

struct SceneNode : SceneObject
{
    uint8_t unknown108[0x20];
    SceneObject** children;
    unsigned short capacity;
    unsigned short childCount;
};

int FUN_141d91ef0(SceneObject* object, void* context)
{
    int result = 0;
    if (object != NULL)
    {
        object->ClearAttached();

        SceneNode* node = object->AsNode();
        if (node != NULL)
        {
            unsigned int count = node->childCount;
            for (unsigned int i = 0; i < count && result != 1; ++i)
            {
                SceneObject* child = node->children[i];
                result = FUN_141d91ef0(child, context);
            }
        }
    }
    return result;
}
}   // namespace f4m_141d91ef0

// @f4 0x141d91fe0
namespace f4m_141d91fe0 {
// src: PC_PDB_2019 0x141d91fe0
// BSVisit::TraverseScenegraphAVObjects<`anonymous namespace'::ScaleDynamicMassFunctor>: visits an object and,
// for a node, every child depth-first until the functor stops; this functor scales the mass of each dynamic body.

class NiNode;
class NiAVObject;

// src: modding community (NiObject virtuals: GetRTTI, then IsNode const / non-const)
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiAVObject> >, reduced)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;                  // 08
    unsigned short m_usMaxSize;  // 10
    unsigned short m_usSize;     // 12
};

// src: modding community (NiNode: the children array at +0x120)
class NiNode : public NiAVObject
{
public:
    char unk008[0x120 - 0x8];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 120
};

// src: PC_PDB_2019 (bhkNPCollisionObject)
class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
    float GetMass() const;
    bool SetMass(float afMass);
    bool IsBodyStaticOrKeyframed() const;
};

namespace BSVisit
{
    // src: PC_PDB_2019 (BSVisit::BSVisitControl)
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };

    template <class Functor>
    BSVisitControl TraverseScenegraphAVObjects(NiAVObject* apObject, Functor& arFunctor);
}

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::ScaleDynamicMassFunctor)
    struct ScaleDynamicMassFunctor
    {
        BSVisit::BSVisitControl operator()(NiAVObject* apObject)
        {
            bhkNPCollisionObject* pCollision = bhkNPCollisionObject::GetbhkNPCollisionObject(apObject);
            float fMass = pCollision->GetMass();
            if (!pCollision->IsBodyStaticOrKeyframed() && fMass > 0.0f)
                pCollision->SetMass(fMass * fScale);
            return BSVisit::kContinue;
        }

        float fScale;
    };
}

namespace BSVisit
{
    template <class Functor>
    BSVisitControl TraverseScenegraphAVObjects(NiAVObject* apObject, Functor& arFunctor)
    {
        BSVisitControl eResult = kContinue;
        if (apObject) {
            eResult = arFunctor(apObject);
            if (eResult == kContinue) {
                NiNode* pNode = apObject->IsNode();
                if (pNode) {
                    unsigned int uiCount = pNode->m_kChildren.GetSize();
                    for (unsigned int i = 0; i < uiCount && eResult != kStop; ++i)
                        eResult = TraverseScenegraphAVObjects(pNode->m_kChildren.GetAt(i), arFunctor);
                }
            }
        }
        return eResult;
    }

    template BSVisitControl TraverseScenegraphAVObjects<ScaleDynamicMassFunctor>(NiAVObject* apObject,
                                                                                 ScaleDynamicMassFunctor& arFunctor);
}
}   // namespace f4m_141d91fe0
