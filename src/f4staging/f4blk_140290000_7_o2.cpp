// src/f4staging/f4blk_140290000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <float.h>

// @f4 0x140297000
namespace f4m_140297000 {
struct S {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint8_t flag;
    char pad19[3];
    uint32_t f1c;
    uint32_t f20;
    uint32_t f24;
    uint32_t f28;
    uint32_t f2c;
    uint32_t f30;
};

S* FUN_140297000(S* self, uint8_t v)
{
    self->flag = v;
    self->f2c = 0x400;
    self->f30 = 0;
    self->a = 0;
    self->b = 0;
    self->c = 0;
    S* result = self;
    self->f20 = 0x7f7fffff;
    self->f1c = 0x7f7fffff;
    self->f28 = 0xff7fffff;
    self->f24 = 0xff7fffff;
    return result;
}
}   // namespace f4m_140297000

// @f4 0x140297040
namespace f4m_140297040 {
struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state);  // one-time singleton setup
	void Deallocate(void* a_block, bool a_aligned);

	static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;  // the MemoryManager singleton
extern int32_t DAT_1438cce00;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
	return DAT_1438cc980;
}

// src: reasoned - tears down the owner: clears it, frees the buffer at +0x10, then finishes the base teardown.
struct BufferOwner
{
	void FUN_1402977f0();
	void FUN_140298c60();
	void FUN_140297040();

	uint64_t unk00;   // 00
	uint64_t unk08;   // 08
	void*    buffer;  // 10
};

void BufferOwner::FUN_140297040()
{
	FUN_1402977f0();
	void* block = buffer;
	if (block)
		MemoryManager::GetSingleton().Deallocate(block, false);
	FUN_140298c60();
}
}   // namespace f4m_140297040

// @f4 0x1402972c0
namespace f4m_1402972c0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402972c0 {
    uint8_t unknown0[44];
    int value;
};

// Reads the value through argument 1.
int FUN_1402972c0(Owner_1402972c0* p) { return p->value; }
}   // namespace f4m_1402972c0

// @f4 0x1402972d0
namespace f4m_1402972d0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1402972d0 {
    uint8_t unknown0[44];
    int value;
};

// Stores the incoming value into the object's field.
void FUN_1402972d0(Owner_1402972d0* p, int value) { p->value = value; }
}   // namespace f4m_1402972d0

// @f4 0x140297670
namespace f4m_140297670 {
// src: PC_PDB_2019 0x140297670
struct NiPoint2{float x,y;};class TESRegionPoint{public:NiPoint2 Point;};
extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void FUN_141b0f2e0(void*,bool);};extern Heap DAT_1438cc980;
void FUN_140298fc0(BSSimpleList<TESRegionPoint*>*,bool,bool);void FUN_140003110(void*);
class TESRegionPointList:public BSSimpleList<TESRegionPoint*>{public:void*pLastScaleResult;bool bOwnsPointMemory;NiPoint2 Minimums,Maximums;unsigned iDistanceInsideAtMax,iCount;TESRegionPoint*FUN_140297a40(TESRegionPoint*,float);bool RemoveRPL(TESRegionPoint*,float);};
bool TESRegionPointList::RemoveRPL(TESRegionPoint*apPoint,float afMaxDelta){if(!apPoint)return false;BSSimpleList<TESRegionPoint*>*found=this;while(found){if(found->m_item==apPoint)break;found=found->m_pkNext;}if(!found)apPoint=FUN_140297a40(apPoint,afMaxDelta);if(!apPoint)return false;
BSSimpleList<TESRegionPoint*>*next=m_pkNext;if(next||m_item){BSSimpleList<TESRegionPoint*>*current=this;BSSimpleList<TESRegionPoint*>*previous=current;while(current){if(current->m_item==apPoint)break;previous=current;current=current->m_pkNext;}if(current){if(current==this){if(next){m_pkNext=next->m_pkNext;m_item=next->m_item;next->m_pkNext=0;FUN_140298fc0(next,false,false);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(next,false);}else m_item=0;}else{previous->m_pkNext=current->m_pkNext;current->m_pkNext=0;FUN_140298fc0(current,false,false);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(current,false);}}}
--iCount;if(bOwnsPointMemory)FUN_140003110(apPoint);Minimums.x=Minimums.y=FLT_MAX;Maximums.x=Maximums.y=-FLT_MAX;return true;}
}   // namespace f4m_140297670

