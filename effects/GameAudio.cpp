#include "GameAudio.hpp"

void GameAudio::Load(const std::filesystem::path& folder)
{
    SetMusic(MusicTrack::None);
    soundFolder = folder;
    // These are in the same order as SoundEffect.
    const char* files[effect_count] = {
        "Buttonpress.wav", "Cardselect.wav", "Placement.wav", "Carddestroy.wav", "Victory.wav", "Debuff.wav"
    };
    for (std::size_t i = 0; i < effect_count; ++i)
    {
        // Stop using the old sound data before loading over it.
        sounds[i].resetBuffer();
        if (buffers[i].loadFromFile((folder / files[i]).string()))
            sounds[i].setBuffer(buffers[i]);
    }
}

void GameAudio::Play(SoundEffect effect)
{
    sf::Sound& sound = sounds[static_cast<std::size_t>(effect)];
    if (sound.getBuffer())
        sound.play();
}

void GameAudio::SetMusic(MusicTrack next)
{
    if (next == track)
        return;
    music.stop();
    track = next;
    if (track == MusicTrack::None || soundFolder.empty())
        return;

    const char* filename = track == MusicTrack::Menu ? "Menu.wav" : "Battle.wav";
    if (music.openFromFile((soundFolder / filename).string()))
    {
        music.setLoop(true);
        music.setVolume(28);
        music.play();
    }
}
