// src/f4staging/f4blk_1420b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420b0250
namespace f4m_1420b0250 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {

template <class T>
int ReadU30(const T*& p);

struct NamespaceInfo {
    int Kind; // +0x00
    char pad04[0x14]; // total 0x18

    bool IsPublic() const {
        return Kind == 0 || Kind == 4;
    }
};

struct Multiname {
    int Ind; // +0x00
    char pad04[8];
    int Kind; // +0x0c
};

struct ConstPool_1420b0250 {
    char pad00[0x58];
    NamespaceInfo* Namespaces; // +0x58
    char pad60[0x10];
    const unsigned char** NamespaceSets; // +0x70
    char pad78[0x28];
    NamespaceInfo AnyNamespace; // +0xa0

    const NamespaceInfo& GetNamespace(unsigned __int64 ind) const {
        return ind == 0 ? AnyNamespace : Namespaces[ind];
    }

    bool HasPublicNamespace_1420b0250(const Multiname& mn) const;
};

bool ConstPool_1420b0250::HasPublicNamespace_1420b0250(const Multiname& mn) const {
    switch (mn.Kind & 3) {
    case 0:
    case 1:
        return GetNamespace(mn.Ind).IsPublic();
    }
    const unsigned char* ptr = NamespaceSets[mn.Ind];
    unsigned int count = static_cast<unsigned int>(ReadU30<unsigned char>(ptr));
    for (unsigned int i = 0; i < count; ++i) {
        unsigned int nsInd = static_cast<unsigned int>(ReadU30<unsigned char>(ptr));
        if (GetNamespace(nsInd).IsPublic()) {
            return true;
        }
    }
    return false;
}

}
}
}
}
}   // namespace f4m_1420b0250

// @f4 0x1420b03c0
namespace f4m_1420b03c0 {
extern uint64_t FUN_1422931e0(uint64_t);

uint8_t FUN_1420b03c0(int64_t argument1)
{
  int64_t value1;

  value1 = FUN_1422931e0((uint64_t)(*(uint64_t *)(argument1 + -0x30)));
  if ((value1 == 0) || (*(int64_t *)(value1 + 0x28) == 0)) {
    return 0;
  }
  return 1;
}
}   // namespace f4m_1420b03c0

// @f4 0x1420b04e0
namespace f4m_1420b04e0 {
struct Node_1420b04e0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140(void* arg) = 0;

    uint64_t field08;
    void* field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t field88;
    uint64_t field90;
    uint64_t field98;
    uint64_t fieldA0;
    uint64_t fieldA8;
    uint64_t fieldB0;
    uint64_t fieldB8;
    uint64_t fieldC0;
    uint64_t fieldC8;
    uint64_t fieldD0;
    uint64_t fieldD8;
    uint64_t fieldE0;
    uint64_t fieldE8;
    uint64_t fieldF0;
    uint64_t fieldF8;
    uint64_t field100;
    uint64_t field108;
    uint64_t field110;
    uint64_t field118;
    uint64_t field120;
    uint64_t field128;
    uint64_t field130;
    uint64_t field138;
    uint64_t field140;
    uint64_t field148;
    uint64_t field150;
    void* field158;
};

void FUN_14208ad80(Node_1420b04e0* obj, void* arg);
void FUN_1421097b0(void* target, uint32_t reserved, void* value);

bool FUN_1420b04e0(Node_1420b04e0* obj, void* arg)
{
    obj->unk20();
    FUN_14208ad80(obj, arg);
    FUN_1421097b0(obj->field10, 0, obj->field158);
    obj->unk140(obj->field158);
    return true;
}
}   // namespace f4m_1420b04e0

// @f4 0x1420b0540
namespace f4m_1420b0540 {
struct Notifier_1420bdfc0;

struct Object_1420b0540;
struct Object2_1420b0540;

struct Object_1420b0540
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2_1420b0540
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void* unk70(void*, __int64, int);
};

extern Notifier_1420bdfc0* DAT_146577eb0;
void* FUN_142936d44(void*, void*, __int64);

