// src/f4staging/f4blk_141a80000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a8e520
namespace f4m_141a8e520 {
class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkDebugDisplayHandler;
class hkProcessHandler;
class hkProcessContext;
class hkSocket;
class hkClass;

// Havok 2014.1 hkProcess.h
class hkProcess
{
	public:
		virtual ~hkProcess() {}
		virtual int getProcessTag() = 0;

		hkBool m_selectable;
		hkDisplaySerializeIStream* m_inStream;
		hkDisplaySerializeOStream* m_outStream;
		hkDebugDisplayHandler* m_displayHandler;
		hkProcessHandler* m_processHandler;

		virtual void getConsumableCommands( hkUint8*& commands, int& numCommands ) { commands = 0; numCommands = 0; }
		virtual void consumeCommand( hkUint8 command ) { }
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

typedef void (__cdecl* hkVisualDebuggerTrackedObjectCallback)( void* ptr, const hkClass* klass, hkBool wasAdded, hkUlong tagId, void* userCallbackHandle );

class hkVisualDebugger : public hkReferencedObject
{
	public:
		const hkArray<hkVisualDebuggerTrackedObject>& getTrackedObjects() const { return m_trackedObjects; }
		void removeTrackedObjectCallback( hkVisualDebuggerTrackedObjectCallback callback );

	protected:
		hkSocket* m_server;
		bool s_SuppressPollForNewClients;
		hkArray<hkVisualDebuggerClient> m_clients;
		hkArray<hkProcessContext*> m_contexts;
		hkArray<hkVisualDebuggerTrackedObject> m_trackedObjects;
};

// Havok 2014.1 hkPlatformObjectWriter.h
class hkPlatformObjectWriter
{
	public:
		class Cache : public hkReferencedObject
		{
		};
};

// Havok 2014.1 hkInspectProcess.h
class hkInspectProcess : public hkReferencedObject, public hkProcess
{
	public:
		virtual int getProcessTag() { return m_tag; }

		struct ObjectPair
		{
			const void* obj;
			const hkClass* klass;
		};

		int removeTopLevelObject( void* ptr );

		hkArray<ObjectPair> m_autoUpdateList;
		class hkVisualDebugger* m_vdb;

		virtual ~hkInspectProcess();

