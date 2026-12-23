// src/f4staging/f4blk_1419c0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x1419c61a0
namespace f4m_1419c61a0 {
// Minimal Havok stand-ins. Field offsets and the virtual slot come from the
// original type layout; only members used by this function are modelled.
// src: PC_PDB_2019 0x1419c61a0

extern "C" unsigned __int64 FUN_141a772f0();

class hkStreamReader { public: char m_firstByte; };
class hkStreamWriter { public: char m_firstByte; };

class hkOstream {
public:
    virtual ~hkOstream();
    hkOstream& operator<<(const char* text);
};

class hkErrStream : public hkOstream {
public:
    hkErrStream(void* buffer, int size);
    virtual ~hkErrStream();

    void* m_buffer;
    int m_size;
    char m_padding[4];
};

class hkError {
public:
    static int messageReport(int id, const char* text, const char* file, int line);
};

class hkStopwatch {
public:
    static unsigned __int64 getTicksPerSecond() { return FUN_141a772f0(); }

    void stop() {
        if (m_running) {
            const unsigned __int64 now = getTicksPerSecond();
            const unsigned __int64 totalDelta = now - m_startTicks;
            const unsigned __int64 elapsedDelta = now - m_stopTicks;
            m_running = false;
            m_totalTicks += totalDelta;
            m_elapsedTicks += elapsedDelta;
            ++m_numFrames;
        }
    }

    void start() {
        m_running = true;
        const unsigned __int64 now = getTicksPerSecond();
        m_startTicks = now;
        m_stopTicks = now;
    }

    unsigned __int64 m_startTicks;    // +0x00
    unsigned __int64 m_totalTicks;    // +0x08
    unsigned __int64 m_stopTicks;     // +0x10
    unsigned __int64 m_elapsedTicks;  // +0x18
    bool m_running;                   // +0x20
    int m_numFrames;                  // +0x24
};

class hkSocket {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual hkSocket* accept() = 0;      // vtable +0x60

    hkStreamReader* getReader() { return &m_reader; }
    hkStreamWriter* getWriter() { return &m_writer; }

    char m_pad0[8];                    // +0x08
    hkStreamReader m_reader;           // +0x10
    char m_pad1[0x17];                 // +0x18
    hkStreamWriter m_writer;           // +0x28
};

class hkVisualDebugger {
public:
    virtual void pollForNewClients();  // src: PC_PDB_2019 0x1419c61a0

protected:
    void createClient(hkSocket* socket, hkStreamReader* reader, hkStreamWriter* writer);

private:
    char m_basePad[8];                         // +0x08
    hkSocket* m_server;                        // +0x10
    bool s_SuppressPollForNewClients;          // +0x18
    char m_clientsPad[0x98 - 0x19];            // +0x19 .. +0x98
    bool m_amTimingFrame;                      // +0x98
    char m_timerPad[0xa0 - 0x99];              // +0x99 .. +0xa0
    hkStopwatch m_frameTimer;                  // +0xa0
};

// src: PC_PDB_2019 0x1419c61a0
void hkVisualDebugger::pollForNewClients()
{
    if (s_SuppressPollForNewClients)
    {
        return;
    }

    if (m_amTimingFrame)
    {
        m_frameTimer.stop();
    }

    if (m_server)
    {
        hkSocket* newClient = m_server->accept();
        if (newClient)
        {
            {
                char reportBuf[0x200];
                hkErrStream ostr(reportBuf, sizeof(reportBuf));
                ostr << "A new network client has been received (host name not available at present)";
                hkError::messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 0x138);
            }
            createClient(newClient, newClient->getReader(), newClient->getWriter());
        }
    }

    if (m_amTimingFrame)
    {
        m_frameTimer.start();
    }
}
}   // namespace f4m_1419c61a0

