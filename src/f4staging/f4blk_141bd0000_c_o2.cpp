// src/f4staging/f4blk_141bd0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x141bdc130
namespace f4m_141bdc130 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141bdc130_4c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface141bdc130_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint8_t unknown8[40];
    uint64_t field30;
};

void FUN_141bdc130(ObservedLayout1* typed1, uint64_t arg2)
{
    const uint64_t value131 = typed1->field0;
    if (!(value131 == arg2)) {
        if (!(arg2 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg2)->value);
        }
        typed1->field0 = arg2;
        if (!(value131 == 0)) {
            const uint32_t atomicValue381 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
            if (!(atomicValue381 != 0)) {
                const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value131);
                reinterpret_cast<DispatchInterface141bdc130_2f*>(value131)->Invoke();
            }
        }
    }
    const uint64_t value501 = typed1->field30;
    if (!(value501 == 0)) {
        typed1->field30 = 0;
        const uint32_t atomicValue671 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value501)->value));
        if (!(atomicValue671 != 0)) {
            const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value501);
            reinterpret_cast<DispatchInterface141bdc130_4c*>(value501)->Invoke();
        }
    }
}
}   // namespace f4m_141bdc130

// @f4 0x141bdc1c0
namespace f4m_141bdc1c0 {
// src: FNV sparse NiTArray SetAt reference; concrete template identity unknown.
struct Array{void* vptr;void** data;unsigned short capacity,size,occupied,growth;void FUN_141bdc1c0(unsigned,void* const&);};
void Array::FUN_141bdc1c0(unsigned index,void* const& element){if(index>=size){size=(unsigned short)(index+1);if(element)++occupied;}else if(element){if(!data[index])++occupied;}else if(data[index])--occupied;data[index]=element;}
}   // namespace f4m_141bdc1c0

// @f4 0x141bdc230
namespace f4m_141bdc230 {
extern void* DAT_142e1bd68[];

void** FUN_141bdc230(void** apThis)
{
	*reinterpret_cast<unsigned int*>(apThis + 1) = 0;
	*apThis = DAT_142e1bd68;
	return apThis;
}
}   // namespace f4m_141bdc230

// @f4 0x141bdc250
namespace f4m_141bdc250 {
// The destructor of NiCollisionTraversals::IFindIntersections: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace NiCollisionTraversals {
// src: RTTI
class IFindIntersections {
public:
    virtual ~IFindIntersections();
};
}

NiCollisionTraversals::IFindIntersections::~IFindIntersections()
{
}
}   // namespace f4m_141bdc250

// @f4 0x141bdc270
namespace f4m_141bdc270 {
extern "C" void* DAT_145c0a708;
extern "C" uint32_t DAT_145c0a718;
extern "C" void FUN_141bdf210(void* self, void* ptr);

extern "C" void FUN_141bdc270(void* self)
{
    void* r9 = *static_cast<void**>(self);
    if (r9 == nullptr) {
        return;
    }
    uint32_t r10d = DAT_145c0a718;
    uint32_t eax = 0xFFFFFFFF;
    uint32_t edx = 0;
    if (r10d != 0) {
        void** r8 = static_cast<void**>(DAT_145c0a708);
        do {
            if (eax != 0xFFFFFFFF) {
                break;
            }
            if (*r8 == r9) {
                eax = edx;
            }
            ++edx;
            r8 += 1;
        } while (edx < r10d);
        if (eax != 0xFFFFFFFF) {
            return;
        }
    }
    FUN_141bdf210(&DAT_145c0a708, self);
}
}   // namespace f4m_141bdc270

// @f4 0x141bdc2d0
namespace f4m_141bdc2d0 {
struct ReferencePointerArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase elements;
};
extern ReferencePointerArray DAT_145c0a708;
extern void FUN_141bdf6a0(ReferencePointerArray *array, uint32_t first,
                          uint32_t count);

