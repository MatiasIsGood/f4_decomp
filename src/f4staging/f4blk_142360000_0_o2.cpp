// src/f4staging/f4blk_142360000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <xmmintrin.h>

// @f4 0x1423601b0
namespace f4m_1423601b0 {
// src: PC_PDB_2019 0x1423601b0
// void Scaleform::Render::TreeCacheNode::CalcCxform(Scaleform::Render::Cxform& dest) const

namespace Scaleform
{
namespace Render
{

__declspec(align(16)) class Cxform
{
public:
	float M[8];    // 32 bytes

	void Prepend(const Cxform& other);
};

class TreeNode
{
public:
	unsigned char Pad0[0x0a];
	unsigned short Flags;        // +0x0a
	unsigned char Pad1[0x50 - 0x0c];
	Cxform NodeCxform;           // +0x50
};

class TreeCacheRoot;
class Renderer2DImpl;
class CacheEffectChain;

class TreeCacheNode
{
public:
	unsigned char Base0[0x18];       // +0x00
	TreeCacheRoot* pRoot;            // +0x18
	TreeNode* pNode;                 // +0x20
	Renderer2DImpl* pRenderer2D;     // +0x28
	TreeCacheNode* pParent;          // +0x30

	void CalcCxform(Cxform& dest) const;
};

// Scaleform's paged handle table: the page base is the pointer rounded down to
// 4 KB, the slot index is (offset - 0x38) / 56, and the table of slots hangs off
// the descriptor stored at page + 0x28, with 0x28 bytes of header before the
// entries.
struct SlotTable
{
	unsigned char Pad[0x28];
	void* Slots[1];
};

inline TreeNode* ResolveNode(TreeNode* p)
{
	unsigned __int64 uiPage = (unsigned __int64)p & ~(unsigned __int64)0xfff;
	unsigned int uiIndex = (unsigned int)(((char*)p - (char*)uiPage - 0x38) / 56);
	return (TreeNode*)((unsigned __int64)(*(SlotTable**)((unsigned char*)uiPage + 0x28))->Slots[uiIndex] & ~(unsigned __int64)1);
}

} // namespace Render
} // namespace Scaleform

void Scaleform::Render::TreeCacheNode::CalcCxform(Scaleform::Render::Cxform& dest) const
{
	dest = ResolveNode(pNode)->NodeCxform;

	for (TreeCacheNode* p = pParent; p != 0; p = p->pParent)
	{
		bool bNoBlend = ((ResolveNode(p->pNode)->Flags >> 10) & 1) != 0;
		if (bNoBlend)
			break;

		dest.Prepend(ResolveNode(p->pNode)->NodeCxform);
	}
}
}   // namespace f4m_1423601b0

// @f4 0x142360340
namespace f4m_142360340 {
void FUN_1421ad690(uint64_t, uint64_t);

void FUN_142360340(int64_t argument1,uint32_t *argument2)



{

  int64_t value1;

  uint64_t value2;

  

  value1 = *(int64_t *)(argument1 + 0x30);

  value2 = *(uint64_t *)(argument1 + 0x20) & 0xfffffffffffff000;

  value2 = *(uint64_t *)

           (*(int64_t *)(value2 + 0x28) + 0x28 +

           ((int64_t)((*(uint64_t *)(argument1 + 0x20) - value2) + -0x38) / 0x38 & 0xffffffffU) * 8)

          & 0xfffffffffffffffe;

  *argument2 = *(uint32_t *)(value2 + 0x10);

  argument2[1] = *(uint32_t *)(value2 + 0x14);

  argument2[2] = *(uint32_t *)(value2 + 0x18);

  argument2[3] = *(uint32_t *)(value2 + 0x1c);

  argument2[4] = *(uint32_t *)(value2 + 0x20);

  argument2[5] = *(uint32_t *)(value2 + 0x24);

  argument2[6] = *(uint32_t *)(value2 + 0x28);

  argument2[7] = *(uint32_t *)(value2 + 0x2c);

  for (; value1 != 0; value1 = *(int64_t *)(value1 + 0x30)) {

    value2 = *(uint64_t *)(value1 + 0x20) & 0xfffffffffffff000;

    FUN_1421ad690((uint64_t)(argument2),(uint64_t)((*(uint64_t *)

                            (*(int64_t *)(value2 + 0x28) + 0x28 +

                            ((int64_t)((*(uint64_t *)(value1 + 0x20) - value2) + -0x38) / 0x38 &

                            0xffffffffU) * 8) & 0xfffffffffffffffe) + 0x10));

  }

  return;

}
}   // namespace f4m_142360340

