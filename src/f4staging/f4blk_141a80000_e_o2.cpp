// src/f4staging/f4blk_141a80000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <cstdint>
#include <windows.h>

// @f4 0x141a8e050
namespace f4m_141a8e050 {
struct ObjectPair {
    __int64 m0; // +0x0
    __int64 m1; // +0x8
    __int64 m2; // +0x10
};
extern unsigned char DAT_142dca2b0[];
extern unsigned char DAT_143830bfc[];
extern unsigned char DAT_143830bfd[];
extern unsigned char DAT_143830bfe[];
extern unsigned char DAT_143830bff[];
extern unsigned char DAT_14383f9a8[];
extern unsigned char DAT_145b07d70[];
void FUN_1417c5950(__int64, int);
void FUN_1417c5950(__int64, unsigned char);
void FUN_1417c59b0(__int64, int);
void FUN_1417c5a10(__int64, int);
__int64 FUN_1417c5a70(__int64, __int64);
void FUN_1417fa0c0(__int64, __int64);
__int64 FUN_141934f30(__int64, __int64, __int64);
void FUN_141a8e2a0(__int64, __int64, __int64, __int64);

void FUN_141a8e050(__int64 a0)
{
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    __int64 v1021;
    unsigned char v1022;
    __int64 v1036;
    __int64 v1037;
    __int64 v1038;
    __int64 v1052;
    __int64 v1053;
    __int64 v1054;
    __int64 v1059;
    __int64 v1068;
    __int64 v1069;
    unsigned int v1083;
    __int64 v1084;
    unsigned int v1098;
    __int64 v1099;
    unsigned int v1113;
    __int64 v1114;
    unsigned int v1128;
    __int64 v1129;
    __int64 v1143;
    unsigned int v1144;
    __int64 v1158;
    __int64 v1159;
    __int64 v1160;
    __int64 v1161;
    __int64 v1162;
    __int64 v1176;
    __int64 v1177;
    __int64 v1178;
    __int64 v1191;
    __int64 v1192;
    __int64 v1197;
    __int64 v1206;
    unsigned int v1207;
    __int64 v1208;
    unsigned __int64 v1209;
    __int64 v1210;
    __int64 v1211;
    __int64 v1212;
    __int64 v1213;
    __int64 v1214;
    __int64 v_lh0;
    v1005 = (__int64)((__int64)(a0));
    if ((__int64)*(__int64*)((char*)((__int64)(a0)) + 64) != (__int64)0) {
        v1006 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 24));
        v1007 = (unsigned int)((int)47);
        FUN_1417c5a10((__int64)(v1006), (int)((int)(v1007)));
        v1021 = (__int64)(*(__int64*)((char*)(v1005) + 24));
        v1022 = (unsigned char)((unsigned char)32);
        FUN_1417c5950((__int64)(v1021), (unsigned char)(v1022));
        v1036 = (__int64)((__int64)DAT_145b07d70);
        if ((__int64)*(__int64*)((char*)(v1005) + 72) != (__int64)0) {
            v1037 = (__int64)((__int64)DAT_142dca2b0);
            v1038 = (__int64)((__int64)&v_lh0);
            FUN_1417fa0c0((__int64)(v1038), (__int64)(v1037));
            v1052 = (__int64)(*(__int64*)((char*)(v1005) + 72));
            v1053 = (__int64)((__int64)&v_lh0);
            v1054 = (__int64)(v1036);
            v1059 = (__int64)FUN_141934f30((__int64)(v1052), (__int64)(v1054), (__int64)(v1053));
            v1036 = (__int64)(v1059);
        }
        v1068 = (__int64)(*(__int64*)((char*)(v1005) + 24));
        v1069 = (__int64)(v1036);
        FUN_1417c5a70((__int64)(v1068), (__int64)(v1069));
        v1083 = (unsigned int)((unsigned char)(*(unsigned char*)DAT_143830bfc));
        v1084 = (__int64)(*(__int64*)((char*)(v1005) + 24));
        FUN_1417c5950((__int64)(v1084), (int)((int)(v1083)));
        v1098 = (unsigned int)((unsigned char)(*(unsigned char*)DAT_143830bfd));
        v1099 = (__int64)(*(__int64*)((char*)(v1005) + 24));
        FUN_1417c5950((__int64)(v1099), (int)((int)(v1098)));
        v1113 = (unsigned int)((unsigned char)(*(unsigned char*)DAT_143830bfe));
        v1114 = (__int64)(*(__int64*)((char*)(v1005) + 24));
        FUN_1417c5950((__int64)(v1114), (int)((int)(v1113)));
        v1128 = (unsigned int)((unsigned char)(*(unsigned char*)DAT_143830bff));
        v1129 = (__int64)(*(__int64*)((char*)(v1005) + 24));
        FUN_1417c5950((__int64)(v1129), (int)((int)(v1128)));
        v1143 = (__int64)(*(__int64*)((char*)(v1005) + 24));
        v1144 = (unsigned int)((int)4);
        FUN_1417c59b0((__int64)(v1143), (int)((int)(v1144)));
        v1158 = (__int64)((__int64)DAT_14383f9a8);
        v1159 = (__int64)((__int64)"!\"#$%");
        do {
            v1160 = (__int64)(*(__int64*)((char*)(v1158)));
            if ((__int64)*(__int64*)((char*)(v1005) + 72) != (__int64)0) {
                v1161 = (__int64)((__int64)DAT_142dca2b0);
                v1162 = (__int64)((__int64)&v_lh0);
                FUN_1417fa0c0((__int64)(v1162), (__int64)(v1161));
                v1176 = (__int64)(*(__int64*)((char*)(v1158)));
                v1177 = (__int64)(*(__int64*)((char*)(v1005) + 72));
                v1178 = (__int64)((__int64)&v_lh0);
                v1160 = (__int64)FUN_141934f30((__int64)(v1177), (__int64)(v1176), (__int64)(v1178));
            }
            v1191 = (__int64)(*(__int64*)((char*)(v1005) + 24));
            v1192 = (__int64)(v1160);
            v1197 = (__int64)FUN_1417c5a70((__int64)(v1191), (__int64)(v1192));
            v1158 = (__int64)(v1158 + (__int64)8);
        } while (v1158 < v1159);
        v1206 = (__int64)(*(__int64*)((char*)(v1005) + 64));
        v1207 = (unsigned int)((unsigned int)0);
        if ((int)*(int*)((char*)(v1206) + 72) > (int)(v1207)) {
            v1208 = (__int64)(v1005 + (__int64)(-16));
            v1209 = (unsigned int)(v1207);
            do {
                v1210 = (__int64)(*(__int64*)((char*)(v1206) + 64));
                v1211 = (__int64)(v1208);
                ObjectPair* pair = (ObjectPair*)((char*)(v1210) + v1209);
                v1212 = pair->m2;
                v1213 = pair->m1;
                v1214 = pair->m0;
                FUN_141a8e2a0((__int64)(v1211), (__int64)(v1214), (__int64)(v1213), (__int64)(v1212));
                v1207 = (unsigned int)(v1207 + (unsigned int)1);
                v1209 = (__int64)(v1209 + (__int64)24);
            } while ((int)(v1207) < (int)*(int*)((char*)(v1206) + 72));
        }
    }
    return;
}
}   // namespace f4m_141a8e050

