#include "f4_common.h"
#include <new>
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned alignment, bool aligned);
    void Deallocate(void* pointer, bool aligned);
};
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, uint32_t*);
inline MemoryManager& GetHeap() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}
inline void* operator new(size_t bytes) { return GetHeap().Allocate(bytes, 0, false); }
inline void operator delete(void* pointer) { GetHeap().Deallocate(pointer, false); }
#include <vector>
// src: PC_PDB_2019 0x142933380
struct ByteVector : std::vector<unsigned char> {
    void FUN_142933380(size_type count);
};
void ByteVector::FUN_142933380(size_type count) {
    pointer buffer = _Getal().allocate(count);
    _Umove(_Myfirst, _Mylast, buffer);
    size_type oldSize = size();
    if (_Myfirst) {
        _Destroy(_Myfirst, _Mylast);
        _Getal().deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Orphan_all();
    _Myend = buffer + count;
    _Mylast = buffer + oldSize;
    _Myfirst = buffer;
}
