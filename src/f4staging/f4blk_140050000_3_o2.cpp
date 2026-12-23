// src/f4staging/f4blk_140050000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <ctype.h>

// @f4 0x140053010
namespace f4m_140053010 {
extern void* FUN_14014dad0(void*);
extern char DAT_1436cb140;
extern char DAT_1436ce300;

bool FUN_140053010(void* self)
{
    bool found = false;
    void* p = FUN_14014dad0(self);
    if (!p)
        p = __RTDynamicCast(self, 0, &DAT_1436cb140, &DAT_1436ce300, 0);
    if (p && *(void**)((char*)p + 0x30) != nullptr)
        found = true;
    return found;
}
}   // namespace f4m_140053010

// @f4 0x140053080
namespace f4m_140053080 {
extern float DAT_142c48d68;

class BGSMaterialSwap;
class BGSModelMaterialSwap;

namespace BSTextureDB
{
    class QueuedHandles;
}

class NiNode;

class NiAVObject
{
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual NiNode* IsNode();

    uint64_t unk008, unk010, unk018, unk020;
    uint64_t unk028, unk030, unk038, unk040;
    uint64_t unk048, unk050, unk058, unk060;
    uint64_t unk068, unk070, unk078, unk080;
    uint64_t unk088, unk090, unk098, unk0a0;
    uint64_t unk0a8, unk0b0, unk0b8, unk0c0;
    uint64_t unk0c8, unk0d0, unk0d8, unk0e0;
    uint64_t unk0e8, unk0f0, unk0f8, unk100;
    uint64_t m_uFlags;

    bool GetAppCulledOrFlag() const
    {
        return ((m_uFlags >> 23) & 1) != 0;
    }
};

struct MaterialSwapArray;

class TBO_InstanceData
{
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual const MaterialSwapArray* GetMaterialSwaps() const;
    virtual void vf58();
    virtual void vf60();
    virtual void vf68();
    virtual void vf70();
    virtual void vf78();
    virtual float GetColorRemappingIndex() const;
};

struct MaterialSwapManager
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void RestoreDefaultMaterials(NiAVObject* ap3D);
};

extern MaterialSwapManager* DAT_145c08f08;

struct SwapMaterialsFunctor
{
    NiAVObject* ap3D;
    float fBaseColorRemap;
    float fOverrideColorRemap;
    BSTextureDB::QueuedHandles* apRequestOnlyTask;
};

void FUN_140053a70(const MaterialSwapArray* apSwaps, const SwapMaterialsFunctor& arFunctor);

class BGSModelMaterialSwap
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;

    static void Apply(NiAVObject* ap3D, const BGSMaterialSwap* apSwap, float afBaseColorRemap, float afOverrideColorRemap, BSTextureDB::QueuedHandles* apRequestOnlyTask);
    static void SwapMaterials(NiAVObject* ap3D, const BGSModelMaterialSwap* apBaseSwap, const BGSMaterialSwap* apOverrideSwap, const TBO_InstanceData* apInstData, BSTextureDB::QueuedHandles* apRequestOnlyTask);
};

// src: PC_PDB_2019 0x140053080
void BGSModelMaterialSwap::SwapMaterials(
    NiAVObject* ap3D,
    const BGSModelMaterialSwap* apBaseSwap,
    const BGSMaterialSwap* apOverrideSwap,
    const TBO_InstanceData* apInstData,
    BSTextureDB::QueuedHandles* apRequestOnlyTask)
{
    if (!ap3D)
        return;

    float fOverrideColorRemap = DAT_142c48d68;
    float fBaseColorRemap = apBaseSwap ? apBaseSwap->fColorRemappingIndex : fOverrideColorRemap;

    if (apInstData)
        fOverrideColorRemap = apInstData->GetColorRemappingIndex();

    const BGSMaterialSwap* pSwap = apOverrideSwap;
    if (!pSwap && apBaseSwap)
        pSwap = apBaseSwap->pSwapForm;

    if (!pSwap && !ap3D->GetAppCulledOrFlag() && ap3D->IsNode() && !apRequestOnlyTask)
        DAT_145c08f08->RestoreDefaultMaterials(ap3D);

    BGSModelMaterialSwap::Apply(ap3D, pSwap, fBaseColorRemap, fOverrideColorRemap, apRequestOnlyTask);

    if (apInstData)
    {
        const MaterialSwapArray* pSwaps = apInstData->GetMaterialSwaps();
        if (pSwaps)
        {
            SwapMaterialsFunctor functor;
            functor.fBaseColorRemap = fBaseColorRemap;
            functor.fOverrideColorRemap = fOverrideColorRemap;
            functor.ap3D = ap3D;
            functor.apRequestOnlyTask = apRequestOnlyTask;
            FUN_140053a70(pSwaps, functor);
        }
    }
}
}   // namespace f4m_140053080

