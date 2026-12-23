// src/f4staging/f4blk_1401c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"

// @f4 0x1401c6080
namespace f4m_1401c6080 {
void FUN_1402f7bf0(void* item, void* context);

struct Slot
{
    void* unk00;
    void* unk08;
};

struct SlotArray
{
    Slot* slots;
};

void FUN_1401c6080(SlotArray* array, uint32_t index, uint32_t count, void* context)
{
    Slot* slot = &array->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot != 0)
            FUN_1402f7bf0(slot, context);
        ++slot;
    }
}
}   // namespace f4m_1401c6080

// @f4 0x1401c6100
namespace f4m_1401c6100 {
struct Entry
{
    uint64_t first;
    uint64_t second;
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint64_t first;
    uint64_t second;
};

int FUN_1401c6100(Container* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (target->first == object->entries[startIndex].first &&
            target->second == object->entries[startIndex].second)
            result = startIndex;
    }
    return result;
}
}   // namespace f4m_1401c6100

// @f4 0x1401c6150
namespace f4m_1401c6150 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_1401c4fc0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1401c6150(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_1401c4fc0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401c6150

// @f4 0x1401c61c0
namespace f4m_1401c61c0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_1401c51e0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1401c61c0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_1401c51e0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401c61c0

// @f4 0x1401c6230
namespace f4m_1401c6230 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_1401c5350(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1401c6230(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_1401c5350(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401c6230

// @f4 0x1401c62a0
namespace f4m_1401c62a0 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_1401c6590(void* object, Holder** holder);

void FUN_1401c62a0(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_1401c6590(object, &holderPtr);
}
}   // namespace f4m_1401c62a0

// @f4 0x1401c62d0
namespace f4m_1401c62d0 {
class TBO_InstanceData;

class TESForm
{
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
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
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
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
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
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual bool IsBoundObject() const;  // 170
};

class BGSObjectInstance
{
public:
	bool operator==(const BGSObjectInstance& rhs) const { return object == rhs.object && instanceData == rhs.instanceData; }
	TESForm* object;                 // 00
	TBO_InstanceData* instanceData;  // 08
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
	unsigned Add(const T& item);
	const T& operator[](unsigned i) const { return static_cast<const T*>(this->data)[i]; }
	unsigned Find(const T& item) const
	{
		unsigned found = 0xFFFFFFFF;
		for (unsigned i = 0; i < size; ++i) {
			if (found != 0xFFFFFFFF)
				break;
			if (item == (*this)[i])
				found = i;
		}
		return found;
	}
};

struct BuildObjectArrayFunctor
{
	BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>* pArray;

	bool operator()(const BGSObjectInstance& arObject) const
	{
		if (arObject.object && arObject.object->IsBoundObject()) {
			if (pArray->Find(arObject) == 0xFFFFFFFF)
				pArray->Add(arObject);
		}
		return true;
	}
};

struct BIPOBJECT
{
	BGSObjectInstance instance;  // 00
	uint8_t unk10[0x48];
};

class BipedAnim
{
public:
	template <class F> void ForEachBipedObject(const F& visitor) const;

	uint8_t unk00[0x10];
	BIPOBJECT objects[44];  // 10
};

// src: PC_PDB_2019 0x1401c62d0
template <>
void BipedAnim::ForEachBipedObject<BuildObjectArrayFunctor>(const BuildObjectArrayFunctor& visitor) const
{
	for (int i = 0; i < 44; ++i)
		visitor(objects[i].instance);
}
}   // namespace f4m_1401c62d0

// @f4 0x1401c63b0
namespace f4m_1401c63b0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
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

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A bounding sphere.  src: RTTI (NiBound); layout src: reasoned
struct NiBound {
    float center[3];
    float radius;
};

// The collision object of a scene-graph object.  src: RTTI
class NiCollisionObject;

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    T* get() const { return ptr; }

    T* ptr;
};

// An object in the scene graph.  src: RTTI; layout src: modding community (CommonLibF4 NiAVObject)
class NiAVObject {
public:
    uint8_t pad00[0xb0];
    NiBound worldBound;                           // src: reasoned (+0xb0)
    uint8_t padC0[0x40];
    NiPointer<NiCollisionObject> collisionObject;  // src: modding community (CommonLibF4, +0x100)
};

// An array of scene-graph pointers.  src: modding community (Buffout 4 PDB, name); layout src: modding community
// (CommonLibF4 NiTArray)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;
    uint16_t growBy;
};

// A scene-graph node with children.  src: RTTI; layout src: reasoned (children at +0x120)
class NiNode : public NiAVObject {
public:
    // NiNode::ForEachChild<_lambda_61e0ec467b3df0da4e0b6deaa1d5790b_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult FUN_1401c63b0(F& functor);

    uint8_t pad108[0x18];
    NiTObjectArray<NiPointer<NiAVObject> > children;
};

// The parts an actor wears.  src: RTTI
class BipedAnim {
public:
    // BipedAnim::AddMissingBones  // src: modding community (Buffout 4 PDB)
    static void FUN_1401c1d50(NiNode* skeleton, NiAVObject* object, NiNode* root);
};

// _lambda_61e0ec467b3df0da4e0b6deaa1d5790b_: adds the missing bones of each child (its type has no name in C++).
struct AddBones61e0ec46 {
    BSContainer::ForEachResult operator()(NiAVObject* child)
    {
        BipedAnim::FUN_1401c1d50(skeleton, child, root);
        return BSContainer::kContinue;
    }

    NiNode*& skeleton;
    NiNode*& root;
};

// Calls the lambda on each child until it says to stop.
template <>
BSContainer::ForEachResult NiNode::FUN_1401c63b0<AddBones61e0ec46>(AddBones61e0ec46& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; result == BSContainer::kContinue && i < children.freeIndex; ++i) {
        NiAVObject* child = children.data[i].get();
        if (child) {
            result = functor(child);
        }
    }
    return result;
}
}   // namespace f4m_1401c63b0

