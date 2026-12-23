// src/f4staging/f4blk_140050000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x14005c2c0
#pragma push_macro("NIOBJ_VSLOT")
namespace f4m_14005c2c0 {
class NiAVObject;
class bhkWorld;

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

#define NIOBJ_VSLOT(n) virtual void VirtualSlot##n();

// NiObject: slots 2..39 (0x10..0x138) are not modelled by name here.
class NiObject : public NiRefObject
{
public:
    NIOBJ_VSLOT(02) NIOBJ_VSLOT(03) NIOBJ_VSLOT(04) NIOBJ_VSLOT(05) NIOBJ_VSLOT(06) NIOBJ_VSLOT(07)
    NIOBJ_VSLOT(08) NIOBJ_VSLOT(09) NIOBJ_VSLOT(10) NIOBJ_VSLOT(11) NIOBJ_VSLOT(12) NIOBJ_VSLOT(13)
    NIOBJ_VSLOT(14) NIOBJ_VSLOT(15) NIOBJ_VSLOT(16) NIOBJ_VSLOT(17) NIOBJ_VSLOT(18) NIOBJ_VSLOT(19)
    NIOBJ_VSLOT(20) NIOBJ_VSLOT(21) NIOBJ_VSLOT(22) NIOBJ_VSLOT(23) NIOBJ_VSLOT(24) NIOBJ_VSLOT(25)
    NIOBJ_VSLOT(26) NIOBJ_VSLOT(27) NIOBJ_VSLOT(28) NIOBJ_VSLOT(29) NIOBJ_VSLOT(30) NIOBJ_VSLOT(31)
    NIOBJ_VSLOT(32) NIOBJ_VSLOT(33) NIOBJ_VSLOT(34) NIOBJ_VSLOT(35) NIOBJ_VSLOT(36) NIOBJ_VSLOT(37)
    NIOBJ_VSLOT(38) NIOBJ_VSLOT(39)
};

class NiCollisionObject : public NiObject
{
public:
    virtual void SetSceneGraphObject(NiAVObject* apSceneObject);   // slot 40 (+0x140)
    NIOBJ_VSLOT(41) NIOBJ_VSLOT(42) NIOBJ_VSLOT(43) NIOBJ_VSLOT(44) NIOBJ_VSLOT(45)

    NiAVObject* pSceneObject;   // 10
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    virtual void AddToWorld(bhkWorld& arWorld);   // slot 46 (+0x170)
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator {
    public:
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        T* operator->() const { return p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& o) const { return p != o.p; }
        bool operator==(const iterator& o) const { return p == o.p; }
        T* p;
    };
    uint32_t QSize() const { return size; }
    bool IsEmpty() const { return size == 0; }
    iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
    iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
};

class CellHfCollision : public NiRefObject
{
public:
    bool Add(bhkWorld* apWorld);

    BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> CollisionA;   // 10
};

// src: PC_PDB_2019 0x14005c2c0
bool CellHfCollision::Add(bhkWorld* apWorld)
{
    if (apWorld)
    {
        for (NiPointer<bhkNPCollisionObject>& spObject : CollisionA)
        {
            bhkNPCollisionObject* pObject = spObject;
            NiAVObject* pSceneObject = pObject->pSceneObject;
            pObject->SetSceneGraphObject(0);
            pObject->AddToWorld(*apWorld);
            pObject->SetSceneGraphObject(pSceneObject);
        }
    }
    return false;
}
}   // namespace f4m_14005c2c0
#pragma pop_macro("NIOBJ_VSLOT")

// @f4 0x14005c390
namespace f4m_14005c390 {
class bhkNPCollisionObject {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46();
    virtual void RemoveFromWorld();
};

template <class T>
struct NiPointer {
    T* m_pObject;
    T* operator->() const { return m_pObject; }
};

struct CollisionArray : BSTArrayHeapAllocator, BSTArrayBase {
    NiPointer<bhkNPCollisionObject>* begin() { return !size ? 0 : (NiPointer<bhkNPCollisionObject>*)data; }
    NiPointer<bhkNPCollisionObject>* end() { return !size ? 0 : (NiPointer<bhkNPCollisionObject>*)data + size; }
};

class NiRefObject {
public:
    void* vtbl;
    uint32_t m_uiRefCount;
};

class CellHfCollision : public NiRefObject {
public:
    void Remove();
    CollisionArray CollisionA;
};

// src: PC_PDB_2019 0x14005c390
void CellHfCollision::Remove()
{
    for (NiPointer<bhkNPCollisionObject>& obj : CollisionA) {
        obj->RemoveFromWorld();
    }
}
}   // namespace f4m_14005c390

