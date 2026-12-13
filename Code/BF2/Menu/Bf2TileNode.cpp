// HUD tile node. [INFERRED] Source placement.
#include "Bf2TileNode.h"
#if !DEDICATED
#include "../External/BFMeme/Effect.h"
#include "../External/BFMeme/Quad.h"
#include "../External/BFMeme/Style.h"
#include "../External/BFMeme/TypeDescriptor.h"
#include <cstring>
#include <new>
namespace dice { namespace meme {
namespace {
// [INFERRED] descriptor class name. Counter A22B80 has only the add/sub/get
// references below; construction and destruction do not adjust it.
int bf2TileNodeInstances;
class Bf2TileNodeTypeDescriptor final : public TypeDescriptor
{
public:
    Bf2TileNodeTypeDescriptor() : TypeDescriptor("dice::meme::Bf2TileNode") {}
    TypeDescriptor* getBaseType() override { return Node::getClassType(); } // 8375E0 -> 82C190
    RuntimeObject* create() override // 7CBB80: operator new(0x18), null name and zero count
    {
        // [CHOSEN, not recovered] [RETIRE-WHEN: node-native-prefix-publication]
        // Allocation and construction are real; publication retains the Node prefix boundary.
        void* allocation = ::operator new(sizeof(Bf2TileNode));
        return allocation ? new(allocation) Bf2TileNode(nullptr, 0) : nullptr;
    }
    void addInstance() override { ++bf2TileNodeInstances; }             // 7CB9B0
    void removeInstance() override { --bf2TileNodeInstances; }          // 7CB9C0, no zero guard
    int getInstanceCount() override { return bf2TileNodeInstances; }    // 7CB9D0
    unsigned int getInstanceSize() override { return sizeof(Bf2TileNode); } // 8342C0
};

char* cloneTileNodeName(const char* name) // 737DC0
{
    if (!name) return nullptr;
    const unsigned int bytes = static_cast<unsigned int>(std::strlen(name)) + 1;
    char* copy = static_cast<char*>(::operator new(bytes));
    std::memcpy(copy, name, bytes); // no allocation-null guard in the original
    return copy;
}
// 737EE0 takes the address of the pointer: it frees the clone and nulls it.
void freeTileNodeName(char*& name)
{
    ::operator delete(name);
    name = nullptr;
}
}

// PE7CB9E0. The name is zeroed and the count stored before the shipped
// clear-then-clone; +10/+14 are left unwritten.
Bf2TileNode::Bf2TileNode(const char* name, int tileCount)
    : m_name(nullptr), m_tileCount(tileCount)
{
    freeTileNodeName(m_name);
    m_name = cloneTileNodeName(name);
}
Bf2TileNode::~Bf2TileNode() { freeTileNodeName(m_name); } // 7CBA20, then Node's destructor
unsigned int Bf2TileNode::getObjectSize() { return sizeof(Bf2TileNode); }
const char* Bf2TileNode::getName() { return m_name; }
bool Bf2TileNode::setName(const char* name)
{
    freeTileNodeName(m_name);
    m_name = cloneTileNodeName(name); // retail free-before-copy aliasing defect retained
    return true;
}
bool Bf2TileNode::slot_0x24() { return true; }

// PE7CB990. Stores +0C, +14, then +10, and always answers true; nothing is validated.
bool Bf2TileNode::setOptionsForHud(int tileCount, int tileLength, int horizontal)
{
    m_tileCount = tileCount;
    m_horizontal = horizontal;
    m_tileLength = tileLength;
    return true;
}

// PE7CBA60..7CBB6E. Draws m_tileCount untextured quads stacked along one axis of
// bounds. The integer step is bounds' extent along that axis divided by the
// count and truncated; each tile is m_tileLength long on that axis and spans
// bounds on the other. The clip argument is ignored and each quad is unclipped.
void Bf2TileNode::paintSelf(System* system, const NodeState*, const Rect* bounds,
                            const Rect*, RenderContext* context)
{
    const int count = m_tileCount;
    if (count == 0) return;
    float tileWidth = bounds->width;
    float tileHeight = bounds->height;
    float directionX, directionY;
    int step;
    if (m_horizontal == 0) {
        step = static_cast<int>(bounds->height / static_cast<float>(count)); // truncating fistp
        directionX = 0.0f;
        directionY = 1.0f;
        tileHeight = static_cast<float>(m_tileLength);
    } else {
        step = static_cast<int>(bounds->width / static_cast<float>(count));
        directionX = 1.0f;
        directionY = 0.0f;
        tileWidth = static_cast<float>(m_tileLength);
    }
    if (count <= 0) return;
    int offset = 0;
    for (int i = 0; i < m_tileCount; ++i) { // the bound is re-read each iteration
        const float position = static_cast<float>(offset);
        const Rect tile = {directionX * position + bounds->x, position * directionY + bounds->y,
                           tileWidth, tileHeight, bounds->z};
        Quad quad(&tile, nullptr);                        // 7732D0
        drawContextTexture(context, system, 0, &quad);    // 82D790, texture 0, result discarded
        offset += step;
    }
}

TypeDescriptor* Bf2TileNode::getClassType()
{
    static Bf2TileNodeTypeDescriptor type;
    return &type;
}
TypeDescriptor* Bf2TileNode::getType() { return getClassType(); }
namespace {
// CRT 86BC00 eagerly constructs the same descriptor A22B84 and stores its
// pointer at A22B98. Native C++ provides the guard/teardown spelling.
TypeDescriptor* const registeredBf2TileNodeType = Bf2TileNode::getClassType();
}
static_assert(sizeof(Bf2TileNodeTypeDescriptor) == 16, "client BF2 tile metadata");
} }
#endif