// @f4 0x1402977f0
namespace f4m_1402977f0 {
extern "C" void FUN_140298fc0(void* self, void* a, void* b);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_1402977f0 {
    void* unk00;
    void* unk08;
    uint8_t unk10[8];
    uint8_t unk18;
    uint8_t unk19[3];
    float unk1c;
    float unk20;
    float unk24;
    float unk28;
    uint8_t unk2c[4];
    uint32_t unk30;
};

extern "C" void FUN_1402977f0(Cls_1402977f0* self)
{
    if (self->unk30 > 0) {
        do {
            void* rdi = self->unk08;
            void* rsi = self->unk00;
            if (rdi != nullptr) {
                void* rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 8);
                self->unk08 = rax;
                void* rax2 = *reinterpret_cast<void**>(rdi);
                self->unk00 = rax2;
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 8) = nullptr;
                FUN_140298fc0(rdi, nullptr, nullptr);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, rdi, false);
            } else {
                self->unk00 = nullptr;
            }
            --self->unk30;
            if (rsi != nullptr && self->unk18 != 0) {
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, rsi, false);
            }
        } while (self->unk30 > 0);
    }
    self->unk30 = 0;
    self->unk20 = 3.402823466e+38f;
    self->unk1c = 3.402823466e+38f;
    self->unk28 = -3.402823466e+38f;
    self->unk24 = -3.402823466e+38f;
}
}   // namespace f4m_1402977f0

// @f4 0x140297ae0
namespace f4m_140297ae0 {
struct S {
    char pad00[0x1c];
    uint32_t f1c;
    uint32_t f20;
    uint32_t f24;
    uint32_t f28;
};

void FUN_140297ae0(S* self)
{
    self->f20 = 0x7f7fffff;
    self->f1c = 0x7f7fffff;
    self->f28 = 0xff7fffff;
    self->f24 = 0xff7fffff;
}
}   // namespace f4m_140297ae0

// @f4 0x140297b10
namespace f4m_140297b10 {
extern float DAT_142c48d68;

struct Node {
    float x;
    float y;
};

struct List {
    Node* data;
    List* next;
    char pad0c[0xc];
    float bound;
};

float FUN_140297b10(List* self)
{
    float m = DAT_142c48d68;
    float b = self->bound;
    if (!(b >= m))
        return b;
    List* it = self;
    while (it) {
        Node* n = it->data;
        if (!n)
            break;
        float v = n->x;
        if (!(v >= m))
            m = v;
        it = it->next;
    }
    return m;
}
}   // namespace f4m_140297b10

// @f4 0x140297b50
namespace f4m_140297b50 {
extern const float DAT_142c4b1f4;
// src: reasoned cached maximum over an optional chain of scalar entries.
float GetMaximumLinkedScalar(const void *owner) {
  const uint8_t *data = static_cast<const uint8_t *>(owner);
  float maximum = DAT_142c4b1f4;
  float cached = *reinterpret_cast<const float *>(data + 0x24);
  if (cached > maximum)
    return cached;
  while (data) {
    const float *value = *reinterpret_cast<const float *const *>(data);
    if (!value)
      break;
    if (*value > maximum)
      maximum = *value;
    data = *reinterpret_cast<const uint8_t *const *>(data + 8);
  }
  return maximum;
}
}   // namespace f4m_140297b50

