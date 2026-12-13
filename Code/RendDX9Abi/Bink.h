// [CHOSEN, not recovered] Bink 1.x declarations used by Video, retaining the imported
// entry-point signatures and static DLL linkage. Handle frame counters and summary
// dimensions must keep the offsets read by Video.
#pragma once

namespace renddx9abi {

// The Bink handle. Only the frame counters are read by the recovered code; the rest of the struct is
// opaque, so it is padded out and never dereferenced beyond these fields.
struct BINK
{
    unsigned int Width;        // +0x00
    unsigned int Height;       // +0x04
    unsigned int Frames;       // +0x08  total frame count
    unsigned int FrameNum;     // +0x0C  current frame (1-based); FrameNum >= Frames -> finished
    // The real struct continues; nothing past here is touched by the wrapper.
};
typedef BINK* HBINK;

// BinkGetSummary's output. The wrapper reads only Width and Height, but the shipped binkw32.dll
// clears and fills all 31 dwords (rep stos 0x1F, last store at +0x78), so the full size is required.
struct BINKSUMMARY
{
    unsigned int Width;        // +0x00
    unsigned int Height;       // +0x04
    unsigned int TotalTime;
    unsigned int FileFrameRate;
    unsigned int FileFrameRateDiv;
    unsigned int FrameRate;
    unsigned int FrameRateDiv;
    unsigned int TotalOpenTime;
    unsigned int TotalFrames;
    unsigned int TotalPlayedFrames;
    unsigned int SkippedFrames;
    unsigned int SkippedBlits;
    unsigned int SoundSkips;
    unsigned int TotalBlitTime;
    unsigned int TotalReadTime;
    unsigned int TotalVideoDecompTime;
    unsigned int TotalAudioDecompTime;
    unsigned int TotalIdleReadTime;
    unsigned int TotalBackReadTime;
    unsigned int TotalReadSpeed;
    unsigned int SlowestFrameTime;
    unsigned int Slowest2FrameTime;
    unsigned int SlowestFrameNum;
    unsigned int Slowest2FrameNum;
    unsigned int AverageDataRate;
    unsigned int AverageFrameSize;
    unsigned int HighestMemAmount;
    unsigned int TotalIOMemory;
    unsigned int HighestIOUsed;
    unsigned int Highest1SecRate;
    unsigned int Highest1SecFrame;
};
static_assert(sizeof(BINKSUMMARY) == 124, "binkw32.dll BinkGetSummary writes 31 dwords");

// The BinkCopyToBuffer surface-format flag the wrapper uses to write 32-bit bgra into a locked D3D
// texture (D3DFMT_X8R8G8B8). BINKSURFACE32 in the SDK.
const unsigned int BINK_SURFACE_32BGRA = 3u;
const unsigned int BINK_COPYALL        = 0x80000000u;

extern "C" {

// binkw32.dll - the ten imports the shipped image carries (see binkw32.def). __stdcall.
HBINK        __stdcall BinkOpen(const char* name, unsigned int flags);
void         __stdcall BinkClose(HBINK bnk);
int          __stdcall BinkWait(HBINK bnk);                     // nonzero => not time for next frame yet
int          __stdcall BinkDoFrame(HBINK bnk);                  // decode the current frame
void         __stdcall BinkNextFrame(HBINK bnk);                // advance to the next frame
void         __stdcall BinkCopyToBuffer(HBINK bnk, void* dest, int destpitch,
                                        unsigned int destheight, unsigned int destx,
                                        unsigned int desty, unsigned int flags);
void         __stdcall BinkGetSummary(HBINK bnk, BINKSUMMARY* sum);
void         __stdcall BinkPause(HBINK bnk, int pause);
int          __stdcall BinkSetSoundSystem(void* open, unsigned int param);
void*        __stdcall BinkOpenDirectSound(unsigned int param);

} // extern "C"

} // namespace renddx9abi