void FUN_1420b0540(Object_1420b0540* apArg1, void* apArg2)
{
    if (apArg1->m20 == 0)
    {
        __int64 cur = strlen((const char*)apArg2);
        void* result = (*reinterpret_cast<Object2_1420b0540**>(&DAT_146577eb0))->unk70(apArg1->m18, cur + 1, 0);
        FUN_142936d44(result, apArg2, cur + 1);
        apArg1->m20 = result;
    }
}
}   // namespace f4m_1420b0540

// @f4 0x1420b05c0
namespace f4m_1420b05c0 {
// Empty stub: returns immediately without touching any state.
void FUN_1420b05c0() {
}
}   // namespace f4m_1420b05c0

// @f4 0x1420b05d0
namespace f4m_1420b05d0 {
// Empty stub: returns immediately without touching any state.
void FUN_1420b05d0() {
}
}   // namespace f4m_1420b05d0

// @f4 0x1420b05e0
namespace f4m_1420b05e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {

struct DetailData
{
    uint8_t unknown008[0x80];
    uint64_t unknown088;
};

struct Detail : DetailData
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
};

struct Traits
{
    uint8_t unknown000[0xc8];
    Detail* unknown0c8;
};

}
}
}
}

void FUN_1420b05e0(const Scaleform::GFx::AS3::ClassTraits::Traits* object)
{
    Scaleform::GFx::AS3::ClassTraits::Detail* detail = object->unknown0c8;
    if (detail->unknown088 != 0)
        return;
    detail->unknown050();
}
}   // namespace f4m_1420b05e0

// @f4 0x1420b0600
namespace f4m_1420b0600 {
namespace Scaleform {
    namespace GFx {
        namespace AS3 {
            class Value {};

            struct EmptyBase1 {};
            struct EmptyBase2 {};

            class GASRefCountBase : public EmptyBase1, public EmptyBase2 {
            public:
                virtual void v0();
                virtual void v1();
                virtual void v2();
                virtual void v3();
                virtual void v4();
                virtual void v5();
                virtual void v6();
                virtual void v7();
                virtual void v8();
                virtual void v9();
                virtual void v10();
                virtual void v11();
                virtual void v12();
                virtual void v13();
                virtual void v14();
                virtual void v15();
                virtual void v16();
                virtual void v17();
                virtual void v18();
                virtual void v19();
                virtual void v20();
                virtual void v21();
                virtual void v22();
                uint8_t pad[32];
            };

            class Object : public GASRefCountBase {
            public:
                virtual void InitPrototype(Object& obj) const;
                uint8_t pad_obj[16];
            };

            class Class : public Object {
            public:
                virtual void InitPrototype(Object& obj) const;
                void InitPrototypeFromVTable(Object& obj, Value (Class::*fn)(const Value&) const) const;

            protected:
                void AddConstructor(Object& obj) const;

            private:
                Value ConvertCheckType(const Value& v) const;

            public:
                Class* ParentClass;
                Object* pPrototype;
            };
        }
    }
}

// src: PC_PDB_2019 0x1420b0600
void Scaleform::GFx::AS3::Class::InitPrototype(Object& obj) const {
    if (ParentClass != nullptr) {
        ParentClass->InitPrototype(obj);
    }
    InitPrototypeFromVTable(obj, &Class::ConvertCheckType);
    AddConstructor(obj);
}
}   // namespace f4m_1420b0600

// @f4 0x1420b0670
namespace f4m_1420b0670 {
void FUN_14207b3a0();

void FUN_1420b0670(void)
{
    FUN_14207b3a0();
    return;
}
}   // namespace f4m_1420b0670

// @f4 0x1420b08a0
namespace f4m_1420b08a0 {
// addr: 0x1420b08a0
// src: reasoned

extern "C" void FUN_1420885d0(void);
extern "C" void FUN_1420b0680(void* this_ptr, void* obj, void* cb);

struct As3MethodPair_1420b08a0
{
    void* func;
    uint32_t pad;
};

void FUN_1420b08a0(void* this_ptr, void* obj)
{
    As3MethodPair_1420b08a0 pair;
    pair.pad = 0;
    pair.func = (void*)&FUN_1420885d0;
    As3MethodPair_1420b08a0 copy = pair;
    FUN_1420b0680(this_ptr, obj, &copy);
}
}   // namespace f4m_1420b08a0
