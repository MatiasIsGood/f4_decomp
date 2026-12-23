// src/f4staging/f4blk_1403c0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "NiRefObject.h"
#include "BSPointerHandle.h"

// @f4 0x1403ca090
namespace f4m_1403ca090 {
extern "C" void FUN_1403cef30(void* self, void* value);

struct Cls_1403ca090 {
    void* vtable;
};

extern "C" int FUN_1403ca090(Cls_1403ca090* self, Cls_1403ca090* other)
{
    if (other != nullptr) {
        void* vtable = *reinterpret_cast<void**>(other);
        void* result = reinterpret_cast<void*(*)(Cls_1403ca090*)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x20))(other);
        if (result != nullptr) {
            void* value = self->vtable;
            void* vtable2 = *reinterpret_cast<void**>(other);
            void* result2 = reinterpret_cast<void*(*)(Cls_1403ca090*)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable2) + 0x20))(other);
            FUN_1403cef30(result2, &value);
        }
    }
    return 1;
}
}   // namespace f4m_1403ca090

// @f4 0x1403ca100
namespace f4m_1403ca100 {
// A reference-counted engine object: the vtable, then the shared count.  src: reasoned name
class NiRefObject {
public:
    virtual void Unknown0();
    virtual void DeleteThis();
    void IncRef();
    void DecRef();

    volatile long refCount;   // 0x08
};

inline void NiRefObject::IncRef()
{
    _InterlockedIncrement(&refCount);
}

inline void NiRefObject::DecRef()
{
    if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
        DeleteThis();
}

class TESForm {
public:
    uint8_t unknown00[0x20];
    NiRefObject ref;
};

struct FormList {
    void* owner;
};

void* FUN_140408580(uint64_t formID);
void FUN_1403c9fb0(void* owner, TESForm* form);

// Looks a form up by id, hands it to the list's owner and drops the temporary reference.  src: reasoned name
int32_t AddForm(FormList* list, uint64_t formID)
{
    TESForm* form = (TESForm*)FUN_140408580(formID);
    if (form) {
        form->ref.IncRef();
        FUN_1403c9fb0(list->owner, form);
        form->ref.DecRef();
    }
    return 1;
}
}   // namespace f4m_1403ca100

// @f4 0x1403ca170
namespace f4m_1403ca170 {
struct Object_1403ca170;
struct Object2_1403ca170;
struct Object3_1403ca170;

struct Object_1403ca170
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    int m28; // +0x28
};

struct Object2_1403ca170
{
    void* m0; // +0x0
};

struct Object3_1403ca170
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};


void* FUN_1403c9fb0(void*, Object_1403ca170*);
Object_1403ca170* FUN_140408580(void*);

int FUN_1403ca170(Object2_1403ca170* apArg1, void* apArg2)
{
    Object_1403ca170* result = (Object_1403ca170*)FUN_140408580(apArg2);
    if (result != 0)
    {
        _InterlockedIncrement((long*)&result->m28);
        FUN_1403c9fb0(apArg1->m0, result);
        Object3_1403ca170* sub = (Object3_1403ca170*)&result->m20;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result3 - 1) & 0x3ff) == 0)
        {
            sub->unk8();
        }
    }
    return 1;
}
}   // namespace f4m_1403ca170

// @f4 0x1403ca1d0
namespace f4m_1403ca1d0 {
class TESObjectREFR;
class BSFadeNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual const NiAVObject* IsNode() const;
    virtual NiAVObject* IsNode();
    virtual NiAVObject* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();

    bool HasFadeNodeFlag() const
    {
        const uint8_t fadeFlags = static_cast<uint8_t>(flags >> 14);
        return (fadeFlags & 1) ? true : false;
    }

    uint8_t unk008[0x100];  // 008
    uint64_t flags;         // 108
};

class BSFadeNode : public NiAVObject
{
public:
    uint8_t unk110[0x90];     // 110
    float currentFade;        // 1A0
    float currentDecalFade;   // 1A4
    float unk1A8;             // 1A8
    float unk1AC;             // 1AC
    float unk1B0;             // 1B0
    float previousMaxAlpha;   // 1B4
};

struct ReferenceVisit
{
    TESObjectREFR* reference;
};

bool FUN_1403f4c90(const TESObjectREFR* reference);
NiAVObject* FUN_140405e50(const TESObjectREFR* reference);