// @f4 0x141a8e1c0
namespace f4m_141a8e1c0 {
class hkClass
{
public:
    const char* getName() const;
};

namespace hkString { int strCmp(const char* left, const char* right); }

class hkDisplaySerializeOStream;
class hkDisplaySerializeIStream;
class hkProcessHandler;
class hkDebugDisplayHandler;
class hkProcessContext;

class hkProcess
{
public:
    virtual ~hkProcess();

protected:
    hkProcessHandler* m_processHandler;
    hkDisplaySerializeIStream* m_inStream;
    hkDisplaySerializeOStream* m_outStream;
    hkDebugDisplayHandler* m_displayHandler;
    hkProcessContext* m_context;
};

class hkVisualDebugger
{
public:
    const hkVtableClassRegistry* getVtableClassRegistry() const { return m_registry; }

private:
    uint64_t debuggerState[0x70 / sizeof(uint64_t)];
    const hkVtableClassRegistry* m_registry;
};

class hkPlatformObjectWriter
{
public:
    class Cache;
};

class hkObjectCopier
{
public:
    enum ObjectCopierFlagBits { CopyClassMetadata = 2 };
};

typedef hkPointerMap<const void*, const hkClass*, hkContainerHeapAllocator> WrittenObjects;

class hkObjectSerialize
{
public:
    static int writeObject(hkDisplaySerializeOStream* stream, uint8_t command,
        const void* object, const hkClass& klass, WrittenObjects& written,
        bool writeClass, bool recurse, bool writeLayout, const hkVtableClassRegistry* registry,
        hkPlatformObjectWriter::Cache* cache, hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int> flags);
};

extern const hkClass DAT_145b07d70;

class hkInspectProcess : public hkReferencedObject, public hkProcess
{
public:
    int writeObject(const void* ptr, const hkClass& klass, hkBool recur, WrittenObjects& writtenObjects);

private:
    struct ObjectPair
    {
        const void* object;
        const hkClass* klass;
    };

