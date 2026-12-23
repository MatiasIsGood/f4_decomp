// src/f4staging/f4blk_1417d0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1417da270
namespace f4m_1417da270 {
extern void FUN_1419327a0(uint64_t, uint64_t, uint64_t);

void FUN_1417da270(int64_t argument1,int argument2)
{
  FUN_1419327a0((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)(*(uint32_t *)(argument1 + 0x2c)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace f4m_1417da270

// @f4 0x1417da290
namespace f4m_1417da290 {
extern void FUN_1419327a0(uint64_t, uint64_t, uint64_t);

void FUN_1417da290(int64_t argument1,int argument2)
{
  FUN_1419327a0((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)(*(uint32_t *)(argument1 + 0x2c)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace f4m_1417da290

// @f4 0x1417da2b0
namespace f4m_1417da2b0 {
extern void FUN_1419327a0(uint64_t, uint64_t, uint64_t);
extern void FUN_141938920(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_1419389d0(uint64_t);

void FUN_1417da2b0(int64_t argument1,int64_t argument2)
{
  uint8_t value1;
  uint8_t value2;
  uint64_t value3;
  uint8_t buffer18 [16];

  FUN_141938920((uint64_t)(buffer18), (uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(argument2));
  value1 = *(uint8_t *)(argument2 + 0x19);
  value2 = *(uint8_t *)(argument2 + 0x18);
  value3 = FUN_1419389d0((uint64_t)(buffer18));
  FUN_1419327a0((uint64_t)(value2), (uint64_t)(value1), (uint64_t)(value3));
  return;
}
}   // namespace f4m_1417da2b0

// @f4 0x1417da300
namespace f4m_1417da300 {
class hkClass;
class hkVtableClassRegistry;
class hkClassNameRegistry;
class hkDataObjectImpl;

class hkClassMember {
public:
    enum Type { TYPE_VOID };
};

struct hkVariant {
    void* m_object;
    const hkClass* m_class;
};

class hkVariantDataUtil {
public:
    static hkVariant getObject(hkClassMember::Type, const hkClass*, const hkVtableClassRegistry*, const hkClassNameRegistry*, const void*);
};

class hkDataWorldNative_7da300 {
public:
    const hkClassNameRegistry* getNameRegistry() const { return m_names; }
    const hkVtableClassRegistry* getVtableRegistry() const { return m_vtables; }

    void* m_methods;
    void* m_classRegistry;
    const hkClassNameRegistry* m_names;
    const hkVtableClassRegistry* m_vtables;
};

hkDataObjectImpl* FUN_1417d9230(const hkVariant&, hkDataWorldNative_7da300*, bool);

class hkDataArrayNative_7da300 {
public:
    virtual hkDataObjectImpl* asObject(int index) const;
    unsigned long long referenceState;
    hkDataWorldNative_7da300* m_world;
    void* m_address;
    int m_arraySize;
    int m_elementStride;
    hkClassMember::Type m_nativeType;
    hkClassMember::Type m_nativeSubType;
    const hkClass* m_class;
};

template <typename T>
static inline T* hkAddByteOffset(T* base, intptr_t offset)
{
    return reinterpret_cast<T*>(reinterpret_cast<char*>(base) + offset);
}

// src: PC_PDB_2019 0x1417da300
hkDataObjectImpl* hkDataArrayNative_7da300::asObject(int index) const
{
    hkVariant v = hkVariantDataUtil::getObject(
        m_nativeType,
        m_class,
        m_world->getVtableRegistry(),
        m_world->getNameRegistry(),
        hkAddByteOffset(m_address, index * m_elementStride));
    if (v.m_object && v.m_class) {
        return FUN_1417d9230(v, m_world, false);
    }
    return 0;
}
}   // namespace f4m_1417da300

// @f4 0x1417da380
namespace f4m_1417da380 {
// hkDataObjectNative::asObject(const _hkDataObject_MemberHandle* handle)
// src: PC_PDB_2019 0x1417da380 (Havok/Common/Serialize/Data/Native/hkDataObjectNative.cpp)
// Reads the object pointed to by a member and wraps it as a native data object (null if empty).

class hkClass;
class hkVtableClassRegistry;
class hkClassNameRegistry;
struct _hkDataObject_MemberHandle;

// src: Havok (hkClassMember)
class hkClassMember
{
public:
    enum Type
    {
        TYPE_VOID = 0
    };

    Type getType() const { return (Type)m_type; }
    const hkClass* getClass() const;

    const char* m_name;             // 00
    const hkClass* m_class;         // 08
    const void* m_enum;             // 10
    unsigned char m_type;           // 18
};

// src: Havok (hkVariant)
struct hkVariant
{
    void* m_object;
    const hkClass* m_class;
};

// src: Havok (hkVariantDataUtil)
class hkVariantDataUtil
{
public:
    static hkVariant getObject(hkClassMember::Type type, const hkClass* klass, const hkVtableClassRegistry* vtableReg,
                               const hkClassNameRegistry* classReg, const void* data);
};

// src: Havok (hkClassMemberAccessor)
class hkClassMemberAccessor;
void* FUN_1419389c0(const hkClassMemberAccessor* accessor);    // hkClassMemberAccessor::getAddress (not bound yet)

class hkClassMemberAccessor
{
public:
    hkClassMemberAccessor(void* object, const hkClassMember* member);
    void* getAddress() const { return FUN_1419389c0(this); }

    // Reads the object the member points to (inline accessor helper; the member's type and the registries are
    // fetched by the caller).
    hkVariant getObject(hkClassMember::Type type, const hkClassMember* member, const hkVtableClassRegistry* vtableReg, const hkClassNameRegistry* classReg) const
    {
        return hkVariantDataUtil::getObject(type, member->getClass(), vtableReg, classReg, getAddress());
    }

    void* m_address;
    const hkClassMember* m_member;
};

// src: Havok (hkClassAccessor)
class hkClassAccessor
{
public:
    void* m_object;                 // 00
    const hkClass* m_klass;         // 08
};

class hkDataObjectImpl;

// src: PC_PDB_2019 (hkDataWorldNative, fields used here)
class hkDataWorldNative
{
public:
    void* m_vtable;                                 // 00
    unsigned int m_memSizeAndRefCount;              // 08
    const hkClassNameRegistry* m_classReg;          // 10
    const hkVtableClassRegistry* m_vtables;         // 18
};

// hkNativeDataObjectImplCreate (not bound yet)
hkDataObjectImpl* FUN_1417d9230(hkVariant& v, hkDataWorldNative* world, bool isOwned);

// src: PC_PDB_2019
class hkDataObjectNative
{
public:
    virtual hkDataObjectImpl* asObject(const _hkDataObject_MemberHandle* handle);

    unsigned int m_externalCount;   // 08
    hkClassAccessor m_object;       // 10
    hkDataWorldNative* m_world;     // 20
    bool m_hasOwnedRef;             // 28
};

hkDataObjectImpl* hkDataObjectNative::asObject(const _hkDataObject_MemberHandle* handle)
{
    const hkClassMember* member = reinterpret_cast<const hkClassMember*>(handle);
    hkClassMemberAccessor acc(m_object.m_object, member);
    hkVariant v = acc.getObject(member->getType(), member, m_world->m_vtables, m_world->m_classReg);
    if (v.m_object && v.m_class)
        return FUN_1417d9230(v, m_world, false);
    return 0;
}
}   // namespace f4m_1417da380

// @f4 0x1417da440
namespace f4m_1417da440 {
extern void FUN_141932690(uint64_t, uint64_t);

void FUN_1417da440(int64_t argument1,int argument2)
{
  FUN_141932690((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace f4m_1417da440

// @f4 0x1417da460
namespace f4m_1417da460 {
struct LockGuard_1417da460 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Config_1417da460 {
    uint64_t unk00;
    uint64_t unk08;
    void* value;
    uint8_t flag;
};

void FUN_141938920(LockGuard_1417da460* guard, void* value, void* config);
void* FUN_1419389d0(LockGuard_1417da460* guard);
void FUN_141932690(uint32_t flag, void* result);

void FUN_1417da460(Config_1417da460* owner, Config_1417da460* config)
{
    LockGuard_1417da460 guard;
    FUN_141938920(&guard, owner->value, config);
    uint8_t flag = config->flag;
    void* result = FUN_1419389d0(&guard);
    FUN_141932690(flag, result);
}
}   // namespace f4m_1417da460

// @f4 0x1417da4a0
namespace f4m_1417da4a0 {
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }
    hkResultEnum m_enum;
};

struct hkClassMember
{
    enum Type
    {
        TYPE_VOID, TYPE_BOOL, TYPE_CHAR, TYPE_INT8, TYPE_UINT8, TYPE_INT16, TYPE_UINT16,
        TYPE_INT32, TYPE_UINT32, TYPE_INT64, TYPE_UINT64, TYPE_REAL, TYPE_VECTOR4,
        TYPE_QUATERNION, TYPE_MATRIX3, TYPE_ROTATION, TYPE_QSTRANSFORM, TYPE_MATRIX4,
        TYPE_TRANSFORM, TYPE_ZERO, TYPE_POINTER, TYPE_FUNCTIONPOINTER, TYPE_ARRAY,
        TYPE_INPLACEARRAY, TYPE_ENUM, TYPE_STRUCT, TYPE_SIMPLEARRAY, TYPE_HOMOGENEOUSARRAY,
        TYPE_VARIANT, TYPE_CSTRING, TYPE_ULONG, TYPE_FLAGS, TYPE_HALF, TYPE_STRINGPTR,
        TYPE_RELARRAY, TYPE_MAX
    };
};

struct hkStridedBasicArray
{
    hkClassMember::Type m_type;
    int m_tupleSize;
    void* m_data;
    int m_size;
    int m_stride;
};

class hkDataArrayImpl
{
public:
    virtual ~hkDataArrayImpl();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int getSize() const;
    virtual hkResult asStridedBasicArray(hkStridedBasicArray& arrOut);
    int m_count;
};

class hkDataArrayNative : public hkDataArrayImpl
{
public:
    virtual hkResult asStridedBasicArray(hkStridedBasicArray& arrOut);
    void* m_world;
    void* m_address;
    int m_arraySize;
    int m_elementStride;
    hkClassMember::Type m_nativeType;
    hkClassMember::Type m_nativeSubType;
    const void* m_class;
    void* m_dataType;
    int m_tupleCount;
    void* m_arrayObject;
};

// src: PC_PDB_2019 0x1417da4a0
hkResult hkDataArrayNative::asStridedBasicArray(hkStridedBasicArray& arrOut)
{
    arrOut.m_tupleSize = 1;
    arrOut.m_type = m_nativeType;
    switch (m_nativeType)
    {
        case hkClassMember::TYPE_ENUM:
        case hkClassMember::TYPE_FLAGS:
            arrOut.m_type = m_nativeSubType;
            arrOut.m_tupleSize = 1;
            break;
        case hkClassMember::TYPE_VECTOR4:
        case hkClassMember::TYPE_QUATERNION:
            arrOut.m_tupleSize = 4;
            arrOut.m_type = hkClassMember::TYPE_REAL;
            break;
        case hkClassMember::TYPE_MATRIX3:
        case hkClassMember::TYPE_ROTATION:
        case hkClassMember::TYPE_QSTRANSFORM:
            arrOut.m_tupleSize = 12;
            arrOut.m_type = hkClassMember::TYPE_REAL;
            break;
        case hkClassMember::TYPE_MATRIX4:
        case hkClassMember::TYPE_TRANSFORM:
            arrOut.m_tupleSize = 16;
            arrOut.m_type = hkClassMember::TYPE_REAL;
            break;
        default:
            break;
    }
    arrOut.m_size = getSize();
    arrOut.m_stride = m_elementStride;
    arrOut.m_data = m_address;
    return HK_SUCCESS;
}
}   // namespace f4m_1417da4a0

// @f4 0x1417da580
namespace f4m_1417da580 {
extern void FUN_141932870(uint64_t, uint64_t);

void FUN_1417da580(int64_t argument1,int argument2)
{
  FUN_141932870((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace f4m_1417da580

// @f4 0x1417da5a0
namespace f4m_1417da5a0 {
extern void FUN_141932870(uint64_t, uint64_t);
extern void FUN_141938920(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_1419389d0(uint64_t);

void FUN_1417da5a0(int64_t argument1,int64_t argument2)
{
  uint8_t value1;
  uint64_t value2;
  uint8_t buffer18 [16];

  FUN_141938920((uint64_t)(buffer18), (uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(argument2));
  value1 = *(uint8_t *)(argument2 + 0x18);
  value2 = FUN_1419389d0((uint64_t)(buffer18));
  FUN_141932870((uint64_t)(value1), (uint64_t)(value2));
  return;
}
}   // namespace f4m_1417da5a0

// @f4 0x1417da5e0
namespace f4m_1417da5e0 {
extern void FUN_141933250(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1417da5e0(int64_t argument1,int argument2)
{
  FUN_141933250((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)(*(uint32_t *)(argument1 + 0x40)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)), (uint64_t)(*(int64_t *)(argument1 + 0x10) + 0x158));
  return;
}
}   // namespace f4m_1417da5e0

// @f4 0x1417da610
namespace f4m_1417da610 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    Object3* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x158];
    unsigned char m158; // +0x158
};

int FUN_1417c4ce0(void*);
void FUN_141933250(int, int, void*, void*);
void FUN_141938920(void*, void*, void*);
void* FUN_1419389d0(void*);

void FUN_1417da610(Object* apArg1, Object2* apArg2)
{
    unsigned char tmp[16];
    FUN_141938920(tmp, apArg1->m10, apArg2);
    int value2 = apArg2->m18;
    Object3* value3 = apArg1->m20;
    void* result2 = FUN_1419389d0(tmp);
    int result3 = FUN_1417c4ce0(apArg2);
    FUN_141933250(value2, result3, result2, &value3->m158);
}
}   // namespace f4m_1417da610

// @f4 0x1417da680
namespace f4m_1417da680 {
void FUN_141938370();

void FUN_1417da680(void)
{
    FUN_141938370();
    return;
}
}   // namespace f4m_1417da680

// @f4 0x1417da690
namespace f4m_1417da690 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    unsigned char m19; // +0x19
};

void* FUN_141932840(int, int, void*, __int64);
void* FUN_141938920(void*, void*, void*);
void* FUN_1419389d0(void*);

void FUN_1417da690(Object* apArg1, Object2* apArg2, int apArg3)
{
    unsigned char tmp[16];
    FUN_141938920(tmp, apArg1->m10, apArg2);
    int value2 = apArg2->m19;
    int value3 = apArg2->m18;
    FUN_141932840(value3, value2, (FUN_1419389d0(tmp)), (__int64)apArg3);
}
}   // namespace f4m_1417da690

// @f4 0x1417da700
namespace f4m_1417da700 {
struct Self_1417da700 {
    uint64_t unk00;   
    uint64_t unk08;   
    void* unk10;      
};

struct Arg_1417da700 {
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint8_t unk18;    
};

struct Local_1417da700 {
    uint64_t unk00;   
    uint64_t unk08;   
};

void FUN_141938920(Local_1417da700* local, void* data, Arg_1417da700* arg);
void* FUN_1419389d0(Local_1417da700* local);
void FUN_1419326c0(int flag, void* result, float value);

void FUN_1417da700(Self_1417da700* self, Arg_1417da700* arg, float value)
{
    Local_1417da700 local;
    FUN_141938920(&local, self->unk10, arg);
    uint8_t flag = arg->unk18;
    void* result = FUN_1419389d0(&local);
    FUN_1419326c0(flag, result, value);
}
}   // namespace f4m_1417da700

// @f4 0x1417da750
namespace f4m_1417da750 {
struct Obj_1417da750
{
    void FUN_1417da750();
};

void Obj_1417da750::FUN_1417da750()
{
}
}   // namespace f4m_1417da750

// @f4 0x1417da760
namespace f4m_1417da760 {
struct Context_1417da760
{
    uint8_t unk00[0x10];               
    void* source;                      
};

struct Item_1417da760
{
    uint8_t unk00[0x1c];               
    uint16_t flags;                    
};

struct Holder_1417da760
{
    uint8_t unk00[0x10];               
    void* first;                       
    void* second;                      
};

struct Local_1417da760
{
    uint64_t unk00;                    
    uint64_t unk08;                    
};

void FUN_141938920(Local_1417da760* local, void* source, Item_1417da760* item);
void* FUN_1419389d0(Local_1417da760* local);
void* FUN_1417c4cc0(Item_1417da760* item);
void* FUN_1419335d0(void* first, void* second, void* value, bool flag);

void* FUN_1417da760(Context_1417da760* context, Item_1417da760* item, Holder_1417da760* holder)
{
    bool flag = ((item->flags >> 9) & 1) == 0;
    Local_1417da760 local;
    FUN_141938920(&local, context->source, item);

    if (holder != 0) {
        void* first = holder->first;
        void* second = holder->second;
        void* value = FUN_1419389d0(&local);
        return FUN_1419335d0(second, first, value, flag);
    }

    void* found = FUN_1417c4cc0(item);
    if (found == 0)
        return 0;

    void* value = FUN_1419389d0(&local);
    void* owner = FUN_1417c4cc0(item);
    return FUN_1419335d0(owner, 0, value, flag);
}
}   // namespace f4m_1417da760

// @f4 0x1417da810
namespace f4m_1417da810 {
struct StringHolder_1417da810
{
    uint64_t unk00;
    uint64_t unk08;
    void* text;
};

struct ByteRecord_1417da810
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t flag;
};

void FUN_141938920(void* local, void* text, void* source);
uint64_t FUN_1419389d0(void* local);
void FUN_141932890(uint32_t flag, uint64_t value, void* output);

void FUN_1417da810(StringHolder_1417da810* holder, ByteRecord_1417da810* record, void* output)
{
    uint64_t local[2];
    FUN_141938920(local, holder->text, record);
    uint32_t flag = record->flag;
    uint64_t value = FUN_1419389d0(local);
    FUN_141932890(flag, value, output);
}
}   // namespace f4m_1417da810

// @f4 0x1417da860
namespace f4m_1417da860 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

int FUN_1417c4ce0(void*);
void FUN_1419330b0(int, int, void*, void*, int);
void FUN_141938920(void*, void*, void*, int);
void* FUN_1419389d0(void*);

void FUN_1417da860(Object* apArg1, Object2* apArg2, void* apArg3, int apArg4)
{
    unsigned char tmp[16];
    FUN_141938920(tmp, apArg1->m10, apArg2, apArg4);
    int value2 = apArg2->m18;
    void* result2 = FUN_1419389d0(tmp);
    int result3 = FUN_1417c4ce0(apArg2);
    FUN_1419330b0(value2, result3, apArg3, result2, apArg4);
}
}   // namespace f4m_1417da860

// @f4 0x1417da8e0
namespace f4m_1417da8e0 {
struct hkClassMember {
    enum Type {
        TYPE_VOID = 0
    };
};

struct hkDataWorldNative;
struct _hkDataObject_MemberHandle;

struct hkClassAccessor_7da8e0 {
    uint8_t unk00[0x10];
};

struct hkDataObjectImpl {
    uint8_t unk00[0x10];
};

struct hkHalf {
    short m_value;
};

struct hkClassMemberAccessor {
    uint8_t unk00[0x10];
};

struct hkVariantDataUtil {
    static void setReal(hkClassMember::Type type, void* data, float value);
};

class hkDataObjectNative_7da8e0 : public hkDataObjectImpl {
public:
    hkClassAccessor_7da8e0 m_object;
    hkDataWorldNative* m_world;
    uint8_t m_hasOwnedRef;

    virtual void assign(const _hkDataObject_MemberHandle* handle, hkHalf r);
};

extern "C" void FUN_141938920(hkClassMemberAccessor* acc, void* data, const hkClassMember* member);
extern "C" void* FUN_1419389d0(hkClassMemberAccessor* acc);
extern "C" void FUN_1419326c0(hkClassMember::Type type, void* data, float value);

// src: PC_PDB_2019 0x1417da8e0
void hkDataObjectNative_7da8e0::assign(const _hkDataObject_MemberHandle* handle, hkHalf r)
{
    hkClassMemberAccessor acc;
    FUN_141938920(&acc, *(void**)((uint8_t*)this + 0x10), (const hkClassMember*)handle);
    int bits = (int)r.m_value << 16;
    hkClassMember::Type type = (hkClassMember::Type)(uint8_t)((const uint8_t*)handle + 0x18)[0];
    void* address = FUN_1419389d0(&acc);
    FUN_1419326c0(type, address, *(float*)&bits);
}
}   // namespace f4m_1417da8e0

// @f4 0x1417da930
namespace f4m_1417da930 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18;
    unsigned char m19;
};

void FUN_141932840(int, int, void*, void*);
void FUN_141938920(void*, void*, void*);
void* FUN_1419389d0(void*);

void FUN_1417da930(Object* apArg1, Object2* apArg2, void* apArg3)
{
    unsigned char tmp[16];
    auto t1 = apArg1->m10;
    FUN_141938920(tmp, t1, apArg2);
    int value3 = apArg2->m19;
    int value2 = apArg2->m18;
    void* result2 = FUN_1419389d0(tmp);
    FUN_141932840(value2, value3, result2, apArg3);
}
}   // namespace f4m_1417da930

// @f4 0x1417da9a0
namespace f4m_1417da9a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    uint8_t pad18[0x10];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    void* m30; // +0x30
    uint8_t pad38[0x10];
    void* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void FUN_141932e40(void*, void*, int, void*);

void FUN_1417da9a0(Object* apArg1)
{
    FUN_141932e40(apArg1->m10->m20, apArg1->m48, apArg1->m28, apArg1->m30);
}
}   // namespace f4m_1417da9a0

// @f4 0x1417da9c0
namespace f4m_1417da9c0 {
// src: PC_PDB_2019 0x1417da9c0
extern "C" void* FUN_1417da9c0()
{
    return NULL;
}
}   // namespace f4m_1417da9c0

// @f4 0x1417da9d0
namespace f4m_1417da9d0 {
struct Obj_1417da9d0
{
    void FUN_1417da9d0();
};

void Obj_1417da9d0::FUN_1417da9d0()
{
}
}   // namespace f4m_1417da9d0

// @f4 0x1417da9e0
namespace f4m_1417da9e0 {
struct Obj_1417da9e0
{
    void FUN_1417da9e0();
};

void Obj_1417da9e0::FUN_1417da9e0()
{
}
}   // namespace f4m_1417da9e0

// @f4 0x1417da9f0
namespace f4m_1417da9f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_1417d9ad0(Object*, void*, void*, void*);

void FUN_1417da9f0(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_1417d9ad0(apArg1, apArg1->m18, apArg2, apArg3);
}
}   // namespace f4m_1417da9f0

// @f4 0x1417daa00
namespace f4m_1417daa00 {
// src: PC_PDB_2019 0x1417daa00  hkClassAccessor::getAddress
struct hkClassAccessor
{
    void* addr;               // 0x00
    void* getAddress() const;
};

void* hkClassAccessor::getAddress() const
{
    return addr;
}
}   // namespace f4m_1417daa00

// @f4 0x1417daa10
namespace f4m_1417daa10 {
typedef uint64_t (*Callback0R)(void);
extern void FUN_1417d9c00(uint64_t, uint64_t);

void FUN_1417daa10(int64_t *argument1,uint64_t argument2)
{
  uint64_t value1;

  value1 = ((Callback0R)(*(uint64_t *)(*argument1 + 0x10)))();
  FUN_1417d9c00((uint64_t)(value1), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_1417daa10

// @f4 0x1417daa30
namespace f4m_1417daa30 {
struct Worker_1417daa30;

struct Element_1417daa30 {
    void* unk00;                    
    void* unk08;                    
    void* unk10;                    
    void* unk18;                    
};

struct OutputArray_1417daa30 {
    Element_1417daa30* elements;    
    int32_t count;                  
};

struct Context_1417daa30 {
    void* unk00;                    
    void* unk08;                    
    Worker_1417daa30* worker;       
    void* unk18;                    
};
int FUN_1414ffa70(void*);
void* FUN_1414ff950(Worker_1417daa30* worker, int index);
void FUN_1417d9ad0(Context_1417daa30* context, void* arg, void* value, Element_1417daa30* element);
void* FUN_1414ffdb0(Worker_1417daa30* worker, int index);
void* FUN_1414ff420(void*);

void FUN_1417daa30(Context_1417daa30* context, OutputArray_1417daa30* output)
{
    Element_1417daa30* end = output->elements + output->count;
    Worker_1417daa30* worker = context->worker;
    if (!worker)
        return;

    do {
        int n = FUN_1414ffa70(worker);
        end -= n;
        for (int i = 0; i < n; ++i) {
            Element_1417daa30* element = end + i;
            void* value = FUN_1414ff950(worker, i);
            FUN_1417d9ad0(context, context->unk18, value, element);
            element->unk18 = FUN_1414ffdb0(worker, i);
        }
        worker = reinterpret_cast<Worker_1417daa30*>(FUN_1414ff420(worker));
    } while (worker != 0);
}
}   // namespace f4m_1417daa30

// @f4 0x1417dab00
namespace f4m_1417dab00 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hkClass;
class hkDataClassImpl;
const char* FUN_1414ff3b0(const hkClass*);

class hkDataWorldNative
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual hkDataClassImpl* findClass(const char* name);
};

class hkDataArrayNative
{
public:
    const hkDataClassImpl* getClass() const;
    uint8_t pad0[0x10];
    hkDataWorldNative* m_world;
    void* m_address;
    int m_arraySize;
    int m_elementStride;
    int m_nativeType;
    int m_nativeSubType;
    const hkClass* m_class;
};

// src: PC_PDB_2019 0x1417dab00
const hkDataClassImpl* hkDataArrayNative::getClass() const
{
    if (m_class != 0)
    {
        return m_world->findClass(FUN_1414ff3b0(m_class));
    }
    return 0;
}
}   // namespace f4m_1417dab00

// @f4 0x1417dab50
namespace f4m_1417dab50 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    Object2* m20; // +0x20
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

void* FUN_1414ff3b0(void*);

int FUN_1417dab50(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        Object3* value = apArg1->m20->m0;
        void* result = FUN_1414ff3b0(apArg1->m18);
        return ((int (*)(void*, void*))value->m50)(apArg1->m20, result);
    }
    return 0;
}
}   // namespace f4m_1417dab50

// @f4 0x1417daba0
namespace f4m_1417daba0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_1414ff9f0(void*);

void FUN_1417daba0(Object* apArg1)
{
    FUN_1414ff9f0(apArg1->m10);
}
}   // namespace f4m_1417daba0

// @f4 0x1417dabb0
namespace f4m_1417dabb0 {
extern uint64_t FUN_1414ff950(uint64_t);
extern uint64_t FUN_1414ffdb0(uint64_t, uint64_t);
extern void FUN_1417d9ad0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1417dabb0(int64_t argument1,uint32_t argument2,int64_t argument3)
{
  uint64_t value1;

  value1 = FUN_1414ff950((uint64_t)(*(uint64_t *)(argument1 + 0x10)));
  FUN_1417d9ad0((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x18)), (uint64_t)(value1), (uint64_t)(argument3));
  value1 = FUN_1414ffdb0((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(argument2));
  *(uint64_t *)(argument3 + 0x18) = value1;
  return;
}
}   // namespace f4m_1417dabb0

// @f4 0x1417dac10
namespace f4m_1417dac10 {
struct SourceObject_1417dac10
{
    uint64_t unk00;              
    uint64_t unk08;              
    void* value;                 
    void* source;                
};

struct OutputObject_1417dac10
{
    void* first;                 
    void* second;                
};

struct LocalState_1417dac10
{
    uint8_t status;              
};

LocalState_1417dac10* FUN_1414ffaa0(void* source, LocalState_1417dac10* local);

OutputObject_1417dac10* FUN_1417dac10(SourceObject_1417dac10* source, OutputObject_1417dac10* output)
{
    void* value = source->value;
    void* sourcePtr = source->source;
    output->first = value;

    LocalState_1417dac10 local;
    LocalState_1417dac10* state = FUN_1414ffaa0(sourcePtr, &local);
    output->second = (state->status != 0) ? 0 : sourcePtr;
    return output;
}
}   // namespace f4m_1417dac10

// @f4 0x1417dac60
namespace f4m_1417dac60 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_1414ff820(void*);

void FUN_1417dac60(Object* apArg1)
{
    FUN_1414ff820(apArg1->m10);
}
}   // namespace f4m_1417dac60

// @f4 0x1417dac70
namespace f4m_1417dac70 {
extern uint64_t FUN_1414ff720(uint64_t);
extern uint64_t FUN_1414ffbd0(uint64_t, uint64_t);
extern void FUN_1417d9ad0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1417dac70(int64_t argument1,uint32_t argument2,int64_t argument3)
{
  uint64_t value1;

  value1 = FUN_1414ff720((uint64_t)(*(uint64_t *)(argument1 + 0x10)));
  FUN_1417d9ad0((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x18)), (uint64_t)(value1), (uint64_t)(argument3));
  value1 = FUN_1414ffbd0((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(argument2));
  *(uint64_t *)(argument3 + 0x18) = value1;
  return;
}
}   // namespace f4m_1417dac70

// @f4 0x1417dacd0
namespace f4m_1417dacd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void FUN_1417d9ad0(int, void*, void*, void*);

void FUN_1417dacd0(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_1417d9ad0(0, apArg1->m20, apArg2, apArg3);
}
}   // namespace f4m_1417dacd0

// @f4 0x1417dacf0
namespace f4m_1417dacf0 {
// src: PC_PDB_2019 (hkDataObjectNative), 48 bytes
class hkDataObjectNative {
public:
    virtual int getMemberIterator() const;
};

// The base native object exposes no member iterator.
// src: PC_PDB_2019 0x1417dacf0
int hkDataObjectNative::getMemberIterator() const
{
    return 0;
}
}   // namespace f4m_1417dacf0

// @f4 0x1417dad00
namespace f4m_1417dad00 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
};

Object2* FUN_1414ff720(void*);

void* FUN_1417dad00(Object* apArg1)
{
    return FUN_1414ff720(apArg1->m18)->m0;
}
}   // namespace f4m_1417dad00

// @f4 0x1417dad20
namespace f4m_1417dad20 {
struct SourceObject_1417dad20 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* field18;
};

struct ResultPair_1417dad20 {
    SourceObject_1417dad20* owner;
    void* value;
};

void* FUN_1414ff720(void* arg, uint32_t flags);

ResultPair_1417dad20* FUN_1417dad20(SourceObject_1417dad20* self, ResultPair_1417dad20* result, uint32_t flags)
{
    void* value = FUN_1414ff720(self->field18, flags);
    result->owner = self;
    result->value = value;
    return result;
}
}   // namespace f4m_1417dad20

