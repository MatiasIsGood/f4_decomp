// src/f4staging/f4blk_1419c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419c5450
namespace f4m_1419c5450 {
typedef uint64_t vfunc_t(...);

extern uint8_t DAT_142dc3d58;
extern uint8_t * DAT_14382a4c8;
extern uint32_t DAT_145b02960;
extern int64_t * DAT_145b03130;
void FUN_1400273b0(uint8_t *);
int FUN_1416ddf70(int, char *, char *, int);
uint8_t FUN_1416de070(uint8_t *, uint8_t *, int);
void FUN_1416de130(uint8_t *);
uint8_t * FUN_14174d030(uint8_t *, char *);
uint8_t * FUN_1417c5f10(uint8_t *);
uint64_t FUN_1418e2fe0(uint8_t *, uint8_t *, uint32_t, bool);
void FUN_1419c5d30(uint8_t *, uint8_t *, uint8_t *);
void FUN_1419c6a70(uint8_t *, uint8_t *, uint8_t *, uint8_t *);
extern "C" __declspec(dllimport) uint8_t * __stdcall TlsGetValue(uint32_t);

inline bool IsOk(uint8_t *s) { uint8_t r[8]; return *(char *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)s + 0x20)))(s,r) != 0; }
struct StrArr {
    char *m_data; int m_size; int m_capacityAndFlags;
    StrArr(char *p, int size, int cap) : m_data(p), m_size(size), m_capacityAndFlags(cap | 0x80000000) {}
};
struct StrBuf {
    StrArr m_string; char m_storage[128];
    StrBuf() : m_string(m_storage, 0, 128) { m_string.m_size = 1; m_storage[0] = 0; }
};
void FUN_1419c5450(uint8_t *self,uint8_t *a1,uint8_t *a2)
{
    uint8_t * v1;
    uint8_t *this_00;
    uint8_t *this_01;
    uint8_t *this_02;
    uint8_t *v3;
    uint8_t *v4;

    (*(vfunc_t *)(*(vfunc_t **)(*DAT_145b03130 + 0x50)))(DAT_145b03130,0xbebefec4,"Capturing to memory stream");
    v1 = TlsGetValue(DAT_145b02960);
    this_00 = (uint8_t *)(**(vfunc_t **)(**(int64_t **)((int64_t)v1 + 0x58) + 8)) (*(int64_t **)((int64_t)v1 + 0x58),0x20);
    if (this_00 != (uint8_t *)0x0) {
        *(uint32_t *)(this_00 + 8) = 0xffff0001;
        *(uint8_t ***)this_00 = (uint8_t **)(&DAT_142dc3d58);
        *(uint8_t **)(this_00 + 0x10) = a1;
        *(uint32_t *)(this_00 + 0x18) = 1;
    }
    else {
        this_00 = (uint8_t *)0x0;
    }
    v1 = TlsGetValue(DAT_145b02960);
    this_01 = (uint8_t *)(**(vfunc_t **)(**(int64_t **)((int64_t)v1 + 0x58) + 8)) (*(int64_t **)((int64_t)v1 + 0x58),0x28);
    if (this_01 != (uint8_t *)0x0) {
        this_02 = (uint8_t *)FUN_1418e2fe0(this_01,a2,2,true);
    }
    else {
        this_02 = (uint8_t *)0x0;
    }
    if (this_00 != (uint8_t *)0x0) {
        if (IsOk(this_00) && (this_02 != (uint8_t *)0x0)) {
            if (IsOk(this_02)) {
                {
                    char s218 [512];
                    uint8_t s2c8[32];
                    FUN_1416de070(s2c8,(uint8_t *)(s218),0x200);
                    FUN_14174d030((uint8_t *)s2c8,"Capturing simulation state to memory stream.");
                    FUN_1416ddf70(-1,s218,"hkVisualDebugger.cpp",200);
                    FUN_1416de130(s2c8);
                }
                FUN_1419c6a70(self,(uint8_t *)0x0,(uint8_t *)this_02,(uint8_t *)this_00);
                FUN_1400273b0(this_00);
                FUN_1400273b0(this_02);
                {
                v4 = (uint8_t *)((int64_t)(*(int *)(self + 0x28) + -1) * 0x10 + *(int64_t *)(self + 0x20));
                StrBuf m_s2a8;
                FUN_1419c5d30(self,v4,(uint8_t *)&m_s2a8);
                {
                    char s218 [512];
                    uint8_t s2c8[32];
                    FUN_1416de070(s2c8,(uint8_t *)(s218),0x200);
                    FUN_14174d030((uint8_t *)s2c8,m_s2a8.m_string.m_data);
                    FUN_1416ddf70(-1,s218,"hkVisualDebugger.cpp",0xd5);
                    FUN_1416de130(s2c8);
                }
                v3 = FUN_1417c5f10(*(uint8_t **)(*(int64_t *)(v4 + 8) + 0x30));
                (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v3 + 0x30)))(v3);
                m_s2a8.m_string.m_size = 0;
                if ((int)m_s2a8.m_string.m_capacityAndFlags >= 0) {
                    (**(vfunc_t **)(DAT_14382a4c8 + 0x20)) (&DAT_14382a4c8,m_s2a8.m_string.m_data,m_s2a8.m_string.m_capacityAndFlags & 0x3fffffff);
                }
                }
                goto LAB_1419c56ce;
            }
        }
    }
    {
                    char s218 [512];
                    uint8_t s2c8[32];
                    FUN_1416de070(s2c8,(uint8_t *)(s218),0x200);
                    FUN_14174d030((uint8_t *)s2c8,"Could not create memory stream for writing.");
                    FUN_1416ddf70(-1,s218,"hkVisualDebugger.cpp",0xdc);
                    FUN_1416de130(s2c8);
                }
