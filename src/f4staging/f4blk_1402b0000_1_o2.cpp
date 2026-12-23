// src/f4staging/f4blk_1402b0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1402b1bd0
namespace f4m_1402b1bd0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1402b1bd0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1402b1bd0

// @f4 0x1402b1c00
namespace f4m_1402b1c00 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1402b1c00(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1402b1c00

// @f4 0x1402b1c20
namespace f4m_1402b1c20 {
class NiRTTI;
class NiCloningProcess;

extern void FUN_1401952f0(void *self) throw();
extern void FUN_140195230(void *self) throw();
extern char DAT_1436d8ca8;
extern char DAT_1436d8cac;
extern unsigned DAT_145c08ea0;
extern unsigned char DAT_1438488fc;
extern const NiPoint3 DAT_1438487d0;
struct CloneMap {
  unsigned pad0;
  unsigned size;
  unsigned free;
  unsigned good;
  void *sentinel;
  void *allocator;
  void *entries;
  CloneMap() throw() : size(0), free(0), good(0), sentinel(&DAT_1436d8ca8), entries(0) {}
  ~CloneMap() throw() { FUN_140195230(this); }
};
struct ProcessedMap {
  unsigned pad0;
  unsigned size;
  unsigned free;
  unsigned good;
  void *sentinel;
  void *allocator;
  void *entries;
  ProcessedMap() throw()
      : size(0), free(0), good(0), sentinel(&DAT_1436d8cac), entries(0) {}
  ~ProcessedMap() throw() { FUN_1401952f0(this); }
};
class NiCloningProcess {
public:
  void *pad;
  CloneMap cloneMap;
  void *pad2;
  ProcessedMap processMap;
  unsigned copyType;
  unsigned char appendChar;
  NiPoint3 scale;
  NiCloningProcess() throw() : copyType(DAT_145c08ea0), appendChar(DAT_1438488fc) {
    scale.x = DAT_1438487d0.x;
    scale.y = DAT_1438487d0.y;
    scale.z = DAT_1438487d0.z;
  }
};

class NiAVObject;
class NiNode;
class BSGeometry;
namespace BSSkin {
class Instance {
public:
  char pad00[0x10];
  NiAVObject **bones;   // 0x10
  unsigned boneCapacity;
  unsigned pad1c;
  unsigned boneCount;   // 0x20
  char pad24[0x48 - 0x24];
  NiNode *pRootParent;   // 0x48
  Instance *MakeClone(NiCloningProcess &arProcess) throw();
};
} // namespace BSSkin

class NiNode {
public:
  struct Methods {
    void *base[58];
    void (*attachChild)(NiNode *, BSGeometry *, bool);
  } *methods;
  void AttachChild(BSGeometry *apChild, bool abFirstAvail) throw() {
    methods->attachChild(this, apChild, abFirstAvail);
  }
};

class BSGeometry {
public:
  char pad00[0x140];
  BSSkin::Instance *spSkinInstance;   // 0x140
  void SetSkinInstance(BSSkin::Instance *apSkinInstance) throw();
};

struct AttachBone {
  NiNode *&apRoot;
  BSSkin::Instance *&pskin;
  unsigned &m;
};
extern int FUN_1402b1da0(const AttachBone &arVisit, NiAVObject *const &apBone) throw();

namespace BSDismember {
// src: PC_PDB_2019 0x1402b1c20
void AttachSkinPart(BSGeometry *apGeom, NiNode *apRoot) {
  BSSkin::Instance *pskin = apGeom->spSkinInstance;
  if (pskin) {
    NiCloningProcess proc;
    pskin = pskin->MakeClone(proc);
    apGeom->SetSkinInstance(pskin);
    unsigned m = 0;
    const AttachBone visit = {apRoot, pskin, m};
    NiAVObject **begin = pskin->boneCount == 0 ? 0 : pskin->bones;
    NiAVObject **end = pskin->boneCount == 0 ? 0 : pskin->bones + pskin->boneCount;
    for (; begin != end; ++begin) {
      if (FUN_1402b1da0(visit, *begin) != 1)
        break;
    }
    pskin->pRootParent = apRoot;
    apRoot->AttachChild(apGeom, true);
  }
}
}
}   // namespace f4m_1402b1c20

// @f4 0x1402b1da0
namespace f4m_1402b1da0 {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // +0x08
};

struct GeometryBase : NiRefObject {
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};

struct RenderProperty {
    uint64_t unk00;
};

extern RenderProperty DAT_145c08db0;

struct SegmentLookup;
struct Geometry;

struct Segment {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    RenderProperty property;  // +0x40
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    Geometry* replacement;    // +0x88
    uint64_t unk90;
    uint64_t unk98;
};

struct Geometry : GeometryBase, RenderProperty {
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    Segment* segments;  // +0x148

    bool FUN_141ba1420(const void* key, SegmentLookup& lookup);
};

struct SegmentLookup {
    Geometry* geometry;  // +0x00
    int32_t segment;     // +0x08

    SegmentLookup() : geometry(0), segment(-1) {}
    void Release()
    {
        Geometry* current = geometry;
        if (current) {
            long remaining = _InterlockedDecrement(&current->refCount);
            if (remaining == 0)
                current->DeleteThis();
        }
    }

    RenderProperty* GetProperty() const
    {
        RenderProperty* property = &DAT_145c08db0;
        if (geometry) {
            if (segment >= 0) {
                Segment& entry = geometry->segments[segment];
                if (entry.replacement)
                    property = entry.replacement;
                else
                    property = &entry.property;
            } else {
                property = geometry;
            }
        }
        return property;
    }
};

struct GeometryItem {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t key;  // +0x10
};

struct GeometryTable {
    uint64_t unk00;
    uint64_t unk08;
    Geometry** geometries;        // +0x10
    uint64_t unk18;
    uint64_t unk20;
    RenderProperty** properties;  // +0x28

    void Set(uint32_t index, Geometry* geometry)
    {
        geometries[index] = geometry;
        properties[index] = geometry;
    }
};

struct CollectGeometryVisitor {
    Geometry** geometry;     // +0x00
    GeometryTable** table;   // +0x08
    uint32_t* index;         // +0x10

    uint32_t FUN_1402b1da0(GeometryItem* const& item);
};

uint32_t CollectGeometryVisitor::FUN_1402b1da0(GeometryItem* const& item)
{
    GeometryItem* current = item;
    SegmentLookup lookup;
    if (current) {
        if ((*geometry)->FUN_141ba1420(&current->key, lookup)) {
            if (lookup.segment < 0) {
                (*table)->Set(*index, lookup.geometry);
            } else {
                (*table)->Set(*index, 0);
                (*table)->properties[*index] = lookup.GetProperty();
            }
        } else {
            (*table)->Set(*index, *geometry);
        }
    } else {
        (*table)->Set(*index, *geometry);
    }
    ++*index;
    lookup.Release();
    return 1;
}
}   // namespace f4m_1402b1da0

