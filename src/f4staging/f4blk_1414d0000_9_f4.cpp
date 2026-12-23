// src/f4staging/f4blk_1414d0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1414d93f0
namespace f4m_1414d93f0 {
extern int FUN_1416de030(int id, const char* description, const char* file, int line);
extern void FUN_1416de070(void* stream, void* buf, int bufSize);
extern void FUN_1416de130(void* stream);
extern void* FUN_14174d030(void* stream, const char* text);

struct hkErrStream {
    uint8_t data[0x20];
    hkErrStream(void* buf, int bufSize) {
        FUN_1416de070(this, buf, bufSize);
    }
    ~hkErrStream() {
        FUN_1416de130(this);
    }
    hkErrStream& operator<<(const char* text) {
        FUN_14174d030(this, text);
        return *this;
    }
};

struct hknpShape {
    struct GetShapeKeysConfig {};
    // src: PC_PDB_2019 0x1414d93f0
    virtual int getShapeKeys(
        unsigned int* shapeKeysOut,
        int capacity,
        unsigned int previousKey,
        const GetShapeKeysConfig& config) const;
};

int hknpShape::getShapeKeys(
    unsigned int* shapeKeysOut,
    int capacity,
    unsigned int previousKey,
    const GetShapeKeysConfig& config) const {
    (void)shapeKeysOut;
    (void)previousKey;
    (void)config;
    char buf[512];
    hkErrStream stream(buf, sizeof(buf));
    stream << "Not implemented";
    if (FUN_1416de030(static_cast<int>(0xafb26dedu), buf, "Collide\\Shape\\hknpShape.cpp", 0x7a)) {
        __debugbreak();
    }
    return capacity;
}
}   // namespace f4m_1414d93f0

// @f4 0x1414d9460
namespace f4m_1414d9460 {
// src: PC_PDB_2019 0x1414d9460

struct hknpShapeCollector;

class hkOstream
{
public:
	virtual ~hkOstream();
	hkOstream& operator<<(const char* str);
};

class hkErrStream : public hkOstream
{
public:
	hkErrStream(void* buf, int bufSize);
	virtual ~hkErrStream();

	void* m_buf;
	int m_bufSize;
	int m_pad;
	void* m_reserved;
};

struct hkError
{
	static int messageError(int msgId, const char* description, const char* file, int line);
};

class hknpShape
{
public:
	virtual int getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const;
};

int hknpShape::getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const
{
	char assertBuf[512];
	hkErrStream ostr(assertBuf, 512);
	ostr << "Not implemented";
	if (hkError::messageError(0x1d729a31, assertBuf, "Collide\\Shape\\hknpShape.cpp", 128))
	{
		__debugbreak();
	}
	return 0;
}
}   // namespace f4m_1414d9460
