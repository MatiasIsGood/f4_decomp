// src/f4staging/f4blk_141730000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14173ffc0
namespace f4m_14173ffc0 {
// src: PC_PDB_2019 0x14173ffc0
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" unsigned long DAT_145b02960;

extern "C" void FUN_1414aea50(void* pool, void* p);

struct ThreadMem {
    unsigned char m_f00[0x50];
    void* m_pool;
};

struct Job {
    unsigned char m_f00[0x20];
    void* m_f20;
    void* m_f28;
    unsigned char m_f30[8];
    void* m_f38;
    unsigned char m_f40[8];
    void* m_f48;
    unsigned char m_f50[8];
    void* m_f58;
};

class hkbBehaviorGraph {
public:
    unsigned char m_f00[0x138];
    void* m_f138;
    int m_f140;
    unsigned char m_f144[0xc];
    int m_f150;
    unsigned char m_f154[4];
    Job** m_jobs_data;
    int m_jobs_size;
    int m_jobs_cap;
    void** m_other_data;
    int m_other_size;
    int m_other_cap;

    void clearAllJobs();
};

void hkbBehaviorGraph::clearAllJobs() {
    ThreadMem* tm = (ThreadMem*)TlsGetValue(DAT_145b02960);
    for (int i = 0; i < m_other_size; ++i) {
        FUN_1414aea50(tm->m_pool, m_other_data[i]);
    }
    m_other_size = 0;
    FUN_1414aea50(tm->m_pool, m_f138);
    m_f138 = 0;
    m_f150 = 0;
    m_f140 = 0;
    for (int i = 0; i < m_jobs_size; ++i) {
        FUN_1414aea50(tm->m_pool, m_jobs_data[i]->m_f20);
        FUN_1414aea50(tm->m_pool, m_jobs_data[i]->m_f38);
        FUN_1414aea50(tm->m_pool, m_jobs_data[i]->m_f48);
        FUN_1414aea50(tm->m_pool, m_jobs_data[i]->m_f28);
        FUN_1414aea50(tm->m_pool, m_jobs_data[i]->m_f58);
        FUN_1414aea50(tm->m_pool, m_jobs_data[i]);
        m_jobs_data[i] = 0;
    }
    m_jobs_size = 0;
}
}   // namespace f4m_14173ffc0
