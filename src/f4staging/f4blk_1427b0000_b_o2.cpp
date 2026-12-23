// src/f4staging/f4blk_1427b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x1427bb0a0
namespace f4m_1427bb0a0 {
struct SlotBlock {
    void* slots[128];
    SlotBlock* next;
};

struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* FUN_141b138a0(SlotQueue* queue, unsigned long long size);

void** FUN_1427bb0a0(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(FUN_141b138a0(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1427bb0a0

// @f4 0x1427bb130
namespace f4m_1427bb130 {
struct TreeKey
{
	uint64_t high;
	uint64_t low;
};

struct TreeNode
{
	TreeKey key;
	TreeNode* left;
	TreeNode* right;
	TreeNode* parent;
	uint64_t color;
};

// Shared sentinel node that stands in for null children.
extern TreeNode DAT_1436cb040;

void FUN_1427b9660(TreeNode** root, TreeNode* node, TreeNode** inserted);

struct NodePtr
{
	TreeNode* node;

	NodePtr(TreeNode* n) : node(n) {}
};

inline bool KeyLess(const NodePtr& lhs, const NodePtr& rhs)
{
	bool sameHigh = lhs.node->key.high == rhs.node->key.high;
	bool lowLess = lhs.node->key.low < rhs.node->key.low;
	bool highLess = lhs.node->key.high < rhs.node->key.high;
	return (lowLess & sameHigh) | highLess;
}

inline NodePtr NilIfNull(TreeNode* n)
{
	return n ? NodePtr(n) : NodePtr(&DAT_1436cb040);
}

// Inserts a node into the owner's tree and keeps the cached smallest node current.
void FUN_1427bb130(char* owner, TreeNode* node)
{
	TreeNode** first = reinterpret_cast<TreeNode**>(owner + 0x2490);
	if (KeyLess(NilIfNull(node), NilIfNull(*first)))
		*first = node;
	TreeNode* inserted;
	FUN_1427b9660(reinterpret_cast<TreeNode**>(owner + 0x2488), node, &inserted);
}
}   // namespace f4m_1427bb130

// @f4 0x1427bb1c0
namespace f4m_1427bb1c0 {
struct TreeNode_1427bb1c0 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_1427bb1c0* next;
};

struct NodePtr_1427bb1c0 {
    TreeNode_1427bb1c0* p;
    NodePtr_1427bb1c0(TreeNode_1427bb1c0* x) : p(x) {}
    NodePtr_1427bb1c0(const NodePtr_1427bb1c0& o) : p(o.p) {}
};

extern TreeNode_1427bb1c0 DAT_1436cb040;
extern "C" void FUN_1427b9660(void* tree, TreeNode_1427bb1c0* node, TreeNode_1427bb1c0** outInserted);

struct Owner_1427bb1c0 {
    uint8_t headerBlock[0x2488];
    void* treeRoot;
    TreeNode_1427bb1c0* minNode;
};

static inline bool KeyLess_1427bb1c0(const TreeNode_1427bb1c0* a, const TreeNode_1427bb1c0* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x2488)
void SpliceListToTree_1427bb1c0(Owner_1427bb1c0* owner, TreeNode_1427bb1c0** listHead) {
    TreeNode_1427bb1c0* node = *listHead;
    while (node != 0) {
        TreeNode_1427bb1c0* next = node->next;
        NodePtr_1427bb1c0 curMin = owner->minNode ? NodePtr_1427bb1c0(owner->minNode) : NodePtr_1427bb1c0(&DAT_1436cb040);
        if (KeyLess_1427bb1c0(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_1427bb1c0* inserted;
        FUN_1427b9660(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_1427bb1c0

// @f4 0x1427bb280
namespace f4m_1427bb280 {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey DAT_1436cb040;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* FUN_1427bb280(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&DAT_1436cb040);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&DAT_1436cb040);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = node;
            best = ref;
        }
        if (key < *ref.key)
            node = node->left;
        else if (key > *ref.key)
            node = node->right;
    }
    return result;
}
}   // namespace f4m_1427bb280

// @f4 0x1427bb3b0
namespace f4m_1427bb3b0 {
struct HashKey_1427bb3b0
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_1427bb3b0** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_1427bb3b0* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_1427bb3b0** FUN_1427bb3b0(HashTable* table, const HashKey_1427bb3b0* key, HashKey_1427bb3b0* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_1427bb3b0** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_1427bb3b0** slot = &table->entries[index];
        HashKey_1427bb3b0* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == removed) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(key);
            bool sameExtra = entry->extra == key->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace f4m_1427bb3b0

// @f4 0x1427bb610
namespace f4m_1427bb610 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal_1427bb610 {
    volatile long raw;
};

bool FUN_1427bb610(LockVal_1427bb610* lockVal, uint32_t* spinCount) {
    LockVal_1427bb610 desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal_1427bb610 expected;
    expected.raw = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->raw, desired.raw, expected.raw) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->raw);
        if (*spinCount < 10000) {
            ++(*spinCount);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace f4m_1427bb610

// @f4 0x1427bb6d0
namespace f4m_1427bb6d0 {
struct Object_1427bb6d0 {
    char pad00[0x2490];
    void* current;  // 2490
};
void* FUN_1427b7310(void* item);
void FUN_1427ba510(void* item);

// Moves the current item on (FUN_1427b7310) when it is item, then runs FUN_1427ba510 on item.
void FUN_1427bb6d0(Object_1427bb6d0* object, void* item)
{
    if (item == object->current) {
        object->current = FUN_1427b7310(item);
    }
    FUN_1427ba510(item);
}
}   // namespace f4m_1427bb6d0

// @f4 0x1427bb710
namespace f4m_1427bb710 {
// Returns zero.
int FUN_1427bb710() { return 0; }
}   // namespace f4m_1427bb710

// @f4 0x1427bb720
namespace f4m_1427bb720 {
class BSShaderProperty;

int FUN_1427bb720(const BSShaderProperty*)
{
    return 0;
}
}   // namespace f4m_1427bb720

// @f4 0x1427bb730
namespace f4m_1427bb730 {
extern "C" void FUN_141bcf410(void* self, void* other);
extern "C" void FUN_1427bc560(void* self, void* src, bool flag);

struct Cls_1427bb730 {
    uint8_t unk00[0x18];
    uint64_t unk18;
    uint8_t unk20[8];
    uint32_t unk28;
    uint8_t unk2c[4];
    uint64_t unk30;
    uint8_t unk38[0x20];
    void* unk58;
};

struct Cls_1427bb730_dst {
    uint8_t unk00[0x28];
    uint32_t unk28;
    uint32_t unk2c;
    uint64_t unk30;
    uint8_t unk38[0x20];
    void* unk58;
};

extern "C" void FUN_1427bb730(Cls_1427bb730* self, Cls_1427bb730_dst* dst)
{
    FUN_141bcf410(self, dst);
    dst->unk30 = self->unk30;
    void* rdx = self->unk58;
    if (rdx != nullptr) {
        if (self->unk18 == 0 && *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdx) + 0x30) == 0) {
            FUN_1427bc560(dst, rdx, false);
        } else {
            FUN_1427bc560(dst, rdx, true);
        }
    } else {
        dst->unk58 = nullptr;
    }
    uint32_t eax = self->unk28;
    dst->unk2c = 0x7fffffff;
    dst->unk28 = eax;
}
}   // namespace f4m_1427bb730

// @f4 0x1427bb7b0
namespace f4m_1427bb7b0 {
struct Object_1427bb7b0;

void FUN_1427bb860(Object_1427bb7b0* object, void* argument, void* member);

struct Object_1427bb7b0
{
    void FUN_1427bb7b0(void* argument);

    uint8_t unk00[0x58];
    void* member; // 0x58
};

// Forwards with the member.
void Object_1427bb7b0::FUN_1427bb7b0(void* argument)
{
    FUN_1427bb860(this, argument, member);
}
}   // namespace f4m_1427bb7b0

// @f4 0x1427bb7c0
namespace f4m_1427bb7c0 {
void FUN_141bcf430();

void FUN_1427bb7c0(void)
{
    FUN_141bcf430();
    return;
}
}   // namespace f4m_1427bb7c0

// @f4 0x1427bb7d0
namespace f4m_1427bb7d0 {
void FUN_141bcf440();

void FUN_1427bb7d0(void)
{
    FUN_141bcf440();
    return;
}
}   // namespace f4m_1427bb7d0

// @f4 0x1427bb7e0
namespace f4m_1427bb7e0 {
// Writes a shader property: the shade property's data, its flags, then its material's first texture coordinate
// offset and scale.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject;

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual size_t DoRead(void* buffer, size_t bytes);           // src: CommonLibF4 NiBinaryStream.h, slot 05
    virtual size_t DoWrite(const void* buffer, size_t bytes);    // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Reads the bytes and advances the stream's position by what was read.
    void Read(void* buffer, size_t bytes) { absoluteCurrentPos += DoRead(buffer, bytes); }

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// Layout after CommonLibF4 NiPoint2.h.
class NiPoint2
{
public:
    void FUN_141ba63a0(NiStream& stream);   // writes the point

    float x;
    float y;
};

// src: RTTI (BSShaderMaterial); the texture coordinate offsets and scales as F4SE NiMaterials.h names them.
class BSShaderMaterial
{
public:
    virtual ~BSShaderMaterial();

    unsigned char unknown008[0x4];
    NiPoint2 textCoordOffset[2];
    NiPoint2 textCoordScale[2];
};

// src: RTTI (NiShadeProperty)
class NiShadeProperty
{
public:
    virtual ~NiShadeProperty();
    void FUN_141bcf450(NiStream& stream);   // NiShadeProperty::SaveBinary, the base class's own

    unsigned char unknown008[0x28];
};

// src: RTTI (BSShaderProperty); flags and shaderMaterial as F4SE NiProperties.h names them.
class BSShaderProperty : public NiShadeProperty
{
public:
    void FUN_1427bb7e0(NiStream& stream);

    uint64_t flags;
    unsigned char unknown038[0x20];
    BSShaderMaterial* shaderMaterial;
};

void BSShaderProperty::FUN_1427bb7e0(NiStream& stream)
{
    NiShadeProperty::FUN_141bcf450(stream);
    stream.ostr->Write(&flags, sizeof(flags));
    shaderMaterial->textCoordOffset[0].FUN_141ba63a0(stream);
    shaderMaterial->textCoordScale[0].FUN_141ba63a0(stream);
}
}   // namespace f4m_1427bb7e0

// @f4 0x1427bb850
namespace f4m_1427bb850 {
class BSShaderProperty;

bool FUN_1427bb850(const BSShaderProperty*)
{
    return false;
}
}   // namespace f4m_1427bb850

// @f4 0x1427bb860
namespace f4m_1427bb860 {
class NiStream;

// Binary input stream; slot 5 reads raw bytes and returns how many were read.
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual size_t ReadBytes(void* buffer, size_t bytes);

    size_t position;  // +0x08

    void BinaryRead(void* buffer, size_t bytes) { position += ReadBytes(buffer, bytes); }
};

// Object stream: file version at +8, input stream at +0x398.
class NiStream {
public:
    void* unk00;
    uint32_t version;  // +0x08

    NiBinaryStream* GetInput() const { return *reinterpret_cast<NiBinaryStream* const*>(reinterpret_cast<const uint8_t*>(this) + 0x398); }
};

struct NiPoint2 {
    float x;
    float y;
    void FUN_141ba6330(NiStream& stream);  // LoadBinary
};

// Data block loaded with the shader: two points, each followed by a copy.
struct ShaderTextureData {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    NiPoint2 first;        // +0x0C
    NiPoint2 firstCopy;   // +0x14
    NiPoint2 second;         // +0x1C
    NiPoint2 secondCopy;    // +0x24
};

class ShaderProperty {
public:
    void FUN_141bcf420(NiStream& stream, ShaderTextureData* data);
    void FUN_1427bb860(NiStream& stream, ShaderTextureData* data);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint32_t unk28;
    uint32_t unk2C;  // +0x2C
    uint64_t flags;  // +0x30
};

// Loads the shader flags (clearing two retired bits from old files) and the two points of the data block.
void ShaderProperty::FUN_1427bb860(NiStream& stream, ShaderTextureData* data) {
    FUN_141bcf420(stream, data);
    stream.GetInput()->BinaryRead(&flags, sizeof(flags));
    if (stream.version < 0x6d) {
        if (flags & (1ull << 25))
            unk2C = 0x7fffffff;
        flags &= ~(1ull << 25);
        if (flags & (1ull << 47))
            unk2C = 0x7fffffff;
        flags &= ~(1ull << 47);
    }
    data->first.FUN_141ba6330(stream);
    data->second.FUN_141ba6330(stream);
    data->firstCopy = data->first;
    data->secondCopy = data->second;
}
}   // namespace f4m_1427bb860

// @f4 0x1427bb940
namespace f4m_1427bb940 {
void FUN_141b97e60();

void FUN_1427bb940(void)
{
    FUN_141b97e60();
    return;
}
}   // namespace f4m_1427bb940

// @f4 0x1427bb9d0
namespace f4m_1427bb9d0 {
extern "C" void FUN_1427bc4c0(void* self);
extern "C" void FUN_14285ffa0(void* a, void* b);
extern "C" void FUN_1401d1940(void* self, int flag);
extern "C" void FUN_1427bba60(void* self);
extern "C" void FUN_141b977b0(void* self);
extern "C" void* DAT_1459d96a0;
extern "C" void* DAT_143083808;

struct RefCounted_1427bb9d0 {
    volatile long refCount;
};

struct Cls_1427bb9d0 {
    void* vtable;
    uint8_t unk08[0x30];
    uint8_t unk38[8];
    uint8_t unk40[0x10];
    RefCounted_1427bb9d0* unk50;
    void* unk58;
};

extern "C" void FUN_1427bb9d0(Cls_1427bb9d0* self)
{
    self->vtable = &DAT_143083808;
    FUN_1427bc4c0(self);
    void* p58 = self->unk58;
    self->unk58 = nullptr;
    if (p58 != nullptr) {
        FUN_14285ffa0(DAT_1459d96a0, p58);
    }
    RefCounted_1427bb9d0* p50 = self->unk50;
    if (p50 != nullptr) {
        if (_InterlockedDecrement(&p50->refCount) == 0) {
            RefCounted_1427bb9d0* q = self->unk50;
            if (q != nullptr) {
                FUN_1401d1940(q, 1);
            }
        }
    }
    FUN_1427bba60(&self->unk40);
    FUN_1427bba60(&self->unk38);
    FUN_141b977b0(self);
}
}   // namespace f4m_1427bb9d0

// @f4 0x1427bba50
namespace f4m_1427bba50 {
class BSShaderProperty;

bool FUN_1427bba50(const BSShaderProperty*)
{
    return true;
}
}   // namespace f4m_1427bba50

// @f4 0x1427bba60
namespace f4m_1427bba60 {
struct Node_1427bba60;
void FUN_14287d350(Node_1427bba60* node);
void FUN_14287d600(Node_1427bba60* node, size_t size);

struct Node_1427bba60
{
    char pad[0x38];
    Node_1427bba60* next;   // 0x38
    char pad2[0x58 - 0x40];
};

struct List_1427bba60
{
    Node_1427bba60* head;
    void FUN_1427bba60();
};

void List_1427bba60::FUN_1427bba60()
{
    Node_1427bba60* node = head;
    while (node)
    {
        Node_1427bba60* next = node->next;
        FUN_14287d350(node);
        FUN_14287d600(node, sizeof(Node_1427bba60));
        node = next;
    }
    head = 0;
}
}   // namespace f4m_1427bba60

// @f4 0x1427bbad0
namespace f4m_1427bbad0 {
struct BSRenderPass;

extern "C" void FUN_14287d350(BSRenderPass* pass);
extern "C" void FUN_14287d590(BSRenderPass* pass, BSRenderPass* next);
extern "C" void FUN_14287d600(BSRenderPass* pass, size_t size);
extern "C" void FUN_1427bba60(void* owner);

// One node of the render-pass chain.  src: reasoned name
struct BSRenderPass
{
    uint8_t m_auGap00[0x38];
    BSRenderPass* m_pNext;  // 0x38
};

// src: reasoned name — releases the passes that follow the given one, or the
// whole chain when no pass is given.
void FUN_1427bbad0(void* owner, BSRenderPass* pass)
{
    if (pass != NULL)
    {
        BSRenderPass* next = pass->m_pNext;
        FUN_14287d590(pass, NULL);

        while (next != NULL)
        {
            BSRenderPass* following = next->m_pNext;
            FUN_14287d350(next);
            FUN_14287d600(next, 0x58);
            next = following;
        }
    }
    else
    {
        FUN_1427bba60(owner);
    }
}
}   // namespace f4m_1427bbad0

// @f4 0x1427bbb40
namespace f4m_1427bbb40 {
struct List_1427bbb40 {
    void* head;
};
void FUN_14287d590(void* node, void* head);

// Links the node in front of the head and makes it the head.
void FUN_1427bbb40(List_1427bbb40* list, void* node)
{
    FUN_14287d590(node, list->head);
    list->head = node;
}
}   // namespace f4m_1427bbb40

// @f4 0x1427bbc80
namespace f4m_1427bbc80 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class BSRenderPass;
class BSShader;
class BSGeometry;
class BSLight;

class BSShaderProperty
{
public:
    class RenderPassArray
    {
    public:
        BSRenderPass* Add(BSShader* shader, BSShaderProperty* property, BSGeometry* geometry, unsigned int flags, unsigned char alpha, BSLight* light1, BSLight* light2, BSLight* light3, BSLight* light4);
    };
};

struct RenderPassData
{
    uint8_t unknown000[8];
    BSShader* shader;
    BSShaderProperty* property;
    BSGeometry* geometry;
    uint8_t unknown020[0x28];
    unsigned int flags;
    unsigned int unknown04c;
};

BSRenderPass* FUN_1427bbc80(BSShaderProperty::RenderPassArray* array, BSRenderPass* pass, BSShader* shader, BSShaderProperty* property, BSGeometry* geometry, unsigned int flags)
{
    BSRenderPass* result;
    if (pass == NULL)
        result = array->Add(shader, property, geometry, flags, 0, NULL, NULL, NULL, NULL);
    else
    {
        RenderPassData* data = (RenderPassData*)pass;
        data->shader = shader;
        data->property = property;
        data->geometry = geometry;
        data->flags = flags;
        data->unknown04c = 0x30000;
        result = pass;
    }
    return result;
}
}   // namespace f4m_1427bbc80

// @f4 0x1427bbd00
namespace f4m_1427bbd00 {
struct Node_1427bbd00 {
    char pad00[0x38];
    Node_1427bbd00* next;  // 38
};
void FUN_14287d590(void* node, void* head);

// Takes the first free node, links it in front of the list in the slot (FUN_14287d590) and makes it the slot's head.
Node_1427bbd00* FUN_1427bbd00(Node_1427bbd00** head, void** slot)
{
    Node_1427bbd00* node = *head;
    *head = node->next;
    FUN_14287d590(node, *slot);
    *slot = node;
    return node;
}
}   // namespace f4m_1427bbd00

// @f4 0x1427bbd70
namespace f4m_1427bbd70 {
class BSShaderProperty;

int FUN_1427bbd70(const BSShaderProperty*)
{
    return 0;
}
}   // namespace f4m_1427bbd70

// @f4 0x1427bbd80
namespace f4m_1427bbd80 {
class BSShaderProperty;

int FUN_1427bbd80(const BSShaderProperty*)
{
    return 0;
}
}   // namespace f4m_1427bbd80
