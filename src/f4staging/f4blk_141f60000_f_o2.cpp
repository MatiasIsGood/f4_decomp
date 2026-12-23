// src/f4staging/f4blk_141f60000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x141f6f2c0
namespace f4m_141f6f2c0 {
// BSModifyOnceModifier vtable.  src: RTTI (??_7BSModifyOnceModifier@@6B@)
extern "C" char DAT_142ea5a98[];

// The base node constructor.  src: traced callee
extern "C" void FUN_1418bb520(void* self, uint32_t uArg);

// The modifier that runs its change only once.  src: RTTI (BSModifyOnceModifier)
struct BSModifyOnceModifier {
    void* m_pVTable;          // +0x00
    uint8_t m_pad08[0x28];
    uint64_t m_uFlags30;      // +0x30
    uint8_t m_pad38[0x18];
    uint8_t m_ucField50;      // +0x50
    uint8_t m_pad51[0x0f];
    void* m_pField60;         // +0x60
    uint8_t m_pad68[0x08];
    void* m_pField70;         // +0x70
};

// Initialises the modifier.  src: RTTI (BSModifyOnceModifier)
BSModifyOnceModifier* FUN_141f6f2c0(BSModifyOnceModifier* self)
{
    FUN_1418bb520(self, 0x75);

    uint8_t* pucField50 = &self->m_ucField50;
    *pucField50 = 1;

    self->m_pVTable = DAT_142ea5a98;
    self->m_pField60 = 0;
    self->m_pField70 = 0;
    self->m_uFlags30 |= 3;
    return self;
}
}   // namespace f4m_141f6f2c0

// @f4 0x141f6f300
namespace f4m_141f6f300 {
// src: RTTI (??_7BSModifyOnceModifier@@6B@ at DAT_142ea5a98, the vtable installed here).
extern const void* const DAT_142ea5a98;

// hkbModifier as far as this constructor touches it: vtable, the node flags at 0x30 and the node type byte at 0x43.
struct HavokModifierBase
{
	const void* const* m_vtable;  // 00
	uint64_t m_unk08;             // 08
	uint64_t m_unk10;             // 10
	uint64_t m_unk18;             // 18
	uint32_t m_unk20;             // 20
	uint32_t m_unk24;             // 24
	uint64_t m_unk28;             // 28
	uint64_t m_flags;             // 30
	uint64_t m_unk38;             // 38
	uint8_t m_unk40;              // 40
	uint8_t m_unk41;              // 41
	uint8_t m_unk42;              // 42
	uint8_t m_type;               // 43
};

// hkFinishLoadingFlag: Havok's finish-loading constructor tag (m_finishing is non-zero when an object loaded in place
// is being finished).
struct HavokFinishLoadingFlag
{
	int m_finishing;  // 00
};

// The base constructor taking the finish-loading flag.
void FUN_1418bb890(HavokModifierBase* a_modifier, HavokFinishLoadingFlag a_flag);

// BSModifyOnceModifier: the modifier with nothing of its own touched here.
struct ModifyOnceModifier_141f6f300 : HavokModifierBase
{
	ModifyOnceModifier_141f6f300* FUN_141f6f300(HavokFinishLoadingFlag a_flag);
};

// The finish-loading constructor: builds the base, sets two flag bits, installs this class's vtable and, when
// finishing, writes the node type.
ModifyOnceModifier_141f6f300* ModifyOnceModifier_141f6f300::FUN_141f6f300(HavokFinishLoadingFlag a_flag)
{
	FUN_1418bb890(this, a_flag);
	m_flags |= 3;
	m_vtable = &DAT_142ea5a98;
	if (a_flag.m_finishing)
		m_type = 0x75;
	return this;
}
}   // namespace f4m_141f6f300