// src: reasoned removal of the first matching pointer from a global array.
void RemoveRegisteredReference(void *const *reference) {
  void *value = *reference;
  if (value) {
    uint32_t count = DAT_145c0a708.elements.size;
    uint32_t found = static_cast<uint32_t>(-1);
    uint32_t index = 0;
    if (count) {
      void **entry = static_cast<void **>(DAT_145c0a708.allocator.data);
      do {
        if (found != static_cast<uint32_t>(-1))
          break;
        if (*entry == value)
          found = index;
        ++index;
        ++entry;
      } while (index < count);
      if (found != static_cast<uint32_t>(-1))
        FUN_141bdf6a0(&DAT_145c0a708, found, 1);
    }
  }
}
}   // namespace f4m_141bdc2d0

// @f4 0x141bdc330
namespace f4m_141bdc330 {
// Does nothing (an empty override or callback).
void FUN_141bdc330()
{
}
}   // namespace f4m_141bdc330

// @f4 0x141bdc340
namespace f4m_141bdc340 {
class NiCollisionObject;
class NiNode;

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void vfn_01();
    virtual void vfn_02();
    virtual void vfn_03();
    virtual NiNode* IsNode();

    uint8_t pad_08[0xF8];
    NiCollisionObject* m_spCollisionObject;
    uint8_t pad_108[0x18];
};

class NiNode : public NiAVObject {
public:
    uint8_t pad_120[0x08];
    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
};

// src: PC_PDB_2019 0x141bdc340
namespace NiCollisionTraversals {
bool CheckForCollisionData(NiAVObject* pkRoot, bool bRecursive) {
    if (pkRoot->m_spCollisionObject) {
        return true;
    }
    if (!bRecursive) {
        return false;
    }
    if (pkRoot->IsNode()) {
        NiNode* pkNode = static_cast<NiNode*>(pkRoot);
        uint32_t uiCount = pkNode->m_usSize;
        for (uint32_t i = 0; i < uiCount; ++i) {
            NiAVObject* pkChild = pkNode->m_pBase[i];
            if (pkChild && CheckForCollisionData(pkChild, bRecursive)) {
                return true;
            }
        }
    }
    return false;
}
}
}   // namespace f4m_141bdc340

// @f4 0x141bdc3f0
namespace f4m_141bdc3f0 {
class NiCollisionObject
{
public:
    char pad[0x18];
    NiPoint3 kWorldVelocity;     // +0x18
    NiPoint3 kPrevWorldVelocity; // +0x24
};

class NiNode;

class NiAVObject
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual NiNode* IsNode();
    char pad08[0xf8];
    NiCollisionObject* m_spCollisionObject; // +0x100
    char pad108[0x18];
};

class NiNode : public NiAVObject
{
public:
    void* m_childrenVtbl;     // +0x120
    NiAVObject** m_pBase;     // +0x128
    unsigned short m_usMaxSize; // +0x130
    unsigned short m_usSize;    // +0x132
    unsigned short GetArrayCount() const { return m_usSize; }
    NiAVObject* GetAt(unsigned int i) const { return m_pBase[i]; }
};

namespace NiCollisionTraversals
{
    void ClearWorldVelocities(NiAVObject* pkRoot, NiPoint3& kValue);
}

void NiCollisionTraversals::ClearWorldVelocities(NiAVObject* pkRoot, NiPoint3& kValue)
{
    NiCollisionObject* pkCollision = pkRoot->m_spCollisionObject;
    if (pkCollision)
    {
        pkCollision->kWorldVelocity = kValue;
        pkCollision->kPrevWorldVelocity = kValue;
    }
    if (pkRoot->IsNode())
    {
        NiNode* pkNode = (NiNode*)pkRoot;
        unsigned int uiCount = pkNode->GetArrayCount();
        for (unsigned int i = 0; i < uiCount; i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild)
                ClearWorldVelocities(pkChild, kValue);
        }
    }
}
}   // namespace f4m_141bdc3f0

// @f4 0x141bdc4a0
namespace f4m_141bdc4a0 {
// src: reasoned name — recursive cleanup of a polymorphic tree node
struct Node;

extern "C" {
    void   FUN_141b0f450(void* a, void* b);
    void*  FUN_141b0efd0(void* a, unsigned int b, unsigned int c, unsigned int d);
    void*  FUN_141be0310(void* a, void* b);
    void   FUN_141be04b0(void* a);
}

extern int           DAT_1438cce00;
extern unsigned char DAT_1438cc980;

struct Node {
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void* vf4() = 0;   // vtable +0x20
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void* vf8() = 0;   // vtable +0x40

