// src/f4staging/f4blk_1415e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x1415e60e0
namespace f4m_1415e60e0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

int FUN_1415e60e0(int64_t argument1,uint64_t argument2,int argument3)
{
  int64_t value1;
  int buffer18 [4];

  ((Callback3V)(*(uint64_t *)(*(int64_t *)**(uint64_t **)(argument1 + 8) + 0x20)))((uint64_t)((int64_t *)**(uint64_t **)(argument1 + 8)), (uint64_t)(argument2), (uint64_t)(buffer18));
  value1 = *(int64_t *)(argument1 + 0x10);
  buffer18[0] = *(int *)(value1 + (int64_t)buffer18[0] * 4);
  buffer18[1] = *(uint32_t *)(value1 + (int64_t)buffer18[1] * 4);
  buffer18[2] = *(uint32_t *)(value1 + (int64_t)buffer18[2] * 4);
  return buffer18[argument3];
}
}   // namespace f4m_1415e60e0

// @f4 0x1415e6150
namespace f4m_1415e6150 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct ProviderInterface
{
    virtual void unknown000(int, int*);
    virtual void unknown008(int, int*);
    virtual void unknown010(int, int*);
    virtual void unknown018(int, int*);
    virtual void unknown020(int, int*);
};

struct GeometryProvider
{
    ProviderInterface* provider;
    uint8_t unknown008[8];
};

struct VMap
{
    int* data;
    uint8_t unknown008[8];
};

struct BuildGeometryProvider
{
    uint8_t unknown000[8];
    GeometryProvider* provider;
    VMap vMap;
    uint8_t unknown020[0x18];
};

void FUN_1415e6150(const BuildGeometryProvider* object, int ti, int* indices)
{
    object->provider->provider->unknown020(ti, indices);
    indices[0] = object->vMap.data[indices[0]];
    indices[1] = object->vMap.data[indices[1]];
    indices[2] = object->vMap.data[indices[2]];
}
}   // namespace f4m_1415e6150

// @f4 0x1415e62f0
namespace f4m_1415e62f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};


void* FUN_1415e62f0(Object* apArg1)
{
    return &apArg1->m60->m10;
}
}   // namespace f4m_1415e62f0

// @f4 0x1415e6300
namespace f4m_1415e6300 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};


void* FUN_1415e6300(Object* apArg1)
{
    return &apArg1->m60->m10;
}
}   // namespace f4m_1415e6300

// @f4 0x1415e6310
namespace f4m_1415e6310 {
// src: PC_PDB_2019 0x1415e6310

extern "C" int DAT_142dcc0f0[4];

struct Section_1415e6310 {
    uint8_t f0[0x50];
    uint32_t f50;
    uint8_t f54[0xc];
};

struct Quad_1415e6310 {
    uint8_t b[4];
};

struct Mesh_1415e6310 {
    uint8_t f0[0x40];
    Section_1415e6310* sections;
    int32_t numSections;
    uint32_t f4c;
    Quad_1415e6310* data;
};

uint32_t __cdecl f4_1415e6310(const Mesh_1415e6310* self, uint32_t key) {
    int secIdx = static_cast<int>(key >> 8);
    int quadIdx = static_cast<int>((key >> 1) & 0x7f);
    int triIdx = static_cast<int>(key & 1);

    uint32_t info = self->sections[secIdx].f50;
    const Quad_1415e6310& q = self->data[static_cast<int>(info >> 8) + quadIdx];
    int b1 = q.b[1];
    int b3 = q.b[3];
    int b2 = q.b[2];

    int type;
    if (b3 == b2) {
        type = (b2 == b1) ? 3 : 1;
    } else if (q.b[0] == 0xde && b1 == 0xad && b2 == 0xde && b3 == b1) {
        type = 0;
    } else {
        type = 2;
    }

    int count = DAT_142dcc0f0[type];
    if (triIdx++ >= count - 1) {
        ++quadIdx;
        triIdx = 0;
        if (quadIdx >= static_cast<int>(info & 0xff)) {
            ++secIdx;
            quadIdx = 0;
            if (secIdx >= self->numSections) {
                return 0xffffffffu;
            }
        }
    }
    return (secIdx >= 0) ? static_cast<uint32_t>((secIdx << 8) | (quadIdx << 1) | triIdx) : 0xffffffffu;
}
}   // namespace f4m_1415e6310

// @f4 0x1415e6460
namespace f4m_1415e6460 {
namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		static void unpack(const hkAabb& parent, const Codec3Axis& codec, hkAabb& aabbOut);

		int getRightOffset() const { return m_data & 0xfe; }