// @f4 0x14005c3f0
namespace f4m_14005c3f0 {
class hknpShape {
public:
 struct Dispatch {
  const void* precedingMethods[6];
  void (*calcAabb)(const hknpShape*,const hkTransformf&,hkAabb&);
 };
 const Dispatch* dispatch;
 void calcAabb(const hkTransformf& transform,hkAabb& bounds) const { dispatch->calcAabb(this,transform,bounds); }
};
class hknpBody {
public:
 hkTransformf m_transform;
 unsigned int m_flags,m_collisionFilterInfo;
 const hknpShape* m_shape;
};
class bhkNPCollisionObject { public: const hknpBody* GetBody() const; };
template<class T> class NiPointer { public: T* pObject; T* operator->() const { return pObject; } operator bool() const { return pObject!=0; } };
template<class T,class Allocator> class BSTArray {
public:
 Allocator allocator;
 BSTArrayBase base;
 const T* begin() const { if(base.size==0) return 0; return static_cast<const T*>(allocator.data); }
 const T* end() const { if(base.size==0) return 0; return static_cast<const T*>(allocator.data)+base.size; }
};
class CellHfCollision : public NiRefObject {
public:
 BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator> CollisionA;
 void CalcAabb(hkAabb&) const;
};
// src: PC_PDB_2019 0x14005c3f0
void CellHfCollision::CalcAabb(hkAabb& arAabb) const {
 const NiPointer<bhkNPCollisionObject>* current=CollisionA.begin();
 const NiPointer<bhkNPCollisionObject>* last=CollisionA.end();
 for(;current!=last;++current) {
  if(*current) {
   const hknpBody* body=(*current)->GetBody();
   if(body && body->m_shape) {
    hkAabb bounds;
    body->m_shape->calcAabb(body->m_transform,bounds);
    arAabb.includeAabb(bounds);
   }
  }
 }
}
}   // namespace f4m_14005c3f0

// @f4 0x14005cb90
namespace f4m_14005cb90 {
struct RecordReader_14005cb90 {
    unsigned char header[0x2b8];
    unsigned int chunkSize;
};

struct PoolEntry_14005cb90 {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Destroy();
    volatile long refAndFlags;
};

void FUN_141b0ecc0(char**, unsigned int, unsigned int);
void FUN_141b0ed40(char**);
bool FUN_1401317f0(RecordReader_14005cb90*, void*, unsigned int);
PoolEntry_14005cb90* FUN_14005d7e0(char*, unsigned int, int);
struct Sink_14005cb90;
void FUN_14005cf10(Sink_14005cb90*, PoolEntry_14005cb90**);

static void AddRef(PoolEntry_14005cb90* p)
{
    if (p && (((unsigned short*)&p->refAndFlags)[1] != 0)) {
        long old, desired;
        do {
            old = p->refAndFlags;
            desired = old ^ (((old + 1) ^ old) & 0xffff);
        } while (_InterlockedCompareExchange(&p->refAndFlags, desired, old) != old);
    }
}

static void Release(PoolEntry_14005cb90* p)
{
    if (p && (((unsigned short*)&p->refAndFlags)[1] != 0)) {
        long old, desired;
        do {
            old = p->refAndFlags;
            desired = old ^ (((old - 1) ^ old) & 0xffff);
        } while (_InterlockedCompareExchange(&p->refAndFlags, desired, old) != old);
        if ((desired & 0xffff) == 0)
            p->Destroy();
    }
}

void FUN_14005cb90(RecordReader_14005cb90* reader, Sink_14005cb90* sink)
{
    unsigned int size = reader->chunkSize;
    char* buffer;
    FUN_141b0ecc0(&buffer, size, 8);
    FUN_1401317f0(reader, buffer, size);
    PoolEntry_14005cb90* entry = FUN_14005d7e0(buffer, size, 0);
    AddRef(entry);
    PoolEntry_14005cb90* argument = entry;
    FUN_14005cf10(sink, &argument);
    Release(entry);
    FUN_141b0ed40(&buffer);
}
}   // namespace f4m_14005cb90

