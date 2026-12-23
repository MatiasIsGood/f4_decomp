#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141aa5e10
// hkArray<`anonymous namespace'::hkMonitorStreamAnalyzer_TimerCollector,hkContainerTempAllocator>::hkArray(int)
extern hkContainerTempAllocator::Allocator DAT_14382a4c8; // hkContainerTempAllocator::s_alloc

// hkContainerTempAllocator with its allocator reached through the placeholder (s_alloc is not in the symbol map)
struct TempAllocator_141aa5e10
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4c8; }
};

struct hkMonitorStreamAnalyzer_TimerCollector_141aa5e10
{
    char data[0x60];
    hkArray<int, hkContainerHeapAllocator> m_children; // +0x60
    char data70[0x40];
};

template hkArray<hkMonitorStreamAnalyzer_TimerCollector_141aa5e10, TempAllocator_141aa5e10>::hkArray(int);