// @f4 0x140297b90
namespace f4m_140297b90 {
extern float DAT_142c48d68;

struct Node {
    float x;
    float y;
};

struct List {
    Node* data;
    List* next;
    char pad10[0x10];
    float bound;
};

float FUN_140297b90(List* self)
{
    float m = DAT_142c48d68;
    float b = self->bound;
    if (!(b >= m))
        return b;
    List* it = self;
    while (it) {
        Node* n = it->data;
        if (!n)
            break;
        float v = n->y;
        if (!(v >= m))
            m = v;
        it = it->next;
    }
    return m;
}
}   // namespace f4m_140297b90

// @f4 0x140297bd0
namespace f4m_140297bd0 {
extern float DAT_142c4b1f4;

struct Node
{
    uint8_t unknown000[4];
    float unknown004;
};

struct Object
{
    Node* unknown000;
    Object* unknown008;
    uint8_t unknown010[0x18];
    float unknown028;
};

float FUN_140297bd0(Object* object)
{
    float best = DAT_142c4b1f4;
    float value = object->unknown028;
    if (value > best)
        return value;
    Object* current = object;
    do
    {
        Node* node = current->unknown000;
        if (!node)
            break;
        float item = node->unknown004;
        if (item > best)
            best = item;
        current = current->unknown008;
    } while (current);
    return best;
}
}   // namespace f4m_140297bd0

// @f4 0x140297f70
namespace f4m_140297f70 {
// TESRegionPointList::Copy  // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

struct TESRegionPoint;

struct NiPoint2
{
    float x;
    float y;
};

struct TESRegionPointList
{
    TESRegionPoint* m_item;
    TESRegionPointList* m_pkNext;
    void* pLastScaleResult;
    bool bOwnsPointMemory;
    NiPoint2 Minimums;
    NiPoint2 Maximums;
    unsigned int iDistanceInsideAtMax;
    unsigned int iCount;
};

TESRegionPoint* FUN_140296ab0(TESRegionPoint* apPoint, void* apUnused);
char FUN_1402972e0(TESRegionPointList* apList, TESRegionPoint* apPoint, float afMaxDelta);
void* FUN_141b0efd0(void* apBuffer, int aSize, int aAlign, bool aZero);
void FUN_141b0f2e0(void* apBuffer, void* apPtr, bool aZero);
void FUN_141b0f450(void* apBuffer, void* apFence);

TESRegionPointList* FUN_140297f70(TESRegionPointList* apSource, TESRegionPointList* apCopyInto)
{
    TESRegionPointList* destination = apCopyInto;
    if (apCopyInto == nullptr)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        TESRegionPointList* allocated = (TESRegionPointList*)FUN_141b0efd0(DAT_1438cc980, 0x38, 0, false);
        if (allocated != nullptr)
        {
            destination = allocated;
            bool ownsMemory = apSource->bOwnsPointMemory;
            destination->m_item = nullptr;
            destination->m_pkNext = nullptr;
            destination->iDistanceInsideAtMax = 0x400;
            destination->iCount = 0;
            destination->Minimums.y = FLT_MAX;
            destination->Minimums.x = FLT_MAX;
            destination->bOwnsPointMemory = ownsMemory;
            destination->Maximums.y = -FLT_MAX;
            destination->Maximums.x = -FLT_MAX;
            destination->pLastScaleResult = nullptr;
        }
        else
        {
            destination = nullptr;
        }
    }
    for (TESRegionPointList* current = apSource; current != nullptr; current = current->m_pkNext)
    {
        if (destination->bOwnsPointMemory)
        {
            TESRegionPoint* copied = FUN_140296ab0(current->m_item, nullptr);
            if (!FUN_1402972e0(destination, copied, 0.0f))
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(DAT_1438cc980, copied, false);
            }
        }
        else
        {
            FUN_1402972e0(destination, current->m_item, 0.0f);
        }
    }
    return destination;
}
}   // namespace f4m_140297f70
