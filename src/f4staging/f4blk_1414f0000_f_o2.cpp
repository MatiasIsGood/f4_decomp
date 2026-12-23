// src/f4staging/f4blk_1414f0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstddef>

// @f4 0x1414ff0a0
namespace f4m_1414ff0a0 {
class hknpCompressedHeightFieldShape {
public:
    void getQuadInfoAt(int x, int z, hkVector4f* heightsOut, hkUint16* infoOut, hkBool32* flipOut) const;

    __forceinline int index(int x, int z) const
    {
        int cx = hkMath::clamp(x, 0, m_numX);
        int cz = hkMath::clamp(z, 0, m_numZ);
        return cz * (m_numX + 1) + cx;
    }

    __forceinline float toFloat(hkUint16 h) const
    {
        return float(h) * m_scale + m_offset;
    }

    char m_pad0[0xa0];
    int m_numX;
    int m_numZ;
    char m_pad1[0x48];
    hkArray<hkUint16> m_heights;
    hkArray<hkUint16> m_shapeTags;
    hkBool m_triangleFlip;
    float m_offset;
    float m_scale;
};

// src: PC_PDB_2019 0x1414ff0a0
void hknpCompressedHeightFieldShape::getQuadInfoAt(int x, int z, hkVector4f* heightsOut, hkUint16* infoOut, hkBool32* flipOut) const
{
    *flipOut = m_triangleFlip;
    if (m_shapeTags.isEmpty()) {
        *infoOut = 0xffff;
    } else {
        *infoOut = m_shapeTags[index(x, z)];
    }
    const int x1 = x + 1;
    const int z1 = z + 1;
    hkUint16 h11 = m_heights[index(x1, z1)];
    hkUint16 h01 = m_heights[index(x, z + 1)];
    hkUint16 h10 = m_heights[index(x + 1, z)];
    hkUint16 h00 = m_heights[index(x, z)];
    heightsOut->set(toFloat(h00), toFloat(h10), toFloat(h01), toFloat(h11));
}
}   // namespace f4m_1414ff0a0

// @f4 0x1414ff2d0
namespace f4m_1414ff2d0 {
struct Obj_1414ff2d0
{
    int FUN_1414ff2d0();
};

int Obj_1414ff2d0::FUN_1414ff2d0()
{
    return 0xa;
}
}   // namespace f4m_1414ff2d0

// @f4 0x1414ff2e0
namespace f4m_1414ff2e0 {
// src: reasoned layout: a count at +8
struct Counted_1414ff2e0 {
    void* unk00;  // 00
    int count;    // 08
};

// src: reasoned; writes whether the count is zero to *result and returns result. Name unknown.
bool* FUN_1414ff2e0(const Counted_1414ff2e0* object, bool* result)
{
    *result = object->count == 0;
    return result;
}
}   // namespace f4m_1414ff2e0

// @f4 0x1414ff2f0
namespace f4m_1414ff2f0 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult FUN_1414d7140(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator DAT_14382a4d0;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Sets the item count, growing the block when needed.  src: modding community (Buffout 4 PDB)
template <>
void hkArray<uint16_t, hkContainerHeapAllocator>::setSize(int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        hkArrayUtil::FUN_1414d7140(hkContainerHeapAllocator::get(), this, newCapacity, sizeof(uint16_t));
    }
    m_size = n;
}
}   // namespace f4m_1414ff2f0

// @f4 0x1414ff350
namespace f4m_1414ff350 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
	unsigned __int64 u18;
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned int u30;
	char pad34[0x4];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
	unsigned int u4c;
};



Object* FUN_1414ff350(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3, void*, unsigned int auiArg5, unsigned __int64 auiArg6, unsigned int auiArg7, unsigned __int64 auiArg8, unsigned int auiArg9, unsigned __int64 auiArg10, unsigned __int64 auiArg11, unsigned int auiArg12, unsigned int auiArg13)
{
	apThis->u0 = auiArg1;
	apThis->u8 = auiArg2;
	apThis->u14 = (unsigned int)auiArg5;
	apThis->u10 = (unsigned int)auiArg3;
	apThis->u18 = auiArg6;
	apThis->u20 = (unsigned int)auiArg7;
	apThis->u28 = auiArg8;
	apThis->u30 = (unsigned int)auiArg9;
	apThis->u38 = auiArg10;
	apThis->u40 = auiArg11;
	apThis->u48 = (unsigned int)auiArg12;
	apThis->u4c = (unsigned int)auiArg13;
	return apThis;
}
}   // namespace f4m_1414ff350

