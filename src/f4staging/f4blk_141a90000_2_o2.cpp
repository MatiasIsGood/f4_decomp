// src/f4staging/f4blk_141a90000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a92030
namespace f4m_141a92030 {
void FUN_1419eb0d0(void*, void*, int);

void* FUN_141a92030(void* apArg1, void* apArg2, unsigned char apArg3)
{
    FUN_1419eb0d0(apArg1, apArg2, apArg3);
    return apArg2;
}
}   // namespace f4m_141a92030

// @f4 0x141a92410
namespace f4m_141a92410 {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
	void* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
	inline void enter()
	{
		EnterCriticalSection(&m_section);
	}
	inline void leave()
	{
		LeaveCriticalSection(&m_section);
	}

protected:
	_RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkOArchive.h
class hkOArchive : public hkReferencedObject
{
public:
	hkBool isOk() const;
};

// Havok 2014.1 hkDisplaySerializeOStream.h
class hkDisplaySerializeOStream : public hkOArchive
{
public:
	void writeTransform(const hkTransformf& t);
};

// hkOArchive::write8u, write32, write64u (not bound in the shared map)
void FUN_1417c5950(hkOArchive* ar, hkUint8 v);
void FUN_1417c59e0(hkOArchive* ar, hkInt32 v);
void FUN_1417c5a70(hkOArchive* ar, hkUint64 v);

// Havok 2014.1 hkGeometry.h
class hkGeometry
{
public:
	enum GeometryType
	{
		GEOMETRY_STATIC,
		GEOMETRY_DYNAMIC_VERTICES,
	};
};

// Havok 2014.1 hkVisualDebuggerProtocol.h
namespace hkVisualDebuggerProtocol
{
	enum ServerToClientCommands
	{
		HK_ADD_GEOMETRY = 0x01,
		HK_ADD_DYNAMIC_VERTICES_GEOMETRY = 0xD2,
	};
}

class hkDisplayGeometry;

// byte size of the serialized geometry list (file-local helper in hkServerDebugDisplayHandler.cpp, not in the shared map)
int FUN_141a94870(const hkArrayBase<hkDisplayGeometry*>& geometries);

// Havok 2014.1 hkProcess.h
class hkDisplaySerializeIStream;
class hkDebugDisplayHandler;
class hkProcessHandler;

class hkProcess
{
public:
	virtual ~hkProcess();
	virtual int getProcessTag() = 0;

	hkBool m_selectable;
	hkDisplaySerializeIStream* m_inStream;
	hkDisplaySerializeOStream* m_outStream;
	hkDebugDisplayHandler* m_displayHandler;
	hkProcessHandler* m_processHandler;
};

// Havok 2014.1 hkDebugDisplayHandler.h
class hkDebugDisplayHandler
{
public:
	virtual ~hkDebugDisplayHandler();
	virtual hkResult addGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform, hkUlong id, int tag, hkUlong shapeIdHint, hkGeometry::GeometryType geomType) = 0;
};

// Havok 2014.1 hkServerDebugDisplayHandler.h
class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
	virtual int getProcessTag();
	virtual hkResult addGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform, hkUlong id, int tag, hkUlong shapeIdHint, hkGeometry::GeometryType geomType);

protected:
	void sendGeometryData(const hkArrayBase<hkDisplayGeometry*>& geometries);

	mutable hkCriticalSection* m_outstreamLock;
};

// src: PC_PDB_2019 0x141a92410
hkResult hkServerDebugDisplayHandler::addGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform, hkUlong id, int tag, hkUlong shapeIdHint, hkGeometry::GeometryType geomType)
{
	m_outstreamLock->enter();
	if (m_outStream)
	{
		// command, transform (7 floats), id, tag
		const int packetSize = FUN_141a94870(geometries) + 1 + 7 * 4 + 8 + 4;
		FUN_1417c59e0(m_outStream, packetSize);
		if (geomType == hkGeometry::GEOMETRY_DYNAMIC_VERTICES)
		{
			FUN_1417c5950(m_outStream, hkVisualDebuggerProtocol::HK_ADD_DYNAMIC_VERTICES_GEOMETRY);
		}
		else
		{
			FUN_1417c5950(m_outStream, hkVisualDebuggerProtocol::HK_ADD_GEOMETRY);
		}
		sendGeometryData(geometries);
		m_outStream->writeTransform(transform);
		FUN_1417c5a70(m_outStream, id);
		FUN_1417c59e0(m_outStream, tag);
	}
	hkBool streamOK = (m_outStream && m_outStream->isOk());
	m_outstreamLock->leave();
	return streamOK ? HK_SUCCESS : HK_FAILURE;
}
}   // namespace f4m_141a92410

