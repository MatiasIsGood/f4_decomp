// src/f4staging/f4blk_141bf0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x141bf20c0
namespace f4m_141bf20c0 {
extern "C" void* DAT_142e1c128;
extern "C" void* DAT_142e1c108;
extern "C" void* DAT_142e1bf18;
extern "C" void FUN_141bf2270(void* self);
extern "C" void FUN_141b3d920(void* self);

struct NiUnionBV_141bf20c0 {
    void* vtable;
    void* vtable08;
    void* field10;
};

extern "C" void FUN_141bf20c0(NiUnionBV_141bf20c0* self)
{
    self->vtable = &DAT_142e1c128;
    FUN_141bf2270(self);
    void* p = self->field10;
    self->vtable08 = &DAT_142e1c108;
    FUN_141b3d920(p);
    self->vtable = &DAT_142e1bf18;
}
}   // namespace f4m_141bf20c0

// @f4 0x141bf2110
namespace f4m_141bf2110 {
struct Array_FUN_141bf2110 {void* vtable;void** data;unsigned short capacity,end,count,grow;void FUN_141bf31a0(unsigned);void Set(unsigned i,void* const& value){if(i>=end){end=(unsigned short)(i+1);if(value)++count;}else if(value){if(!data[i])++count;}else if(data[i])--count;data[i]=value;}unsigned Add(void* const& value){void* element=value;if(!element)return 0xffffffffu;unsigned short i;for(i=0;i<end;++i){if(!data[i]){data[i]=element;++count;return i;}}unsigned n=end;if(n>=capacity)FUN_141bf31a0(n+grow);Set(n,value);return n;}};
struct Object_FUN_141bf2110 {void* first;Array_FUN_141bf2110 array;void FUN_141bf2110(void*);};
void Object_FUN_141bf2110::FUN_141bf2110(void* value){if(!value)return;for(unsigned i=0;i<array.end;++i)if(value==array.data[i])return;array.Add(value);}
}   // namespace f4m_141bf2110

// @f4 0x141bf2270
namespace f4m_141bf2270 {
struct Cls_141bf2270 {
    uint8_t unk00[0x10];
    void** data;
    uint8_t unk18[2];
    uint16_t count;
    uint8_t unk1c[2];
};

extern "C" void FUN_141bf2270(Cls_141bf2270* self)
{
    uint16_t si = 0;
    uint32_t di = si;
    if (si < self->count) {
        do {
            void* rcx = self->data[di];
            if (rcx != nullptr) {
                void** rax = *static_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, int)>(rax[2])(rcx, 1);
            }
            ++di;
        } while (di < self->count);
    }
    uint16_t dx = si;
    if (si < self->count) {
        do {
            uint16_t cx = dx;
            ++dx;
            self->data[cx] = nullptr;
        } while (dx < self->count);
    }
    *reinterpret_cast<uint32_t*>(&self->count) = si;
}
}   // namespace f4m_141bf2270

// @f4 0x141bf22f0
namespace f4m_141bf22f0 {
struct NiTransform;

// src: modding community (Gamebryo NiBoundingVolume: UpdateWorldData is slot 5)
class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void UpdateWorldData(const NiBoundingVolume& model, const NiTransform& world);
};

// src: RTTI (.?AVNiUnionBV@@); fields from this function, names from the modding community (Gamebryo)
class NiUnionBV {
public:
    virtual ~NiUnionBV();

    void* unk08;
    NiBoundingVolume** volumes;  // 10 (array storage)
    uint16_t unk18;
    uint16_t volumeCount;        // 1A
};

// src: modding community (NiBoundingVolume::UpdateWorldData, slot 5, here NiUnionBV's) and RTTI. Each member volume
// is moved into world space from the matching member of the model union.
void UpdateWorldData(NiUnionBV* bv, const NiUnionBV& model, const NiTransform& world)
{
    for (uint32_t i = 0; i < bv->volumeCount; ++i) {
        bv->volumes[i]->UpdateWorldData(*model.volumes[i], world);
    }
}
}   // namespace f4m_141bf22f0