// @f4 0x1417dad60
namespace f4m_1417dad60 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_1414ff3b0(void*);

void FUN_1417dad60(Object* apArg1)
{
    FUN_1414ff3b0(apArg1->m10);
}
}   // namespace f4m_1417dad60

// @f4 0x1417dad70
namespace f4m_1417dad70 {
void FUN_1417c8d70();

void FUN_1417dad70(void)
{
    FUN_1417c8d70();
    return;
}
}   // namespace f4m_1417dad70

// @f4 0x1417dad80
namespace f4m_1417dad80 {
// src: PC_PDB_2019 0x1417dad80  hkDataObjectNative::getNextMember
struct hkDataObjectNative
{
    void** vtbl;              // 0x00
    int getNextMember(int it) const;
};

int hkDataObjectNative::getNextMember(int it) const
{
    return it + 1;
}
}   // namespace f4m_1417dad80

// @f4 0x1417dad90
namespace f4m_1417dad90 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_1414ffa70(void*);

void FUN_1417dad90(Object* apArg1)
{
    FUN_1414ffa70(apArg1->m10);
}
}   // namespace f4m_1417dad90

// @f4 0x1417dada0
namespace f4m_1417dada0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_1414ff920(void*);

void FUN_1417dada0(Object* apArg1)
{
    FUN_1414ff920(apArg1->m10);
}
}   // namespace f4m_1417dada0

