// src/f4staging/f4blk_140f90000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x140f93170
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_140f93170 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

extern "C" const __m128 DAT_142c49380;  // Mask for the three translation components.

class NiMatrix3
{
public:
    float entry[3][4];
};

class NiTransform
{
public:
    NiMatrix3 rotate;
    float translate[3];
    float scale;
};

class NiQuaternion
{
public:
    void FromRotation(const NiMatrix3& rotation);

    float w;
    float x;
    float y;
    float z;
};

class TESObjectREFR
{
public:
    enum FormType : unsigned char { kActor = 0x41 };

    struct VirtualFunctions
    {
        void (*precedingSlots[0x490 / sizeof(void*)])();
        void (*getPhysicsTransform)(const TESObjectREFR*, NiTransform&);
    };

    const VirtualFunctions* vtable;
    unsigned char precedingFormFields[0x12];
    FormType formType;
};

class Actor : public TESObjectREFR
{
public:
    void GetActorTransform(NiTransform& transform) const;
};

class BShkbAnimationGraph
{
public:
    unsigned char graphState[0x380];
    const TESObjectREFR* holder;
};

class hkbBehaviorGraph
{
public:
    unsigned char generatorState[0x30];
    BShkbAnimationGraph* m_userData;
};

class hkbGeneratorOutput
{
public:
    struct Tracks
    {
        unsigned char header[0x14];
        short m_worldFromModelOffset;
    };

    const hkQsTransformf& getWorldFromModel() const
    {
        return *reinterpret_cast<const hkQsTransformf*>(
            reinterpret_cast<const char*>(m_tracks) + m_tracks->m_worldFromModelOffset);
    }

    Tracks* m_tracks;
};

class hkbCharacter
{
public:
    unsigned char characterState[0x30];
    hkbGeneratorOutput* m_generatorOutput;
    unsigned char animationState[0x48];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext
{
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;
};

namespace BGSAnimationSystemUtils
{
// src: PC_PDB_2019 0x140f93170
void TransformCharacterWorldSpacePoseToWorldSpace(const hkbContext& context, hkQsTransformf* pose, unsigned int boneCount)
{
    if (!context.m_character) {
        return;
    }
    const hkbBehaviorGraph* behavior = context.m_behavior ? context.m_behavior : context.m_character->m_behaviorGraph;
    if (!behavior) {
        return;
    }
    const BShkbAnimationGraph* graph = behavior->m_userData;
    if (!graph) {
        return;
    }
    const TESObjectREFR* holder = graph->holder;
    if (!holder) {
        return;
    }

    hkQsTransformf worldFromReference;
    {
        __declspec(align(16)) NiTransform referenceTransform;
        referenceTransform.scale = 1.0f;
        const Actor* actor = holder->formType == TESObjectREFR::kActor ? static_cast<const Actor*>(holder) : nullptr;
        if (actor) {
            actor->GetActorTransform(referenceTransform);
        } else {
            holder->vtable->getPhysicsTransform(holder, referenceTransform);
        }

        NiQuaternion referenceRotation;
        referenceRotation.FromRotation(referenceTransform.rotate);
        worldFromReference.m_rotation.m_vec(0) = referenceRotation.x;
        worldFromReference.m_rotation.m_vec(1) = referenceRotation.y;
        worldFromReference.m_rotation.m_vec(2) = referenceRotation.z;
        worldFromReference.m_rotation.m_vec(3) = referenceRotation.w;
        worldFromReference.m_rotation.normalize();
        hkVector4f translationAndScale;
        translationAndScale.load<4>(referenceTransform.translate);
        worldFromReference.m_translation.m_quad = _mm_and_ps(DAT_142c49380, translationAndScale.m_quad);
        worldFromReference.m_scale.setAll(translationAndScale.getComponent<3>());
    }

    const hkQsTransformf& characterWorldFromModel = context.m_character->m_generatorOutput->getWorldFromModel();
    for (unsigned int bone = 0; bone < boneCount; ++bone) {
        pose[bone].setMulInverseMul(characterWorldFromModel, pose[bone]);
        pose[bone].setMul(worldFromReference, pose[bone]);
    }
}
}
}   // namespace f4m_140f93170
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x140f93610
namespace f4m_140f93610 {
struct TaskContext;
struct TaskOwner;
struct TaskQueue;
struct TaskEntry;
struct TaskPayload;

TaskOwner* FUN_141620eb0(TaskContext* context);
void FUN_141b41ed0(TaskEntry* entry, TaskOwner* owner);
void FUN_14172f360(TaskQueue* queue, TaskPayload* payload);

struct TaskContext
{
    struct
    {
        void* owner;
        void* state;
    } taskSlots[28];
    void* queueOwner;
    TaskQueue* queueHead;
};

struct TaskCallback
{
    TaskEntry* entry;
    TaskPayload* payload;