    char   pad1[0x100 - 8];
    void*  field_100;
    char   pad2[0x20];
    Node** arr;
    char   pad3[2];
    uint16_t count;
};

void FUN_141bdc4a0(Node* self)
{
    if (!self)
        return;

    Node*  p = self;
    void*  f = p->field_100;
    unsigned int i = 0;

    if (f) {
        FUN_141be04b0(f);
    } else {
        void* v = p->vf8();
        if (v) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* p2 = FUN_141b0efd0(&DAT_1438cc980, 0x78, 0, 0);
            FUN_141be04b0(p2 ? FUN_141be0310(p2, p) : nullptr);
        }
    }

    void* q = p->vf4();
    if (q) {
        if (i < p->count) {
            do {
                Node* e = p->arr[i];
                if (e)
                    FUN_141bdc4a0(e);
                ++i;
            } while (i < p->count);
        }
    }
}
}   // namespace f4m_141bdc4a0

// @f4 0x141bdc580
namespace f4m_141bdc580 {
struct Node_141bdc580;
void FUN_141be04c0(void* p);
void FUN_141bdc580(Node_141bdc580* obj);

struct Node_141bdc580
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Node_141bdc580* AsNode();

    char pad[0x100 - 8];
    void* extra;
    char pad2[0x128 - 0x108];
    Node_141bdc580** children;
    char pad3[0x132 - 0x130];
    uint16_t count;
};

void FUN_141bdc580(Node_141bdc580* obj)
{
    if (!obj)
        return;
    if (obj->extra)
        FUN_141be04c0(obj->extra);
    if (obj->AsNode())
    {
        for (uint32_t i = 0; i < obj->count; ++i)
        {
            Node_141bdc580* c = obj->children[i];
            if (c)
                FUN_141bdc580(c);
        }
    }
}
}   // namespace f4m_141bdc580

// @f4 0x141bdc600
namespace f4m_141bdc600 {
// src: FNV bhkRigidBody traversal; target direct property operation.
struct Property{void FUN_141be04d0();};
struct Scene{virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual Scene* AsNode();void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;Property* property;void* field108;void* field110;void* field118;void* field120;Scene** children;unsigned short capacity,count;};
void FUN_141bdc600(Scene* object){if(!object)return;if(object->property)object->property->FUN_141be04d0();if(object->AsNode()){for(unsigned i=0;i<object->count;++i)if(object->children[i])FUN_141bdc600(object->children[i]);}}
}   // namespace f4m_141bdc600

// @f4 0x141bdc760
namespace f4m_141bdc760 {
struct Property{void FUN_141be0540();};struct Object{virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void* AsNode();void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;Property* property;void* field108;void* field110;void* field118;void* field120;Object** children;unsigned short capacity,count;};void FUN_141bdc760(Object* object){if(!object)return;if(object->property)object->property->FUN_141be0540();if(object->AsNode()){for(unsigned i=0;i<object->count;++i){Object* child=object->children[i];if(child)FUN_141bdc760(child);}}}
}   // namespace f4m_141bdc760

// @f4 0x141bdc7e0
namespace f4m_141bdc7e0 {
// src: FNV bhkRigidBody traversal; target direct property operation.
struct Property{void FUN_141be0550();};
struct Scene{virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual Scene* AsNode();void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;Property* property;void* field108;void* field110;void* field118;void* field120;Scene** children;unsigned short capacity,count;};
void FUN_141bdc7e0(Scene* object){if(!object)return;if(object->property)object->property->FUN_141be0550();if(object->AsNode()){for(unsigned i=0;i<object->count;++i)if(object->children[i])FUN_141bdc7e0(object->children[i]);}}
}   // namespace f4m_141bdc7e0