// @f4 0x1414ff3b0
namespace f4m_1414ff3b0 {
__int64 FUN_1414ff3b0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1414ff3b0

// @f4 0x1414ff3c0
namespace f4m_1414ff3c0 {
class hkClass;
const char* FUN_1414ff3b0(const hkClass* descriptor);
int FUN_141654840(const char* left, const char* right);

class hkClass
{
public:
    bool FUN_1414ff3c0(const hkClass* other) const;
};

bool hkClass::FUN_1414ff3c0(const hkClass* other) const
{
    if (!other)
        return false;
    return (this == other ||
        FUN_141654840(FUN_1414ff3b0(this), FUN_1414ff3b0(other)) == 0) ? 1 : 0;
}
}   // namespace f4m_1414ff3c0

// @f4 0x1414ff420
namespace f4m_1414ff420 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1414ff420(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1414ff420

// @f4 0x1414ff430
namespace f4m_1414ff430 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1414ff430(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1414ff430

// @f4 0x1414ff440
namespace f4m_1414ff440 {
struct Node_1414ff440
{
    void* pad00;
    Node_1414ff440* next;   // 0x08
};

int FUN_1414ff440(Node_1414ff440* node)
{
    int count = 0;
    while (node)
    {
        node = node->next;
        ++count;
    }
    return count;
}
}   // namespace f4m_1414ff440

// @f4 0x1414ff470
namespace f4m_1414ff470 {
extern "C" void* FUN_1414ff3b0(void* self);
extern "C" int FUN_141654840(void* a, void* b);
extern "C" void* FUN_1414ff420(void* self);

extern "C" uint8_t* FUN_1414ff470(void* a, uint8_t* out, void* b)
{
    void* rbx = b;
    if (rbx != nullptr) {
        do {
            void* rdi = FUN_1414ff3b0(a);
            void* rax = FUN_1414ff3b0(rbx);
            if (FUN_141654840(rax, rdi) == 0) {
                *out = 1;
                return out;
            }
            rbx = FUN_1414ff420(rbx);
        } while (rbx != nullptr);
    }
    *out = 0;
    return out;
}
}   // namespace f4m_1414ff470

// @f4 0x1414ff500
namespace f4m_1414ff500 {
// src: reasoned layout: a chain of nodes linked at +8, each counting at +0x14
struct Node_1414ff500 {
    void* unk00;            // 00
    Node_1414ff500* next;   // 08
    int unk10;              // 10
    int count;              // 14
};

// src: reasoned; sums the +0x14 counts of the node and every node after it. Name unknown.
int FUN_1414ff500(const Node_1414ff500* node)
{
    const Node_1414ff500* n = node->next;
    int total = node->count;
    for (; n; n = n->next) {
        total += n->count;
    }
    return total;
}
}   // namespace f4m_1414ff500

// @f4 0x1414ff530
namespace f4m_1414ff530 {
// src: reasoned; a stub that reports no value.
int FUN_1414ff530()
{
    return 0;
}
}   // namespace f4m_1414ff530

// @f4 0x1414ff540
namespace f4m_1414ff540 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
};
int FUN_1414ff540(const UnknownRecord* record)
{
    return record->unk14;
}
}   // namespace f4m_1414ff540

// @f4 0x1414ff550
namespace f4m_1414ff550 {
// hkClass::getEnum - look up an enum by its index in the class hierarchy.
// Enum indices run from the most derived class down the parent chain, so the index is
// reduced by each class' declared-enum count until it lands inside one class' table.
// src: PC_PDB_2019 0x1414ff550

class hkClassEnum {
public:
    const char* m_name;
    const void* m_items;
    int m_numItems;
    void* m_attributes;
    unsigned int m_flags;
};

class hkClassMember;
class hkCustomAttributes;

class hkClass {
public:
    const char* m_name;
    const hkClass* m_parent;
    int m_objectSize;
    int m_numImplementedInterfaces;
    const hkClassEnum* m_declaredEnums;
    int m_numDeclaredEnums;
    const hkClassMember* m_declaredMembers;
    int m_numDeclaredMembers;
    const void* m_defaults;
    const hkCustomAttributes* m_attributes;
    unsigned int m_flags;
    int m_describedVersion;