// @f4 0x1419c62b0
namespace f4m_1419c62b0 {
class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char DAT_14382a4d0[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkStringPtr {
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline void clear() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        m_size = 0;
    }

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkProcessContext {
public:
    virtual void vfn00();
    virtual void vfn08();
    virtual void setOwner(void* owner);
};

struct hkVdbClient {
    uint8_t unk00[0x10];
};

struct hkVdbProcess {
    uint8_t unk00[0x18];
};

class hkVisualDebugger : public hkReferencedObject {
public:
    void shutdown();
    virtual ~hkVisualDebugger();

    uint8_t unk10[0x10];
    hkPodArray<hkVdbClient> m_clients;
    hkPodArray<hkProcessContext*> m_contexts;
    hkPodArray<hkVdbProcess> m_trackedObjects;
    hkPodArray<void*> m_trackedObjectListeners;
    hkPodArray<void*> m_processHandlers;
    hkReferencedObject* m_trackNode;
    hkObjArray<hkStringPtr> m_defaultProcesses;
    hkObjArray<hkStringPtr> m_overrideProcesses;
};

// src: PC_PDB_2019 0x1419c62b0
hkVisualDebugger::~hkVisualDebugger() {
    shutdown();
    for (int i = 0; i < m_contexts.m_size; ++i) {
        m_contexts.m_data[i]->setOwner(0);
    }
    m_defaultProcesses.clear();
    m_overrideProcesses.clear();
    if (m_trackNode) {
        m_trackNode->removeReference();
    }
}
}   // namespace f4m_1419c62b0

// @f4 0x1419c6650
namespace f4m_1419c6650 {
// src: PC_PDB_2019 0x1419c6650

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" hkMemoryAllocator DAT_14382a4d0;
struct hkContainerHeapAllocator {};

template <typename T, typename Allocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~hkArray() {
        int cap = m_capacityAndFlags;
        m_size = 0;
        if (cap >= 0) {
            hkMemoryAllocator& alloc = DAT_14382a4d0;
            alloc.bufFree(m_data, (cap & 0x3fffffff) * (int)sizeof(T));
        }
    }
};

class hkProcess {
public:
    virtual ~hkProcess();
    virtual int getProcessTag();
};

class hkProcessFactory {
public:
    int getProcessId(const char* name);
};

extern "C" hkProcessFactory* DAT_145b0a1a0;

class hkVisualDebugger {
public:
    hkProcess* getCurrentProcessByName(const char* name) const;
    void getCurrentProcesses(hkArray<hkProcess*, hkContainerHeapAllocator>& processes) const;
};

hkProcess* hkVisualDebugger::getCurrentProcessByName(const char* name) const {
    int pid = DAT_145b0a1a0->getProcessId(name);
    if (pid != -1) {
        hkArray<hkProcess*, hkContainerHeapAllocator> procs;
        getCurrentProcesses(procs);
        for (int i = 0; i < procs.m_size; ++i) {
            if (procs.m_data[i]->getProcessTag() == pid) {
                return procs.m_data[i];
            }
        }
    }
    return 0;
}
}   // namespace f4m_1419c6650

// @f4 0x1419c6a70
namespace f4m_1419c6a70 {
class hkSocket;
class hkStreamReader;
class hkProcessContext;
class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkDebugDisplayHandler;
class hkProcess;
class hkProcessHandler;
class hkCommandRouter;
class hkServerProcessHandler;

struct hkVisualDebuggerClient
{
	hkSocket* m_socket;
	hkServerProcessHandler* m_processHandler;
};

struct hkVisualDebuggerTrackedObject
{
	void* m_ptr;
	const hkClass* m_class;
	hkUlong m_tag;
};

typedef void (__cdecl* hkVisualDebuggerTrackedObjectCallback)(void* ptr, const hkClass* klass, hkBool wasAdded,
															 hkUlong tagId, void* userCallbackHandle);

struct __declspec(align(8)) hkStopwatch
{
	char m_data[0x30];
};

class hkProcess
{
public:
	enum ProcessType
	{
		PROCESS_TYPE_UNKNOWN
	};

	virtual ~hkProcess() {}
	virtual int getProcessTag();
	virtual ProcessType getType();
	virtual void getConsumableCommands(hkUint8*& commands, int& numCommands);
	virtual void consumeCommand(hkUint8 command);
	virtual bool isOk();
	virtual void init();
	virtual void step(float frameTimeInMs);