// @f4 0x1401c6420
namespace f4m_1401c6420 {
class Child_1401c6420 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void* GetTarget();
};

struct Owner_1401c6420 {
    char pad000[0x128];
    Child_1401c6420** children;     // 0x128
    char pad130[2];
    uint16_t childCount;            // 0x132
};

struct Closure_1401c6420 {
    void** result;                  // 0x00
    void* context;                  // 0x08
    uint32_t* mode;                 // 0x10
    uint8_t* flag;                  // 0x18
};

void* FUN_1401c3a10(void* context, void* target, void* zero, uint32_t mode, uint8_t flag);

int FUN_1401c6420(Owner_1401c6420* owner, Closure_1401c6420* closure)
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= owner->childCount)
            done = true;
        else
        {
            Child_1401c6420* child = owner->children[i];
            if (child)
            {
                void* target = child->GetTarget();
                if (target)
                    *closure->result = FUN_1401c3a10(closure->context, target, 0, *closure->mode, *closure->flag);
            }
            ++i;
        }
    }
    return 1;
}
}   // namespace f4m_1401c6420

// @f4 0x1401c64b0
namespace f4m_1401c64b0 {
// src: PC_PDB_2019 class and member names, with scene object layouts from the modding community.
class BSFixedString;
class NiExtraData;
class NiTimeController;
class NiCollisionObject;
class NiNode;
class TESObjectREFR;

class NiObject : public NiRefObject
{
};

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;

    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** m_ppkExtra;
    uint16_t m_usExtraDataSize;
    uint16_t m_usMaxSize;
};

class NiMatrix3
{
public:
    float m_aafEntry[3][4];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiTransform m_kPreviousWorld;
    NiBound m_kWorldBound;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
    TESObjectREFR* m_pkUserData;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

namespace BSContainer
{
    // src: PC_PDB_2019 enum type. The enumerator describes completing the traversal.
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: Reasoned names for the attachment key checked before queuing a detach.
class NiExtraData : public NiObject
{
public:
    const char* m_kName;
};

class BipedAttachmentExtraData : public NiExtraData
{
public:
    const char* parentName;
    const char* attachmentName;
    uint32_t partID;
    bool firstPerson;
};

// src: PC_PDB_2019 handle type and task queue member.
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TaskQueueInterface
{
public:
    void QueueBiped3DDetach(ObjectRefHandle owner, NiAVObject* __restrict child, bool deferRemoval);
};

class TESForm;
class TESObjectARMA;
class TESModel;
class BGSObjectInstanceExtra;
class BShkbAnimationGraph;
class BSAnimationGraphManager;
class BGSTextureSet;

// src: Modding community biped inventory layout. The attachment key names are reasoned.
struct BIPOBJECT
{
    TESForm* item;
    const BGSObjectInstanceExtra* modExtra;
    uint32_t slot;
    uint32_t partID;
    TESObjectARMA* addon;
    TESModel* part;
    NiPointer<NiAVObject> partClone;
    BShkbAnimationGraph* animationGraph;
    BSAnimationGraphManager* graphManager;
    BGSTextureSet* textureSet;
    NiPointer<NiAVObject> attachParent;
    NiPointer<NiAVObject> attachChild;
};

class BipedAnim
{
public:
    uint32_t refCount;
    NiPointer<NiNode> root;
    BIPOBJECT objects[44];
    BIPOBJECT bufferedObjects[44];
    ObjectRefHandle actorRef;
};

extern const BSFixedString DAT_146542bd8;
extern TaskQueueInterface* DAT_145ac64f0;

// src: Reasoned names for the detach operation's captures.
struct QueueBipedDetach
{
    const BIPOBJECT& part;
    const bool& firstPerson;
    BipedAnim* const& biped;
    const bool& deferRemoval;