// @f4 0x1402b1ef0
namespace f4m_1402b1ef0 {
// src: PC_PDB_2019 0x1402b1ef0
// Private layouts: the shared headers do not define these game types yet.
struct NiObject;
class NiNode;

void FUN_1401952f0(void* table) throw();
void FUN_140195230(void* table) throw();

extern uint32_t DAT_145c08ea0;
extern float DAT_1438487d0;
extern float DAT_1438487d4;
extern float DAT_1438487d8;
extern uint8_t DAT_1438488fc;
extern char DAT_1436d8ca8;
extern char DAT_1436d8cac;

struct ScatterTableBool {
	uint32_t pad;
	uint32_t size;
	uint32_t freeCount;
	uint32_t freeIdx;
	void* sentinel;
	void* spare;
	void* entries;

	ScatterTableBool() : size(0), freeCount(0), freeIdx(0), sentinel(&DAT_1436d8cac), entries(0) {}
};

struct ScatterTableObject {
	uint32_t pad;
	uint32_t size;
	uint32_t freeCount;
	uint32_t freeIdx;
	void* sentinel;
	void* spare;
	void* entries;

	ScatterTableObject() : size(0), freeCount(0), freeIdx(0), sentinel(&DAT_1436d8ca8), entries(0) {}
};

class NiCloningProcess {
public:
	uint64_t unused;
	ScatterTableObject cloneMap;
	uint64_t unused2;
	ScatterTableBool processMap;
	uint32_t copyType;
	uint8_t characterMode;
	float scale[3];