		unsigned char m_xyz[3];
		unsigned char m_data;
	};

	class DynamicStorage4
	{
	public:
		Codec3Axis* m_nodes;
	};

	template <typename STORAGE> class Tree : public STORAGE
	{
	public:
		void getNodeAabb(int node, hkAabb& aabb) const;

		hkAabb m_domain;
	};

	// Walk the tree from the root to the requested node, narrowing the box at each step.
	// src: PC_PDB_2019 0x1415e6460
	template <typename STORAGE> void Tree<STORAGE>::getNodeAabb(int node, hkAabb& aabb) const
	{
		hkAabb currentAabb = m_domain;
		int currentNode = 0;
		if (node != 0)
		{
			do
			{
				hkAabb childAabb;
				int childrenIndex[2];
				childrenIndex[0] = currentNode + 1;
				childrenIndex[1] = currentNode + this->m_nodes[currentNode].getRightOffset();
				int nextNode = childrenIndex[node >= childrenIndex[1] ? 1 : 0];
				Codec3Axis::unpack(currentAabb, this->m_nodes[nextNode], childAabb);
				currentNode = nextNode;
				currentAabb = childAabb;
			} while (currentNode != node);
			aabb = currentAabb;
		}
		else
		{
			aabb = currentAabb;
		}
	}

	template class Tree<DynamicStorage4>;
}
}   // namespace f4m_1415e6460

// @f4 0x1415e6630
namespace f4m_1415e6630 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
};


void FUN_1415e6630(Object* apArg1)
{
    apArg1->m8->m0->vf1();
}
}   // namespace f4m_1415e6630

// @f4 0x1415e6640
namespace f4m_1415e6640 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
};


void FUN_1415e6640(Object* apArg1)
{
    apArg1->m0->vf1();
}
}   // namespace f4m_1415e6640

// @f4 0x1415e6650
namespace f4m_1415e6650 {
struct Table_1415e6650
{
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
    uint32_t* entries;   
};

uint32_t* FUN_1415e6650(Table_1415e6650* table, int index)
{
    return table->entries + index;
}
}   // namespace f4m_1415e6650

// @f4 0x1415e6700
namespace f4m_1415e6700 {
struct Object_1415e6700
{
    uint16_t id;                    
    uint8_t low;                    
    uint8_t span;                   
};

struct Meta_1415e6700
{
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
    uint32_t unk50;                 
    uint8_t count;                  
};

struct Context_1415e6700
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
    uint64_t unk40;                 
    Meta_1415e6700* meta;           
    uint64_t unk50;                 
    uint64_t unk58;                 
    uint64_t unk60;                 
    uint64_t unk68;                 
    Object_1415e6700* entries;       
};

uint16_t* FUN_1415e6700(Context_1415e6700* context, uint16_t* out, int value)
{
    int lower = 0;
    Meta_1415e6700* meta = context->meta;
    Object_1415e6700* found = 0;
    uint8_t count = meta->count;
    int upper = (int)count - 1;
    Object_1415e6700* entries = context->entries;
    int remaining = upper - lower + 1;

    if (remaining > 4)
    {
        do
        {
            int mid = (upper + lower) >> 1;
            Object_1415e6700* entry = &entries[mid];
            int diff = value - entries[mid].low;
            if (diff >= 0)
            {
                if (diff < entry->span)
                {
                    found = &entries[mid];
                    goto tail;
                }
                lower = mid + 1;
            }
            else
            {
                upper = mid;
            }
            remaining = upper - lower + 1;
        } while (remaining > 4);
    }

    {
        Object_1415e6700* entry = &entries[lower];
        for (int index = 0; index < remaining; ++index)
        {
            int diff = value - entry->low;
            if (0 <= diff && diff < entry->span)
            {
                found = entry;
                break;
            }
            ++entry;
        }
    }

tail:
    *out = found->id;
    return out;
}
}   // namespace f4m_1415e6700

// @f4 0x1415e6990
namespace f4m_1415e6990 {
struct Quad_1415e6990 {
    uint8_t bytes[4];   
};

struct Extra_1415e6990 {
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint64_t unk30;   
    uint64_t unk38;   
    uint64_t unk40;   
    uint32_t base;    
};

struct Object_1415e6990 {
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
    Extra_1415e6990* extra;         
    uint64_t unk48;                 
    const Quad_1415e6990* records;  
    uint64_t unk58;                 
    uint64_t unk60;                 
    const uint16_t* table;          
    uint64_t unk70;                 
    int32_t threshold;              
    uint32_t slide;                 
};

void FUN_1415e6990(Object_1415e6990* obj, int index, uint32_t* out)
{
    const Quad_1415e6990* record = &obj->records[index];
    uint32_t slide = (uint32_t)obj->slide << 16;
    uint32_t base = (uint32_t)obj->extra->base << 16;

    for (int i = 0; i < 4; ++i) {
        uint32_t c = record->bytes[i];
        if ((int32_t)c >= obj->threshold)
            out[i] = (uint32_t)obj->table[c] + base;
        else
            out[i] = c + slide;
    }
}
}   // namespace f4m_1415e6990
