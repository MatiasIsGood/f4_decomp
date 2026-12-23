// src/f4staging/f4blk_141a50000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <math.h>

// @f4 0x141a5d000
namespace f4m_141a5d000 {
struct Container_141a5d000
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
    uint64_t end;     
    uint64_t begin;   
};

int FUN_141a5d000(Container_141a5d000* container, int index)
{
    if ((uint32_t)(index + 0x270f) <= 0x270f)
    {
        int64_t count = (int64_t)(container->end - container->begin) >> 4;
        return (int)count + 1 + index;
    }
    return index;
}
}   // namespace f4m_141a5d000

// @f4 0x141a5d030
namespace f4m_141a5d030 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x200];
    void* m200; // +0x200
};


bool FUN_141a5d030(Object* apArg1)
{
    return ((void*)apArg1->m10->m200 == (void*)apArg1);
}
}   // namespace f4m_141a5d030

// @f4 0x141a5d040
namespace f4m_141a5d040 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x90];
    Object2* m90; // +0x90
};

struct Object2
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};


void* FUN_141a5d040(Object* apArg1)
{
    void* value = apArg1->m90;
    apArg1->m90 = (Object2*)apArg1->m90->m100;
    return value;
}
}   // namespace f4m_141a5d040

// @f4 0x141a5d060
namespace f4m_141a5d060 {
void FUN_141a5d060(int64_t argument1,int64_t argument2)
{
  *(uint64_t *)(argument2 + 0x100) = *(uint64_t *)(argument1 + 0x90);
  *(int64_t *)(argument1 + 0x90) = argument2;
  return;
}
}   // namespace f4m_141a5d060

// @f4 0x141a5d080
namespace f4m_141a5d080 {
struct Object;

struct Object
{
    uint8_t pad0[0x118];
    unsigned char m118; // +0x118
};


void FUN_141a5d080(Object* apArg1)
{
    apArg1->m118 = 1;
}
}   // namespace f4m_141a5d080

// @f4 0x141a5d090
namespace f4m_141a5d090 {
namespace hkbInternal {
namespace hks {

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

// Computes the Havok Script lookup3-based string hash over up to 31 bytes.
// src: PC_PDB_2019 0x141a5d090
uint32_t stringHash(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a5d090

// @f4 0x141a5d300
namespace f4m_141a5d300 {
struct Obj_141a5d300
{
    void FUN_141a5d300();
};

void Obj_141a5d300::FUN_141a5d300()
{
}
}   // namespace f4m_141a5d300

// @f4 0x141a5d310
namespace f4m_141a5d310 {
struct Obj_141a5d310
{
    void FUN_141a5d310();
};

void Obj_141a5d310::FUN_141a5d310()
{
}
}   // namespace f4m_141a5d310

// @f4 0x141a5d320
namespace f4m_141a5d320 {
// src: PC_PDB_2019 0x141a5d320
// hkbInternal::hks::Visitor::target(Method::Array<Method*>&)
// Virtual slot 59: the default visitor callback does nothing.

namespace hkbInternal {
namespace hks {

struct Method
{
    template <class T>
    struct Array;
};

class Visitor
{
protected:
    virtual void target(Method::Array<Method*>&);
};

void Visitor::target(Method::Array<Method*>&)
{
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a5d320

// @f4 0x141a5d330
namespace f4m_141a5d330 {
struct Obj_141a5d330
{
    void FUN_141a5d330();
};

void Obj_141a5d330::FUN_141a5d330()
{
}
}   // namespace f4m_141a5d330

// @f4 0x141a5d340
namespace f4m_141a5d340 {
struct Obj_141a5d340
{
    void FUN_141a5d340();
};

void Obj_141a5d340::FUN_141a5d340()
{
}
}   // namespace f4m_141a5d340

// @f4 0x141a5d350
namespace f4m_141a5d350 {
struct Obj_141a5d350
{
    void FUN_141a5d350();
};

void Obj_141a5d350::FUN_141a5d350()
{
}
}   // namespace f4m_141a5d350

// @f4 0x141a5d360
namespace f4m_141a5d360 {
struct Obj_141a5d360
{
    void FUN_141a5d360();
};

void Obj_141a5d360::FUN_141a5d360()
{
}
}   // namespace f4m_141a5d360

// @f4 0x141a5d370
namespace f4m_141a5d370 {
class VisitorStub { public: virtual void FUN_141a5d370(); };

// src: PC_PDB_2019 0x141a5d370
void VisitorStub::FUN_141a5d370() {}
}   // namespace f4m_141a5d370

// @f4 0x141a5d380
namespace f4m_141a5d380 {
struct Obj_141a5d380
{
    void FUN_141a5d380();
};

void Obj_141a5d380::FUN_141a5d380()
{
}
}   // namespace f4m_141a5d380

// @f4 0x141a5d390
namespace f4m_141a5d390 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::ApiStack), a struct
struct ApiStack {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(ApiStack& obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5d390
void hkbInternal::hks::Visitor::target(ApiStack& obj)
{
}
}   // namespace f4m_141a5d390

// @f4 0x141a5d3a0
namespace f4m_141a5d3a0 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method), a struct
struct Method {
    struct LocalInfo {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(Method::LocalInfo& obj);
};

}
}

// The base visitor ignores local info.
// src: PC_PDB_2019 0x141a5d3a0
void hkbInternal::hks::Visitor::target(Method::LocalInfo& obj)
{
}
}   // namespace f4m_141a5d3a0

// @f4 0x141a5d3b0
namespace f4m_141a5d3b0 {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::HksObject), 16 bytes
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(HksObject& obj);
};

}
}

// The base visitor ignores objects.
// src: PC_PDB_2019 0x141a5d3b0
void hkbInternal::hks::Visitor::target(hkbInternal::HksObject& obj)
{
}
}   // namespace f4m_141a5d3b0

// @f4 0x141a5d3c0
namespace f4m_141a5d3c0 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::ProtoList), a struct
struct ProtoList {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(ProtoList& obj);
};

}
}