// @f4 0x14005cc80
namespace f4m_14005cc80 {
class DispatchInterface14005cc80_4a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14005cc80_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t FUN_14005cc80(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (!(value61 == 0)) {
        const uint64_t value151 = *reinterpret_cast<const uint64_t*>(value61 + 0x100);
        if (!(value151 == 0)) {
            *reinterpret_cast<uint64_t*>(value61 + 0x100) = 0;
            const uint32_t atomicValue381 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value151 + 0x8)->fetch_sub(1) - 1);
            if (!(atomicValue381 != 0)) {
                const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value151);
                reinterpret_cast<DispatchInterface14005cc80_2f*>(value151)->Invoke();
            }
        }
        const uint64_t value501 = *reinterpret_cast<const uint64_t*>(value61 + 0x100);
        if (!(value501 == 0)) {
            const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value501 + 0x10);
            if (!(value621 == value61)) {
                const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value501);
                reinterpret_cast<DispatchInterface14005cc80_4a*>(value501)->Invoke(value61);
            }
        }
    }
    return 1;
}
}   // namespace f4m_14005cc80

// @f4 0x14005ccf0
namespace f4m_14005ccf0 {
class DispatchInterface14005ccf0_4a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14005ccf0_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t FUN_14005ccf0(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value61 == 0)) {
        const uint64_t value151 = *reinterpret_cast<const uint64_t*>(value61 + 0x100);
        if (!(value151 == 0)) {
            *reinterpret_cast<uint64_t*>(value61 + 0x100) = 0;
            const uint32_t atomicValue381 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value151 + 0x8)->fetch_sub(1) - 1);
            if (!(atomicValue381 != 0)) {
                const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value151);
                reinterpret_cast<DispatchInterface14005ccf0_2f*>(value151)->Invoke();
            }
        }
        const uint64_t value501 = *reinterpret_cast<const uint64_t*>(value61 + 0x100);
        if (!(value501 == 0)) {
            const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value501 + 0x10);
            if (!(value621 == value61)) {
                const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value501);
                reinterpret_cast<DispatchInterface14005ccf0_4a*>(value501)->Invoke(value61);
            }
        }
    }
    return 1;
}
}   // namespace f4m_14005ccf0

// @f4 0x14005cd70
namespace f4m_14005cd70 {
struct I {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35();
    virtual void f36();
    virtual void f37();
    virtual void f38();
    virtual void f39();
    virtual void f40();
    virtual void f41();
    virtual void f42();
    virtual void f43();
    virtual void f44();
    virtual void f45();
    virtual void f46();
    virtual void f47();
};

int FUN_14005cd70(void* a, I* p)
{
    p->f47();
    return 1;
}
}   // namespace f4m_14005cd70

// @f4 0x14005cd90
namespace f4m_14005cd90 {
struct I {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35();
    virtual void f36();
    virtual void f37();
    virtual void f38();
    virtual void f39();
    virtual void f40();
    virtual void f41();
    virtual void f42();
    virtual void f43();
    virtual void f44();
    virtual void f45();
    virtual void f46();
    virtual void f47();
};

int FUN_14005cd90(I* p)
{
    p->f47();
    return 1;
}
}   // namespace f4m_14005cd90

// @f4 0x14005cdd0
namespace f4m_14005cdd0 {
class DispatchInterface14005cdd0_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
typedef uint64_t (*MemberCallback14005cdd0_30)(uint64_t, uint64_t);
class DispatchInterface14005cdd0_3f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint32_t FUN_14005cdd0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    reinterpret_cast<DispatchInterface14005cdd0_21*>(arg2)->Invoke(0);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value421 = *reinterpret_cast<const uint64_t*>(arg1);
    (*reinterpret_cast<const MemberCallback14005cdd0_30*>(value391 + 0x170))(arg2, value421);
    reinterpret_cast<DispatchInterface14005cdd0_3f*>(arg2)->Invoke(value181);
    return 1;
}
}   // namespace f4m_14005cdd0

