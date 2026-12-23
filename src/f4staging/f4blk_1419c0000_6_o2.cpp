// src/f4staging/f4blk_1419c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>

// @f4 0x1419c6760
namespace f4m_1419c6760 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t DAT_14382a4d0[];
extern void FUN_1414d7200(uint64_t, uint64_t, uint64_t);

void FUN_1419c6760(int64_t argument1,int64_t *argument2)
{
  ((Callback2V)(*(uint64_t *)(*argument2 + 0x10)))((uint64_t)(argument2), (uint64_t)(argument1));
  if (*(uint32_t *)(argument1 + 0x38) == (*(uint32_t *)(argument1 + 0x3c) & 0x3fffffff)) {
    FUN_1414d7200((uint64_t)(DAT_14382a4d0), (uint64_t)(argument1 + 0x30), (uint64_t)(8));
  }
  *(int64_t **)(*(int64_t *)(argument1 + 0x30) + (int64_t)*(int *)(argument1 + 0x38) * 8) = argument2;
  *(int *)(argument1 + 0x38) = *(int *)(argument1 + 0x38) + 1;
  return;
}
}   // namespace f4m_1419c6760

// @f4 0x1419c6840
namespace f4m_1419c6840 {
class hkClass;

extern "C" {
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;
}

class hkVisualDebugger : public hkReferencedObject {
public:
    typedef void (*TrackedObjectCallback)(void*, const hkClass*, hkBool, unsigned __int64, void*);

    uint8_t pad10[0x40];
    hkArray<TrackedObjectCallback> m_trackCallbacks;
    hkArray<void*> m_trackCallbackHandles;

    void addTrackedObjectCallback(TrackedObjectCallback callback, void* userHandle);
};

// src: PC_PDB_2019 0x1419c6840
void hkVisualDebugger::addTrackedObjectCallback(
    void (*callback)(void*, const hkClass*, hkBool, unsigned __int64, void*),
    void* userHandle)
{
    m_trackCallbacks._pushBack(DAT_14382a4d0, callback);
    m_trackCallbackHandles._pushBack(DAT_14382a4d0, userHandle);
}
}   // namespace f4m_1419c6840

// @f4 0x1419c68e0
namespace f4m_1419c68e0 {
class hkVisualDebugger : public hkReferencedObject
{
public:
    typedef void(__cdecl* TrackedObjectCallback)(void*, const hkClass*, hkBool, unsigned __int64, void*);

    void removeTrackedObjectCallback(TrackedObjectCallback callback);

    void* m_server;
    void* m_unk18;
    hkArrayBase<void*> m_clients;
    hkArrayBase<void*> m_contexts;
    hkArrayBase<void*> m_trackedObjects;
    hkArrayBase<TrackedObjectCallback> m_trackCallbacks;
    hkArrayBase<void*> m_trackCallbackHandles;
};

// src: PC_PDB_2019 0x1419c68e0
void hkVisualDebugger::removeTrackedObjectCallback(TrackedObjectCallback callback)
{
    int index = m_trackCallbacks.indexOf(callback);
    if (index >= 0)
    {
        m_trackCallbacks.removeAt(index);
        m_trackCallbackHandles.removeAt(index);
    }
}
}   // namespace f4m_1419c68e0

// @f4 0x1419c6960
namespace f4m_1419c6960 {
class hkVisualDebugger {
public:
    void SupressPollForNewClient(bool);
};

void hkVisualDebugger::SupressPollForNewClient(bool value)
{
    *reinterpret_cast<bool*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x18) = value;
}
}   // namespace f4m_1419c6960

// @f4 0x1419c6970
namespace f4m_1419c6970 {
// Havok 2014.1 hkSocket.h
class hkSocket : public hkReferencedObject
{
};

// Havok 2014.1 hkServerProcessHandler.h
class hkServerProcessHandler : public hkReferencedObject
{
};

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

protected:
	void deleteClient(int i);

	class hkSocket* m_server;
	bool s_SuppressPollForNewClients;
	hkArray<hkVisualDebuggerClient> m_clients;
	hkArray<hkProcessContext*> m_contexts;
	hkArray<hkVisualDebuggerTrackedObject> m_trackedObjects;
	hkArray<hkVisualDebuggerTrackedObjectCallback> m_trackCallbacks;
	hkArray<void*> m_trackCallbackHandles;
	const hkVtableClassRegistry* m_classReg;
};

// src: PC_PDB_2019 0x1419c6970
void hkVisualDebugger::deleteClient(int i)
{
	hkVisualDebuggerClient& client = m_clients[i];
	if (client.m_processHandler)
	{
		client.m_processHandler->removeReference();
	}
	if (client.m_socket)
	{
		client.m_socket->removeReference();
	}
	m_clients.removeAt(i);
}
}   // namespace f4m_1419c6970

// @f4 0x1419c6cb0
namespace f4m_1419c6cb0 {
// src: PC_PDB_2019 0x1419c6cb0

class hkStreamWriter {
public:
    virtual ~hkStreamWriter();
    virtual void dummy1();
    virtual void dummy2();
    virtual void dummy3();
    virtual void dummy4();
    virtual void dummy5();
    virtual void flush();
};

class hkOArchive {
public:
    hkStreamWriter* getStreamWriter();
};

extern "C" {
    void FUN_1417c5a10(hkOArchive* archive, unsigned int val);
    void FUN_1417c5950(hkOArchive* archive, unsigned char val);
    void FUN_1417c5aa0(hkOArchive* archive, float val);
}

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    int m_memSizeAndFlags;
    int m_referenceCount;
};

class hkProcessHandler {
public:
    virtual ~hkProcessHandler();
};

class hkProcess {
public:
    virtual ~hkProcess();
    virtual int getProcessTag();
    virtual int getType();
    virtual void getConsumableCommands();
    virtual void consumeCommand();
    virtual bool isOk();
    virtual void dummy6();
    virtual void step(float);

    bool m_selectable;
    void* m_inStream;
    hkOArchive* m_outStream;
};

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess {
};

class hkSocket;

struct hkVisualDebuggerClient {
    hkSocket* m_socket;
    hkServerProcessHandler* m_processHandler;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    inline T& operator[](int i) { return m_data[i]; }
};

class hkVisualDebugger : public hkReferencedObject {
protected:
    void writeStep(int i, float t);

    hkSocket* m_server;
    bool s_SuppressPollForNewClients;
    hkArray<hkVisualDebuggerClient> m_clients;
};

void hkVisualDebugger::writeStep(int i, float t)
{
    hkVisualDebuggerClient& client = m_clients[i];
    if (client.m_processHandler->isOk())
    {
        hkOArchive* stream = client.m_processHandler->m_outStream;
        FUN_1417c5a10(stream, 5);
        FUN_1417c5950(stream, 0);
        FUN_1417c5aa0(stream, t);
        stream->getStreamWriter()->flush();
    }
}
}   // namespace f4m_1419c6cb0

// @f4 0x1419c6fa0
namespace f4m_1419c6fa0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419c6fa0)

struct hkMemoryAllocator_1419c6fa0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419c6fa0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419c6fa0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419c6fa0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419c6fa0<Elem_1419c6fa0>;
}   // namespace f4m_1419c6fa0
