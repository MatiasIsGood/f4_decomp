#include "f4_common.h"

struct NodeName;
void FUN_14085d480(NodeName* name);
struct NodeName {
    __forceinline NodeName() { FUN_14085d480(this); }
    uint8_t unk00;
};

struct ByteBuffer;

struct NodePair {
    __forceinline NodePair() : first(0), second(0) {}
    uint64_t first;
    uint64_t second;
};

struct BufferHandle {
    ByteBuffer* buffer;
    uint32_t offset;
};

struct TreeNode {
    __forceinline TreeNode(uint8_t kind) {
        this->kind = kind;
        valid = true;
    }

    uint8_t unk00;
    NodeName name;
    uint8_t unk02[0x1e];
    NodePair pair;
    uint8_t unk30;
    uint8_t kind;
    bool valid;
    uint8_t unk33;
    uint32_t unk34;
    uint64_t unk38;
};

inline void* operator new(size_t, void* where) { return where; }

struct ByteBuffer {
    void FUN_14086c050(uint32_t size);
    BufferHandle FUN_140855730(const uint8_t& kind);

    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

// Appends a node and returns its handle.
BufferHandle ByteBuffer::FUN_140855730(const uint8_t& kind) {
    uint32_t newSize = size + sizeof(TreeNode);
    FUN_14086c050(newSize);
    BufferHandle handle;
    handle.buffer = this;
    uint32_t offset = size;
    handle.offset = offset;
    size = newSize;
    void* where = data + offset;
    if (where) {
        new (where) TreeNode(kind);
    }
    return handle;
}