// @f4 0x141f6f340
namespace f4m_141f6f340 {
// A reference-counted engine object with a type tag.  src: reasoned name
struct RefObject {
    void** vtable;      // +0x00
    char pad08[0x3a];
    uint8_t kind;       // +0x42
};

// The modifier that runs its change only once.  src: RTTI (BSModifyOnceModifier)
struct BSModifyOnceModifier {
    void** vtable;      // +0x00
    char pad08[0x58];
    RefObject* first;   // +0x60
    char pad68[0x08];
    RefObject* second;  // +0x70
};

// BSModifyOnceModifier vtable.  src: RTTI
extern "C" void* DAT_142ea5a98[];

typedef void (*DeleteObject)(RefObject* object, uint32_t flags);

void FUN_14171ccb0(void* self);

// Releases the objects the modifier owns, then destroys the node base.  src: reasoned name
void FUN_141f6f340(BSModifyOnceModifier* self)
{
    *(void**)self = DAT_142ea5a98;

    RefObject* object = self->first;
    if (object != NULL && object->kind == 2)
        ((DeleteObject)object->vtable[0])(object, 1);

    object = self->second;
    if (object != NULL && object->kind == 2)
        ((DeleteObject)object->vtable[0])(object, 1);

    FUN_14171ccb0(self);
}
}   // namespace f4m_141f6f340

// @f4 0x141f6f3a0
namespace f4m_141f6f3a0 {
class hkbBehaviorGraph;
class hkbCharacterSetup;
class hkbNode;

class hkbCharacter {
public:
  char m_state[0x78];
  hkbCharacterSetup *m_setup;
  hkbBehaviorGraph *m_behaviorGraph;
  hkbBehaviorGraph *getBehavior() const throw() { return m_behaviorGraph; }
};

class hkbContext {
public:
  hkbBehaviorGraph *getRootBehavior() const throw() { return m_rootBehavior != 0 ? m_rootBehavior : m_character->getBehavior(); }
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  mutable hkbBehaviorGraph *m_behavior;
};

struct hkbSyncVariableSetup {
  void setRootBehavior(hkbBehaviorGraph &rootBehavior) throw();
  void setCharacterSetup(const hkbCharacterSetup &characterSetup) throw();
  void setCurrentBehavior(hkbBehaviorGraph &currentBehavior) throw();
  char m_data[0x50];
};

struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};

struct hkbNodeInfo {
  __forceinline void *__cdecl operator new(hk_size_t nbytes) throw() {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
  }
  hkbNodeInfo(hkbNode *nodeClone) throw() {
    m_nodeTemplate = 0;
    m_nodeClone = nodeClone;
    m_behavior = 0;
    m_rootwardmostParentClone = 0;
    m_parentClone = 0;
    m_index = -1;
    m_numParents = 0;
    m_countParents = 0;
    m_flags = FLAG_NONE;
  }
  hkbNode *m_nodeTemplate;
  hkbNode *m_nodeClone;
  hkbBehaviorGraph *m_behavior;
  hkbNode *m_rootwardmostParentClone;
  hkbNode *m_parentClone;
  hkArray<hkbNodeChildInfo> m_activeChildren;
  hkInt16 m_index;
  hkUint8 m_numParents;
  hkUint8 m_countParents;
  enum Flags { FLAG_NONE = 0, FLAG_HAS_ACTIVATE_BEEN_CALLED = 1 << 4 };
  hkFlags<Flags, hkInt8> m_flags;
  void setHasActivateBeenCalled() throw() { m_flags.orWith(FLAG_HAS_ACTIVATE_BEEN_CALLED); }
};

class hkbBindable : public hkReferencedObject {
public:
  virtual void collectBindables(void *);
  virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup &syncVariableSetup, hkbBehaviorGraph &rootBehavior, bool reverse);
  virtual void copyVariableToEnable(hkbSyncVariableSetup &, hkbBehaviorGraph &);
  void *m_variableBindingSet;
  hkArray<hkbBindable *> m_cachedBindables;
  hkBool m_areBindablesCached, m_hasEnableChanged;
};

