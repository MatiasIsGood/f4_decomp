// src/f4staging/f4blk_141e20000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <Windows.h>
#include <intrin.h>

// @f4 0x141e27370
namespace f4m_141e27370 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142e9bc70[];
extern const char DAT_142c630d0[];

class hkMonitorStream {
public:
    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18)); }

    void addTimerCommand(const char* name)
    {
        TimerCommand* command = m_end;
        if (command < m_capacityEnd) {
            command->name = name;
            command->time = static_cast<unsigned int>(__rdtsc());
            m_end = command + 1;
        }
    }

private:
    struct TimerCommand {
        const char* name;
        unsigned int time;
        unsigned int time1;
    };
    TimerCommand* m_start;
    TimerCommand* m_end;
    TimerCommand* m_capacity;
    TimerCommand* m_capacityEnd;
};

class CopyVerticesTimer {
public:
    CopyVerticesTimer() : stream(hkMonitorStream::getInstance()) { stream.addTimerCommand(DAT_142e9bc70); }
    ~CopyVerticesTimer() { stream.addTimerCommand(DAT_142c630d0); }
private:
    hkMonitorStream& stream;
};

class hclBuffer {
public:
    struct VertexChannel {
        void* data;
        char beforeFlags[8];
        unsigned char flags;
        char afterFlags[23];
        bool isSimd() const { return (flags & 1) != 0; }
    };
    char beforeChannels[0x10];
    VertexChannel positions;
    VertexChannel normals;
};

class hclCopyVerticesOperator {
public:
    hkResult executeCpu(const hclBuffer& input, const hclBuffer& output) const;

protected:
    hkResult _execute_simd_PN(const hclBuffer&, const hclBuffer&) const;
    hkResult _execute_float_PN(const hclBuffer&, const hclBuffer&) const;
    hkResult _execute_simd_P(const hclBuffer&, const hclBuffer&) const;
    hkResult _execute_float_P(const hclBuffer&, const hclBuffer&) const;

private:
    char beforeCopyNormals[0x34];
    bool m_copyNormals;
};

// src: PC_PDB_2019 0x141e27370
hkResult hclCopyVerticesOperator::executeCpu(const hclBuffer& input, const hclBuffer& output) const
{
    CopyVerticesTimer timer;
    if (m_copyNormals && input.normals.data && output.normals.data) {
        if (input.positions.isSimd() && input.normals.isSimd() && output.positions.isSimd() && output.normals.isSimd())
            return _execute_simd_PN(input, output);
        return _execute_float_PN(input, output);
    }
    if (input.positions.isSimd() && output.positions.isSimd())
        return _execute_simd_P(input, output);
    return _execute_float_P(input, output);
}
}   // namespace f4m_141e27370
