// src/f4staging/f4blk_141d60000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSFixedString.h"

// @f4 0x141d670b0
namespace f4m_141d670b0 {
struct FixedString
{
    const char* text;
};

struct SceneObject
{
    const void* const* dispatch;

    SceneObject* AsNode()
    {
        typedef SceneObject* (*GetNode)(SceneObject*);
        return reinterpret_cast<GetNode>(dispatch[4])(this);
    }
};

struct NodeNameSelector
{
    FixedString prefix;
    FixedString target;

    SceneObject* FUN_141d670b0(SceneObject* root, const char* suffix, SceneObject* alternateRoot);
};

uint32_t FUN_141b42170(const FixedString* string);
void FUN_141b41ca0(FixedString* string);
void FUN_141b41e60(FixedString* string);
void FUN_141d68010(const FixedString* target, const char* suffix, FixedString* combined);
SceneObject* FUN_141c93980(SceneObject* root, const FixedString& name, bool allowFallback, bool searchRoot);

SceneObject* NodeNameSelector::FUN_141d670b0(SceneObject* root, const char* suffix,
                                           SceneObject* alternateRoot)
{
    if (FUN_141b42170(&target))
    {
        FixedString name;
        FUN_141b41ca0(&name);
        FUN_141d68010(&target, suffix, &name);

        SceneObject* found = FUN_141c93980(root, name, true, true);
        if (!found && alternateRoot)
            found = FUN_141c93980(alternateRoot, name, true, true);

        SceneObject* result = found ? found->AsNode() : root;
        if (!result)
            result = root;
        FUN_141b41e60(&name);
        return result;
    }
    return root;
}
}   // namespace f4m_141d670b0

// @f4 0x141d67180
namespace f4m_141d67180 {
struct NiPoint4 {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &rhs) {
    Set(rhs.x, rhs.y, rhs.z, rhs.w);
    return *this;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 entry[3];
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};

extern const NiTransform DAT_145c08db0;

struct NiAVObject;
struct NiNode;
struct NodeMethods {
  void *baseMethods[4];
  NiNode *(*asNode)(NiAVObject *);
  void *otherQuery;
  NiNode *(*asRoot)(NiAVObject *);
  void *objectMethods[51];
  void (*attach)(NiNode *, NiAVObject *, bool);
};
struct NiAVObject {
  NodeMethods *methods;
  char objectData[0x20];
  NiNode *parent;
  NiTransform local;
};
struct NiNode : NiAVObject {};
struct AttachRecord {
  NiAVObject *parent, *object;
  void *key;
};
struct MarkerTransform {
  void *table;
  void *state;
  void *name;
  float rotation[4];
  NiPoint3 translation;
  float scale;
};
extern NiNode *FUN_141d670b0(MarkerTransform *, NiAVObject *, void *, NiNode *);
extern void FUN_1401a27b0(const float *, NiMatrix3 *);
extern void FUN_141b97810(NiAVObject *, void **);
extern void FUN_141d69ee0(NiAVObject *, NiTransform *const &);
void FUN_141d67180(MarkerTransform *marker, AttachRecord &record, bool bake) {
  NiNode *root = 0;
  NiAVObject *cursor = record.parent;
  while (!root && cursor) {
    root = cursor->methods->asRoot(cursor);
    if (root)
      break;
    if (!cursor->parent) {
      root = cursor->methods->asNode(cursor);
    } else
      cursor = cursor->parent;
  }
  NiNode *destination = FUN_141d670b0(marker, record.parent, record.key, root);
  if (!destination)
    return;
  NiTransform transform;
  transform.scale = 1.0f;
  FUN_1401a27b0(marker->rotation, &transform.rotate);
  transform.translate = marker->translation;
  transform.scale = marker->scale;
  FUN_141b97810(record.object, &marker->name);
  destination->methods->attach(destination, record.object, true);
  if (bake) {
    if (record.object) {
      FUN_141d69ee0(record.object, &transform);
      record.object->local = DAT_145c08db0;
    }
  } else
    record.object->local = transform;
}
}   // namespace f4m_141d67180

// @f4 0x141d67420
namespace f4m_141d67420 {
void* FUN_141d67420(void* value)
{
    return value;
}
}   // namespace f4m_141d67420

