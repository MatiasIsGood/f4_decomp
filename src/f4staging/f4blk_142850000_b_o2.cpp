// src/f4staging/f4blk_142850000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <DirectXMath.h>
#include <new>

// @f4 0x14285b250
namespace f4m_14285b250 {
template <class T>
struct SceneLinks : BSTArrayHeapAllocator, BSTArrayBase {
    int find(T* item) const {
        int index = -1;
        for (unsigned i = 0; i < size && index == -1; ++i)
            if (static_cast<T**>(data)[i] == item)
                index = i;
        return index;
    }
    void removeAt(unsigned index) {
        unsigned remaining = size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        MoveItems(data, index, size - moved, moved, sizeof(T*));
        --size;
    }
};

struct SceneGroup;
struct SceneMember;
struct SceneOwner {
    char sceneState[0xf0];
    SceneLinks<SceneGroup> groups;
    SceneLinks<SceneMember> members;
};
struct SceneObject {
    char objectState[0x140];
    SceneLinks<SceneOwner> owners;
};
struct SceneMember {
    char memberState[0x140];
    SceneObject* object;
};
struct SceneLink {
    SceneLink* next;
    SceneLink* previous;
    SceneMember* member;
};
struct SceneGroup {
    char groupState[0x150];
    SceneLink* first;
    char listState[0x40];
    SceneLinks<SceneOwner> owners;
};
struct SceneFilter;
void* FUN_141cbc2b0(SceneFilter*, SceneObject*);

void FUN_14285b250(SceneOwner* owner, SceneFilter* filter, SceneGroup* group)
{
    int ownerIndex = group->owners.find(owner);
    if (ownerIndex != -1)
        group->owners.removeAt(ownerIndex);
    int groupIndex = owner->groups.find(group);
    if (groupIndex != -1)
        owner->groups.removeAt(groupIndex);
    SceneLink* link = group->first;
    while (link) {
        SceneMember*& value = link->member;
        link = link->next;
        SceneMember* member = value;
        if (member && (!filter || !FUN_141cbc2b0(filter, member->object))) {
            int objectOwnerIndex = member->object->owners.find(owner);
            if (objectOwnerIndex != -1)
                member->object->owners.removeAt(objectOwnerIndex);
            int memberIndex = owner->members.find(member);
            if (memberIndex != -1)
                owner->members.removeAt(memberIndex);
        }
    }
}
}   // namespace f4m_14285b250

// @f4 0x14285b4c0
namespace f4m_14285b4c0 {
// src: reasoned 0x14285b4c0
class BSCullingProcess;
class NiGeometry_x { public: char pad[0xbc]; int vertexCount; };
class NiAVObject {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual NiGeometry_x* AsGeometry();
    char pad[0x108 - 8];
    unsigned __int64 flags;
};
class NiRefObject { public: virtual ~NiRefObject(); virtual void v1(); virtual void v2(); };
class BSLight : public NiRefObject {
public:
    virtual bool IsDisabled();
    void AddObject(NiAVObject* apAVObject, BSCullingProcess* apCullingProcess, bool abActiveOnly);
    friend void FUN_14285b4c0(BSLight*, NiAVObject*, BSCullingProcess*, bool);
protected:
    void ParseObjectAddRadius(NiAVObject* apAVObject, BSCullingProcess* apCullingProcess, bool abActiveOnly);
};
void FUN_14285b4c0(BSLight* self, NiAVObject* obj, BSCullingProcess* cull, bool activeOnly)
{
    if (self->IsDisabled())
        return;
    if (!obj)
        return;
    NiGeometry_x* geom = obj->AsGeometry();
    if (!geom)
        return;
    if (activeOnly) {
        unsigned __int64 f = obj->flags;
        unsigned char b42 = (unsigned char)(f >> 42) & 1;
        if (!b42) {
            unsigned char b11 = (unsigned char)(f >> 11) & 1;
            if (!b11)
                return;
        }
    }
    if (obj->flags & 1)
        return;
    if (geom->vertexCount == 0)
        return;
    self->ParseObjectAddRadius((NiAVObject*)geom, cull, activeOnly);
}
}   // namespace f4m_14285b4c0

// @f4 0x14285b560
namespace f4m_14285b560 {
class NiNode;
class BSFadeNode;

class NiBound {
public:
    float fData[4];
};

class NiAVObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* IsNode();          // 20
    virtual void Unk05();
    virtual BSFadeNode* IsFadeNode();  // 30

    bool GetFlag(unsigned int uiBit) const { return ((m_uFlags >> uiBit) & 1) != 0; }

