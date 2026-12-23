// src/f4staging/f4blk_141c50000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "NiPoint3.h"

// @f4 0x141c57220
namespace f4m_141c57220 {
class NiStream;
class BSPointerAllocator;

class NiObject {
public:
    virtual ~NiObject() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;
    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    void Destroy() throw() { DeleteThis(); }
    void DecRefCount() throw() {
        unsigned count = _InterlockedDecrement(&m_uiRefCount);
        if (!count) Destroy();
    }
};

class NiParticleSystem;

class NiPSysModifier : public NiObject {
public:
    char modifierState[8];
    unsigned m_uiOrder;
    void SetSystemPointer(NiParticleSystem *pkTarget) throw() {
        struct Dispatch { void *methods[44]; void (*set)(NiPSysModifier *, NiParticleSystem *) throw(); };
        (*reinterpret_cast<Dispatch **>(this))->set(this, pkTarget);
    }
};

class NiPSysModifierPtr {
public:
    NiPSysModifier *m_pObject;
    NiPSysModifierPtr(NiPSysModifier *p) throw() : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPSysModifierPtr(const NiPSysModifierPtr &o) throw() : m_pObject(o.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPSysModifierPtr() throw() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPSysModifierPtr &operator=(const NiPSysModifierPtr &o) throw() {
        NiPSysModifier *old = m_pObject;
        if (old != o.m_pObject) {
            if (o.m_pObject) o.m_pObject->IncRefCount();
            m_pObject = o.m_pObject;
            if (old) old->DecRefCount();
        }
        return *this;
    }
};

struct ModifierItem {
    ModifierItem *m_pkNext;
    ModifierItem *m_pkPrev;
    NiPSysModifierPtr m_element;
};

class NiParticles {
public:
    virtual void LinkObject(NiStream &kStream);
    char objectState[0x168];
};

extern void FUN_141bb6c50(NiParticles *self, NiStream &kStream) throw();
extern unsigned FUN_141bba200(NiStream *self) throw();
extern NiObject *FUN_141bba1a0(NiStream *self) throw();
extern void *FUN_141bb7450(BSPointerAllocator *self) throw();

class NiParticleSystem : public NiParticles {
public:
    ModifierItem *m_pkHead;
    ModifierItem *m_pkTail;
    unsigned m_uiCount;
    char pad[0x14];