// @f4 0x142360920
namespace f4m_142360920 {
struct PoolNode {
    uint8_t unk00[0x48];
    uint16_t index;
    uint8_t unk4a[6];
    PoolNode* next;
};

struct NodeTable {
    PoolNode** data;
    uint32_t count;
    uint32_t capacity;
};

bool FUN_142364970(NodeTable* table, uint32_t capacity);

struct NodeManager {
    void FUN_142360920();

    uint8_t unk00[0xb8];
    PoolNode* pending;
    bool dirty;
    uint8_t unkc1[7];
    NodeTable table;
};

// Moves every pending node into its table slot.
void NodeManager::FUN_142360920() {
    PoolNode* node = pending;
    pending = 0;
    if (node) {
        NodeTable* nodes = &table;
        do {
            uint32_t index = node->index;
            PoolNode* following = node->next;
            if (index < nodes->capacity || FUN_142364970(nodes, index + 1)) {
                node->next = nodes->data[index];
                nodes->data[index] = node;
                if (nodes->count < index + 1) {
                    nodes->count = index + 1;
                }
            }
            node = following;
        } while (node);
    }
    dirty = true;
}
}   // namespace f4m_142360920

// @f4 0x142360c50
namespace f4m_142360c50 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20(__int64, __int64);
};

void FUN_1423316c0(__int64, __int64, __int64);
void FUN_142332c30(__int64);

void FUN_142360c50(__int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    unsigned int value;
    __int64 value2;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    unsigned int value3;
    __int64 ptr4;
    __int64 value4;
    int value5;
    __int64 value6;
    __int64 ptr5;
    __int64 value7;
    __int64 ptr6;
    value = *(unsigned short*)((char*)obj + 0x4a);
    if (((unsigned char)(unsigned int)(unsigned char)value & 3) != 1) {
        if (((unsigned char)value & 64) == 0) goto done;
    }
    value2 = *(__int64*)((char*)obj + 0x20);
    ptr = value2 & -4096;
    ptr2 = *(__int64*)((char*)*(__int64*)((char*)ptr + 0x28) + (__int64)(unsigned int)((value2 - ptr - 56) / 56) * 8 + 40) & -2;
    ptr3 = ptr2 + 160;
    if (*(int*)ptr3 != 0) {
        if (*(int*)((char*)ptr3 + 4) != 0) {
            value3 = *(int*)((char*)ptr2 + 0xcc);
            ptr4 = *(__int64*)((char*)obj + 0x28);
            value4 = (__int64)&value5;
            value5 = value3;
            FUN_1423316c0(*(__int64*)((char*)ptr4 + 0x50), value4, ptr3);
        }
    }
    value6 = *(__int64*)((char*)obj + 0x80);
    ptr5 = *(__int64*)((char*)obj + 0x28);
    value7 = (__int64)&locals;
    ptr6 = *(__int64*)((char*)ptr5 + 0x50);
    locals.first = value6;
    locals.second = *(__int64*)((char*)obj + 0x88);
    *(__int64*)ptr6;
    ((VObject*)ptr6)->Unk_20(value7, ptr5);
    if (*(int*)ptr3 != 0) {
        if (*(int*)((char*)ptr3 + 4) != 0) {
            FUN_142332c30(*(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x50));
        }
    }
    done:
    return;
}
}   // namespace f4m_142360c50

// @f4 0x142360de0
namespace f4m_142360de0 {
struct Inner_142360de0
{
    uint8_t unk00[0x50];
    void* value; // 0x50
};

struct Object_142360de0
{
    void* FUN_142360de0() const;

    uint8_t unk00[0x28];
    Inner_142360de0* inner; // 0x28
};

// Returns the inner object's value.
void* Object_142360de0::FUN_142360de0() const
{
    return inner->value;
}
}   // namespace f4m_142360de0