    char pad08[0xb0 - 0x08];
    NiBound m_kWorldBound;       // B0
    char padc0[0x108 - 0xc0];
    unsigned __int64 m_uFlags;   // 108
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* m_pBase;                  // 08
    unsigned short m_usMaxSize;  // 10
    unsigned short m_usSize;     // 12
    unsigned short m_usESize;    // 14
    unsigned short m_usGrowBy;   // 16
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiNode : public NiAVObject {
public:
    char pad110[0x120 - 0x110];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // 120
};

class BSFadeNode : public NiNode {
};

class BSCullingProcess {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual bool TestBaseVisibility(const NiBound& kBound);  // F8
};

class BSLight : public NiRefObject {
public:
    void AddObjectCullVis(NiAVObject* apAVObject, BSCullingProcess* apCullingProcess, bool abActiveOnly);
    void AddFadeNode(BSFadeNode* apFadeNode);
};

// src: PC_PDB_2019 0x14285b560
void BSLight::AddObjectCullVis(NiAVObject* apAVObject, BSCullingProcess* apCullingProcess, bool abActiveOnly)
{
    if (abActiveOnly && !apAVObject->GetFlag(42) && !apAVObject->GetFlag(11))
        return;
    if (!apAVObject)
        return;

    NiNode* pNode = apAVObject->IsNode();
    if (!pNode || !apCullingProcess->TestBaseVisibility(apAVObject->m_kWorldBound))
        return;

    unsigned int uiCount = pNode->m_kChildren.m_usSize;
    for (unsigned int i = 0; i < uiCount; ++i) {
        NiAVObject* pChild = pNode->m_kChildren.m_pBase[i];
        if (!pChild)
            continue;
        if (pChild->GetFlag(14)) {
            BSFadeNode* pFadeNode = pChild->IsFadeNode();
            if (pFadeNode) {
                if (apCullingProcess->TestBaseVisibility(apAVObject->m_kWorldBound))
                    AddFadeNode(pFadeNode);
                continue;
            }
        }
        AddObjectCullVis(pChild, apCullingProcess, abActiveOnly);
    }
}
}   // namespace f4m_14285b560

// @f4 0x14285b860
namespace f4m_14285b860 {
extern "C" __declspec(dllimport) int __stdcall SwitchToThread();

struct Request;

struct GuardedQueue;
void FUN_14285b6b0(GuardedQueue* queue, Request* request);

// Queue guarded by a simple yield lock at 0x160.
struct GuardedQueue
{
    uint8_t pad000[0x160];
    long lock;  // 0x160

    void FUN_14285b860(Request* request);
};

// Runs the queue operation while holding the lock, yielding the thread while it is taken.
void GuardedQueue::FUN_14285b860(Request* request)
{
    while (_InterlockedCompareExchange(&lock, 1, 0) == 1)
        SwitchToThread();
    _mm_mfence();
    FUN_14285b6b0(this, request);
    lock = 0;
}
}   // namespace f4m_14285b860

// @f4 0x14285b8d0
namespace f4m_14285b8d0 {
class Item_14285b8d0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void* Get();  // slot 4
};
void FUN_14285d8f0(void* object, void* value);

// Passes the item's slot-4 value to FUN_14285d8f0 when there is one.
void FUN_14285b8d0(void* object, Item_14285b8d0* item)
{
    if (item) {
        void* value = item->Get();
        if (value) {
            FUN_14285d8f0(object, value);
        }
    }
}
}   // namespace f4m_14285b8d0

// @f4 0x14285b910
namespace f4m_14285b910 {
// src: RTTI, the scene graph's primary inheritance chain.
class NiObject : public NiRefObject {};
class NiAVObject : public NiObject {};
class NiNode : public NiAVObject {};
class BSFadeNode : public NiNode {
    template <class T> friend class NiPointer;
};
class NiLight;

// src: PC_PDB_2019, reference-counted scene object pointer.
template <class T>
class NiPointer {
public:
    NiPointer(T* object) : m_pObject(object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    // src: reasoned name for initializing a lookup view.
    enum Borrowed { Borrow };
    NiPointer(T* object, Borrowed) : m_pObject(object) {}

    // Q14: Keep the pointer load in the deletion path after the reference-count update.
    ~NiPointer() throw()
    {
        if (m_pObject) {
            const long count = DecrementReference(m_pObject);
            if (count == 0)
                m_pObject->DeleteThis();
        }
    }

private:
    // src: reasoned name for the atomic reference count update.
    static long DecrementReference(T* object)
    {
        return _InterlockedDecrement(reinterpret_cast<long*>(&object->m_uiRefCount));
    }

    T* m_pObject; // src: reasoned name for the retained object.
};

// src: PC_PDB_2019, list type and specialization in the Remove symbol.
template <class T>
class NiTPointerAllocator;
template <class T>
class NiTListItem;

template <class Allocator, class T>
class NiTListBase {
protected:
    virtual ~NiTListBase();

