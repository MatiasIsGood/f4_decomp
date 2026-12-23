// src/f4staging/f4blk_1419c0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>

// @f4 0x1419c5010
namespace f4m_1419c5010 {
// Havok 2014.1 hkSocket.h
class hkSocket : public hkReferencedObject
{
	public:
		enum SOCKET_EVENTS
		{
			SOCKET_NOEVENTS = 0,
			SOCKET_CAN_READ = 1,
			SOCKET_CAN_WRITE = 2,
			SOCKET_CONNECT = 4,
			SOCKET_CLOSED = 8,
			SOCKET_ALLEVENTS = 0xff
		};

		virtual hkBool isOk() const = 0;
		virtual void close() = 0;
		virtual int read( void* buf, int nbytes) = 0;
		virtual int write( const void* buf, int nbytes) = 0;
		virtual hkResult connect( const char* remote, int port) = 0;
		virtual hkResult listen(int port) = 0;
		virtual hkResult asyncSelect(void* notificationHandle, hkUint32 message, SOCKET_EVENTS events) { return HK_FAILURE; }
		virtual bool canRead() { return false; }
		virtual hkSocket* pollForNewClient() = 0;
};

// hkSocket::create (static function pointer, not in the shared map)
extern hkSocket* (*DAT_143839280)();
// hkSingleton<hkError>::s_instance (static member name not in the shared map)
extern hkError* DAT_145b03130;

// Havok 2014.1 hkVisualDebugger.h
class hkVisualDebugger : public hkReferencedObject
{
	public:
		void serve(int listenPort);

	protected:
		hkSocket* m_server;
};

// src: PC_PDB_2019 0x1419c5010
void hkVisualDebugger::serve(int listenPort)
{
	DAT_145b03130->sectionBegin(0x1293ade8, "Serving");

	if( m_server == 0 )
	{
		hkResult result = HK_FAILURE;
		m_server = DAT_143839280();
		if( m_server )
		{
			result = m_server->listen(listenPort);
			if( result == HK_SUCCESS )
			{
				char reportBuf[512];
				hkErrStream ostr(reportBuf, sizeof(reportBuf));
				ostr << "Server created and will poll for new client(s) on port " << listenPort << " every frame";
				hkError::messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 111);
			}
			else
			{
				m_server->removeReference();
				m_server = 0;
			}
		}
		if( result != HK_SUCCESS )
		{
			char reportBuf[512];
			hkErrStream ostr(reportBuf, sizeof(reportBuf));
			ostr << "Server could not be created, please check that you platform supports sockets with the hkBase library";
			hkError::messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 122);
		}
	}
	else
	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, sizeof(reportBuf));
		ostr << "Server has already been created, only one server allowed per visual debugger instance";
		hkError::messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 127);
	}

	DAT_145b03130->sectionEnd();
}
}   // namespace f4m_1419c5010

// @f4 0x1419c51e0
namespace f4m_1419c51e0 {
extern hkError *DAT_145b03130;
class hkFileSystem : public hkReferencedObject {
public:
  virtual void openReader();
  virtual hkRefNew<hkStreamWriter> openWriter(const char *, int) = 0;
};
extern hkFileSystem *DAT_145b03138;
extern char DAT_142db89f4[];
class hkSocket;
class hkStreamReader;
struct hkVisualDebuggerClient {
  hkSocket *m_socket;
  void *m_processHandler;
};
class hkVisualDebugger : public hkReferencedObject {
  char contextState[16];
  hkArray<hkVisualDebuggerClient> m_clients;

protected:
  void createClient(hkSocket *, hkStreamReader *, hkStreamWriter *);

public:
  void capture(const char *captureFilename);
  void createRequiredAndDefaultProcessList(hkVisualDebuggerClient &,
                                           hkStringBuf &);
};
// src: PC_PDB_2019 0x1419c51e0
void hkVisualDebugger::capture(const char *captureFilename) {
  DAT_145b03130->sectionBegin(0x1293ade7, "Capturing");
  hkRefPtr<hkStreamWriter> writer =
      DAT_145b03138->openWriter(captureFilename, 3);
  if (writer && writer->isOk()) {
    {
      char reportBuf[512];
      hkErrStream ostr(reportBuf, sizeof(reportBuf));
      ostr << "Capturing simulation state to '" << captureFilename
           << DAT_142db89f4;
      hkError::messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 171);
    }
    createClient(0, 0, writer);
    hkVisualDebuggerClient &client = m_clients.back();
    hkStringBuf viewerNames;
    createRequiredAndDefaultProcessList(client, viewerNames);
    {
      char reportBuf[512];
      hkErrStream ostr(reportBuf, sizeof(reportBuf));
      ostr << viewerNames.cString();
      hkError::messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 182);
    }
  } else {
    char reportBuf[512];
    hkErrStream ostr(reportBuf, sizeof(reportBuf));
    ostr << "Capture file '" << captureFilename
         << "' could not be opened for writing";
    hkError::messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 186);
  }
  DAT_145b03130->sectionEnd();
}
}   // namespace f4m_1419c51e0

// @f4 0x1419c5990
namespace f4m_1419c5990 {
// hkVisualDebugger::removeDefaultProcess
// src: PC_PDB_2019 0x1419c5990

extern hkError*   DAT_145b03130;
extern const char DAT_142dea3b0[];

class hkVisualDebugger {
public:
    void removeDefaultProcess(const char* processName);

