// src/f4staging/f4blk_141280000_b_o2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x14128b2a0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14128b2a0 {
#define NIPOINT3_SPECIAL_MEMBERS

// A point or a direction on a plane.
class NiPoint2
{
public:
    NiPoint2() {}
    NiPoint2(float a_x, float a_y) { x = a_x; y = a_y; }

    float x;   // 0x00
    float y;   // 0x04
};

// A sphere around a node.
class NiBound
{
public:
    NiBound() {}

    NiPoint3 center;   // 0x00
    union
    {
        float radius;             // 0x0C
        unsigned int radiusBits;  // 0x0C
    };
};

// Data the scene update carries down the node tree.  src: PC_PDB_2019 0x141ba3be0 takes it by reference
class NiUpdateData
{
public:
    NiUpdateData()
    {
        fTime = 0.0f;
        unk08 = 0;
        unk10 = 0;
        unk18 = 0;
    }

    float fTime;                   // 0x00
    float unk04;                   // 0x04
    unsigned __int64 unk08;        // 0x08
    unsigned __int64 unk10;        // 0x10
    unsigned int unk18;            // 0x18
};

// A node of the scene graph that has a transform of its own.
class NiAVObject
{
public:
    void Update(NiUpdateData& a_data);   // src: PC_PDB_2019 0x141ba3be0

    void* unk00;                   // 0x000
    void* unk08;                   // 0x008
    void* unk10;                   // 0x010
    void* unk18;                   // 0x018
    void* unk20;                   // 0x020
    NiAVObject* pParent;           // 0x028
    void* unk30;                   // 0x030
    void* unk38;                   // 0x038
    float unk40;                   // 0x040
    float unk44;                   // 0x044
    float unk48;                   // 0x048
    float unk4C;                   // 0x04C
    float unk50;                   // 0x050
    float unk54;                   // 0x054
    float unk58;                   // 0x058
    float unk5C;                   // 0x05C
    NiPoint3 m_kLocalTranslate;    // 0x060
    float m_fLocalScale;           // 0x06C
};

// One item the inventory's 3D view has loaded.
class LoadedInventoryModel
{
public:
    void* unk00;                   // 0x000
    void* unk08;                   // 0x008
    NiAVObject* pObject;           // 0x010
    float unk18;                   // 0x018
    float unk1C;                   // 0x01C
    float unk20;                   // 0x020
    float unk24;                   // 0x024
    float unk28;                   // 0x028
    float unk2C;                   // 0x02C
    float unk30;                   // 0x030
    float unk34;                   // 0x034
    float unk38;                   // 0x038
    float unk3C;                   // 0x03C
    void* unk40;                   // 0x040
    void* unk48;                   // 0x048
    void* unk50;                   // 0x050
    void* unk58;                   // 0x058
    void* unk60;                   // 0x060
    void* unk68;                   // 0x068
    void* unk70;                   // 0x070
    void* unk78;                   // 0x078
    void* unk80;                   // 0x080
    void* unk88;                   // 0x088
    void* unk90;                   // 0x090
    void* unk98;                   // 0x098
};

// The engine's dynamic array over the heap allocator.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef uint32_t size_type;
    size_type size() const { return (size_type)BSTArrayBase::size; }
    bool empty() const { return BSTArrayBase::size == 0; }
    T& operator[](size_type a_index) { return reinterpret_cast<T*>(Allocator::data)[a_index]; }
    T& back() { return reinterpret_cast<T*>(Allocator::data)[(BSTArrayBase::size - 1)]; }
};

// The 3D view of the item shown by the inventory.
class Inventory3DManager
{
public:
    void Pan(const NiPoint2& arDelta);   // src: PC_PDB_2019 0x14128b2a0

    void* unk00;                              // 0x000
    void* unk08;                              // 0x008
    void* unk10;                              // 0x010
    void* unk18;                              // 0x018
    void* unk20;                              // 0x020
    void* unk28;                              // 0x028
    BSTArray<LoadedInventoryModel> LoadedModelsA;   // 0x030
};

// A node's bound in world space.
namespace nsInventory3DManager
{
    void CalcWorldBound(NiAVObject* a_object, NiBound& a_bound);   // src: PC_PDB_2019 0x14128e9b0
}

extern NiPoint3 DAT_145c08da0;          // the origin

// The smaller and the larger of two values.
template <class T> inline T Min(T a_a, T a_b) { return a_a <= a_b ? a_a : a_b; }
template <class T> inline T Max(T a_a, T a_b) { return a_b > a_a ? a_b : a_a; }