    hkArray<ObjectPair> m_autoUpdateList;
    hkVisualDebugger* m_vdb;
    hkPlatformObjectWriter::Cache* m_cache;
};

// src: PC_PDB_2019 0x141a8e1c0
int hkInspectProcess::writeObject(const void* ptr, const hkClass& klass, hkBool recur, WrittenObjects& writtenObjects)
{
    if (hkString::strCmp(klass.getName(), "hkClass") == 0) {
        return hkObjectSerialize::writeObject(m_outStream, 0x24, ptr, DAT_145b07d70, writtenObjects,
            true, recur, false, m_vdb->getVtableClassRegistry(), m_cache, hkObjectCopier::CopyClassMetadata);
    }
    return hkObjectSerialize::writeObject(m_outStream, 0x24, ptr, klass, writtenObjects,
        true, recur, false, m_vdb->getVtableClassRegistry(), m_cache, 0);
}
}   // namespace f4m_141a8e1c0

// @f4 0x141a8e2a0
namespace f4m_141a8e2a0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint64_t FUN_1414ffaa0(uint64_t, uint64_t);
extern void FUN_1417c5950(uint64_t, uint8_t);
extern void FUN_1417c5a10(uint64_t, uint64_t);
extern void FUN_1417c5a70(uint64_t, uint64_t);