class hkbNode : public hkbBindable {
public:
  virtual void activate(const hkbContext &context);
  virtual void update(const hkbContext &context, hkReal timestep);
  virtual void handleEvent(const hkbContext &);
  virtual void deactivate(const hkbContext &context);
  __forceinline hkbNodeInfo &createAndAccessNodeInfo() throw() {
    if (m_nodeInfo == 0)
      m_nodeInfo = new hkbNodeInfo(this);
    return *m_nodeInfo;
  }
  hkUint64 m_userData;
  hkStringPtr m_name;
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
  hkbNodeInfo *m_nodeInfo;
};

class hkbModifier : public hkbNode {
public:
  hkBool m_enable;
  hkBool m_padModifier[3];
};

class hkbModifierUtils {
public:
  static void update(const hkbContext &context, hkbModifier &modifier, float timestep, hkbSyncVariableSetup &syncVariableSetup) throw();
};

class BSModifyOnceModifier : public hkbModifier {
public:
  virtual void activate(const hkbContext &arContext);
  char m_pad[0x60 - 0x58];
  hkbModifier *m_pOnActivateModifier;
  void *m_gap;
  hkbModifier *m_pOnDeactivateModifier;
};

// src: PC_PDB_2019 0x141f6f3a0
void BSModifyOnceModifier::activate(const hkbContext &arContext) {
  if (m_enable && m_pOnActivateModifier && arContext.getRootBehavior() && arContext.m_behavior && arContext.m_character->m_setup) {
    hkbSyncVariableSetup syncVariableSetup;
    syncVariableSetup.setRootBehavior(*arContext.getRootBehavior());
    syncVariableSetup.setCharacterSetup(*arContext.m_character->m_setup);
    syncVariableSetup.setCurrentBehavior(*arContext.m_behavior);
    const hkBool bHasBindings = (m_pOnActivateModifier->copyVariablesToMembers(syncVariableSetup, *arContext.getRootBehavior(), false) != 0);
    m_pOnActivateModifier->activate(arContext);
    m_pOnActivateModifier->createAndAccessNodeInfo().setHasActivateBeenCalled();
    hkbModifierUtils::update(arContext, *m_pOnActivateModifier, 0.0f, syncVariableSetup);
    m_pOnActivateModifier->deactivate(arContext);
    if (bHasBindings)
      m_pOnActivateModifier->copyVariablesToMembers(syncVariableSetup, *arContext.getRootBehavior(), true);
  }
}
}   // namespace f4m_141f6f3a0

// @f4 0x141f6f560
namespace f4m_141f6f560 {
class hkbBehaviorGraph;
class hkbCharacterSetup;
class hkbNode;

class hkbCharacter {
public:
  char m_state[0x78];
  hkbCharacterSetup *m_setup;
  hkbBehaviorGraph *m_behaviorGraph;
  hkbBehaviorGraph *getBehavior() const throw() { return m_behaviorGraph; }
};

class hkbContext {
public:
  hkbBehaviorGraph *getRootBehavior() const throw() { return m_rootBehavior != 0 ? m_rootBehavior : m_character->getBehavior(); }
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  mutable hkbBehaviorGraph *m_behavior;
};

struct hkbSyncVariableSetup {
  void setRootBehavior(hkbBehaviorGraph &rootBehavior) throw();
  void setCharacterSetup(const hkbCharacterSetup &characterSetup) throw();
  void setCurrentBehavior(hkbBehaviorGraph &currentBehavior) throw();
  char m_data[0x50];
};

struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};