// src: PC_PDB_2019 0x14128b2a0
void Inventory3DManager::Pan(const NiPoint2& arDelta)
{
    if (LoadedModelsA.empty())
        return;
    LoadedInventoryModel& model = LoadedModelsA.back();
    NiAVObject* pObject = model.pObject;
    if (!pObject)
        return;
    NiBound bound;
    bound.radiusBits = 0;
    bound.center = DAT_145c08da0;
    nsInventory3DManager::CalcWorldBound(pObject, bound);

    // Move the item by the stick, scaled by its size; the height does not change.
    NiAVObject* p = model.pObject;
    float fX = bound.radius * arDelta.x + p->m_kLocalTranslate.x;
    float fZ = bound.radius * arDelta.y + p->m_kLocalTranslate.z;
    NiPoint3 kPos(fX, p->m_kLocalTranslate.y, fZ);

    // Keep the item inside the area it may occupy.
    kPos.x = Max(kPos.x, model.unk18 - (bound.center.x - model.pObject->m_kLocalTranslate.x));
    kPos.x = Min(kPos.x, model.unk20 - (bound.center.x - model.pObject->m_kLocalTranslate.x));
    kPos.z = Max(kPos.z, model.unk1C);
    kPos.z = Min(kPos.z, model.unk24);

    NiPoint3& kT = model.pObject->m_kLocalTranslate;
    kT.z = kPos.z;
    kT.x = kPos.x;
    kT.y = kPos.y;
    model.pObject->Update(NiUpdateData());
}
}   // namespace f4m_14128b2a0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14128b3d0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14128b3d0 {
#define NIPOINT3_SPECIAL_MEMBERS

// Data the scene update carries down the node tree.  src: PC_PDB_2019 0x141ba3be0 takes it by reference
class NiUpdateData
{
public:
    NiUpdateData()
    {
        fTime = 0.0f;
        unk08 = 0;
        unk10 = 0;
        unk18 = 0;
    }

    float fTime;                   // 0x00
    float unk04;                   // 0x04
    unsigned __int64 unk08;        // 0x08
    unsigned __int64 unk10;        // 0x10
    unsigned int unk18;            // 0x18
};

// A node of the scene graph that has a transform of its own.
class NiAVObject
{
public:
    void Update(NiUpdateData& a_data);   // src: PC_PDB_2019 0x141ba3be0

    void* unk00;                   // 0x000
    void* unk08;                   // 0x008
    void* unk10;                   // 0x010
    void* unk18;                   // 0x018
    void* unk20;                   // 0x020
    NiAVObject* pParent;           // 0x028
    void* unk30;                   // 0x030
    void* unk38;                   // 0x038
    float unk40;                   // 0x040
    float unk44;                   // 0x044
    float unk48;                   // 0x048
    float unk4C;                   // 0x04C
    float unk50;                   // 0x050
    float unk54;                   // 0x054
    float unk58;                   // 0x058
    float unk5C;                   // 0x05C
    NiPoint3 m_kLocalTranslate;    // 0x060
    float m_fLocalScale;           // 0x06C
};

// One item the inventory's 3D view has loaded.
class LoadedInventoryModel
{
public:
    void* unk00;                   // 0x000
    void* unk08;                   // 0x008
    NiAVObject* pObject;           // 0x010
    float unk18;                   // 0x018
    float unk1C;                   // 0x01C
    float unk20;                   // 0x020
    float unk24;                   // 0x024
    float unk28;                   // 0x028
    float unk2C;                   // 0x02C
    float unk30;                   // 0x030
    float unk34;                   // 0x034
    float unk38;                   // 0x038
    float unk3C;                   // 0x03C
    void* unk40;                   // 0x040
    void* unk48;                   // 0x048
    void* unk50;                   // 0x050
    void* unk58;                   // 0x058
    void* unk60;                   // 0x060
    void* unk68;                   // 0x068
    void* unk70;                   // 0x070
    void* unk78;                   // 0x078
    void* unk80;                   // 0x080
    void* unk88;                   // 0x088
    void* unk90;                   // 0x090
    void* unk98;                   // 0x098
};

// The engine's dynamic array over the heap allocator.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef uint32_t size_type;
    size_type size() const { return (size_type)BSTArrayBase::size; }
    bool empty() const { return BSTArrayBase::size == 0; }
    T& operator[](size_type a_index) { return reinterpret_cast<T*>(Allocator::data)[a_index]; }
    T& back() { return reinterpret_cast<T*>(Allocator::data)[(BSTArrayBase::size - 1)]; }
};

// The 3D view of the item shown by the inventory.
class Inventory3DManager
{
public:
    void Zoom(float aDelta);   // src: PC_PDB_2019 0x14128b3d0

    void* unk00;                              // 0x000
    void* unk08;                              // 0x008
    void* unk10;                              // 0x010
    void* unk18;                              // 0x018
    void* unk20;                              // 0x020
    void* unk28;                              // 0x028
    BSTArray<LoadedInventoryModel> LoadedModelsA;   // 0x030
};

// src: PC_PDB_2019 0x14128b3d0
void Inventory3DManager::Zoom(float aDelta)
{
    if (LoadedModelsA.empty())
        return;
    LoadedInventoryModel& model = LoadedModelsA.back();
    if (!model.pObject)
        return;
    NiAVObject* pObject = model.pObject;

    // Move the item up or down by the zoom amount, scaled like the item itself.
    NiPoint3& kTranslate = pObject->m_kLocalTranslate;
    NiPoint3 kPos = kTranslate;
    kPos.y += aDelta * pObject->m_fLocalScale;
    kTranslate = kPos;

    NiUpdateData update;
    pObject->Update(update);
}
}   // namespace f4m_14128b3d0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
