// File: AudioManager.hpp | Module: Feature #10 - Audio & Visuals (Proposal)
// Author: Arjun (Student ID: 11799 | GitHub: Arjun-Meghwar)

#ifndef AUDIOMANAGER_HPP
#define AUDIOMANAGER_HPP

#include <SFML/Audio.hpp>
#include <string>

class AudioManager
{
private:
    sf::Music backgroundMusic;
    sf::SoundBuffer shootBuffer;
    sf::Sound shootSound;

    bool musicLoaded;
    bool shootSoundLoaded;
    bool muted;

public:
    AudioManager();

    bool playMusic(const std::string& fileName);
    bool loadShootSound(const std::string& fileName);

    bool loadDefaultMusic();
    bool loadDefaultShootSound();

    void playShoot();
    void ensureMusicPlaying();
    void pauseMusic();
    void resumeMusic();
    void stopMusic();

    void toggleMute();
    bool isMuted() const;
};

#endif