    // src: reasoned names for the doubly linked list state.
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    unsigned int m_uiCount;
};

template <class Allocator, class T>
class NiTPointerListBase : public NiTListBase<Allocator, T> {
public:
    // src: PC_PDB_2019 0x14285f3a0
    T Remove(const T& item) throw(); // Q14: The removal call has no exception cleanup in this build.
    T RemovePos(void*& position) throw(); // src: PC_PDB_2019 0x14285f860
};

template <class T>
class FadeNodeListT : public NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, T> {
public:
    // src: PC_PDB_2019 0x14285f7b0
    void RemoveItem(BSFadeNode* node, void* position) throw()
    {
        if (!position) {
            // Q14: The scoped reference owns the node while the list reads the lookup key.
            static_assert(sizeof(T) == sizeof(position), "Lookup key must fit in the cursor storage");
            static_assert(__alignof(T) <= __alignof(void*), "Lookup key must use pointer alignment");
            const T* key = ::new (&position) T(node, T::Borrow);
            const T retainedNode(node);
            const T removed = this->Remove(*key);
        } else {
            this->RemovePos(position);
        }
    }

};

// src: PC_PDB_2019, aligned position and rotation types in BSLight.
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

class NiMatrix3 {
    NiPoint3A m_aafEntry[3]; // src: reasoned name for the matrix rows.
};

// src: PC_PDB_2019, BSLight layout through FadeNodeListLock.
class BSLight : public NiRefObject {
public:
    void RemoveFadeNode(BSFadeNode* apGeom);

private:
    float fLODDimmer;
    float fLuminance;
    unsigned int usFrustumCull;
    DirectX::XMFLOAT4X4A kGoboProjection;
    NiMatrix3 kShapeRotation;
    NiPoint3A bPointPosition;
    union {
        float fCenterAndHalfExtents[6];
        float fRadius;
        float fSpotParam[2];
    };
    NiPointer<NiLight> spLight;
    FadeNodeListT<NiPointer<BSFadeNode> > lFadeNodeList;
    BSSpinLock FadeNodeListLock;
};

// src: PC_PDB_2019 0x14285b910
void BSLight::RemoveFadeNode(BSFadeNode* apGeom)
{
    BSAutoLock<BSSpinLock> lock(FadeNodeListLock);
    lFadeNodeList.RemoveItem(apGeom, nullptr);
}
}   // namespace f4m_14285b910

// @f4 0x14285bb70
namespace f4m_14285bb70 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

extern "C" {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_146723a10;
void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, int, int, unsigned char);
__int64 FUN_1427d04c0(__int64);
__int64 FUN_141b41d40(__int64, __int64);
void FUN_141b97820(__int64, __int64);
void FUN_141b41e60(__int64);
}

void FUN_14285bb70(__int64 dummy)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    __int64 result = (__int64)FUN_141b0efd0(DAT_1438cc980, 0x1c0, 0x10, 1);
    if (result != 0) {
        result = FUN_1427d04c0(result);
    }
    __int64 old = (__int64)DAT_146723a10;
    if (old != result) {
        __int64 prev = old;
        if (result != 0) {
            _InterlockedIncrement((long*)((char*)result + 8));
        }
        old = result;
        DAT_146723a10 = (void*)result;
        if (prev != 0) {
            if (_InterlockedDecrement((long*)((char*)prev + 8)) == 0) {
                ((vc0*)prev)->s1();
            }
            old = (__int64)DAT_146723a10;
        }
    }
    __int64 temp;
    __int64 str = FUN_141b41d40((__int64)&temp, (__int64)"fence");
    FUN_141b97820(old, str);
    FUN_141b41e60((__int64)&temp);
}
}   // namespace f4m_14285bb70

// @f4 0x14285bc30
namespace f4m_14285bc30 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

extern RefCounted* DAT_146723a10;

void FUN_14285bc30()
{
	RefCounted* pObject = DAT_146723a10;
	if (pObject)
	{
		DAT_146723a10 = 0;
		if (_InterlockedDecrement(&pObject->iRefCount) == 0)
			pObject->DeleteThis();
	}
}
}   // namespace f4m_14285bc30

