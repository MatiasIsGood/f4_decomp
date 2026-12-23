// src/f4staging/f4blk_140690000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <vector>
#include <string.h>
#include "BSTArray.h"

// @f4 0x140692030
namespace f4m_140692030 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int FUN_14068fd30(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void FUN_140692030(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = FUN_14068fd30(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_140692030

// @f4 0x140692170
namespace f4m_140692170 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_1406911d0(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_140691340(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_140692170(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_1406911d0(list, key, 0, last);
            if (found != 0) {
                FUN_140691340(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_140691340(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140692170

// @f4 0x1406921f0
namespace f4m_1406921f0 {
struct NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class NiStream;
class NiCloningProcess;
class NiUpdateData;
class NiCullingProcess;
class NiTimeController;
class NiExtraDataContainer;

namespace BSStringPool { struct Entry; }

class BSFixedString
{
public:
    bool operator==(const BSFixedString& other) const { return entry == other.entry; }

private:
    const BSStringPool::Entry* entry;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
    virtual NiSwitchNode* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
    virtual BSMultiBoundNode* AsMultiBoundNode();
    virtual BSGeometry* AsGeometry();
    virtual NiTriStrips* AsTriStrips();
    virtual BSTriShape* AsTriShape();
    virtual NiObject* AsDynamicTriShape();
    virtual NiObject* AsMeshLODTriShape();
    virtual NiObject* QueryType13();
    virtual NiObject* AsSubIndexTriShape();
    virtual NiObject* QueryType15();
    virtual NiObject* QueryType16();
    virtual NiObject* QueryType17();
    virtual NiObject* QueryType18();
    virtual NiObject* QueryType19();
    virtual NiObject* QueryType20();
    virtual NiObject* QueryType21();
    virtual NiObject* QueryType22();
    virtual NiObject* QueryType23();
    virtual NiObject* QueryType24();
    virtual NiObject* QueryType25();
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* other);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip() const;
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual void* GetControllerManager();
    virtual void* GetStreamableBlock();
    virtual void LinkStreamableBlock(NiStream& stream);
    virtual void* GetGroup() const;
};

template <class T>
class NiPointer
{
public:
    T* get() const { return object; }

private:
    T* object;
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString name;
    NiPointer<NiTimeController> controllers;
    NiExtraDataContainer* extraData;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* parent;

    virtual void ApplyTransform(const void* rotation, const void* translation, bool onLeft);
    virtual void VisitObjects(void* visitor);
    virtual void UpdateControllers(NiUpdateData& data);
    virtual void SetMaterialNeedsUpdate(bool value);
    virtual void SetDefaultMaterialNeedsUpdate(bool value);
    virtual void SetAppCulled(bool culled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void SetSelectiveUpdateFlags(bool& selective, bool selectiveTransforms, bool& rigid);
    virtual void UpdateDownwardPass(NiUpdateData& data, unsigned int flags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& data, unsigned int flags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& data, unsigned int flags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* data);
    virtual void UpdateTransformAndBounds(NiUpdateData& data);
    virtual void UpdateTransforms(NiUpdateData& data);
    virtual void SetCollisionObject(void* collisionObject, bool update);
    virtual void UpdateWorldData();
    virtual void OnVisible(NiCullingProcess& process);

private:
    unsigned char sceneObjectState[0xf0];
};

template <class T> class NiTNewInterface;

template <class T, class Allocator>
class NiTArray
{
public:
    virtual ~NiTArray();
    unsigned int GetSize() const { return firstFreeEntry; }
    const T& operator[](unsigned int index) const { return entries[index]; }

private:
    T* entries;
    unsigned short capacity;
    unsigned short firstFreeEntry;
    unsigned short count;
    unsigned short growBy;
};

class NiNode : public NiAVObject
{
public:
    const NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>& GetChildren() const { return children; }

    virtual void AttachChild(NiAVObject* child, bool firstAvailable);
    virtual void InsertChildAt(unsigned int index, NiAVObject* child);
    virtual void DetachChild(NiAVObject* child);
    virtual void DetachChild(NiAVObject* child, NiPointer<NiAVObject>& detachedChild);

private:
    NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>> children;
};

class BSFaceGenNiNode : public NiNode {};
class BSGeometry : public NiAVObject {};

extern const NiRTTI DAT_145a01260;  // src: RTTI for BSFaceGenNiNode

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
    unsigned char formFields[0x18];
};

class TESFullName : public BaseFormComponent
{
    const char* fullName;
};

class TESModel : public BaseFormComponent
{
    BSFixedString model;
    unsigned char modelData[0x20];
};

class TESModelTri : public TESModel {};

class BGSModelMaterialSwap : public TESModel
{
    unsigned char materialSwapData[0x10];
};

class BGSHeadPart : public TESForm, public TESFullName, public BGSModelMaterialSwap
{
private:
    unsigned char extraPartsAndFlags[0x28];
    TESModel textureModel;
    TESModelTri morphs[3];
    unsigned char conditions[0x18];

public:
    BSFixedString geometryName;
};

class TESNPC
{
public:
    void RemoveHeadPart(BGSHeadPart* headPart, bool removeExtraParts);
};

namespace BSVisit
{
enum BSVisitControl { kContinue, kStop, kSkip };
}

namespace BSFaceGenUtils
{
class RemoveHeadPartFromNodeFunctor
{
public:
    TESNPC* npc;
    BSFaceGenNiNode* head;
    BGSHeadPart* headPart;

    inline BSVisit::BSVisitControl operator()(NiAVObject* object) const
    {
        if (BSGeometry* geometry = object->AsGeometry()) {
            if (geometry->parent && geometry->parent->GetRTTI() == &DAT_145a01260 &&
                geometry->parent == head && geometry->name == headPart->geometryName) {
                head->DetachChild(geometry);
                npc->RemoveHeadPart(headPart, false);
                return BSVisit::kStop;
            }
        }
        return BSVisit::kContinue;
    }
};
}

namespace BSVisit
{
// src: PC_PDB_2019 0x1406921f0
template <class Visitor>
BSVisitControl TraverseScenegraphAVObjectsPostOrder(NiAVObject* object, Visitor& visitor)
{
    BSVisitControl control = kContinue;
    if (object) {
        if (NiNode* node = object->AsNode()) {
            const unsigned int childCount = node->GetChildren().GetSize();
            for (unsigned int index = 0; index < childCount && control != kStop; ++index)
                control = TraverseScenegraphAVObjectsPostOrder(node->GetChildren()[index].get(), visitor);
        }
        if (control != kStop)
            control = visitor(object);
    }
    return control;
}

template BSVisitControl TraverseScenegraphAVObjectsPostOrder(
    NiAVObject* object, BSFaceGenUtils::RemoveHeadPartFromNodeFunctor& visitor);
}
}   // namespace f4m_1406921f0

// @f4 0x140692310
namespace f4m_140692310 {
struct Node_140692310;
struct Leaf_140692310;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_140692310 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_140692310* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_140692310* AsLeaf();
};

struct Node_140692310 {
    uint8_t unk00[0x128];
    Object_140692310** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_140693580(void* visitor, Leaf_140692310* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_140692310(Object_140692310* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_140692310* leaf = object->AsLeaf()) {
            result = FUN_140693580(visitor, leaf);
        } else if (Node_140692310* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140692310* child = node->children[i];
                result = FUN_140692310(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140692310

// @f4 0x1406923d0
namespace f4m_1406923d0 {
// src: PC_PDB_2019 0x1406923d0
// BSVisit::TraverseScenegraphGeometries<lambda> (Shared/FaceGen/BSFaceGenUtils.cpp): depth-first walk over a scene
// graph; for every geometry whose shader property is skinned, drops the named extra data from the geometry and resets
// the property's cached render-pass state. The lambda's own name cannot be spelled in source, so this instance is
// written as a plain function under its placeholder name.

class NiNode;
class BSGeometry;

// src: PC_PDB_2019 (NiObjectNET::RemoveExtraData)
class NiObjectNET
{
public:
    virtual ~NiObjectNET();

    bool RemoveExtraData(const BSFixedString& arKey);
};

// src: RTTI / vtable layout (slot 4 IsNode, slot 8 IsGeometry return this in the matching classes)
class NiAVObject : public NiObjectNET
{
public:
    virtual void VirtualSlot01();
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual BSGeometry* IsGeometry();
};

// src: PC_PDB_2019 (BSShaderProperty, reduced: render-pass cache and property flags)
class BSShaderProperty
{
public:
    enum
    {
        kSkinned = 1ui64 << 1
    };

    char pad00[0x2C];
    int32_t iLastRenderPassState;   // 2C
    uint64_t uFlags;                // 30
};

// src: PC_PDB_2019 (BSGeometry, reduced: the shader property slot)
class BSGeometry : public NiAVObject
{
public:
    char pad08[0x138 - 0x08];
    BSShaderProperty* spShaderProperty;   // 138 NiPointer<NiProperty> (properties[1])
};

class NiNode : public NiAVObject
{
public:
    char pad08[0x128 - 0x08];   // NiAVObject data, not used here
    NiAVObject** children;      // 128 NiTObjectArray<NiPointer<NiAVObject>>
    uint16_t childrenCapacity;  // 130
    uint16_t childrenSize;      // 132
};

extern const BSFixedString DAT_145a01298;   // the extra data name dropped from skinned geometry

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };

    // The BSFaceGenUtils.cpp lambda (captures nothing).
    struct ClearSkinnedGeometryFunctor
    {
        __forceinline BSVisitControl operator()(BSGeometry* apGeometry) const
        {
            BSShaderProperty* property = apGeometry->spShaderProperty;
            if (property && (property->uFlags & BSShaderProperty::kSkinned) > 0) {
                apGeometry->RemoveExtraData(DAT_145a01298);
                property->iLastRenderPassState = 0x7FFFFFFF;
            }
            return kContinue;
        }
    };

    BSVisitControl FUN_1406923d0(NiAVObject* apAVObject, const ClearSkinnedGeometryFunctor& visitor)
    {
        BSVisitControl result = kContinue;
        if (apAVObject) {
            BSGeometry* pGeometry = apAVObject->IsGeometry();
            if (pGeometry) {
                result = visitor(pGeometry);
            } else {
                NiNode* pNode = apAVObject->IsNode();
                if (pNode) {
                    uint32_t count = pNode->childrenSize;
                    for (uint32_t i = 0; i < count; ++i) {
                        if (result == kStop)
                            break;
                        NiAVObject* pChild = pNode->children[i];
                        result = FUN_1406923d0(pChild, visitor);
                    }
                }
            }
        }
        return result;
    }
}
}   // namespace f4m_1406923d0

// @f4 0x1406924b0
namespace f4m_1406924b0 {
struct Node_1406924b0;
struct Leaf_1406924b0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1406924b0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1406924b0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1406924b0* AsLeaf();
};

struct Node_1406924b0 {
    uint8_t unk00[0x128];
    Object_1406924b0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_14068f780(void* visitor, Leaf_1406924b0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1406924b0(Object_1406924b0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1406924b0* leaf = object->AsLeaf()) {
            result = FUN_14068f780(visitor, leaf);
        } else if (Node_1406924b0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1406924b0* child = node->children[i];
                result = FUN_1406924b0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1406924b0

// @f4 0x140692570
namespace f4m_140692570 {
struct Node_140692570;
struct Leaf_140692570;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_140692570 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_140692570* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_140692570* AsLeaf();
};

struct Node_140692570 {
    uint8_t unk00[0x128];
    Object_140692570** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_14068f9c0(void* visitor, Leaf_140692570* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_140692570(Object_140692570* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_140692570* leaf = object->AsLeaf()) {
            result = FUN_14068f9c0(visitor, leaf);
        } else if (Node_140692570* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140692570* child = node->children[i];
                result = FUN_140692570(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140692570

// @f4 0x140692630
namespace f4m_140692630 {
class NiNode;
class BSGeometry;
class BSTriShape;

class NiAVObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* IsNode();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual BSGeometry* IsGeometry();
    virtual void Unk09();
    virtual BSTriShape* IsTriShape();

    uint8_t pad08[0x118];
};

class BSGeometry : public NiAVObject {
};

// The child list of a node: a NiTObjectArray of NiAVObject pointers.
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    uint16_t GetSize() const { return size; }
    T& GetAt(uint32_t index) const { return data[index]; }

    T* data;
    uint16_t capacity;
    uint16_t size;
};

class NiNode : public NiAVObject {
public:
    NiTObjectArray<NiAVObject*> m_kChildren;
};

class BSFaceGenManager {
public:
    void FUN_140678e40(BSTriShape* shape);
};

extern BSFaceGenManager* DAT_1458d0880;

namespace BSVisit {
    enum BSVisitControl {
        kContinue = 0,
        kStop = 1
    };

    template <class Functor>
    BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, Functor& visitor);
}

namespace BSFaceGenUtils {
    class CopyToBackBufferFunctor {
    public:
        BSVisit::BSVisitControl operator()(BSGeometry* geometry)
        {
            if (bCopyBaseVerts) {
                BSFaceGenManager* manager = DAT_1458d0880;
                manager->FUN_140678e40(geometry->IsTriShape());
            }
            return BSVisit::kContinue;
        }

        bool bCopyBaseVerts;
    };
}

// src: PC_PDB_2019 0x140692630
template <class Functor>
BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries(NiAVObject* apAVObject, Functor& visitor)
{
    BSVisitControl result = kContinue;
    if (apAVObject) {
        BSGeometry* geometry = apAVObject->IsGeometry();
        if (geometry) {
            result = visitor(geometry);
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->m_kChildren.GetSize();
                for (uint32_t i = 0; i < count && result != kStop; ++i)
                    result = TraverseScenegraphGeometries(node->m_kChildren.GetAt(i), visitor);
            }
        }
    }
    return result;
}

template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<BSFaceGenUtils::CopyToBackBufferFunctor>(
    NiAVObject* apAVObject, BSFaceGenUtils::CopyToBackBufferFunctor& visitor);
}   // namespace f4m_140692630

// @f4 0x1406926f0
namespace f4m_1406926f0 {
struct Node_1406926f0;
struct Leaf_1406926f0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1406926f0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1406926f0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1406926f0* AsLeaf();
};

struct Node_1406926f0 {
    uint8_t unk00[0x128];
    Object_1406926f0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1406936f0(void* visitor, Leaf_1406926f0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1406926f0(Object_1406926f0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1406926f0* leaf = object->AsLeaf()) {
            result = FUN_1406936f0(visitor, leaf);
        } else if (Node_1406926f0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1406926f0* child = node->children[i];
                result = FUN_1406926f0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1406926f0

// @f4 0x1406927b0
namespace f4m_1406927b0 {
struct Node_1406927b0;
struct Leaf_1406927b0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1406927b0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1406927b0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1406927b0* AsLeaf();
};

struct Node_1406927b0 {
    uint8_t unk00[0x128];
    Object_1406927b0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1406938a0(void* visitor, Leaf_1406927b0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1406927b0(Object_1406927b0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1406927b0* leaf = object->AsLeaf()) {
            result = FUN_1406938a0(visitor, leaf);
        } else if (Node_1406927b0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1406927b0* child = node->children[i];
                result = FUN_1406927b0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1406927b0

// @f4 0x140692870
namespace f4m_140692870 {
struct Node_140692870;
struct Leaf_140692870;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_140692870 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_140692870* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_140692870* AsLeaf();
};

struct Node_140692870 {
    uint8_t unk00[0x128];
    Object_140692870** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_140693c30(void* visitor, Leaf_140692870* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_140692870(Object_140692870* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_140692870* leaf = object->AsLeaf()) {
            result = FUN_140693c30(visitor, leaf);
        } else if (Node_140692870* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140692870* child = node->children[i];
                result = FUN_140692870(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140692870

// @f4 0x140692930
namespace f4m_140692930 {
extern BSFixedString* FUN_141b41ed0(BSFixedString* dest, const BSFixedString* src);

struct NiNode140692930;

class NiAVObject140692930 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual NiNode140692930* GetAsNiNode();
};

struct NiNode140692930 {
    void* vtable;
    char pad08[0x10 - 0x08];
    BSFixedString name;
    char pad18[0x128 - 0x18];
    NiAVObject140692930** children;
    uint16_t childCapacity;
    uint16_t childCount;
};

struct NodeNameCollector140692930 {
    BSFixedString** names;
    uint32_t* count;
};

// src: reasoned name (recursively records every node name into the collector)
int FUN_140692930(NiAVObject140692930* object, NodeNameCollector140692930* collector)
{
    int result = 0;
    if (object) {
        NiNode140692930* node = object->GetAsNiNode();
        if (node) {
            FUN_141b41ed0(&(*collector->names)[(*collector->count)++], &node->name);
            uint32_t childCount = node->childCount;
            for (uint32_t i = 0; i < childCount && result != 1; ++i) {
                NiAVObject140692930* child = node->children[i];
                if (child) {
                    result = FUN_140692930(child, collector);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140692930

// @f4 0x1406929f0
namespace f4m_1406929f0 {
// FUN_1406929f0: walks a scene graph depth first. Each node is handed to FUN_14068f550 with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t FUN_14068f550(Visitor* visitor, NiNode* node);

uint32_t FUN_1406929f0(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = FUN_14068f550(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = FUN_1406929f0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1406929f0

// @f4 0x140692ab0
namespace f4m_140692ab0 {
// FUN_140692ab0: allocates room for a_count 4-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140692ab0 {
    uint32_t unk00;  // 00
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140692ab0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140692ab0* FUN_140692ab0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140692ab0) < a_count ||
               (block = HeapAllocate_140692ab0(a_count * sizeof(Item_140692ab0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140692ab0*>(block);
}
}   // namespace f4m_140692ab0

// @f4 0x140692b50
namespace f4m_140692b50 {
// src: reasoned name - moves a range of 4-byte elements onto another buffer and returns the position after them.
unsigned int *FUN_140692b50(unsigned int *source, unsigned int *end, unsigned int *target)
{
    size_t count = (size_t)(end - source);
    memmove(target, source, count * sizeof(unsigned int));
    return target + count;
}
}   // namespace f4m_140692b50

// @f4 0x140692b90
namespace f4m_140692b90 {
// src: reasoned name - moves a range of 4-byte elements onto another buffer and returns the position after them.
unsigned int *FUN_140692b90(unsigned int *source, unsigned int *end, unsigned int *target)
{
    size_t count = (size_t)(end - source);
    memmove(target, source, count * sizeof(unsigned int));
    return target + count;
}
}   // namespace f4m_140692b90

// @f4 0x140692bd0
namespace f4m_140692bd0 {
uint32_t* FUN_140692bd0(uint32_t* object, uint32_t* sourceBegin, uint32_t* sourceEnd, uint32_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint32_t*)memmove(destination, sourceBegin, count * sizeof(uint32_t)) + count;
}
}   // namespace f4m_140692bd0

// @f4 0x140692c00
namespace f4m_140692c00 {
void FUN_140692c00(uint32_t* destination, uint64_t count)
{
    for (uint64_t index = 0; index < count; ++index)
    {
        destination[index] = 0;
    }
}
}   // namespace f4m_140692c00

// @f4 0x140692c20
namespace f4m_140692c20 {
uint32_t* FUN_140692c20(uint32_t* sourceBegin, uint32_t* sourceEnd, uint32_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint32_t*)memmove(destination, sourceBegin, count * sizeof(uint32_t)) + count;
}
}   // namespace f4m_140692c20

// @f4 0x140692c50
namespace f4m_140692c50 {
void FUN_140692c50(uint32_t* destination, uint64_t count)
{
    for (uint64_t index = 0; index < count; ++index)
    {
        destination[index] = 0;
    }
}
}   // namespace f4m_140692c50

// @f4 0x140692c70
namespace f4m_140692c70 {
uint32_t* FUN_140692c70(uint32_t* sourceBegin, uint32_t* sourceEnd, uint32_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint32_t*)memmove(destination, sourceBegin, count * sizeof(uint32_t)) + count;
}
}   // namespace f4m_140692c70

// @f4 0x140692d00
namespace f4m_140692d00 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140692d00(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140692d00

// @f4 0x140692f00
namespace f4m_140692f00 {
// The scrap allocator the array uses; only the type name matters here.
class BSScrapArrayAllocator {
};

// A dynamic array with the scrap allocator: data at 0, capacity at 0x10 and
// the shared size bookkeeping at 0x18.
struct ScrapArray {
    void* data;         // 0x00
    uint64_t data08;    // 0x08
    uint32_t capacity;  // 0x10
    uint32_t data14;    // 0x14
    BSTArrayBase base;  // 0x18
};

// The holder whose first field remembers the array.
struct Holder {
    void* field00;  // 0x00
};

void FUN_141b10f40(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t needed, uint32_t itemSize);

Holder* FUN_140692f00(Holder* self, ScrapArray* array, uint32_t extra)
{
    self->field00 = array;

    uint32_t needed = array->base.size + extra;
    if (needed > array->capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)array);
        FUN_141b10f40(&array->base, &functor, array->capacity, needed, 8);
    }
    return self;
}
}   // namespace f4m_140692f00