// @f4 0x1417dadb0
namespace f4m_1417dadb0 {
// src: PC_PDB_2019 0x1417dadb0
class hkClassMember {
public:
    int getOffset() const;
};

int hkClassMember::getOffset() const
{
    return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x1e);
}
}   // namespace f4m_1417dadb0

// @f4 0x1417dadc0
namespace f4m_1417dadc0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    Object2* m18; // +0x18
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

void* FUN_1414ff3b0(void*, void*);
void* FUN_1414ff420(void*);

void* FUN_1417dadc0(Object* apArg1)
{
    void* result = FUN_1414ff420(apArg1->m10);
    if (result != 0)
    {
        Object3* value2 = apArg1->m18->m0;
        void* result2 = FUN_1414ff3b0(result, apArg1->m18);
        return ((void* (*)(void*, void*))value2->m50)(apArg1->m18, result2);
    }
    return result;
}
}   // namespace f4m_1417dadc0

// @f4 0x1417dae20
namespace f4m_1417dae20 {
struct Object_1417dae20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

uint32_t FUN_141932fa0(void* obj);

uint32_t FUN_1417dae20(Object_1417dae20* obj)
{
    void* other = obj->unk48;
    if (other != 0)
        return FUN_141932fa0(other);
    return obj->unk20;
}
}   // namespace f4m_1417dae20