    char                 pad00[0x78];
    hkArray<hkStringPtr> m_defaultProcesses;  // 78
};

void hkVisualDebugger::removeDefaultProcess(const char* processName)
{
    for (int i = 0; i < m_defaultProcesses.getSize(); ++i) {
        if (hkString::strCmp(m_defaultProcesses[i], processName) == 0) {
            m_defaultProcesses.removeAtAndCopy(i);
            return;
        }
    }
    DAT_145b03130->sectionBegin(0x76565454, "removeDefaultProcess");
    {
        char buf[512];
        hkErrStream ostr(buf, sizeof(buf));
        ostr << "The default Process'" << processName << DAT_142dea3b0;
        hkError::messageReport(-1, buf, "hkVisualDebugger.cpp", 0x196);
    }
    DAT_145b03130->sectionEnd();
}
}   // namespace f4m_1419c5990

// @f4 0x1419c5f50
namespace f4m_1419c5f50 {
extern "C" hkUint64 FUN_141a772f0();
extern "C" hkUint64 FUN_141a77300();

class hkStopwatch {
public:
    hkUint64 m_ticks_at_start;  // +0x00
    hkUint64 m_running_total;   // +0x08
    hkUint64 m_ticks_at_split;  // +0x10
    hkUint64 m_split_total;     // +0x18
    bool m_running_flag;        // +0x20
    int m_num_timings;          // +0x24

protected:
    static float divide64(hkUint64 a, hkUint64 b);

public:
    inline hkUint64 getElapsedTicks() const {
        hkUint64 t = m_running_total;
        if (m_running_flag) {
            t += FUN_141a772f0() - m_ticks_at_start;
        }
        return t;
    }

    inline float getElapsedSeconds() const {
        return divide64(getElapsedTicks(), FUN_141a77300());
    }

    inline void stop() {
        hkUint64 now = FUN_141a772f0();
        m_running_flag = false;
        m_running_total += now - m_ticks_at_start;
        m_split_total += now - m_ticks_at_split;
        ++m_num_timings;
    }

    inline void reset() {
        m_ticks_at_start = 0;
        m_running_total = 0;
        m_ticks_at_split = 0;
        m_split_total = 0;
        m_num_timings = 0;
    }

    inline void start() {
        m_running_flag = true;
        m_ticks_at_start = FUN_141a772f0();
        m_ticks_at_split = m_ticks_at_start;
    }
};

class hkVdbError {
public:
    virtual ~hkVdbError() {}
    virtual void p1() {}
    virtual void p2() {}
    virtual void p3() {}
    virtual void p4() {}
    virtual void p5() {}
    virtual void p6() {}
    virtual void p7() {}
    virtual void p8() {}
    virtual void p9() {}
    virtual void sectionBegin(int id, const char* name) = 0; // +0x50
    virtual void sectionEnd() = 0;                            // +0x58
};

extern hkVdbError* DAT_145b03130;

class hkProcessHandler {
public:
    virtual ~hkProcessHandler() {}
    virtual void p1() {}
    virtual void p2() {}
    virtual void p3() {}
    virtual void p4() {}
    virtual bool isOk() const { return false; } // +0x28
    virtual void p6() {}
    virtual void step(float frameTimeMs) {} // +0x38
};

class hkServerProcessHandler {
public:
    hkUint8 m_pad[0x18];
    hkProcessHandler* m_handler; // wait: secondary base at +0x18
};

struct hkVdbProcessHandler : public hkReferencedObject {
    hkUint8 m_pad[8];
    hkProcessHandler m_iface; // +0x18
};

struct hkVdbClient {
    void* m_socket;
    hkVdbProcessHandler* m_handler;
};

static inline float hkFabsF(float r) {
    __m128i v = _mm_castps_si128(_mm_load_ss(&r));
    v = _mm_slli_epi32(v, 1);
    v = _mm_srli_epi32(v, 1);
    return _mm_cvtss_f32(_mm_castsi128_ps(v));
}

class hkVisualDebugger {
public:
    virtual ~hkVisualDebugger() {}
    virtual void p1() {}
    virtual void p2() {}
    virtual void p3() {}
    virtual void p4() {}
    virtual void pollForNewClients() = 0; // +0x28

    hkUint8 m_pad0[0x18];
    hkArray<hkVdbClient> m_clients;       // +0x20
    hkUint8 m_pad1[0x68];
    bool m_useDefaultTimer;               // +0x98
    hkStopwatch m_frameTimer;             // +0xa0
    hkUint8 m_pad2[0x08];
    bool m_suppressTimerWarning;          // +0xd0

protected:
    void writeStep(int clientIndex, float frameTimeMs);
    void deleteClient(int clientIndex);
public:
    void step(float frameTimeInMs);
};

void hkVisualDebugger::step(float frameTimeInMs) {
    float timeMs = 16.0f;
    if (m_useDefaultTimer) {
        timeMs = m_frameTimer.getElapsedSeconds() * 1000.0f;
        m_frameTimer.stop();
    }
    m_useDefaultTimer = true;
    if (hkFabsF(frameTimeInMs) > 1.1920928955078125e-07f || !m_suppressTimerWarning) {
        timeMs = frameTimeInMs;
    }

    pollForNewClients();

    for (int i = m_clients.getSize() - 1; i >= 0; --i) {
        hkVdbClient* clients = m_clients.begin();
        if (clients[i].m_handler->m_iface.isOk()) {
            clients[i].m_handler->m_iface.step(timeMs);
            writeStep(i, timeMs);
        }
        if (!clients[i].m_handler->m_iface.isOk()) {
            DAT_145b03130->sectionBegin(0x76e3a642, "Client Dies");
            {
                char buf[512];
                hkErrStream err(buf, 512);
                err << "Client has died, cleaning up (host name not available at present)";
                hkError::messageReport(-1, buf, "hkVisualDebugger.cpp", 0x170);
            }
            DAT_145b03130->sectionEnd();
            deleteClient(i);
        }
    }

    if (m_useDefaultTimer) {
        m_frameTimer.reset();
        m_frameTimer.start();
    }
}
}   // namespace f4m_1419c5f50
