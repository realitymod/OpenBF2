// HUD node repeating its child's drawing area as evenly spaced tiles. [INFERRED] Header placement;
// class identity is the descriptor literal "dice::meme::Bf2TileNode".
#ifndef MENU_BF2TILENODE_H
#define MENU_BF2TILENODE_H
#include "../External/BFMeme/Node.h"
#if !DEDICATED
namespace dice { namespace meme {
class Bf2TileNode : public Node {
public:
    // Defaults [INFERRED] from factory 7CBB80, which supplies a null name and zero count.
    explicit Bf2TileNode(const char* name = nullptr, int tileCount = 0);
    ~Bf2TileNode() override;                             // 7CBA20, frees the name
    TypeDescriptor* getType() override;
    unsigned int getObjectSize() override;               // 8342C0, shared return 0x18
    const char* getName() override;                      // 68E7B0, shared +08 read
    bool setName(const char*) override;                  // 8375C0, shared +08 clone
    bool slot_0x24() override;                           // 5A5E20, true
    void paintSelf(System*, const NodeState*, const Rect*, const Rect*, RenderContext*) override;
    static TypeDescriptor* getClassType();               // 7CBBD0, metadata 937D30

    // [CHOSEN, not recovered] Native property for builder-created tile nodes.
    // [RETIRE-WHEN: bf2-picture-native-accessors] Replace after the corresponding Node virtual slots are typed and validated.
    bool setOptionsForHud(int tileCount, int tileLength, int horizontal); // 7CB990, +C8

protected:
    char* m_name;                       // +08, owned clone
    // Field names [INFERRED] from paintSelf 7CBA60.
    int m_tileCount;                    // +0C, constructor argument; zero skips painting
    // +10/+14 are never written by the constructor; only +C8 sets them.
    int m_tileLength;                   // +10, fild'd as the tile extent along the stacking axis
    int m_horizontal;                   // +14, zero stacks downwards, nonzero stacks rightwards
};
static_assert(sizeof(Bf2TileNode) == 24, "native Bf2TileNode storage");
} }
#endif
#endif
