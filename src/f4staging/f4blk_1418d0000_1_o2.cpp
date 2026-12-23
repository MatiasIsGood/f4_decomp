// src/f4staging/f4blk_1418d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418d1390
namespace f4m_1418d1390 {
// src: PC_PDB_2019 0x1418d1390

class hkBool
{
public:
    char m_bool;
};

class hkbBlenderGenerator
{
public:
    struct ChildInternalState
    {
        hkBool m_isActive;
        hkBool m_syncNextFrame;
    };
};

template <typename T>
class hkArrayBase
{
public:
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template class hkArrayBase<hkbBlenderGenerator::ChildInternalState>;
}   // namespace f4m_1418d1390

// @f4 0x1418d14a0
namespace f4m_1418d14a0 {
extern unsigned char DAT_145b07710[];

void* FUN_1418d14a0()
{
    return DAT_145b07710;
}
}   // namespace f4m_1418d14a0

// @f4 0x1418d14b0
namespace f4m_1418d14b0 {
extern uint8_t DAT_142dd1228[];
extern void FUN_1418cd540(void);

void FUN_1418d14b0(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    FUN_1418cd540();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd1228);
  }
  return;
}
}   // namespace f4m_1418d14b0

// @f4 0x1418d14e0
namespace f4m_1418d14e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1418d14e0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418d14e0

// @f4 0x1418d14f0
namespace f4m_1418d14f0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_value;  // 0x00
};

class hkbBlenderGenerator
{
public:
    hkbBlenderGenerator(hkFinishLoadedObjectFlag flag);

    virtual void Unk00();
};

class hkbPoseMatchingGenerator : public hkbBlenderGenerator
{
public:
    hkbPoseMatchingGenerator(hkFinishLoadedObjectFlag flag) : hkbBlenderGenerator(flag) {}

    uint8_t m_pad[0x128];  // 0x08
};

void* FUN_1418d14f0()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbPoseMatchingGenerator temp(flag);
    return *(void**)&temp;
}
}   // namespace f4m_1418d14f0

// @f4 0x1418d1580
namespace f4m_1418d1580 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd1228[];
void FUN_1418cd540(void*);

void* FUN_1418d1580(Object* apArg1)
{
    FUN_1418cd540(apArg1);
    apArg1->m0 = DAT_142dd1228;
    return apArg1;
}
}   // namespace f4m_1418d1580

// @f4 0x1418d15c0
namespace f4m_1418d15c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1418d15c0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418d15c0

