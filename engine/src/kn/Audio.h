#pragma once

#include <AUI/Audio/IAudioPlayer.h>
#include <AUI/Audio/ISoundInputStream.h>
#include <AUI/Common/AObject.h>
#include <AUI/Common/ATimer.h>

#include <AUI/Common/AString.h>
#include <AUI/Common/AOptional.h>

#include "Score.h"
#include <atomic>
#include <chrono>
#include <cstddef>
#include <span>
#include <variant>
#include <vector>

namespace kn {

/// How long an Ogg Vorbis file plays: the sample of its last page over the rate of its header. Not Vorbis, cut short or
/// without pages: nothing.
[[nodiscard]] AOptional<std::chrono::milliseconds> oggLength(std::span<const std::byte> file);

/// How long data/music/<id>.ogg plays (kn::credits times its roll by it); nothing if there is no such music.
[[nodiscard]] AOptional<std::chrono::milliseconds> musicLength(AStringView id);

/// The fade of one music track in a tick: where it is and where it goes (1 = on, 0 = off).
struct TrackLevel {
    AString id;
    float volume = 0;
    float target = 0;
};

/// One fade tick of the music: every track moves `step` toward its target. No cross-fade (author, 2026-11-23): a track
/// fading in waits at its volume while another one, not of its sync group (Audio::sameGroup), is still heard, so the
/// old music is gone before the new one starts. Members of one group (the same melody in other arrangements) do cross.
[[nodiscard]] std::vector<float> musicFadeStep(std::span<const TrackLevel> tracks, float step);

/// The two ears of a sound heard from `pan` (−1 left … 1 right): the near ear louder, the far one quieter but never
/// silent (a real head hears both), 1 and 1 in the middle, the power of the two always the same.
struct Ears {
    float left = 1;
    float right = 1;
};
[[nodiscard]] Ears ears(float pan) noexcept;

/// Where a one-shot sound comes from: −1 left … 1 right, and how loud (a multiplier of its amplitude, 0..1).
struct Placed {
    float pan = 0;
    float gain = 1;
};

/// How the game menu sounds over the story (Audio::pause).
/// The music stops where it is (faded out, then paused) and `id`, a quiet loop with no lead, plays in its place.
struct PauseBed {
    AString id;
};
/// The music plays on, only quieter (the race: its theme goes on under the menu).
struct PauseDuck {
    float level = 0.35f;
};
using MenuSound = std::variant<PauseBed, PauseDuck>;

/// Background music (one track at a time: fade out, then fade in, see musicFadeStep) + one-shot sounds. Missing files are silently ignored (art/music may lag behind
/// the script). Fading uses a coarse timer that touches only volumes, it never causes redraws.
///
/// Tracks of one sync group (SYNC_GROUPS in Audio.cpp, e.g. `tender` and `tender_fire`: the same music with and without
/// the fire) start together and keep playing silently while another member of the group is on: switching inside the
/// group crossfades without restarting the melody.
///
/// A track that faded out is paused, not stopped, for a while: `daily` → `tender` → `daily` continues `daily` from
/// where it was, instead of starting it over (that sounded like the music restarts all the time). Within a chapter only:
/// a new chapter forgets them (forgetParked), its tracks start from the beginning.
class Audio : public AObject {
public:
    using Clock = std::chrono::steady_clock;
    /// What the backend holds between the stream's read and the speaker, about: a cue's time is its frame plus this.
    static constexpr auto HEARD_AFTER = std::chrono::milliseconds(60);

