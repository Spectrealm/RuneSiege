#pragma once

#include <SFML/Audio.hpp>
#include <array>
#include <cstddef>
#include <filesystem>

enum class SoundEffect { Button, Choose, Place, Destroy, Victory, Debuff, Count };
enum class MusicTrack { None, Menu, Battle };

// The buffers keep the wave data alive while their sounds can play.
class GameAudio
{
public:
    void Load(const std::filesystem::path& folder);
    void Play(SoundEffect effect);
    void SetMusic(MusicTrack next);

private:
    static constexpr std::size_t effect_count = static_cast<std::size_t>(SoundEffect::Count);
    std::array<sf::SoundBuffer, effect_count> buffers;
    std::array<sf::Sound, effect_count> sounds;
    // Long tracks stream from disk. Short effects stay in buffers for immediate playback.
    sf::Music music;
    std::filesystem::path soundFolder;
    MusicTrack track = MusicTrack::None;
};