    int getNumEnums() const;
    const hkClassEnum& getEnum(int enumIndex) const;
};

const hkClassEnum& hkClass::getEnum(int enumIndex) const {
    const hkClass* pClass = this;
    int iRemaining = enumIndex - getNumEnums();
    while (pClass != NULL) {
        iRemaining += pClass->m_numDeclaredEnums;
        if (iRemaining >= 0) {
            return pClass->m_declaredEnums[iRemaining];
        }
        pClass = pClass->m_parent;
    }
    return m_declaredEnums[0];
}
}   // namespace f4m_1414ff550

// @f4 0x1414ff5c0
namespace f4m_1414ff5c0 {
extern "C" int FUN_1414ff640(void* self);
extern "C" void* FUN_1414ff550(void* self, int index);
extern "C" int FUN_141654840(void* a, void* b);

extern "C" void* FUN_1414ff5c0(void* self, void* key)
{
    int index = 0;
    if (FUN_1414ff640(self) > 0) {
        do {
            void* elem = FUN_1414ff550(self, index);
            if (FUN_141654840(*(void**)elem, key) == 0) {
                return elem;
            }
            ++index;
        } while (index < FUN_1414ff640(self));
    }
    return nullptr;
}
}   // namespace f4m_1414ff5c0

// @f4 0x1414ff640
namespace f4m_1414ff640 {
// src: reasoned layout: a chain of nodes linked at +8, each counting at +0x20
struct Node_1414ff640 {
    void* unk00;            // 00
    Node_1414ff640* next;   // 08
    void* unk10;            // 10
    void* unk18;            // 18
    int count;              // 20
};

// src: reasoned; sums the +0x20 counts of the node and every node after it. Name unknown.
int FUN_1414ff640(const Node_1414ff640* node)
{
    const Node_1414ff640* n = node->next;
    int total = node->count;
    for (; n; n = n->next) {
        total += n->count;
    }
    return total;
}
}   // namespace f4m_1414ff640

// @f4 0x1414ff670
namespace f4m_1414ff670 {
// src: reasoned; a 40-byte element
struct Element_1414ff670 {
    void* unk[5];
};

// src: reasoned layout: an element array pointer at +0x18
struct Table_1414ff670 {
    void* unk00;                  // 00
    void* unk08;                  // 08
    void* unk10;                  // 10
    Element_1414ff670* elements;  // 18
};

// src: reasoned; address of element i. Name unknown.
Element_1414ff670* FUN_1414ff670(const Table_1414ff670* table, int i)
{
    return &table->elements[i];
}
}   // namespace f4m_1414ff670

// @f4 0x1414ff690
namespace f4m_1414ff690 {
extern "C" int FUN_1414ff710(void* self);
extern "C" void* FUN_1414ff670(void* self, int index);
extern "C" int FUN_141654840(void* a, void* b);

extern "C" void* FUN_1414ff690(void* self, void* key)
{
    int index = 0;
    if (FUN_1414ff710(self) > 0) {
        do {
            void* elem = FUN_1414ff670(self, index);
            if (FUN_141654840(*(void**)elem, key) == 0) {
                return elem;
            }
            ++index;
        } while (index < FUN_1414ff710(self));
    }
    return nullptr;
}
}   // namespace f4m_1414ff690

// @f4 0x1414ff710
namespace f4m_1414ff710 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
};
int FUN_1414ff710(const UnknownRecord* record)
{
    return record->unk20;
}
}   // namespace f4m_1414ff710

