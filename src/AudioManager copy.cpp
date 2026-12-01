// File: AudioManager.cpp | Module: Feature #10 - Audio & Visuals Implementation 
// Author: Arjun (Student ID: 11799 | GitHub: Arjun-Meghwar)

#include "../include/AudioManager.hpp"
#include <filesystem>
#include <iostream>

AudioManager::AudioManager()
    : shootSound(shootBuffer),
      musicLoaded(false),
      shootSoundLoaded(false),
      muted(false)
{
}

bool AudioManager::playMusic(const std::string& fileName)
{
    if (!backgroundMusic.openFromFile(fileName))
    {
        return false;
    }

    musicLoaded = true;
    backgroundMusic.setLooping(true);

    if (muted)
    {
        backgroundMusic.setVolume(0.0f);
    }
    else
    {
        backgroundMusic.setVolume(75.0f);
    }

    backgroundMusic.play();
    return true;
}

bool AudioManager::loadShootSound(const std::string& fileName)
{
    if (!shootBuffer.loadFromFile(fileName))
    {
        return false;
    }

    shootSoundLoaded = true;
    shootSound.setBuffer(shootBuffer);

    if (muted)
    {
        shootSound.setVolume(0.0f);
    }
    else
    {
        shootSound.setVolume(85.0f);
    }

    return true;
}

bool AudioManager::loadDefaultMusic()
{
    const std::string candidates[] = {
        "assets/Audio/background.ogg",
        "assets/Audio/background.wav",
        "assets/Audio/background.mp3",
        "assets/background.ogg",
        "assets/background.wav",
        "assets/background.mp3",
        "../assets/Audio/background.ogg",
        "../assets/background.ogg",
        "L6-G8-SkyDefender-main/assets/Audio/background.ogg"
    };

    for (int i = 0; i < 9; i++)
    {
        if (playMusic(candidates[i]))
        {
            return true;
        }
    }

    return false;
}

bool AudioManager::loadDefaultShootSound()
{
    const std::string candidates[] = {
        "assets/Audio/shot.wav",
        "assets/Audio/shoot.wav",
        "assets/Audio/shot.ogg",
        "assets/Audio/shoot.ogg",
        "assets/shoot.wav",
        "assets/shot.wav",
        "../assets/Audio/shot.wav",
        "L6-G8-SkyDefender-main/assets/Audio/shot.wav"
    };

    for (int i = 0; i < 8; i++)
    {
        if (loadShootSound(candidates[i]))
        {
            return true;
        }
    }

    return false;
}

void AudioManager::playShoot()
{
    if (shootSoundLoaded && !muted)
    {
        shootSound.stop();
        shootSound.play();
    }
}

void AudioManager::ensureMusicPlaying()
{
    if (musicLoaded && !muted &&
        backgroundMusic.getStatus() != sf::SoundSource::Status::Playing)
    {
        backgroundMusic.play();
    }
}

void AudioManager::pauseMusic()
{
    if (musicLoaded)
    {
        backgroundMusic.pause();
    }
}

void AudioManager::resumeMusic()
{
    if (musicLoaded && !muted)
    {
        backgroundMusic.play();
    }
}

void AudioManager::stopMusic()
{
    if (musicLoaded)
    {
        backgroundMusic.stop();
    }
}

void AudioManager::toggleMute()
{
    muted = !muted;

    if (muted)
    {
        backgroundMusic.setVolume(0.0f);
        shootSound.setVolume(0.0f);
    }
    else
    {
        backgroundMusic.setVolume(75.0f);
        shootSound.setVolume(85.0f);
        ensureMusicPlaying();
    }
}

bool AudioManager::isMuted() const
{
    return muted;
}