// @f4 0x141bf24c0
namespace f4m_141bf24c0 {
// NiUnionBV::Copy
// src: PDB 1.10.155 (Bethesda Fallout4.pdb) - NiUnionBV.obj; RTTI vtable slot 8 (+0x40).
// This function copies bounding volumes from another union bounding volume into this one.

// Forward declarations / class definitions matching PDB 1.10.155 layout

class NiBoundingVolume {
public:
    // vtable layout (src: PDB 1.10.155 NiBoundingVolume_vtbl)
    virtual void LoadBinary(void* kStream);                    // slot 0
    virtual void SaveBinary(void* kStream);                    // slot 1
    virtual ~NiBoundingVolume();                               // slot 2
    virtual int Type();                                        // slot 3  (+0x18)
    virtual unsigned int WhichObjectIntersect();               // slot 4
    virtual void UpdateWorldData(const NiBoundingVolume* kSource, const void* kXform); // slot 5
    virtual NiBoundingVolume* Create();                        // slot 6  (+0x30)
    virtual NiBoundingVolume* Clone();                         // slot 7
    virtual void Copy(NiBoundingVolume* kSource);        // slot 8  (+0x40)
    virtual bool operator==(const NiBoundingVolume* kSource);  // slot 9
    virtual bool operator!=(const NiBoundingVolume* kSource);  // slot 10
};

// NiTArray for NiBoundingVolume* - layout from PDB 1.10.155 NiTArray
// src: PDB 1.10.155
struct NiTArray_NiBoundingVolumePtr {
    void* vftable;                          // +0x00
    NiBoundingVolume** m_pBase;             // +0x08
    unsigned short m_usMaxSize;             // +0x10
    unsigned short m_usSize;                // +0x12
    unsigned short m_usESize;               // +0x14
    // padding to 0x18
};

class __declspec(align(8)) NiUnionBV : public NiBoundingVolume {
public:
    NiTArray_NiBoundingVolumePtr m_kBoundingVolume;   // +0x08
    unsigned int m_uiWhichObjectIntersect;            // +0x20

    // Explicitly redeclare Copy from base to ensure vtable resolution
    virtual void Copy(NiBoundingVolume* kSource);
};

// External functions (src: DECLS.txt / HINTS.txt)
void FUN_141bf2270(void* thisPtr);  // NiUnionBV::RemoveAllBoundingVolumes
void FUN_141bf31a0(void* arrayPtr, unsigned int count);  // NiTArray::SetSize

// Target function
void NiUnionBV::Copy(NiBoundingVolume* kABV)
{
    if (kABV->Type() == 4)  // Union type (src: PDB 1.10.155)
    {
        NiUnionBV* pkUnion = static_cast<NiUnionBV*>(kABV);
        
        // Remove existing bounding volumes
        FUN_141bf2270(this);
        
        // Resize this's array to match source's size
        FUN_141bf31a0(&this->m_kBoundingVolume, pkUnion->m_kBoundingVolume.m_usSize);
        
        // Copy each bounding volume
        for (unsigned int i = 0; i < pkUnion->m_kBoundingVolume.m_usSize; ++i)
        {
            NiBoundingVolume* pkABV = pkUnion->m_kBoundingVolume.m_pBase[i];
            NiBoundingVolume* pkNew = pkABV->Create();
            pkNew->Copy(pkABV);
            
            // Inline SetAt logic from NiTArray::SetAt
            if (i >= this->m_kBoundingVolume.m_usSize)
            {
                this->m_kBoundingVolume.m_usESize++;
                this->m_kBoundingVolume.m_usSize = i + 1;
            }
            else if (this->m_kBoundingVolume.m_pBase[i] == nullptr)
            {
                this->m_kBoundingVolume.m_usESize++;
            }
            this->m_kBoundingVolume.m_pBase[i] = pkNew;
        }
    }
}
}   // namespace f4m_141bf24c0

// @f4 0x141bf25a0
namespace f4m_141bf25a0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for NiUnionBV (src: RTTI); its copy constructor is FUN_141bf2ca0.
class NiUnionBV_FUN_141bf2ca0
{
public:
    NiUnionBV_FUN_141bf2ca0(const NiUnionBV_FUN_141bf2ca0& other) throw();
    virtual ~NiUnionBV_FUN_141bf2ca0();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x28 - 0x8];
};

NiUnionBV_FUN_141bf2ca0* FUN_141bf25a0(const NiUnionBV_FUN_141bf2ca0* source)
{
    return new NiUnionBV_FUN_141bf2ca0(*source);
}
}   // namespace f4m_141bf25a0