// @f4 0x1414ff720
namespace f4m_1414ff720 {
extern "C" int FUN_1414ff920(void* self);

struct Cls_1414ff720 {
    uint8_t unk00[8];
    Cls_1414ff720* unk08;
    uint8_t unk10[0x18];
    void* unk28;
    uint8_t unk30[0x8];
    int unk38;
};

extern "C" void* FUN_1414ff720(Cls_1414ff720* self, int index)
{
    Cls_1414ff720* node = self;
    int diff = index - FUN_1414ff920(self);
    if (node != nullptr) {
        do {
            diff += *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(node) + 0x30);
            if (diff >= 0) {
                return static_cast<uint8_t*>(node->unk28) + static_cast<int64_t>(diff) * 40;
            }
            node = node->unk08;
        } while (node != nullptr);
    }
    return self->unk28;
}
}   // namespace f4m_1414ff720

// @f4 0x1414ff790
namespace f4m_1414ff790 {
void FUN_1414ff720();

void FUN_1414ff790(void)
{
    FUN_1414ff720();
    return;
}
}   // namespace f4m_1414ff790

// @f4 0x1414ff7a0
namespace f4m_1414ff7a0 {
extern "C" int FUN_1414ff920(void* self);
extern "C" void* FUN_1414ff720(void* self, int index);
extern "C" int FUN_141654840(void* a, void* b);

extern "C" void* FUN_1414ff7a0(void* self, void* key)
{
    int index = 0;
    if (FUN_1414ff920(self) > 0) {
        do {
            void* elem = FUN_1414ff720(self, index);
            if (FUN_141654840(*(void**)elem, key) == 0) {
                return elem;
            }
            ++index;
        } while (index < FUN_1414ff920(self));
    }
    return nullptr;
}
}   // namespace f4m_1414ff7a0

// @f4 0x1414ff820
namespace f4m_1414ff820 {
// Stand-in for the owning list and one of its 40-byte string entries. The entry's
// name pointer is the only field this lookup reads.
struct NameList;
struct NameListEntry {
    const char* name;
};

extern "C" int FUN_1414ff920(NameList* list);
extern "C" NameListEntry* FUN_1414ff720(NameList* list, int index);
extern "C" int FUN_141654840(const char* a, const char* b);

// Returns the first index whose entry name equals `name`, or -1 when none matches.
int FUN_1414ff820(NameList* list, const char* name)
{
    int index = 0;
    int count = FUN_1414ff920(list);
    if (count > 0) {
        do {
            NameListEntry* entry = FUN_1414ff720(list, index);
            if (FUN_141654840(entry->name, name) == 0)
                return index;
            ++index;
            count = FUN_1414ff920(list);
        } while (index < count);
    }
    return -1;
}
}   // namespace f4m_1414ff820

// @f4 0x1414ff8a0
namespace f4m_1414ff8a0 {
extern "C" int FUN_1414ff920(void* self);
extern "C" void* FUN_1414ff720(void* self, uint32_t index);
extern "C" int FUN_141654880(void* a, void* b);

extern "C" int FUN_1414ff8a0(void* self, void* key)
{
    int32_t i = 0;
    int32_t count = FUN_1414ff920(self);
    if (count > 0) {
        do {
            void* elem = FUN_1414ff720(self, (uint32_t)i);
            if (FUN_141654880(*(void**)elem, key) == 0) {
                return i;
            }
            ++i;
        } while (i < FUN_1414ff920(self));
    }
    return -1;
}
}   // namespace f4m_1414ff8a0

// @f4 0x1414ff920
namespace f4m_1414ff920 {
// src: reasoned layout: a chain of nodes linked at +8, each counting at +0x30
struct Node_1414ff920 {
    void* unk00;            // 00
    Node_1414ff920* next;   // 08
    void* unk10;            // 10
    void* unk18;            // 18
    void* unk20;            // 20
    void* unk28;            // 28
    int count;              // 30
};

// src: reasoned; sums the +0x30 counts of the node and every node after it. Name unknown.
int FUN_1414ff920(const Node_1414ff920* node)
{
    const Node_1414ff920* n = node->next;
    int total = node->count;
    for (; n; n = n->next) {
        total += n->count;
    }
    return total;
}
}   // namespace f4m_1414ff920