// @f4 0x140053240
namespace f4m_140053240 {
struct CountVisitContext { uint32_t* count; };
extern void FUN_140053bf0(void* source, CountVisitContext* context);

// src: reasoned name; accumulates the count produced by the source visitor.
uint32_t CountVisitedObjects(void* source)
{
    uint32_t count = 0;
    CountVisitContext context = { &count };
    FUN_140053bf0(source, &context);
    return count;
}
}   // namespace f4m_140053240

// @f4 0x140053740
namespace f4m_140053740 {
struct FloatOperationContext {
    void* target;
    float firstValue;
    float secondValue;
    void* state;
};
extern void FUN_1400531b0(void* target, const void* object, float firstValue, float secondValue, void* state);

// src: reasoned name; applies the stored floating-point values to a present object.
int ApplyObjectFloatValues(FloatOperationContext* context, const void* object)
{
    if (object)
        FUN_1400531b0(context->target, object, context->firstValue, context->secondValue, context->state);
    return 1;
}
}   // namespace f4m_140053740

// @f4 0x140053790
namespace f4m_140053790 {
// FUN_140053790: counts objects whose runtime type derives from one of two classes
// and that pass a check on their member at +0x10.

class NiRTTI
{
public:
	const char* name;
	const NiRTTI* baseRTTI;
};

extern NiRTTI DAT_146721908;
extern NiRTTI DAT_1467218f8;

class NiObject
{
public:
	virtual ~NiObject();
	virtual void DeleteThis();
	virtual const NiRTTI* GetRTTI() const;

	bool IsKindOf(const NiRTTI* a_rtti) const
	{
		for (const NiRTTI* rtti = GetRTTI(); rtti; rtti = rtti->baseRTTI) {
			if (rtti == a_rtti)
				return true;
		}
		return false;
	}

	uint8_t pad08[8];
	uint8_t state[8];
};

int32_t FUN_141b42170(void* state);

struct CountTarget
{
	uint8_t pad00[0x138];
	NiObject* object;
};

struct KindCounter
{
	uint32_t* count;

	int32_t FUN_140053790(CountTarget* a_target);
};

int32_t KindCounter::FUN_140053790(CountTarget* a_target)
{
	NiObject* object = a_target->object;
	if (object && (object->IsKindOf(&DAT_146721908) || object->IsKindOf(&DAT_1467218f8))) {
		if (FUN_141b42170(object->state))
			++*count;
	}
	return 0;
}
}   // namespace f4m_140053790