struct hkbNodeInfo {
  __forceinline void *__cdecl operator new(hk_size_t nbytes) throw() {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
  }
  hkbNodeInfo(hkbNode *nodeClone) throw() {
    m_nodeTemplate = 0;
    m_nodeClone = nodeClone;
    m_behavior = 0;
    m_rootwardmostParentClone = 0;
    m_parentClone = 0;
    m_index = -1;
    m_numParents = 0;
    m_countParents = 0;
    m_flags = FLAG_NONE;
  }
  hkbNode *m_nodeTemplate;
  hkbNode *m_nodeClone;
  hkbBehaviorGraph *m_behavior;
  hkbNode *m_rootwardmostParentClone;
  hkbNode *m_parentClone;
  hkArray<hkbNodeChildInfo> m_activeChildren;
  hkInt16 m_index;
  hkUint8 m_numParents;
  hkUint8 m_countParents;
  enum Flags { FLAG_NONE = 0, FLAG_HAS_ACTIVATE_BEEN_CALLED = 1 << 4 };
  hkFlags<Flags, hkInt8> m_flags;
  void setHasActivateBeenCalled() throw() { m_flags.orWith(FLAG_HAS_ACTIVATE_BEEN_CALLED); }
};

class hkbBindable : public hkReferencedObject {
public:
  virtual void collectBindables(void *);
  virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup &syncVariableSetup, hkbBehaviorGraph &rootBehavior, bool reverse);
  virtual void copyVariableToEnable(hkbSyncVariableSetup &, hkbBehaviorGraph &);
  void *m_variableBindingSet;
  hkArray<hkbBindable *> m_cachedBindables;
  hkBool m_areBindablesCached, m_hasEnableChanged;
};

class hkbNode : public hkbBindable {
public:
  virtual void activate(const hkbContext &context);
  virtual void update(const hkbContext &context, hkReal timestep);
  virtual void handleEvent(const hkbContext &);
  virtual void deactivate(const hkbContext &context);
  __forceinline hkbNodeInfo &createAndAccessNodeInfo() throw() {
    if (m_nodeInfo == 0)
      m_nodeInfo = new hkbNodeInfo(this);
    return *m_nodeInfo;
  }
  hkUint64 m_userData;
  hkStringPtr m_name;
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
  hkbNodeInfo *m_nodeInfo;
};

class hkbModifier : public hkbNode {
public:
  hkBool m_enable;
  hkBool m_padModifier[3];
};

class hkbModifierUtils {
public:
  static void update(const hkbContext &context, hkbModifier &modifier, float timestep, hkbSyncVariableSetup &syncVariableSetup) throw();
};

class BSModifyOnceModifier : public hkbModifier {
public:
  virtual void deactivate(const hkbContext &arContext);
  char m_pad[0x60 - 0x58];
  hkbModifier *m_pOnActivateModifier;
  void *m_gap;
  hkbModifier *m_pOnDeactivateModifier;
};

// src: PC_PDB_2019 0x141f6f560
void BSModifyOnceModifier::deactivate(const hkbContext &arContext) {
  if (m_pOnDeactivateModifier && arContext.getRootBehavior() && arContext.m_behavior && arContext.m_character->m_setup) {
    hkbSyncVariableSetup syncVariableSetup;
    syncVariableSetup.setRootBehavior(*arContext.getRootBehavior());
    syncVariableSetup.setCharacterSetup(*arContext.m_character->m_setup);
    syncVariableSetup.setCurrentBehavior(*arContext.m_behavior);
    const hkBool bHasBindings = (m_pOnDeactivateModifier->copyVariablesToMembers(syncVariableSetup, *arContext.getRootBehavior(), false) != 0);
    m_pOnDeactivateModifier->activate(arContext);
    m_pOnDeactivateModifier->createAndAccessNodeInfo().setHasActivateBeenCalled();
    hkbModifierUtils::update(arContext, *m_pOnDeactivateModifier, 0.0f, syncVariableSetup);
    m_pOnDeactivateModifier->deactivate(arContext);
    if (bHasBindings)
      m_pOnDeactivateModifier->copyVariablesToMembers(syncVariableSetup, *arContext.getRootBehavior(), true);
  }
}
}   // namespace f4m_141f6f560