	NiCloningProcess()
		: copyType(DAT_145c08ea0), characterMode(DAT_1438488fc) {
		scale[0] = DAT_1438487d0;
		scale[1] = DAT_1438487d4;
		scale[2] = DAT_1438487d8;
	}
};

class NiAVObject;

struct NiTObjectArray {
	void* vtable;
	NiAVObject** data;
	uint16_t capacity;
	uint16_t size;
	uint16_t firstEmpty;
	uint16_t growBy;
};

class BSGeometry;

class NiAVObject {
public:
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual void v05();
	virtual void v06();
	virtual void v07();
	virtual BSGeometry* GetAsBSGeometry() throw();
	uint64_t field08;
	uint64_t field10;
	uint64_t field18;
	uint64_t field20;
	uint64_t field28;
	uint64_t field30;
	uint64_t field38;
	uint64_t field40;
	uint64_t field48;
	uint64_t field50;
	uint64_t field58;
	uint64_t field60;
	uint64_t field68;
	uint64_t field70;
	uint64_t field78;
	uint64_t field80;
	uint64_t field88;
	uint64_t field90;
	uint64_t field98;
	uint64_t fielda0;
	uint64_t fielda8;
	uint64_t fieldb0;
	uint64_t fieldb8;
	uint64_t fieldc0;
	uint64_t fieldc8;
	uint64_t fieldd0;
	uint64_t fieldd8;
	uint64_t fielde0;
	uint64_t fielde8;
	uint64_t fieldf0;
	uint64_t fieldf8;
	uint64_t field100;
	uint64_t field108;
	uint64_t field110;
	uint64_t field118;
};

class NiNode : public NiAVObject {
public:
	virtual void v09();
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
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24();
	virtual void v25();
	virtual void v26();
	virtual void v27();
	virtual void v28();
	virtual void v29();
	virtual void v30();
	virtual void v31();
	virtual void v32();
	virtual void v33();
	virtual void v34();
	virtual void v35();
	virtual void v36();
	virtual void v37();
	virtual void v38();
	virtual void v39();
	virtual void v40();
	virtual void v41();
	virtual void v42();
	virtual void v43();
	virtual void v44();
	virtual void v45();
	virtual void v46();
	virtual void v47();
	virtual void v48();
	virtual void v49();
	virtual void v50();
	virtual void v51();
	virtual void v52();
	virtual void v53();
	virtual void v54();
	virtual void v55();
	virtual void v56();
	virtual void v57();
	virtual void AttachChild(NiAVObject* child, bool firstAvail) throw();
	NiTObjectArray children;
};

struct BoneArray {
	NiAVObject** data;
	uint32_t capacity;
	uint32_t pad;
	uint32_t size;
	uint32_t pad2;

	NiAVObject** begin() { return data; }
	NiAVObject** end() { return data + size; }
};

class BSSkin {
public:
	class Instance;
};

class BSSkin::Instance {
public:
	uint64_t field00;
	uint64_t field08;
	BoneArray bones;
	uint64_t field28;
	uint64_t field30;
	uint64_t field38;
	uint64_t field40;
	NiNode* rootParent;

	BSSkin::Instance* MakeClone(NiCloningProcess& process) throw();
};

class BSGeometry : public NiAVObject {
public:
	uint64_t geomField120;
	uint64_t geomField128;
	uint64_t geomField130;
	uint64_t geomField138;
	BSSkin::Instance* skinInstance;

	void SetSkinInstance(BSSkin::Instance* skin) throw();
};

int FUN_1402b1da0(void* closure, NiAVObject** bone) throw();

struct AttachClosure {
	NiNode** parent;
	BSSkin::Instance** skin;
	int* counter;
};

inline NiAVObject** FindFirstFailure(NiAVObject** first, NiAVObject** last, AttachClosure& closure) {
	for (; first != last; ++first) {
		if (FUN_1402b1da0(&closure, first) != 1)
			break;
	}
	return first;
}

// src: PC_PDB_2019 0x1402b1ef0
void AttachSkinPart(NiNode* apSource, NiNode* apParent) {
	for (unsigned int i = 0; i < apSource->children.size; i++) {
		NiAVObject* child = apSource->children.data[i];
		if (!child)
			continue;
		BSGeometry* geom = child->GetAsBSGeometry();
		if (!geom)
			continue;
		BSSkin::Instance* skin = geom->skinInstance;
		NiNode* parent = apParent;
		if (!skin)
			continue;
		NiCloningProcess process;
		skin = skin->MakeClone(process);
		geom->SetSkinInstance(skin);
		int counter = 0;
		AttachClosure closure = { &parent, &skin, &counter };
		NiAVObject** first = 0;
		NiAVObject** last;
		if (skin->bones.size)
			first = skin->bones.begin();
		if (!skin->bones.size)
			last = 0;
		else
			last = skin->bones.end();
		FindFirstFailure(first, last, closure);
		skin->rootParent = parent;
		parent->AttachChild(geom, true);
		FUN_1401952f0(&process.processMap);
		FUN_140195230(&process.cloneMap);
	}
}
}   // namespace f4m_1402b1ef0