    int FUN_140f93610(TaskContext* context);
};

int TaskCallback::FUN_140f93610(TaskContext* context)
{
    TaskOwner* owner = FUN_141620eb0(context);
    FUN_141b41ed0(entry, owner);
    FUN_14172f360(reinterpret_cast<TaskQueue*>(&context->queueHead), payload);
    return 0;
}
}   // namespace f4m_140f93610

// @f4 0x140f93680
namespace f4m_140f93680 {
class ScrapHeap;
struct BSTObjectArenaScrapAlloc { ScrapHeap *pScrapHeap; };

template<class T, class Allocator, unsigned PageSize>
class BSTObjectArena : private Allocator {
    struct Page { T entries[PageSize]; Page *pNext; };
    Page *pHead, **ppNext, *pTail, *pFree;
    T *pEnd, *pBegin;
    unsigned uiSize;

public:
    struct const_iterator {
        const T *pPos;
        const Page *pPage;
        const_iterator(const T *pos, const Page *page) : pPos(pos), pPage(page) {}
        const_iterator(const const_iterator &other) : pPos(other.pPos), pPage(other.pPage) {}
        const T &operator*() const { return *pPos; }
        bool operator!=(const const_iterator &other) const { return pPos != other.pPos; }
        const_iterator &operator++() {
            ++pPos;
            if (pPos >= pPage->entries + PageSize) {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = pPage->entries;
            }
            return *this;
        }
    };

    const_iterator end() const {
        const T *pos = pEnd;
        if (pTail && pos >= pTail->entries + PageSize && pTail->pNext)
            pos = pTail->pNext->entries;
        return const_iterator(pos, 0);
    }
    const_iterator begin() const {
        return pBegin == pEnd ? end() : const_iterator(pHead ? pBegin : 0, pHead);
    }
};

class BShkbAnimationGraph;
class AnimationFileManagerSingleton;
extern BSFixedString const &FUN_141620eb0(BShkbAnimationGraph const *self);
extern bool FUN_1416a6b70(AnimationFileManagerSingleton const *self, BSFixedString const &arAnimationFilename,
                   unsigned __int64 auiAnimationGraph);
extern AnimationFileManagerSingleton *DAT_1459db6a8;

struct LoadSavedIdleCaptures {
    const BSFixedString &arProjectNameC;
    const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &arSavedIdleFilenameAC;
};

// The closure arrives as the first argument and the animation graph as the second.
// src: PC_PDB_2019 0x140f93680
int FUN_140f93680(const LoadSavedIdleCaptures *captures, const BShkbAnimationGraph &arhkbAnimationGraphC) {
    int result = 1;
    if (FUN_141620eb0(&arhkbAnimationGraphC).pData == captures->arProjectNameC.pData) {
        for (const BSFixedString &filename : captures->arSavedIdleFilenameAC)
            FUN_1416a6b70(DAT_1459db6a8, filename, reinterpret_cast<unsigned __int64>(&arhkbAnimationGraphC));
        result = 0;
    }
    return result;
}
}   // namespace f4m_140f93680

// @f4 0x140f93bf0
namespace f4m_140f93bf0 {
extern const void* const DAT_142c4a2a8[];
extern const void* const DAT_142c4a270[];

union DelayBits_140f93bf0 {
    float value;                     
    uint32_t bits;                   
};

struct ActionString_140f93bf0 {
    void* unk00;                     
};

struct ActionData_140f93bf0 {
    const void* vtable;              
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    ActionString_140f93bf0 unk28;    
    ActionString_140f93bf0 unk30;    
    uint32_t unk38;                  
    __m128i unk40;                   
    uint32_t unk50;                  
    uint32_t unk54;                  
    uint32_t unk58;                  
};

struct ActionTable_140f93bf0 {
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    void* firstItem;                 
};

ActionTable_140f93bf0* FUN_14006b2a0(void* context, int32_t* indexPtr, void* target);
void FUN_14016a990(ActionData_140f93bf0* action, int32_t mode, void* context, void* element, uint64_t handle, uint32_t delayBits);
void FUN_141b41ca0(ActionString_140f93bf0* str);
bool FUN_140d6d820(ActionData_140f93bf0* action);
void FUN_141b41ed0(void* target, ActionString_140f93bf0* str);
void FUN_141b41e60(ActionString_140f93bf0* str);
void FUN_14016a880(ActionData_140f93bf0* action);

bool FUN_140f93bf0(void* context, int32_t* indexPtr, void* target)
{
    int32_t index = *indexPtr;
    ActionTable_140f93bf0* table = FUN_14006b2a0(context, indexPtr, target);
    void* element = (&table->firstItem)[index];

    DelayBits_140f93bf0 delay;
    delay.value = 0.0f;
    ActionData_140f93bf0 action;
    FUN_14016a990(&action, 2, context, element, 0, delay.bits);
    FUN_141b41ca0(&action.unk28);
    FUN_141b41ca0(&action.unk30);

    action.unk40 = _mm_castps_si128(_mm_setzero_ps());
    action.vtable = DAT_142c4a2a8;
    action.unk38 = 0;
    action.unk50 = 0;
    action.unk58 = 0;

    bool result = FUN_140d6d820(&action);
    FUN_141b41ed0(target, &action.unk28);

    action.vtable = DAT_142c4a270;
    FUN_141b41e60(&action.unk30);
    FUN_141b41e60(&action.unk28);
    FUN_14016a880(&action);
    return result;
}
}   // namespace f4m_140f93bf0