// @f4 0x141f6f710
namespace f4m_141f6f710 {
class BSModifyOnceModifier;

struct Child_141f6f710 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Run(void* context);
};

// src: RTTI (slot 14 of BSModifyOnceModifier's vtable); the function's name is not known. Passes the call on to both
// child modifiers (+0x60 and +0x70) that are set.
void FUN_141f6f710(BSModifyOnceModifier* object, void* context)
{
    char* bytes = reinterpret_cast<char*>(object);
    Child_141f6f710* first = *reinterpret_cast<Child_141f6f710**>(bytes + 0x60);
    if (first) {
        first->Run(context);
    }
    Child_141f6f710* second = *reinterpret_cast<Child_141f6f710**>(bytes + 0x70);
    if (second) {
        second->Run(context);
    }
}
}   // namespace f4m_141f6f710

// @f4 0x141f6f760
namespace f4m_141f6f760 {
class DispatchInterface141f6f760_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_141f6f9c0(uint64_t, uint64_t, uint64_t);

extern uint32_t DAT_145b02960;

uint64_t FUN_141f6f760(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = DAT_145b02960;
    const uint64_t callResult1 = reinterpret_cast<uintptr_t>(TlsGetValue(static_cast<DWORD>(value1)));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x58);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141f6f760_28*>(value3)->Invoke(0x80);
    if (!(callResult2 == 0)) {
        return FUN_141f6f9c0(callResult2, arg1, arg2);
    }
    return callResult2;
}
}   // namespace f4m_141f6f760

// @f4 0x141f6f7c0
namespace f4m_141f6f7c0 {
extern "C" void FUN_1414b01e0(void* self, const char* message);
extern "C" const char DAT_142ea5b70[];

struct FUN_141f6f7c0_Struct {
    uint8_t unk00[0x60];
    void* activateModifier;
    uint8_t unk68[0x8];
    void* deactivateModifier;
};

extern "C" bool FUN_141f6f7c0(FUN_141f6f7c0_Struct* self, void* unused, void* logTarget)
{
    if (self->activateModifier == nullptr && self->deactivateModifier == nullptr) {
        FUN_1414b01e0(logTarget, DAT_142ea5b70);
    }
    if (self->activateModifier == nullptr && self->deactivateModifier == nullptr) {
        return false;
    }
    return true;
}
}   // namespace f4m_141f6f7c0

// @f4 0x141f6f810
namespace f4m_141f6f810 {
class BSModifyOnceModifier;

// src: RTTI (slot 11 of BSModifyOnceModifier's vtable); the function's name is not known. Returns 2 unless the
// modifier's state (+0x42) is 2 or bit 0 of the flags is set; then 0.
int FUN_141f6f810(BSModifyOnceModifier* object, uint8_t flags)
{
    if (reinterpret_cast<const char*>(object)[0x42] == 2 || (flags & 1)) {
        return 0;
    }
    return 2;
}
}   // namespace f4m_141f6f810

// @f4 0x141f6f830
namespace f4m_141f6f830 {
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo()
      : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false),
        m_stopped(false) {}
};
class hkbNode : public hkReferencedObject {
public:
  struct ChildrenInfo {
    hkArray<hkbNodeChildInfo> &m_childInfos;
  };
  char m_nodePad[0x32];
  char m_enable;
  char m_modPad[0x1d];
};
class hkbModifier : public hkbNode {};
class BSModifyOnceModifier : public hkbModifier {
public:
  hkbModifier *m_pOnActivateModifier;
  void *m_gap;
  hkbModifier *m_pOnDeactivateModifier;
  virtual void getChildren(int flags, ChildrenInfo &childrenInfo);
};