	protected:
		static int m_tag;
		hkPlatformObjectWriter::Cache* m_cache;
};

// tracked object callback (file-local in hkInspectProcess.cpp, not in the shared map)
void FUN_141a8e690( void* ptr, const hkClass* klass, hkBool wasAdded, hkUlong tagId, void* userCallbackHandle );

// src: PC_PDB_2019 0x141a8e520
hkInspectProcess::~hkInspectProcess()
{
	if (m_vdb)
	{
		const hkArray<hkVisualDebuggerTrackedObject>& objects = m_vdb->getTrackedObjects();
		for (int i = 0; i < objects.getSize(); ++i)
		{
			removeTopLevelObject(objects[i].m_ptr);
		}
		m_vdb->removeTrackedObjectCallback(FUN_141a8e690);
		m_vdb->removeReference();
	}
	m_cache->removeReference();
}
}   // namespace f4m_141a8e520

// @f4 0x141a8eda0
namespace f4m_141a8eda0 {
// Havok 2014.1 hkOArchive.h
class hkOArchive : public hkReferencedObject
{
public:
    hkStreamWriter* getStreamWriter();
    hkBool isOk() const;
};

// Havok 2014.1 hkDisplaySerializeOStream.h
class hkDisplaySerializeOStream : public hkOArchive
{
};

class hkDisplaySerializeIStream;
class hkDebugDisplayHandler;

// Havok 2014.1 hkVdbCommandWriter.h
class hkVdbCommandWriter : public hkStreamWriter
{
public:
    hkVdbCommandWriter(hkStreamWriter* writer, hkUint8 command, hkUint32 size = 2048);
    virtual void flush();
    ~hkVdbCommandWriter();
    virtual hkBool isOk() const;
    virtual int write(const void* buf, int nbytes);

protected:
    hkArray<char>::Debug m_buffer;
    hkStreamWriter* m_writer;
    int m_writePos;
    hkUint8 m_command;
};

// Havok 2014.1 hkVisualDebuggerProtocol.h
namespace hkVisualDebuggerProtocol
{
    enum ServerToClientCommands
    {
        MEMORY_SNAPSHOT = 0xD1
    };
}

// Havok 2014.1 hkTrackerScanSnapshot.h
class hkTrackerScanSnapshot : public hkReferencedObject
{
};

// Havok 2014.1 hkTrackerSnapshotUtil.h
class hkTrackerSnapshotUtil
{
public:
    static hkTrackerScanSnapshot* __cdecl createSnapshot();
};

// Havok 2014.1 hkVdbStreamReportUtil.h
class hkVdbStreamReportUtil
{
public:
    static void __cdecl generateReport(const hkTrackerScanSnapshot* scanSnapshot, hkOstream& stream);
};

class hkProcess;

// Havok 2014.1 hkProcessHandler.h
class hkProcessHandler
{
public:
    virtual ~hkProcessHandler() {}
    virtual hkResult registerProcess(const char* name, int id) = 0;
    virtual int getProcessId(const char* name) = 0;
    virtual const char* getProcessName(int id) = 0;
    virtual hkProcess* getProcessByName(const char* name) = 0;
    virtual void getProcessesByType(int type, hkArray<hkProcess*>& processes) = 0;
    virtual hkResult selectProcess(int id) = 0;
    virtual hkResult createProcess(int id) = 0;
    virtual hkResult deleteProcess(int id) = 0;
};

// Havok 2014.1 hkProcess.h
class hkProcess
{
public:
    enum ProcessType
    {
        HK_PROCESS_TYPE_UNKNOWN = -1,
        HK_PROCESS_TYPE_BEHAVIOR = 1,
    };

    hkProcess(hkBool selectable) : m_selectable(selectable) {}
    virtual ~hkProcess() {}
    virtual int getProcessTag() = 0;
    virtual ProcessType getType() const { return HK_PROCESS_TYPE_UNKNOWN; }

    hkBool m_selectable;
    hkDisplaySerializeIStream* m_inStream;
    hkDisplaySerializeOStream* m_outStream;
    hkDebugDisplayHandler* m_displayHandler;
    hkProcessHandler* m_processHandler;

    virtual void getConsumableCommands(hkUint8*& commands, int& numCommands) { commands = 0; numCommands = 0; }
    virtual void consumeCommand(hkUint8 command) {}
    virtual bool isOk() { return m_outStream && m_outStream->isOk(); }
    virtual void init() {}
    virtual void step(hkReal frameTimeInMs) {}
};

// Havok 2014.1 hkMemorySnapshotProcess.h
class hkMemorySnapshotProcess : public hkReferencedObject, public hkProcess
{
public:
    virtual int getProcessTag();
    virtual void step(hkReal frameTimeInMs);

};

extern int DAT_145b0bbfc;   // hkMemorySnapshotProcess::m_tag (static member name not in the symbol map)

// Sends one memory snapshot report to the VDB, then removes this process.
// src: PC_PDB_2019 0x141a8eda0
void hkMemorySnapshotProcess::step(hkReal frameTimeInMs)
{
    if (m_outStream)
    {
        hkVdbCommandWriter writer(m_outStream->getStreamWriter(), hkVisualDebuggerProtocol::MEMORY_SNAPSHOT);
        hkOstream stream(&writer);

        hkTrackerScanSnapshot* snapshot = hkTrackerSnapshotUtil::createSnapshot();
        hkVdbStreamReportUtil::generateReport(snapshot, stream);
        snapshot->removeReference();
    }

    if (m_processHandler)
    {
        m_processHandler->deleteProcess(DAT_145b0bbfc);
    }
}
}   // namespace f4m_141a8eda0
