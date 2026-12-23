// src/f4staging/f4blk_140430000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140430510
namespace f4m_140430510 {
struct Localm128;
struct Object;
struct Type2_e0;

struct Localm128
{
	char pad00[0x108];
	unsigned __int64 u108;
	unsigned int u110;
	char pad114[0xc];
};

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0xcc];
	Type2_e0* pe0;
};

struct Type2_e0
{
	char pad00[0x1a];
	unsigned char u1a;
};

unsigned char FUN_1404315d0(Object*, unsigned __int64, void*);
void FUN_140433550(unsigned __int64, void*);

unsigned char FUN_140430510(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Localm128 kLocalm128;
	kLocalm128.u108 = 0;
	kLocalm128.u110 = 0;
	Type2_e0* v0 = apThis->pe0;
	if (v0)
	{
	if (v0->u1a != 0x2b)
	{
	if (!((unsigned char)(apThis->u10 >> 0xe) & 1))
	{
	if (auiArg1)
	{
	unsigned char r0 = FUN_1404315d0(apThis, auiArg1, &kLocalm128);
	if ((unsigned char)r0)
	{
	FUN_140433550(auiArg2, &kLocalm128);
	return 1;
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_140430510

// @f4 0x140430580
namespace f4m_140430580 {
struct Arg1;
class Object;

struct Arg1
{
	char pad00[0x1a];
	unsigned char u1a;
};

class Object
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
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155(Arg1*);
};

unsigned char FUN_1404082e0();

Arg1* FUN_140430580(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = FUN_1404082e0();
	apArg1->u1a = (unsigned char)r0;
	apThis->V155(apArg1);
	return apArg1;
}
}   // namespace f4m_140430580

// @f4 0x1404305c0
namespace f4m_1404305c0 {
// The part of the sub-object's vtable this function uses.  src: reasoned name
struct SubObject;

struct SubObjectVtable
{
    void* m_pUnused[0x10 / 8];
    void (*m_pRelease)(SubObject* aSelf);
};

// The sub-object the call is made on.  src: reasoned name
struct SubObject
{
    SubObjectVtable* m_pVtable;  // +0x00
};

// The holder of the sub-object.  src: reasoned name
struct SubHolder
{
    char pad0[0x18];
    SubObject m_sub;  // +0x18
};

// Releases the sub-object.  src: reasoned name
int FUN_1404305c0(SubHolder* self)
{
    self->m_sub.m_pVtable->m_pRelease(&self->m_sub);
    return 0;
}
}   // namespace f4m_1404305c0

// @f4 0x1404305e0
namespace f4m_1404305e0 {
class NiAVObject;
class TESForm;

class BSFixedString;
extern BSFixedString *FUN_141b41ca0(BSFixedString *) throw();
extern BSFixedString *FUN_141b41d70(BSFixedString *, const BSFixedString &) throw();
extern void FUN_141b41e60(BSFixedString *) throw();
class BSFixedString {
public:
  const char *data;
  BSFixedString() throw() { FUN_141b41ca0(this); }
  BSFixedString(const BSFixedString &o) throw() { FUN_141b41d70(this, o); }
  ~BSFixedString() throw() { FUN_141b41e60(this); }
  unsigned int QLength() const throw();
  bool operator==(const BSFixedString &rhs) const { return data == rhs.data; }
};

template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
};
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
  H handle;
  BSPointerHandle() throw();
};

enum BSEventNotifyControl { BSEventNotifyControl_Continue };
template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &arEvtC, BSTEventSource<E> *apSource) = 0;
};

class TESObjectREFR;
struct BSAnimationGraphEvent {
  const TESObjectREFR *pHolder;
  BSFixedString tag;
  BSFixedString payload;
};
struct BSActiveGraphIfInactiveEvent;

struct BGSAnimSoundEvent {
  unsigned __int64 uiRefHandle;
  BSFixedString tag;
  BSFixedString sound;
  BSFixedString payload;
  BSPointerHandle<TESObjectREFR> hTarget;
  BGSAnimSoundEvent(const BSPointerHandle<TESObjectREFR> &ahRef, const BSFixedString &arTag, const BSFixedString &arPayload)
      : uiRefHandle(ahRef.handle.uiHandle), tag(arTag), payload(arPayload), hTarget(ahRef) {}
};

namespace BGSAnimSoundStateManager {
bool IsAnimSoundTag(const BSFixedString &arTag, unsigned int aPayloadLen) throw();
BSEventNotifyControl ProcessEvent(const BGSAnimSoundEvent &arEvtC) throw();
}

class BSUtilities {
public:
  static NiAVObject *GetObjectByName(NiAVObject *apScene, const BSFixedString &aName, bool bTestScenegraph, bool abDefer) throw();
};

namespace hknpMotionPropertiesId {
enum Preset { STATIC, DYNAMIC };
}
class TaskQueueInterface {
public:
  void QueueHavokMotionChange(NiAVObject *__restrict ap3D, hknpMotionPropertiesId::Preset aeType, bool abForce) throw();
};
extern TaskQueueInterface *DAT_145ac64f0;

class BGSOpenCloseForm {
public:
  static bool IsOpenCloseEvent(const BSFixedString &arEvent, bool &arbOpen) throw();
  static bool IsOpenCloseForm(TESForm *apForm) throw();
  static void HandleAnimEnd(TESObjectREFR *apAnimRef, bool abOpen) throw();
};

extern BSFixedString DAT_1458d5030, DAT_1458d5250, DAT_1458d52a0, DAT_1458d53d8;

class TESForm {
public:
  virtual ~TESForm();
  void *pSourceFiles;
  unsigned int flags, formID;
  unsigned short inGameFormFlags;
  unsigned char cFormType;
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  long refs;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent> {
public:
  char otherBases[0x78];
  class TESObjectCELL *pParentCell;
  struct {
    char anglesAndLocation[32];
    TESForm *pObjectReference;
  } data;

  virtual NiAVObject *Get3D() const throw();
  BSPointerHandle<TESObjectREFR> GetHandle() throw();
  void InitChildActivates(TESObjectREFR *apActionRef) throw();
  bool SetBoneCulled(const BSFixedString &arBoneNameC, bool abCull) throw();
  virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent &arEvtC, BSTEventSource<BSAnimationGraphEvent> *);

protected:
  void ReleaseAllAnimSounds() throw();
};

// src: PC_PDB_2019 0x1404305e0
BSEventNotifyControl TESObjectREFR::ProcessEvent(const BSAnimationGraphEvent &arEvtC, BSTEventSource<BSAnimationGraphEvent> *) {
  if (BGSAnimSoundStateManager::IsAnimSoundTag(arEvtC.tag, arEvtC.payload.QLength())) {
    BGSAnimSoundStateManager::ProcessEvent(BGSAnimSoundEvent(GetHandle(), arEvtC.tag, arEvtC.payload));
    return BSEventNotifyControl_Continue;
  }
  if (arEvtC.tag == DAT_1458d5030) {
    ReleaseAllAnimSounds();
    return BSEventNotifyControl_Continue;
  }
  if (arEvtC.tag == DAT_1458d5250) {
    InitChildActivates(0);
    return BSEventNotifyControl_Continue;
  }
  if (arEvtC.tag == DAT_1458d52a0) {
    if (arEvtC.payload.QLength()) {
      BSFixedString nodeToGet(arEvtC.payload);
      NiAVObject *pNode = BSUtilities::GetObjectByName(TESObjectREFR::Get3D(), nodeToGet, true, true);
      if (pNode)
        DAT_145ac64f0->QueueHavokMotionChange(pNode, hknpMotionPropertiesId::DYNAMIC, true);
      return BSEventNotifyControl_Continue;
    }
  } else if (arEvtC.tag == DAT_1458d53d8 && arEvtC.payload.QLength()) {
    SetBoneCulled(arEvtC.payload, true);
    return BSEventNotifyControl_Continue;
  } else {
    bool bopen = false;
    if (BGSOpenCloseForm::IsOpenCloseEvent(arEvtC.tag, bopen) && BGSOpenCloseForm::IsOpenCloseForm(data.pObjectReference))
      BGSOpenCloseForm::HandleAnimEnd(this, bopen);
  }
  return BSEventNotifyControl_Continue;
}
}   // namespace f4m_1404305e0

// @f4 0x1404307e0
namespace f4m_1404307e0 {
class TESObjectREFR;

bool FUN_1404307e0(const TESObjectREFR*)
{
    return false;
}
}   // namespace f4m_1404307e0

// @f4 0x1404307f0
namespace f4m_1404307f0 {
class TESObjectREFR;

bool FUN_1404307f0(const TESObjectREFR*)
{
    return false;
}
}   // namespace f4m_1404307f0

// @f4 0x140430ad0
namespace f4m_140430ad0 {
// Does nothing (an empty override or callback).
void FUN_140430ad0()
{
}
}   // namespace f4m_140430ad0

// @f4 0x140430ae0
namespace f4m_140430ae0 {
extern "C" {
extern __declspec(thread) int DAT_146a8c9c0;
}

extern unsigned DAT_1467347b4;
extern unsigned char DAT_142c49db8[];

struct NiNode;

struct NiAVObjectVtable {
    void* slot00[4];
    NiNode* (*getNode)(void* object);
};

struct NiAVObject {
    NiAVObjectVtable* vtable;
};

struct NiNode {
    NiAVObjectVtable* vtable;
};

struct IAnimationGraphManagerHolder {
    void* reserved;
};

struct TESObjectREFR;

struct TESObjectREFRVtable {
    void* slot00[143];
    bool (*populateGraphProjectsToLoad)(TESObjectREFR* object, NiNode* node, void* updateData);
    void* slot80[18];
    void** (*getBiped)(TESObjectREFR* object);
};

struct TESObjectREFR {
    TESObjectREFRVtable* vtable;
    unsigned char gap08[8];
    uint32_t iFormFlags;
    unsigned char gap14[6];
    uint8_t cFormType;
    unsigned char gap1b[0x2d];
    IAnimationGraphManagerHolder graphManagerHolder;

protected:
    void InitAnimation(); // src: PC_PDB_2019 0x140430ae0
};

struct NiUpdateData {
    float fTime;
    uint32_t gap04;
    void* pCamera;
    uint32_t flags;
    uint32_t renderObjects;
    BSTArrayBase fadeNodeDepth;
};

struct AllocFunctor {
    void* vftable;
    void* allocator;
};

struct AllocationContext {
    uint32_t previous;
};

NiAVObject* FUN_140405e50(TESObjectREFR* object);
bool FUN_1403f3ae0(TESObjectREFR* object);
bool FUN_14081cdb0(IAnimationGraphManagerHolder* holder);
void FUN_141b10d00(BSTArrayBase* array);
bool FUN_141b10d50(BSTArrayBase* array, void* functor, uint32_t count, uint32_t itemSize);
bool FUN_14081d7a0(IAnimationGraphManagerHolder* holder, void* updateData);
void FUN_141b114b0(void* allocatorContext);
void FUN_141b10fc0(BSTArrayBase* array);
void FUN_14081daa0(IAnimationGraphManagerHolder* holder, bool enable);
bool FUN_140430ee0(TESObjectREFR* object, NiNode* node);
void FUN_141ba3be0(NiNode* node, NiUpdateData* updateData);
void FUN_140152980(TESObjectREFR* object, uint32_t changeFlags);
bool FUN_140409470(TESObjectREFR* object);
void FUN_140408270(TESObjectREFR* object);

void TESObjectREFR::InitAnimation()
{
    AllocationContext context;
    uint32_t flags = iFormFlags;
    TESObjectREFR* self = this;
    if (((unsigned char)(flags >> 5) & 1) != 0)
        return;

    NiAVObject* object3D = FUN_140405e50(self);
    if (object3D != nullptr)
    {
        NiNode* node = object3D->vtable->getNode(object3D);
        if (node != nullptr && !FUN_1403f3ae0(self))
        {
            bool hasGraph = FUN_14081cdb0(&self->graphManagerHolder);
            NiUpdateData updateData;
            if (!hasGraph)
            {
                context.previous = DAT_146a8c9c0;
                DAT_146a8c9c0 = 115;

                *(uint64_t*)&updateData = 0;
                *((uint64_t*)&updateData + 1) = 0;
                *(uint32_t*)((unsigned char*)&updateData + 0x10) = 0;
                FUN_141b10d00(&updateData.fadeNodeDepth);

                AllocFunctor functor;
                functor.vftable = (void*)DAT_142c49db8;
                functor.allocator = &updateData;
                FUN_141b10d50(&updateData.fadeNodeDepth, &functor, 2, 0x118);

                if (self->vtable->populateGraphProjectsToLoad(self, node, &updateData))
                    hasGraph = FUN_14081d7a0(&self->graphManagerHolder, &updateData);

                if (updateData.pCamera != nullptr)
                {
                    size_t count = updateData.fadeNodeDepth.size;
                    if ((uint32_t)count != 0)
                    {
                        uint64_t* targetFlags = (uint64_t*)((unsigned char*)updateData.pCamera + 0x108);
                        do
                        {
                            if (*targetFlags != 0)
                                *targetFlags = 0;
                            targetFlags += 35;
                            --count;
                        } while (count != 0);
                    }
                    FUN_141b114b0(&updateData);
                    updateData.fadeNodeDepth.size = 0;
                }
                FUN_141b10fc0(&updateData.fadeNodeDepth);
                DAT_146a8c9c0 = context.previous;
            }

            if (hasGraph)
                FUN_14081daa0(&self->graphManagerHolder, true);

            if (!hasGraph)
            {
                if (FUN_140430ee0(self, node))
                    goto forceChange;
            }
            else
            {
                TESObjectREFR* actor = (self->cFormType == 0x41) ? self : nullptr;
                if (actor == nullptr)
                {
                    updateData.pCamera = nullptr;
                    updateData.flags = 0x200;
                    updateData.renderObjects = 0;
                    updateData.fadeNodeDepth.size = 0;
                    updateData.fTime = 0.0f;
                    FUN_141ba3be0(node, &updateData);
                }
            }

            if (hasGraph)
            {
        forceChange:
                FUN_140152980(self, 0x10000000);
            }
        }
    }

    void** biped = self->vtable->getBiped(self);
    if (*biped != nullptr && !FUN_140409470(self))
        FUN_140408270(self);
}
}   // namespace f4m_140430ae0

// @f4 0x140430ee0
namespace f4m_140430ee0 {
extern "C" void FUN_1403f8c40(void* self, void* a, uint32_t b);

struct Cls_140430ee0 {
    uint8_t unk00[0xe0];
    uint8_t* p0e0;
};

extern "C" void FUN_140430ee0(Cls_140430ee0* self, void* a)
{
    uint8_t* p = self->p0e0;
    if (p[0x1a] == 0x2b) {
        uint8_t v = p[0x2cf];
        if (static_cast<uint8_t>(v - 0xa) <= 1) {
            FUN_1403f8c40(self, a, 0);
        }
    }
    void** vt = *reinterpret_cast<void***>(self);
    void (*fn)(void*, void*) = reinterpret_cast<void (*)(void*, void*)>(vt[0x4c8 / 8]);
    fn(self, a);
}
}   // namespace f4m_140430ee0

// @f4 0x140430f40
namespace f4m_140430f40 {
// Iterator state handed to the per-element worker.
struct Iter { void* value; };

// Element of the fixed array at +0x10 (stride 0x58); opaque here.
struct Element { char data[0x58]; };

// Owner of the array of 0x2c elements starting at offset 0x10.
struct Container { char pad[0x10]; Element arr[0x2c]; };

// Stores the iterator's initial value and returns the iterator.
Iter* FUN_1401bda20(Iter* it, void* value);

// Runs the worker over one element; returns whether iteration should continue.
bool FUN_1401bda30(Iter* it, int* index, Element* element);

bool FUN_140430f40(void* unused, Container** pp, void* arg3)
{
    if (*pp != 0)
    {
        Iter it;
        FUN_1401bda20(&it, arg3);

        Container* c = *pp;
        bool alive = true;
        unsigned int i = 0;
        while (alive)
        {
            int index = (int)i;
            alive = FUN_1401bda30(&it, &index, &c->arr[i]);
            ++i;
            if (i < 0x2c)
                continue;
            break;
        }
    }
    return true;
}
}   // namespace f4m_140430f40

// @f4 0x140430fb0
namespace f4m_140430fb0 {
struct String_140430fb0
{
    const char* data;                  
};

struct Context_140430fb0
{
    uint64_t unk00;                    
};

struct Node_140430fb0
{
    uint32_t code;                     
};

struct Out_140430fb0
{
    uint64_t unk00;                    
};

struct Payload_140430fb0
{
    uint64_t code64;                   
    String_140430fb0 source;           
    String_140430fb0 derived;          
    String_140430fb0 label;            
    uint32_t code32;                   
};

extern uint32_t DAT_1458d4178;
extern String_140430fb0 DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern uint8_t DAT_142b57d10;

void FUN_141b41d40(String_140430fb0* str, const char* text);
void FUN_141b41d70(String_140430fb0* dst, const String_140430fb0* src);
void FUN_141b41e60(String_140430fb0* str);
void FUN_142936bcc(void* target);
Node_140430fb0* FUN_140411410(Context_140430fb0* context, Out_140430fb0* out);
String_140430fb0* FUN_14016cb60();
void FUN_141b41ca0(String_140430fb0* out);
void FUN_14016c210(Payload_140430fb0* payload);

void FUN_140430fb0(Context_140430fb0* context)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }

    Out_140430fb0 out;
    Node_140430fb0* node = FUN_140411410(context, &out);
    String_140430fb0* source = FUN_14016cb60();

    Payload_140430fb0 payload;
    payload.code64 = node->code;
    FUN_141b41d70(&payload.source, source);
    FUN_141b41ca0(&payload.derived);
    FUN_141b41d70(&payload.label, &DAT_1458d4170);
    payload.code32 = node->code;
    FUN_14016c210(&payload);
    FUN_141b41e60(&payload.label);
    FUN_141b41e60(&payload.derived);
    FUN_141b41e60(&payload.source);
}
}   // namespace f4m_140430fb0