    BSContainer::ForEachResult operator()(NiAVObject* child) const
    {
        if (!child)
            return BSContainer::kContinue;

        const BipedAttachmentExtraData* attachment =
            static_cast<const BipedAttachmentExtraData*>(child->GetExtraData(DAT_146542bd8));
        if (attachment && attachment->partID == part.partID && attachment->firstPerson == firstPerson)
            DAT_145ac64f0->QueueBiped3DDetach(biped->actorRef, child, deferRemoval);

        return BSContainer::kContinue;
    }
};

class NiNode : public NiAVObject
{
public:
    template <class Functor>
    BSContainer::ForEachResult ForEachChild(const Functor& aFunctor) const;

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
};

// src: PC_PDB_2019 0x1401c64b0
template <>
BSContainer::ForEachResult NiNode::ForEachChild<QueueBipedDetach>(const QueueBipedDetach& aFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t index = 0; result == BSContainer::kContinue && index < m_kChildren.m_usSize; ++index)
    {
        NiAVObject* child = m_kChildren.m_pBase[index].m_pObject;
        result = aFunctor(child);
    }
    return result;
}
}   // namespace f4m_1401c64b0

// @f4 0x1401c6570
namespace f4m_1401c6570 {
// Second argument points at an 8-byte value the callee reads.
void FUN_1401c6590(void* owner, void* value);

void FUN_1401c6570(void* owner, void* value)
{
    void* saved = value;
    FUN_1401c6590(owner, &saved);
}
}   // namespace f4m_1401c6570

// @f4 0x1401c6590
namespace f4m_1401c6590 {
// addr: 0x1401c6590

namespace BGSMod {
namespace Attachment {
class Mod_1401c6590
{
public:
    char m_pad00[0x10];
    unsigned int uiFormFlags;   // +0x10
};
}
}

// One typed block of a data buffer: byte size and type id packed together.
struct BSDataBufferBlock_1401c6590
{
    unsigned int uiSize : 24;
    unsigned int uiType : 8;
};

template <unsigned int N>
class BSTDataBuffer_1401c6590
{
public:
    char* pData;            // +0x00
    unsigned int uiSize;    // +0x08

    template <class T>
    unsigned int GetData(unsigned int auiType, T*& arpData) const
    {
        arpData = 0;
        if (pData)
        {
            const BSDataBufferBlock_1401c6590* pBlock = (const BSDataBufferBlock_1401c6590*)(pData + uiSize);
            if (pBlock)
            {
                unsigned int uiOffset = 0;
                for (unsigned int i = 0; i < N; ++i, ++pBlock)
                {
                    if (pBlock->uiType == auiType)
                    {
                        arpData = (T*)(pData + uiOffset);
                        return pBlock->uiSize / sizeof(T);
                    }
                    if (pBlock->uiType == 0xff)
                    {
                        break;
                    }
                    uiOffset += pBlock->uiSize;
                }
            }
        }
        return 0;
    }
};

struct ModIndexData_1401c6590
{
    unsigned int uiModID;       // +0x00
    unsigned char ucAttachIndex;// +0x04
    unsigned char ucRank;       // +0x05
    bool bDisabled;             // +0x06
};

struct ModIndexFunctor_1401c6590;

class BGSObjectInstanceExtra_1401c6590
{
public:
    char m_pad00[0x18];
    const BSTDataBuffer_1401c6590<1>* pData;  // +0x18
    unsigned short usItemIndex;     // +0x20