// @f4 0x1417dae40
namespace f4m_1417dae40 {
struct Obj_1417dae40
{
    char pad[56];
    __int64 f;
};

__int64 FUN_1417dae40(Obj_1417dae40* p)
{
    return p->f;
}
}   // namespace f4m_1417dae40

// @f4 0x1417dae50
namespace f4m_1417dae50 {
// src: PC_PDB_2019 0x1417dae50
class hkTypeManager;
class hkDataWorldNative {
public:
    virtual class hkTypeManager & getTypeManager();
};

class hkTypeManager & hkDataWorldNative::getTypeManager()
{
    return *reinterpret_cast<class hkTypeManager*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x58);
}
}   // namespace f4m_1417dae50

// @f4 0x1417dae60
namespace f4m_1417dae60 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};


int FUN_1417dae60(Object* apArg1)
{
    return (((unsigned int)(apArg1->m28 - 9)) > 1 ? 4 : 8);
}
}   // namespace f4m_1417dae60

// @f4 0x1417dae80
namespace f4m_1417dae80 {
void FUN_1417c8e20();

void FUN_1417dae80(void)
{
    FUN_1417c8e20();
    return;
}
}   // namespace f4m_1417dae80

// @f4 0x1417dae90
namespace f4m_1417dae90 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_1414fffe0(void*);