// @f4 0x141bdc860
namespace f4m_141bdc860 {
struct Params {
    float f;
    uint8_t pad4[0x4];
    uint64_t a;
    uint64_t b;
    uint32_t c;
};

struct Target {
    void* vt;
    uint8_t pad8[0xf8];
    void* helper;
    uint8_t pad108[0x20];
    Target** items;
    uint8_t pad130[0x2];
    uint16_t count;
};

void FUN_141bdc860(Target* obj)
{
    if (!obj)
        return;
    void* hp = obj->helper;
    uint32_t i = 0;
    if (hp) {
        Params p;
        p.f = 0.0f;
        p.a = 0;
        p.b = 0;
        p.c = 0;
        typedef void (*Fn)(void*, Params*);
        (*(Fn*)(*(uint8_t**)hp + 0x148))(hp, &p);
    }
    typedef void* (*Fn2)(void*);
    void* r = (*(Fn2*)(*(uint8_t**)obj + 0x20))(obj);
    if (r) {
        for (; i < obj->count; i++) {
            Target* item = obj->items[i];
            if (item)
                FUN_141bdc860(item);
        }
    }
}
}   // namespace f4m_141bdc860

// @f4 0x141bdcb60
namespace f4m_141bdcb60 {
// src: Gamebryo 2.6 NiCollisionTraversals.cpp:796 TestPropagateCollisions (FO4 variant per disasm)

class NiAVObject;
class NiNode;
class NiCollisionData;

class NiCollisionData
{
public:
	enum PropagationMode
	{
		PROPAGATE_ON_SUCCESS,
		PROPAGATE_ON_FAILURE,
		PROPAGATE_ALWAYS,
		PROPAGATE_NEVER
	};
	enum CollisionMode
	{
		USE_OBB = 0,
		USE_TRI = 1,
		USE_ABV = 2,
		NOTEST = 3
	};

	PropagationMode GetPropagationMode() const { return m_ePropagationMode; }
	CollisionMode GetCollisionMode() const { return m_eCollisionMode; }

	unsigned char unk_0000[0x30];
	PropagationMode m_ePropagationMode;   // 0x30
	CollisionMode m_eCollisionMode;       // 0x34
};

class NiAVObject
{
public:
	virtual ~NiAVObject();
	virtual void unk_v01();
	virtual void unk_v02();
	virtual void unk_v03();
	virtual NiAVObject* GetNode();

	unsigned char unk_0008[0x100 - 0x08];
	NiCollisionData* m_pkCollisionData;   // 0x100
};

inline NiCollisionData* NiGetCollisionData(NiAVObject* pkObj)
{
	return pkObj->m_pkCollisionData;
}

class NiNode : public NiAVObject
{
public:
	unsigned int GetArrayCount() const { return m_uiChildrenCount; }
	NiAVObject* GetAt(unsigned int uiIdx) const { return m_pChildren[uiIdx]; }

	unsigned char unk_0108[0x128 - 0x108];
	NiAVObject** m_pChildren;             // 0x128
	unsigned short unk_0130;
	unsigned short m_uiChildrenCount;     // 0x132
};

namespace NiCollisionGroup
{
	const int CONTINUE_COLLISIONS = 0;
	const int TERMINATE_COLLISIONS = 1;

	class Record
	{
	public:
		bool m_bLocked;                   // 0x00
		enum IntersectCacheMode
		{
			NO_INTERSECT = 0,
			INTERSECT,
			NEED_TEST
		};
		IntersectCacheMode m_eIntersectCache;   // 0x04

		Record(NiAVObject* pkRoot, NiAVObject* pkObject, int iMaxDepth, int iBinSize)
		{
			m_pkRoot = pkRoot;
			m_pkObject = pkObject;
			m_iMaxDepth = iMaxDepth;
			m_iBinSize = iBinSize;
			m_bLocked = false;
			m_eIntersectCache = NEED_TEST;
		}
		NiAVObject* GetRoot() { return m_pkRoot; }
		NiAVObject* GetAVObject() { return m_pkObject; }
		int GetMaxDepth() { return m_iMaxDepth; }
		int GetBinSize() { return m_iBinSize; }