// @f4 0x141a924f0
namespace f4m_141a924f0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void FUN_1417c5950(uint64_t, uint8_t);
extern void FUN_1417c59e0(uint64_t, uint64_t);
extern void FUN_1417c5a70(uint64_t, uint64_t);
extern uint64_t FUN_1417c5ee0(uint64_t, uint64_t);
extern void FUN_141a90e70(uint64_t, uint64_t);

uint32_t * FUN_141a924f0(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5,uint32_t argument6)
{
  bool value1;
  char *value2;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    FUN_1417c59e0((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(0x31));
    FUN_1417c5950((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(0x10));
    FUN_1417c5a70((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3));
    FUN_141a90e70((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument4));
    FUN_1417c5a70((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument5));
    FUN_1417c59e0((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument6));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value2 = (char *)FUN_1417c5ee0((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*value2 != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}
}   // namespace f4m_141a924f0

// @f4 0x141a925c0
namespace f4m_141a925c0 {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
	void* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
	inline void enter()
	{
		EnterCriticalSection(&m_section);
	}
	inline void leave()
	{
		LeaveCriticalSection(&m_section);
	}

protected:
	_RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkOArchive.h
class hkOArchive : public hkReferencedObject
{
public:
	hkBool isOk() const;
};

// Havok 2014.1 hkDisplaySerializeOStream.h
class hkDisplaySerializeOStream : public hkOArchive
{
};

// hkOArchive::write8u, write32, write64u (not bound in the shared map)
void FUN_1417c5950(hkOArchive* ar, hkUint8 v);
void FUN_1417c59e0(hkOArchive* ar, hkInt32 v);
void FUN_1417c5a70(hkOArchive* ar, hkUint64 v);

// Havok 2014.1 hkProcess.h
class hkDisplaySerializeIStream;
class hkDebugDisplayHandler;
class hkProcessHandler;

class hkProcess
{
public:
	virtual ~hkProcess();
	virtual int getProcessTag() = 0;

	hkBool m_selectable;
	hkDisplaySerializeIStream* m_inStream;
	hkDisplaySerializeOStream* m_outStream;
	hkDebugDisplayHandler* m_displayHandler;
	hkProcessHandler* m_processHandler;
};

// Havok 2014.1 hkDebugDisplayHandler.h
class hkDebugDisplayHandler
{
public:
	virtual ~hkDebugDisplayHandler();
	virtual hkResult setGeometryPickable(hkBool isPickable, hkUlong id, int tag) = 0;
};

// Havok 2014.1 hkServerDebugDisplayHandler.h
class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
	virtual int getProcessTag();
	virtual hkResult setGeometryPickable(hkBool isPickable, hkUlong id, int tag);

protected:
	mutable hkCriticalSection* m_outstreamLock;
};

// src: PC_PDB_2019 0x141a925c0
hkResult hkServerDebugDisplayHandler::setGeometryPickable(hkBool isPickable, hkUlong id, int tag)
{
	m_outstreamLock->enter();
	if (m_outStream)
	{
		const int packetSize = 1 + 1 + 8 + 4;
		FUN_1417c59e0(m_outStream, packetSize);
		FUN_1417c5950(m_outStream, 0x12); // hkVisualDebuggerProtocol::HK_SET_GEOMETRY_PICKABLE
		FUN_1417c5950(m_outStream, isPickable);
		FUN_1417c5a70(m_outStream, id);
		FUN_1417c59e0(m_outStream, tag);
	}
	hkBool streamOK = (m_outStream && m_outStream->isOk());
	m_outstreamLock->leave();
	return streamOK ? HK_SUCCESS : HK_FAILURE;
}
}   // namespace f4m_141a925c0

// @f4 0x141a92680
namespace f4m_141a92680 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void FUN_1417c5950(uint64_t, uint8_t);
extern void FUN_1417c59e0(uint64_t, uint32_t);
extern void FUN_1417c5a10(uint64_t, uint64_t);
extern void FUN_1417c5a70(uint64_t, uint64_t);
extern uint64_t FUN_1417c5ee0(uint64_t, uint64_t);

uint32_t * FUN_141a92680(int64_t argument1,uint32_t *argument2,uint32_t argument3,uint64_t argument4, uint32_t argument5)
{
  bool value1;
  char *value2;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    FUN_1417c5a10((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(0x11));
    FUN_1417c5950((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(3));
    FUN_1417c5a10((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3));
    FUN_1417c5a70((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument4));
    FUN_1417c59e0((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument5));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value2 = (char *)FUN_1417c5ee0((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*value2 != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}
}   // namespace f4m_141a92680

// @f4 0x141a92740
namespace f4m_141a92740 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};

struct StackObj40
{
};

extern "C" __declspec(dllimport) void* __stdcall EnterCriticalSection(void*);
void* FUN_1417c5950(void*, unsigned char);
void* FUN_1417c59e0(void*, int);
void* FUN_1417c5a10(void*, int);
void* FUN_1417c5a70(void*, void*);
void* FUN_1417c5aa0(void*, float);
Object2* FUN_1417c5ee0(void*, void*);
extern "C" __declspec(dllimport) void* __stdcall LeaveCriticalSection(void*);

void* FUN_141a92740(Object* apArg1, Object3* apArg2, float apArg3, void* apArg4, int apArg5)
{
    StackObj40 tmp;
    void* result;
    void* result2;
    void* result3;
    void* result4;
    void* result5;
    void* result6;
    Object2* result7;
    void* result8;
    result = EnterCriticalSection(((Object*)((uint8_t*)apArg1 - 0x18))->m20);
    if ((((Object*)((uint8_t*)apArg1 - 0x18))->m0) != 0)
    {
        result2 = FUN_1417c5a10(((Object*)((uint8_t*)apArg1 - 0x18))->m0, 0x11);
        result3 = FUN_1417c5950(((Object*)((uint8_t*)apArg1 - 0x18))->m0, 0x1f);
        result4 = FUN_1417c5aa0(((Object*)((uint8_t*)apArg1 - 0x18))->m0, apArg3);
        result5 = FUN_1417c5a70(((Object*)((uint8_t*)apArg1 - 0x18))->m0, apArg4);
        result6 = FUN_1417c59e0(((Object*)((uint8_t*)apArg1 - 0x18))->m0, apArg5);
    }
    unsigned char value8;
    if ((((Object*)((uint8_t*)apArg1 - 0x18))->m0) != 0)
    {
        result7 = (Object2*)(FUN_1417c5ee0(((Object*)((uint8_t*)apArg1 - 0x18))->m0, &tmp));
        if (result7->m0 == 0)
        {
            goto L_8a;
        }
        value8 = 1;
    }
    else
    {
        L_8a: ;
        value8 = 0;
    }
    result8 = LeaveCriticalSection(((Object*)((uint8_t*)apArg1 - 0x18))->m20);
    apArg2->m0 = (value8 == 0);
    return apArg2;
}
}   // namespace f4m_141a92740

// @f4 0x141a92800
namespace f4m_141a92800 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void FUN_1417c5950(uint64_t, uint8_t);
extern void FUN_1417c59e0(uint64_t, uint32_t);
extern void FUN_1417c5a10(uint64_t, uint64_t);
extern void FUN_1417c5a70(uint64_t, uint64_t);
extern uint64_t FUN_1417c5ee0(uint64_t, uint64_t);
extern void FUN_141a90e70(uint64_t, uint64_t);

uint32_t * FUN_141a92800(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint64_t argument4, uint32_t argument5)
{
  int64_t value1;
  bool value2;
  char *value3;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  value1 = *(int64_t *)(argument1 + -0x18);
  if (value1 != 0) {
    FUN_1417c5a10((uint64_t)(value1), (uint64_t)(0x29));
    FUN_1417c5950((uint64_t)(value1), (uint8_t)(2));
    FUN_141a90e70((uint64_t)(value1), (uint64_t)(argument3));
    FUN_1417c5a70((uint64_t)(value1), (uint64_t)(argument4));
    FUN_1417c59e0((uint64_t)(value1), (uint32_t)(argument5));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value3 = (char *)FUN_1417c5ee0((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*value3 != '\0') {
      value2 = true;
      goto finish;
    }
  }
  value2 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value2;
  return argument2;
}
}   // namespace f4m_141a92800

// @f4 0x141a928c0
namespace f4m_141a928c0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void FUN_1417c5950(uint64_t, uint8_t);
extern void FUN_1417c59e0(uint64_t, uint32_t);
extern void FUN_1417c5a10(uint64_t, uint64_t);
extern void FUN_1417c5a70(uint64_t, uint64_t);
extern void FUN_1417c5c00(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_1417c5ee0(uint64_t, uint64_t);

uint32_t * FUN_141a928c0(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint64_t argument4, uint32_t argument5)
{
  bool value1;
  char *value2;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    FUN_1417c5a10((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(0x4d));
    FUN_1417c5950((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(0x17));
    FUN_1417c5a70((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument4));
    FUN_1417c5c00((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3), (uint64_t)(0x10));
    FUN_1417c59e0((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument5));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value2 = (char *)FUN_1417c5ee0((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*value2 != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}
}   // namespace f4m_141a928c0

// @f4 0x141a92990
namespace f4m_141a92990 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void FUN_1417c5950(uint64_t, uint8_t);
extern void FUN_1417c59e0(uint64_t, uint32_t);
extern void FUN_1417c5a10(uint64_t, uint64_t);
extern void FUN_1417c5a70(uint64_t, uint64_t);
extern uint64_t FUN_1417c5ee0(uint64_t, uint64_t);
extern void FUN_141a90e70(uint64_t, uint64_t);

uint32_t * FUN_141a92990(int64_t argument1,uint32_t *argument2,int64_t argument3,uint64_t *argument4, uint32_t argument5,uint32_t argument6)
{
  uint64_t value1;
  uint64_t value2;
  bool value3;
  char *value4;
  uint64_t value5;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if ((*(int64_t *)(argument1 + -0x18) != 0) && (0 < (int)argument5)) {
    value5 = (uint64_t)argument5;
    do {
      value1 = *(uint64_t *)(argument1 + -0x18);
      value2 = *argument4;
      FUN_1417c5a10((uint64_t)(value1), (uint64_t)(0x29));
      FUN_1417c5950((uint64_t)(value1), (uint8_t)(2));
      FUN_141a90e70((uint64_t)(value1), (uint64_t)(argument3));
      FUN_1417c5a70((uint64_t)(value1), (uint64_t)(value2));
      FUN_1417c59e0((uint64_t)(value1), (uint32_t)(argument6));
      argument3 = argument3 + 0x40;
      argument4 = argument4 + 1;
      value5 = value5 - 1;
    } while (value5 != 0);
  }
  if ((*(int64_t *)(argument1 + -0x18) == 0) ||
     (value4 = (char *)FUN_1417c5ee0((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8)), *value4 == '\0')) {
    value3 = false;
  }
  else {
    value3 = true;
  }
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value3;
  return argument2;
}
}   // namespace f4m_141a92990

// @f4 0x141a92a90
namespace f4m_141a92a90 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void FUN_1417c5950(uint64_t, uint8_t);
extern void FUN_1417c59e0(uint64_t, uint32_t);
extern void FUN_1417c5a10(uint64_t, uint32_t);
extern void FUN_1417c5a70(uint64_t, uint64_t);
extern uint64_t FUN_1417c5ee0(uint64_t, uint64_t);
extern void FUN_141a90e50(uint64_t, uint64_t);

uint32_t * FUN_141a92a90(int64_t argument1,uint32_t *argument2,uint64_t argument3,int64_t *argument4, uint32_t argument5)
{
  bool value1;
  char *value2;
  int value3;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  FUN_1417c5a10((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)((int)argument4[1] * 0xc + 0x11));
  FUN_1417c5950((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(0xd3));
  FUN_1417c5a70((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3));
  FUN_1417c5a10((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)((int)argument4[1]));
  value3 = 0;
  if (0 < (int)argument4[1]) {
    do {
      FUN_141a90e50((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)((int64_t)value3 * 0x10 + *argument4));
      value3 = value3 + 1;
    } while (value3 < (int)argument4[1]);
  }
  FUN_1417c59e0((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument5));
  if ((*(int64_t *)(argument1 + -0x18) == 0) ||
     (value2 = (char *)FUN_1417c5ee0((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8)), *value2 == '\0')) {
    value1 = false;
  }
  else {
    value1 = true;
  }
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}
}   // namespace f4m_141a92a90

// @f4 0x141a92b80
#pragma push_macro("HK_MONITOR_ADD_VALUE")
#pragma push_macro("HK_MONITOR_ADD_VALUE_INTERN")
#pragma push_macro("HK_MONITOR_COMMAND_ADD_VALUE")
#pragma push_macro("HK_MONITOR_COMMAND_BEGIN_TIMER")
#pragma push_macro("HK_MONITOR_COMMAND_END_TIMER")
#pragma push_macro("HK_MONITOR_TYPE_INT")
#pragma push_macro("HK_MONITOR_TYPE_TIMER")
#pragma push_macro("HK_TIMER_BEGIN")
#pragma push_macro("HK_TIMER_END")
#pragma push_macro("HK_TIMER_INTERN")
namespace f4m_141a92b80 {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
	void* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
	inline void enter()
	{
		EnterCriticalSection(&m_section);
	}
	inline void leave()
	{
		LeaveCriticalSection(&m_section);
	}

protected:
	_RTL_CRITICAL_SECTION m_section;
};

class hkMonitorStream;

// hkMonitorStream::m_instance, the thread-local slot of the monitor stream (not named in the shared map)
extern "C" hkThreadLocalData<hkMonitorStream*> DAT_145b02f18;

// Havok 2014.1 hkMonitorStream.h, hkMonitorStream.inl, only what this function uses
class hkMonitorStream
{
	public:

		typedef hkUint32 TimerValue;

		static hkMonitorStream& getInstance()
		{
			return *DAT_145b02f18.getData();
		}

		__forceinline char* __cdecl getEnd() { return m_end.val(); }
		__forceinline char* __cdecl getCapacityMinus16() { return m_capacityMinus16.val(); }
		__forceinline hkBool __cdecl memoryAvailable( ) { return getEnd() < getCapacityMinus16(); }
		__forceinline void __cdecl setEnd(char* ptr) {  m_end = ptr; }

		struct Command
		{
			const char* m_commandAndMonitor;
		};

		struct AddValueCommand : public hkMonitorStream::Command
		{
			float m_value;
		};

		struct TimerCommand : public hkMonitorStream::Command
		{
			TimerValue m_time0;
			TimerValue m_time1;

			__forceinline void setTime() { m_time0 = static_cast<hkUint32>( __rdtsc() ); }
		};

	protected:

		hkPadSpu<char*> m_start;
		hkPadSpu<char*> m_end;
		hkPadSpu<char*> m_capacity;
		hkPadSpu<char*> m_capacityMinus16;
		hkBool m_isBufferAllocatedOnTheHeap;
};

#define HK_MONITOR_TYPE_TIMER "t"
#define HK_MONITOR_TYPE_INT "i"
#define HK_MONITOR_COMMAND_BEGIN_TIMER "T"
#define HK_MONITOR_COMMAND_END_TIMER "E"
#define HK_MONITOR_COMMAND_ADD_VALUE "M"
#define HK_TIMER_INTERN( STREAM, NAME, COMMAND, OBJECT ) { if ( (STREAM).memoryAvailable() ) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND HK_MONITOR_TYPE_TIMER NAME; h->setTime(); (STREAM).setEnd( (char*)(h+1) ); } }
#define HK_MONITOR_ADD_VALUE_INTERN( STREAM, NAME, VALUE, MONITOR_TYPE ) { if ( STREAM.memoryAvailable() ) { hkMonitorStream::AddValueCommand* __restrict h = reinterpret_cast<hkMonitorStream::AddValueCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = HK_MONITOR_COMMAND_ADD_VALUE MONITOR_TYPE NAME; h->m_value = VALUE; (STREAM).setEnd( (char*)(h+1) ); } }
#define HK_TIMER_BEGIN( NAME, OBJECT ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, NAME, HK_MONITOR_COMMAND_BEGIN_TIMER, OBJECT ); }
#define HK_TIMER_END() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, "", HK_MONITOR_COMMAND_END_TIMER, 0 ); }
#define HK_MONITOR_ADD_VALUE( NAME, VALUE, MONITOR_TYPE ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_MONITOR_ADD_VALUE_INTERN( mStream, NAME, VALUE, MONITOR_TYPE ); }

// Havok 2014.1 hkOArchive.h
class hkOArchive : public hkReferencedObject
{
public:
	hkBool isOk() const;
};

// Havok 2014.1 hkDisplaySerializeOStream.h
class hkDisplaySerializeOStream : public hkOArchive
{
};

// hkOArchive::write8u, write32, write32u, write64u, writeArrayFloat32 (not bound in the shared map)
void FUN_1417c5950(hkOArchive* ar, hkUint8 v);
void FUN_1417c59e0(hkOArchive* ar, hkInt32 v);
void FUN_1417c5a10(hkOArchive* ar, hkUint32 v);
void FUN_1417c5a70(hkOArchive* ar, hkUint64 v);
void FUN_1417c5c00(hkOArchive* ar, const hkFloat32* buf, int nelem);

// Havok 2014.1 hkVisualDebuggerProtocol.h
namespace hkVisualDebuggerProtocol
{
	enum ServerToClientCommands
	{
		HK_SKIN_GEOMETRY = 0x18,
	};
}

// Havok 2014.1 hkProcess.h
class hkDisplaySerializeIStream;
class hkDebugDisplayHandler;
class hkProcessHandler;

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
};

// Havok 2014.1 hkDebugDisplayHandler.h
class hkDebugDisplayHandler
{
public:
	virtual ~hkDebugDisplayHandler() {}
	virtual hkResult skinGeometry(hkUlong* ids, int numIds, const hkMatrix4f* poseModel, int numPoseModel, const hkMatrix4f& worldFromModel, int tag ) = 0;
};

// Havok 2014.1 hkServerDebugDisplayHandler.h
class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
	virtual int getProcessTag();
	virtual hkResult skinGeometry(hkUlong* ids, int numIds, const hkMatrix4f* poseModel, int numPoseModel, const hkMatrix4f& worldFromModel, int tag );

protected:
	mutable hkCriticalSection* m_outstreamLock;
};

// src: PC_PDB_2019 0x141a92b80
hkResult hkServerDebugDisplayHandler::skinGeometry(hkUlong* ids, int numIds, const hkMatrix4f* poseModel, int numPoseModel, const hkMatrix4f& worldFromModel, int tag )
{
	HK_TIMER_BEGIN("send skin", 0);

	m_outstreamLock->enter();
	if (m_outStream)
	{
		// command, numIds, ids, numPoseModel, poses, worldFromModel, tag
		const int numPoseFloats = numPoseModel * 16;
		const int packetSize = 1 + 4 + 8 * numIds + 4 + numPoseFloats * 4 + 16 * 4 + 4;
		FUN_1417c5a10(m_outStream, packetSize);
		FUN_1417c5950(m_outStream, hkVisualDebuggerProtocol::HK_SKIN_GEOMETRY);
		FUN_1417c5a10(m_outStream, numIds);
		for (int i = 0; i < numIds; ++i)
		{
			FUN_1417c5a70(m_outStream, ids[i]);
		}
		FUN_1417c5a10(m_outStream, numPoseModel);
		FUN_1417c5c00(m_outStream, reinterpret_cast<const hkFloat32*>(poseModel), numPoseFloats);
		FUN_1417c5c00(m_outStream, reinterpret_cast<const hkFloat32*>(&worldFromModel), 16);
		FUN_1417c59e0(m_outStream, tag);

		HK_MONITOR_ADD_VALUE("bytes", float(packetSize), HK_MONITOR_TYPE_INT);
	}
	hkBool streamOK = (m_outStream && m_outStream->isOk());
	m_outstreamLock->leave();

	HK_TIMER_END();
	return streamOK ? HK_SUCCESS : HK_FAILURE;
}
}   // namespace f4m_141a92b80
#pragma pop_macro("HK_MONITOR_ADD_VALUE")
#pragma pop_macro("HK_MONITOR_ADD_VALUE_INTERN")
#pragma pop_macro("HK_MONITOR_COMMAND_ADD_VALUE")
#pragma pop_macro("HK_MONITOR_COMMAND_BEGIN_TIMER")
#pragma pop_macro("HK_MONITOR_COMMAND_END_TIMER")
#pragma pop_macro("HK_MONITOR_TYPE_INT")
#pragma pop_macro("HK_MONITOR_TYPE_TIMER")
#pragma pop_macro("HK_TIMER_BEGIN")
#pragma pop_macro("HK_TIMER_END")
#pragma pop_macro("HK_TIMER_INTERN")

// @f4 0x141a92d70
namespace f4m_141a92d70 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void FUN_1417c5950(uint64_t, uint8_t);
extern void FUN_1417c59e0(uint64_t, uint32_t);
extern void FUN_1417c5a10(uint64_t, uint64_t);
extern void FUN_1417c5a70(uint64_t, uint64_t);
extern uint64_t FUN_1417c5ee0(uint64_t, uint64_t);

uint32_t * FUN_141a92d70(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint32_t argument4)
{
  bool value1;
  char *value2;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    FUN_1417c5a10((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(0xd));
    FUN_1417c5950((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(4));
    FUN_1417c5a70((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3));
    FUN_1417c59e0((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument4));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value2 = (char *)FUN_1417c5ee0((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*value2 != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}
}   // namespace f4m_141a92d70

// @f4 0x141a92e30
namespace f4m_141a92e30 {
extern "C" {
void __declspec(dllimport) EnterCriticalSection(void* lock);
void __declspec(dllimport) LeaveCriticalSection(void* lock);
}

class hkVector4f;

class hkOArchive {
public:
    int writeRaw(const void* data, int length);
    hkBool isOk() const;
};

class hkDisplaySerializeOStream : public hkOArchive {
public:
    void writeQuadVector4(const hkVector4f& v);
};

extern "C" {
void FUN_1417c5950(hkOArchive* stream, unsigned char value);
void FUN_1417c59b0(hkOArchive* stream, unsigned short value);
void FUN_1417c5a10(hkOArchive* stream, unsigned int value);
void FUN_1417c5aa0(hkOArchive* stream, float value);
}

class hkCriticalSection;

class hkStreamHolder {
public:
    virtual void streamSlot() = 0;
    hkDisplaySerializeOStream* m_stream;
    char m_padding[16];
};

class hkDebugDisplayHandler {
public:
    virtual ~hkDebugDisplayHandler();
    virtual hkResult updateCamera(const hkVector4f& from, const hkVector4f& to, const hkVector4f& up,
                                  float nearPlane, float farPlane, float fov, const char* name) = 0;
    hkCriticalSection* m_outstreamLock;
};

class hkServerDebugDisplayHandler : public hkStreamHolder, public hkDebugDisplayHandler {
public:
    // src: PC_PDB_2019 0x141a92e30
    virtual hkResult updateCamera(const hkVector4f& from, const hkVector4f& to, const hkVector4f& up,
                                  float nearPlane, float farPlane, float fov, const char* name);
};

hkResult hkServerDebugDisplayHandler::updateCamera(const hkVector4f& from, const hkVector4f& to, const hkVector4f& up,
                                                   float nearPlane, float farPlane, float fov, const char* name)
{
    EnterCriticalSection(m_outstreamLock);
    bool ok;
    if (m_stream)
    {
        int length = hkString::strLen(name);
        FUN_1417c5a10(m_stream, length + 0x33);
        FUN_1417c5950(m_stream, 13);
        m_stream->writeQuadVector4(from);
        m_stream->writeQuadVector4(to);
        m_stream->writeQuadVector4(up);
        FUN_1417c5aa0(m_stream, nearPlane);
        FUN_1417c5aa0(m_stream, farPlane);
        FUN_1417c5aa0(m_stream, fov);
        FUN_1417c59b0(m_stream, static_cast<unsigned short>(length));
        m_stream->writeRaw(name, length);
    }
    if (m_stream && static_cast<bool>(m_stream->isOk()))
        ok = true;
    else
        ok = false;
    LeaveCriticalSection(m_outstreamLock);
    return ok ? HK_SUCCESS : HK_FAILURE;
}
}   // namespace f4m_141a92e30

// @f4 0x141a92f50
namespace f4m_141a92f50 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void FUN_1417c5950(uint64_t, uint8_t);
extern void FUN_1417c59e0(uint64_t, uint32_t);
extern void FUN_1417c5a10(uint64_t, uint64_t);
extern void FUN_1417c5a70(uint64_t, uint64_t);
extern uint64_t FUN_1417c5ee0(uint64_t, uint64_t);
extern void FUN_141a90e50(uint64_t, uint64_t);

uint32_t * FUN_141a92f50(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint32_t argument4, int argument5,uint32_t argument6)
{
  bool value1;
  char *value2;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    FUN_1417c5a10((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(0x1d));
    FUN_1417c5950((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(7));
    FUN_141a90e50((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3));
    FUN_1417c5a10((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument4));
    FUN_1417c5a70((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)((int64_t)argument5));
    FUN_1417c59e0((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument6));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value2 = (char *)FUN_1417c5ee0((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*value2 != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}
}   // namespace f4m_141a92f50