// src: PC_PDB_2019 0x141f6f830
void BSModifyOnceModifier::getChildren(int flags, ChildrenInfo &childrenInfo) {
  if (m_enable == 2 || (flags & 1)) {
    childrenInfo.m_childInfos.setSize(0);
    return;
  }
  if (m_pOnActivateModifier)
    childrenInfo.m_childInfos.expandOne().m_node = m_pOnActivateModifier;
  if (m_pOnDeactivateModifier)
    childrenInfo.m_childInfos.expandOne().m_node = m_pOnDeactivateModifier;
}
}   // namespace f4m_141f6f830

// @f4 0x141f6f9c0
namespace f4m_141f6f9c0 {
struct Object;
struct Arg1;
class Type2_60;
class Type3_70;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	char pad38[0x18];
	unsigned char u50;
	char pad51[0xf];
	unsigned __int64 u60;
	char pad68[0x8];
	unsigned __int64 u70;
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0xf];
	Type2_60* p60;
	char pad68[0x8];
	Type3_70* p70;
};

class Type2_60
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
	virtual unsigned __int64 V15(unsigned __int64);
};

class Type3_70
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
	virtual unsigned __int64 V15(unsigned __int64);
};

extern void* DAT_142def588[];
extern void* DAT_142ea5a98[];
void FUN_1418bb5a0();

Object* FUN_141f6f9c0(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	FUN_1418bb5a0();
	apThis->pVtable = DAT_142def588;
	apThis->u50 = (unsigned char)apArg1->u50;
	apThis->pVtable = DAT_142ea5a98;
	Type2_60* v0 = apArg1->p60;
	unsigned __int64 v1;
	if (v0)
	{
	unsigned __int64 r1 = v0->V15(auiArg2);
	v1 = r1;
	}
	else
	{
	v1 = 0;
	}
	apThis->u60 = v1;
	Type3_70* v2 = apArg1->p70;
	unsigned __int64 v3;
	v3 = 0;
	if (v2)
	{
	unsigned __int64 r2 = v2->V15(auiArg2);
	v3 = r2;
	}
	apThis->u30 = apThis->u30 | 3;
	apThis->u70 = v3;
	return apThis;
}
}   // namespace f4m_141f6f9c0

// @f4 0x141f6fa50
namespace f4m_141f6fa50 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141f6fa50(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f6fa50

// @f4 0x141f6fa80
namespace f4m_141f6fa80 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141f6fa80(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f6fa80

// @f4 0x141f6faf0
namespace f4m_141f6faf0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct HavokAllocator
{
    virtual void* BlockAlloc(int size);
    virtual void* BufferAlloc(int& size);
    virtual void BlockFree(void* memory, int size);
};

struct MemoryRouter
{
    HavokAllocator* stack;
    HavokAllocator* temp;
    HavokAllocator* debug;
    HavokAllocator* solver;
    void* frameState[7];
    HavokAllocator* heap;
};

struct HavokObject
{
    void* dispatch;
    uint16_t referenceCount;
    uint16_t allocationSize;
    HavokObject* FUN_141f6faf0(uint32_t flags);
};

extern unsigned long DAT_145b02960;
void FUN_141f6f340(HavokObject* object);

HavokObject* HavokObject::FUN_141f6faf0(uint32_t flags)
{
    FUN_141f6f340(this);
    if (flags & 1)
    {
        const uint16_t allocation = allocationSize;
        int size = 0x80;
        if (allocation != 0xffff)
        {
            size = allocation;
        }
        MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->heap->BlockFree(this, size);
    }
    return this;
}
}   // namespace f4m_141f6faf0

// @f4 0x141f6fb90
namespace f4m_141f6fb90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};
class hkReferencedObject : public hkBaseObject {
public:
    hkReferencedObject(const hkReferencedObject&) { m_sizeAndRef = 0xffff0001; }
    static void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
    static void operator delete(void* p, size_t nbytes);
    union {
        uint32_t m_sizeAndRef;
        struct { int16_t m_referenceCount; uint16_t m_memSizeAndFlags; };
    };
};
class hkpConstraintMotor : public hkReferencedObject {
public:
    virtual ~hkpConstraintMotor() {}
    virtual hkpConstraintMotor* clone() const;
    signed char m_type;   // 10
};
class hkpLimitedForceConstraintMotor : public hkpConstraintMotor {
public:
    virtual ~hkpLimitedForceConstraintMotor() {}
    float m_minForce;   // 18
    float m_maxForce;   // 1c
};
class hkpCallbackConstraintMotor : public hkpLimitedForceConstraintMotor {
public:
    virtual ~hkpCallbackConstraintMotor() {}
    virtual hkpConstraintMotor* clone() const;
    void (*m_callbackFunc)();   // 20
    uint32_t m_callbackType;    // 28
    uint64_t m_userData0;       // 30
    uint64_t m_userData1;       // 38
    uint64_t m_userData2;       // 40
};