// @f4 0x14285bc60
namespace f4m_14285bc60 {
struct NiRTTI {
    const char* m_pcName;           // src: reasoned name from the type descriptor
    const NiRTTI* m_pkBaseRTTI;     // src: reasoned name from the base type chain
};

extern const NiRTTI DAT_145c09018;
extern const NiRTTI DAT_145c0a478;

class NiRefObject { // src: RTTI
public:
    virtual ~NiRefObject();
    virtual void DeleteThis(); // src: reasoned name from the reference release

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount() {
        const unsigned int count = static_cast<unsigned int>(_InterlockedDecrement(&m_uiRefCount));
        if (count == 0)
            DeleteThis();
    }

private:
    volatile long m_uiRefCount; // src: reasoned name from the atomic reference count
};

template <class T>
class NiPointer { // src: PC_PDB_2019, BSLight::spLight
public:
    NiPointer& operator=(T* object) {
        T* previous = m_pObject;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* m_pObject; // src: reasoned name from the reference assignment
};

class NiObject : public NiRefObject { // src: RTTI
public:
    virtual const NiRTTI* GetRTTI() const; // src: PC_PDB_2019, NiLight vtable slot 2

    static bool IsKindOf(const NiRTTI* type, const NiObject* object) {
        if (!object)
            return false;
        return object->IsKindOf(type);
    }

    bool IsKindOf(const NiRTTI* type) const { // src: reasoned name from the base type search
        for (const NiRTTI* current = GetRTTI(); current; current = current->m_pkBaseRTTI) {
            if (current == type)
                return true;
        }
        return false;
    }
};

class NiExtraData;
class NiTimeController;
class NiNode;

class NiObjectNET : public NiObject { // src: RTTI
    const char* m_kName;                      // src: modding community
    NiPointer<NiTimeController> m_spControllers;
    NiExtraData** m_ppkExtraData;
};

__declspec(align(16)) struct NiPoint3A { // src: PC_PDB_2019, BSLight::bPointPosition
    float x;
    float y;
    float z;

    NiPoint3A& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};

struct NiMatrix3 { // src: PC_PDB_2019, BSLight::kShapeRotation
    NiPoint3A rows[3]; // src: reasoned name from the matrix layout
};

struct NiTransform { // src: modding community
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

class NiAVObject : public NiObjectNET { // src: RTTI
public:
    NiNode* m_pkParent;     // src: modding community
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class NiLight : public NiAVObject {}; // src: RTTI

namespace DirectX {
__declspec(align(16)) struct XMFLOAT4X4A { // src: PC_PDB_2019, BSLight::kGoboProjection
    float m[4][4];
};
}

class BSFadeNode;
class BSMultiBoundNode;
class BSPortal;
class BSPortalGraph;
class BSCullingProcess;
class BSGeometry;
class NiCamera;
class NiTexture;

template <class T>
class FadeNodeListT { // src: PC_PDB_2019, BSLight::lFadeNodeList
    struct Node {
        T item;
        Node* next;
    };

    Node* head; // src: reasoned names for the list state
    Node* tail;
    Node* freeNodes;
    unsigned int size;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {}; // src: PC_PDB_2019, BSLight::kPortals

class BSLight : public NiRefObject { // src: PC_PDB_2019, BSLight layout
public:
    virtual void SetLight(NiLight* apLight);

private:
    float fLODDimmer;
    float fLuminance;
    unsigned int usFrustumCull;
    DirectX::XMFLOAT4X4A kGoboProjection;
    NiMatrix3 kShapeRotation;
    NiPoint3A bPointPosition;
    union {
        float fCenterAndHalfExtents[6];
        float fRadius;
        float fSpotParam[2];
    };
    NiPointer<NiLight> spLight;
    FadeNodeListT<NiPointer<BSFadeNode> > lFadeNodeList;
    BSSpinLock FadeNodeListLock;
    void* kGeomListFence;
    BSTArray<BSMultiBoundNode*, BSTArrayHeapAllocator> kMultiboundRooms;
    BSTArray<BSPortal*, BSTArrayHeapAllocator> kPortals;
    BSTArray<NiNode*, BSTArrayHeapAllocator> kProcessedNodes;
    BSPortalGraph* pPortalGraph;
    BSCullingProcess* pCullingProcess;
    NiPointer<BSGeometry> spGeometry;
    NiPointer<NiCamera> spCamera;
    NiPointer<NiTexture> spGoboTexture;
    unsigned int uiAddFadeNodeLock;
    unsigned int LensFlareLastFrame;
    unsigned int LensFlareFrameCount;
    unsigned int LensFlareIndex;
    bool bPointLight;
    bool bAmbientLight;
    bool bDynamicLight;
};

// src: PC_PDB_2019 0x14285bc60
void BSLight::SetLight(NiLight* apLight) {
    spLight = apLight;
    bPointLight = NiObject::IsKindOf(&DAT_145c09018, apLight);
    if (bPointLight && bDynamicLight)
        bPointPosition = apLight->m_kWorld.translate;
    if (!bPointLight)
        fLODDimmer = 1.0f;
    if (!apLight) {
        bAmbientLight = false;
        return;
    }
    bAmbientLight = apLight->IsKindOf(&DAT_145c0a478);
}
}   // namespace f4m_14285bc60