uint64_t FUN_141a8e2a0(int64_t argument1,uint64_t argument2,int64_t argument3,uint64_t argument4)
{
  int64_t *value1;
  char *value2;
  int64_t value3;
  uint8_t buffer8 [8];

  FUN_1417c5a10((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(0x19));
  value3 = argument3;
  if ((*(int64_t *)(*(int64_t *)(argument1 + 0x50) + 0x70) != 0) &&
     (value2 = (char *)FUN_1414ffaa0((uint64_t)(argument3), (uint64_t)(buffer8)), *value2 != '\0')) {
    value1 = *(int64_t **)(*(int64_t *)(argument1 + 0x50) + 0x70);
    value3 = ((Callback2R)(*(uint64_t *)(*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument2));
    if (value3 == 0) {
      value3 = argument3;
    }
  }
  FUN_1417c5950((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint8_t)(0x21));
  FUN_1417c5a70((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(argument2));
  FUN_1417c5a70((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(value3));
  FUN_1417c5a70((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(argument4));
  return 0x19;
}
}   // namespace f4m_141a8e2a0

// @f4 0x141a8e360
namespace f4m_141a8e360 {
// src: Havok (hkMemUtil::memCpyOneAligned: copies one element of ELEMENTSIZE bytes in ALIGNMENT-sized words)
namespace hkMemUtil
{
    template <unsigned int ELEMENTSIZE, unsigned int ALIGNMENT>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        const unsigned __int64* s = static_cast<const unsigned __int64*>(src);
        unsigned __int64* d = static_cast<unsigned __int64*>(dst);
        int i = 0;
        do {
            d[i] = s[i];
        } while (++i < int(ELEMENTSIZE / ALIGNMENT));
    }
}

// src: Havok (hkArray: data, size, capacity and flags)
template <class T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    void removeAt(int index)
    {
        m_size--;
        if (m_size != index) {
            hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
        }
    }

    T* m_data;                  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0C
};

// src: PC_PDB_2019 (hkOArchive; the pack names these callees write8u/write32u/write64u, which
// are bound elsewhere or unbound, so they are called by address)
class hkOArchive
{
public:
    void FUN_1417c5950(unsigned char u);     // write8u
    void FUN_1417c5a10(unsigned int u);      // write32u
    void FUN_1417c5a70(unsigned __int64 u);  // write64u
};

// src: PC_PDB_2019 (hkInspectProcess, Havok/Common/Visualize/Process/hkInspectProcess.h)
class hkInspectProcess
{
public:
    struct ObjectPair
    {
        void* obj;      // 00
        void* klass;    // 08
    };

    int removeTopLevelObject(void* ptr);

    void* m_vtable;                         // 00 (hkReferencedObject)
    unsigned int m_memSizeAndRefCount;      // 08
    void* m_processVtable;                  // 10 (hkProcess base)
    bool m_selected;                        // 18
    void* m_inStream;                       // 20
    hkOArchive* m_outStream;                // 28
    void* m_displayHandler;                 // 30
    void* m_processHandler;                 // 38
    hkArray<ObjectPair> m_autoUpdateList;   // 40
};

// src: PC_PDB_2019 0x141a8e360
int hkInspectProcess::removeTopLevelObject(void* ptr)
{
    // packet: size, command, object id
    m_outStream->FUN_1417c5a10(9);
    m_outStream->FUN_1417c5950(0x22);
    m_outStream->FUN_1417c5a70((unsigned __int64)ptr);

    for (int i = 0; i < m_autoUpdateList.getSize(); ++i)
    {
        if (m_autoUpdateList[i].obj == ptr)
        {
            m_autoUpdateList.removeAt(i);
            break;
        }
    }
    return 9;
}
}   // namespace f4m_141a8e360

// @f4 0x141a8e430
namespace f4m_141a8e430 {
struct hkReferencedObject {
    virtual void release();
    union {
        long initialWord;
        volatile long referenceWord;
        struct { short count; unsigned short sizeFlags; };
    };
    hkReferencedObject() : initialWord(-65535) {}
    void addReference() {
        if (sizeFlags) {
            long before, after;
            do {
                before = referenceWord;
                after = (before & ~0xffffL) | ((before + 1) & 0xffffL);
            } while (_InterlockedCompareExchange(&referenceWord, after, before) != before);
        }
    }
};
struct hkProcess {
    virtual void step();
    bool selectable;
    void* streams[4];
    hkProcess() : selectable(true) {}
};
struct hkVisualDebugger : hkReferencedObject {
    void FUN_1419c6840(void (*callback)(void*, const void*, char, uint64_t, void*), void* owner);
};
void FUN_141a8e690(void*, const void*, char, uint64_t, void*);
struct hkProcessContext { void* methods; hkVisualDebugger* owner; };
struct Contexts { hkProcessContext** data; int size; int capacity; };
struct Cache { Cache* FUN_141934e00(); char entries[64]; };
struct Allocator { virtual void release(); virtual void* allocate(int bytes); };
struct Router { char localStorage[0x58]; Allocator* heap; };
extern unsigned long DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
struct ObjectArray {
    void** data;
    int count, capacity;
    ObjectArray() : data(0), count(0), capacity(0x80000000) {}
};
struct hkInspectProcess : hkReferencedObject, hkProcess {
    virtual void release();
    virtual void step();
    ObjectArray objects;
    hkVisualDebugger* debugger;
    Cache* cache;
    hkInspectProcess(const Contexts& contexts);
};

// src: PC_PDB_2019 0x141a8e430
hkInspectProcess::hkInspectProcess(const Contexts& contexts) {
    debugger = contexts.size > 0 ? contexts.data[0]->owner : 0;
    if (debugger) {
        debugger->addReference();
        debugger->FUN_1419c6840(FUN_141a8e690, this);
    }
    Router* router = static_cast<Router*>(TlsGetValue(DAT_145b02960));
    Cache* memory = static_cast<Cache*>(router->heap->allocate(sizeof(Cache)));
    cache = memory ? memory->FUN_141934e00() : 0;
}
}   // namespace f4m_141a8e430

// @f4 0x141a8e690
namespace f4m_141a8e690 {
class hkClass;
class hkBool { public: operator bool() const { return m_bool != 0; } char m_bool; };
class hkInspectProcess {
public:
    int addTopLevelObject(void* obj, const hkClass& klass, unsigned __int64 tag);
    int removeTopLevelObject(void* obj);
};

int FUN_141a8e690(void* obj, const hkClass& klass, hkBool add, unsigned __int64 tag, hkInspectProcess* process) {
    if (add)
        return process->addTopLevelObject(obj, klass, tag);
    return process->removeTopLevelObject(obj);
}
}   // namespace f4m_141a8e690

// @f4 0x141a8e6d0
namespace f4m_141a8e6d0 {
class hkClass {
public:
    const hkClassMember& getMember(int index) const;
};

// hkClassMember::getStructClass() const; the shared map has no name at this address, so it is declared by address.
const hkClass& FUN_1417c4cb0(const hkClassMember* apMember);

// src: PC_PDB_2019 0x141a8e6d0
void* _FindMemberItem(void* memberPtr, const hkArray<hkUint16>& memberPath, int curMemberIndex, hkClassMember::Type t, hkClassMember::Type subType, const hkClassMember* member)
{
    switch (t) {
    case hkClassMember::TYPE_BOOL:
    case hkClassMember::TYPE_CHAR:
    case hkClassMember::TYPE_INT8:
    case hkClassMember::TYPE_UINT8:
    case hkClassMember::TYPE_INT16:
    case hkClassMember::TYPE_UINT16:
    case hkClassMember::TYPE_INT32:
    case hkClassMember::TYPE_UINT32:
    case hkClassMember::TYPE_INT64:
    case hkClassMember::TYPE_UINT64:
    case hkClassMember::TYPE_REAL:
    case hkClassMember::TYPE_VECTOR4:
    case hkClassMember::TYPE_QUATERNION:
    case hkClassMember::TYPE_ENUM:
    case hkClassMember::TYPE_ULONG:
    case hkClassMember::TYPE_FLAGS:
    case hkClassMember::TYPE_HALF:
        return memberPtr;
    case hkClassMember::TYPE_MATRIX3:
    case hkClassMember::TYPE_ROTATION:
    case hkClassMember::TYPE_QSTRANSFORM:
    case hkClassMember::TYPE_MATRIX4:
    case hkClassMember::TYPE_TRANSFORM: {
        // a matrix or transform is stored as rows of four floats
        float* row = (float*)memberPtr + memberPath[curMemberIndex + 1] * 4;
        return _FindMemberItem(row, memberPath, curMemberIndex + 1, hkClassMember::TYPE_VECTOR4, subType, member);
    }
    case hkClassMember::TYPE_ARRAY:
    case hkClassMember::TYPE_SIMPLEARRAY: {
        const int index = memberPath[curMemberIndex + 1];
        char* item = *(char**)memberPtr + member->getArrayMemberSize() * index;
        return _FindMemberItem(item, memberPath, curMemberIndex + 1, member->getSubType(), subType, member);
    }
    case hkClassMember::TYPE_POINTER:
        return 0;
    case hkClassMember::TYPE_STRUCT: {
        if (!member || !member->hasClass()) {
            return 0;
        }
        const hkClass* klass = &FUN_1417c4cb0(member);
        if (!klass) {
            return 0;
        }
        const int index = memberPath[curMemberIndex + 1];
        const hkClassMember& next = klass->getMember(index);
        return _FindMemberItem((char*)memberPtr + next.getOffset(), memberPath, curMemberIndex + 1, next.getType(), subType, &next);
    }
    default:
        return 0;
    }
}
}   // namespace f4m_141a8e6d0

// @f4 0x141a8e8f0
namespace f4m_141a8e8f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a8e8f0)

struct hkMemoryAllocator_141a8e8f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a8e8f0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141a8e8f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a8e8f0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a8e8f0<Elem_141a8e8f0>;
}   // namespace f4m_141a8e8f0

