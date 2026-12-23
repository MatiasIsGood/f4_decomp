// src/f4staging/f4blk_140290000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include <emmintrin.h>

// @f4 0x140299090
namespace f4m_140299090 {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void FUN_140298fc0(ListNode* node, int arg1, int arg2);
void FUN_141b0f450(NodePool* pool, int* initState);
void FUN_141b0f2e0(NodePool* pool, void* memory, int flags);

extern NodePool DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_140299090(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            FUN_140298fc0(node, 0, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace f4m_140299090

// @f4 0x1402991b0
namespace f4m_1402991b0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402991b0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402991b0

// @f4 0x140299200
namespace f4m_140299200 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140299200(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140299200

// @f4 0x140299250
namespace f4m_140299250 {
struct NiNode;
struct NiAVObject;
struct __declspec(align(16)) NiPoint4 {
    NiPoint4& operator=(const NiPoint4& src) { Set(src.x, src.y, src.z, src.w); return *this; }
    void Set(float fX, float fY, float fZ, float fW) { x = fX; y = fY; z = fZ; w = fW; }
    float x, y, z, w;
};
struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
};
struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct NiAVObject : NiRefObject {
    char pad[0x60];
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

struct NiUpdateData {
    float fTime;
    void* pCamera;
    void* pReserved;
    int uiFlags;
    NiUpdateData() throw() : fTime(0.0f), pCamera(0), pReserved(0), uiFlags(0) {}
};

struct ArgsType {
    void* pExtra;
    unsigned char uiLow : 5;
    unsigned char bFlag : 1;
    unsigned char uiHigh : 2;
    ArgsType() throw() : pExtra(0) { uiLow = 0; bFlag = 1; }
};

struct NiNodePtr {
    NiNode* p;
    NiNodePtr() : p(0) {}
    ~NiNodePtr() throw() {
        if (p) {
            NiRefObject* o = (NiRefObject*)p;
            unsigned int newRefCount = _InterlockedDecrement(&o->m_uiRefCount);
            if (newRefCount == 0) o->DeleteThis();
        }
    }
};

struct Actor;
const char* FUN_140408360(void* actor);

void FUN_141c8e0c0(const char* path, NiNode*& out, ArgsType& args);
void FUN_141ba3be0(NiNode* node, NiUpdateData& data);
NiAVObject* FUN_141c93980(NiNode* root, const BSFixedString& name, bool a, bool b);

// src: PC_PDB_2019 0x140299250
bool FUN_140299250(Actor* apActor, const BSFixedString& arBoneName, NiTransform& arReferencePose) throw()
{
    bool result = false;
    if (apActor) {
        NiNodePtr spskeleton;
        const char* model = FUN_140408360(apActor);
        ArgsType argstype;
        FUN_141c8e0c0(model, spskeleton.p, argstype);
        NiUpdateData update;
        FUN_141ba3be0(spskeleton.p, update);
        NiAVObject* bone = FUN_141c93980(spskeleton.p, arBoneName, true, true);
        if (bone) {
            arReferencePose = bone->m_kLocal;
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_140299250

// @f4 0x1402993d0
namespace f4m_1402993d0 {
class NiAVObject;
class NiNode;
class BSGeometry;

class TESObjectREFR {
public:
    virtual void UnidentifiedVirtual00();
    virtual void UnidentifiedVirtual01();
    virtual void UnidentifiedVirtual02();
    virtual void UnidentifiedVirtual03();
    virtual void UnidentifiedVirtual04();
    virtual void UnidentifiedVirtual05();
    virtual void UnidentifiedVirtual06();
    virtual void UnidentifiedVirtual07();
    virtual void UnidentifiedVirtual08();
    virtual void UnidentifiedVirtual09();
    virtual void UnidentifiedVirtual0A();
    virtual void UnidentifiedVirtual0B();
    virtual void UnidentifiedVirtual0C();
    virtual void UnidentifiedVirtual0D();
    virtual void UnidentifiedVirtual0E();
    virtual void UnidentifiedVirtual0F();
    virtual void UnidentifiedVirtual10();
    virtual void UnidentifiedVirtual11();
    virtual void UnidentifiedVirtual12();
    virtual void UnidentifiedVirtual13();
    virtual void UnidentifiedVirtual14();
    virtual void UnidentifiedVirtual15();
    virtual void UnidentifiedVirtual16();
    virtual void UnidentifiedVirtual17();
    virtual void UnidentifiedVirtual18();
    virtual void UnidentifiedVirtual19();
    virtual void UnidentifiedVirtual1A();
    virtual void UnidentifiedVirtual1B();
    virtual void UnidentifiedVirtual1C();
    virtual void UnidentifiedVirtual1D();
    virtual void UnidentifiedVirtual1E();
    virtual void UnidentifiedVirtual1F();
    virtual void UnidentifiedVirtual20();
    virtual void UnidentifiedVirtual21();
    virtual void UnidentifiedVirtual22();
    virtual void UnidentifiedVirtual23();
    virtual void UnidentifiedVirtual24();
    virtual void UnidentifiedVirtual25();
    virtual void UnidentifiedVirtual26();
    virtual void UnidentifiedVirtual27();
    virtual void UnidentifiedVirtual28();
    virtual void UnidentifiedVirtual29();
    virtual void UnidentifiedVirtual2A();
    virtual void UnidentifiedVirtual2B();
    virtual void UnidentifiedVirtual2C();
    virtual void UnidentifiedVirtual2D();
    virtual void UnidentifiedVirtual2E();
    virtual void UnidentifiedVirtual2F();
    virtual void UnidentifiedVirtual30();
    virtual void UnidentifiedVirtual31();
    virtual void UnidentifiedVirtual32();
    virtual void UnidentifiedVirtual33();
    virtual void UnidentifiedVirtual34();
    virtual void UnidentifiedVirtual35();
    virtual void UnidentifiedVirtual36();
    virtual void UnidentifiedVirtual37();
    virtual void UnidentifiedVirtual38();
    virtual void UnidentifiedVirtual39();
    virtual void UnidentifiedVirtual3A();
    virtual void UnidentifiedVirtual3B();
    virtual void UnidentifiedVirtual3C();
    virtual void UnidentifiedVirtual3D();
    virtual void UnidentifiedVirtual3E();
    virtual void UnidentifiedVirtual3F();
    virtual void UnidentifiedVirtual40();
    virtual void UnidentifiedVirtual41();
    virtual void UnidentifiedVirtual42();
    virtual void UnidentifiedVirtual43();
    virtual void UnidentifiedVirtual44();
    virtual void UnidentifiedVirtual45();
    virtual void UnidentifiedVirtual46();
    virtual void UnidentifiedVirtual47();
    virtual void UnidentifiedVirtual48();
    virtual void UnidentifiedVirtual49();
    virtual void UnidentifiedVirtual4A();
    virtual void UnidentifiedVirtual4B();
    virtual void UnidentifiedVirtual4C();
    virtual void UnidentifiedVirtual4D();
    virtual void UnidentifiedVirtual4E();
    virtual void UnidentifiedVirtual4F();
    virtual void UnidentifiedVirtual50();
    virtual void UnidentifiedVirtual51();
    virtual void UnidentifiedVirtual52();
    virtual void UnidentifiedVirtual53();
    virtual void UnidentifiedVirtual54();
    virtual void UnidentifiedVirtual55();
    virtual void UnidentifiedVirtual56();
    virtual void UnidentifiedVirtual57();
    virtual void UnidentifiedVirtual58();
    virtual void UnidentifiedVirtual59();
    virtual void UnidentifiedVirtual5A();
    virtual void UnidentifiedVirtual5B();
    virtual void UnidentifiedVirtual5C();
    virtual void UnidentifiedVirtual5D();
    virtual void UnidentifiedVirtual5E();
    virtual void UnidentifiedVirtual5F();
    virtual void UnidentifiedVirtual60();
    virtual void UnidentifiedVirtual61();
    virtual void UnidentifiedVirtual62();
    virtual void UnidentifiedVirtual63();
    virtual void UnidentifiedVirtual64();
    virtual void UnidentifiedVirtual65();
    virtual void UnidentifiedVirtual66();
    virtual void UnidentifiedVirtual67();
    virtual void UnidentifiedVirtual68();
    virtual void UnidentifiedVirtual69();
    virtual void UnidentifiedVirtual6A();
    virtual void UnidentifiedVirtual6B();
    virtual void UnidentifiedVirtual6C();
    virtual void UnidentifiedVirtual6D();
    virtual void UnidentifiedVirtual6E();
    virtual void UnidentifiedVirtual6F();
    virtual void UnidentifiedVirtual70();
    virtual void UnidentifiedVirtual71();
    virtual void UnidentifiedVirtual72();
    virtual void UnidentifiedVirtual73();
    virtual void UnidentifiedVirtual74();
    virtual void UnidentifiedVirtual75();
    virtual void UnidentifiedVirtual76();
    virtual void UnidentifiedVirtual77();
    virtual void UnidentifiedVirtual78();
    virtual void UnidentifiedVirtual79();
    virtual void UnidentifiedVirtual7A();
    virtual void UnidentifiedVirtual7B();
    virtual void UnidentifiedVirtual7C();
    virtual void UnidentifiedVirtual7D();
    virtual void UnidentifiedVirtual7E();
    virtual void UnidentifiedVirtual7F();
    virtual void UnidentifiedVirtual80();
    virtual void UnidentifiedVirtual81();
    virtual void UnidentifiedVirtual82();
    virtual void UnidentifiedVirtual83();
    virtual void UnidentifiedVirtual84();
    virtual void UnidentifiedVirtual85();
    virtual void UnidentifiedVirtual86();
    virtual void UnidentifiedVirtual87();
    virtual void UnidentifiedVirtual88();
    virtual void UnidentifiedVirtual89();
    virtual void UnidentifiedVirtual8A();
    virtual NiAVObject* Get3D(bool firstPerson);
};

struct NiTransform {
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
};

struct NiBound {
    NiPoint3 center;
    float radius;
};

class NiAVObject {
public:
    virtual void UnidentifiedVirtual00();
    virtual void UnidentifiedVirtual01();
    virtual void UnidentifiedVirtual02();
    virtual void UnidentifiedVirtual03();
    virtual NiNode* IsNode();
    virtual void UnidentifiedVirtual05();
    virtual void UnidentifiedVirtual06();
    virtual void UnidentifiedVirtual07();
    virtual BSGeometry* IsGeometry();

    uint32_t refCount;
    const char* name;
    void* controller;
    void* extraData;
    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiTransform previousWorld;
    NiBound worldBound;
    void* collisionObject;
    uint64_t flags;
    void* userData;
    float fadeAmount;
    float lastUpdated;
};

class NiChildArray {
public:
    virtual ~NiChildArray();

    NiAVObject** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
    uint16_t growBy;
};

class NiNode : public NiAVObject {
public:
    NiChildArray children;
};

enum VisitResult {
    kContinue,
    kStop,
};

struct ReferenceGeometryVisitor {
    TESObjectREFR*& reference;
};

void FUN_1402994a0(TESObjectREFR* reference, BSGeometry* geometry);
VisitResult FUN_14029f140(NiAVObject* object, ReferenceGeometryVisitor& visitor);

// src: reasoned name from the reference's scene geometry traversal.
void VisitReferenceGeometry(TESObjectREFR* reference)
{
    NiAVObject* root = reference->Get3D(false);
    VisitResult result = kContinue;
    ReferenceGeometryVisitor visitor = {reference};

    if (!root)
        return;

    if (BSGeometry* geometry = root->IsGeometry()) {
        FUN_1402994a0(visitor.reference, geometry);
        return;
    }

    if (NiNode* node = root->IsNode()) {
        unsigned int size = node->children.size;
        for (unsigned int index = 0; index < size; ++index) {
            if (result == kStop)
                break;

            NiAVObject* child = node->children.data[index];
            result = FUN_14029f140(child, visitor);
        }
    }
}
}   // namespace f4m_1402993d0

// @f4 0x1402994a0
namespace f4m_1402994a0 {
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T *begin() { return !size ? 0 : static_cast<T *>(this->data); }
  T *end() { return !size ? 0 : static_cast<T *>(this->data) + size; }
  template <class F> void ForEach(F &f) {
    for (T *it = begin(), *last = end(); it != last; ++it)
      if (f(*it) != 1)
        break;

  }
};

class __declspec(align(16)) NiPoint4 {
public:
  NiPoint4 &operator=(const NiPoint4 &src) {
    Set(src.x, src.y, src.z, src.w);
    return *this;
  }
  void Set(float fX, float fY, float fZ, float fW) {
    x = fX;
    y = fY;
    z = fZ;
    w = fW;
  }
  float x, y, z, w;
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
};
class NiTransform {
public:
  NiTransform() : m_fScale(1.0f) {}
  bool IsIdentity() const;
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};

class NiAVObject;
class Actor;

class BSSkinInstance {
public:
  void *vtable;
  unsigned int refCount;
  BSTArray<NiAVObject *> kBones;
  char pad28[0x60 - 0x28];
  NiTransform kRootParentToSkin;
};
class BSGeometry {
public:
  char pad0[0x140];
  BSSkinInstance *spSkinInstance;
};

struct BoneOriginVisitor {
  Actor *const &apActor;
  BSSkinInstance *const &pskin;
  unsigned int &currboneindex;
  int operator()(NiAVObject *const &apBone) const;
};
extern int FUN_14029c6b0(const BoneOriginVisitor &aVisitor, NiAVObject *const &apBone);
inline int BoneOriginVisitor::operator()(NiAVObject *const &apBone) const { return FUN_14029c6b0(*this, apBone); }

namespace BSDismember {
void CalculateBoneOriginOffset(Actor *apActor, BSGeometry *apGeometry);
}

// src: PC_PDB_2019 0x1402994a0
void BSDismember::CalculateBoneOriginOffset(Actor *apActor, BSGeometry *apGeometry) {
  BSSkinInstance *pskin = apGeometry->spSkinInstance;
  if (apActor) {
    if (pskin) {
      NiTransform pivotoffset;
      pivotoffset = pskin->kRootParentToSkin;
      if (pivotoffset.IsIdentity()) {
        unsigned int currboneindex = 0;
        BoneOriginVisitor visitor = {apActor, pskin, currboneindex};
        pskin->kBones.ForEach(visitor);
      }
    }
  }
}
}   // namespace f4m_1402994a0

// @f4 0x140299630
namespace f4m_140299630 {
class Context_140299630
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76();
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void V88();
    virtual void V89();
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual void V97();
    virtual void V98();
    virtual void V99();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void* GetTarget() throw();     // 0x468
};

void FUN_141b13830(void* self) throw();

class ChunkQueue_1402a0190
{
public:
    ~ChunkQueue_1402a0190() throw();

    char head[8];
    void* first;
    void** cursor;
    void* second;
    __m128i zero;
    void* tail;
    uint32_t count;
};

struct Capture_140299630
{
    Capture_140299630(bool* f, Context_140299630** c) throw() : flag(f), context(c) {}
    bool* flag;
    Context_140299630** context;
};

void FUN_14029f060(void* target, ChunkQueue_1402a0190** queue) throw();
void FUN_14029ea80(ChunkQueue_1402a0190* queue, const Capture_140299630& capture) throw();

void FUN_140299630(Context_140299630* context, bool flag)
{
    uint64_t storage[8];
    ChunkQueue_1402a0190* queue = (ChunkQueue_1402a0190*)storage;
    FUN_141b13830(queue->head);
    queue->first = 0;
    queue->cursor = &queue->first;
    queue->second = 0;
    queue->zero = _mm_setzero_si128();
    queue->tail = 0;
    queue->count = 0;
    ChunkQueue_1402a0190* pointer = queue;
    FUN_14029f060(context->GetTarget(), &pointer);
    FUN_14029ea80(queue, Capture_140299630(&flag, &context));
    queue->ChunkQueue_1402a0190::~ChunkQueue_1402a0190();
}
}   // namespace f4m_140299630

// @f4 0x1402996e0
namespace f4m_1402996e0 {
struct ItemBlock_1402996e0
{
    void* items[0x20];
    ItemBlock_1402996e0* next;
};

struct Collection_1402996e0
{
    void* unk00;
    ItemBlock_1402996e0* head;
    ItemBlock_1402996e0** headRef;
    void* unk18;
    void* unk20;
    void* unk28;
    void** current;
    uint32_t count;
};

extern "C" void FUN_141b13830(Collection_1402996e0* collection);
extern "C" void FUN_14029ef90(void* source, Collection_1402996e0** result);
extern "C" void FUN_1402997c0(void* context, void* item);
extern "C" void FUN_1402a0190(Collection_1402996e0* collection);

// src: PC_PDB_2019 0x1402996e0
void FUN_1402996e0(void* context, void* source)
{
    Collection_1402996e0 collection;
    FUN_141b13830(&collection);
    collection.head = nullptr;
    collection.headRef = &collection.head;
    collection.unk18 = nullptr;
    collection.unk20 = nullptr;
    collection.unk28 = nullptr;
    collection.current = nullptr;
    collection.count = 0;

    Collection_1402996e0* result = &collection;
    FUN_14029ef90(source, &result);

    ItemBlock_1402996e0* block = collection.head;
    uint32_t remaining = collection.count;
    void** it = collection.current;
    void** end = (void**)((char*)block + 0x100);

    while (remaining != 0)
    {
        void* item = *it;
        --remaining;
        FUN_1402997c0(context, item);
        ++it;
        if (it >= end)
        {
            block = block->next;
            if (block)
            {
                it = (void**)block;
                end = (void**)((char*)block + 0x100);
            }
        }
    }

    FUN_1402a0190(&collection);
}
}   // namespace f4m_1402996e0

// @f4 0x1402997c0
namespace f4m_1402997c0 {
class Arg1;
struct Local18;
struct Localm38;
struct Type3_0;
struct Result0;
struct Type5_10;
struct Type6_10;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual Result0* V59();
};

struct Local18
{
	Type3_0* p0;
};

struct Localm38
{
	void* p0;
	void* p8;
	void* p10;
	void* p18;
	void* p20;
	void* p28;
};

struct Type3_0
{
	char pad00[0x10];
	Type6_10* p10;
};

struct Result0
{
	char pad00[0x10];
	Type5_10* p10;
};

struct Type5_10
{
	char pad00[0x60];
	unsigned char u60;
};

struct Type6_10
{
	char pad00[0x60];
	unsigned char u60;
};

unsigned __int64 FUN_140d6fdc0(unsigned __int64);
void FUN_14029ed20(unsigned __int64, void*);

Type3_0* FUN_1402997c0(unsigned __int64 auiArg0, Arg1* apArg1)
{
	Localm38 kLocalm38;
	Local18 kLocal18;
	Result0* r0 = apArg1->V59();
	kLocalm38.p0 = &kLocal18;
	kLocal18.p0 = (Type3_0*)r0;
	kLocalm38.p8 = &auiArg0;
	kLocalm38.p10 = &apArg1;
	kLocalm38.p18 = &auiArg0;
	kLocalm38.p20 = &kLocal18;
	kLocalm38.p28 = &kLocalm38;
	Type3_0* v4;
	v4 = (Type3_0*)r0;
	if (r0)
	{
	Type5_10* v0 = (Type5_10*)r0->p10;
	Type3_0* v3;
	v3 = (Type3_0*)v0;
	if (!v0 || !v0->u60)
	{
	unsigned __int64 r1 = FUN_140d6fdc0(auiArg0);
	FUN_14029ed20(r1, &kLocalm38.p18);
	Type3_0* v1 = (Type3_0*)kLocal18.p0;
	Type6_10* v2 = (Type6_10*)v1->p10;
	if (v2)
	{
	v2->u60 = 1;
	}
	v3 = (Type3_0*)v1;
	}
	v4 = (Type3_0*)v3;
	}
	return v4;
}
}   // namespace f4m_1402997c0

// @f4 0x140299870
namespace f4m_140299870 {
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T *begin() { return !size ? 0 : static_cast<T *>(this->data); }
  T *end() { return !size ? 0 : static_cast<T *>(this->data) + size; }
  template <class F> void ForEach(F &f) {
    for (T *it = begin(), *last = end(); it != last; ++it)
      if (f(*it) != 1)
        break;

  }
};

class __declspec(align(16)) NiPoint4 {
public:
  NiPoint4 &operator=(const NiPoint4 &src) {
    Set(src.x, src.y, src.z, src.w);
    return *this;
  }
  void Set(float fX, float fY, float fZ, float fW) {
    x = fX;
    y = fY;
    z = fZ;
    w = fW;
  }
  float x, y, z, w;
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
};
class NiTransform {
public:
  NiTransform() : m_fScale(1.0f) {}
  bool IsIdentity() const;
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};

class NiAVObject;
class TESRace;
enum SEX {};

class BSSkinInstance {
public:
  void *vtable;
  unsigned int refCount;
  BSTArray<NiAVObject *> kBones;
  char pad28[0x60 - 0x28];
  NiTransform kRootParentToSkin;
};
class BSGeometry {
public:
  char pad0[0x140];
  BSSkinInstance *spSkinInstance;
};

struct BoneOriginVisitor {
  TESRace *const &apRace;
  const SEX &aeGender;
  BSSkinInstance *const &pskin;
  unsigned int &currboneindex;
  int operator()(NiAVObject *const &apBone) const;
};
extern int FUN_14029c3d0(const BoneOriginVisitor &aVisitor, NiAVObject *const &apBone);
inline int BoneOriginVisitor::operator()(NiAVObject *const &apBone) const { return FUN_14029c3d0(*this, apBone); }

namespace BSDismember {
void CalculateBoneOriginOffset(TESRace *apRace, BSGeometry *apGeometry, SEX aeGender);
}

// src: PC_PDB_2019 0x140299870
void BSDismember::CalculateBoneOriginOffset(TESRace *apRace, BSGeometry *apGeometry, SEX aeGender) {
  BSSkinInstance *pskin = apGeometry->spSkinInstance;
  if (apRace) {
    if (pskin) {
      NiTransform pivotoffset;
      pivotoffset = pskin->kRootParentToSkin;
      if (pivotoffset.IsIdentity()) {
        unsigned int currboneindex = 0;
        BoneOriginVisitor visitor = {apRace, aeGender, pskin, currboneindex};
        pskin->kBones.ForEach(visitor);
      }
    }
  }
}
}   // namespace f4m_140299870