// src: PC_PDB_2019 0x141f6fb90
hkpConstraintMotor* hkpCallbackConstraintMotor::clone() const {
    hkpCallbackConstraintMotor* m = new hkpCallbackConstraintMotor(*this);
    return m;
}
}   // namespace f4m_141f6fb90

// @f4 0x141f6fcb0
namespace f4m_141f6fcb0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141f6fcb0(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f6fcb0

// @f4 0x141f6fd90
namespace f4m_141f6fd90 {
// src: RTTI (BSOffsetAnimationGenerator : hkbGenerator : hkbNode) and Havok's class shape. Constructor: the
// generator part for node type 0x12, the offset-animation data part (stored before the final vtable, so it is a
// base), two empty arrays, an empty frame range, flag word 1, and the node flags at +0x30 cleared.

class hkbNode;
void FUN_1418bb520(hkbNode* node, int nodeType) throw();   // hkbNode(hkbNodeType)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(int nodeType) { FUN_1418bb520(this, nodeType); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x50 - 0x38];
};

struct Member141872490
{
    Member141872490() { FUN_141872490(); }
    void FUN_141872490() throw();

    char unk00[0x28];
};

// src: Havok (hkbGenerator)
class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(int nodeType) : hkbNode(nodeType), unk78(0) { flags |= 1; }
    virtual ~hkbGenerator();

    Member141872490 unk50;          // 50
    void* unk78;                    // 78
};

// The offset data part of the generator: the animation generator, the offset clip and the playback rate.
struct OffsetData141f6fd90
{
    OffsetData141f6fd90() : animationGenerator(0), offsetClip(0), unkA8(0), rate(1.0f) {}

    char unk80[0x90 - 0x80];
    void* animationGenerator;   // 90
    char unk98[0xa0 - 0x98];
    void* offsetClip;           // a0
    void* unkA8;                // a8
    float rate;                 // b0
};

// src: Havok (hkArray<T>)
template <class T>
struct hkArray141f6fd90
{
    hkArray141f6fd90() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct State141f6fd90
{
    State141f6fd90() : active(true), unkE1(false) {}

    bool active;                         // 00
    bool unkE1;                          // 01
};

// src: RTTI (BSOffsetAnimationGenerator)
class BSOffsetAnimationGenerator : public hkbGenerator, public OffsetData141f6fd90
{
public:
    BSOffsetAnimationGenerator();
    virtual ~BSOffsetAnimationGenerator();

    hkArray141f6fd90<float> offsets;     // b8
    hkArray141f6fd90<float> times;       // c8
    int32_t currentFrame;                // d8
    int32_t lastFrame;                   // dc
    State141f6fd90 state;                // e0
};

BSOffsetAnimationGenerator::BSOffsetAnimationGenerator()
    : hkbGenerator(0x12), currentFrame(0), lastFrame(-1)
{
    flags = 0;
}
}   // namespace f4m_141f6fd90