// @f4 0x141d67430
namespace f4m_141d67430 {
// Does nothing (an empty override or callback).
void FUN_141d67430()
{
}
}   // namespace f4m_141d67430

// @f4 0x141d67610
namespace f4m_141d67610 {
struct Object;
struct Object2;
struct Parent;

class ParentArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Parent** begin() const { return empty() ? 0 : static_cast<Parent**>(data); }
    Parent** end() const { return empty() ? 0 : static_cast<Parent**>(data) + size; }
};

struct Object
{
    uint8_t pad0[0x18];
    ParentArray pParentA;
    void FUN_141d67610(Object2* apArg2);
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned int m8;
};

void FUN_141b96440(void*, void*);
void FUN_141bba1a0(void*);

void Object::FUN_141d67610(Object2* apArg2)
{
    FUN_141b96440(this, apArg2);
    Parent** current = pParentA.begin();
    Parent** end = pParentA.end();
    while (current != end)
    {
        if ((unsigned int)(apArg2->m8 - 0x6a) <= 8)
        {
            FUN_141bba1a0(apArg2);
        }
        ++current;
    }
}
}   // namespace f4m_141d67610

// @f4 0x141d67690
namespace f4m_141d67690 {
void FUN_141b96450();

void FUN_141d67690(void)
{
    FUN_141b96450();
    return;
}
}   // namespace f4m_141d67690

// @f4 0x141d676a0
namespace f4m_141d676a0 {
class NiBinaryStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t WriteRaw(const void* data, uint32_t size);

    void Write(const void* data, uint32_t size) { position += WriteRaw(data, size); }

    uint64_t position;
};

class NiStream {
public:
    uint8_t unk00[0x3a0];
    NiBinaryStream* output;
};

class NiExtraData {
public:
    void SaveBinary(NiStream& stream);
};

struct NamedString;
struct NamedEntry {
    uint64_t unk00;
    uint8_t name[8];
    uint8_t label[8];
    uint8_t value[0x10];
    uint8_t range[0xc];
    uint32_t flags;
};

const void* FUN_141b41fe0(const void* string);
void FUN_141bb99c0(NiStream* stream, const void* string);
void FUN_141ba9790(void* value, NiStream* stream);
void FUN_141b8f9f0(void* range, NiStream* stream);

// A forward iterator over an array.
template <class T>
class ArrayIterator {
public:
    explicit ArrayIterator(T* position) : position(position) {}
    bool operator!=(const ArrayIterator& other) const { return position != other.position; }
    ArrayIterator& operator++() { ++position; return *this; }
    T& operator*() const { return *position; }

    T* position;
};

class NamedEntryData : public NiExtraData {
public:
    void FUN_141d676a0(NiStream& stream);

    ArrayIterator<NamedEntry*> begin() { return ArrayIterator<NamedEntry*>(!count ? 0 : entries); }
    ArrayIterator<NamedEntry*> end() { return ArrayIterator<NamedEntry*>(!count ? 0 : entries + count); }

    uint8_t unk00[0x18];
    NamedEntry** entries;
    uint64_t unk20;
    uint32_t count;
};

// Saves the entry count, then each entry's two names, value, range and flags.
void NamedEntryData::FUN_141d676a0(NiStream& stream) {
    NiExtraData::SaveBinary(stream);
    uint32_t entryCount = count;
    stream.output->Write(&entryCount, sizeof(entryCount));
    for (ArrayIterator<NamedEntry*> it = begin(), last = end(); it != last; ++it) {
        NamedEntry* entry = *it;
        FUN_141bb99c0(&stream, FUN_141b41fe0(entry->name));
        FUN_141bb99c0(&stream, FUN_141b41fe0(entry->label));
        FUN_141ba9790(entry->value, &stream);
        FUN_141b8f9f0(entry->range, &stream);
        stream.output->Write(&entry->flags, sizeof(entry->flags));
    }
}
}   // namespace f4m_141d676a0

// @f4 0x141d67790
namespace f4m_141d67790 {
void FUN_141b964e0();

void FUN_141d67790(void)
{
    FUN_141b964e0();
    return;
}
}   // namespace f4m_141d67790