// The base visitor ignores prototype lists.
// src: PC_PDB_2019 0x141a5d3c0
void hkbInternal::hks::Visitor::target(ProtoList& obj)
{
}
}   // namespace f4m_141a5d3c0

// @f4 0x141a5d3d0
namespace f4m_141a5d3d0 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::HksClosure), a struct
struct HksClosure {
    struct MethodCache {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(HksClosure::MethodCache& obj);
};

}
}

// The base visitor ignores closure method caches.
// src: PC_PDB_2019 0x141a5d3d0
void hkbInternal::hks::Visitor::target(HksClosure::MethodCache& obj)
{
}
}   // namespace f4m_141a5d3d0

// @f4 0x141a5d3e0
namespace f4m_141a5d3e0 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Closure), a struct
struct ResumeData_Closure {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(ResumeData_Closure& obj);
};

}
}

// The base visitor ignores resume-data closures.
// src: PC_PDB_2019 0x141a5d3e0
void hkbInternal::hks::Visitor::target(ResumeData_Closure& obj)
{
}
}   // namespace f4m_141a5d3e0

// @f4 0x141a5d3f0
namespace f4m_141a5d3f0 {
struct Obj_141a5d3f0
{
    void FUN_141a5d3f0();
};

void Obj_141a5d3f0::FUN_141a5d3f0()
{
}
}   // namespace f4m_141a5d3f0