// @f4 0x142360df0
namespace f4m_142360df0 {
// src: REASONED copies the observed fields in order.
uint64_t* CopyQword0To0And8To8(const uint64_t* src, uint64_t* dest) {
    dest[0] = src[0];
    dest[1] = src[1];
    return dest;
}
}   // namespace f4m_142360df0

// @f4 0x142360e10
namespace f4m_142360e10 {
// Node of the singly linked list this getter walks.
struct ListNode {
    uint64_t unk00;  // 0x00
    void*    next;   // 0x08
};

void* FUN_142360e10(ListNode* node)
{
    return node->next;
}
}   // namespace f4m_142360e10

// @f4 0x142360e20
namespace f4m_142360e20 {
struct Unk142360E20 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int flags;
};

// Returns the flags word with its top bit cleared.
unsigned int FUN_142360e20(Unk142360E20* obj) {
    return (unsigned int)obj->flags & 0x7FFFFFFFu;
}
}   // namespace f4m_142360e20

// @f4 0x142360e30
namespace f4m_142360e30 {
// Object holding a pointer-sized entry at 0x40.
struct Holder40 {
    uint64_t unk00;  // 0x00
    uint64_t unk08;  // 0x08
    uint64_t unk10;  // 0x10
    uint64_t unk18;  // 0x18
    uint64_t unk20;  // 0x20
    uint64_t unk28;  // 0x28
    uint64_t unk30;  // 0x30
    uint64_t unk38;  // 0x38
    void*    entry;  // 0x40
};

void* FUN_142360e30(Holder40* object)
{
    return object->entry;
}
}   // namespace f4m_142360e30

// @f4 0x142360e40
namespace f4m_142360e40 {
namespace Scaleform {
namespace Render {

template<class T>
class Matrix2x4 {
public:
    T M[2][4];
};


template<class T>
class Matrix3x4 {
public:
    T M[3][4];

    void MultiplyMatrix(const Matrix3x4& m1, const Matrix2x4<T>& m2) throw();

    Matrix3x4(const Matrix2x4<T>& m) {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
        _mm_store_ps(M[2], _mm_set_ps(0.0f, 1.0f, 0.0f, 0.0f));
    }
};

class MatrixState_142360e40 {
public:
    char pad00[0x10];
    Matrix3x4<float> M3D; // +0x10
    char pad40[0x60];
    Matrix2x4<float> M2D; // +0xa0

    void GetMatrix3D_142360e40(unsigned char flags, Matrix3x4<float>* out) const;
};

void MatrixState_142360e40::GetMatrix3D_142360e40(unsigned char flags, Matrix3x4<float>* out) const {
    if (flags & 0x80) {
        if (flags & 0x40) {
            out->MultiplyMatrix(M3D, M2D);
        } else {
            *out = M3D;
        }
    } else {
        *out = Matrix3x4<float>(M2D);
    }
}

}
}
}   // namespace f4m_142360e40

// @f4 0x142360fa0
namespace f4m_142360fa0 {
struct Owner_142360fa0 {
    char pad[0x28];
    char* block;     // 0x28
};

void* FUN_142360fa0(Owner_142360fa0* self)
{
    return self->block + 0xd48;
}
}   // namespace f4m_142360fa0

// @f4 0x142360fb0
namespace f4m_142360fb0 {
struct Getter142360fb0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* value20;
};

void* FUN_142360fb0(Getter142360fb0* self) {
    return self->value20;
}
}   // namespace f4m_142360fb0

// @f4 0x142360fc0
namespace f4m_142360fc0 {
// src: REASONED finds the entry in its owning page and returns its untagged handle.
uintptr_t ReadPageEntryHandleAt20(const uintptr_t* fields) {
    const uintptr_t entry = fields[4];
    const uintptr_t page = entry & ~uintptr_t(0xfff);
    const uintptr_t* table = *reinterpret_cast<const uintptr_t* const*>(page + 0x28);
    const unsigned index = static_cast<unsigned>((static_cast<intptr_t>(entry - page) - 0x38) / 56);
    return table[static_cast<size_t>(index) + 5] & ~uintptr_t(1);
}
}   // namespace f4m_142360fc0