// @f4 0x1414ff950
namespace f4m_1414ff950 {
// src: reasoned; a 40-byte element
struct Element_1414ff950 {
    void* unk[5];
};

// src: reasoned layout: an element array pointer at +0x28
struct Table_1414ff950 {
    void* unk00;                  // 00
    void* unk08;                  // 08
    void* unk10;                  // 10
    void* unk18;                  // 18
    void* unk20;                  // 20
    Element_1414ff950* elements;  // 28
};

// src: reasoned; address of element i. Name unknown.
Element_1414ff950* FUN_1414ff950(const Table_1414ff950* table, int i)
{
    return &table->elements[i];
}
}   // namespace f4m_1414ff950

// @f4 0x1414ff970
namespace f4m_1414ff970 {
extern "C" int FUN_1414ffa70(void* self);
extern "C" void* FUN_1414ff950(void* self, int index);
extern "C" int FUN_141654840(void* a, void* b);

extern "C" void* FUN_1414ff970(void* self, void* key)
{
    int index = 0;
    if (FUN_1414ffa70(self) > 0) {
        do {
            void* elem = FUN_1414ff950(self, index);
            if (FUN_141654840(*(void**)elem, key) == 0) {
                return elem;
            }
            ++index;
        } while (index < FUN_1414ffa70(self));
    }
    return nullptr;
}
}   // namespace f4m_1414ff970

// @f4 0x1414ff9f0
namespace f4m_1414ff9f0 {
extern "C" int FUN_1414ffa70(void* self);
extern "C" void* FUN_1414ff950(void* self, uint32_t index);
extern "C" int FUN_141654840(void* a, void* b);

extern "C" int FUN_1414ff9f0(void* self, void* key)
{
    int32_t i = 0;
    int32_t count = FUN_1414ffa70(self);
    if (count > 0) {
        do {
            void* elem = FUN_1414ff950(self, (uint32_t)i);
            if (FUN_141654840(*(void**)elem, key) == 0) {
                return i;
            }
            ++i;
        } while (i < FUN_1414ffa70(self));
    }
    return -1;
}
}   // namespace f4m_1414ff9f0

// @f4 0x1414ffa70
namespace f4m_1414ffa70 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int FUN_1414ffa70(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace f4m_1414ffa70

// @f4 0x1414ffa80
namespace f4m_1414ffa80 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int FUN_1414ffa80(const UnknownRecord* record)
{
    return record->unk10;
}
}   // namespace f4m_1414ffa80

// @f4 0x1414ffa90
namespace f4m_1414ffa90 {
struct Object_1414ffa90
{
    uint8_t unk00[0x10];
    uint32_t value; // 0x10
};

// Sets the 32-bit field at offset 0x10.
void FUN_1414ffa90(Object_1414ffa90* object, uint32_t value)
{
    object->value = value;
}
}   // namespace f4m_1414ffa90

// @f4 0x1414ffaa0
namespace f4m_1414ffaa0 {
extern "C" void* FUN_1414ff420(void* self);

struct Node_1414ffaa0 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" uint8_t* FUN_1414ffaa0(Node_1414ffaa0* self, uint8_t* out)
{
    Node_1414ffaa0* node = reinterpret_cast<Node_1414ffaa0*>(FUN_1414ff420(self));
    if (node != nullptr) {
        do {
            self = node;
            node = reinterpret_cast<Node_1414ffaa0*>(FUN_1414ff420(node));
        } while (node != nullptr);
    }
    *out = (self->unk14 != 0) ? 1 : 0;
    return out;
}
}   // namespace f4m_1414ffaa0

// @f4 0x1414ffaf0
namespace f4m_1414ffaf0 {
struct Object;

struct Object
{
    int m0; // +0x0
};

Object* FUN_1415002c0(void*, void*, int, void*, void*);

unsigned int FUN_1414ffaf0(void* apThis, int memberIndex)
{
    __int64 tmp;
    unsigned char tmp2[12];
    int tmp3;
    return ((FUN_1415002c0(apThis, &tmp3, memberIndex, tmp2, &tmp))->m0 == 0);
}
}   // namespace f4m_1414ffaf0