    void FUN_1401c6590(ModIndexFunctor_1401c6590& arFunctor) const;
};

BGSMod::Attachment::Mod_1401c6590* FUN_14003ca20(unsigned int auiModID);   // BGSObjectInstanceExtra::GetModFromID

struct ApplyModFunctor_1401c6590
{
    BGSMod::Attachment::Mod_1401c6590* pMod;
    unsigned char* pucAttachIndex;
    void* pTarget;
    void* pUser;
};

void FUN_1401c64b0(void* apObject, ApplyModFunctor_1401c6590& arFunctor);

inline void ApplyToObject(void* apObject, void* apUser, BGSMod::Attachment::Mod_1401c6590* apMod, unsigned char* apucAttachIndex, void* apTarget)
{
    ApplyModFunctor_1401c6590 functor = { apMod, apucAttachIndex, apTarget, apUser };
    FUN_1401c64b0(apObject, functor);
}

struct ModVisitor_1401c6590
{
    void** ppObject;    // +0x00
    void* target;       // +0x08
    void* pUser;        // +0x10

    void operator()(BGSMod::Attachment::Mod_1401c6590* apMod, unsigned char aucAttachIndex)
    {
        ApplyToObject(*ppObject, pUser, apMod, &aucAttachIndex, &target);
    }
};

struct FilteredModVisitor_1401c6590
{
    const bool* pbSkipFlagged;
    ModVisitor_1401c6590* pVisitor;

    void operator()(BGSMod::Attachment::Mod_1401c6590* apMod, const unsigned char& aucAttachIndex)
    {
        if (*pbSkipFlagged && ((unsigned char)(apMod->uiFormFlags >> 7) & 1))
        {
            return;
        }
        (*pVisitor)(apMod, aucAttachIndex);
    }
};

struct ModIndexFunctor_1401c6590
{
    FilteredModVisitor_1401c6590* pFunctor;

    void operator()(ModIndexData_1401c6590& arData)
    {
        BGSMod::Attachment::Mod_1401c6590* pMod = FUN_14003ca20(arData.uiModID);
        if (pMod)
        {
            const bool bDisabled = arData.bDisabled;
            FilteredModVisitor_1401c6590& rFunctor = *pFunctor;
            if (!bDisabled)
                rFunctor(pMod, arData.ucAttachIndex);
        }
    }
};

// src: public PC_PDB_2019 0x1401c6590 BGSObjectInstanceExtra::ForEachModIndexData
void BGSObjectInstanceExtra_1401c6590::FUN_1401c6590(ModIndexFunctor_1401c6590& arFunctor) const
{
    if (pData)
    {
        ModIndexData_1401c6590* pIndexData;
        unsigned int uiCount = pData->GetData(0, pIndexData);
        for (unsigned int i = 0; i < uiCount; ++i)
        {
            arFunctor(pIndexData[i]);
        }
    }
}
}   // namespace f4m_1401c6590

// @f4 0x1401c6870
namespace f4m_1401c6870 {
// An entry of the local form ID table: two 64-bit words compared as a unit.
struct ScopeEntry {
    uint64_t low;
    uint64_t high;
};

// Table of scope entries with the element count in the functor vtable slot
// that follows the allocator pointer.
struct ScopeTable {
    ScopeEntry* entries;
    uint64_t unused;
    uint32_t size;
};

// Returns true when no entry of the table matches the given 16-byte key.
bool FUN_1401c6870(ScopeTable* table, const ScopeEntry* key) {
    uint32_t index = 0;
    uint32_t found = 0xFFFFFFFF;
    for (; index < table->size && found == 0xFFFFFFFF; ++index) {
        const ScopeEntry& entry = table->entries[index];
        if (key->low == entry.low && key->high == entry.high) {
            found = index;
        }
    }
    return found != 0xFFFFFFFF;
}
}   // namespace f4m_1401c6870

// @f4 0x1401c68d0
namespace f4m_1401c68d0 {
struct BindingKey
{
    const void* handler;
    const void* context;

    bool operator==(const BindingKey& other) const
    {
        return handler == other.handler && context == other.context;
    }
};

struct BindingArray
{
    const BindingKey* entries;
    void* allocator;
    uint32_t count;
};

bool FUN_1401c68d0(const BindingArray* bindings, const BindingKey& key)
{
    uint32_t index = 0;
    uint32_t found = uint32_t(-1);
    const uint32_t count = bindings->count;
    if (count)
    {
        size_t byteOffset = 0;
        do
        {
            if (found != uint32_t(-1))
                break;
            const BindingKey* entry = reinterpret_cast<const BindingKey*>(
                reinterpret_cast<const uint8_t*>(bindings->entries) + byteOffset);
            if (key == *entry)
                found = index;
            ++index;
            byteOffset += sizeof(BindingKey);
        } while (index < count);
    }
    return found != uint32_t(-1);
}
}   // namespace f4m_1401c68d0