void FUN_1417dae90(Object* apArg1)
{
    FUN_1414fffe0(apArg1->m10);
}
}   // namespace f4m_1417dae90

// @f4 0x1417daea0
namespace f4m_1417daea0 {
void FUN_1417c8e30();

void FUN_1417daea0(void)
{
    FUN_1417c8e30();
    return;
}
}   // namespace f4m_1417daea0

// @f4 0x1417daeb0
namespace f4m_1417daeb0 {
// FUN_1417daeb0: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1417daeb0(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1417daeb0

// @f4 0x1417daec0
namespace f4m_1417daec0 {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk142596440 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* FUN_1417daec0();
};

void* Unk142596440::FUN_1417daec0() {
    return unk18;
}
}   // namespace f4m_1417daec0

// @f4 0x1417daed0
namespace f4m_1417daed0 {
struct LookupKey_1417daf20;
struct LookupResult_1417daf20;

struct Source_1417daed0
{
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
};

struct Work_1417daed0
{
    uint64_t unk00;    
    uint64_t unk08;    
};

struct Scratch_1417daed0
{
    uint64_t unk00;    
};

void FUN_141938940(void* output, void* input, void* arg);
uint8_t* FUN_141938990(LookupKey_1417daf20*,LookupResult_1417daf20*);

int FUN_1417daed0(Source_1417daed0* source, void* arg)
{
    Work_1417daed0 work;
    Scratch_1417daed0 scratch;
    FUN_141938940(&work, &source->unk10, arg);
    uint8_t* result = FUN_141938990((LookupKey_1417daf20*)&work, (LookupResult_1417daf20*)&scratch);
    return *result != 0;
}
}   // namespace f4m_1417daed0