// @f4 0x1414ffb30
namespace f4m_1414ffb30 {
struct Owner_1414ffb30
{
    char pad00[0x38];
    uint32_t* values;       // 0x38

    int FUN_1414ffb30(int index);
};

int Owner_1414ffb30::FUN_1414ffb30(int index)
{
    if (values)
    {
        uint32_t v = values[index];
        if (((v + 0x80000000) & 0x80000000) != 0 || v == 0xfffffffe)
            return 1;
    }
    return 0;
}
}   // namespace f4m_1414ffb30

// @f4 0x1414ffb60
namespace f4m_1414ffb60 {
class Sink_1414ffb60
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void Put(void* object, uint32_t value);     // 0x28
};

void FUN_1415002c0(void* self, int* result, uint32_t arg, void** first, void** second);
uint32_t FUN_1417c4730(void* object);

int* FUN_1414ffb60(void* self, int* result, uint32_t arg, Sink_1414ffb60* sink)
{
    void* first = 0;
    void* second = 0;
    FUN_1415002c0(self, result, arg, &first, &second);
    if (*result == 0)
        sink->Put(first, FUN_1417c4730(second));
    return result;
}
}   // namespace f4m_1414ffb60

// @f4 0x1414ffbd0
namespace f4m_1414ffbd0 {
struct MemberDescriptor;
struct MemberTable;

enum LookupStatus
{
    MemberFound,
    MemberMissing
};

LookupStatus* FUN_1415002c0(MemberTable* table, LookupStatus* status, int32_t index,
                          const char** name, const MemberDescriptor** descriptor);

const char* FUN_1414ffbd0(MemberTable* table, int32_t index)
{
    LookupStatus status;
    const char* name = 0;
    const MemberDescriptor* descriptor;
    FUN_1415002c0(table, &status, index, &name, &descriptor);
    return status == MemberFound ? name : 0;
}
}   // namespace f4m_1414ffbd0

// @f4 0x1414ffc20
namespace f4m_1414ffc20 {
extern const uint8_t DAT_142dbc660[];

// Field description, 0x28 bytes each.
struct FieldInfo
{
    uint8_t data[0x28];
};

uint32_t FUN_1417c4730(FieldInfo* field);

// Receives field values; slot 5 takes the value's data and its size.
struct FieldVisitor
{
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Function03();
    virtual void Function04();
    virtual void VisitField(const void* data, uint32_t size);
};

// Outcome of an operation: 0 on success.
struct OpResult
{
    int code;

    explicit OpResult(int code) : code(code) {}
};

struct FieldBlock
{
    uint8_t pad00[0x28];
    FieldInfo* fields;   // 0x28
    uint8_t pad30[8];
    int32_t* offsets;    // 0x38: per-field byte offsets from this table; -2 means default value

    OpResult FUN_1414ffc20(int index, FieldVisitor* visitor);
};

// Hands one field's data to the visitor; fails when the field has no stored value.
OpResult FieldBlock::FUN_1414ffc20(int index, FieldVisitor* visitor)
{
    if (offsets)
    {
        int32_t offset = offsets[index];
        if (offset >= 0 || offset == -2)
        {
            const void* data = offset == -2 ? (const void*)DAT_142dbc660 : (const uint8_t*)offsets + offset;
            visitor->VisitField(data, FUN_1417c4730(&fields[index]));
            return OpResult(0);
        }
    }
    return OpResult(1);
}
}   // namespace f4m_1414ffc20