// @f4 0x141bf2600
namespace f4m_141bf2600 {
struct BoundingVolumeItem
{
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0c();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1c();
    virtual void unk20();
    virtual void unk24();
    virtual bool IsDifferent(BoundingVolumeItem* pkOther);
};

struct BoundingVolumeList
{
    BoundingVolumeItem** m_ppkBase;
    unsigned short m_usUnk04;
    unsigned short m_usSize;

    BoundingVolumeItem*& GetAt(unsigned int ui)
    {
        return m_ppkBase[ui];
    }
    unsigned short GetSize() const
    {
        return m_usSize;
    }
};

class UnionBoundingVolume
{
  public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual int GetType();

    bool Equals(UnionBoundingVolume* pkOther);

  protected:
    int m_unk04;
    BoundingVolumeList m_kUnsortedGeometryList;
};

// src: New Vegas niunionbv array comparison twin.
bool UnionBoundingVolume::Equals(UnionBoundingVolume* pkOther)
{
    if (pkOther->GetType() != 4)
        return false;
    if (m_kUnsortedGeometryList.GetSize() != pkOther->m_kUnsortedGeometryList.GetSize())
        return false;
    for (unsigned int ui = 0; ui < m_kUnsortedGeometryList.GetSize(); ui++)
    {
        if (m_kUnsortedGeometryList.GetAt(ui)->IsDifferent(pkOther->m_kUnsortedGeometryList.GetAt(ui)))
            return false;
    }
    return true;
}
}   // namespace f4m_141bf2600

// @f4 0x141bf26b0
namespace f4m_141bf26b0 {
class Object_141bf26b0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual bool Slot09();
};

// src: reasoned; the negation of vtable slot 9 (a third class). Name unknown.
bool FUN_141bf26b0(Object_141bf26b0* object)
{
    return !object->Slot09();
}
}   // namespace f4m_141bf26b0

// @f4 0x141bf26d0
namespace f4m_141bf26d0 {
struct PredicateSearch
{
    char prefix[16];
    void** m_pp;
    char reserved[2];
    unsigned short m_cnt;
    char tailReserved[4];
    int m_found;
};
bool __cdecl FUN_141bf35c0(float, void*, void*, void*, void*);
bool __cdecl FUN_141bf26d0(float afValue, PredicateSearch* pContainer, void* a, void* b, void* c)

{

    unsigned int i = 0;

    for (; i < pContainer->m_cnt; ++i)

    {

        void* e = pContainer->m_pp[i];

        if (FUN_141bf35c0(afValue, e, a, b, c))

        {

            pContainer->m_found = (int)i;

            return true;

        }

    }

    return false;

}
}   // namespace f4m_141bf26d0