// @f4 0x14005ce40
namespace f4m_14005ce40 {
struct Bound_14005ce40
{
    __m128 min;
    __m128 max;
};

struct Shape_14005ce40
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void GetBound(void* node, Bound_14005ce40* out);
};

struct Node_14005ce40
{
    char pad00[0x48];
    Shape_14005ce40* shape;     // 0x48
};

Node_14005ce40* FUN_141d7f660(void* object);

class BoundAccumulator_14005ce40
{
public:
    int FUN_14005ce40(void* object);

    Bound_14005ce40* total;     // 0x00
};

int BoundAccumulator_14005ce40::FUN_14005ce40(void* object)
{
    if (object)
    {
        Node_14005ce40* node = FUN_141d7f660(object);
        if (node && node->shape)
        {
            Bound_14005ce40 bound;
            node->shape->GetBound(node, &bound);
            Bound_14005ce40* t = total;
            __m128 lo = t->min;
            __m128 hi = t->max;
            t->min = _mm_min_ps(lo, bound.min);
            t->max = _mm_max_ps(hi, bound.max);
        }
    }
    return 1;
}
}   // namespace f4m_14005ce40

// @f4 0x14005cea0
namespace f4m_14005cea0 {
struct Outer_cea0 { void* data; uint32_t cap; char pad[4]; BSTArrayBase array; };
uint32_t FUN_14005cea0(Outer_cea0* self, void* obj)
{
    uint32_t cap = self->cap;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f((BSTArrayHeapAllocator*)self);
    uint32_t idx = self->array.AddUninitialized(f, cap, 8);
    if (idx != 0xFFFFFFFFu) {
        void* data = self->data;
        void** slot = (void**)((char*)data + (uint64_t)idx * 8);
        if (slot) {
            *slot = obj;
            if (obj)
                _InterlockedIncrement((long*)((char*)obj + 8));
        }
    }
    return idx;
}
}   // namespace f4m_14005cea0

// @f4 0x14005cf10
namespace f4m_14005cf10 {
extern "C" long _InterlockedCompareExchange(long*, long, long);

class RObj {
public:
    virtual void Unk0();
    virtual void Unk1();
    virtual void Unk2();
    virtual void Destroy();
    union RefCountWord {
        uint32_t value;
        struct { uint16_t referenceCount; uint16_t memSizeAndFlags; };
    };
    RefCountWord refCount;
};

struct ArrayContainer {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

extern "C" void FUN_14005d030(ArrayContainer* container, uint32_t index, uint32_t count, RObj** object);

uint32_t FUN_14005cf10(ArrayContainer* container, RObj** outObject)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&container->allocator);
    uint32_t index = container->array.AddUninitialized(functor, container->allocator.capacity, 8);

    if (index != 0xFFFFFFFFu) {
        RObj* object = *outObject;
        if (object != nullptr) {
            if (object->refCount.memSizeAndFlags != 0) {
                uint32_t oldValue;
                uint32_t newValue;
                do {
                    oldValue = object->refCount.value;
                    newValue = (oldValue & 0xFFFF0000u) | ((oldValue + 1u) & 0xFFFFu);
                } while (_InterlockedCompareExchange((long*)&object->refCount.value, (long)newValue, (long)oldValue) != (long)oldValue);
            }
        }
        RObj* stored = *outObject;
        FUN_14005d030(container, index, 1, &stored);
    }

    RObj* oldObject = *outObject;
    if (oldObject != nullptr) {
        if (oldObject->refCount.memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = oldObject->refCount.value;
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
            } while (_InterlockedCompareExchange((long*)&oldObject->refCount.value, (long)newValue, (long)oldValue) != (long)oldValue);
            if ((uint16_t)newValue == 0)
                oldObject->Destroy();
        }
    }
    *outObject = nullptr;
    return index;
}
}   // namespace f4m_14005cf10