		NiAVObject* m_pkRoot;             // 0x08
		NiAVObject* m_pkObject;           // 0x10
		int m_iMaxDepth;                  // 0x18
		int m_iBinSize;                   // 0x1c
	};
}

namespace NiCollisionTraversals
{
	int TestCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1, bool& bCollisionSuccess);
	int TestCollisionsForRecord0(NiNode* pkNode, float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1, bool& bCollisionSuccess);
	int TestCollisionsForRecord1(NiNode* pkNode, float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1, bool& bCollisionSuccess);
	int TestPropagateCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1, bool& bCollisionSuccess);

	__forceinline bool ShouldPropagationOccur(NiCollisionData::PropagationMode ePropagation, bool bCollisionSuccess)
	{
		switch (ePropagation)
		{
		case NiCollisionData::PROPAGATE_ALWAYS:
			return true;
		case NiCollisionData::PROPAGATE_ON_SUCCESS:
			if (bCollisionSuccess)
				return true;
			break;
		case NiCollisionData::PROPAGATE_ON_FAILURE:
			if (!bCollisionSuccess)
				return true;
			break;
		default:
			break;
		}
		return false;
	}
}

// src: Gamebryo 2.6 NiCollisionTraversals.cpp:796
int NiCollisionTraversals::TestPropagateCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1, bool& bCollisionSuccess)
{
	if (!kRecord0.m_bLocked)
	{
		NiAVObject* pkObj1 = kRecord0.GetAVObject();
		NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);

		if (pkCD1)
		{
			if ((pkCD1->GetPropagationMode() == NiCollisionData::PROPAGATE_ON_SUCCESS && bCollisionSuccess) ||
				(pkCD1->GetPropagationMode() == NiCollisionData::PROPAGATE_ON_FAILURE && !bCollisionSuccess))
			{
				NiNode* pkNode = (NiNode*)pkObj1;
				unsigned int uiTotalCnt = pkNode->GetArrayCount();

				for (unsigned int uiCnt = 0; uiCnt < uiTotalCnt; uiCnt++)
				{
					NiAVObject* pkChild = pkNode->GetAt(uiCnt);
					if (pkChild == 0)
						continue;

					NiCollisionGroup::Record kNewRecord0(kRecord0.GetRoot(), pkChild, kRecord0.GetMaxDepth(), kRecord0.GetBinSize());
					if (TestCollisions(fDeltaTime, kNewRecord0, kRecord1, bCollisionSuccess) == NiCollisionGroup::TERMINATE_COLLISIONS)
					{
						return NiCollisionGroup::TERMINATE_COLLISIONS;
					}
				}
				return NiCollisionGroup::CONTINUE_COLLISIONS;
			}
		}

		kRecord0.m_bLocked = true;
		if (TestPropagateCollisions(fDeltaTime, kRecord0, kRecord1, bCollisionSuccess) == NiCollisionGroup::TERMINATE_COLLISIONS)
		{
			kRecord0.m_bLocked = false;
			return NiCollisionGroup::TERMINATE_COLLISIONS;
		}
		kRecord0.m_bLocked = false;
	}

	if (!kRecord0.m_bLocked)
	{
		bool bPropagate;
		NiAVObject* pkObj1 = kRecord0.GetAVObject();
		if (!pkObj1 || !pkObj1->GetNode())
		{
			return NiCollisionGroup::CONTINUE_COLLISIONS;
		}

		NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);
		if (pkCD1)
		{
			NiCollisionData::PropagationMode ePropagation1 = pkCD1->GetPropagationMode();
			if (pkCD1->GetCollisionMode() == NiCollisionData::NOTEST)
			{
				if (ePropagation1 != NiCollisionData::PROPAGATE_ALWAYS)
				{
					return NiCollisionGroup::CONTINUE_COLLISIONS;
				}
				else
				{
					bPropagate = true;
				}
			}
			else
			{
				bPropagate = ShouldPropagationOccur(ePropagation1, bCollisionSuccess);
			}
		}
		else
		{
			bPropagate = true;
		}

		if (bPropagate)
		{
			return TestCollisionsForRecord0((NiNode*)pkObj1, fDeltaTime, kRecord0, kRecord1, bCollisionSuccess);
		}
	}
	else
	{
		bool bPropagate;
		NiAVObject* pkObj2 = kRecord1.GetAVObject();
		NiCollisionData* pkCD2 = NiGetCollisionData(pkObj2);
		if (pkCD2)
		{
			NiCollisionData::PropagationMode ePropagation2 = pkCD2->GetPropagationMode();
			if (pkCD2->GetCollisionMode() == NiCollisionData::NOTEST)
			{
				if (ePropagation2 != NiCollisionData::PROPAGATE_ALWAYS)
				{
					return NiCollisionGroup::CONTINUE_COLLISIONS;
				}
				else
				{
					bPropagate = true;
				}
			}
			else
			{
				bPropagate = ShouldPropagationOccur(ePropagation2, bCollisionSuccess);
			}
		}
		else
		{
			bPropagate = true;
		}

		if (bPropagate)
		{
			return TestCollisionsForRecord1((NiNode*)pkObj2, fDeltaTime, kRecord0, kRecord1, bCollisionSuccess);
		}
	}

	return NiCollisionGroup::CONTINUE_COLLISIONS;
}
}   // namespace f4m_141bdcb60