LAB_1419c56ce:

    (*(void (**)(int64_t *))(*DAT_145b03130 + 0x58))(DAT_145b03130);
    return;
}
}   // namespace f4m_1419c5450

// @f4 0x1419c5700
namespace f4m_1419c5700 {
struct Slot_1419c5700 {
    void* unk00;
    void* unk08;
};

struct Container_1419c5700 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Slot_1419c5700* slots;
    uint32_t count;
};

void FUN_1419c6970(Container_1419c5700* container, int index);

void FUN_1419c5700(Container_1419c5700* container)
{
    int index = static_cast<int>(container->count) - 1;
    for (; index >= 0; --index)
    {
        if (container->slots[index].unk00 == 0)
            FUN_1419c6970(container, index);
    }
}
}   // namespace f4m_1419c5700

// @f4 0x1419c5760
namespace f4m_1419c5760 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object_1419c5760;
struct hkVisualDebugger;
struct Object3_1419c5760;

struct Object_1419c5760
{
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
    virtual void* vf10(int, const char*);
    virtual void vf11();
};

struct hkVisualDebugger
{
    void shutdown();
    uint8_t pad0[0x10];
    Object3_1419c5760* m10; // +0x10
    uint8_t pad18[0x10];
    int m28; // +0x28
};

struct Object3_1419c5760
{
    virtual void* vf0(int);
};

extern Object_1419c5760* DAT_145b03130;
void* FUN_1416ddf70(int, void*, const char*, int);
void* FUN_1416de070(void*, void*, int);
void* FUN_1416de130(void*);
void* FUN_14174d030(void*, const char*);
void* FUN_1419c6970(void*, int);
void* FUN_1419c6cb0(void*, int, float);

// src: PC_PDB_2019 0x1419c5760
void hkVisualDebugger::shutdown()
{
    DAT_145b03130->vf10(0x1293adef, "Shutting down Visual Debugger..");
    int value10 = this->m28 - 1;
    {
        unsigned char tmp[512];
        unsigned char tmp2[32];
        if (((int)(this->m28 - 1)) >= 0)
        {
            int value2 = this->m28 - 1;
            int cur = value2;
            do
            {
                FUN_1419c6cb0(this, cur, 0.0f);
                FUN_1419c6970(this, cur);
                FUN_1416de070(tmp2, tmp, 0x200);
                FUN_14174d030(tmp2, "Client deleted.");
                FUN_1416ddf70(-1, tmp, "hkVisualDebugger.cpp", 0x56);
                FUN_1416de130(tmp2);
                cur = cur - 1;
            } while ((cur) >= 0);
            value10 = cur;
        }
        if (this->m10 != 0)
        {
            this->m10->vf0(1);
            this->m10 = 0;
            FUN_1416de070(tmp2, tmp, 0x200);
            FUN_14174d030(tmp2, "Server deleted.");
            FUN_1416ddf70(-1, tmp, "hkVisualDebugger.cpp", 0x5d);
            FUN_1416de130(tmp2);
        }
    }
    DAT_145b03130->vf11();
}
}   // namespace f4m_1419c5760