// @f4 0x141d67870
namespace f4m_141d67870 {
namespace BSStringPool { struct Entry; }
class BSFixedString { const BSStringPool::Entry* entry; };

class NiObject : public NiRefObject {};

class NiExtraData : public NiObject {
public:
    explicit NiExtraData(const BSFixedString& name);
    ~NiExtraData() override;

private:
    BSFixedString name;
};

extern "C" const BSFixedString DAT_146542bc0; // CPA
extern "C" BSTArrayHeapAllocator* FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern "C" BSTArrayBase* FUN_141b10d00(BSTArrayBase* storage);

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&storage);
    }

    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase storage;
};

namespace BSConnectPoint {
class Parent;

class Parents : public NiExtraData {
public:
    Parents();
    ~Parents() override;

private:
    BSTArray<BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> parents;
};
}

static_assert(sizeof(NiExtraData) == 0x18, "Named extra data layout");
static_assert(sizeof(BSConnectPoint::Parents) == 0x30, "Connect point parents layout");

// src: PC_PDB_2019 0x141d67870
BSConnectPoint::Parents::Parents() : NiExtraData(DAT_146542bc0)
{
}
}   // namespace f4m_141d67870

// @f4 0x141d67d10
namespace f4m_141d67d10 {
void* FUN_141d67d10(void* value)
{
    return value;
}
}   // namespace f4m_141d67d10

// @f4 0x141d67d20
namespace f4m_141d67d20 {
// Does nothing (an empty override or callback).
void FUN_141d67d20()
{
}
}   // namespace f4m_141d67d20

// @f4 0x141d67d30
namespace f4m_141d67d30 {
typedef uint64_t code_t(...);

extern int64_t DAT_146542bd8;
void FUN_141b97a60(void*, void*);

struct Object {
    uint64_t vtbl; // +0x0
    uint8_t pad0[0x128 - 0x8];
    Object** children; // +0x128
    uint8_t pad1[0x132 - 0x130];
    uint16_t count; // +0x132
};

static inline bool HasMore(const Object* node, uint32_t index) {
    return index < node->count && index <= node->count;
}

void FUN_141d67d30(Object* __restrict node)
{
    if ((**(code_t **)(node->vtbl + 0x40))()) {
        FUN_141b97a60(node, &DAT_146542bd8);
    }
    uint32_t index = 0;
    while (HasMore(node, index)) {
        Object* child = node->children[index];
        if (child) {
            if ((**(code_t **)(child->vtbl + 0x40))(child)) {
                FUN_141b97a60(child, &DAT_146542bd8);
            }
        }
        ++index;
    }
}
}   // namespace f4m_141d67d30

// @f4 0x141d67dc0
namespace f4m_141d67dc0 {
class NiExtraData;

class NiObjectNET
{
public:
    virtual void v00();
    NiExtraData* GetExtraData(const BSFixedString& arName) const;
};

class NiNode : public NiObjectNET
{
public:
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v0a();
    virtual void v0b(); virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b(); virtual void v1c(); virtual void v1d(); virtual void v1e();
    virtual void v1f(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29(); virtual void v2a(); virtual void v2b(); virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f(); virtual void v30(); virtual void v31(); virtual void v32();
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void AttachChild(NiNode* apChild, bool abFirstAvail);
};

extern "C" BSFixedString DAT_146542ba8;

namespace BSConnectPoint
{
    struct ConnectData
    {
        NiNode* pParent;
        NiNode* pChild;
        const char* pSuffix;
        unsigned int uiSourceFormID;
        bool bRec;
    };

    class Children
    {
    public:
        char unk00;
    };

    bool Connect(const ConnectData& arData);
    bool ConnectToParent(const ConnectData& arData, const Children& arChildren);
}

// src: PC_PDB_2019 0x141d67dc0
bool BSConnectPoint::Connect(const ConnectData& arData)
{
    bool bResult = false;
    if (arData.pParent && arData.pChild)
    {
        NiExtraData* pExtra = arData.pChild->GetExtraData(DAT_146542ba8);
        if (pExtra)
            bResult = ConnectToParent(arData, *(const Children*)pExtra);
        else
            arData.pParent->AttachChild(arData.pChild, true);
    }
    return bResult;
}
}   // namespace f4m_141d67dc0