// @f4 0x141a8e960
namespace f4m_141a8e960 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141a8e960(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a8e960

// @f4 0x141a8e990
namespace f4m_141a8e990 {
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

void FUN_141a8e990(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a8e990

// @f4 0x141a8ea00
namespace f4m_141a8ea00 {
struct hkInspectProcessPrimaryBase_141a8ea00 {
    virtual ~hkInspectProcessPrimaryBase_141a8ea00();
    char pad[0x8];
};

struct hkInspectProcessSecondaryBase_141a8ea00 {
    virtual ~hkInspectProcessSecondaryBase_141a8ea00();
};

class hkInspectProcess : public hkInspectProcessPrimaryBase_141a8ea00, public hkInspectProcessSecondaryBase_141a8ea00 {
public:
    // src: RTTI 0x141a8ea00
    virtual ~hkInspectProcess();
};


template <class T>
void InstantiateVtable_141a8ea00() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_141a8ea00<hkInspectProcess>();
}   // namespace f4m_141a8ea00

// @f4 0x141a8ea10
namespace f4m_141a8ea10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141a8e520(void* self);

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

hkObj* target_141a8ea10(hkObj* self, uint32_t flags) {
    FUN_141a8e520(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a8ea10

// @f4 0x141a8ea70
namespace f4m_141a8ea70 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141a8ea70)

struct hkMemoryAllocator_141a8ea70 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141a8ea70 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_141a8ea70 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141a8ea70& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141a8ea70<Elem_141a8ea70>;
}   // namespace f4m_141a8ea70

// @f4 0x141a8ead0
namespace f4m_141a8ead0 {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);

struct hkVector4f1414f8f70 {
    float x;
    float y;
    float z;
    float w;
};

struct hkArrayBase1414f8f70 {
    hkVector4f1414f8f70* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f1414f8f70& FUN_141a8ead0(hkArrayBase1414f8f70* array, hkMemoryAllocator& allocator)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        FUN_1414d7200(allocator, array, sizeof(hkVector4f1414f8f70));
    }
    return array->m_data[array->m_size++];
}
}   // namespace f4m_141a8ead0

// @f4 0x141a8eb50
namespace f4m_141a8eb50 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a8eb50)