// @f4 0x141a5d400
namespace f4m_141a5d400 {
// src: PC_PDB_2019 0x141a5d400
// hkbInternal::hks::Visitor, virtual function slot 50.

namespace hkbInternal {

struct lua_State;

namespace hks {

struct ResumeData_Header {
    uint64_t data;
};
struct HashTable;

struct ResumeData_Table {
    ResumeData_Header h;       // +0
    HashTable* m_table;        // +8
    unsigned int m_arrayIndex; // +16
    unsigned int m_hashIndex;  // +20
    int m_weakness;            // +24
};

class Visitor {
public:
    struct Node;
    virtual ~Visitor() {}
protected:
    virtual void target(ResumeData_Table&);
    Node* visited;    // +8
    lua_State* m_state; // +16
};

void Visitor::target(ResumeData_Table&) {
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a5d400

// @f4 0x141a5d410
namespace f4m_141a5d410 {
struct Obj_141a5d410
{
    void FUN_141a5d410();
};

void Obj_141a5d410::FUN_141a5d410()
{
}
}   // namespace f4m_141a5d410

// @f4 0x141a5d420
namespace f4m_141a5d420 {
namespace hkbInternal {
namespace hks {

struct GarbageCollector {
    struct ResumeStack;
};

class Visitor {
public:
    virtual void target(GarbageCollector::ResumeStack&);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a5d420
void hkbInternal::hks::Visitor::target(GarbageCollector::ResumeStack&) {}
}   // namespace f4m_141a5d420

// @f4 0x141a5d430
namespace f4m_141a5d430 {
struct Obj_141a5d430
{
    void FUN_141a5d430();
};

void Obj_141a5d430::FUN_141a5d430()
{
}
}   // namespace f4m_141a5d430

// @f4 0x141a5d440
namespace f4m_141a5d440 {
struct Obj_141a5d440
{
    void FUN_141a5d440();
};

void Obj_141a5d440::FUN_141a5d440()
{
}
}   // namespace f4m_141a5d440

// @f4 0x141a5d450
namespace f4m_141a5d450 {
namespace hkbInternal {
namespace hks {

namespace GarbageCollector {
struct WeakStack;
}

class Visitor {
protected:
    virtual void target(GarbageCollector::WeakStack&);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a5d450
void hkbInternal::hks::Visitor::target(hkbInternal::hks::GarbageCollector::WeakStack&) {}
}   // namespace f4m_141a5d450

// @f4 0x141a5d460
namespace f4m_141a5d460 {
struct Obj_141a5d460
{
    void FUN_141a5d460();
};

void Obj_141a5d460::FUN_141a5d460()
{
}
}   // namespace f4m_141a5d460

// @f4 0x141a5d470
namespace f4m_141a5d470 {
struct Obj_141a5d470
{
    void FUN_141a5d470();
};

void Obj_141a5d470::FUN_141a5d470()
{
}
}   // namespace f4m_141a5d470

// @f4 0x141a5d480
namespace f4m_141a5d480 {
namespace hkbInternal {
namespace hks {
namespace Method {
struct DebugInfo;
}
class Visitor {
protected:
    virtual void target(Method::DebugInfo* p);
};
}
}

// src: PC_PDB_2019 0x141a5d480
void hkbInternal::hks::Visitor::target(Method::DebugInfo*) {}
}   // namespace f4m_141a5d480

// @f4 0x141a5d490
namespace f4m_141a5d490 {
struct Obj_141a5d490
{
    void FUN_141a5d490();
};

void Obj_141a5d490::FUN_141a5d490()
{
}
}   // namespace f4m_141a5d490

// @f4 0x141a5d4a0
namespace f4m_141a5d4a0 {
struct Obj_141a5d4a0
{
    void FUN_141a5d4a0();
};

void Obj_141a5d4a0::FUN_141a5d4a0()
{
}
}   // namespace f4m_141a5d4a0

// @f4 0x141a5d4b0
namespace f4m_141a5d4b0 {
struct Obj_141a5d4b0
{
    void FUN_141a5d4b0();
};

void Obj_141a5d4b0::FUN_141a5d4b0()
{
}
}   // namespace f4m_141a5d4b0

// @f4 0x141a5d4c0
namespace f4m_141a5d4c0 {
// src: PC_PDB_2019 0x141a5d4c0
namespace hkbInternal {
namespace hks {

struct Method;

class Visitor {
protected:
    virtual void target(Method*);
};

void Visitor::target(Method*)
{
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a5d4c0

// @f4 0x141a5d4d0
namespace f4m_141a5d4d0 {
struct Obj_141a5d4d0
{
    void FUN_141a5d4d0();
};

void Obj_141a5d4d0::FUN_141a5d4d0()
{
}
}   // namespace f4m_141a5d4d0

// @f4 0x141a5d4e0
namespace f4m_141a5d4e0 {
struct Obj_141a5d4e0
{
    void FUN_141a5d4e0();
};

void Obj_141a5d4e0::FUN_141a5d4e0()
{
}
}   // namespace f4m_141a5d4e0

// @f4 0x141a5d4f0
namespace f4m_141a5d4f0 {
struct Obj_141a5d4f0
{
    void FUN_141a5d4f0();
};

void Obj_141a5d4f0::FUN_141a5d4f0()
{
}
}   // namespace f4m_141a5d4f0

// @f4 0x141a5d500
namespace f4m_141a5d500 {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::lua_State), 232 bytes
struct lua_State {
    uint8_t m_data[232];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(lua_State* obj);
};

}
}

// The base visitor ignores the Lua state.
// src: PC_PDB_2019 0x141a5d500
void hkbInternal::hks::Visitor::target(hkbInternal::lua_State* obj)
{
}
}   // namespace f4m_141a5d500

// @f4 0x141a5d510
namespace f4m_141a5d510 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::cclosure), a struct
struct cclosure {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(cclosure* obj);
};

}
}

// The base visitor ignores C closures.
// src: PC_PDB_2019 0x141a5d510
void hkbInternal::hks::Visitor::target(cclosure* obj)
{
}
}   // namespace f4m_141a5d510

// @f4 0x141a5d520
namespace f4m_141a5d520 {
namespace hkbInternal {
namespace LuaPlus {

// src: PC_PDB_2019 (hkbInternal::LuaPlus::LuaObject), a class
class LuaObject;

}

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(LuaPlus::LuaObject* obj);
};

}
}

// The base visitor ignores Lua objects.
// src: PC_PDB_2019 0x141a5d520
void hkbInternal::hks::Visitor::target(hkbInternal::LuaPlus::LuaObject* obj)
{
}
}   // namespace f4m_141a5d520

// @f4 0x141a5d530
namespace f4m_141a5d530 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::InternString), 56 bytes
class InternString {
public:
    uint8_t m_data[56];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(InternString* obj);
};

}
}

// The base visitor ignores interned strings.
// src: PC_PDB_2019 0x141a5d530
void hkbInternal::hks::Visitor::target(InternString* obj)
{
}
}   // namespace f4m_141a5d530

// @f4 0x141a5d540
namespace f4m_141a5d540 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::UpValue), a class
class UpValue {
public:
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(UpValue* obj);
};

}
}