// @f4 0x141bf2770
namespace f4m_141bf2770 {
struct Item_141bf2770;

struct List_141bf2770
{
    char pad0[0x10];
    Item_141bf2770** data;   // 0x10
    char pad1[2];
    uint16_t count;          // 0x1a
    char pad2[4];
    uint32_t index;          // 0x20
    Item_141bf2770* Get(uint32_t n) const { return data[n]; }
};

bool FUN_141bf35c0(float f, Item_141bf2770* a, void* c, Item_141bf2770* b, void* e);

bool FUN_141bf2770(float f, List_141bf2770* listA, void* c, List_141bf2770* listB, void* e)
{
    for (uint32_t i = 0; i < listA->count; ++i)
    {
        Item_141bf2770* a = listA->Get(i);
        for (uint32_t j = 0; j < listB->count; ++j)
        {
            if (FUN_141bf35c0(f, a, c, listB->Get(j), e))
            {
                listA->index = i;
                listB->index = j;
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_141bf2770

// @f4 0x141bf2840
namespace f4m_141bf2840 {
struct Container{void* field00;void* field08;void** children;unsigned short field18,count;unsigned field1c;unsigned found;void* At(unsigned i) const {return children[i];}};bool FUN_141bf37f0(float,void*,void*,void*,void*,void*,void*);bool FUN_141bf2840(float time,Container* object,void* a,void* b,void* c,void* d,void* e){for(unsigned i=0;i<object->count;++i){if(FUN_141bf37f0(time,object->At(i),a,b,c,d,e)){object->found=i;return true;}}return false;}
}   // namespace f4m_141bf2840

// @f4 0x141bf2900
namespace f4m_141bf2900 {
class NiBoundingVolume{public:virtual void Delete();static bool FUN_141bf3690(float,const NiBoundingVolume&,const NiPoint3&,const NiBoundingVolume&,const NiPoint3&,float&,NiPoint3&,bool,NiPoint3&,NiPoint3&);};
class NiUnionBV:public NiBoundingVolume{public:void* arrayVT;NiBoundingVolume** children;unsigned short capacity,count,used,grow;mutable unsigned found;NiBoundingVolume* At(unsigned i)const{return children[i];}static bool UnionOtherFindIntersect(float,const NiBoundingVolume&,const NiPoint3&,const NiBoundingVolume&,const NiPoint3&,float&,NiPoint3&,bool,NiPoint3&,NiPoint3&);};
// src: PC_PDB_2019 0x141bf2900
bool NiUnionBV::UnionOtherFindIntersect(float time,const NiBoundingVolume& a,const NiPoint3& v0,const NiBoundingVolume& b,const NiPoint3& v1,float& intrTime,NiPoint3& point,bool normals,NiPoint3& n0,NiPoint3& n1){const NiUnionBV& object=static_cast<const NiUnionBV&>(a);for(unsigned i=0;i<object.count;++i){if(NiBoundingVolume::FUN_141bf3690(time,*object.At(i),v0,b,v1,intrTime,point,normals,n0,n1)){object.found=i;return true;}}return false;}
}   // namespace f4m_141bf2900

// @f4 0x141bf29e0
namespace f4m_141bf29e0 {
class NiBoundingVolume {
public:
    virtual void Slot0();
    static bool FindIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1, float& fIntrTime, NiPoint3& kIntrPt,
        bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1);
};

class NiBVArray {
public:
    virtual void Slot0();
    NiBoundingVolume** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usGrowBy;
};

class NiUnionBV : public NiBoundingVolume {
public:
    static bool UnionUnionFindIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1, float& fIntrTime, NiPoint3& kIntrPt,
        bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1);
    NiBVArray m_kBoundingVolume;
    unsigned int m_uiWhichObjectIntersect;
};

bool NiUnionBV::UnionUnionFindIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
    const NiBoundingVolume& kABV1, const NiPoint3& kV1, float& fIntrTime, NiPoint3& kIntrPt,
    bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1)
{
    NiUnionBV& kUnion0 = (NiUnionBV&)kABV0;
    NiUnionBV& kUnion1 = (NiUnionBV&)kABV1;
    for (unsigned int i = 0; i < kUnion0.m_kBoundingVolume.m_usSize; i++) {
        NiBoundingVolume* pkBV0 = kUnion0.m_kBoundingVolume.m_pBase[i];
        for (unsigned int j = 0; j < kUnion1.m_kBoundingVolume.m_usSize; j++) {
            NiBoundingVolume* pkBV1 = kUnion1.m_kBoundingVolume.m_pBase[j];
            if (NiBoundingVolume::FindIntersect(fTime, *pkBV0, kV0, *pkBV1, kV1, fIntrTime, kIntrPt,
                bCalcNormals, kNormal0, kNormal1)) {
                kUnion0.m_uiWhichObjectIntersect = i;
                kUnion1.m_uiWhichObjectIntersect = j;
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_141bf29e0

// @f4 0x141bf2af0
namespace f4m_141bf2af0 {
struct SearchNode;

struct ChildArray
{
    void* vtable;
    SearchNode** data;
    uint16_t maxSize;
    uint16_t size;
    uint16_t effectiveSize;
    uint16_t growBy;

    uint16_t GetSize() const { return size; }
    SearchNode* GetAt(uint32_t index) const { return data[index]; }
};

struct SearchNode
{
    void* vtable;
    ChildArray children;
    uint32_t foundIndex;
};

bool FUN_141bf3850(float value, SearchNode* node, void* arg3, void* arg4, void* arg5, void* arg6, void* arg7,
                   void* arg8, void* arg9, bool arg10, void* arg11, void* arg12);

bool FUN_141bf2af0(float value, SearchNode* node, void* arg3, void* arg4, void* arg5, void* arg6, void* arg7,
                   void* arg8, void* arg9, bool arg10, void* arg11, void* arg12)
{
    for (uint32_t i = 0; i < node->children.GetSize(); ++i)
    {
        if (FUN_141bf3850(value, node->children.GetAt(i), arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12))
        {
            node->foundIndex = i;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141bf2af0

// @f4 0x141bf2bf0
namespace f4m_141bf2bf0 {
// NiTArray<NiBoundingVolume*, NiTMallocInterface<NiBoundingVolume*>> (Gamebryo array of 8-byte NiBoundingVolume* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_NiBoundingVolume {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiBoundingVolume*, NiTMallocInterface<NiBoundingVolume*>> (src: RTTI)
extern const void* const DAT_142e1c108[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTArray<NiBoundingVolume*, NiTMallocInterface<NiBoundingVolume*>>(maxSize, growBy)
NiTArray_NiBoundingVolume* ConstructNiTArray_NiBoundingVolume(NiTArray_NiBoundingVolume* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e1c108;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_141bf2bf0

// @f4 0x141bf2c40
namespace f4m_141bf2c40 {
// NiTPrimitiveArray<NiBoundingVolume*>, a NiTArray<NiBoundingVolume*, NiTMallocInterface<NiBoundingVolume*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_NiBoundingVolume {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<NiBoundingVolume*, NiTMallocInterface<NiBoundingVolume*>> base and of NiTPrimitiveArray<NiBoundingVolume*> (src: RTTI)
extern const void* const DAT_142e1c108[];
extern const void* const DAT_142e1c118[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<NiBoundingVolume*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_NiBoundingVolume* ConstructNiTPrimitiveArray_NiBoundingVolume(NiTPrimitiveArray_NiBoundingVolume* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e1c108;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = DAT_142e1c118;
    return array;
}
}   // namespace f4m_141bf2c40

// @f4 0x141bf2dd0
namespace f4m_141bf2dd0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e1c108[];
void FUN_141b3d920(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141bf2dd0(void** self, uint32_t flags) {
    self[0] = DAT_142e1c108;
    FUN_141b3d920(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141bf2dd0

// @f4 0x141bf2e40
namespace f4m_141bf2e40 {
class NiBoundingVolume;
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b3d920(void* allocation) throw();
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

template <class T>
class NiTMallocInterface;

template <class T, class Allocator>
class NiTArray
{
    T* elements;

public:
    virtual ~NiTArray() throw() { FUN_141b3d920(elements); }
    NiTArray* FUN_141bf2e40(uint32_t flags);
};

template <>
NiTArray<NiBoundingVolume*, NiTMallocInterface<NiBoundingVolume*> >*
NiTArray<NiBoundingVolume*, NiTMallocInterface<NiBoundingVolume*> >::FUN_141bf2e40(uint32_t flags)
{
    this->NiTArray::~NiTArray();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141bf2e40

// @f4 0x141bf2eb0
namespace f4m_141bf2eb0 {
// src: FNV hash-container lifetime reference; target vtable data and allocator bindings.
extern const unsigned char DAT_142e1c128[];
extern const unsigned char DAT_142e1c108[];
extern const unsigned char DAT_142e1bf18[];
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void FUN_141b0f450(MemoryManager*,int*);void FUN_141b3d920(void*);
struct HashView{const void* vptr;const void* secondary;void* table;void FUN_141bf2270();HashView* FUN_141bf2eb0(unsigned);};
HashView* HashView::FUN_141bf2eb0(unsigned flags){vptr=DAT_142e1c128;FUN_141bf2270();void* data=table;secondary=DAT_142e1c108;FUN_141b3d920(data);vptr=DAT_142e1bf18;if(flags&1){if(DAT_1438cce00!=2)FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);DAT_1438cc980.Deallocate(this,false);}return this;}
}   // namespace f4m_141bf2eb0

// @f4 0x141bf2f30
namespace f4m_141bf2f30 {
struct Array{void* vtable;void** data;unsigned short capacity,end,count,grow;void FUN_141bf31a0(unsigned);void Set(unsigned i,void* const& value){if(i>=end){end=(unsigned short)(i+1);if(value)++count;}else if(value){if(!data[i])++count;}else if(data[i])--count;data[i]=value;}unsigned FUN_141bf2f30(void* const&);};
unsigned Array::FUN_141bf2f30(void* const& value){void* element=value;if(!element)return 0xffffffffu;unsigned short i;for(i=0;i<end;++i){if(!data[i]){data[i]=element;++count;return i;}}unsigned n=end;if(n>=capacity)FUN_141bf31a0(n+grow);Set(n,value);return n;}
}   // namespace f4m_141bf2f30
