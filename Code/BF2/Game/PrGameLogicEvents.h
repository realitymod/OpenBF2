// [CHOSEN, not recovered] Project Reality's ECGameLogic event ids. Retail uses 0-23; these follow
// them and are understood only by OpenBF2's server and client.
#ifndef GAME_PRGAMELOGICEVENTS_H
#define GAME_PRGAMELOGICEVENTS_H

namespace dice { namespace hfe {

enum PrGameLogicEvent
{
    // Server to a dead player's client: int spawn block reason, 0 when cleared.
    GLPrSpawnBlock = 24
};

} }

#endif