	hkBool m_selectable;
	hkDisplaySerializeIStream* m_inStream;
	hkDisplaySerializeOStream* m_outStream;
	hkDebugDisplayHandler* m_displayHandler;
	hkProcessHandler* m_processHandler;
};

class hkProcessHandler
{
public:
	virtual ~hkProcessHandler() {}
	virtual hkResult registerProcess(const char* name, int id);
	virtual int getProcessId(const char* name);
	virtual const char* getProcessName(int id);
	virtual hkProcess* getProcessByName(const char* name);
	virtual void getProcessesByType(int type, hkArray<hkProcess*>& processes);
	virtual hkResult selectProcess(int id);
	virtual hkResult createProcess(int id);
	virtual hkResult deleteProcess(int id);
};

class hkCommandRouter : public hkReferencedObject
{
};

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess
{
public:
	hkServerProcessHandler(hkArray<hkProcessContext*>& contexts, hkStreamReader* inStream,
						   hkStreamWriter* outStream);

	hkResult registerAllAvailableProcesss();

protected:
	hkCommandRouter m_commandRouter;
	hkArray<hkProcess*> m_processList;
	hkArray<hkProcessContext*> m_contexts;
	char m_padding[24];
};

class hkVersionReporter
{
public:
	static hkResult sendStructureLayout(hkStreamWriter* writer);
	static hkResult sendVersionInformation(hkStreamWriter* writer);
};

class hkVisualDebugger : public hkReferencedObject
{
public:
	virtual ~hkVisualDebugger() {}
	virtual void step(float frameTimeInMs = 0) {}
	virtual void pollForNewClients() {}

protected:
	void deleteClient(int i);
	void createClient(hkSocket* socket, hkStreamReader* reader, hkStreamWriter* writer);
	void writeStep(int i, float t);

	hkSocket* m_server;
	bool s_SuppressPollForNewClients;
	hkArray<hkVisualDebuggerClient, hkContainerHeapAllocator> m_clients;
	hkArray<hkProcessContext*, hkContainerHeapAllocator> m_contexts;
	hkArray<hkVisualDebuggerTrackedObject, hkContainerHeapAllocator> m_trackedObjects;
	hkArray<hkVisualDebuggerTrackedObjectCallback, hkContainerHeapAllocator> m_trackCallbacks;
	hkArray<void*, hkContainerHeapAllocator> m_trackCallbackHandles;
	const hkVtableClassRegistry* m_classReg;
	hkArray<hkStringPtr, hkContainerHeapAllocator> m_defaultProcesses;
	hkArray<hkStringPtr, hkContainerHeapAllocator> m_requiredProcesses;
	hkBool m_amTimingFrame;
	hkStopwatch m_frameTimer;
	hkBool m_overrideFrameTimeIfZero;
};

// src: PC_PDB_2019 0x1419c6a70
void hkVisualDebugger::createClient(hkSocket* socket, hkStreamReader* reader, hkStreamWriter* writer)
{
	if (writer != NULL)
	{
		hkVersionReporter::sendStructureLayout(writer);
		hkVersionReporter::sendVersionInformation(writer);
	}

	hkVisualDebuggerClient* client = m_clients.expandBy(1);
	client->m_socket = socket;

	hkServerProcessHandler* processHandler = static_cast<hkServerProcessHandler*>(
		hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkServerProcessHandler)));
	if (processHandler != NULL)
	{
		processHandler = new (processHandler) hkServerProcessHandler(m_contexts, reader, writer);
	}
	client->m_processHandler = processHandler;

	client->m_processHandler->registerAllAvailableProcesss();

	for (int i = 0; i < m_requiredProcesses.getSize(); ++i)
	{
		int processId = client->m_processHandler->getProcessId(m_requiredProcesses[i].cString());
		if (processId >= 0)
		{
			client->m_processHandler->createProcess(processId);
			client->m_processHandler->selectProcess(processId);
		}
	}

	for (int i = 0; i < m_defaultProcesses.getSize(); ++i)
	{
		int processId = client->m_processHandler->getProcessId(m_defaultProcesses[i].cString());
		if (processId >= 0 && m_requiredProcesses.indexOf(m_defaultProcesses[i]) == -1)
		{
			client->m_processHandler->selectProcess(processId);
		}
	}

	writeStep(m_clients.getSize() - 1, 0.0f);
}
}   // namespace f4m_1419c6a70