// The base visitor ignores up values.
// src: PC_PDB_2019 0x141a5d540
void hkbInternal::hks::Visitor::target(UpValue* obj)
{
}
}   // namespace f4m_141a5d540

// @f4 0x141a5d550
namespace f4m_141a5d550 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::StructInst), a class
class StructInst {
public:
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(StructInst* obj);
};

}
}

// The base visitor ignores struct instances.
// src: PC_PDB_2019 0x141a5d550
void hkbInternal::hks::Visitor::target(StructInst* obj)
{
}
}   // namespace f4m_141a5d550

// @f4 0x141a5d560
namespace f4m_141a5d560 {
namespace hkbInternal {
namespace hks {

class UpValue;

class Visitor {
protected:
    virtual void FUN_141a5d560(UpValue* value);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a5d560
void hkbInternal::hks::Visitor::FUN_141a5d560(hkbInternal::hks::UpValue* value)
{
}
}   // namespace f4m_141a5d560

// @f4 0x141a5d570
namespace f4m_141a5d570 {
namespace hkbInternal
{
    namespace hks
    {
        struct StructInst;

        class Metatable
        {
        public:
            StructInst* toStruct() const;
        };

        // A metatable pointer with its low tag bit set refers to a struct instance:
        // clearing the bit gives the instance.
        // src: PC_PDB_2019 0x141a5d570
        StructInst* Metatable::toStruct() const
        {
            return reinterpret_cast<StructInst*>(reinterpret_cast<size_t>(this) & ~static_cast<size_t>(1));
        }
    }
}
}   // namespace f4m_141a5d570

// @f4 0x141a5d580
namespace f4m_141a5d580 {
// src: PC_PDB_2019 0x141a5d580  hkbInternal::hks::HashTable* hkbInternal::hks::Metatable::toTable() const
struct FUN_141a5d580
{
    FUN_141a5d580();
};

FUN_141a5d580::FUN_141a5d580()
{
}
}   // namespace f4m_141a5d580

// @f4 0x141a5d590
namespace f4m_141a5d590 {
namespace hkbInternal {
union HksValue {
    int boolean;
    double number;
    void* ptr;
};
struct HksObject {
    unsigned int t;
    HksValue v;
};
namespace hks {
// src: PC_PDB_2019 0x141a5d590
int toboolean_reg(HksObject o) {
    const __m128i value = _mm_castps_si128(_mm_loadu_ps(reinterpret_cast<const float*>(&o)));
    if ((value.m128i_u8[0] & 0xf) != 0) {
        if ((static_cast<unsigned char>(_mm_cvtsi128_si32(value)) & 0xf) != 1 ||
            _mm_cvtsi128_si32(_mm_srli_si128(value, 8)) != 0)
            return 1;
    }
    return 0;
}
}
}
}   // namespace f4m_141a5d590

// @f4 0x141a5d5c0
namespace f4m_141a5d5c0 {
struct ValueNode_141a5d5c0 {
    uint32_t flags;                    
    uint32_t unk04;                    
    union {
        uint32_t intValue;             
        void* ptr;                     
    } data;                            
};

struct RefCounted_141a5d5c0 {
    uint32_t unk00;                    
    uint32_t unk04;                    
    uint64_t unk08;                    
    uint32_t unk10;                    
    uint32_t unk14;                    
};

int FUN_141a2daf0(void* data, uint64_t count, float* out);

int FUN_141a5d5c0(ValueNode_141a5d5c0* node, float* out)
{
    uint32_t kind = node->flags & 0xf;
    if (kind == 3) {
        *(uint32_t*)out = node->data.intValue;
        return 0;
    }
    if (kind == 4) {
        RefCounted_141a5d5c0* ref = (RefCounted_141a5d5c0*)node->data.ptr;
        uint64_t count = ref->unk08 & 0x3fffffffffffffffULL;
        float result;
        if (FUN_141a2daf0((char*)ref + 0x14, count, &result) != 0) {
            *out = result;
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_141a5d5c0

// @f4 0x141a5d950
namespace f4m_141a5d950 {
namespace hkbInternal { namespace hks {
class GenericChunkHeader {
public:
    unsigned __int64 m_flags;
};
class ChunkVisitor {
public:
    virtual ~ChunkVisitor() {}
    virtual void visit_chunk(GenericChunkHeader* obj);
};
class ReachableChunksAreValid : public ChunkVisitor {
public:
    virtual void visit_chunk(GenericChunkHeader* obj);
};
} }

// src: PC_PDB_2019 0x141a5d950
void hkbInternal::hks::ReachableChunksAreValid::visit_chunk(GenericChunkHeader* obj) {}
}   // namespace f4m_141a5d950

// @f4 0x141a5d960
namespace f4m_141a5d960 {
namespace hkbInternal {
namespace hks {

class ChunkHeader;
class ChunkVisitor;

class ReachableChunksAreValid {
public:
    virtual void visit_chunk(ChunkHeader* obj);
};

// src: PC_PDB_2019 0x141a5d960
void ReachableChunksAreValid::visit_chunk(ChunkHeader*) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a5d960

// @f4 0x141a5d970
namespace f4m_141a5d970 {
struct Obj_141a5d970
{
    void FUN_141a5d970();
};

void Obj_141a5d970::FUN_141a5d970()
{
}
}   // namespace f4m_141a5d970

// @f4 0x141a5d980
namespace f4m_141a5d980 {
extern "C" void FUN_141a47740(void* self, void* item);
extern "C" void FUN_141a46b40(void* self, void* item);

void FUN_141a5d980(void* self, void* item)
{
    if (item == 0)
        return;
    if (((unsigned __int64)item & 1) != 0)
        FUN_141a47740(self, (void*)((unsigned __int64)item & ~1ull));
    else
        FUN_141a46b40(self, item);
}
}   // namespace f4m_141a5d980

// @f4 0x141a5d9a0
namespace f4m_141a5d9a0 {
namespace hkbInternal
{
    struct lua_State;
    struct hksInstruction;
}

// The interpreter's call routine; it takes the argument count widened to 64 bits.
void FUN_141a2e3a0(hkbInternal::lua_State* s, __int64 nargs, int nresults, hkbInternal::hksInstruction const* pc);

namespace hkbInternal
{
    namespace hks
    {
        // Calls the function below the nargs arguments on the stack of s.
        // src: PC_PDB_2019 0x141a5d9a0
        void vm_call(lua_State* s, int nargs, int nresults, hksInstruction const* pc)
        {
            FUN_141a2e3a0(s, nargs, nresults, pc);
        }
    }
}
}   // namespace f4m_141a5d9a0

// @f4 0x141a5d9b0
namespace f4m_141a5d9b0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class MemoryBuffer
        {
        public:
            char* m_data;
            uint64_t m_size;
            uint64_t m_curr;
            lua_State* m_state;

            void grow();
            int write(lua_State* s, void const* data, uint64_t numBytes);
        };
    }
}

// src: PC_PDB_2019 0x141a5d9b0
int hkbInternal::hks::MemoryBuffer::write(hkbInternal::lua_State* s, void const* data, uint64_t numBytes)
{
    uint64_t remaining = numBytes;
    uint8_t const* source = (uint8_t const*)data;
    if (remaining != 0)
    {
        do
        {
            if (m_curr == m_size)
                grow();
            uint8_t value = *source;
            uint64_t offset = m_curr;
            char* buffer = m_data;
            buffer[offset] = (char)value;
            ++m_curr;
            ++source;
            --remaining;
        } while (remaining != 0);
    }
    return 0;
}
}   // namespace f4m_141a5d9b0

// @f4 0x141a5da70
namespace f4m_141a5da70 {
// src: PC_PDB_2019 0x141a5da70

float FUN_141a5da70(float x, int* e)
{
    return (float)frexp((double)x, e);
}
}   // namespace f4m_141a5da70

// @f4 0x141a5da90
namespace f4m_141a5da90 {
// src: PC_PDB_2019 0x141a5da90

float FUN_141a5da90(float x, int e)
{
    return (float)ldexp((double)x, e);
}
}   // namespace f4m_141a5da90

// @f4 0x141a5dab0
namespace f4m_141a5dab0 {
// Vtable of the script asset loader.  src: PDB 1.10.155
extern "C" const unsigned char DAT_142dfcd28[];

// Operations passed by value to the cached hash map constructor.  src: PDB 1.10.155
struct hkStringMapOperations {};

// Constructs the cached hash map at +0x18.  src: PDB 1.10.155
void FUN_1417c88c0(void* map, hkStringMapOperations ops);

// Script asset loader object.  src: PDB 1.10.155
struct hkbScriptAssetLoader {
    const void* vtable;                // +0
    uint32_t m_memSizeAndRefCount;     // +8
    char pad00c[4];
    bool m_precompileScripts;          // +0x10
    char pad011[7];
    char m_scriptEntries[0x18];        // +0x18

    hkbScriptAssetLoader();
};

// Initializes the loader, its script map and the precompile flag.  src: PC_PDB_2019 0x141a5dab0
hkbScriptAssetLoader::hkbScriptAssetLoader()
{
    m_memSizeAndRefCount = 0xffff0001;
    vtable = DAT_142dfcd28;
    m_precompileScripts = true;
    FUN_1417c88c0(m_scriptEntries, hkStringMapOperations());
}
}   // namespace f4m_141a5dab0

// @f4 0x141a5daf0
namespace f4m_141a5daf0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dfcd28[];
void FUN_1417c8910(void*);
void FUN_141a5de40(Object*);
void FUN_141a5e280(void*);

void* FUN_141a5daf0(Object* apArg1)
{
    apArg1->m0 = DAT_142dfcd28;
    FUN_141a5de40(apArg1);
    FUN_141a5e280(&apArg1->m18);
    FUN_1417c8910(&apArg1->m18);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141a5daf0

// @f4 0x141a5de40
namespace f4m_141a5de40 {
class hkbScriptAssetLoader;
class hkbScriptAssetLoader {
public:
    virtual void clearEntries();
};

extern uint8_t * DAT_14382a4d0;
extern uint32_t DAT_145b02960;
void FUN_1414b01c0(uint8_t *);
void FUN_141654f60(char *, uint8_t *);
void FUN_1417c8a70(uint8_t *);
uint8_t * FUN_1417c8d30(uint8_t *);
uint64_t FUN_1417c8d60(uint8_t *, uint8_t *);
uint8_t * FUN_1417c8d70(uint8_t *, uint8_t *);
uint64_t FUN_1417c8e20(uint8_t *, uint8_t *);
uint8_t * FUN_1417c90b0(uint8_t *, uint8_t *, uint8_t *);
extern "C" __declspec(dllimport) uint8_t * __stdcall TlsGetValue(uint32_t);

// src: PC_PDB_2019 0x141a5de40
void hkbScriptAssetLoader::clearEntries()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *this_00;
    uint8_t *v1;
    uint64_t _Var2;
    uint8_t * v3;
    char *v4;

    this_00 = (uint8_t *)(self + 0x18);
    {
    uint8_t home_8;
    v1 = FUN_1417c8d30(this_00);
    FUN_1417c90b0(this_00,&home_8,v1);
    while (home_8 != (uint8_t)0x0) {
        _Var2 = FUN_1417c8e20(this_00,v1);
        *(uint32_t *)(_Var2 + 0x10) = 0;
        if ((int)*(uint32_t *)(_Var2 + 0x14) >= 0) {
            (*(void (**)(uint8_t * *, uint64_t, uint32_t))(DAT_14382a4d0 + 0x20))(&DAT_14382a4d0,*(uint64_t *)(_Var2 + 8), *(uint32_t *)(_Var2 + 0x14) & 0x3fffffff);
        }
        *(uint64_t *)(_Var2 + 8) = 0;
        *(uint32_t *)(_Var2 + 0x14) = 0x80000000;
        FUN_1414b01c0((uint8_t *)(_Var2 + 0x18));
        *(uint32_t *)(_Var2 + 0x10) = 0;
        if ((int)*(uint32_t *)(_Var2 + 0x14) >= 0) {
            (*(void (**)(uint8_t * *, uint64_t, uint32_t))(DAT_14382a4d0 + 0x20))(&DAT_14382a4d0,*(uint64_t *)(_Var2 + 8), *(uint32_t *)(_Var2 + 0x14) & 0x3fffffff);
        }
        *(uint64_t *)(_Var2 + 8) = 0;
        *(uint32_t *)(_Var2 + 0x14) = 0x80000000;
        v3 = TlsGetValue(DAT_145b02960);
        (*(void (**)(int64_t *, uint64_t, uint64_t))(**(int64_t **)((int64_t)v3 + 0x58) + 0x10))(*(int64_t **)((int64_t)v3 + 0x58),_Var2,0x20);
        v1 = FUN_1417c8d70(this_00,v1);
        FUN_1417c90b0(this_00,&home_8,v1);
    }
    }
    {
    uint8_t home_8;
    v1 = FUN_1417c8d30(this_00);
    FUN_1417c90b0(this_00,&home_8,v1);
    while (home_8 != (uint8_t)0x0) {
        v4 = (char *)FUN_1417c8d60(this_00,v1);
        FUN_141654f60(v4,(uint8_t *)&DAT_14382a4d0);
        v1 = FUN_1417c8d70(this_00,v1);
        FUN_1417c90b0(this_00,&home_8,v1);
    }
    }
    FUN_1417c8a70(this_00);
    return;
}
}   // namespace f4m_141a5de40

// @f4 0x141a5dfd0
namespace f4m_141a5dfd0 {
struct Obj_141a5dfd0
{
    char pad[24];
    char f;
    void* FUN_141a5dfd0();
};

void* Obj_141a5dfd0::FUN_141a5dfd0()
{
    return &f;
}
}   // namespace f4m_141a5dfd0

// @f4 0x141a5dfe0
namespace f4m_141a5dfe0 {
// src: PC_PDB_2019 0x141a5dfe0

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkbScriptAssetLoader
{
public:
    struct ScriptEntry
    {
    };
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStorageStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStorageStringMap();
};

template<class T, class Alloc>
hkStorageStringMap<T, Alloc>::hkStorageStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStorageStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>;
}   // namespace f4m_141a5dfe0