// @f4 0x1414ffcd0
namespace f4m_1414ffcd0 {
struct Node_1414ffcd0 {
    uint8_t unk00[0x18];                
    uint8_t type;                       
};

union OutputValue_1414ffcd0 {
    uint64_t handle;
    uint32_t number;
};

struct Output_1414ffcd0 {
    uint32_t type;                      
    uint8_t unk04[0x0c];                
    OutputValue_1414ffcd0 value;        
    uint64_t result;                    
};

struct Object_1414ffcd0 {
    uint8_t unk00[0x10];                
    uint16_t size;                      
};

extern "C" void FUN_1415002c0(void* context, int* status, void* source, uint64_t* outValue, Node_1414ffcd0** outObject);
extern "C" uint64_t FUN_1417c4cc0(Node_1414ffcd0* node);
extern "C" uint64_t FUN_1417c4cd0(Node_1414ffcd0* node);
extern "C" uint32_t FUN_1417c4d00(Node_1414ffcd0* node, uint64_t value);
extern "C" Object_1414ffcd0* FUN_1417c5180(uint32_t code);
extern "C" void FUN_1416550a0(void* out, uint64_t value, int32_t size);

int* FUN_1414ffcd0(void* context, int* status, void* source, Output_1414ffcd0* out)
{
    uint64_t value = 0;
    Node_1414ffcd0* objectOut = 0;
    int error = 0;

    FUN_1415002c0(context, status, source, &value, &objectOut);

    if (*status != error)
        return status;

    Node_1414ffcd0* object = objectOut;
    uint8_t kind = object->type;
    if (kind == 0x14) {
        uint64_t result = FUN_1417c4cc0(object);
        out->type = 0x14;
        out->value.handle = value;
        out->result = result;
    } else if (kind == 0x18) {
        uint64_t stored = FUN_1417c4cd0(object);
        uint32_t number = FUN_1417c4d00(object, value);
        out->type = 0x18;
        out->value.number = number;
        out->result = stored;
    } else {
        uint32_t code = kind;
        Object_1414ffcd0* entry = FUN_1417c5180(code);
        if (entry->size <= 0x40) {
            out->type = code;
            FUN_1416550a0(&out->value, value, (int16_t)entry->size);
        } else {
            error = 1;
        }
        *status = error;
    }

    return status;
}
}   // namespace f4m_1414ffcd0

// @f4 0x1414ffdb0
namespace f4m_1414ffdb0 {
struct LookupTable38_1414ffdb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    int32_t* entries;
};

extern uint8_t DAT_142dbc660;

void* FUN_1414ffdb0(LookupTable38_1414ffdb0* table, int index) {
    if (table->entries != 0) {
        int value = table->entries[index];
        if (value >= 0 || value == -2) {
            if (value == -2)
                return &DAT_142dbc660;
            return reinterpret_cast<char*>(table->entries) + value;
        }
    }
    return 0;
}
}   // namespace f4m_1414ffdb0

// @f4 0x1414ffdf0
namespace f4m_1414ffdf0 {
// src: PC_PDB_2019 0x1414ffdf0
// Havok/Common/Base/Reflection/hkClass.cpp (hkClass.obj)

extern "C" const char DAT_142dbc660[];   // s_defaultClassBuffer

const hkClassEnum& FUN_1417c4cd0(const hkClassMember* member);                   // hkClassMember::getEnumType
int FUN_1417c4d00(const hkClassMember* member, const void* memberAddress);         // hkClassMember::getEnumValue
void FUN_1416550a0(void* dst, const void* src, int nbytes);                       // hkString::memCpy

class hkTypedUnion
{
	public:
		struct ObjectVariant
		{
			void* m_object;
			const hkClass* m_class;
		};
		struct EnumVariant
		{
			int m_value;
			const hkClassEnum* m_enum;
		};
		union Storage
		{
			hkUint8 m_simple[64];
			ObjectVariant m_variant;
			EnumVariant m_enumVariant;
			hkQuadReal m_align;
		};

		inline hkResult setSimple(hkClassMember::Type type, const void* data);
		inline void setObject(void* object, const hkClass* klass);
		inline void setEnum(int value, const hkClassEnum* klass);