// Resets the fade of the reference's loaded fade node to fully visible and marks it for a fade update.
uint32_t FUN_1403ca1d0(const ReferenceVisit* visit)
{
    if (visit->reference && FUN_1403f4c90(visit->reference))
    {
        NiAVObject* model = FUN_140405e50(visit->reference);
        if (model && model->HasFadeNodeFlag())
        {
            if (BSFadeNode* node = model->IsFadeNode())
            {
                node->previousMaxAlpha = 1.0f;
                node->currentDecalFade = 1.0f;
                node->currentFade = 1.0f;
                uint64_t& nodeFlags = node->flags;
                nodeFlags |= uint64_t(1) << 37;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1403ca1d0

// @f4 0x1403ca270
namespace f4m_1403ca270 {
struct Target;
void FUN_1407d7a00(Target* target, uint8_t key);

// Hands the target the captured key; always continues.
int FUN_1403ca270(const uint8_t* key, Target* const* target)
{
    FUN_1407d7a00(*target, *key);
    return 1;
}
}   // namespace f4m_1403ca270

// @f4 0x1403ca490
namespace f4m_1403ca490 {
void* FUN_14012ad40();
void FUN_1401b8c10(void*, void*);

uint32_t FUN_1403ca490(void*, void* object)
{
    FUN_1401b8c10(FUN_14012ad40(), object);
    return 1;
}
}   // namespace f4m_1403ca490

// @f4 0x1403ca4c0
namespace f4m_1403ca4c0 {
void* FUN_14012ad40(void*);
void FUN_1401b8c10(void*, void*);

uint32_t FUN_1403ca4c0(void* object)
{
    FUN_1401b8c10(FUN_14012ad40(object), object);
    return 1;
}
}   // namespace f4m_1403ca4c0

// @f4 0x1403ca500
namespace f4m_1403ca500 {
void FUN_141d81840(void*, void*);

int FUN_1403ca500(void* apArg1, void* apArg2)
{
    FUN_141d81840(apArg2, apArg2);
    return 0;
}
}   // namespace f4m_1403ca500

// @f4 0x1403ca520
namespace f4m_1403ca520 {
void FUN_141d81840();

int FUN_1403ca520()
{
    FUN_141d81840();
    return 0;
}
}   // namespace f4m_1403ca520

// @f4 0x1403ca550
namespace f4m_1403ca550 {
void FUN_141d81840(void*, void*);

int FUN_1403ca550(void* apArg1, void* apArg2)
{
    FUN_141d81840(apArg2, apArg2);
    return 0;
}
}   // namespace f4m_1403ca550

// @f4 0x1403ca570
namespace f4m_1403ca570 {
void FUN_141d81840();

int FUN_1403ca570()
{
    FUN_141d81840();
    return 0;
}
}   // namespace f4m_1403ca570

// @f4 0x1403ca5a0
namespace f4m_1403ca5a0 {
void* FUN_14012ad40();
void FUN_1401b9080(void*, void*);

uint32_t FUN_1403ca5a0(void*, void* object)
{
    FUN_1401b9080(FUN_14012ad40(), object);
    return 1;
}
}   // namespace f4m_1403ca5a0

// @f4 0x1403ca5d0
namespace f4m_1403ca5d0 {
void* FUN_14012ad40(void*);
void FUN_1401b9080(void*, void*);

uint32_t FUN_1403ca5d0(void* object)
{
    FUN_1401b9080(FUN_14012ad40(object), object);
    return 1;
}
}   // namespace f4m_1403ca5d0

// @f4 0x1403ca610
namespace f4m_1403ca610 {
uint64_t FUN_1403df920(uint64_t, uint64_t, uint32_t);

uint32_t FUN_1403ca610(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0xb8);
    if (value1 == 0) {
        return 1;
    }
    FUN_1403df920(value1, arg2, 0);
    return 1;
}
}   // namespace f4m_1403ca610

// @f4 0x1403ca640
namespace f4m_1403ca640 {
uint64_t FUN_1403df920(uint64_t, uint64_t, uint32_t);

uint32_t FUN_1403ca640(uint64_t arg1)
{
    if (arg1 == 0) {
        return 1;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xb8);
    if (value1 == 0) {
        return 1;
    }
    FUN_1403df920(value1, arg1, 0);
    return 1;
}
}   // namespace f4m_1403ca640

// @f4 0x1403ca6b0
namespace f4m_1403ca6b0 {
class NiNode : public NiRefObject {};
struct NodeRef {
    NiNode* ptr;
    NodeRef(NiNode* p) : ptr(p) { if (p) p->IncRefCount(); }
    ~NodeRef() { if(ptr) ptr->DecRefCount(); }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
extern RefHandle* FUN_140411410(TESObjectREFR*, RefHandle*);
struct BSPortal {
    char shape[0x140];
    NiNode* node;
};
extern BSPortal* FUN_140090c80(ExtraDataList*);
extern TESBoundObject* DAT_1459d6ef0;
extern TESBoundObject* DAT_1459d6f00;
extern TESBoundObject* DAT_1459d6f08;
extern void FUN_141b10830(unsigned&, uint64_t, unsigned) throw();
extern void FUN_141b107a0(unsigned&, unsigned, unsigned) throw();
struct NodeToRef;
struct NoOpPreviousValueFunctor {};
extern bool FUN_1403d1760(NodeToRef*, void*, unsigned, NiNode* const&, TESObjectREFR* const&, NoOpPreviousValueFunctor&) throw();
extern void FUN_1403dc250(NodeToRef*) throw();
struct NodeToRef {
    char tableState[0x20];
    void* entries;
    static unsigned Hash(NiNode* key) {
        unsigned crc;
        FUN_141b10830(crc, reinterpret_cast<uint64_t>(key), 0);
        return crc;
    }
    __forceinline void Insert(NiNode* const& key, TESObjectREFR* const& value) {
        unsigned hash = Hash(key);
        NoOpPreviousValueFunctor previous;
        while (!FUN_1403d1760(this, entries, hash, key, value, previous))
            FUN_1403dc250(this);
    }
};
struct NodeMap { void* traits; NodeToRef kernel; };
struct MultiboundMap {
    struct Entry { RefHandle handle; NiNode* node; Entry* next; };
    char traits[12];
    unsigned capacity, freeCount, freeIndex;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
    __forceinline Entry* Find(const RefHandle& key) const {
        unsigned hash;
        FUN_141b107a0(hash, key.iBits, 0);
        Entry* found = 0;
        if (entries) {
            Entry* slot = entries + (hash & (capacity - 1));
            if (slot && slot->next) {
                do {
                    if (slot->handle.iBits == key.iBits) { found = slot; break; }
                    slot = slot->next;
                } while (slot && slot != sentinel);
            }
        }
        return found;
    }
};
struct LoadedCellData { char nodes[0x60]; MultiboundMap multibounds; };
class TESWorldSpace {
public:
    char worldData[0x168];
    MultiboundMap* pMultiboundRefMap;
};
class TESObjectCELL : public TESForm {
public:
    char cellComponents[0x20];
    unsigned short sCellFlags;
    char references[0x86];
    TESWorldSpace* pWorldSpace;
    LoadedCellData* pLoadedData;
};
struct RefMethods {
    void* inherited[0x8c];
    NiNode* (*Get3D)(TESObjectREFR*);
};
struct lambda_e34f493e14e947691d8305b3f5562f5b {
    TESObjectCELL* cell;
    NodeMap* map;
    int operator()(TESObjectREFR* apRef) const;
};
// src: PC_PDB_2019 0x1403ca6b0
int lambda_e34f493e14e947691d8305b3f5562f5b::operator()(TESObjectREFR* apRef) const {
    TESObjectREFR* reference = apRef;
    if ((*reinterpret_cast<RefMethods**>(reference))->Get3D(reference)) {
        TESBoundObject* base = reference->data.pObjectReference;
        if (base == DAT_1459d6ef0 || base == DAT_1459d6f00) {
            MultiboundMap* multibounds = (cell->sCellFlags & 1) ? &cell->pLoadedData->multibounds : cell->pWorldSpace->pMultiboundRefMap;
            RefHandle handle;
            const MultiboundMap::Entry* entry = multibounds->Find(*FUN_140411410(reference, &handle));
            if (entry) {
                NodeRef node(entry->node);
                if(node.ptr) { NiNode* key = node.ptr; map->kernel.Insert(key, apRef); }
            }
        } else if (base == DAT_1459d6f08) {
            NiNode* node = FUN_140090c80(reference->spExtraList.pPtr)->node;
            if (node) { NiNode* key = node; map->kernel.Insert(key, apRef); }
        }
    }
    return 1;
}
}   // namespace f4m_1403ca6b0

// @f4 0x1403cad10
namespace f4m_1403cad10 {
namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

extern const float DAT_142c48d60;   // 1.0f

class TESObjectREFR
{
public:
	char pad000[0xd0];
	float locationX;   // data.location
	float locationY;
};

struct EXTERIOR_DATA
{
	int cellX;
	int cellY;
};

class TESObjectCELL
{
public:
	enum
	{
		CF_INTERIOR = 1
	};

	bool IsInterior() const { return (cellFlags & CF_INTERIOR) != 0; }

	int GetDataX() const
	{
		if (!IsInterior() && pCellDataExterior)
			return pCellDataExterior->cellX;
		return 0;
	}

	int GetDataY() const
	{
		if (!IsInterior() && pCellDataExterior)
			return pCellDataExterior->cellY;
		return 0;
	}

	char pad000[0x40];
	unsigned char cellFlags;
	char pad041[0xf];
	EXTERIOR_DATA* pCellDataExterior;
};

inline int FloorToInt(float v)
{
	float r = (float)(int)v;
	if (!(v - r >= 0.0f))
		r -= DAT_142c48d60;
	return (int)r;
}

struct InnerLambda1403ca960;
BSContainer::ForEachResult FUN_1403ca960(const InnerLambda1403ca960* lambda, TESObjectREFR* apRef);

// Captures of the lambda: the cell and the per-reference lambda it forwards to.
struct CellRefLambda1403cad10
{
	TESObjectCELL* pCell;
	const InnerLambda1403ca960* pFunc;
};

// src: PC_PDB_2019 0x1403cad10 (<lambda_47e2fdd8333c67c157fc3f37063e8e0a>::operator(), TESObjectCELL.cpp)
BSContainer::ForEachResult FUN_1403cad10(const CellRefLambda1403cad10* captures, TESObjectREFR* apRef)
{
	if (apRef)
	{
		int x = FloorToInt(apRef->locationX) >> 12;
		int y = FloorToInt(apRef->locationY) >> 12;
		if (x == captures->pCell->GetDataX() && y == captures->pCell->GetDataY())
			FUN_1403ca960(captures->pFunc, apRef);
	}
	return BSContainer::kContinue;
}
}   // namespace f4m_1403cad10