// @f4 0x1417daf20
namespace f4m_1417daf20 {
struct LookupSource_1417daf20 {
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
};

struct LookupKey_1417daf20 {
    uint64_t unk00;   
    uint64_t unk08;   
};

struct LookupResult_1417daf20 {
    uint8_t present;  
};

void FUN_141938920(LookupKey_1417daf20* key, uint64_t value, void* auxiliary);
uint8_t* FUN_141938990(LookupKey_1417daf20* key, LookupResult_1417daf20* result);

uint32_t FUN_1417daf20(LookupSource_1417daf20* source, void* auxiliary)
{
    LookupKey_1417daf20 key;
    LookupResult_1417daf20 result;
    FUN_141938920(&key, source->unk10, auxiliary);
    return *FUN_141938990(&key, &result) != 0;
}
}   // namespace f4m_1417daf20

// @f4 0x1417daf60
namespace f4m_1417daf60 {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint64_t FUN_141654840(uint64_t, uint64_t);

uint8_t * FUN_1417daf60(int64_t *argument1,uint8_t *argument2,int64_t *argument3)
{
  int value1;
  uint64_t value2;
  uint64_t value3;

  while( true ) {
    if (argument3 == (int64_t *)0x0) {
      *argument2 = 0;
      return argument2;
    }
    value2 = ((Callback1R)(*(uint64_t *)(*argument1 + 0x10)))((uint64_t)(argument1));
    value3 = ((Callback1R)(*(uint64_t *)(*argument3 + 0x10)))((uint64_t)(argument3));
    value1 = (int)FUN_141654840((uint64_t)(value3), (uint64_t)(value2));
    if (value1 == 0) break;
    argument3 = (int64_t *)((Callback1R)(*(uint64_t *)(*argument3 + 0x20)))((uint64_t)(argument3));
  }
  *argument2 = 1;
  return argument2;
}
}   // namespace f4m_1417daf60

// @f4 0x1417dafe0
namespace f4m_1417dafe0 {
void FUN_1417c90b0(void*, void*);

void* FUN_1417dafe0(void* apArg1, void* apArg2)
{
    FUN_1417c90b0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417dafe0