    Audio();
    void music(const AString& id, AVector<StemLevel> layers = {});   // "stop" or "" = silence
    /// `id` from its very beginning at full volume at once, the music before it off at once (no fades): a track that
    /// opens on a beat the screen shows (the clicker's intro card, ClickerArgs::music). Played once, not looped.
    void musicCut(const AString& id) { cue(id); }
    /// Scored music (kn::ScoreStream, docs/AUDIO.md «Слои»): `id` comes in on `how.on` of the grid of the scored music
    /// playing now, the piece before it cut there (or ended by its end hit); after music that is not scored it starts
    /// at once and that music is off at once. Empty `id`: silence from there. Returns when the switch will be heard,
    /// for the screen to land on it.
    Clock::time_point cue(const AString& id, MusicCue how = {});
    /// A point of the grid of the scored music: its frame in the stream and when it is heard.
    struct Beat {
        uint64_t frame = 0;
        Clock::time_point heard;
    };
    /// The first grid point `on` of the scored music at least `lead` from now (a fall that must land on it); now without
    /// scored music.
    [[nodiscard]] Beat nextBeat(Quantize on, Clock::duration lead = {});
    /// A stem of the scored piece on (or coming in) goes to `level` (0..1) over `fade`, on `at` or at once.
    void layer(const AString& stem, float level, std::chrono::milliseconds fade = std::chrono::milliseconds(600),
               AOptional<Beat> at = std::nullopt);
    /// The faded-out tracks are forgotten: going back to one starts it over (a new chapter). The playing ones play on.
    void forgetParked();
    void sound(const AString& id);
    /// The sound heard from a place: panned between the ears and quieter with the distance (a crash on the left).
    void sound(const AString& id, Placed where);
    /// `intro` once, then `loop` forever, until the next soundLoop (empty ids = stop).
    void soundLoop(const AString& intro, const AString& loop);
    /// A sound the game makes itself as it goes (the engine of the race, kn::ui::RaceView): played at the volume of the
    /// sounds until the next call; null stops it.
    void stream(_<ISoundInputStream> source);
    /// The game menu opened: the music goes quiet as `how` says, until resume() (or the next music(), cue() or hush():
    /// the menu left for the main menu or a save). No fade crosses: the bed waits for the music to be gone, and back.
    void pause(MenuSound how);
    /// The game menu closed: the bed fades out and the music goes on from where it stopped. Nothing if not paused.
    void resume();
    [[nodiscard]] bool paused() const noexcept { return mPaused; }
    void setMuted(bool muted);
    /// No player is ever opened: music, sounds and loops are only remembered (`--dump`, tests).
    void disable() noexcept { mDisabled = true; }
    void setVolumes(float music, float sound);   // 0..1
    /// The sound of a lagging game: while on, every stream (music, sounds, loops) gives the last STUTTER_WINDOW of what it
    /// played, over and over, and stands still; off, it goes on from where it stopped. The VN lag (kn::lag()).
    void stutter(bool on) noexcept { mStutter->store(on); }

    [[nodiscard]] const AString& currentMusic() const noexcept { return mMusicId; }

    /// The volume of everything (music, sounds, loops, the stream) goes to `level` (0..1) over `length`: the sound side of
    /// a fade through black (GameWindow::throughBlack).
    void veil(float level, std::chrono::milliseconds length);
    /// At the black of a fade: the music heard so far is off at once (parked) and the one-shot sounds stop, so that what
    /// comes up with the veil is only the new scene, never a cross-fade with the old one.
    void hush();

    /// Both ids are one sync group (or the same track): switching between them does not restart the melody.
    static bool sameGroup(const AString& a, const AString& b);

private:
    struct Track {
        AString id;
        _<IAudioPlayer> player;
        float volume = 0;
        float target = 0;
        std::chrono::steady_clock::time_point parkedAt {};
        bool held = false;   // the music under the game menu: faded out and paused, never parked, back on resume()
        _<ScoreStream> score;   // a layered loop with ordinary fades
    };
    std::vector<Track> mTracks;
    std::vector<Track> mParked;   // faded out, paused; resumed if the story comes back to them
    std::vector<_<IAudioPlayer>> mSounds;
    _<IAudioPlayer> mLoopIntro;   // plays first; mLoop starts when it ends
    _<IAudioPlayer> mLoop;
    bool mLoopStarted = false;
    _<IAudioPlayer> mStream;
    AString mMusicId;
    _<ATimer> mFadeTimer;
    _<ScoreStream> mScore;          // the stream of the scored music; its player is a track of mTracks while on
    _<IAudioPlayer> mScorePlayer;
    bool mMuted = false;
    bool mDisabled = false;
    _<std::atomic_bool> mStutter = _new<std::atomic_bool>(false);   // read by the streams on the audio thread
    float mMusicVolume = 1;
    float mSoundVolume = 1;
    float mVeil = 1;         // a multiplier of every volume (veil)
    float mVeilTarget = 1;
    float mVeilStep = 1;     // per tick
    bool mPaused = false;    // the game menu is open (pause)
    AString mBed;            // the menu's loop playing in place of the held music
    float mDuck = 1;         // a multiplier of the music under the menu over the race (PauseDuck)
    float mDuckTarget = 1;

    void tick();
    [[nodiscard]] bool scoreOn() const;
    /// The track `id` (with its sync group) among the playing ones: resumed if parked, opened from silence if not.
    void bring(const AString& id);
    /// `loop`: the stream starts the file over itself (a player made from a stream can't rewind). `where`: made stereo,
    /// heard from there.
    _<IAudioPlayer> open(const char* dir, const AString& id, bool loop = false, AOptional<Placed> where = std::nullopt);
    /// A one-shot sound, from `where` or as the file is.
    void play(const AString& id, AOptional<Placed> where);
};

}   // namespace kn