// @f4 0x140053840
namespace f4m_140053840 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140053840(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140053840

// @f4 0x1400538c0
namespace f4m_1400538c0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400538c0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400538c0

// @f4 0x140053950
namespace f4m_140053950 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140053950(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140053950

// @f4 0x140053970
namespace f4m_140053970 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140053970(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140053970

// @f4 0x1400539c0
namespace f4m_1400539c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400539c0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1400539c0

// @f4 0x140053a10
namespace f4m_140053a10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140053a10(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140053a10

// @f4 0x140053a70
namespace f4m_140053a70 {
struct BGSMaterialSwap;

struct SwapArray_140053a70 : BSTArrayHeapAllocator, BSTArrayBase {
};

struct SwapFunctor_140053a70 {
    void* target;
    float scaleA;
    float scaleB;
    void* extra;
};

struct SwapVisitContext_140053a70 {
    float* scaleB;
    BGSMaterialSwap** swap;
    void** extra;
    void** target;
    float* scaleA;
};

void FUN_140053cb0(void* target, SwapVisitContext_140053a70* context);

// addr: 0x140053a70
// src: PC_PDB_2019 0x140053a70
// src: public symbol name, PC_PDB_2019 0x140053a70
uint32_t FUN_140053a70(SwapArray_140053a70* array, const SwapFunctor_140053a70& functor)
{
    BGSMaterialSwap** it = 0;
    if (array->size)
        it = static_cast<BGSMaterialSwap**>(array->data);
    BGSMaterialSwap** end = 0;
    if (array->size)
        end = static_cast<BGSMaterialSwap**>(array->data) + array->size;
    for (; it != end; ++it) {
        BGSMaterialSwap* item = *it;
        if (item) {
            void* extra = functor.extra;
            float scaleB = functor.scaleB;
            float scaleA = functor.scaleA;
            BGSMaterialSwap* swap = item;
            void* target = functor.target;
            if (target) {
                SwapVisitContext_140053a70 context;
                context.scaleB = &scaleB;
                context.swap = &swap;
                context.extra = &extra;
                context.target = &target;
                context.scaleA = &scaleA;
                FUN_140053cb0(target, &context);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140053a70

// @f4 0x140053b70
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSMaterialSwap_DEFINED")
namespace f4m_140053b70 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSMaterialSwap_DEFINED
#define F4_FORM_REFERENCE_BGSMaterialSwap_DEFINED
class BGSMaterialSwap : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_140053b70(FormReference<BGSMaterialSwap>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSMaterialSwap*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140053b70
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSMaterialSwap_DEFINED")

// @f4 0x140053bf0
namespace f4m_140053bf0 {
struct Node_140053bf0;
struct Leaf_140053bf0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_140053bf0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_140053bf0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_140053bf0* AsLeaf();
};

struct Node_140053bf0 {
    uint8_t unk00[0x128];
    Object_140053bf0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_140053790(void* visitor, Leaf_140053bf0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_140053bf0(Object_140053bf0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_140053bf0* leaf = object->AsLeaf()) {
            result = FUN_140053790(visitor, leaf);
        } else if (Node_140053bf0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140053bf0* child = node->children[i];
                result = FUN_140053bf0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140053bf0

// @f4 0x140053cb0
namespace f4m_140053cb0 {
struct Node_140053cb0;
struct Leaf_140053cb0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_140053cb0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_140053cb0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_140053cb0* AsLeaf();
};

struct Node_140053cb0 {
    uint8_t unk00[0x128];
    Object_140053cb0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1400532a0(void* visitor, Leaf_140053cb0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_140053cb0(Object_140053cb0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_140053cb0* leaf = object->AsLeaf()) {
            result = FUN_1400532a0(visitor, leaf);
        } else if (Node_140053cb0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140053cb0* child = node->children[i];
                result = FUN_140053cb0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140053cb0

// @f4 0x140053dc0
namespace f4m_140053dc0 {
class BSShaderData;

namespace BSMaterialDB {
struct DBTraits;
}

namespace BSResource {

struct EntryBase {
    uint64_t unk00;
};

template <class TData, class TArgs>
class Entry : public EntryBase {
};

template <class TEntry>
class EntryQueue {
public:
    void Push(TEntry* apEntry);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

template <class TTraits>
class EntryDB;

template <class TTraits, class TDB>
class EntryDBTraits {
public:
    struct CArgs;
};

class EntryDBBaseUtil {
public:
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

struct Block256 {
    uint64_t w00, w08, w10, w18, w20, w28, w30, w38;
    uint64_t w40, w48, w50, w58, w60, w68, w70, w78;
    uint64_t w80, w88, w90, w98, wA0, wA8, wB0, wB8;
    uint64_t wC0, wC8, wD0, wD8, wE0, wE8, wF0, wF8;
};

struct Block4K {
    Block256 b[16];
};

struct Block64K {
    Block4K b[16];
};

template <class TTraits>
class EntryDB {
public:
    typedef Entry<BSShaderData*, typename EntryDBTraits<TTraits, EntryDB<TTraits> >::CArgs> EntryType;

    EntryQueue<EntryType>& GetReleaseQueue(const uint32_t& arIndex) {
        return releaseQueues[arIndex & 31];
    }

    Block64K bucketPages[16];
    Block256 headerPages[7];
    EntryQueue<EntryType> releaseQueues[32];
    uint32_t currentQueue;
};

template <class TEntry, class TDB>
class RHandleType {
public:
    ~RHandleType();

    TEntry* pEntry;
};

} // namespace BSResource

typedef BSResource::EntryDB<BSMaterialDB::DBTraits> MaterialEntryDB;
extern MaterialEntryDB* DAT_1458cf070;

typedef BSResource::Entry<
    BSShaderData*,
    BSResource::EntryDBTraits<BSMaterialDB::DBTraits, MaterialEntryDB>::CArgs>
    MaterialEntry;

// src: PC_PDB_2019 0x140053dc0
BSResource::RHandleType<MaterialEntry, MaterialEntryDB>::~RHandleType() {
    MaterialEntry* pEntryLocal = pEntry;
    if (pEntryLocal) {
        MaterialEntryDB* pDB = DAT_1458cf070;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntryLocal)) {
            uint32_t idx = pDB->currentQueue + 31u;
            const uint32_t* pIdx = &idx;
            pDB->releaseQueues[*pIdx & 31u].Push(pEntryLocal);
        }
    }
}
}   // namespace f4m_140053dc0

// @f4 0x140053ea0
namespace f4m_140053ea0 {
class BGSMaterialSwap : public TESForm {};
extern TESForm* FUN_140152c90(uint32_t formID);

// src: RTTI for TESForm and BGSMaterialSwap; looks up a form and checks the requested type.
BGSMaterialSwap* LookupMaterialSwap(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<BGSMaterialSwap*>(FUN_140152c90(*formID));
}
}   // namespace f4m_140053ea0

// @f4 0x140053ed0
namespace f4m_140053ed0 {
class BGSModelMaterialSwap {
public:
    void* FUN_140053ed0(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140052c90(void* object);

void* BGSModelMaterialSwap::FUN_140053ed0(unsigned int flags)
{
    FUN_140052c90(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140053ed0

// @f4 0x140053f30
namespace f4m_140053f30 {
// src: PC_PDB_2019 0x140053f30

const char* BSstristr(const char* apString1, const char* apString2)
{
    int iLength = (int)strlen(apString1);
    int iSubLength = (int)strlen(apString2);
    for (int i = 0; i < iLength - iSubLength + 1; ++i)
    {
        int j = 0;
        while (j < iSubLength && tolower(apString1[i + j]) == tolower(apString2[j]))
            ++j;
        if (j == iSubLength)
            return &apString1[i];
    }
    return nullptr;
}
}   // namespace f4m_140053f30
