// src/f4staging/f4blk_141990000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141997440
namespace f4m_141997440 {
// Havok 2014.1 hkStackTracer.h, only what this function uses.
class hkStackTracer
{
	public:

		hkStackTracer();
		virtual ~hkStackTracer();

		typedef void (__cdecl *printFunc)(const char*, void* context);

		void dumpStackTrace( const hkUlong* trace, int numtrace, printFunc pfunc, void* context=0 ) const;
		int getStackTrace( hkUlong* trace, int maxtrace, int framesToSkip = 0 );
};

// Havok 2014.1 hkDefaultError.h, only what this function uses.
class hkDefaultError : public hkError
{
	protected:

		virtual void showMessage(const char* what, int id, const char* desc, const char* file, int line, hkBool stackTrace=true);

	public:

		hkPointerMap<int, int> m_disabledAssertIds;
		hkArray<int> m_sectionIds;
		hkErrorReportFunction m_errorFunction;
		void* m_errorObject;
		hkError::Message m_minimumMessageLevel;
};

// Formats one error message, sends it to the report function, then optionally a stack trace.
// src: PC_PDB_2019 0x141997440
void hkDefaultError::showMessage(const char* what, int id, const char* desc, const char* file, int line, hkBool stackTrace)
{
	char buffer[0x2000];

	if ( id == 0 && file == 0 )
	{
		hkString::snprintf(buffer, sizeof(buffer), "%s", desc);
	}
	else if ( id == 0 || id == -1 )
	{
		hkString::snprintf(buffer, sizeof(buffer), "%s(%d): %s: %s", file, line, what, desc);
	}
	else
	{
		hkString::snprintf(buffer, sizeof(buffer), "%s(%d): [0x%08X] %s: %s", file, line, id, what, desc);
	}
	buffer[sizeof(buffer) - 1] = 0;

	(*m_errorFunction)(buffer, m_errorObject);

	if ( stackTrace )
	{
		hkStackTracer tracer;
		hkUlong trace[128];
		int ntrace = tracer.getStackTrace(trace, 128);
		if ( ntrace > 2 )
		{
			(*m_errorFunction)("Stack trace is:\n", m_errorObject);
			// first two frames are in this file
			tracer.dumpStackTrace(trace + 2, ntrace - 2, m_errorFunction, m_errorObject);
		}
	}
}
}   // namespace f4m_141997440

// @f4 0x141997700
namespace f4m_141997700 {
class hkSeekableStreamReader;

// Havok 2014.1 hkStreamReader.h
class hkStreamReader : public hkReferencedObject
{
	public:
		virtual hkBool isOk() const = 0;
		virtual int read(void* buf, int nbytes) = 0;
		virtual int skip(int nbytes);
		virtual int peek(void* buf, int n);
		virtual hkSeekableStreamReader* isSeekTellSupported() { return 0; }
};

// hkSocket::s_platformNetInitialized (not in the shared map)
extern hkBool DAT_145b08b90;
// hkSocket::s_platformNetInit (not in the shared map)
extern void (__cdecl *DAT_143839288)(void);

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
		virtual hkResult asyncSelect(void* notificationHandle, hkUint32 message, SOCKET_EVENTS events);
		virtual bool canRead() { return false; }
		virtual hkSocket* pollForNewClient() = 0;
		virtual void getAddress( hkStringBuf& hostOut, int& portOut ) const;

	protected:
		hkSocket();

	private:
		class ReaderAdapter : public hkStreamReader
		{
			public:
				ReaderAdapter() : m_socket(0) { }
				virtual int read( void* buf, int nbytes );
				virtual hkBool isOk() const;

				hkSocket* m_socket;
		};

		class WriterAdapter : public hkStreamWriter
		{
			public:
				WriterAdapter() : m_socket(0) { }
				virtual int write( const void* buf, int nbytes );
				virtual hkBool isOk() const;

				hkSocket* m_socket;
		};

		ReaderAdapter m_reader;
		WriterAdapter m_writer;
};

// src: PC_PDB_2019 0x141997700
hkSocket::hkSocket()
{
	m_reader.m_socket = this;
	m_writer.m_socket = this;
	if ( DAT_145b08b90 == false && DAT_143839288 )
	{
		DAT_143839288();
		DAT_145b08b90 = true;
	}
}
}   // namespace f4m_141997700