// @f4 0x1418d1610
namespace f4m_1418d1610 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1419bc280(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1418d1610(hkObj* self, uint32_t flags) {
    FUN_1419bc280(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x130 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418d1610

// @f4 0x1418d1690
namespace f4m_1418d1690 {
void FUN_1418d1690(uint64_t *argument1,int64_t argument2)
{
  int64_t value1;

  *argument1 = *(uint64_t *)(argument2 + 0x110);
  value1 = *(int64_t *)(argument2 + 200);
  if (value1 == 0) {
    argument1[6] = 0;
    *(uint32_t *)(argument1 + 8) = 0;
    return;
  }
  argument1[6] = *(uint64_t *)(value1 + 0x50);
  *(uint32_t *)(argument1 + 8) = *(uint32_t *)(value1 + 0x58);
  return;
}
}   // namespace f4m_1418d1690

// @f4 0x1418d16d0
namespace f4m_1418d16d0 {
void FUN_1418d16d0(int64_t argument1,int64_t argument2)
{
  int64_t value1;

  *(uint64_t *)(argument1 + 0x10) = *(uint64_t *)(argument2 + 0x178);
  *(uint64_t *)(argument1 + 0x18) = *(uint64_t *)(argument2 + 0x188);
  value1 = *(int64_t *)(argument2 + 200);
  if (value1 == 0) {
    *(uint64_t *)(argument1 + 0x20) = 0;
    *(uint64_t *)(argument1 + 0x28) = 0;
    *(uint64_t *)(argument1 + 0x38) = 0;
    return;
  }
  *(uint64_t *)(argument1 + 0x20) = *(uint64_t *)(value1 + 0x20);
  *(uint64_t *)(argument1 + 0x28) = *(uint64_t *)(value1 + 0x30);
  *(uint32_t *)(argument1 + 0x38) = *(uint32_t *)(value1 + 0x28);
  *(uint32_t *)(argument1 + 0x3c) = *(uint32_t *)(value1 + 0x38);
  return;
}
}   // namespace f4m_1418d16d0

// @f4 0x1418d1730
namespace f4m_1418d1730 {
struct hkbVariableValueSet;
struct hkbVariableInfo;
struct hkbVariableBounds;
class hkaSkeletonMapper;
class hkaSkeleton;
class hkbAnimationBindingSet;
class hkaMirroredSkeleton;
class hkbSymbolIdMap;
class hkCriticalSection;

template <typename T>
struct hkRefPtr {
    T* m_pntr;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};

class hkbCharacterData {
public:
    uint8_t pad00[0x90];
    hkbVariableValueSet* m_characterPropertyValues;
};

class hkbCharacterSetup : public hkReferencedObject {
public:
    hkArray<hkRefPtr<const hkaSkeletonMapper>> m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper;
    hkRefPtr<const hkaSkeletonMapper> m_animationToRagdollSkeletonMapper;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkRefPtr<hkbCharacterData> m_data;
    hkRefPtr<const hkaSkeleton> m_unscaledAnimationSkeleton;
    hkRefPtr<hkaMirroredSkeleton> m_mirroredSkeleton;
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
    hkCriticalSection* m_criticalSection;
};

struct hkbSyncVariableSetup {
    hkbVariableValueSet* m_variableValues;
    hkbVariableValueSet* m_characterPropertyValues;
    const int* m_variableIdMap;
    const int* m_characterPropertyIdMap;
    hkbVariableInfo* m_variableInfos;
    hkbVariableInfo* m_characterPropertyInfos;
    hkbVariableBounds* m_variableBounds;
    int m_numVariableInfos;
    int m_numCharacterPropertyInfos;
    int m_numMinMaxVariableValues;
    bool m_hasEnableChanged;

    void setCharacterSetup(hkbCharacterSetup const& characterSetup);
};

// src: PC_PDB_2019 0x1418d1730
void hkbSyncVariableSetup::setCharacterSetup(hkbCharacterSetup const& characterSetup) {
    if (!characterSetup.m_data.m_pntr) {
        m_characterPropertyValues = nullptr;
        return;
    }
    m_characterPropertyValues = characterSetup.m_data.m_pntr->m_characterPropertyValues;
}
}   // namespace f4m_1418d1730

// @f4 0x1418d1750
namespace f4m_1418d1750 {
class hkbBindable {
public:
  char m_pad[0x29];
  hkBool m_hasEnableChanged;
};

class hkbVariableValue {
public:
  int m_value;
  template <typename T> T get() const { return static_cast<T>(m_value); }
  template <typename T> void set(T v) { m_value = static_cast<int>(v); }
};

struct hkbVariableInfo {
  char m_pad[4];
  hkInt8 m_type;
  char m_pad2;
};

struct hkbVariableValueSet : public hkReferencedObject {
  hkArray<hkbVariableValue> m_wordVariableValues;
  hkArray<hkVector4f> m_quadVariableValues;
  hkArray<hkReferencedObject *> m_variantVariableValues;
  void setObject(int variableIndex, hkReferencedObject *obj) throw();
};

struct hkbSyncVariableSetup {
  hkbVariableValueSet *m_variableValues;
  hkbVariableValueSet *m_characterPropertyValues;
  const hkInt32 *m_variableIdMap;
  const hkInt32 *m_characterPropertyIdMap;
  hkbVariableInfo *m_variableInfos;
  hkbVariableInfo *m_characterPropertyInfos;
  void *m_variableBounds;
  int m_numVariableInfos;
  int m_numCharacterPropertyInfos;
  int m_numMinMaxVariableValues;
  bool m_hasEnableChanged;
};

struct hkbVariableBindingSet {
  struct Binding {
    void *m_memberPath;
    const hkClass *m_memberClass;
    hkInt32 m_offsetInObjectPlusOne;
    hkInt32 m_offsetInArrayPlusOne;
    hkInt32 m_rootVariableIndex;
    hkInt32 m_variableIndex;
    hkInt8 m_bitIndex;
    hkInt8 m_bindingType;
    hkUint8 m_memberType;
    hkInt8 m_variableType;
    hkUint8 m_flags;
  };
};

struct hkTypeInfoRegistryLike {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void finishLoadedObjectWithName(void *object, const char *name);
};
struct hkVtableClassRegistryLike {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual const hkClass *getClassFromVirtualInstance(const void *object) const;
};
extern hkTypeInfoRegistryLike *DAT_145b070b8;
extern hkVtableClassRegistryLike *DAT_145b070a8;

extern int FUN_1414ffa80(const hkClass *self) throw();
extern const char *FUN_1414ff3b0(const hkClass *self) throw();
extern int FUN_141654840(const char *a, const char *b) throw();
extern void FUN_1416550c0(void *dst, int c, int n) throw();
extern void FUN_1414ba100() throw();
extern void FUN_1414ba160() throw();
extern bool FUN_1418d22d0(hkbSyncVariableSetup &syncVariableSetup, const hkbVariableBindingSet::Binding &b,
                          hkbVariableValue &value, int variableIndex, void *memberDataPtr, const bool reverse) throw();

class hkbVariableBindingSetUtils {
public:
  static void copyVariablesToMembersInternal(hkbSyncVariableSetup &syncVariableSetup,
                                             const hkbVariableBindingSet::Binding &b, const bool isBindingToEnable,
                                             hkbBindable *bindable, bool reverse);

private:
  static void *computeMemberDataPtr(const hkbVariableBindingSet::Binding &binding, hkbBindable *bindable) throw();
  template <typename VariableType>
  static bool copyVariableToMemberInternal(hkbSyncVariableSetup &syncVariableSetup,
                                           const hkbVariableBindingSet::Binding &b, hkbVariableValue &value,
                                           int variableIndex, void *memberDataPtr, const bool reverse) throw();
};

// src: PC_PDB_2019 0x1418d1750
void hkbVariableBindingSetUtils::copyVariablesToMembersInternal(hkbSyncVariableSetup &syncVariableSetup,
                                                                const hkbVariableBindingSet::Binding &b,
                                                                const bool isBindingToEnable, hkbBindable *bindable,
                                                                bool reverse) {
  hkbBindable *&bindableRef = bindable;

  int variableType;
  hkbVariableValueSet *variableValues;
  int variableIndex;
  if (b.m_bindingType == 0) {
    variableValues = syncVariableSetup.m_variableValues;
    variableIndex = syncVariableSetup.m_variableIdMap[b.m_variableIndex];
    variableType = syncVariableSetup.m_variableInfos[b.m_variableIndex].m_type;
  } else {
    if (reverse) {
      return;
    }
    variableIndex = syncVariableSetup.m_characterPropertyIdMap[b.m_variableIndex];
    variableValues = syncVariableSetup.m_characterPropertyValues;
    variableType = syncVariableSetup.m_characterPropertyInfos[b.m_variableIndex].m_type;
  }
  if (variableType == 5) {
    if (reverse) {
      return;
    }
  } else if (reverse != (b.m_flags & 1)) {
    return;
  }
  if (variableIndex == -1 || !variableValues) {
    return;
  }
  hkbVariableValue &value = variableValues->m_wordVariableValues[variableIndex];
  void *memberDataPtr = computeMemberDataPtr(b, bindableRef);
  bool changed = false;
  switch (variableType) {
  case 0:
    if (b.m_bitIndex == -1) {
      changed = FUN_1418d22d0(syncVariableSetup, b, value, variableIndex, memberDataPtr, reverse);
    } else {
      const int bit = 1 << b.m_bitIndex;
      const int memberType = b.m_memberType;
      int memberValue = 0;
      switch (memberType) {
      case 3: memberValue = *static_cast<hkInt8 *>(memberDataPtr); break;
      case 5: memberValue = *static_cast<hkInt16 *>(memberDataPtr); break;
      case 7: memberValue = *static_cast<hkInt32 *>(memberDataPtr); break;
      }
      if (reverse) {
        value.set<int>((memberValue & bit) != 0);
      } else {
        const bool bitValue = value.get<int>() != 0;
        const int newValue = (memberValue & ~bit) | (static_cast<int>(bitValue) << b.m_bitIndex);
        switch (memberType) {
        case 3: *static_cast<hkInt8 *>(memberDataPtr) = static_cast<hkInt8>(newValue); break;
        case 5: *static_cast<hkInt16 *>(memberDataPtr) = static_cast<hkInt16>(newValue); break;
        case 7: *static_cast<hkInt32 *>(memberDataPtr) = newValue; break;
        }
      }
    }
    break;
  case 1:
    changed = copyVariableToMemberInternal<signed char>(syncVariableSetup, b, value, variableIndex, memberDataPtr, reverse);
    break;
  case 2:
    changed = copyVariableToMemberInternal<short>(syncVariableSetup, b, value, variableIndex, memberDataPtr, reverse);
    break;
  case 3:
    changed = copyVariableToMemberInternal<int>(syncVariableSetup, b, value, variableIndex, memberDataPtr, reverse);
    break;
  case 4:
    changed = copyVariableToMemberInternal<float>(syncVariableSetup, b, value, variableIndex, memberDataPtr, reverse);
    break;
  case 5: {
    if (b.m_bindingType == 1) {
      FUN_1414ba100();
    }
    if (!variableValues->m_variantVariableValues[variableValues->m_wordVariableValues[variableIndex].m_value]) {
      const hkClass *memberClass = b.m_memberClass;
      const int size = FUN_1414ffa80(memberClass);
      hkReferencedObject *newObject = reinterpret_cast<hkReferencedObject *>(hkMemHeapBlockAlloc<char>(size));
      FUN_1416550c0(newObject, 0, size);
      newObject->setMemorySizeFlagsAndReferenceCount(size, 1);
      hkTypeInfoRegistryLike *typeReg = DAT_145b070b8;
      typeReg->finishLoadedObjectWithName(newObject, FUN_1414ff3b0(memberClass));

      variableValues->setObject(variableIndex, newObject);
      newObject->removeReference();
    }
    
    hkReferencedObject *object =
        variableValues->m_variantVariableValues[variableValues->m_wordVariableValues[variableIndex].m_value];
    hkVtableClassRegistryLike *reg = DAT_145b070a8;
    if (FUN_141654840(FUN_1414ff3b0(reg->getClassFromVirtualInstance(object)), FUN_1414ff3b0(b.m_memberClass)) == 0) {

      hkReferencedObject **member = static_cast<hkReferencedObject **>(memberDataPtr);
      if (*member != object) {
        if (object) {
          object->addReference();
        }
        if (*member) {
          (*member)->removeReference();
        }
      }
      *member = object;
    }
    if (b.m_bindingType == 1) {
      FUN_1414ba160();
    }
    break;
  }
  case 6:
  case 7:
  case 8:
    {
      if (reverse) {
        variableValues->m_quadVariableValues[value.m_value] = *static_cast<hkVector4f *>(memberDataPtr);
      } else {
        *static_cast<hkVector4f *>(memberDataPtr) = variableValues->m_quadVariableValues[value.m_value];
      }

    }
    break;
  }
  const bool enableChanged = isBindingToEnable && changed;
  bindableRef->m_hasEnableChanged = (bool)bindableRef->m_hasEnableChanged || enableChanged;
  syncVariableSetup.m_hasEnableChanged |= enableChanged;
}
}   // namespace f4m_1418d1750

// @f4 0x1418d1b40
namespace f4m_1418d1b40 {
// src: PC_PDB_2019 0x1418d1b40
// hkbVariableBindingSetUtils::computeMemberDataPtr

class hkbBindable;

class hkbVariableBindingSet
{
public:
    struct Binding
    {
        void* m_memberPath;                 // 0x00
        const void* m_memberClass;          // 0x08
        int m_offsetInObjectPlusOne;        // 0x10
        int m_offsetInArrayPlusOne;         // 0x14
    };
};

class hkbVariableBindingSetUtils
{
private:
    static void* computeMemberDataPtr(const hkbVariableBindingSet::Binding& binding, hkbBindable* bindable);
};

void* hkbVariableBindingSetUtils::computeMemberDataPtr(const hkbVariableBindingSet::Binding& binding, hkbBindable* bindable)
{
    const int objectOffset = binding.m_offsetInObjectPlusOne - 1;
    const int arrayOffset = binding.m_offsetInArrayPlusOne - 1;
    char* object = reinterpret_cast<char*>(bindable) + objectOffset;
    if (binding.m_offsetInArrayPlusOne > 0)
        return reinterpret_cast<char*>(*reinterpret_cast<void**>(object)) + arrayOffset;
    return object;
}
}   // namespace f4m_1418d1b40

// @f4 0x1418d1b70
namespace f4m_1418d1b70 {
bool FUN_1418d1b70(bool x, bool mi, bool ma)
{
    if (x < mi)
        return mi;
    return x > ma ? ma : x;
}
}   // namespace f4m_1418d1b70

// @f4 0x1418d1ba0
namespace f4m_1418d1ba0 {
uint8_t FUN_1418d1ba0(int8_t first, int8_t second, int8_t third)
{
    if (first < second)
        return second;
    return first > third ? third : first;
}
}   // namespace f4m_1418d1ba0

// @f4 0x1418d1bd0
namespace f4m_1418d1bd0 {
int FUN_1418d1bd0(unsigned short apArg1, unsigned short apArg2, unsigned short apArg3)
{
    if ((short)apArg1 < (short)apArg2)
    {
        return apArg2;
    }
    return ((short)apArg1 > (short)apArg3 ? apArg3 : apArg1);
}
}   // namespace f4m_1418d1bd0

// @f4 0x1418d1bf0
namespace f4m_1418d1bf0 {
int FUN_1418d1bf0(int apArg1, int apArg2, int apArg3)
{
    if (apArg1 < apArg2)
    {
        return apArg2;
    }
    return (apArg1 > apArg3 ? apArg3 : apArg1);
}
}   // namespace f4m_1418d1bf0

// @f4 0x1418d1c10
namespace f4m_1418d1c10 {
bool FUN_1418d1c10()
{
    return true;
}
}   // namespace f4m_1418d1c10

// @f4 0x1418d1c20
namespace f4m_1418d1c20 {
// src: PC_PDB_2019 (hkbVariableBindingSetUtils), 1 byte
class hkbVariableBindingSetUtils {
private:
    template <class T>
    static bool checkIsFinite(T value)
    {
        return true;
    }
};

// The type check accepts every value.
// src: PC_PDB_2019 0x1418d1c20
template bool hkbVariableBindingSetUtils::checkIsFinite<short>(short value);
}   // namespace f4m_1418d1c20

// @f4 0x1418d1c30
namespace f4m_1418d1c30 {
// src: PC_PDB_2019 (hkbVariableBindingSetUtils), 1 byte
class hkbVariableBindingSetUtils {
private:
    template <class T>
    static bool checkIsFinite(T value)
    {
        return true;
    }
};

// The type check accepts every value.
// src: PC_PDB_2019 0x1418d1c30
template bool hkbVariableBindingSetUtils::checkIsFinite<bool>(bool value);
}   // namespace f4m_1418d1c30

// @f4 0x1418d1c40
namespace f4m_1418d1c40 {
class hkbVariableBindingSetUtils  // src: PC_PDB_2019 0x1418d1c40
{
    template <typename T>
    static bool checkIsFinite(T value);
};

template <>
bool hkbVariableBindingSetUtils::checkIsFinite<float>(float value)  // src: PC_PDB_2019 0x1418d1c40
{
    unsigned int bits = *(const unsigned int *)&value;
    return (bits & 0x7F800000u) != 0x7F800000u;
}
}   // namespace f4m_1418d1c40

// @f4 0x1418d1c60
namespace f4m_1418d1c60 {
bool FUN_1418d1c60()
{
    return true;
}
}   // namespace f4m_1418d1c60

// @f4 0x1418d1c70
namespace f4m_1418d1c70 {
struct hkBoolLite {
	char m_bool;
	hkBoolLite(bool b) : m_bool(b) {}
	operator int() const { return m_bool != 0; }
};
struct hkbVariableValue {
	int m_word;
	template <typename T> T get() const { return static_cast<T>(m_word); }
	template <typename T> void set(T v) { m_word = static_cast<int>(v); }
};
struct hkbVariableBounds { hkbVariableValue m_min; hkbVariableValue m_max; };
struct hkbSyncVariableSetup {
	char pad[0x30];
	hkbVariableBounds* m_bounds;
	char pad1[0x40 - 0x38];
	int m_boundsSize;
};
struct hkbVariableBindingSetBinding {
	char pad[0x22];
	unsigned char m_memberType;
};
enum { TYPE_BOOL = 1, TYPE_INT8 = 3, TYPE_UINT8 = 4, TYPE_INT16 = 5, TYPE_UINT16 = 6, TYPE_INT32 = 7, TYPE_UINT32 = 8, TYPE_REAL = 11 };

struct hkbVariableBindingSetUtils {
	template <typename VariableType, typename MemberType>
	static __forceinline void copy(hkbSyncVariableSetup& s, hkbVariableValue& value, int variableIndex, MemberType* memberDataPtr, const bool reverse)
	{
		if (reverse) {
			VariableType memberValue = static_cast<VariableType>(*memberDataPtr);
			if (s.m_bounds && variableIndex < s.m_boundsSize) {
				const hkbVariableBounds& bounds = s.m_bounds[variableIndex];
				memberValue = hkMath::clamp(memberValue, bounds.m_min.get<VariableType>(), bounds.m_max.get<VariableType>());
			}
			value.set<VariableType>(memberValue);
		} else {
			*memberDataPtr = static_cast<MemberType>(value.get<VariableType>());
		}
	}
	template <typename VariableType>
	static __forceinline bool copyBool(hkbVariableValue& value, int variableIndex, hkBoolLite* memberDataPtr, const bool reverse)
	{
		if (reverse) {
			VariableType memberValue = (static_cast<VariableType>(*memberDataPtr) != 0);
			value.set<VariableType>(memberValue);
			return false;
		}
		hkBoolLite oldValue = *memberDataPtr;
		*memberDataPtr = (value.get<VariableType>() != 0);
		return (oldValue != *memberDataPtr);
	}
	template <typename VariableType>
	static bool copyVariableToMemberInternal(hkbSyncVariableSetup& syncVariableSetup, const hkbVariableBindingSetBinding& b, hkbVariableValue& value, int variableIndex, void* memberDataPtr, const bool reverse);
};

// src: PC_PDB_2019 0x1418d1c70
template <>
bool hkbVariableBindingSetUtils::copyVariableToMemberInternal<signed char>(hkbSyncVariableSetup& syncVariableSetup, const hkbVariableBindingSetBinding& b, hkbVariableValue& value, int variableIndex, void* memberDataPtr, const bool reverse)
{
	switch (b.m_memberType) {
	case TYPE_BOOL:
		return copyBool<signed char>(value, variableIndex, (hkBoolLite*)memberDataPtr, reverse);
	case TYPE_INT8:
	case TYPE_UINT8:
		copy<signed char, unsigned char>(syncVariableSetup, value, variableIndex, (unsigned char*)memberDataPtr, reverse);
		break;
	case TYPE_INT16:
	case TYPE_UINT16:
		copy<signed char, unsigned short>(syncVariableSetup, value, variableIndex, (unsigned short*)memberDataPtr, reverse);
		break;
	case TYPE_INT32:
	case TYPE_UINT32:
		copy<signed char, unsigned int>(syncVariableSetup, value, variableIndex, (unsigned int*)memberDataPtr, reverse);
		break;
	case TYPE_REAL:
		copy<signed char, float>(syncVariableSetup, value, variableIndex, (float*)memberDataPtr, reverse);
		break;
	default:
		break;
	}
	return false;
}
}   // namespace f4m_1418d1c70

// @f4 0x1418d1dc0
namespace f4m_1418d1dc0 {
class hkbVariableValue {
public:
  int m_value;
  template <typename T> T get() const { return static_cast<T>(m_value); }
  template <typename T> void set(T v) { m_value = v; }
};
struct hkbVariableBounds { hkbVariableValue m_min, m_max; };
struct hkbSyncVariableSetup {
  char pad[0x30];
  hkbVariableBounds *m_variableBounds;
  char pad1[0x40 - 0x38];
  int m_numMinMaxVariableValues;
};
struct hkbVariableBindingSet {
  struct Binding {
    char pad[0x22];
    unsigned char m_memberType;
  };
};
class hkbVariableBindingSetUtils {
public:
  template <typename VariableType>
  static bool copyVariableToMemberInternal(hkbSyncVariableSetup &syncVariableSetup,
                                           const hkbVariableBindingSet::Binding &b, hkbVariableValue &value,
                                           int variableIndex, void *memberDataPtr, const bool reverse);

  template <typename VariableType, typename MemberType> class VariableToMemberCopier {
  public:
    static __forceinline void copy(hkbSyncVariableSetup &syncVariableSetup, hkbVariableValue &value,
                                   int variableIndex, MemberType *memberDataPtr, const bool reverse) {
      if (reverse) {
        VariableType memberValue = static_cast<VariableType>(*memberDataPtr);
        if (syncVariableSetup.m_variableBounds && variableIndex < syncVariableSetup.m_numMinMaxVariableValues) {
          const hkbVariableBounds &bounds = syncVariableSetup.m_variableBounds[variableIndex];
          memberValue = hkMath::clamp(memberValue, bounds.m_min.get<VariableType>(), bounds.m_max.get<VariableType>());
        }
        value.set<VariableType>(memberValue);
      } else {
        *memberDataPtr = static_cast<MemberType>(value.get<VariableType>());
      }
    }
  };
  template <typename VariableType> class VariableToMemberCopier<VariableType, hkBool> {
  public:
    static __forceinline bool copy(hkbVariableValue &value, int variableIndex, hkBool *memberDataPtr,
                                   const bool reverse) {
      if (reverse) {
        VariableType memberValue = (static_cast<VariableType>(*memberDataPtr) != 0);
        value.set<VariableType>(memberValue);
        return false;
      } else {
        hkBool oldValue = *memberDataPtr;
        *memberDataPtr = (value.get<VariableType>() != 0);
        return (oldValue != *memberDataPtr);
      }
    }
  };
};

// src: PC_PDB_2019 0x1418d1dc0
template <>
bool hkbVariableBindingSetUtils::copyVariableToMemberInternal<short>(hkbSyncVariableSetup &syncVariableSetup,
                                                                    const hkbVariableBindingSet::Binding &b,
                                                                    hkbVariableValue &value, int variableIndex,
                                                                    void *memberDataPtr, const bool reverse) {
  switch (b.m_memberType) {
  case 1:
    return VariableToMemberCopier<short, hkBool>::copy(value, variableIndex, static_cast<hkBool *>(memberDataPtr), reverse);
  case 3:
  case 4:
    VariableToMemberCopier<short, signed char>::copy(syncVariableSetup, value, variableIndex, static_cast<signed char *>(memberDataPtr), reverse);
    break;
  case 5:
  case 6:
    VariableToMemberCopier<short, short>::copy(syncVariableSetup, value, variableIndex, static_cast<short *>(memberDataPtr), reverse);
    break;
  case 7:
  case 8:
    VariableToMemberCopier<short, int>::copy(syncVariableSetup, value, variableIndex, static_cast<int *>(memberDataPtr), reverse);
    break;
  case 11:
    VariableToMemberCopier<short, float>::copy(syncVariableSetup, value, variableIndex, static_cast<float *>(memberDataPtr), reverse);
    break;
  default:
    break;
  }
  return false;
}
}   // namespace f4m_1418d1dc0

// @f4 0x1418d1f20
namespace f4m_1418d1f20 {
class hkbVariableValue {
public:
  int m_value;
  template <typename T> T get() const { return static_cast<T>(m_value); }
  template <typename T> void set(T v) { m_value = v; }
};
struct hkbVariableBounds { hkbVariableValue m_min, m_max; };
struct hkbSyncVariableSetup {
  char pad[0x30];
  hkbVariableBounds *m_variableBounds;
  char pad1[0x40 - 0x38];
  int m_numMinMaxVariableValues;
};
struct hkbVariableBindingSet {
  struct Binding {
    char pad[0x22];
    unsigned char m_memberType;
  };
};
class hkbVariableBindingSetUtils {
public:
  template <typename VariableType>
  static bool copyVariableToMemberInternal(hkbSyncVariableSetup &syncVariableSetup,
                                           const hkbVariableBindingSet::Binding &b, hkbVariableValue &value,
                                           int variableIndex, void *memberDataPtr, const bool reverse);

  template <typename VariableType, typename MemberType> class VariableToMemberCopier {
  public:
    static __forceinline void copy(hkbSyncVariableSetup &syncVariableSetup, hkbVariableValue &value,
                                   int variableIndex, MemberType *memberDataPtr, const bool reverse) {
      if (reverse) {
        VariableType memberValue = static_cast<VariableType>(*memberDataPtr);
        if (syncVariableSetup.m_variableBounds && variableIndex < syncVariableSetup.m_numMinMaxVariableValues) {
          const hkbVariableBounds &bounds = syncVariableSetup.m_variableBounds[variableIndex];
          memberValue = hkMath::clamp(memberValue, bounds.m_min.get<VariableType>(), bounds.m_max.get<VariableType>());
        }
        value.set<VariableType>(memberValue);
      } else {
        *memberDataPtr = static_cast<MemberType>(value.get<VariableType>());
      }
    }
  };
  template <typename VariableType> class VariableToMemberCopier<VariableType, hkBool> {
  public:
    static __forceinline bool copy(hkbVariableValue &value, int variableIndex, hkBool *memberDataPtr,
                                   const bool reverse) {
      if (reverse) {
        VariableType memberValue = (static_cast<VariableType>(*memberDataPtr) != 0);
        value.set<VariableType>(memberValue);
        return false;
      } else {
        hkBool oldValue = *memberDataPtr;
        *memberDataPtr = (value.get<VariableType>() != 0);
        return (oldValue != *memberDataPtr);
      }
    }
  };
};

// src: PC_PDB_2019 0x1418d1f20
template <>
bool hkbVariableBindingSetUtils::copyVariableToMemberInternal<int>(hkbSyncVariableSetup &syncVariableSetup,
                                                                    const hkbVariableBindingSet::Binding &b,
                                                                    hkbVariableValue &value, int variableIndex,
                                                                    void *memberDataPtr, const bool reverse) {
  switch (b.m_memberType) {
  case 1:
    return VariableToMemberCopier<int, hkBool>::copy(value, variableIndex, static_cast<hkBool *>(memberDataPtr), reverse);
  case 3:
  case 4:
    VariableToMemberCopier<int, signed char>::copy(syncVariableSetup, value, variableIndex, static_cast<signed char *>(memberDataPtr), reverse);
    break;
  case 5:
  case 6:
    VariableToMemberCopier<int, short>::copy(syncVariableSetup, value, variableIndex, static_cast<short *>(memberDataPtr), reverse);
    break;
  case 7:
  case 8:
    VariableToMemberCopier<int, int>::copy(syncVariableSetup, value, variableIndex, static_cast<int *>(memberDataPtr), reverse);
    break;
  case 11:
    VariableToMemberCopier<int, float>::copy(syncVariableSetup, value, variableIndex, static_cast<float *>(memberDataPtr), reverse);
    break;
  default:
    break;
  }
  return false;
}
}   // namespace f4m_1418d1f20