// @f4 0x1419c5880
namespace f4m_1419c5880 {
class hkStringPtr {
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

template <typename T>
class hkArray {
public:
    static void destruct(T* p, int n) {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    void clear() {
        destruct(m_data, m_size);
        m_size = 0;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVisualDebugger {
public:
    void clearDefaultAndRequiredProcesses();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    hkArray<hkStringPtr> m_defaultProcesses;    // 78
    hkArray<hkStringPtr> m_requiredProcesses;   // 88
};

// src: PC_PDB_2019 0x1419c5880
void hkVisualDebugger::clearDefaultAndRequiredProcesses() {
    m_defaultProcesses.clear();
    m_requiredProcesses.clear();
}
}   // namespace f4m_1419c5880

// @f4 0x1419c5910
namespace f4m_1419c5910 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

extern unsigned char DAT_14382a4d0[];
void FUN_1414b0100(void*);
void FUN_1414b01e0(void*, void*);
void FUN_1414d7200(void*, Object2*, int);

void FUN_1419c5910(Object* apArg1, void* apArg2)
{
    Object2* sub = (Object2*)&apArg1->m78;
    if (sub->m8 == (sub->mc & 0x3fffffff))
    {
        FUN_1414d7200(DAT_14382a4d0, sub, 8);
    }
    if (((uint8_t*)sub->m0 + (__int64)sub->m8 * 8) != 0)
    {
        FUN_1414b0100((uint8_t*)sub->m0 + (__int64)sub->m8 * 8);
    }
    void* value4 = (uint8_t*)sub->m0 + (__int64)sub->m8 * 8;
    sub->m8 = sub->m8 + 1;
    FUN_1414b01e0(value4, apArg2);
}
}   // namespace f4m_1419c5910

// @f4 0x1419c5af0
namespace f4m_1419c5af0 {
// src: RTTI
class Allocator;
struct ElementArray_1419c75b0;
struct Element_1419c75b0;

extern Allocator DAT_14382a4d0;
void FUN_1414d7200(void*,ElementArray_1419c75b0*,uint32_t);
void FUN_1414b0100(Element_1419c75b0*);
void FUN_1414b01e0(void* item, void* source);

struct Object_1419c5af0 {
    void* items;          
    int32_t size;         
    uint32_t capacityBits;
};

struct Owner_1419c5af0 {
    uint8_t unk00[0x88];
    Object_1419c5af0 array; 
};

void FUN_1419c5af0(Owner_1419c5af0* owner, void* source)
{
    Object_1419c5af0* array = &owner->array;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (ElementArray_1419c75b0*)array, 8);

    void** slot = (void**)((char*)array->items + (int64_t)array->size * 8);
    if (slot != 0)
        FUN_1414b0100((Element_1419c75b0*)slot);

    void** target = (void**)((char*)array->items + (int64_t)array->size * 8);
    int32_t newSize = array->size + 1;
    array->size = newSize;
    FUN_1414b01e0(target, source);
}
}   // namespace f4m_1419c5af0

// @f4 0x1419c5b70
namespace f4m_1419c5b70 {
// Havok 2014.1 hkVisualDebugger.h
struct hkVisualDebuggerClient
{
	class hkSocket* m_socket;
	class hkServerProcessHandler* m_processHandler;
};

struct hkVisualDebuggerTrackedObject
{
	void* m_ptr;
	const class hkClass* m_class;
	hkUlong m_tag;
};

typedef void (__cdecl* hkVisualDebuggerTrackedObjectCallback)(void* ptr, const hkClass* klass, hkBool wasAdded, hkUlong tagId, void* userCallbackHandle);

class hkProcessContext;

class hkVisualDebugger : public hkReferencedObject
{
public:
	void addTrackedObject(void* obj, const hkClass& klass, const char* group, hkUlong tagId);

protected:
	class hkSocket* m_server;
	bool s_SuppressPollForNewClients;
	hkArray<hkVisualDebuggerClient> m_clients;
	hkArray<hkProcessContext*> m_contexts;
	hkArray<hkVisualDebuggerTrackedObject> m_trackedObjects;
	hkArray<hkVisualDebuggerTrackedObjectCallback> m_trackCallbacks;
	hkArray<void*> m_trackCallbackHandles;
	const hkVtableClassRegistry* m_classReg;
};

// src: PC_PDB_2019 0x1419c5b70
void hkVisualDebugger::addTrackedObject(void* obj, const hkClass& klass, const char* group, hkUlong tagId)
{
	hkVisualDebuggerTrackedObject& to = m_trackedObjects.expandOne();
	to.m_ptr = obj;
	to.m_class = &klass;
	to.m_tag = tagId;

	for (int i = 0; i < m_trackCallbacks.getSize(); ++i)
	{
		(m_trackCallbacks[i])(obj, &klass, true, tagId, m_trackCallbackHandles[i]);
	}
}
}   // namespace f4m_1419c5b70

// @f4 0x1419c5c40
namespace f4m_1419c5c40 {
class hkClass;
typedef unsigned __int64 hkUlong;

// src: Havok (hkBool, one byte)
class hkBool
{
public:
    hkBool(bool b) : m_bool((char)b) {}