struct hkMemoryAllocator_141a8eb50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a8eb50 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141a8eb50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a8eb50*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a8eb50<Elem_141a8eb50>;
}   // namespace f4m_141a8eb50

// @f4 0x141a8ebb0
namespace f4m_141a8ebb0 {
class hkClass;

class hkInspectProcess
{
public:
    struct ObjectPair
    {
        const void* obj;
        const hkClass* klass;
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x141a8ebb0
template <>
hkInspectProcess::ObjectPair& hkArray<hkInspectProcess::ObjectPair, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkInspectProcess::ObjectPair));
    return m_data[m_size++];
}
}   // namespace f4m_141a8ebb0

// @f4 0x141a8ec30
namespace f4m_141a8ec30 {
extern "C" int DAT_145b0bbf8;

class hkInspectProcess {
public:
    virtual int getProcessTag();
};

// src: PC_PDB_2019 0x141a8ec30
int hkInspectProcess::getProcessTag()
{
    return DAT_145b0bbf8;
}
}   // namespace f4m_141a8ec30

// @f4 0x141a8ec40
namespace f4m_141a8ec40 {
// src: PC_PDB_2019 0x141a8ec40  int hkArrayBase<hkInspectProcess::ObjectPair>::FUN_141a8ec40() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_141a8ec40() const;
};

int hkArrayBase::FUN_141a8ec40() const
{
    return size;
}
}   // namespace f4m_141a8ec40

// @f4 0x141a8ec50
namespace f4m_141a8ec50 {
struct Obj_141a8ec50
{
    char pad[64];
    char f;
    void* FUN_141a8ec50();
};

void* Obj_141a8ec50::FUN_141a8ec50()
{
    return &f;
}
}   // namespace f4m_141a8ec50

// @f4 0x141a8ec60
namespace f4m_141a8ec60 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkIArchive
{
public:
    uint8_t unknown000[0x18];
    uint8_t m_byteSwap;

    void readArrayGeneric(void* data, int count, int elementSize);
};