    ModifierItem *NewItem() {
        return static_cast<ModifierItem *>(FUN_141bb7450(reinterpret_cast<BSPointerAllocator *>(&m_uiCount)));
    }
    __forceinline void AddHead(const NiPSysModifierPtr &element) {
        ModifierItem *pkNode = NewItem();
        pkNode->m_element = element;
        pkNode->m_pkPrev = 0;
        pkNode->m_pkNext = m_pkHead;
        if (m_pkHead) m_pkHead->m_pkPrev = pkNode;
        else m_pkTail = pkNode;
        m_uiCount++;
        m_pkHead = pkNode;
    }
    __forceinline void AddTail(const NiPSysModifierPtr &element) {
        ModifierItem *pkNode = NewItem();
        pkNode->m_element = element;
        pkNode->m_pkNext = 0;
        pkNode->m_pkPrev = m_pkTail;
        if (m_pkTail) m_pkTail->m_pkNext = pkNode;
        else m_pkHead = pkNode;
        m_pkTail = pkNode;
        m_uiCount++;
    }
    __forceinline void InsertBefore(ModifierItem *kPos, const NiPSysModifierPtr &element) {
        ModifierItem *pkNode = NewItem();
        pkNode->m_element = element;
        pkNode->m_pkNext = kPos;
        pkNode->m_pkPrev = kPos->m_pkPrev;
        if (kPos->m_pkPrev) kPos->m_pkPrev->m_pkNext = pkNode;
        else m_pkHead = pkNode;
        kPos->m_pkPrev = pkNode;
        m_uiCount++;
    }
    virtual void LinkObject(NiStream &kStream);
};

// src: PC_PDB_2019 0x141c57220
void NiParticleSystem::LinkObject(NiStream &kStream)
{
    FUN_141bb6c50(this, kStream);
    unsigned uiSize = FUN_141bba200(&kStream);
    for (unsigned i = 0; i < uiSize; i++) {
        NiPSysModifier *pkModifier = static_cast<NiPSysModifier *>(FUN_141bba1a0(&kStream));
        ModifierItem *pos = m_pkHead;
        if (!pos) {
            AddHead(NiPSysModifierPtr(pkModifier));
        } else {
            while (pos) {
                if (pos->m_element.m_pObject->m_uiOrder > pkModifier->m_uiOrder) {
                    InsertBefore(pos, NiPSysModifierPtr(pkModifier));
                    break;
                }
                pos = pos->m_pkNext;
            }
            if (!pos) AddTail(NiPSysModifierPtr(pkModifier));
        }
        pkModifier->SetSystemPointer(this);
    }
}
}   // namespace f4m_141c57220

// @f4 0x141c57610
namespace f4m_141c57610 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects.  src: RTTI
class NiObject {
};

// src: RTTI
class NiParticleSystem : public NiObject {
public:
    // NiParticleSystem::NiParticleSystem  // src: modding community (Buffout 4 PDB)
    NiParticleSystem* FUN_141c57f20();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiParticleSystem::CreateObject()
{
    MemoryContextScope context(62);
    void* memory = GetMemoryManager().FUN_141b0efd0(0x1A0, 0x10, true);  // sizeof(NiParticleSystem)
    if (memory) {
        return static_cast<NiParticleSystem*>(memory)->FUN_141c57f20();
    }
    return 0;
}
}   // namespace f4m_141c57610

// @f4 0x141c576a0
namespace f4m_141c576a0 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned* fence);

public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned alignment, bool aligned);
};

class NiParticlesData;

class NiPSysData {
    unsigned char particleData[0xB0];

public:
    NiPSysData(unsigned short maxParticles, bool hasColors, bool hasRotations);

    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    static void operator delete(void* storage);
};

class NiParticles {
protected:
    unsigned char particleGeometry[0x168];

public:
    explicit NiParticles(NiParticlesData* data);
    virtual ~NiParticles();
};

class NiPSysModifier;

class NiTPointerList {
    struct Link;
    Link* head;
    Link* tail;
    unsigned count;

public:
    NiTPointerList() : count(0)
    {
        head = 0;
        tail = 0;
    }
};

class NiParticleSystem : public NiParticles {
    NiTPointerList m_kModifierList;
    float fLODEmitScale;
    float fLODLastEmitScale;
    float fLODSizeScale;
    float fEmitScale;
    float m_fLastTime;
    bool m_bResetSystem;
    bool m_bDynamicBounds;
    bool m_bWorldSpace;

    virtual ~NiParticleSystem();
public:
    NiParticleSystem(unsigned short usMaxNumParticles, bool bHasColors, bool bHasRotations, bool bWorldSpace);
};

// src: PC_PDB_2019 0x141c576a0
NiParticleSystem::NiParticleSystem(unsigned short usMaxNumParticles, bool bHasColors, bool bHasRotations,
                                   bool bWorldSpace)
    : NiParticles(reinterpret_cast<NiParticlesData*>(new NiPSysData(usMaxNumParticles, bHasColors, bHasRotations)))
{
    m_bWorldSpace = bWorldSpace;
    fLODEmitScale = 1.0f;
    fLODLastEmitScale = 1.0f;
    fLODSizeScale = 1.0f;
    fEmitScale = 1.0f;
    m_fLastTime = -3.402823466e+38F;
    m_bResetSystem = false;
    m_bDynamicBounds = false;
}
}   // namespace f4m_141c576a0

// @f4 0x141c579f0
namespace f4m_141c579f0 {
class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf(); // inferred name
    long uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long count = _InterlockedDecrement(&uiRefCount);
        if (!count)
            DeleteSelf();
        return count;
    }
};
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& rhs) { return *this = rhs.m_pObject; }
    NiPointer(T* p) : m_pObject(p) { if (p) p->IncRefCount(); }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};