// @f4 0x141f6fe40
namespace f4m_141f6fe40 {
extern const void* DAT_142dc2218[];
extern const void* DAT_142ea5d08[];

struct hkFinishLoadedObjectFlag
{
    int finishing;
};

struct OffsetAnimationGenerator;
void FUN_1418bb890(OffsetAnimationGenerator* generator, hkFinishLoadedObjectFlag flag);
void FUN_141872490(void* object);

struct GeneratorArray
{
    void* data;
    int32_t size;
    uint32_t capacityAndFlags;

    void Init()
    {
        data = 0;
        size = 0;
        capacityAndFlags = 0x80000000;
    }
};

struct OffsetAnimationGenerator
{
    const void* const* vtable;
    uint8_t unk08[0x28];
    void* unk30;
    uint8_t unk38[0xb];
    uint8_t unk43;
    uint8_t unk44[0xc];
    void* unk50;
    uint8_t unk58[0x60];
    GeneratorArray unkB8;
    GeneratorArray unkC8;
    uint32_t unkD8;
    uint32_t unkDC;
    bool unkE0;
    bool unkE1;

    OffsetAnimationGenerator* FUN_141f6fe40(hkFinishLoadedObjectFlag flag);
};

OffsetAnimationGenerator* OffsetAnimationGenerator::FUN_141f6fe40(hkFinishLoadedObjectFlag flag)
{
    FUN_1418bb890(this, flag);
    vtable = DAT_142dc2218;
    FUN_141872490(&unk50);
    vtable = DAT_142ea5d08;
    unkB8.Init();
    unkC8.Init();
    unkD8 = 0;
    unkDC = 0xffffffff;
    unkE0 = true;
    unkE1 = false;
    void** slot = &unk30;
    *slot = 0;
    if (flag.finishing)
        unk43 = 0x12;
    return this;
}
}   // namespace f4m_141f6fe40

// @f4 0x141f6fee0
namespace f4m_141f6fee0 {
void FUN_141f70320();

void FUN_141f6fee0(void)
{
    FUN_141f70320();
    return;
}
}   // namespace f4m_141f6fee0

// @f4 0x141f6fef0
namespace f4m_141f6fef0 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFieldsD0AndC0AndE1(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 208) = 0;
    *reinterpret_cast<uint32_t*>(fields + 192) = 0;
    fields[225] = 0;
}
}   // namespace f4m_141f6fef0

// @f4 0x141f6ff10
namespace f4m_141f6ff10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f70a80(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f6ff10(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0xf0);
    return mem ? FUN_141f70a80(mem, arg) : 0;
}
}   // namespace f4m_141f6ff10

// @f4 0x141f6ff60
namespace f4m_141f6ff60 {
void FUN_141f70b60();

void FUN_141f6ff60(void)
{
    FUN_141f70b60();
    return;
}
}   // namespace f4m_141f6ff60

// @f4 0x141f6ff70
namespace f4m_141f6ff70 {
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo()
      : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false),
        m_stopped(false) {}
};
struct ChildrenInfo {
  hkArray<hkbNodeChildInfo> &m_childInfos;
};
class BSOffsetAnimationGenerator {
public:
  char m_pad0[0x90];
  hkbNode *m_generator;
  char m_pad1[0xa0 - 0x98];
  hkbNode *m_offsetGenerator;
};
extern int FUN_141f70b60(BSOffsetAnimationGenerator &arOffsetGen, int aFlags);
// src: PC_PDB_2019 0x141f6ff70
void FUN_141f6ff70(BSOffsetAnimationGenerator *self, int flags, ChildrenInfo &childrenInfo) {
  int numChildren = FUN_141f70b60(*self, flags);
  childrenInfo.m_childInfos.setSize(numChildren);
  childrenInfo.m_childInfos[0].m_node = self->m_generator;
  childrenInfo.m_childInfos[0].m_syncToParent = true;
  if (numChildren > 1) {
    childrenInfo.m_childInfos[1].m_node = self->m_offsetGenerator;
    childrenInfo.m_childInfos[1].m_syncToParent = false;
  }
}
}   // namespace f4m_141f6ff70