    char m_bool;
};

// src: Havok (hkMemUtil::memCpyOneAligned: copy one element in aligned words)
namespace hkMemUtil
{
    template <int ELEMENTSIZE, int ALIGNMENT>
    void memCpyOneAligned(void* dst, const void* src)
    {
        int i = 0;
        do {
            reinterpret_cast<__int64*>(dst)[i] = reinterpret_cast<const __int64*>(src)[i];
        } while (++i < int(ELEMENTSIZE / sizeof(__int64)));
    }
}

// src: Havok (hkArray, the parts used here)
template <class T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    void removeAt(int index)
    {
        m_size--;
        if (m_size != index)
            hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
    }

    T* m_data;               // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: Havok (hkVisualDebuggerTrackedObject)
struct hkVisualDebuggerTrackedObject
{
    void* m_ptr;              // 00
    const hkClass* m_class;   // 08
    hkUlong m_tag;            // 10
};

typedef void (__cdecl* hkVisualDebuggerTrackedObjectCallback)(void* ptr, const hkClass* klass, hkBool wasAdded, hkUlong tagId, void* userHandle);

// src: PC_PDB_2019 (hkVisualDebugger, fields this function uses)
class hkVisualDebugger
{
public:
    void removeTrackedObject(void* obj);

    void callTrackCallbacks(void* obj, const hkClass* klass, hkBool wasAdded, hkUlong tagId)
    {
        for (int c = 0; c < m_trackCallbacks.getSize(); ++c)
            (m_trackCallbacks[c])(obj, klass, wasAdded, tagId, m_trackCallbackHandles[c]);
    }

    void* m_vtable;                                                   // 00 hkReferencedObject
    unsigned int m_memSizeAndRefCount;                                // 08
    void* m_server;                                                   // 10
    bool s_SuppressPollForNewClients;                                 // 18
    hkArray<void*> m_clients;                                         // 20 hkVisualDebuggerClient, not used here
    hkArray<void*> m_contexts;                                        // 30
    hkArray<hkVisualDebuggerTrackedObject> m_trackedObjects;          // 40
    hkArray<hkVisualDebuggerTrackedObjectCallback> m_trackCallbacks;  // 50
    hkArray<void*> m_trackCallbackHandles;                            // 60
};

// src: PC_PDB_2019 0x1419c5c40
void hkVisualDebugger::removeTrackedObject(void* obj)
{
    for (int i = 0; i < m_trackedObjects.getSize(); ++i) {
        if (m_trackedObjects[i].m_ptr == obj) {
            m_trackedObjects.removeAt(i);

            callTrackCallbacks(obj, 0, false, 0);
            return;
        }
    }
}
}   // namespace f4m_1419c5c40

// @f4 0x1419c5d30
namespace f4m_1419c5d30 {
class hkProcessHandler {
public:
    virtual ~hkProcessHandler();
    virtual void registerProcess(const char*, int);
    virtual int getProcessId(const char*) = 0;
    virtual const char* getProcessName(int) = 0;
    virtual void getProcessByName();
    virtual void getProcessesByType();
    virtual void selectProcess(int) = 0;
    virtual hkResult createProcess(int) = 0;
};
class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler {};
struct hkVisualDebuggerClient {
    void* m_socket;
    hkServerProcessHandler* m_processHandler;
};
class hkVisualDebugger : public hkReferencedObject {
    char serverAndContextState[104];
    hkArray<hkStringPtr> m_defaultProcesses;
    hkArray<hkStringPtr> m_requiredProcesses;
public:
    void createRequiredAndDefaultProcessList(hkVisualDebuggerClient&, hkStringBuf&);
};

// src: PC_PDB_2019 0x1419c5d30
void hkVisualDebugger::createRequiredAndDefaultProcessList(hkVisualDebuggerClient& vdbClient, hkStringBuf& viewerNames) {
    viewerNames = "Turning on the following viewers: [";
    for (int i = 0; i < m_requiredProcesses.getSize(); ++i) {
        int id = vdbClient.m_processHandler->getProcessId(m_requiredProcesses[i]);
        if (id >= 0) {
            viewerNames.appendJoin(" ", m_requiredProcesses[i]);
            vdbClient.m_processHandler->createProcess(id);
        }
    }
    for (int i = 0; i < m_defaultProcesses.getSize(); ++i) {
        int id = vdbClient.m_processHandler->getProcessId(m_defaultProcesses[i]);
        if (id >= 0 && m_requiredProcesses.indexOf(m_defaultProcesses[i]) == -1) {
            viewerNames.appendJoin(" ", m_defaultProcesses[i]);
            vdbClient.m_processHandler->createProcess(id);
        }
    }
    viewerNames += "]";
}
}   // namespace f4m_1419c5d30