class NiRTTI;
class BSGeometry;
class NiSwitchNode;
class BSFadeNode;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual class BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    // Intervening virtual entries in the NiObject interface.
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual NiObject* CreateClone(class NiCloningProcess&);
    virtual void LoadBinary(class NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual void UnknownVirtual110();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
};
class NiObjectNET : public NiObject
{
public:
    BSFixedString name;
    NiPointer<NiTimeController> controllers;
    NiExtraDataContainer* extraData;
};

struct NiMatrix3 { float m_pEntry[3][4]; };  // three four-float rows
struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
struct NiBound { NiPoint3 center; float radius; };

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

class BSGeometry : public NiAVObject
{
public:
    NiBound modelBound;
    NiPointer<class NiProperty> properties[2]; // Shader and alpha properties.
    NiPointer<class NiSkinInstance> skinInstance;
    void* rendererData; // Inferred renderer data pointer.
    uint64_t vertexDesc;
    uint16_t uiUnknown158; // meaning unknown
};

class NiParticles : public BSGeometry
{
public:
    NiPointer<class NiParticlesData> m_spModelData;
    unsigned short sFarFadeBegin, sFarFadeEnd, sNearFadeBegin, sNearFadeEnd;
};
class NiParticleSystem;
class NiPSysModifier : public NiObject
{
public:
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void SetTarget(NiParticleSystem*); // inferred name
    BSFixedString m_kName;
    unsigned int m_uiOrder;
};

class BSPointerAllocator
{
public:
    void* Allocate();
};

template<class T>
class NiTListItem
{
public:
    NiTListItem* next;
    NiTListItem* prev;
    T element;
};

template<class T>
class NiTPointerAllocator : public BSPointerAllocator
{
public:
    unsigned int count;
};

template<class Alloc, class T>
class NiTPointerListBase
{
public:
    typedef NiTListItem<T> Node;
    Node* head;
    Node* tail;
    Alloc allocator;

protected:
    Node* NewItem()
    {
        return static_cast<Node*>(allocator.Allocate());
    }

public:
    void AddHead(const T& element)
    {
        Node* node = NewItem();
        node->element = element;
        node->prev = 0;
        node->next = head;
        if (head)
            head->prev = node;
        else
            tail = node;
        ++allocator.count;
        head = node;
    }

    void AddTail(const T& element)
    {
        Node* node = NewItem();
        node->element = element;
        node->next = 0;
        node->prev = tail;
        if (tail)
            tail->next = node;
        else
            head = node;
        tail = node;
        ++allocator.count;
    }

    void InsertBefore(Node* pos, const T& element)
    {
        Node* node = NewItem();
        node->element = element;
        node->next = pos;
        node->prev = pos->prev;
        if (pos->prev)
            pos->prev->next = node;
        else
            head = node;
        pos->prev = node;
        ++allocator.count;
    }
};

template<class T>
class NiTPointerList : public NiTPointerListBase<NiTPointerAllocator<uint64_t>, T> {};

class NiParticleSystem : public NiParticles
{
public:
    typedef NiTPointerList<NiPointer<NiPSysModifier> > ModifierList;
    ModifierList m_kModifierList;
    void AddModifier(NiPSysModifier* pkModifier);
};

// src: PC_PDB_2019 0x141c579f0
void NiParticleSystem::AddModifier(NiPSysModifier* pkModifier)
{
    ModifierList::Node* pos = m_kModifierList.head;
    if (!pos)
        m_kModifierList.AddHead(pkModifier);
    else
    {
        while (pos && pos->element->m_uiOrder <= pkModifier->m_uiOrder)
            pos = pos->next;
        if (pos)
            m_kModifierList.InsertBefore(pos, pkModifier);
        else
            m_kModifierList.AddTail(pkModifier);
    }
    pkModifier->SetTarget(this);
}
}   // namespace f4m_141c579f0