	private:
		hkEnum<hkClassMember::Type, hkInt32> m_type;
		Storage m_elem;
};

__forceinline hkResult hkTypedUnion::setSimple(hkClassMember::Type type, const void* data)
{
	const hkClassMember::TypeProperties& props = hkClassMember::getClassMemberTypeProperties(type);
	if( hkUint16(props.m_size) <= sizeof(m_elem.m_simple) )
	{
		m_type = type;
		FUN_1416550a0( m_elem.m_simple, data, props.m_size );
		return HK_SUCCESS;
	}
	return HK_FAILURE;
}

inline void hkTypedUnion::setObject(void* object, const hkClass* klass)
{
	m_type = hkClassMember::TYPE_POINTER;
	m_elem.m_variant.m_object = object;
	m_elem.m_variant.m_class = klass;
}

inline void hkTypedUnion::setEnum(int value, const hkClassEnum* klass)
{
	m_type = hkClassMember::TYPE_ENUM;
	m_elem.m_enumVariant.m_value = value;
	m_elem.m_enumVariant.m_enum = klass;
}

class hkClass
{
	public:
		const hkClassMember& getDeclaredMember(int i) const { return m_declaredMembers[i]; }
		hkBool32 hasDeclaredDefault(int declaredIndex) const;
		const void* getDeclaredDefault(int declaredIndex) const;
		hkResult getDeclaredDefault(int declaredIndex, hkTypedUnion& value) const;

	protected:
		const char* m_name;
		const hkClass* m_parent;
		int m_objectSize;
		int m_numImplementedInterfaces;
		const class hkClassEnum* m_declaredEnums;
		int m_numDeclaredEnums;
		const class hkClassMember* m_declaredMembers;
		int m_numDeclaredMembers;
		const void* m_defaults;
		const hkCustomAttributes* m_attributes;
		hkUint32 m_flags;
		int m_describedVersion;
};

inline hkBool32 hkClass::hasDeclaredDefault(int declaredIndex) const
{
	if( m_defaults )
	{
		int offset = static_cast<const int*>(m_defaults)[declaredIndex];
		return offset >= 0 || offset == hkClassMember::HK_CLASS_ZERO_DEFAULT;
	}
	return false;
}

hkResult hkClass::getDeclaredDefault(int declaredIndex, hkTypedUnion& value) const
{
	if( hasDeclaredDefault(declaredIndex) )
	{
		hkResult result = HK_SUCCESS;
		int offset = static_cast<const int*>(m_defaults)[declaredIndex];
		const void* defaultPtr = offset == hkClassMember::HK_CLASS_ZERO_DEFAULT
			? static_cast<const void*>(DAT_142dbc660)
			: static_cast<const void*>(static_cast<const char*>(m_defaults) + offset);
		const hkClassMember& mem = getDeclaredMember(declaredIndex);
		if( mem.getType() == hkClassMember::TYPE_POINTER )
		{
			value.setObject( *static_cast<void* const*>(defaultPtr), mem.getClass() );
		}
		else if( mem.getType() == hkClassMember::TYPE_ENUM || mem.getType() == hkClassMember::TYPE_FLAGS )
		{
			const hkClassEnum& e = FUN_1417c4cd0(&mem);
			value.setEnum( FUN_1417c4d00(&mem, defaultPtr), &e );
		}
		else
		{
			result = value.setSimple( mem.getType(), defaultPtr );
		}
		return result;
	}
	return HK_FAILURE;
}
}   // namespace f4m_1414ffdf0

// @f4 0x1414fff60
namespace f4m_1414fff60 {
extern "C" void* DAT_142dbc708;
extern "C" void FUN_1414ffff0(void* self, void* state);
extern "C" void* FUN_1414ff420(void* self);

struct Cls_1414fff60 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

struct State_1414fff60 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" uint32_t FUN_1414fff60(Cls_1414fff60* self, uint32_t flags)
{
    uint8_t recurse = static_cast<uint8_t>(~flags) & 1;
    State_1414fff60 state;
    state.unk08 = 0xffff0001U;
    state.unk10 = 0xffffffffU;
    state.vtable = &DAT_142dbc708;
    if (self != nullptr) {
        do {
            FUN_1414ffff0(self, &state);
            if (recurse == 0) {
                break;
            }
            self = static_cast<Cls_1414fff60*>(FUN_1414ff420(self));
        } while (self != nullptr);
    }
    return ~state.unk10;
}
}   // namespace f4m_1414fff60

// @f4 0x1414fffe0
namespace f4m_1414fffe0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
};
int FUN_1414fffe0(const UnknownRecord* record)
{
    return record->unk4c;
}
}   // namespace f4m_1414fffe0