// @f4 0x1401c6930
namespace f4m_1401c6930 {
extern void* FUN_141b97a10(void*, void*);
extern unsigned char DAT_1458d4eb0[];

struct Object {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v20();

    int FUN_1401c6930(void*** arg);
};

int Object::FUN_1401c6930(void*** arg)
{
    uint32_t i = 0;
    int result = 0;
    if (this) {
        **arg = FUN_141b97a10(this, DAT_1458d4eb0);
        result = (**arg != nullptr);
        if (result == 2) {
            result = 0;
        } else {
            void* inner = this->v4();
            if (inner) {
                uint32_t count = *(uint16_t*)((uint8_t*)inner + 0x132);
                if (count != 0) {
                    do {
                        if (result == 1) {
                            break;
                        }
                        Object* child = *(Object**)(*(uint8_t**)((uint8_t*)inner + 0x128) + (uint64_t)i * 8);
                        result = child->FUN_1401c6930(arg);
                        ++i;
                    } while (i < count);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401c6930

// @f4 0x1401c69f0
namespace f4m_1401c69f0 {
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

int FUN_1401c4b90(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_1401c69f0(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_1401c4b90(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_1401c69f0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401c69f0

// @f4 0x1401c6ac0
namespace f4m_1401c6ac0 {
void* FUN_141b97a10(void*, void*);
extern uint8_t DAT_146544208;

struct Visitor {
    void* m0;
    uint8_t* pFlag;
};

class Object {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4();
};

struct Node {
    uint8_t pad0[0x128];
    Object** objects;
    uint8_t pad1[0x2];
    uint16_t count;
};

int FUN_1401c6ac0(Object* apAVObject, const Visitor& visitor)
{
    uint32_t i = 0;
    int result = 0;
    if (apAVObject) {
        bool found = FUN_141b97a10(apAVObject, &DAT_146544208) != 0;
        visitor.pFlag[0] = found;
        result = (visitor.pFlag[0] != 0);
        if (result == 2) {
            result = 0;
        } else {
            Node* node = (Node*)apAVObject->vf4();
            if (node) {
                uint32_t count = node->count;
                if (count != 0) {
                    do {
                        if (result == 1)
                            break;
                        Object* child = node->objects[i];
                        result = FUN_1401c6ac0(child, visitor);
                        ++i;
                    } while (i < count);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401c6ac0

// @f4 0x1401c6b80
namespace f4m_1401c6b80 {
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

int FUN_1401c4ad0(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_1401c6b80(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_1401c4ad0(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_1401c6b80(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401c6b80

// @f4 0x1401c6c50
namespace f4m_1401c6c50 {
// Scene graph visit: stops at the first object whose geometry has a skin.

struct Object3_1401c6c50;

struct Geometry_1401c6c50
{
    char pad0[0x140];
    void* skinInstance;  // +0x140
};

struct Object2_1401c6c50
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Object3_1401c6c50* unk20();  // +0x20
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Geometry_1401c6c50* unk40();  // +0x40
};

struct Object3_1401c6c50 : Object2_1401c6c50
{
    char pad8[0x120];
    Object2_1401c6c50** children;  // +0x128
    unsigned short capacity;          // +0x130
    unsigned short count;             // +0x132

    Object2_1401c6c50* GetAt(unsigned int index) const { return children[index]; }
};

enum BSVisitControl_1401c6c50
{
    kContinue_1401c6c50 = 0,
    kStop_1401c6c50 = 1,
    kSkipChildren_1401c6c50 = 2
};

struct Visitor_1401c6c50
{
    bool* found;

    BSVisitControl_1401c6c50 operator()(Object2_1401c6c50* obj) const
    {
        Geometry_1401c6c50* geom = obj->unk40();
        if (geom)
            *found = geom->skinInstance != 0;
        return *found ? kStop_1401c6c50 : kContinue_1401c6c50;
    }
};

// src: PC_PDB_2019 0x1401c6c50
BSVisitControl_1401c6c50 FUN_1401c6c50(Object2_1401c6c50* apAVObject, const Visitor_1401c6c50& visitor)
{
    BSVisitControl_1401c6c50 result = kContinue_1401c6c50;
    if (apAVObject) {
        result = visitor(apAVObject);
        if (result == kSkipChildren_1401c6c50) {
            result = kContinue_1401c6c50;
        } else {
            Object3_1401c6c50* node = apAVObject->unk20();
            if (node) {
                unsigned int count = node->count;
                for (unsigned int i = 0; i < count && result != kStop_1401c6c50; ++i)
                    result = FUN_1401c6c50(node->GetAt(i), visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401c6c50

// @f4 0x1401c6d20
namespace f4m_1401c6d20 {
extern "C" void FUN_1405b2380(void* p, void* arg, uint32_t a, uint32_t b);

struct NiNode_1401c6d20;
struct BSGeom_1401c6d20 {
    uint8_t pad00[0x140];
    void* p140;
};
struct NiAVObject_1401c6d20 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_1401c6d20* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom_1401c6d20* IsGeometry();
};
struct NiNode_1401c6d20 : public NiAVObject_1401c6d20 {
    uint8_t pad08[0x120];
    NiAVObject_1401c6d20** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_1401c6d20 {
    void* pad00;
    void* arg;
    uint32_t operator()(BSGeom_1401c6d20* g) const {
        if (g->p140) {
            FUN_1405b2380(g->p140, arg, 0, 0);
        }
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x1401c6d20
uint32_t Traverse_1401c6d20(NiAVObject_1401c6d20* obj, Functor_1401c6d20& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom_1401c6d20* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode_1401c6d20* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject_1401c6d20* child = node->children[i];
                    res = Traverse_1401c6d20(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace f4m_1401c6d20

// @f4 0x1401c6de0
namespace f4m_1401c6de0 {
struct Node_1401c6de0;
struct Leaf_1401c6de0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1401c6de0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1401c6de0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1401c6de0* AsLeaf();
};

struct Node_1401c6de0 {
    uint8_t unk00[0x128];
    Object_1401c6de0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1401c5120(void* visitor, Leaf_1401c6de0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1401c6de0(Object_1401c6de0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1401c6de0* leaf = object->AsLeaf()) {
            result = FUN_1401c5120(visitor, leaf);
        } else if (Node_1401c6de0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1401c6de0* child = node->children[i];
                result = FUN_1401c6de0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401c6de0

// @f4 0x1401c6ea0
namespace f4m_1401c6ea0 {
extern "C" void* FUN_1401c4740(void* outStr, void* namePtr);
extern "C" void FUN_141b97820(void* g, void* str);
extern "C" void FUN_141b41e60(void* str);

struct NiNode_1401c6ea0;
struct BSGeom_1401c6ea0 {
    uint8_t pad00[0x10];
    void* name;
    uint8_t pad18[0x128];
    void* p140;
};
struct NiAVObject_1401c6ea0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_1401c6ea0* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom_1401c6ea0* IsGeometry();
};
struct NiNode_1401c6ea0 : public NiAVObject_1401c6ea0 {
    uint8_t pad08[0x120];
    NiAVObject_1401c6ea0** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_1401c6ea0 {

    uint32_t operator()(BSGeom_1401c6ea0* g) const {
        if (g->p140) {
            uint64_t tmp;
            void* s = FUN_1401c4740(&tmp, &g->name);
            FUN_141b97820(g, s);
            FUN_141b41e60(&tmp);
        }
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x1401c6ea0
uint32_t Traverse_1401c6ea0(NiAVObject_1401c6ea0* obj, Functor_1401c6ea0& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom_1401c6ea0* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode_1401c6ea0* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject_1401c6ea0* child = node->children[i];
                    res = Traverse_1401c6ea0(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace f4m_1401c6ea0

// @f4 0x1401c6f90
namespace f4m_1401c6f90 {
struct Node_1401c6f90;
struct Leaf_1401c6f90;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1401c6f90 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1401c6f90* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1401c6f90* AsLeaf();
};

struct Node_1401c6f90 {
    uint8_t unk00[0x128];
    Object_1401c6f90** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1401c7c10(void* visitor, Leaf_1401c6f90* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1401c6f90(Object_1401c6f90* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1401c6f90* leaf = object->AsLeaf()) {
            result = FUN_1401c7c10(visitor, leaf);
        } else if (Node_1401c6f90* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1401c6f90* child = node->children[i];
                result = FUN_1401c6f90(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401c6f90
