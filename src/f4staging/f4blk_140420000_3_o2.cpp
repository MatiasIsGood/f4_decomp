// src/f4staging/f4blk_140420000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"

// @f4 0x1404230b0
namespace f4m_1404230b0 {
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

int FUN_140418490(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_1404230b0(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_140418490(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_1404230b0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1404230b0

// @f4 0x140423180
namespace f4m_140423180 {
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

int FUN_140416090(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_140423180(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_140416090(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_140423180(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140423180

// @f4 0x140423250
namespace f4m_140423250 {
struct Node_140423250;
struct Leaf_140423250;

class Object_140423250 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_140423250* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual Leaf_140423250* unka0();
};

struct Leaf_140423250 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168(int arg);
};

struct Node_140423250 {
    uint8_t unk00[0x128];
    Object_140423250** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

extern void* DAT_146721b70;

void FUN_14280f280(void* manager, Leaf_140423250* leaf, bool flag);

int FUN_140423250(Object_140423250* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_140423250* leaf = object->unka0()) {
            leaf->unk168(0);
            FUN_14280f280(DAT_146721b70, leaf, true);
        }
        if (Node_140423250* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140423250* child = node->children[i];
                result = FUN_140423250(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140423250

// @f4 0x140423330
namespace f4m_140423330 {
struct Node_140423330;

class Object_140423330 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_140423330* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168(int arg);
};

struct Node_140423330 {
    uint8_t field00[0x128];
    Object_140423330** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

int FUN_140423330(Object_140423330* object, void* visitor)
{
    int result = 0;
    if (object) {
        object->unk168(0);
        Node_140423330* node = object->unk20();
        if (node) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140423330* child = node->children[i];
                result = FUN_140423330(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140423330

// @f4 0x1404233e0
namespace f4m_1404233e0 {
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

int FUN_140416140(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_1404233e0(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_140416140(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_1404233e0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1404233e0

// @f4 0x1404234b0
namespace f4m_1404234b0 {
struct Child_1404234b0;

struct Node_1404234b0
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual Node_1404234b0* GetOwner();   // slot 4 (+0x20)
	virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
	virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
	virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
	virtual void* GetKey();               // slot 20 (+0xa0)
	char pad[0x128 - 8];
	Node_1404234b0** children;            // +0x128
	char pad2[0x132 - 0x130];
	uint16_t childCount;                  // +0x132
};

extern void* DAT_146721b70;
void FUN_14280fd90(void* a, void* b);

int FUN_1404234b0(Node_1404234b0* node, void* arg)
{
	int result = 0;
	if (node) {
		void* key = node->GetKey();
		if (key)
			FUN_14280fd90(DAT_146721b70, key);
		Node_1404234b0* owner = node->GetOwner();
		if (owner) {
			uint32_t n = owner->childCount;
			uint32_t i = 0;
			if (n != 0) {
				uint64_t offset = i;
				do {
					if (result == 1)
						break;
					Node_1404234b0* child = *(Node_1404234b0**)(offset + (char*)owner->children);
					result = FUN_1404234b0(child, arg);
					++i;
					offset += 8;
				} while (i < n);
			}
		}
	}
	return result;
}
}   // namespace f4m_1404234b0

// @f4 0x140423580
namespace f4m_140423580 {
class NiNode;
class NiRTTI;
class bhkNPCollisionObject;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;   // slot 2 (+0x10)
    // overloaded virtuals: Visual C++ lays them out in reverse order, so this gives const at +0x18, non-const at +0x20
    virtual NiNode* IsNode();                // slot 4 (+0x20)
    virtual const NiNode* IsNode() const;    // slot 3 (+0x18)
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;   // 0x10
    char pad18[0x28 - 0x18];
};

class NiAVObject : public NiObjectNET
{
public:
    char pad28[0x120 - 0x28];
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;                // 0x08
    unsigned short m_usMaxSize;   // 0x10
    unsigned short m_usSize;      // 0x12
    unsigned short m_usESize;     // 0x14
    unsigned short m_usGrowBy;    // 0x16
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);   // src: PC_PDB_2019 0x141d7f370
};

extern BSFixedString DAT_1458d5010;

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1,
        BSVISIT_SKIP_CHILDREN = 2
    };
}

// Stand-ins for the two lambdas of TESObjectREFR.cpp: the inner one (0x140415510) takes each collision object,
// the outer one finds the named node and passes the collision objects on.
struct CollisionLambda
{
    void FUN_140415510(bhkNPCollisionObject* apCollision) const;
};

struct FindNodeLambda
{
    NiAVObject*& rpFound;
    const CollisionLambda& rCollisionFunctor;

    BSVisit::BSVisitControl operator()(NiAVObject* apAVObject) const
    {
        BSVisit::BSVisitControl eResult = BSVisit::BSVISIT_CONTINUE;
        if (apAVObject->m_kName.pData == DAT_1458d5010.pData)
        {
            rpFound = apAVObject;
            eResult = BSVisit::BSVISIT_SKIP_CHILDREN;
        }
        else
        {
            bhkNPCollisionObject* pCollision = bhkNPCollisionObject::GetbhkNPCollisionObject(apAVObject);
            if (pCollision)
                rCollisionFunctor.FUN_140415510(pCollision);
        }
        return eResult;
    }
};

namespace BSVisit
{
    // src: PC_PDB_2019 0x140423580
    BSVisitControl TraverseScenegraphAVObjects(NiAVObject* apAVObject, const FindNodeLambda& visitor)
    {
        BSVisitControl eResult = BSVISIT_CONTINUE;
        if (apAVObject)
        {
            eResult = visitor(apAVObject);
            if (eResult == BSVISIT_SKIP_CHILDREN)
            {
                eResult = BSVISIT_CONTINUE;
            }
            else
            {
                NiNode* pNode = apAVObject->IsNode();
                if (pNode)
                {
                    const unsigned int uiCount = pNode->m_kChildren.GetSize();
                    for (unsigned int i = 0; i < uiCount && eResult != BSVISIT_STOP; ++i)
                        eResult = TraverseScenegraphAVObjects(pNode->m_kChildren.GetAt(i), visitor);
                }
            }
        }
        return eResult;
    }
}
}   // namespace f4m_140423580

// @f4 0x140423650
namespace f4m_140423650 {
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
    virtual void* v20();

    int FUN_140423650(void*** arg);
};

int Object::FUN_140423650(void*** arg)
{
    uint32_t i = 0;
    int result = 0;
    if (this) {
        **arg = this->v20();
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
                        result = child->FUN_140423650(arg);
                        ++i;
                    } while (i < count);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140423650

// @f4 0x140423710
namespace f4m_140423710 {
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

int FUN_140416710(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_140423710(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_140416710(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_140423710(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140423710

// @f4 0x1404237e0
namespace f4m_1404237e0 {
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

int FUN_140415a30(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_1404237e0(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_140415a30(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_1404237e0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1404237e0

// @f4 0x1404238b0
namespace f4m_1404238b0 {
struct FlagHolder {
    char pad00[0x18];
    uint16_t flags;
};

struct EntryNode {
    char pad00[0x128];
    EntryNode **children;
    char pad130[2];
    uint16_t childCount;
};

struct EntryVtbl {
    char pad00[0x20];
    EntryNode *(__fastcall *getNode)(void *self);
};

struct EntryObj {
    EntryVtbl *vptr;
};

extern FlagHolder *FUN_141d7f370(void *self);
extern void FUN_141d81840(FlagHolder *holder);
extern void *FUN_141b97a10(void *self, const char *name);
extern void FUN_141da6c30(void *target, int value);
extern char DAT_146544208;

int FUN_1404238b0(void *self, void *context);

int FUN_1404238b0(void *self, void *context)
{
    int result = 0;

    if (self) {
        FlagHolder *holder = FUN_141d7f370(self);
        if (holder) {
            FUN_141d81840(holder);
            holder->flags |= 0x80;
        }

        void *found = FUN_141b97a10(self, &DAT_146544208);
        if (found)
            FUN_141da6c30(found, 0);

        EntryNode *node = ((EntryObj *)self)->vptr->getNode(self);
        if (node) {
            unsigned int count = node->childCount;
            unsigned int i = 0;
            while (i < count && result != 1) {
                EntryNode *child = node->children[i];
                result = FUN_1404238b0(child, context);
                ++i;
            }
        }
    }

    return result;
}
}   // namespace f4m_1404238b0

// @f4 0x140423990
namespace f4m_140423990 {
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
    virtual void* v20();

    int FUN_140423990(void*** arg);
};

int Object::FUN_140423990(void*** arg)
{
    uint32_t i = 0;
    int result = 0;
    if (this) {
        **arg = this->v20();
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
                        result = child->FUN_140423990(arg);
                        ++i;
                    } while (i < count);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140423990

// @f4 0x140423a50
namespace f4m_140423a50 {
class NiNode;

// src: RTTI (NiAVObject); only the virtual function used here is named.
class NiAVObject
{
public:
    virtual void    Unk00();
    virtual void    Unk01();
    virtual void    Unk02();
    virtual void    Unk03();
    virtual NiNode* IsNode();
};

// src: modding community (NiTObjectArray)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    T GetAt(uint32_t index) const { return data[index]; }

    T*       data;     // 0x08
    uint16_t capacity; // 0x10
    uint16_t count;    // 0x12
    uint16_t used;
    uint16_t growBy;
};

// src: RTTI (NiNode); layout src: modding community.
class NiNode : public NiAVObject
{
public:
    uint8_t                     unk008[0x118];
    NiTObjectArray<NiAVObject*> children; // 0x120
};

struct SceneVisitor;

uint32_t FUN_140428100(SceneVisitor* visitor, NiAVObject* object);

// Visits the object and then its children, depth first. The visitor returns 2 to skip an object's subtree and
// 1 to stop the whole traversal.
uint32_t FUN_140423a50(NiAVObject* object, SceneVisitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        result = FUN_140428100(visitor, object);
        if (result == 2)
        {
            result = 0;
        }
        else
        {
            NiNode* node = object->IsNode();
            if (node)
            {
                uint32_t count = node->children.count;
                for (uint32_t index = 0; index < count; ++index)
                {
                    if (result == 1)
                        break;
                    result = FUN_140423a50(node->children.GetAt(index), visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140423a50

// @f4 0x140423b20
namespace f4m_140423b20 {
extern char DAT_146721908;

enum BSVisitControl_140423b20
{
    kContinue_140423b20 = 0,
    kStop_140423b20 = 1
};

struct Property_140423b20
{
    virtual void unk00();
    virtual void unk08();
    virtual const void* unk10();

    char field08[0xda];
    unsigned short unkE2;
};

struct Geometry_140423b20
{
    char unk000[0x138];
    Property_140423b20* mpProperty;
};

struct Node_140423b20;

struct SceneObject_140423b20
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_140423b20* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Geometry_140423b20* unk40();
};

struct ChildPointer_140423b20
{
    operator SceneObject_140423b20*() const { return mpObject; }

    SceneObject_140423b20* mpObject;
};

struct ChildArray_140423b20
{
    const ChildPointer_140423b20& operator[](unsigned int auiIndex) const { return mpBase[auiIndex]; }

    ChildPointer_140423b20* mpBase;
    unsigned short musCapacity;
    unsigned short musSize;
};

struct Node_140423b20
{
    char unk000[0x128];
    ChildArray_140423b20 mChildren;
};

struct Visitor_140423b20
{
    BSVisitControl_140423b20 operator()(Geometry_140423b20* apGeometry) const
    {
        if (apGeometry->mpProperty && apGeometry->mpProperty->unk10() == &DAT_146721908)
        {
            apGeometry->mpProperty->unkE2 = 1;
        }
        return kContinue_140423b20;
    }
};

// src: PC_PDB_2019 0x140423b20
BSVisitControl_140423b20 FUN_140423b20(SceneObject_140423b20* apAVObject, const Visitor_140423b20& arVisitor)
{
    BSVisitControl_140423b20 result = kContinue_140423b20;
    if (apAVObject)
    {
        Geometry_140423b20* geometry = apAVObject->unk40();
        if (geometry)
        {
            result = arVisitor(geometry);
        }
        else
        {
            Node_140423b20* node = apAVObject->unk20();
            if (node)
            {
                const unsigned int size = node->mChildren.musSize;
                for (unsigned int i = 0; i < size; ++i)
                {
                    if (result == kStop_140423b20)
                    {
                        break;
                    }
                    result = FUN_140423b20(node->mChildren[i], arVisitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140423b20

// @f4 0x140423c10
namespace f4m_140423c10 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_140416590(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_140423c10(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_140416590(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_140423c10(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140423c10

// @f4 0x140423cf0
namespace f4m_140423cf0 {
// Whether a scene graph walk goes on or stops.
enum BSVisitControl_140423cf0 {
    kContinue_140423cf0 = 0,
    kStop_140423cf0 = 1
};

// The physics data a collision object points at; the walk marks it.
struct CollisionData_140423cf0 {
    uint8_t pad00[0x20];
    bool bMarked;
};

class CollisionObject_140423cf0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void* unkc8();

    uint8_t pad08[0x18];
    CollisionData_140423cf0* pData;
};

class Node_140423cf0;

class AVObject_140423cf0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_140423cf0* unk20();

    uint8_t pad08[0x100 - 0x08];
    CollisionObject_140423cf0* m_spCollisionObject;
    uint8_t pad108[0x120 - 0x108];
};

class Node_140423cf0 : public AVObject_140423cf0 {
public:
    void* childrenVtable;
    AVObject_140423cf0** children;
    uint16_t capacity;
    uint16_t size;
};

// The visitor: marks the physics data of each collision object it reaches.
struct Visitor_140423cf0 {
    BSVisitControl_140423cf0 operator()(CollisionObject_140423cf0* collision) const
    {
        if (collision->unkc8() && collision->pData)
            collision->pData->bMarked = true;
        return kContinue_140423cf0;
    }
};

// src: PC_PDB_2019 0x140423cf0
BSVisitControl_140423cf0 FUN_140423cf0(AVObject_140423cf0* apAVObject, const Visitor_140423cf0& visitor)
{
    BSVisitControl_140423cf0 result = kContinue_140423cf0;
    if (apAVObject) {
        CollisionObject_140423cf0* collision = apAVObject->m_spCollisionObject;
        if (collision)
            result = visitor(collision);
        Node_140423cf0* node = apAVObject->unk20();
        if (node) {
            uint32_t count = node->size;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == kStop_140423cf0)
                    break;
                AVObject_140423cf0* child = node->children[i];
                result = FUN_140423cf0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140423cf0

// @f4 0x140423db0
namespace f4m_140423db0 {
struct Node_140423db0;
struct Leaf_140423db0;

class Object_140423db0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_140423db0* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void* unkc8();
};

struct Node_140423db0 {
    uint8_t unk00[0x128];
    Object_140423db0** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

struct Visitor_140423db0 {
    void* unk00;
    void* unk08;
};

struct Counter_140423db0 {
    uint8_t unk00[0x6c];
    int count;                      
};

void FUN_140415510(void* target, void* source);

int FUN_140423db0(Object_140423db0* object, Visitor_140423db0* visitor)
{
    int result = 0;
    if (object) {
        Object_140423db0* owner = *(Object_140423db0**)((uint8_t*)object + 0x100);
        if (owner) {
            if (owner->unkc8()) {
                FUN_140415510(visitor->unk00, owner);
                ++((Counter_140423db0*)visitor->unk08)->count;
                result = 0;
            }
        }
        if (Node_140423db0* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140423db0* child = node->children[i];
                result = FUN_140423db0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140423db0

// @f4 0x140423e80
namespace f4m_140423e80 {
int FUN_140423e80(__int64, __int64);

int FUN_140423e80(__int64 a0, __int64 a1)
{
    uint32_t v1005;
    __int64 v1006;
    int v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;

    __int64 v1024;

    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1044;
    __int64 v1045;
    __int64 v1050;
    __int64 v_lh2;
    unsigned int v1059;
    int v_lh0;
    __int64 v1060;
    __int64 v1061;
    __int64 v1062;
    __int64 v1063;
    __int64 v1064;
    v1005 = (unsigned int)((unsigned int)0);
    v1006 = (__int64)((__int64)(a0));
    v1007 = (int)(v1005);
    __int64 v1015;
    if ((__int64)(a0) != (__int64)0) {
        __int64 v1025;
        v1008 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 256));
        if (v1008 != (__int64)0) {
            v1009 = (__int64)(*(__int64*)((char*)(v1008)));
            v1010 = (__int64)(v1008);
            v1015 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1009) + 200)))((__int64)(v1010));
            if (v1015 != (__int64)0) {
                v1024 = (__int64)((__int64)(a1));
                v1025 = (__int64)(*(__int64*)((char*)(v1024)));
                if ((__int64)*(__int64*)((char*)(v1025)) == (__int64)(v1007)) {
                    *(__int64*)((char*)(v1025)) = (__int64)(v1008);
                }
                v1026 = (__int64)(*(__int64*)((char*)(v1024) + 8));
                *(int*)((char*)(v1026)) += (int)1;
                v1027 = (__int64)(*(__int64*)((char*)(v1024) + 16));
                v1028 = (__int64)(*(__int64*)((char*)(v1008)));
                v1029 = (__int64)(*(__int64*)((char*)(v1027)));
                v1030 = (__int64)(v1008);
                ((void (*)(__int64, __int64))(*(__int64*)((char*)(v1028) + 360)))((__int64)(v1030), (__int64)(v1029));
            }
        }
        v1044 = (__int64)(*(__int64*)((char*)(v1006)));
        v1045 = (__int64)(v1006);
        v1050 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1044) + 32)))((__int64)(v1045));
        v_lh2 = (__int64)(v1050);
        if (v1050 != (__int64)0) {
            v1059 = (unsigned int)(*(unsigned short*)((char*)(v1050) + 306));
            v_lh0 = (int)(v1059);
            if (v1059 != (unsigned int)0) {
                v1060 = (__int64)((__int64)(a1));
                v1061 = (__int64)(v1005);
                L140423f12:;
                if (v1007 != (int)1) {
                    v1062 = (__int64)(*(__int64*)((char*)(v1050) + 296));
                    v1063 = (__int64)(v1060);
                    v1064 = (__int64)(*(__int64*)((char*)(v1061) + v1062));
                    v1007 = (int)(FUN_140423e80((__int64)(v1064), (__int64)(v1063)));
                    v1005 = v1005 + (uint32_t)1;
                    v1061 = (__int64)(v1061 + (__int64)8);
                    v1050 = (__int64)(v_lh2);
                    if (v1005 < (uint32_t)(v_lh0)) goto L140423f12;
                }
            }
        }
    }
    return v1007;
}
}   // namespace f4m_140423e80

// @f4 0x140423f60
namespace f4m_140423f60 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace BSVisit
{
enum BSVisitControl
{
    kContinue = 0,
    kStop = 1,
    kSkipChildren = 2
};
}

class NiNode;
class bhkNPCollisionObject;

class NiCollisionObject
{
public:
    virtual ~NiCollisionObject();
    virtual void CollisionReserved00();
    virtual void CollisionReserved01();
    virtual void CollisionReserved02();
    virtual void CollisionReserved03();
    virtual void CollisionReserved04();
    virtual void CollisionReserved05();
    virtual void CollisionReserved06();
    virtual void CollisionReserved07();
    virtual void CollisionReserved08();
    virtual void CollisionReserved09();
    virtual void CollisionReserved10();
    virtual void CollisionReserved11();
    virtual void CollisionReserved12();
    virtual void CollisionReserved13();
    virtual void CollisionReserved14();
    virtual void CollisionReserved15();
    virtual void CollisionReserved16();
    virtual void CollisionReserved17();
    virtual void CollisionReserved18();
    virtual void CollisionReserved19();
    virtual void CollisionReserved20();
    virtual void CollisionReserved21();
    virtual void CollisionReserved22();
    virtual void CollisionReserved23();
    virtual bhkNPCollisionObject* AsbhkNPCollisionObject();
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void ObjectReserved01();
    virtual void ObjectReserved02();
    virtual void ObjectReserved03();
    virtual NiNode* IsNode();

    uint8_t ucObjectData[0xF8];
    NiCollisionObject* m_spCollisionObject;
};

class NiTObjectArray
{
public:
    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;

    uint16_t GetSize() const { return m_usSize; }
    NiAVObject* GetAt(uint32_t uiIndex) const { return m_pBase[uiIndex]; }
};

class NiNode : public NiAVObject
{
public:
    uint8_t ucNodeData[0x20];
    NiTObjectArray m_children;
};

// Visitor that records the first collision object it is shown and stops the traversal there.
struct FindNPCollisionVisitor
{
    NiCollisionObject** ppCollisionObject;

    BSVisit::BSVisitControl operator()(NiCollisionObject* apCollisionObject) const
    {
        *ppCollisionObject = apCollisionObject;
        return *ppCollisionObject != 0 ? BSVisit::kStop : BSVisit::kContinue;
    }
};

// src: PC_PDB_2019 0x140424040
// BSVisit::TraverseScenegraphNPCollision<<lambda_cdd2bb87b239c9bcd6ebe5cfff6b9008> > in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): BSVisit::TraverseScenegraphNPCollision<<lambda_cdd2bb87b239c9bcd6ebe5cfff6)
BSVisit::BSVisitControl FUN_140423f60(NiAVObject* apAVObject, const FindNPCollisionVisitor& visitor)
{
    BSVisit::BSVisitControl eResult = BSVisit::kContinue;
    if (apAVObject)
    {
        NiCollisionObject* pCollisionObject = apAVObject->m_spCollisionObject;
        if (pCollisionObject && pCollisionObject->AsbhkNPCollisionObject())
        {
            eResult = visitor(pCollisionObject);
        }
        if (eResult == BSVisit::kSkipChildren)
        {
            eResult = BSVisit::kContinue;
        }
        else
        {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode)
            {
                uint32_t uiCount = pNode->m_children.GetSize();
                for (uint32_t i = 0; i < uiCount && eResult != BSVisit::kStop; ++i)
                {
                    eResult = FUN_140423f60(pNode->m_children.GetAt(i), visitor);
                }
            }
        }
    }
    return eResult;
}
}   // namespace f4m_140423f60