int FUN_141a8ec60(hkIArchive* archive)
{
    int t;
    archive->readArrayGeneric(&t, 4, 1);
    return t;
}
}   // namespace f4m_141a8ec60

// @f4 0x141a8ec90
namespace f4m_141a8ec90 {
void FUN_1419413e0(void* self, void** out, uint32_t count, uint32_t flags);

void* FUN_141a8ec90(void* self)
{
    void* result;
    FUN_1419413e0(self, &result, 8, 1);
    return result;
}
}   // namespace f4m_141a8ec90

// @f4 0x141a8ed10
namespace f4m_141a8ed10 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t FUN_141a8ee80(uint64_t, uint64_t);

int64_t FUN_141a8ed10(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x40));
  if (value1 != 0) {
    value1 = FUN_141a8ee80((uint64_t)(value1), (uint64_t)(argument1));
    if (value1 != 0) {
      return value1 + 0x10;
    }
  }
  return 0;
}
}   // namespace f4m_141a8ed10

// @f4 0x141a8ed70
namespace f4m_141a8ed70 {
extern int DAT_145b0bbfc;
extern void* DAT_145b0a1a0;
int FUN_1419d0ef0(void*, const char*, void (*)());
void FUN_141a8ed10();

void FUN_141a8ed70()
{
    DAT_145b0bbfc = FUN_1419d0ef0(DAT_145b0a1a0, "* Grab Memory Snapshot", FUN_141a8ed10);
}
}   // namespace f4m_141a8ed70

// @f4 0x141a8ee80
namespace f4m_141a8ee80 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142e02868[];
extern unsigned char DAT_142e02898[];

Object* FUN_141a8ee80(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m18 = 1;
    apArg1->m0 = DAT_142e02868;
    apArg1->m10 = DAT_142e02898;
    return apArg1;
}
}   // namespace f4m_141a8ee80

// @f4 0x141a8eeb0
namespace f4m_141a8eeb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dd4048[];

void* FUN_141a8eeb0(Object* apArg1)
{
    apArg1->m10 = DAT_142dd4048;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141a8eeb0

// @f4 0x141a8eed0
namespace f4m_141a8eed0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141a8eed0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a8eed0

// @f4 0x141a8ef00
namespace f4m_141a8ef00 {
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

void FUN_141a8ef00(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a8ef00

// @f4 0x141a8ef60
namespace f4m_141a8ef60 {
extern void* DAT_142dd4048;
extern void* DAT_142c4a7c0;
extern DWORD DAT_145b02960;
extern void* DAT_142c175d0;

struct Object2_141a8ef60
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct ThreadData_141a8ef60
{
    char pad00[0x58];
    Object2_141a8ef60* allocator58;
};

struct Object_141a8ef60
{
    void* vtable00;      
    uint16_t unk08;
    uint16_t size0a;     
    uint32_t unk0c;
    void* vtable10;      
};

void* FUN_141a8ef60(Object_141a8ef60* object, uint8_t shouldFree)
{
    object->vtable10 = &DAT_142dd4048;
    object->vtable00 = &DAT_142c4a7c0;

    if (shouldFree & 1)
    {
        uint32_t size = 0x40;
        if (object->size0a != 0xffff)
            size = object->size0a;

        ThreadData_141a8ef60* tls = (ThreadData_141a8ef60*)TlsGetValue(DAT_145b02960);
        Object2_141a8ef60* allocator = tls->allocator58;
        allocator->unk10(object, size);
    }

    return object;
}
}   // namespace f4m_141a8ef60

// @f4 0x141a8efe0
namespace f4m_141a8efe0 {
extern unsigned int DAT_145b0bbfc;
unsigned int FUN_141a8efe0()
{
    return DAT_145b0bbfc;
}
}   // namespace f4m_141a8efe0

// @f4 0x141a8eff0
namespace f4m_141a8eff0 {
struct CallbackHolder_141a8eff0
{
    uint64_t unk00;
    void (*callback)(void* arg);
};

void FUN_141a8eff0(CallbackHolder_141a8eff0* holder, void* arg)
{
    if (holder->callback != 0)
        holder->callback(arg);
}
}   // namespace f4m_141a8eff0