// @f4 0x141bdcda0
namespace f4m_141bdcda0 {
struct Shape_141bdcda0
{
    char pad00[0x34];
    int type;                   // 0x34
};

struct Body_141bdcda0
{
    char pad00[0x100];
    Shape_141bdcda0* shape;     // 0x100
};

struct Object_141bdcda0
{
    char pad00[0x10];
    Body_141bdcda0* body;       // 0x10
};

void FUN_141bdcb60(float t, Object_141bdcda0* a, Object_141bdcda0* b, bool* out);
int FUN_141bdd0e0(Shape_141bdcda0* shape, Object_141bdcda0* a, Object_141bdcda0* b, bool* out);
void FUN_141bdd930(float t, Object_141bdcda0* a, Object_141bdcda0* b, bool* out);

bool FUN_141bdcda0(float t, Object_141bdcda0* a, Object_141bdcda0* b)
{
    bool result = false;
    Shape_141bdcda0* shapeA = a->body->shape;
    Shape_141bdcda0* shapeB = b->body->shape;
    if (shapeA && shapeB)
    {
        int typeA = shapeA->type;
        int typeB = shapeB->type;
        result = false;
        if (typeA == 3 || typeB == 3)
        {
            result = true;
        }
        else if (FUN_141bdd0e0(shapeB, a, b, &result) == 1)
        {
            return result;
        }
        FUN_141bdcb60(t, a, b, &result);
    }
    else
    {
        FUN_141bdd930(t, a, b, &result);
    }
    return result;
}
}   // namespace f4m_141bdcda0

// @f4 0x141bdce80
namespace f4m_141bdce80 {
struct Object;
struct Entry;
struct Node;
struct Item;
struct Record;
struct Element;

struct Object
{
    uint8_t unknown000[0x10];
    Entry* unknown010;
};

struct Entry
{
    uint8_t unknown000[0x100];
    Record* unknown100;
};

struct Node
{
    uint8_t unknown000[0x10];
    Item* unknown010;
};

struct Item
{
    uint8_t unknown000[0x100];
    Element* unknown100;
};

struct Record
{
    uint8_t unknown000[0x34];
    int unknown034;
};

struct Element
{
    uint8_t unknown000[0x34];
    int unknown034;
};

int FUN_141bdcb60(float, Object*, Node*, uint8_t*);  // NiCollisionTraversals::TestPropagateCollisions (src: PDB 1.10.155)
int FUN_141bdd0e0(float, Object*, Node*, uint8_t*);  // NiCollisionTraversals::TestHandleCollisions (src: PDB 1.10.155)
int FUN_141bdd930(float, Object*, Node*, uint8_t*);  // NiCollisionTraversals::TestCollisionDataAndCollisions (src: PDB 1.10.155)

namespace NiCollisionTraversals {
    int TestCollisions(float, Object*, Node*, uint8_t*);
}

// src: PDB 1.10.155 (function name, parameter names)
int NiCollisionTraversals::TestCollisions(float deltaTime, Object* record0, Node* record1, uint8_t* collision)
{
    int value;
    Record* record;
    Element* element;
    int count;

    record = record0->unknown010->unknown100;
    element = record1->unknown010->unknown100;
    if (record == 0 || element == 0)
    {
        count = FUN_141bdd930(deltaTime, record0, record1, collision);
    }
    else
    {
        count = record->unknown034;
        value = element->unknown034;
        *collision = 0;
        if (count == 3 || value == 3)
        {
            *collision = 1;
        }
        else
        {
            count = FUN_141bdd0e0(deltaTime, record0, record1, collision);
            if (count == 1)
            {
                return 1;
            }
        }
        count = FUN_141bdcb60(deltaTime, record0, record1, collision);
    }
    return count;
}
}   // namespace f4m_141bdce80