// @f4 0x140f93d30
namespace f4m_140f93d30 {
// Array block with room for N bytes of items inside the object; bit 31 of the capacity word marks the local buffer.
// src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        void* heapData;
        char localData[N];
    };  // 0x08

    uint32_t Capacity() const { return capacityAndFlags & 0x7fffffff; }
    void* Data() { return (capacityAndFlags & 0x80000000) ? static_cast<void*>(localData) : heapData; }
};

namespace BSContainer
{
    // Whether a container walk goes on.  src: RTTI
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

struct ObjectHandle
{
    void* value;
};

// BSTSmallArray<ObjectHandle, 16>.
struct HandleArray : BSTSmallArrayHeapAllocator<16>, BSTArrayBase
{
    // push_back: grows the array by one slot and stores the handle in it.
    void PushBack(const ObjectHandle& handle)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > allocator(this);
        uint32_t index = AddUninitialized(allocator, Capacity(), sizeof(ObjectHandle));
        if (index != (uint32_t)-1)
            new (&static_cast<ObjectHandle*>(Data())[index]) ObjectHandle(handle);
    }
};

struct TypeInfo
{
    uint8_t unk00[0x14];
    uint32_t typeID;  // 0x14
};

struct ResourceObject
{
    uint8_t unk000[0x3a0];
    void* resource;  // 0x3a0
};

struct ResourceOwner
{
    uint8_t unk00[0x50];
    uint8_t data[8];  // 0x50
};

struct ResourceManager;

extern ResourceManager* DAT_1458ced70;

void FUN_1414a5bd0(ObjectHandle* handle, ResourceObject* object);
bool FUN_1400307b0(ResourceManager* manager, uint32_t typeID, void* context, void* ownerData, void* arg4, bool flag,
                   ObjectHandle* handle, void* arg7, void* arg8);

// Visitor state: what each object is checked against and where matches are collected.
struct ResourceCollector
{
    TypeInfo** type;        // 0x00
    void* context;          // 0x08
    ResourceOwner* owner;   // 0x10
    void* arg18;            // 0x18
    bool* visited;          // 0x20
    void* arg28;            // 0x28
    void* arg30;            // 0x30
    HandleArray* matches;   // 0x38

    BSContainer::ForEachResult FUN_140f93d30(ResourceObject* object);
};

// Collects the object's handle when it has a resource the manager accepts; marks the visit and goes on.
BSContainer::ForEachResult ResourceCollector::FUN_140f93d30(ResourceObject* object)
{
    ObjectHandle handle;
    FUN_1414a5bd0(&handle, object);
    if (object->resource) {
        void* ownerData = owner ? owner->data : 0;
        uint32_t typeID = (*type)->typeID;
        if (FUN_1400307b0(DAT_1458ced70, typeID, context, ownerData, arg18, *visited, &handle, arg28, arg30))
            matches->PushBack(handle);
    }
    *visited = true;
    return BSContainer::kContinue;
}
}   // namespace f4m_140f93d30

// @f4 0x140f93e30
namespace f4m_140f93e30 {
// src: PC_PDB_2019 0x140f93e30

struct BSFixedString
{
    void* pData;

    uint32_t FUN_141b42170() const;
    const char* FUN_141b41fe0() const;
};

const char* FUN_140053f30(const char* string, const char* search);

extern const char DAT_142c4bb83[];

struct BSStaticString260
{
    char buffer[260];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;

    BSStaticString260() : pString(0), sLen(0), sMaxLen(0) {}

    const char* c_str() const { return pString ? pString : DAT_142c4bb83; }
    uint32_t GetLength() const { return sLen == 0xffff ? static_cast<uint32_t>(strlen(pString)) : sLen; }

    bool FUN_14003b0a0(const char* string, size_t maxLength);
};

void FUN_140f93e30(BSStaticString260& arFilePathString, const BSFixedString& arPrefixC)
{
    BSStaticString260 snewKeyword;
    const char* empty = DAT_142c4bb83;
    if ((arPrefixC.FUN_141b42170()) && (arFilePathString.GetLength() > arPrefixC.FUN_141b42170())) {
            const char* prefix = arPrefixC.FUN_141b41fe0();
            const char* found = FUN_140053f30(arFilePathString.c_str(), prefix);
            if (found)
            {
                const char* path = arFilePathString.c_str();
                snewKeyword.FUN_14003b0a0(
                    path + (found - arFilePathString.c_str()) + arPrefixC.FUN_141b42170(), 0);
            }
        }
    if (snewKeyword.GetLength())
        arFilePathString.FUN_14003b0a0(snewKeyword.c_str(), 0);
    (void)empty;
}
}   // namespace f4m_140f93e30