// @f4 0x141bdcf20
namespace f4m_141bdcf20 {
// src: PC_PDB_2019 0x141bdcf20 (Gamebryo/CoreLibs/NiCollision/NiCollisionTraversals.cpp)

class NiAVObject;

// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiAVObject> >, reduced)
class NiAVObjectArray
{
public:
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    unsigned int GetSize() const { return m_usSize; }

    void* pVtable;              // 00
    NiAVObject** m_pBase;       // 08
    unsigned short m_usMaxSize; // 10
    unsigned short m_usSize;    // 12
};

// src: PC_PDB_2019 (NiNode, reduced: the child array at +0x120)
class NiNode
{
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_kChildren.GetAt(uiIndex); }

    char m_cAVObject[0x120];        // 000 NiAVObject
    NiAVObjectArray m_kChildren;    // 120
};

// src: PC_PDB_2019 (NiCollisionGroup)
class NiCollisionGroup
{
public:
    enum
    {
        CONTINUE_COLLISIONS = 0,
        TERMINATE_COLLISIONS = 1
    };

    class Record
    {
    public:
        enum IntersectCacheMode
        {
            INTERSECT_CACHE_0,
            INTERSECT_CACHE_1,
            INTERSECT_CACHE_INVALID
        };

        Record(NiAVObject* pkRoot, NiAVObject* pkObject, int iMaxDepth, int iBinSize)
            : m_pkRoot(pkRoot), m_pkObject(pkObject), m_iMaxDepth(iMaxDepth), m_iBinSize(iBinSize)
        {
            m_bLocked = false;
            m_eIntersectCache = INTERSECT_CACHE_INVALID;
        }

        NiAVObject* GetRoot() const { return m_pkRoot; }
        int GetMaxDepth() const { return m_iMaxDepth; }
        int GetBinSize() const { return m_iBinSize; }

        bool m_bLocked;                         // 00
        IntersectCacheMode m_eIntersectCache;   // 04
        NiAVObject* m_pkRoot;                   // 08
        NiAVObject* m_pkObject;                 // 10
        int m_iMaxDepth;                        // 18
        int m_iBinSize;                         // 1C
    };
};

namespace NiCollisionTraversals
{
    int TestCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1, bool& bCollisionSuccess);

    int TestCollisionsForRecord0(NiNode* pkNode, float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1, bool& bCollisionSuccess);
}

int NiCollisionTraversals::TestCollisionsForRecord0(NiNode* pkNode, float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1, bool& bCollisionSuccess)
{
    const unsigned int uiSize = pkNode->GetArrayCount();
    for (unsigned int i = 0; i < uiSize; i++)
    {
        NiAVObject* pkChild = pkNode->GetAt(i);
        if (pkChild)
        {
            NiCollisionGroup::Record kNewRecord0(kRecord0.GetRoot(), pkChild, kRecord0.GetMaxDepth(), kRecord0.GetBinSize());
            if (TestCollisions(fDeltaTime, kNewRecord0, kRecord1, bCollisionSuccess) == NiCollisionGroup::TERMINATE_COLLISIONS)
                return NiCollisionGroup::TERMINATE_COLLISIONS;
        }
    }
    return NiCollisionGroup::CONTINUE_COLLISIONS;
}
}   // namespace f4m_141bdcf20
